//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2017					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------


#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4503 )
#endif
#include "stdafx.h"
#include "Equipment.h"
#include "Interface.h"
#include "EventTimerEquipment.h"
#include "EventCompletion.h"

namespace DevIO { namespace S7IE {

typedef void (Equipment::*StartNextAction)();

Equipment::Equipment(const EquipmentId & aId)
	: id( aId )
	, m_timeout(0)
	, m_pendingEvents(0)
	, m_wantToStop( false )
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n Equipment(%s): constructor called") % id;

	//S7Object Client = Cli_Create();
	//S7Client = Client;

	boost::regex re("-TCP S ([^ ]+) ([0-9]+)");
	boost::smatch mr;
	if ( boost::regex_match( aId.equipmentCallAddress , mr, re ) )
	{
		m_address = std::string( mr[1].first, mr[1].second );
		m_port = atoi( std::string( mr[2].first, mr[2].second ).c_str() );
	}
	m_timerConnect.setCallBack(this, &Equipment::timerTimeout);
}

Equipment::~Equipment()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n Equipment(%s): destructor called") % id;

	m_timerConnect.stop();
	while ( !m_actions.empty() )
	{
		m_actions.begin()->second->cleanSubAction();
		m_actions.erase(m_actions.begin());
	}

	while (!m_clients.empty())
	{
		S7Object client = m_clients.begin()->first;
		Cli_SetAsCallback(client, CliCompletion, 0);
		//Cli_Disconnect(client);
		Cli_Destroy(&client);
		m_clients.erase(m_clients.begin());
	}
}

bool Equipment::disconnectionWaiting() const
{
	return m_wantToStop;
}

void Equipment::wantToStop()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s): wantToStop() - pending events %d") % id % m_pendingEvents;
	m_wantToStop = true;
}

bool Equipment::setEquipmentParameters(PDEVIO_SRV_IOCTRL_EQUIPMENT connectRequest)
{	
	m_equipmentParameters = (PCSTR) connectRequest->sEquipment[0].aucParameters;

	m_timeout = connectRequest->sEquipment[0].ulTimeOut;
	if (m_timeout == 0)
		m_timeout = Interface::global().defaultTimeout();
	if (Interface::global().waitSet())
		m_timeout += Interface::global().waitAmount();

	Interface::global().parameters[ Interface::ParamIeModeCnx ].in( m_equipmentParameters.c_str() ).getValue( m_modecnx);
	if (hostAddress().empty())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n setEquipmentParameters:: Address empty !!");
		return false;
	}
	if( m_modecnx != "")
	{
		if(m_modecnx=="TSAP")
		{			
			Interface::global().parameters[ Interface::ParamEqLocTsap ].in( m_equipmentParameters.c_str() ).getValue( m_loctsap );
			Interface::global().parameters[ Interface::ParamEqRemTsap ].in( m_equipmentParameters.c_str() ).getValue( m_remtsap );
			return true;
		}
		else if(m_modecnx=="RS")
		{
			Interface::global().parameters[ Interface::ParamEqTypeCnx ].in( m_equipmentParameters.c_str() ).getValue( m_typecnn);
			Interface::global().parameters[ Interface::ParamEqRack ].in( m_equipmentParameters.c_str() ).getValue( m_rack );
			if(atoi(m_rack.c_str()) >7 )
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n setEquipmentParameters:: Rack value Error !!");
				return false;
			}
			Interface::global().parameters[ Interface::ParamEqSlot ].in( m_equipmentParameters.c_str() ).getValue( m_slot );
			if( atoi(m_slot.c_str()) ==0 ||atoi(m_slot.c_str()) >31 )
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n setEquipmentParameters:: Slot value Error !!");
				return false;
			}
			return true;
		}
	}
	return false;
}

const std::string & Equipment::equipmentCallAddress() const
{
	return m_equipmentCallAddress;
}

bool Equipment::setEquipmentCallAddress(PUCHAR pszEquipmentCallAddress)
{
	m_equipmentCallAddress = (PCSTR) pszEquipmentCallAddress;
	return true; 
}

void S7API Equipment::CliCompletion(void *usrPtr, int opCode, int opResult) 
{
	if (usrPtr == 0)
		return;

	if (Interface::global().waitSet())
		Sleep(Interface::global().waitAmount());
	CliCompletionCookie* c = (CliCompletionCookie*)usrPtr;
	if (c->used && !c->error)
		c->equipment->CliCompletionS7(opCode, opResult, c->client);
	else if (!c->used && c->error && opResult == 0)
		c->error = false;
	else
	{
	}
}

void Equipment::disconnect()
{
	wantToStop();

	for (S7ObjectMap::iterator ii = m_clients.begin(); ii != m_clients.end(); ++ii)
	{
		int connected;
		Cli_GetConnected(ii->first, &connected);
		if (connected)
			Cli_Disconnect(ii->first);
	}
}

S7Object Equipment::connect()
{
	S7Object client = Cli_Create();
	int32_t p_i32 = Interface::global().localPDU();
	Cli_SetParam(client, p_i32_PDURequest, &p_i32);
	p_i32 = m_timeout;
	Cli_SetParam(client, p_i32_RecvTimeout, &p_i32);
	Cli_SetParam(client, p_i32_SendTimeout, &p_i32);
	uint16_t p_u16 = m_port;
	Cli_SetParam(client, p_u16_RemotePort, &p_u16);

	int ConnResult  = 0;
	std::string ModeCnx = Interface::global().getModeCnx().c_str();
	if (m_modecnx == "TSAP")
	{
		uint16_t LocalTSAP, RemoteTSAP;
		LocalTSAP  = getTSAPValue(m_loctsap);
		RemoteTSAP = getTSAPValue(m_remtsap);
		
		Cli_SetConnectionParams(client, m_address.c_str(), LocalTSAP, RemoteTSAP);
		ConnResult = Cli_Connect(client);
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n Equipment(%s): Equipment::connect() %x") % id % (void*)client;
		if (ConnResult == 0)
			return client;
	}
	else if (m_modecnx == "RS")
	{
		try
		{
			Cli_SetConnectionType(client, SetWordConnType(m_typecnn));
		}
		catch(S7Exception &e)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n %s") % e.what();
			return 0;
		}
		ConnResult = Cli_ConnectTo(client, m_address.c_str(), atoi(m_rack.c_str()), atoi(m_slot.c_str()));
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n Equipment(%s): Equipment::connect() %x") % id % (void*)client;
		if (ConnResult == 0)
			return client;
	}

	Cli_Destroy(&client);

	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n %s") % CliErrorText(ConnResult);
	return 0;
}

Action::Result Equipment::connect(PDEVIO_SRV_IOCTRL_EQUIPMENT connectRequest)
{
	// On aurait dû partir sur un nouvel équipement, mais si ce n'est pas le cas, on reset les états
	m_wantToStop = false;
	m_pendingBlocs.clear();
	while (!m_clients.empty())
	{
		S7ObjectMap::iterator ii = m_clients.begin();
		S7Object client = ii->first;
		Cli_SetAsCallback(ii->first, 0, 0);
		Cli_Disconnect(ii->first);
		Cli_Destroy(&client);
		m_clients.erase(ii);
	}

	S7Object client = getNewS7Client();

	if (client != 0)
	{
		connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
		m_clients.insert(std::make_pair(client, new CliCompletionCookie()));
		return Action::Completed;
	}
	else
	{
		connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Action::Failed;
	}
}

bool Equipment::connected() const
{
	for (S7ObjectMap::const_iterator ii = m_clients.begin(); ii != m_clients.end(); ++ii)
	{
		int connected;
		Cli_GetConnected(ii->first, &connected);
		if (connected)
			return true;
	}
	return false;
}

S7Object Equipment::getNewS7Client()
{
	for (S7ObjectMap::iterator ii = m_clients.begin(); ii != m_clients.end(); ++ii)
	{
		int opResult;
		if ((ii->second.get() == 0 || (!ii->second->used && !ii->second->error)) && Cli_CheckAsCompletion(ii->first, &opResult) == JobComplete)
			return ii->first;
	}
	S7Object client = connect();
	if (client != 0)
		m_clients.insert(std::make_pair(client, new CliCompletionCookie()));
	return client;
}

void Equipment::jettisonClient(S7Object& client)
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n Equipment(%s): Equipment::jettisonClient %x") % id % (void*)client;
	S7ObjectMap::iterator ii = m_clients.find(client);
	if (ii == m_clients.end())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Equipment::jettisonClient %x unknown") % id % (void*)client;
		return;
	}

	Cli_SetAsCallback(ii->first, 0, 0);
	Cli_Disconnect(ii->first);
	Cli_Destroy(&client);
	m_clients.erase(ii);
}

void Equipment::startUsingS7Client(S7Object client)
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n Equipment(%s): Equipment::startUsingS7Client %x") % id % (void*)client;
	S7ObjectMap::iterator ii = m_clients.find(client);
	if (ii == m_clients.end())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Equipment::startUsingS7Client %x unknown") % id % (void*)client;
		return;
	}

	if (ii->second.get() == 0)
		ii->second.reset( new CliCompletionCookie );

	if (ii->second->equipment == 0)
	{
		ii->second->equipment = this;
		ii->second->client = client;
		Cli_SetAsCallback(client, CliCompletion, ii->second.get());
	}
	ii->second->used = true;
}

void Equipment::stopUsingS7Client(S7Object client, bool error)
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n Equipment(%s): Equipment::stopUsingS7Client %x") % id % (void*)client;
	S7ObjectMap::iterator ii = m_clients.find(client);
	if (ii == m_clients.end())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Equipment::stopUsingS7Client %x unknown") % id % (void*)client;
		return;
	}

	ii->second->used = false;
	ii->second->error = error;
}

void Equipment::startTimer(unsigned long delay)
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Waiting %d ms in Equipment(%s)")
		% delay
		% id;

	m_timerConnect.start(delay);
}

void Equipment::stopTimer()
{
	m_timerConnect.stop();
}

void Equipment::processEvent(const EventTimerEquipment & evnt)
{
	if ( !evnt.isGeneratedBy( m_timerConnect ) ) return;

	for (ActionMap::iterator ii = m_actions.begin(); ii != m_actions.end();)
	{
		try
		{
			Action::Result result = ii->second->processEventBySubAction(evnt);

			if ( result == Action::StillActive )
			{
				// L'action se poursuivra à la réception du prochain évenement
				++ii;
				continue;
			}

			ii->second->traceEnd( result );
		}
		catch (const ServNT::Error &e)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error while processing event for Equipment(%s)\n %s")
				% id
				% e;

			// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
			ii->second->cleanSubAction();
		}
		catch (const std::exception &e)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error while processing event for Equipment(%s)\n %s")
				% id
				% e.what();

			// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
			ii->second->cleanSubAction();
		}

		// L'action est terminée. Dépiler l'action.
		m_actions.erase(ii++);
	}
}

void Equipment::CliCompletionS7(int opCode, int opResult, S7Object client)
{
	Interface::global().eventManager.pushEvent(new EventCompletion(*this, opCode, opResult, client));
}

void Equipment::processEvent(const EventCompletion & evnt)
{
	m_CompResult = evnt.m_opResult;

	ActionMap::iterator it = m_actions.end();

	try
	{
		Action::Result result = Action::StillActive;
		it = m_actions.find(evnt.m_client);
		if (it != m_actions.end())
			result = it->second->processEventBySubAction(evnt);

		if ( result == Action::StillActive )
		{
			// L'action se poursuivra à la réception du prochain évenement
			return;
		}

		it->second->traceEnd( result );
	}
	catch (const ServNT::Error &e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error while processing event for Equipment(%s)\n %s")
			% id
			% e;

		// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
		if (it != m_actions.end())
			it->second->cleanSubAction();
	}
	catch (const std::exception &e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error while processing event for Equipment(%s)\n %s")
			% id
			% e.what();

		// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
		if (it != m_actions.end())
			it->second->cleanSubAction();
	}

	// L'action est terminée. Dépiler l'action.
	if (it != m_actions.end())
		m_actions.erase(it);
}

void Equipment::timerTimeout(const DevIOTimerEvent & event)
{
	Interface::global().eventManager.pushEvent( new EventTimerEquipment( id, event) );	
}

void Equipment::timerConnect(const DevIOTimerEvent & event)
{
	Interface::global().eventManager.pushEvent( new EventTimerEquipment( id, event) );
}

void Equipment::startAction(Action * pAction)
{
	Action::Ptr action(pAction);

	S7Object client = getNewS7Client();
	pAction->setClient(client);

	// Empiler l'action
	ActionInsertResult insertResult = m_actions.insert( std::make_pair(client, action) );

	try
	{
		// Démarrer la 1ere action de la file
		Action::Result result = action->doStart();
		if ( result == Action::StillActive )
		{
			// L'action se poursuivra à la réception du prochain évenement
			return;
		}

		action->traceEnd( result );
	}
	catch ( ServNT::Error & e )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error while processing event for Equipment(%s)\n %s")
			% id
			% e;

		// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
		action->cleanSubAction();
	}

	m_actions.erase( insertResult.first );
}

bool Equipment::isUnneeded() const
{
	return !connected() && m_actions.empty() && m_pendingEvents <= 0;
}

WORD Equipment::SetWordConnType(std::string conxtype)
{
	if(conxtype=="PG")
	{
		return CONNTYPE_PG;
	}
	else if(conxtype=="OP")
	{
		return CONNTYPE_OP;
	}
	else if(conxtype=="S7_Basic")
	{
		return CONNTYPE_BASIC;
	}
	else
	throw S7Exception("Error :Connection type empty");
	return 0x0;
}

uint16_t Equipment::getTSAPValue(const std::string & TSAPString)
{
	size_t tsapfind = TSAPString.find('.');
	if ( tsapfind == std::string::npos ) return false;

	std::string TSAPHI = TSAPString.substr(0, tsapfind);
	std::string TSAPLO = TSAPString.substr(tsapfind+1);

	std::stringstream ss;
	ss << "0x"<<TSAPHI<<TSAPLO;
	std::string result =ss.str();
	uint16_t u16 = std::stoi (result,nullptr,0);
	return u16;
}

} }
