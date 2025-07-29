//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2006					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4503 4251)
#endif

#include "Equipment.h"
#include "Error.h"
#include "DevIOKitTrace.h"
#include "Interface.h"
#include "EventTimerEquipment.h"
#include "EventTimerSimulation.h"
#include "ActionReadData.h"

using namespace std;

namespace DevIO { namespace IENull {

typedef void (Equipment::*StartNextAction)();

template<class Event>
void processEventForEquipment(const Event & event, Equipment & equipment, Equipment::ActionQueue & m_actions, StartNextAction startNextAction)
{
	// Remarque: m_actions et startNextAction sont transmis en arguments pour passer outre leur déclaration private dans Equipment.

	if ( m_actions.empty() )
	{
		// Reception d'un évenement inattendu
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Unexpected event for Equipment(%s)") % equipment.id;
		return;
	}

	try
	{
		// Poursuivre la 1ere action de la file
		Action::Result result = m_actions.front()->processEventBySubAction( event );
		if ( result == Action::StillActive )
		{
			// L'action se poursuivra à la réception du prochain évenement
			return;
		}

		m_actions.front()->traceEnd( result );
	}
	catch ( Error & e )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error while processing event for Equipment(%s)\n %s")
			% equipment.id
			% e;

		// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
		m_actions.front()->cleanSubAction();
	}

	// L'action est terminée. Dépiler l'action.
	m_actions.pop();

	// Commencer l'action suivante
	(equipment.*startNextAction)();
}

Equipment::Equipment(const EquipmentId & aId)
	:id(aId),
	m_connected(false),
	m_wantToStop(false),
	m_retryNumberMax( Interface::global().defaultMaxRetry() ),
	m_timeout( Interface::global().defaultTimeout() )
{
	m_timer.setCallBack(this, &Equipment::timerTimeout);
}

Equipment::Equipment(const EquipmentId & aId, string separateur, string finTrame, bool checkSum, 
						 string adrEntete, string requeteEmise, string requeteEnAttente)					
	:id(aId),
	m_connected(false),
	m_wantToStop(false),
	m_retryNumberMax( Interface::global().defaultMaxRetry() ),
	m_timeout( Interface::global().defaultTimeout() )
{
	m_timer.setCallBack(this, &Equipment::timerTimeout);
}

Equipment::~Equipment()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n Equipment(%s): destructor called")
		% id;

	m_timer.stop();

	while ( !m_actions.empty() )
	{
		m_actions.front()->cleanSubAction();
		m_actions.pop();
	}
}

bool Equipment::connected() const
{
	return m_connected;
}

void Equipment::setConnected(bool connected, bool stop)
{
	if ( stop )
		m_timer.stop();
	m_connected = connected;
}

bool Equipment::disconnectionWaiting() const
{
	return m_wantToStop;
}

void Equipment::wantToStop()
{
	m_wantToStop = true;
}

void Equipment::startTimer(unsigned long delay)
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Waiting %d ms in Equipment(%s)")
		% delay
		% id;

	m_timer.start(delay);
}

bool Equipment::isRunning()
{
	return m_timer.isRunning();
}

void Equipment::stopTimer()
{
	m_timer.stop();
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

	// Empiler l'action
	m_actions.push( action );

	if ( m_actions.size() == 1 )
	{
		// S'il n'y avait pas d'action en cours,
		// commencer l'action que l'on vient d'ajouter
		startNextAction();
	}
}

bool Equipment::isUnneeded() const
{
	return !m_connected && m_actions.empty();
}

void Equipment::startNextAction()
{
	while ( !m_actions.empty() )
	{
		try
		{
			// Démarrer la 1ere action de la file
			Action::Result result = m_actions.front()->doStart();
			if ( result == Action::StillActive )
			{
				// L'action se poursuivra à la réception du prochain évenement
				return;
			}

			m_actions.front()->traceEnd( result );
		}
		catch ( Error & e )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error while processing event for Equipment(%s)\n %s")
				% id
				% e;

			// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
			m_actions.front()->cleanSubAction();
		}

		// L'action est terminée. Dépiler l'action, avant de commencer l'action suivante.
		m_actions.pop();
	}
}

void Equipment::setEquipmentAdress( PUCHAR  pszAddress )
{
	m_address = (PCSTR)pszAddress;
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


void Equipment::processEvent(const EventChannel & event)
{
	processEventForEquipment( event, *this, m_actions, &Equipment::startNextAction );
}

void Equipment::processEvent(const EventTimerEquipment & event)
{
	if ( !event.isGeneratedBy( m_timer )) return;

	processEventForEquipment( event, *this, m_actions, &Equipment::startNextAction );
}

void Equipment::processEvent(const EventTimerSimulation & event)
{
	if (event.simulationId >= m_opcSimulations.size())
		return; // nn valide

	OPCSim::Ptr simulation = m_opcSimulations[event.simulationId];

	std::list<USHORT> selected;
	for (USHORT usCmp = 0; usCmp < simulation->request->usNumberOfData; ++usCmp)
	{
		int r = rand();
		if (r >= RAND_MAX * Interface::global().changeProbability() / 100)
			continue; // Pas cette fois

		if (Interface::global().sendBlocs())
		{
			selected.push_back(usCmp);
			continue;
		}

		DEVIO_SRV_OBJECT& object = simulation->request->sObject[usCmp];

		ULONG usLen = sizeof(DEVIO_SRV_READ);
		if (object.usType == DEVIO_DATA_ARRAY || object.usType == DEVIO_DATA_STRING)
		{
			usLen += object.sValue.sBuffer.usLengthMax;
		}

		DevIOSharedPtr<DEVIO_SRV_READ, DevIOSharedPtrFree> pSrvRead((PDEVIO_SRV_READ)DevIOMemAlloc(usLen));
		memset(pSrvRead.get(),0,usLen);

		pSrvRead->sHeader.usAcces						= DEVIO_ASYNCHRONE;
		pSrvRead->sHeader.sStatus.usEquipment			= DEVIO_OK;
		pSrvRead->hEquipmentHandle						= simulation->request->hEquipmentHandle;
		pSrvRead->hBlocHandle							= simulation->request->hBlocHandle;
		pSrvRead->sHeader.sPassport.ulNumBloc			= DEVIO_UNSIGNIFIANT;
		pSrvRead->usBlocTypeIO							= DEVIO_INPUT_OUTPUT;
		pSrvRead->sHeader.sStatus.usEquipmentInterface	= DEVIO_OK;

		pSrvRead->usNumberOfData = 1;

		strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentAddress), id.equipmentAddress.c_str() );
		strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentCallAddress), "");
		strcpy(reinterpret_cast<char*>(pSrvRead->aucBlocAddress), reinterpret_cast<char*>(simulation->request->aucBlocAddress));

		pSrvRead->sObject[0] = object;
		if (object.usType == DEVIO_DATA_ARRAY || object.usType == DEVIO_DATA_STRING)
		{
			pSrvRead->sObject[0].sValue.sBuffer.pvData = pSrvRead.get() + 1;
		}
		pSrvRead->sObject[0].sTime = DevIOTime::now();
		pSrvRead->sObject[0].usState = DEVIO_OK;

		ActionReadData::SimulAutoEvolution(object.usType, object.sValue, object.aucParameters);
		pSrvRead->sObject[0].sValue = object.sValue;
		if (object.usType == DEVIO_DATA_ARRAY || object.usType == DEVIO_DATA_STRING)
			memcpy(pSrvRead->sObject[0].sValue.sBuffer.pvData, object.sValue.sBuffer.pvData, object.sValue.sBuffer.usLengthMax);

		DevIOReqSendL( (char*)Interface::global().serverName().c_str(),
						DEVIO_RID_UNSOLLICITED_READ,
						pSrvRead.get(),
						usLen,
						DEVIO_PRIORITY_MIDLE_HIGHT);

		DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, pSrvRead.get());
	}

	if (Interface::global().sendBlocs() && !selected.empty())
	{
		ULONG usLen = sizeof(DEVIO_SRV_READ) - sizeof(DEVIO_SRV_OBJECT);

		std::list<USHORT>::iterator ii;
		for (ii = selected.begin(); ii != selected.end(); ++ii)
		{
			DEVIO_SRV_OBJECT& object = simulation->request->sObject[*ii];
			usLen += sizeof(DEVIO_SRV_OBJECT);
			if (object.usType == DEVIO_DATA_ARRAY || object.usType == DEVIO_DATA_STRING)
				usLen += object.sValue.sBuffer.usLengthMax;
		}

		DevIOSharedPtr<DEVIO_SRV_READ, DevIOSharedPtrFree> pSrvRead((PDEVIO_SRV_READ)DevIOMemAlloc(usLen));
		memset(pSrvRead.get(),0,usLen);

		pSrvRead->sHeader.usAcces						= DEVIO_ASYNCHRONE;
		pSrvRead->sHeader.sStatus.usEquipment			= DEVIO_OK;
		pSrvRead->hEquipmentHandle						= simulation->request->hEquipmentHandle;
		pSrvRead->hBlocHandle							= simulation->request->hBlocHandle;
		pSrvRead->sHeader.sPassport.ulNumBloc			= DEVIO_UNSIGNIFIANT;
		pSrvRead->usBlocTypeIO							= DEVIO_INPUT_OUTPUT;
		pSrvRead->sHeader.sStatus.usEquipmentInterface	= DEVIO_OK;

		pSrvRead->usNumberOfData = selected.size();

		strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentAddress), id.equipmentAddress.c_str() );
		strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentCallAddress), "");
		strcpy(reinterpret_cast<char*>(pSrvRead->aucBlocAddress), reinterpret_cast<char*>(simulation->request->aucBlocAddress));

		USHORT usCmp = 0;
		PCHAR pvNextData = ((PCHAR)pSrvRead.get()) + (selected.size() - 1) * sizeof(DEVIO_SRV_OBJECT);

		DevIOTime now = DevIOTime::now();
		for (ii = selected.begin(); ii != selected.end(); ++ii)
		{
			DEVIO_SRV_OBJECT& object = simulation->request->sObject[*ii];
			ULONG ulAdditionalLength = 0;
			if (object.usType == DEVIO_DATA_ARRAY || object.usType == DEVIO_DATA_STRING)
				ulAdditionalLength = object.sValue.sBuffer.usLengthMax;

			pSrvRead->sObject[usCmp] = object;
			if (object.usType == DEVIO_DATA_ARRAY || object.usType == DEVIO_DATA_STRING)
				pSrvRead->sObject[usCmp].sValue.sBuffer.pvData = pvNextData;

			pSrvRead->sObject[usCmp].sTime = now;
			pSrvRead->sObject[usCmp].usState = DEVIO_OK;

			ActionReadData::SimulAutoEvolution(object.usType, object.sValue, object.aucParameters);
			pSrvRead->sObject[usCmp].sValue = object.sValue;
			if (object.usType == DEVIO_DATA_ARRAY || object.usType == DEVIO_DATA_STRING)
				memcpy(pSrvRead->sObject[usCmp].sValue.sBuffer.pvData, object.sValue.sBuffer.pvData, object.sValue.sBuffer.usLengthMax);

			usCmp += 1;
			pvNextData += ulAdditionalLength;
		}

		DevIOReqSendL( (char*)Interface::global().serverName().c_str(),
						DEVIO_RID_UNSOLLICITED_READ,
						pSrvRead.get(),
						usLen,
						DEVIO_PRIORITY_MIDLE_HIGHT);

		DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, pSrvRead.get());
	}
}

void Equipment::registerOPCSimulation(long updateRate, ULONG reqSize, PDEVIO_SRV_READ readWriteRequest)
{
//static bool init = false;
// if (!init){ Sleep(30000); init = true; }

	OPCSim::Ptr simulation(new OPCSim(id));
	simulation->id = m_opcSimulations.size();
	simulation->updateRate = updateRate;
	simulation->length = reqSize;
	simulation->request.reset((PDEVIO_SRV_READ)new char[reqSize]);
	memcpy(simulation->request.get(), readWriteRequest, reqSize);
	DevIOReqSetPointers(DEVIO_RID_UNSOLLICITED_READ, simulation->request.get());
	simulation->timer.setCallBack(simulation.get(), &Equipment::OPCSim::simulationCallback);
	m_opcSimulations.push_back(simulation);
	simulation->timer.start(updateRate, true);
}

void Equipment::OPCSim::simulationCallback(const DevIOTimerEvent & event)
{
	Interface::global().eventManager.pushEvent( new EventTimerSimulation(eqId, id, event) );	
}

} }
