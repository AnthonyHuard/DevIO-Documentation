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
   #pragma warning( disable : 4786 4275 4251 4503 )
#endif

#include "Equipment.h"
#include "Error.h"
#include "Interface.h"
#include "EventTimerEquipment.h"
#include "EventModbus.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace SevbusIE {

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
	: id( aId )
	, m_connected( false )
	, m_noCommunication( false )
	, m_incomingConnection( false )
	, m_callBack(false)
	, m_wantToStop( false )
	, m_centralStation( 1 )
	, m_localStationNr( 255 ) // incoming call address
	, m_identCode1( 0 )
	, m_identCode2( 0 )
	, m_updateTime( false )
	, m_fullHisto( false )
	, m_ackAlarms( false )
	, m_nolock( false )
	, m_UI_I_read( false )
	, m_UI_I_done( false )
	, m_UI_H_done( false )
	, m_UI_B_done( false )
	, m_UI_P_done( false )
	, m_status( DEVIO_NO_OK )
	, m_bIncorrectAddress(false)
	, m_renamed(false)
	, m_socket(0)
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n Equipment(%s): constructor called")
		% id;

	m_centralStation = Interface::global().centralStation();
	if (m_centralStation > 2)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): invalid PC for SEVBUS station. Reset to 1.")
			% id;
		m_centralStation = 1;
	}

	DevIOParameter localStationNrParam =
		Interface::global().parameters[ Interface::ParamAdrMod ]
		.in( id.equipmentAddress.c_str() );
	if ( localStationNrParam.isSet() )
	{
		localStationNrParam.getValue( m_localStationNr );
	}

	DevIOParameter idCode1Param =
		Interface::global().parameters[ Interface::ParamAdrId1 ]
		.in( id.equipmentAddress.c_str() );
	if ( idCode1Param.isSet() )
	{
		idCode1Param.getValue( m_identCode1 );
	}

	DevIOParameter idCode2Param =
		Interface::global().parameters[ Interface::ParamAdrId2 ]
		.in( id.equipmentAddress.c_str() );
	if ( idCode1Param.isSet() )
	{
		idCode2Param.getValue( m_identCode2 );
	}

	m_timer.setCallBack(this, &Equipment::timerTimeout);
	m_timerConnect.setCallBack(this, &Equipment::timerConnect);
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

void Equipment::setConnected(bool connected, bool noComm, bool stop)
{
	if ( stop )
		m_timerConnect.stop();
	m_connected = connected;
	if (connected)
		m_noCommunication = noComm;
	else
		m_noCommunication = false;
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

bool Equipment::setEquipmentParameters(PUCHAR pszEquipmentParameters)
{
	m_equipmentParameters = (PCSTR) pszEquipmentParameters;

	DevIOParameter centralStationParam =
		Interface::global().parameters[ Interface::ParamIeEqPCNumber ]
		.in( m_equipmentParameters.c_str() );
	if ( centralStationParam.isSet() )
	{
		if ( !centralStationParam.getValue(m_centralStation) )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad parameters: \"%s\"")
				% id
				% m_equipmentParameters;
			return false;
		}
	}
	else
		m_centralStation = Interface::global().centralStation();

	if (m_centralStation > 2)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): invalid PC for SEVBUS station. Reset to 1.")
			% id;
		m_centralStation = 1;
	}

	m_nolock = Interface::global().nolock() ||
				Interface::global().parameters[ Interface::ParamIeNoLock ]
					.in( m_equipmentParameters.c_str() ).isSet();

	m_updateTime = Interface::global().parameters[ Interface::ParamEqUpdateTime ]
		.in( m_equipmentParameters.c_str() ).isSet();

	m_fullHisto = Interface::global().parameters[ Interface::ParamEqFullHisto ]
		.in( m_equipmentParameters.c_str() ).isSet();

	m_ackAlarms = Interface::global().parameters[ Interface::ParamEqAcqAlarms ]
		.in( m_equipmentParameters.c_str() ).isSet();

	Interface::global().parameters[ Interface::ParamEqSevbusParameters ]
		.in( m_equipmentParameters.c_str() )
		.getValue(m_sevbusParameters);

	Interface::global().parameters[ Interface::ParamEqSevbusTempo ]
		.in( m_equipmentParameters.c_str() )
		.getValue(m_sevbusWait);

	return true;
}

void Equipment::renameTo( const EquipmentId& id )
{
	newId = id;
	m_renamed = true;
}

void Equipment::renameOk()
{
	m_renamed = false;
	const_cast<EquipmentId&>(id) = newId;
	updateEquipmentAddress( id.equipmentAddress );
	newId = EquipmentId();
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

	DevIOParameter localStationNrParam =
		Interface::global().parameters[ Interface::ParamAdrMod ]
		.in( address.c_str() );
	if ( localStationNrParam.isSet() )
	{
		localStationNrParam.getValue( m_localStationNr );
	}

	DevIOParameter idCode1Param =
		Interface::global().parameters[ Interface::ParamAdrId1 ]
		.in( address.c_str() );
	if ( idCode1Param.isSet() )
	{
		idCode1Param.getValue( m_identCode1 );
	}

	DevIOParameter idCode2Param =
		Interface::global().parameters[ Interface::ParamAdrId2 ]
		.in( address.c_str() );
	if ( idCode1Param.isSet() )
	{
		idCode2Param.getValue( m_identCode2 );
	}
}

void Equipment::startTimer(unsigned long delay)
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Waiting %d ms in Equipment(%s)")
		% delay
		% id;

	m_timer.start(delay);
}

void Equipment::stopTimer()
{
	m_timer.stop();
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

void Equipment::processEvent(const EventTimerEquipment & event)
{
	if ( !event.isGeneratedBy( m_timer ) && !event.isGeneratedBy( m_timerConnect ) ) return;

	processEventForEquipment( event, *this, m_actions, &Equipment::startNextAction );
}

void Equipment::processEvent(const EventModbus & event)
{
	processEventForEquipment( event, *this, m_actions, &Equipment::startNextAction );

	if(event.m_pModbusEvent->sStatus.usChannel != DEVIO_OK || event.m_pModbusEvent->sStatus.usEquipment == DEVIO_MAX_ECHANGES)
	{
		DevIOLnkDisconnect((PSZ) id.channelInterface.c_str(), (PSZ)m_equipmentCallAddress.c_str(), socket());

		DevIOReqUnsollicitedCall(	(PSZ)Interface::global().serverName().c_str(),
									DEVIO_RID_UNSOLLICITED_DISCONNECTION, 
									(PSZ)id.channelInterface.c_str(),
									(PSZ)id.channelAddress.c_str(),
									(PSZ)id.equipmentAddress.c_str(),
									"" );
	}
}

void Equipment::incomingConnection( bool )
{
	if ( Interface::global().connectTimeout() != 0 )
		m_timerConnect.start( Interface::global().connectTimeout() * 1000L );
	m_incomingConnection = true;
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

USHORT Equipment::writeAddress() const
{
	return 0x3000;
}

void Equipment::timerTimeout(const DevIOTimerEvent & event)
{
	Interface::global().eventManager.pushEvent(
		new EventTimerEquipment( id, event, EventTimerEquipment::TO_RESPONSE )
		);
}

void Equipment::timerConnect(const DevIOTimerEvent & event)
{
	Interface::global().eventManager.pushEvent(
		new EventTimerEquipment( id, event, EventTimerEquipment::TO_CONNECT )
		);
}

Equipment::VariableKind Equipment::decodeAddress( std::string address, USHORT &n )
{
	if ( address.length() <= 2 )
		return LAST_VARIABLE_KIND;

	VariableKind k = LAST_VARIABLE_KIND;
	if ( address[0] == 'T' )
	{
		switch ( address[1] )
		{
		case 'S':
				 if ( address.find("Alarm", 2) == 2 ) k = BOOL_ALARM;
			else if ( address.find("AbsAcq", 2) == 2 ) k = BOOL_NO_ACK;
			else if ( address.find("Desti", 2) == 2 ) k = BOOL_ACK_DEST;
			else if ( address.find("Distant", 2) == 2 ) k = BOOL_ACK_REMOTE;
			else if ( address.find("Local", 2) == 2 ) k = BOOL_ACK_LOCAL;
			else if ( address.find("Neutral", 2) == 2 ) k = BOOL_NEUTRAL;
			else if ( address.find("Interv", 2) == 2 ) k = BOOL_INTERV;
			else if ( address.find("Inhib", 2) == 2 ) k = BOOL_INHIBIT;
			else if ( address.find("Unit", 2) == 2 ) k = BOOL_ACK_UNIT;
			else if ( address.find("Valid", 2) == 2 ) k = BOOL_VALID;
			else k = BOOL_INPUT;
			break;
		case 'M': k = WORD_INPUT; break;
		case 'L': k = DWORD_INPUT; break;
		case 'C': k = BOOL_OUTPUT; break;
		case 'R': k = WORD_OUTPUT; break;
		}
	}
	else if ( address[0] == 'C' )
	{
		switch ( address[1] )
		{
		case 'I': k = INTERNAL_COMMAND; break;
		}
	}
	else if ( address[0] == 'S' ) // SEVBUS
	{
		switch ( address[1] )
		{
		case 'U': k = SEVBUS_PARAMS_1; break;
		case 'u': k = SEVBUS_PARAMS_2; break;
		case 'L': k = SEVBUS_LOW_THRESHOLD; break;
		case 'H': k = SEVBUS_HIGH_THRESHOLD; break;
		case 'D': k = SEVBUS_DELTA_MEMO; break;
		case 'M': k = SEVBUS_PRE_LOW_THRESHOLD; break;
		case 'I': k = SEVBUS_PRE_HIGH_THRESHOLD; break;
		case 'G': k = SEVBUS_GRADIENT; break;
		}
	}
	else if ( address[0] == 'V' ) // SEVBUS
	{
		switch ( address[1] )
		{
		case 'H':
			switch (address[2])
			{
			case 'C': k = SEVBUS_VOL_HOURLY_CURRENT; break;
			case 'P': k = SEVBUS_VOL_HOURLY_PREV; break;
			}
			break;
		case 'D':
			switch (address[2])
			{
			case 'C': k = SEVBUS_VOL_DAILY_CURRENT; break;
			case 'P': k = SEVBUS_VOL_DAILY_PREV; break;
			}
			break;
		case 'M':
			switch (address[2])
			{
			case 'C': k = SEVBUS_VOL_MONTHLY_CURRENT; break;
			case 'P': k = SEVBUS_VOL_MONTHLY_PREV; break;
			}
			break;
		}
	}

	if ( k != LAST_VARIABLE_KIND )
	{
		size_t p = address.find_first_of( "0123456789" );
		if ( p != std::string::npos )
		{
			std::istringstream is( address.c_str() + p );
			is >> n;
		}
		else
		{
			n = (USHORT)-1;
		}
	}

	return k;
}

int Equipment::decodeHistoAddress( std::string address, USHORT &n, std::string &block )
{
	std::string::size_type p = address.find( '[' );
	if ( p == std::string::npos )
		return LAST_VARIABLE_KIND;
	address.erase( 0, p+1 );

	p = address.find( "][" );
	if ( p == std::string::npos )
		return LAST_VARIABLE_KIND;
	block = address.substr( 0, p );
	address.erase( 0, p + 2 );

	p = address.find( "]" );
	if ( p == std::string::npos )
		return LAST_VARIABLE_KIND;
	address.erase( p );

	if ( address.length() <= 2 )
		return LAST_VARIABLE_KIND;

	int k = LAST_VARIABLE_KIND;
	if ( address[0] == 'T' )
	{
		switch ( address[1] )
		{
		case 'S': k = BOOL_INPUT; break;
		case 'M': k = WORD_INPUT; break;
		case 'L': k = DWORD_INPUT; break;
		case 'C': k = BOOL_OUTPUT; break;
		case 'R': k = WORD_OUTPUT; break;
		}
	}

	if ( k != LAST_VARIABLE_KIND )
	{
		std::istringstream is( address.c_str() + 2 );
		if ( k == BOOL_INPUT && address.find( "TSAlarm" ) == 0 )
		{
			k = BOOL_ALARM;
			is.str( address.c_str() + 7 );
		}
		bool summary = false;
		if ( k == WORD_INPUT || k == DWORD_INPUT )
		{
			USHORT sn;
			SummaryVariableKind sk = decodeSummaryAddress( address, sn );
			if (sk != LAST_SUMMARY_VARIABLE_KIND )
			{
				k = sk;
				n = sn;
				summary = true;
			}
		}
		if (!summary)
			is >> n;
	}

	return k;
}

Equipment::SummaryVariableKind Equipment::decodeSummaryAddress( std::string address, USHORT &n )
{
	if ( address.length() < 2 )
		return LAST_SUMMARY_VARIABLE_KIND;

	if ( address[0] != 'T' && address[0] != 'V' )
		return LAST_SUMMARY_VARIABLE_KIND;

	if ( address[0] == 'V' && address.length() > 4 )
	{
		SummaryVariableKind base = FLOAT_ECVAP_HOURLY;
		switch (address[1])
		{
		case 'H': base = FLOAT_ECVAP_HOURLY; break;
		case 'D': base = FLOAT_ECVAP_DAILY; break;
		case 'M': base = FLOAT_ECVAP_MONTHLY; break;
		default: return LAST_SUMMARY_VARIABLE_KIND;
		}

		USHORT oldn = n;
		n = atoi(address.c_str() + 4);

		std::string kind = address.substr(2, 2);
		if (kind == "AP")
			return (SummaryVariableKind)(base + FLOAT_ECVAP_HOURLY - FLOAT_ECVAP_HOURLY);
		else if (kind == "AT")
			return (SummaryVariableKind)(base + FLOAT_ECVAT_HOURLY - FLOAT_ECVAP_HOURLY);
		else if (kind == "MV")
			return (SummaryVariableKind)(base + FLOAT_ECVMV_HOURLY - FLOAT_ECVAP_HOURLY);
		else if (kind == "BV")
			return (SummaryVariableKind)(base + FLOAT_ECVBV_HOURLY - FLOAT_ECVAP_HOURLY);
		else if (kind == "MA")
			return (SummaryVariableKind)(base + FLOAT_ECVMA_HOURLY - FLOAT_ECVAP_HOURLY);
		else if (kind == "BA")
			return (SummaryVariableKind)(base + FLOAT_ECVBA_HOURLY - FLOAT_ECVAP_HOURLY);
		else if (kind == "MI")
			return (SummaryVariableKind)(base + DOUBLE_ECVMI_HOURLY - FLOAT_ECVAP_HOURLY);
		else if (kind == "BI")
			return (SummaryVariableKind)(base + DOUBLE_ECVBI_HOURLY - FLOAT_ECVAP_HOURLY);
		else if (kind == "MJ")
			return (SummaryVariableKind)(base + DOUBLE_ECVMJ_HOURLY - FLOAT_ECVAP_HOURLY);
		else if (kind == "BJ")
			return (SummaryVariableKind)(base + DOUBLE_ECVBJ_HOURLY - FLOAT_ECVAP_HOURLY);
		else if (kind == "TA")
			return (SummaryVariableKind)(base + WORD_ECVTA_HOURLY - FLOAT_ECVAP_HOURLY);

		n = oldn;
		return LAST_SUMMARY_VARIABLE_KIND;
	}

	Equipment::SummaryVariableKind t = LAST_SUMMARY_VARIABLE_KIND;

	switch ( address[1] )
	{
	case 'M':
		if ( address.find("TMMoyH") == 0 )
			t = WORD_INPUT_AVERAGE_HOURLY;
		else if ( address.find("TMMinH") == 0 )
			t = WORD_INPUT_MIN_HOURLY;
		else if ( address.find("TMMaxH") == 0 )
			t = WORD_INPUT_MAX_HOURLY;
		else if ( address.find("TMMoy") == 0 )
			t = WORD_INPUT_AVERAGE;
		else if ( address.find("TMMin") == 0 )
			t = WORD_INPUT_MIN;
		else if ( address.find("TMMax") == 0 )
			t = WORD_INPUT_MAX;
		else
			t = LAST_SUMMARY_VARIABLE_KIND;
		break;
	case 'L':
		if ( address.find("TLHPtH") == 0 )
			t = DWORD_INPUT_ON_PEAK_HOURLY;
		else if ( address.find("TLHCH") == 0 )
			t = DWORD_INPUT_OFF_PEAK_HOURLY;
		else if ( address.find("TLHPlH") == 0 )
			t = DWORD_INPUT_STANDARD_HOURLY;
		else if ( address.find("TLHPt") == 0 )
			t = DWORD_INPUT_ON_PEAK;
		else if ( address.find("TLHC") == 0 )
			t = DWORD_INPUT_OFF_PEAK;
		else if ( address.find("TLHPl") == 0 )
			t = DWORD_INPUT_STANDARD;
		else if ( address.find("TLIdx") == 0 )
			t = DWORD_INPUT_INDEX;
		else if ( address.find("TL") == 0 )
			t = DWORD_INPUT_HOLD;
		else 
			t = LAST_SUMMARY_VARIABLE_KIND;
		break;
	case 'S':
		if ( address.find("TSEvt") == 0 )
			t = BOOL_INPUT_EVT_COUNT;
		else if ( address.find("TSDur") == 0 )
			t = BOOL_INPUT_DURATION;
		else
			t = LAST_SUMMARY_VARIABLE_KIND;
		break;
	default:
		t = LAST_SUMMARY_VARIABLE_KIND;
	}

	size_t p = 0;
	switch (t)
	{
	case WORD_INPUT_AVERAGE: p = 5; break;
	case WORD_INPUT_MIN: p = 5; break;
	case WORD_INPUT_MAX: p = 5; break;
	case WORD_INPUT_AVERAGE_HOURLY: p = 6; break;
	case WORD_INPUT_MIN_HOURLY: p = 6; break;
	case WORD_INPUT_MAX_HOURLY: p = 6; break;
	case DWORD_INPUT_HOLD: p = 2; break;
	case DWORD_INPUT_ON_PEAK: p = 5; break;
	case DWORD_INPUT_OFF_PEAK: p = 4; break;
	case DWORD_INPUT_STANDARD: p = 5; break;
	case DWORD_INPUT_INDEX: p = 5; break;
	case DWORD_INPUT_ON_PEAK_HOURLY: p = 6; break;
	case DWORD_INPUT_OFF_PEAK_HOURLY: p = 6; break;
	case DWORD_INPUT_STANDARD_HOURLY: p = 6; break;
	case BOOL_INPUT_EVT_COUNT: p = 5; break;
	case BOOL_INPUT_DURATION: p = 5; break;
	}

	if (p != 0)
		n = atoi(address.c_str() + p);

	return t;
}

std::string Equipment::formatLacbusAddress(USHORT address, bool analog, bool output)
{
	std::ostringstream ssReturn;
	ssReturn << ( analog ? 'A' : 'D' ) << ( output ? 'O' : 'I' ) << address;
	return ssReturn.str();
}

std::string Equipment::formatSummaryAddress(SummaryVariableKind k, USHORT n)
{
	std::ostringstream oss;
	oss << n;
	switch (k)
	{
	case WORD_INPUT_AVERAGE: return std::string("TMMoy") + oss.str();
	case WORD_INPUT_MIN: return std::string("TMMin") + oss.str();
	case WORD_INPUT_MAX: return std::string("TMMax") + oss.str();
	case WORD_INPUT_AVERAGE_HOURLY: return std::string("TMMoyH") + oss.str();
	case WORD_INPUT_MIN_HOURLY: return std::string("TMMinH") + oss.str();
	case WORD_INPUT_MAX_HOURLY: return std::string("TMMaxH") + oss.str();
	case DWORD_INPUT_HOLD: return std::string("TL") + oss.str();
	case DWORD_INPUT_INDEX: return std::string("TLIdx") + oss.str();
	case DWORD_INPUT_ON_PEAK: return std::string("TLHPt") + oss.str();
	case DWORD_INPUT_OFF_PEAK: return std::string("TLHC") + oss.str();
	case DWORD_INPUT_STANDARD: return std::string("TLHPl") + oss.str();
	case DWORD_INPUT_ON_PEAK_HOURLY: return std::string("TLHPtH") + oss.str();
	case DWORD_INPUT_OFF_PEAK_HOURLY: return std::string("TLHCH") + oss.str();
	case DWORD_INPUT_STANDARD_HOURLY: return std::string("TLHPlH") + oss.str();
	case BOOL_INPUT_EVT_COUNT: return std::string("TSEvt") + oss.str();
	case BOOL_INPUT_DURATION: return std::string("TSDur") + oss.str();
	}

	return "";
}

void Equipment::sendUnsolicitedControlTable()
{
	PDEVIO_SRV_READ unsolicitedData;
	int nbData = 13;
	int nbExtraData = 24;
	nbData = 14;
	nbExtraData = 0;

	ULONG allocSize = sizeof( DEVIO_SRV_READ ) + ( ( nbData - 1 ) * sizeof( DEVIO_SRV_OBJECT ) ) + nbExtraData;
	unsolicitedData = (PDEVIO_SRV_READ) DevIOMemAlloc( allocSize ); 

	if ( unsolicitedData )
	{
		memset(unsolicitedData,0,sizeof(DEVIO_SRV_READ));
		unsolicitedData->hEquipmentHandle = DEVIO_NO_HANDLE ;
		unsolicitedData->hBlocHandle = DEVIO_NO_HANDLE ;
		unsolicitedData->usNumberOfData = nbData;
		
		memcpy((PSZ)unsolicitedData->aucEquipmentAddress,id.equipmentAddress.c_str(),id.equipmentAddress.length());
		strcpy((PSZ)unsolicitedData->aucBlocAddress,"TC");
		unsolicitedData->usBlocTypeIO = DEVIO_INPUT;

		for ( int i = 0; i < nbData; i++ )
		{
			unsolicitedData->sObject[i].usTypeIO = DEVIO_INPUT;
			unsolicitedData->sObject[i].sTime = m_controlTableTime;
		}

		int n = 0;
		strcpy((PSZ)unsolicitedData->sObject[n].aucAddress , "NPL");
		unsolicitedData->sObject[n].usType = DEVIO_DATA_USHORT;
		unsolicitedData->sObject[n].sValue.us = m_controlTable.localStationNr;
		n += 1;
		
		strcpy((PSZ)unsolicitedData->sObject[n].aucAddress , "ID1");
		unsolicitedData->sObject[n].usType = DEVIO_DATA_USHORT;
		unsolicitedData->sObject[n].sValue.us = m_controlTable.id1;
		n += 1;

		strcpy((PSZ)unsolicitedData->sObject[n].aucAddress , "ID2");
		unsolicitedData->sObject[n].usType = DEVIO_DATA_USHORT;
		unsolicitedData->sObject[n].sValue.us = m_controlTable.id2;
		n += 1;

		strcpy((PSZ)unsolicitedData->sObject[n].aucAddress , "NBTS");
		unsolicitedData->sObject[n].usType = DEVIO_DATA_USHORT;
		unsolicitedData->sObject[n].sValue.us = m_controlTable.TSnumber;
		n += 1;

		strcpy((PSZ)unsolicitedData->sObject[n].aucAddress , "NBTM");
		unsolicitedData->sObject[n].usType = DEVIO_DATA_USHORT;
		unsolicitedData->sObject[n].sValue.us = m_controlTable.TMnumber;
		n += 1;

		strcpy((PSZ)unsolicitedData->sObject[n].aucAddress , "NBTL");
		unsolicitedData->sObject[n].usType = DEVIO_DATA_USHORT;
		unsolicitedData->sObject[n].sValue.us = m_controlTable.TLnumber;
		n += 1;

		strcpy((PSZ)unsolicitedData->sObject[n].aucAddress , "NBTC");
		unsolicitedData->sObject[n].usType = DEVIO_DATA_USHORT;
		unsolicitedData->sObject[n].sValue.us = m_controlTable.TCnumber;
		n += 1;

		strcpy((PSZ)unsolicitedData->sObject[n].aucAddress , "NBTR");
		unsolicitedData->sObject[n].usType = DEVIO_DATA_USHORT;
		unsolicitedData->sObject[n].sValue.us = m_controlTable.TRnumber;
		n += 1;

		strcpy((PSZ)unsolicitedData->sObject[n].aucAddress , "IS0");
		unsolicitedData->sObject[n].usType = DEVIO_DATA_BOOL;
		unsolicitedData->sObject[n].sValue.b = m_controlTable.noConfig ? TRUE:FALSE;
		n += 1;

		strcpy((PSZ)unsolicitedData->sObject[n].aucAddress , "IS1");
		unsolicitedData->sObject[n].usType = DEVIO_DATA_BOOL;
		unsolicitedData->sObject[n].sValue.b = m_controlTable.callOnAlarmPending ? TRUE:FALSE;
		n += 1;

		strcpy((PSZ)unsolicitedData->sObject[n].aucAddress , "IS2");
		unsolicitedData->sObject[n].usType = DEVIO_DATA_BOOL;
		unsolicitedData->sObject[n].sValue.b = m_controlTable.historicalDataBufferFull ? TRUE:FALSE;
		n += 1;

		strcpy((PSZ)unsolicitedData->sObject[n].aucAddress , "IS3");
		unsolicitedData->sObject[n].usType = DEVIO_DATA_BOOL;
		unsolicitedData->sObject[n].sValue.b = m_controlTable.moreHistoricalDataPresent ? TRUE:FALSE;
		n += 1;

		strcpy((PSZ)unsolicitedData->sObject[n].aucAddress , "IS4");
		unsolicitedData->sObject[n].usType = DEVIO_DATA_BOOL;
		unsolicitedData->sObject[n].sValue.b = m_controlTable.moreSummaryDataPresent ? TRUE:FALSE;
		n += 1;

		strcpy((PSZ)unsolicitedData->sObject[n].aucAddress , "IS5");
		unsolicitedData->sObject[n].usType = DEVIO_DATA_BOOL;
		unsolicitedData->sObject[n].sValue.b = m_controlTable.unackedAlarmPresent ? TRUE:FALSE;
		n += 1;

		// transmision des données vers le serveur
		DevIOReqSendL((PSZ)Interface::global().serverName().c_str(),
							(USHORT)DEVIO_RID_UNSOLLICITED_READ,
							(PVOID)unsolicitedData,
							allocSize,
							(USHORT)DEVIO_PRIORITY_MIDLE_HIGHT);
		DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, unsolicitedData);

		DevIOMemFree((PCHAR)unsolicitedData);
	}
}

void Equipment::setControlTable( const ControlTable &t )
{
	m_controlTable = t;
	resetUI_X_done();
	m_controlTableTime = DevIOTime::now();
}

void Equipment::setGenericFlag( const std::string &n, bool f )
{
	m_genericFlags[ n ] = f;
}

bool Equipment::getGenericFlag( const std::string &n )
{
	return m_genericFlags[ n ];
}

void Equipment::setStatus( USHORT s )
{
	m_status = s;
	if ( s != DEVIO_OK )
	{
		// Il faut provoquer la lecture de la TC (d'erreur) en cas d'erreur
		m_UI_I_done = true;
		m_UI_H_done = true;
		m_UI_B_done = true;
		m_UI_P_done = true;
	}
}

} }
