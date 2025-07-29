//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2014					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4503 4251 )
#endif

#include "Equipment.h"
#include "Interface.h"
#include "EventFocas.h"
#include "EventWindowsMessage.h"
#include "EventTimerEquipment.h"
#include "ActionFocas.h"
#include "ActionConnect.h"
#include "ActionDisconnect.h"
#include <DevIOKitTrace.h>
#include <DevIoKitError.h>
#include <DevIoKitValue.h>

#if defined(_M_AMD64)
#include <fwlib64.h>
#else
#include <fwlib32.h>
#endif

#include <boost/regex.hpp>

namespace DevIO { namespace Focas {

Equipment::IdManager Equipment::m_idManager(16384);

Equipment::Equipment(const EquipmentId & aId)
	: id( aId )
	, m_connected( false )
	, m_incomingConnection( false )
	, m_wantToStop( false )
	, m_status( DEVIO_NO_OK )
	, m_timeout(0)
	, m_handle(0)
	, m_threadAffinity(-1)
	, m_unsolicited(false)
	, m_messageId(-1)
	, m_binaryMacroType(false)
	, m_axisCount(8)
	, m_controlledAxisCount(8)
	, m_iseries(false)
	, m_model(0)
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n Equipment(%s): constructor called")
		% id;

	boost::smatch mr;
	if ( boost::regex_match( aId.equipmentCallAddress , mr, boost::regex("-TCP S ([^ ]+) ([0-9]+)") ) ||
		 boost::regex_match( aId.equipmentCallAddress , mr, boost::regex("([^ ]+):([0-9]+)") ) )
	{
		m_hostName = std::string( mr[1].first, mr[1].second );
		m_port = atoi( std::string( mr[2].first, mr[2].second ).c_str() );
	}

	m_timerConnect.setCallBack(this, &Equipment::timerConnect);
/*
	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n                 %s") % m_idManager;
	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n allocateId %s - %s") % m_idManager.allocateId() % m_idManager;
	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n allocateId %s - %s") % m_idManager.allocateId() % m_idManager;
	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n allocateId %s - %s") % m_idManager.allocateId() % m_idManager;
	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n freeId     %s - %s") % m_idManager.freeId(1) % m_idManager;
	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n allocateId %s - %s") % m_idManager.allocateId() % m_idManager;
	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n allocateId %s - %s") % m_idManager.allocateId() % m_idManager;
	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n allocateId %s - %s") % m_idManager.allocateId() % m_idManager;
	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n freeId     %s - %s") % m_idManager.freeId(3) % m_idManager;
	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n allocateId %s - %s") % m_idManager.allocateId() % m_idManager;
	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n allocateId %s - %s") % m_idManager.allocateId() % m_idManager;
	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n allocateId %s - %s") % m_idManager.allocateId() % m_idManager;
	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n freeId     %s - %s") % m_idManager.freeId(3) % m_idManager;
	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n freeId     %s - %s") % m_idManager.freeId(2) % m_idManager;
	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n freeId     %s - %s") % m_idManager.freeId(3) % m_idManager;
	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n freeId     %s - %s") % m_idManager.freeId(1) % m_idManager;
	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n freeId     %s - %s") % m_idManager.freeId(6) % m_idManager;
	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n freeId     %s - %s") % m_idManager.freeId(5) % m_idManager;
	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n freeId     %s - %s") % m_idManager.freeId(4) % m_idManager;
	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n freeId     %s - %s") % m_idManager.freeId(7) % m_idManager;
*/
}

Equipment::~Equipment()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n Equipment(%s): destructor called")
		% id;

	while ( !m_actions.empty() )
	{
		m_actions.begin()->second->cleanAction();
		m_actions.erase(m_actions.begin());
	}
}

bool Equipment::connected() const
{
	return m_connected;
}

void Equipment::setConnected(bool connected, bool stop)
{
	if ( stop )
		m_timerConnect.stop();
	m_connected = connected;
}

void Equipment::connect(PDEVIO_SRV_IOCTRL_EQUIPMENT connectRequest)
{
	if ( connected() && connectRequest->sIoCtrl.usFunction != DEVIO_CNX_UNSOLLICITED )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s): already connected") % id;
		connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
		return;
	}

	// Maj des paramètres de l'équipement
	if ( hostName().empty() || port() == 0 || !setEquipmentParameters(connectRequest) )
	{
		connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return;
	}

	connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
	setConnected(true);
}

bool Equipment::disconnectionWaiting() const
{
	return m_wantToStop;
}

void Equipment::wantToStop()
{
	m_wantToStop = true;
}


const std::string & Equipment::equipmentParameters() const
{
	return m_equipmentParameters;
}

bool Equipment::setEquipmentParameters(PDEVIO_SRV_IOCTRL_EQUIPMENT connectRequest)
{
	m_equipmentParameters = (PCSTR) connectRequest->sEquipment[0].aucParameters;

	m_timeout = connectRequest->sEquipment[0].ulTimeOut;
	if (m_timeout == 0)
		m_timeout = Interface::global().defaultTimeout();

	m_unsolicited = Interface::global().unsolicited() || Interface::global().parameters[Interface::ParamIeUnsolicited].in(m_equipmentParameters.c_str()).isSet();

	return true;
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

void Equipment::updateEquipmentAddress( const std::string &address )
{
	const_cast<EquipmentId&>( id ).equipmentAddress = address;
}

void Equipment::startAction(ActionConnect * pAction)
{
	if (m_actionConnect.get() || connected())
		return;

	m_actionConnect.reset( pAction );
	try
	{
		Action::Result r = m_actionConnect->doStart();
		if (r == Action::StillActive)
			return;

		m_actionConnect->traceEnd(r);
	}
	catch ( ServNT::Error & e )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error while processing event for Equipment(%s)\n %s")
			% id
			% e;

		// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
		m_actionConnect->cleanAction();
	}
	m_actionConnect.reset();
}

void Equipment::startAction(ActionDisconnect * pAction)
{
	if (m_actionDisconnect.get())
		return;

	m_actionDisconnect.reset( pAction );

	if (!m_actions.empty())
	{
		for (ActionIterator ii = m_actions.begin(); ii != m_actions.end(); ++ii)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s) : Action %s still active")
				% id
				% ii->first;
		}
		return;
	}

	doStartActionDisconnect();
}

void Equipment::doStartActionDisconnect()
{
	try
	{
		Action::Result r = m_actionDisconnect->doStart();
		if (r == Action::StillActive)
			return;

		m_actionDisconnect->traceEnd(r);
	}
	catch ( ServNT::Error & e )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error while processing event for Equipment(%s)\n %s")
			% id
			% e;

		// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
		m_actionDisconnect->cleanAction();
	}
	m_actionDisconnect.reset();
}

void Equipment::startAllPendingActions()
{
	ActionIterator ii = m_actions.begin();
	while ( ii != m_actions.end() )
	{
		try
		{
			Action::Result r = ii->second->doStart();
			if (r == Action::StillActive)
			{
				++ii;
				continue;
			}

			ii->second->traceEnd(r);
		}
		catch ( ServNT::Error & e )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error while processing event for Equipment(%s)\n %s")
				% id
				% e;

			// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
			ii->second->cleanAction();
		}

		ActionIterator ii2 = ii++;
		m_actions.erase(ii2);
	}
}

void Equipment::startAction(ActionFocas * pAction)
{
	Action::Ptr action(pAction);

	if (m_wantToStop)
	{
		action->cleanAction();
		return;
	}

	// Empiler l'action
	ActionInsertResult insertResult = m_actions.insert( std::make_pair(pAction->orderNum(), action) );

	if (m_actionConnect.get() || !connected())
		return;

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
		action->cleanAction();
	}

	m_actions.erase( insertResult.first );
}

bool Equipment::isUnneeded() const
{
	return !m_connected && m_actions.empty() && !m_actionConnect.get() && !m_actionDisconnect.get();
}

void Equipment::processEvent(const EventTimerEquipment & event)
{
	if ( m_actionConnect.get() )
	{
		processEventForConnectAction(event);
		return;
	}

	if ( m_actions.empty() )
	{
		// Reception d'un évenement inattendu
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Unexpected timer event for Equipment(%s)") % id;
		return;
	}

	ActionIterator ii;
	if (event.orderNum == 0)
		ii = m_actions.begin();
	else
		ii = m_actions.find(event.orderNum);
	while ( ii != m_actions.end() )
	{
		try
		{
			Action::Result result = ii->second->processEvent( event );
			if ( result == Action::StillActive )
			{
				if (event.orderNum != 0)
					break;

				++ii;
				continue;
			}

			ii->second->traceEnd( result );
		}
		catch ( ServNT::Error & e )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error while processing event for Equipment(%s)\n %s")
				% id
				% e;

			// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
			ii->second->cleanAction();
		}

		ActionIterator ii2 = ii;
		++ii;
		m_actions.erase( ii2 );

		if (event.orderNum != 0)
			break;
	}

	// Commencer l'action suivante
	if (m_actions.empty() && m_actionDisconnect.get())
		doStartActionDisconnect();
}

void Equipment::processEvent(const EventFocas & event)
{
	if ( m_actionConnect.get() )
	{
		processEventForConnectAction(event);
		return;
	}

	if ( m_actionDisconnect.get() )
	{
		try
		{
			Action::Result result = m_actionDisconnect->processEvent( event );
			if ( result == Action::StillActive )
			{
				return;
			}

			m_actionDisconnect->traceEnd( result );
		}
		catch ( ServNT::Error & e )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error while processing event for Equipment(%s)\n %s")
				% id
				% e;

			// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
			m_actionDisconnect->cleanAction();
		}

		m_actionDisconnect.reset();
		return;
	}

	if ( m_actions.empty()  )
	{
		// Reception d'un évenement inattendu
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Unexpected Focas event for Equipment(%s) - orderNum = %s") % id % event.orderNum;
		return;
	}

	ActionIterator ii = m_actions.find( event.orderNum );
	try
	{
		// Poursuivre la 1ere action de la file
		if ( ii == m_actions.end() )
		{
			// Reception d'un évenement inattendu
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Unexpected Focas event for Equipment(%s) - orderNum = %s") % id % event.orderNum;
			return;
		}

		Action::Result result = ii->second->processEvent( event );
		if ( result == Action::StillActive )
		{
			// L'action se poursuivra à la réception du prochain évenement
			return;
		}

		ii->second->traceEnd( result );
	}
	catch ( ServNT::Error & e )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error while processing event for Equipment(%s)\n %s")
			% id
			% e;

		// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
		ii->second->cleanAction();
	}

	// L'action est terminée. Dépiler l'action.
	m_actions.erase(ii);

	// Commencer l'action suivante
	if (m_actions.empty() && m_actionDisconnect.get())
		doStartActionDisconnect();
}

void Equipment::processEvent(const EventReadWriteData & event)
{
	if ( m_actionConnect.get() )
	{
		processEventForConnectAction(event);
		return;
	}

	ActionIterator ii = m_actions.begin();
	while ( ii != m_actions.end() )
	{
		try
		{
			Action::Result result = ii->second->processEvent(event);
			if ( result == Action::StillActive )
			{
				++ii;
				continue;
			}

			ii->second->traceEnd( result );
		}
		catch ( ServNT::Error & e )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error while processing event for Equipment(%s)\n %s")
				% id
				% e;

			// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
			ii->second->cleanAction();
		}

		ActionIterator ii2 = ii;
		++ii;
		m_actions.erase( ii2 );
	}

	// Commencer l'action suivante
	if (m_actions.empty() && m_actionDisconnect.get())
		doStartActionDisconnect();
}

void Equipment::tokenize( std::vector<std::string> &output, std::string input, char delim )
{
	while (input.size() != 0)
	{
		std::string::size_type p = input.find( delim );
		if (p == std::string::npos)
		{
			output.push_back( input );
			input = "";
		}
		else
		{
			output.push_back( input.substr( 0, p ) );
			input.erase( 0, p + 1 );
		}
	}
}

std::string Equipment::join( const std::vector<std::string>::const_iterator &begin, const std::vector<std::string>::const_iterator &end, std::string delim )
{
	if (begin == end)
		return "";
	std::vector<std::string>::const_iterator next = begin + 1;
	if (next == end)
		return *begin;
	return *begin + delim + join( begin + 1, end, delim );
}

bool Equipment::processUnsolicited(const EventWindowsMessage& event)
{
	if (!unsolicited() || m_messageId == -1 || event.message != m_messageId)
		return false;

	if (event.wParam == 0)
	{
		IDBUNSOLICMSG data;
		short res = cnc_rdunsolicmsg(m_bill, &data);
	}

	return true;
}

void Equipment::incomingConnection( bool )
{
	if ( Interface::global().connectTimeout() != 0 )
		m_timerConnect.start( Interface::global().connectTimeout() * 1000L );
	m_incomingConnection = true;
}

void Equipment::timerConnect(const DevIOTimerEvent & event)
{
	Interface::global().eventManager.pushEvent(
		new EventTimerEquipment( id, event, EventTimerEquipment::TO_CONNECT )
		);
}

void Equipment::setStatus( USHORT s )
{
	m_status = s;
	if ( s != DEVIO_OK )
	{
	}
}

short Equipment::allocateId()
{
	if (m_messageId == -1 && unsolicited())
		m_messageId = m_idManager.allocateId();

	return m_messageId;
}

void Equipment::freeId()
{
	if (m_messageId != -1)
		m_idManager.freeId(m_messageId);
	m_messageId = -1;
}

short Equipment::IdManager::allocateId()
{
	Interval first = *m_freeIds.begin();
	short id = first.lower();
	m_freeIds.erase(m_freeIds.begin());
	if (first.lower() + 1 < first.upper())
		m_freeIds.insert(Interval(first.lower() + 1, first.upper()));
	return id;
}

short Equipment::IdManager::freeId(short id)
{
	IntervalSet::iterator ii = m_freeIds.find(Interval(id));
	if (ii != m_freeIds.end() && ii->lower() <= id && ii->upper() > id)
		return -id;
	ii = m_freeIds.upper_bound(Interval(id));
	if (ii != m_freeIds.end())
	{
		Interval freeInterval = *ii;
		if (id + 1 != freeInterval.lower())
		{
			IntervalSet::iterator ii2 = ii;
			--ii2;
			if (ii2->upper() == id)
			{
				Interval freeInterval2 = *ii2;
				m_freeIds.erase(ii2);
				m_freeIds.insert(Interval(freeInterval2.lower(), id+1));
			}
			else
				m_freeIds.insert(Interval(id));
		}
		else if (ii != m_freeIds.begin())
		{
			IntervalSet::iterator ii2 = ii;
			--ii2;
			if (ii2->upper() == id)
			{
				Interval freeInterval2 = *ii2;
				m_freeIds.erase(ii);
				m_freeIds.erase(ii2);
				m_freeIds.insert(Interval(freeInterval2.lower(), freeInterval.upper()));
			}
			else
			{
				m_freeIds.erase(ii);
				m_freeIds.insert(Interval(id, freeInterval.upper()));
			}
		}
		else
		{
			m_freeIds.erase(ii);
			m_freeIds.insert(Interval(id, freeInterval.upper()));
		}
	}
	return id;
}

std::ostream & operator<<(std::ostream & os, const Equipment::IdManager::Interval & rhs)
{
	os << rhs.m_lower << "-" << rhs.m_upper;
	return os;
}

std::ostream & operator<<(std::ostream & os, const Equipment::IdManager & rhs)
{
	for (Equipment::IdManager::IntervalSet::const_iterator ii = rhs.m_freeIds.begin(); ii != rhs.m_freeIds.end(); ++ii)
	{
		if (ii != rhs.m_freeIds.begin())
			os << ", ";
		os << *ii;
	}
	return os;
}

} }
