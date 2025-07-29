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
#include "ActionGetControlTable.h"
#include "EventModbus.h"
#include "DevIOKitTrace.h"
#include "DevIOKitScrambleText.h"

namespace DevIO { namespace LacbusIE {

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

	equipment.keepAlive(true);
}


Equipment::Equipment(const EquipmentId & aId)
	: id( aId )
	, m_connected( false )
	, m_incomingConnection( false )
	, m_callBack(false)
	, m_wantToStop( false )
	, m_centralStation( 1 )
	, m_localStationNr( 254 ) // incoming call address
	, m_identCode1( 0 )
	, m_identCode2( 0 )
	, m_lacbus( false )
	, m_sofbus( false )
	, m_updateTime( false )
	, m_fullHisto( false )
	, m_ackAlarms( false )
	, m_discoverTC( false )
	, m_S500( false )
	, m_LS( false )
	, m_nolock( false )
	, m_UI_I_read( false )
	, m_UI_I_done( false )
	, m_UI_H_done( false )
	, m_UI_B_done( false )
	, m_UI_P_done( false )
	, m_status( DEVIO_NO_OK )
	, m_bIncorrectAddress(false)
	, m_serialNumberOldFormat(false)
	, m_renamed(false)
	, m_socket(0)
	, m_canSignalDisconnection(true)
	, m_keepAliveCounter(0)
	, m_addressVerified(false)
	, m_serialNumber(0)
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n Equipment(%s): constructor called")
		% id;

	m_centralStation = Interface::global().centralStation();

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

	m_serialNumberOldFormat = Interface::global().useSerialNumber() && id.equipmentAddress.length() < 15;

	m_timer.setCallBack(this, &Equipment::timerTimeout);
	m_timerConnect.setCallBack(this, &Equipment::timerConnect);
}

Equipment::~Equipment()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n Equipment(%s): destructor called (socket: %lu)")
		% id % m_socket;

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
		m_timerConnect.stop();
	m_connected = connected;
	if (!m_connected)
		m_addressVerified = false;
}

bool Equipment::verifySerialNumber(PBYTE d, size_t l) const
{
	unsigned __int64 received = 0;
	for (int i = 0; i < l; ++i)
		received = received * 256 + d[i];

	return verifySerialNumber(received);
}

bool Equipment::verifySerialNumber(unsigned __int64 sn) const
{
	size_t p;
	std::string address = id.equipmentAddress;
	while ((p = address.find('-')) != std::string::npos)
		address.erase(p, 1);
	unsigned __int64 adnum = _atoi64(address.c_str());

	return sn == adnum;
}

std::string Equipment::formatSerialNumber(PBYTE d, size_t l, bool old)
{
	unsigned __int64 received = 0;
	for (int i = 0; i < l; ++i)
		received = received * 256 + d[i];

	return old ? formatSerialNumberOldFormat(received) : formatSerialNumberNewFormat(received);
}

std::string Equipment::formatSerialNumber(unsigned __int64 v, bool old)
{
	return old ? formatSerialNumberOldFormat(v) : formatSerialNumberNewFormat(v);
}

std::string Equipment::formatSerialNumberOldFormat(unsigned __int64 v)
{
	char buffer[20];
	std::string sn(_i64toa(v, buffer, 10));
	if (sn.length() < 10)
		sn.insert(0, std::string(10-sn.length(), '0'));
	if (sn.length() > 5)
		sn.insert(sn.length() - 5, 1, '-');
	if (sn.length() > 9)
		sn.insert(sn.length() - 9, 1, '-');

	return sn;
}

std::string Equipment::formatSerialNumberNewFormat(unsigned __int64 v)
{
	char buffer[20];
	std::string sn(_i64toa(v, buffer, 10));
	if (sn.length() < 13)
		sn.insert(0, std::string(13-sn.length(), '0'));
	if (sn.length() > 6)
		sn.insert(sn.length() - 6, 1, '-');
	if (sn.length() > 11)
		sn.insert(sn.length() - 11, 1, '-');

	return sn;
}

std::string Equipment::formatEquipmentAddress() const
{
	if (Interface::global().useSerialNumber() && m_serialNumber != 0)
	{
		return formatSerialNumber(m_serialNumber, m_serialNumberOldFormat);
	}
	else if (!Interface::global().useSerialNumber())
	{
		std::ostringstream oss;
		oss << "-MOD " << controlTable().localStationNr << " -ID1 " << controlTable().id1 << " -ID2 " << controlTable().id2;
		return oss.str();
	}
	return "";
}

void Equipment::serialNumber(PBYTE d, size_t l)
{
	m_serialNumber = 0;
	for (int i = 0; i < l; ++i)
		m_serialNumber = m_serialNumber * 256 + d[i];
}

bool Equipment::disconnectionWaiting() const
{
	return m_wantToStop;
}

void Equipment::wantToStop()
{
	m_wantToStop = true;
}

std::string  Equipment::authenticationPWD()
{
	return m_authenticationPWD;
}

bool Equipment::needsAuthentication()
{
	return (isLacbus()&&(!m_authenticationPWD.empty()));
}


const std::string & Equipment::equipmentParameters() const
{
	return m_equipmentParameters;
}

bool Equipment::setEquipmentParameters(PDEVIO_SRV_IOCTRL_EQUIPMENT connectRequest)
{
	m_equipmentParameters = (PCSTR) connectRequest->sEquipment[0].aucParameters;

	char password[256];
	if (DevIOKitUnscrambleText64((PCSTR)connectRequest->sEquipment[0].aucPassword, password, sizeof password) == DEVIO_OK)
		m_authenticationPWD = password;
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n password Error");
	}

	if ( !m_authenticationPWD.empty() )
	{ 
		m_authenticationPWD += std::string( 12, ' ' );
		m_authenticationPWD.erase( 12 );

		m_authenticationPWD[0] += 0x03;
		m_authenticationPWD[1] += 0x06;
		m_authenticationPWD[2] += 0x04;
		m_authenticationPWD[3] += 0x02;
		m_authenticationPWD[4] += 0x01;
		m_authenticationPWD[5] += 0x05;
		m_authenticationPWD[6] += 0x03;
		m_authenticationPWD[7] += 0x06;
		m_authenticationPWD[8] += 0x04;
		m_authenticationPWD[9] += 0x02;
		m_authenticationPWD[10] += 0x01;
		m_authenticationPWD[11] += 0x05;
	}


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

	m_sofbus = Interface::global().parameters[ Interface::ParamIeEqSofbusPL ].in( m_equipmentParameters.c_str() ).isSet() ||
				Interface::global().sofbusPL();

	m_nolock = Interface::global().nolock() ||
				Interface::global().parameters[ Interface::ParamIeNoLock ]
					.in( m_equipmentParameters.c_str() ).isSet();

	if ( Interface::global().parameters[ Interface::ParamEqLacbusRTU ]
		.in( m_equipmentParameters.c_str() ).isSet() )
	{
		if ( !Interface::global().sofbusPLForced() )
		{
			m_lacbus = true;
			m_sofbus = false;
		}
		else
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad parameters: \"%s\" LACBUS_RTU not supported by this interface")
				% id
				% m_equipmentParameters;
			return false;
		}
	}
	else
	{
		m_lacbus = !m_sofbus;
	}

	m_updateTime = Interface::global().parameters[ Interface::ParamEqUpdateTime ]
		.in( m_equipmentParameters.c_str() ).isSet();

	m_fullHisto = Interface::global().parameters[ Interface::ParamEqFullHisto ]
		.in( m_equipmentParameters.c_str() ).isSet();

	m_ackAlarms = Interface::global().parameters[ Interface::ParamEqAcqAlarms ]
		.in( m_equipmentParameters.c_str() ).isSet();

	m_discoverTC = Interface::global().parameters[ Interface::ParamEqDiscoverTC ]
		.in( m_equipmentParameters.c_str() ).isSet();

	DevIOParameter eqptParam = Interface::global().parameters[ Interface::ParamEqEquipmentType ]
		.in( m_equipmentParameters.c_str() );
	if ( eqptParam.isSet() )
	{
		std::string type;
		if ( !eqptParam.getValue(type) || ( type != "S500" && type != "S50" && type != "LS" && type != "BOX" && type != "S10" && type != "S15" ) )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad parameters: \"%s\"")
				% id
				% m_equipmentParameters;
			return false;
		}
		m_S500 = ( type == "S500" );
		m_LS = ( type == "LS" );
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad parameters: \"%s\"")
			% id
			% m_equipmentParameters;
		return false;
	}

	return true;
}

void Equipment::renameTo(const EquipmentId& id)
{
	newId = id;
	m_renamed = true;
}

void Equipment::renameOk()
{
	m_renamed = false;
	const_cast<EquipmentId&>(id) = newId;
	updateEquipmentAddress(id.equipmentAddress);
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

	action->keepAlive();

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
	return 3000; //TODO: vérifier pour Lacbus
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
	else if ( address[0] == 'A' )
	{
		switch ( address[1] )
		{
		case 'I': k = ANALOG_INPUT; break;
		case 'O': k = ANALOG_OUTPUT; break;
		}
	}
	else if ( address[0] == 'D' )
	{
		switch ( address[1] )
		{
		case 'I': k = DIGITAL_INPUT; break;
		case 'O': k = DIGITAL_OUTPUT; break;
		}
	}
	else if ( address[0] == 'C' )
	{
		switch ( address[1] )
		{
		case 'I': k = INTERNAL_COMMAND; break;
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

Equipment::VariableKind Equipment::decodeHistoAddress( std::string address, USHORT &n, std::string &block )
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

	VariableKind k = LAST_VARIABLE_KIND;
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
	else if(address.find("DI") != std::string::npos)
		k = DIGITAL_INPUT;
	else if(address.find("DO") != std::string::npos)
		k = DIGITAL_OUTPUT;
	else if(address.find("AI") != std::string::npos)
		k = ANALOG_INPUT;
	else if(address.find("AO") != std::string::npos)
		k = ANALOG_OUTPUT;

	if ( k != LAST_VARIABLE_KIND )
	{
		std::istringstream is( address.c_str() + 2 );
		if ( k == BOOL_INPUT && address.find( "TSAlarm" ) == 0 )
		{
			k = BOOL_ALARM;
			is.str( address.c_str() + 7 );
		}
		if( k == DIGITAL_INPUT && address.find( "DIAlarm" ) == 0 )
		{
			k = DIGITAL_ALARM;
			is.str( address.c_str() + 7 );
		}
		is >> n;
	}

	return k;
}

Equipment::SummaryVariableKind Equipment::decodeSummaryAddress( std::string address, USHORT &n )
{
	if ( address.length() < 2 )
		return LAST_SUMMARY_VARIABLE_KIND;

	if ( address[0] != 'T' )
		return LAST_SUMMARY_VARIABLE_KIND;

	switch ( address[1] )
	{
	case 'M':
		if ( address == "TMMoy" )
			return WORD_INPUT_AVERAGE;
		else if ( address == "TMMin" )
			return WORD_INPUT_MIN;
		else if ( address == "TMMax" )
			return WORD_INPUT_MAX;
		else
			return LAST_SUMMARY_VARIABLE_KIND;
		break;
	case 'L':
		if ( address == "TL" )
			return DWORD_INPUT_HOLD;
		else if ( address == "TLHPt" )
			return DWORD_INPUT_ON_PEAK;
		else if ( address == "TLHC" )
			return DWORD_INPUT_OFF_PEAK;
		else if ( address == "TLHPl" )
			return DWORD_INPUT_STANDARD;
		else
			return LAST_SUMMARY_VARIABLE_KIND;
		break;
	case 'S':
		if ( address == "TSEvt" )
			return BOOL_INPUT_EVT_COUNT;
		else if ( address == "TSDur" )
			return BOOL_INPUT_DURATION;
		else
			return LAST_SUMMARY_VARIABLE_KIND;
		break;
	default:
		return LAST_SUMMARY_VARIABLE_KIND;
	}

	return LAST_SUMMARY_VARIABLE_KIND;
}

std::string Equipment::formatLacbusAddress(USHORT address, bool analog, bool output)
{
	std::ostringstream ssReturn;
	ssReturn << ( analog ? 'A' : 'D' ) << ( output ? 'O' : 'I' ) << address;
	return ssReturn.str();
}

void Equipment::sendUnsolicitedControlTable()
{
	PDEVIO_SRV_READ unsolicitedData;
	int nbData = 13;
	int nbExtraData = 24;
	if ( !isLacbus() )
	{
		nbData = 14;
		nbExtraData = 0;
	}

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

		if ( !isLacbus() )
		{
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
		}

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

		if ( isLacbus() )
		{
			strcpy((PSZ)unsolicitedData->sObject[n].aucAddress , "IS7");
			unsolicitedData->sObject[n].usType = DEVIO_DATA_BOOL;
			unsolicitedData->sObject[n].sValue.b = m_controlTable.moreConfigPresent ? TRUE:FALSE;
			n += 1;

			strcpy((PSZ)unsolicitedData->sObject[n].aucAddress , "IS8");
			unsolicitedData->sObject[n].usType = DEVIO_DATA_BOOL;
			unsolicitedData->sObject[n].sValue.b = m_controlTable.protocolSupported ? TRUE:FALSE;
			n += 1;

			strcpy((PSZ)unsolicitedData->sObject[n].aucAddress , "VPL");
			unsolicitedData->sObject[n].usType = DEVIO_DATA_UCHAR;
			unsolicitedData->sObject[n].sValue.uc = m_controlTable.versionLacbus;
			n += 1;

			strcpy((PSZ)unsolicitedData->sObject[n].aucAddress , "SNPL");
			unsolicitedData->sObject[n].usType = DEVIO_DATA_STRING;
			unsolicitedData->sObject[n].sValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
			unsolicitedData->sObject[n].sValue.sBuffer.usLength = 24; //12 wchar
			PUSHORT pusData = (PUSHORT)( (PBYTE)unsolicitedData + sizeof(DEVIO_SRV_READ) + ( ( nbData - 1 ) * sizeof(DEVIO_SRV_OBJECT) ) );
			unsolicitedData->sObject[n].sValue.sBuffer.pvData = pusData;
			n += 1;

			double serial = m_controlTable.localStationSN_0;
			serial = serial * 256. + m_controlTable.localStationSN_1;
			serial = serial * 256. + m_controlTable.localStationSN_2;
			serial = serial * 256. + m_controlTable.localStationSN_3;
			serial = serial * 256. + m_controlTable.localStationSN_4;
			std::ostringstream ssSN;
			ssSN << std::setprecision(10) << std::setfill('0') << std::setw(10) << serial;
			std::string SN = ssSN.str();

			// ok on stocke les octets du tableau derrière le HEADER et les objets
			*pusData++ = (USHORT)SN[0];
			*pusData++ = (USHORT)SN[1];
			*pusData++ = (USHORT) '-';
			*pusData++ = (USHORT)SN[2];
			*pusData++ = (USHORT)SN[3];
			*pusData++ = (USHORT)SN[4];
			*pusData++ = (USHORT) '-';
			*pusData++ = (USHORT)SN[5];
			*pusData++ = (USHORT)SN[6];
			*pusData++ = (USHORT)SN[7];
			*pusData++ = (USHORT)SN[8];
			*pusData++ = (USHORT)SN[9];
		}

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
	m_lacbus = m_controlTable.protocolSupported;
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
		m_UI_K_done = true;
	}
}

void Equipment::keepAlive(bool start)
{
	if (!start)
	{
		startAction(new ActionGetControlTable(*this));
		return;
	}

	if (m_actions.empty()
		&& Interface::global().keepAlivePeriod() != 0
		&& (Interface::global().keepAliveMax() == 0 || m_keepAliveCounter < Interface::global().keepAliveMax()))
		startTimer(1000 * Interface::global().keepAlivePeriod());
}

} }
