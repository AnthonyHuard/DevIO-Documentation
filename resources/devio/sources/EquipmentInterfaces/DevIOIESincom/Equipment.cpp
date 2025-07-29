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
   #pragma warning( disable : 4786 4275 4251 4503 )
#endif

#include "Equipment.h"
#include "Interface.h"
#include "EventTimerEquipment.h"
#include "RpcHost.h"
#include "ActionRpc.h"
#include "EventRpc.h"
#include "EventRpcComplete.h"
#include "ActionConnect.h"
#include "ActionDisconnect.h"
#include "Login.h"
#include <DevIOKitTrace.h>
#include <DevIoKitError.h>
#include <DevIoKitValue.h>

#include <boost/regex.hpp>
#include <sys/stat.h>
#include <fstream>

namespace DevIO { namespace Sincom {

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
		Action::Result result = m_actions.front()->processEvent( event );
		if ( result == Action::StillActive )
		{
			// L'action se poursuivra à la réception du prochain évenement
			return;
		}

		m_actions.front()->traceEnd( result );
	}
	catch ( ServNT::Error & e )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error while processing event for Equipment(%s)\n %s")
			% equipment.id
			% e;

		// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
		m_actions.front()->cleanAction();
	}

	// L'action est terminée. Dépiler l'action.
	m_actions.pop();

	// Commencer l'action suivante
	(equipment.*startNextAction)();
}


Equipment::Equipment(const EquipmentId & aId)
	: id( aId )
	, m_connected( false )
	, m_incomingConnection( false )
	, m_wantToStop( false )
	, m_lastPeriodic( -1 )
	, m_status( DEVIO_NO_OK )
	, m_bound( false )
	, m_nextOrderNumber( 0 )
	, m_requestPendingAlarms( false )
	, m_FtpOk( Interface::global().ftpOk() )
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n Equipment(%s): constructor called")
		% id;

	boost::smatch mr;
	if ( boost::regex_match( aId.equipmentCallAddress , mr, boost::regex("-TCP S ([^ ]+) ([0-9]+)") ) ||
		 boost::regex_match( aId.equipmentCallAddress , mr, boost::regex("([^ ]+):([0-9]+)") ) )
	{
		m_machineHostname = std::string( mr[1].first, mr[1].second );
		m_port = std::string( mr[2].first, mr[2].second );
	}

	RpcHost::host.initialize();

	m_timerConnect.setCallBack(this, &Equipment::timerConnect);
}

Equipment::~Equipment()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n Equipment(%s): destructor called")
		% id;

	while ( !m_actions.empty() )
	{
		m_actions.front()->cleanAction();
		m_actions.pop();
	}

	RpcHost::host.uninitialize();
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
	if ( machineHostname().empty() || port().empty() || !setEquipmentParameters(connectRequest) )
	{
		connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return;
	}

	if (bind())
	{
		connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
		setConnected(true);
	}
	else
	{
		connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
	}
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

	std::string vers;
	Interface::global().parameters[ Interface::ParamEqVersion ].in( m_equipmentParameters.c_str() ).getValue( vers );
	m_version = SoftwareVersion( vers );

	if (Interface::global().mainServer() || !Interface::global().parameters[ Interface::ParamEqFailoverHost ].in( m_equipmentParameters.c_str() ).isSet())
	{
		DevIOParameter nameParam;
		if ((nameParam = Interface::global().parameters[ Interface::ParamIeEqHostName ].in( m_equipmentParameters.c_str() )).isSet())
			nameParam.getValue( m_hostname );
		else
			m_hostname = Interface::global().hostName();
	}
	else
	{
		Interface::global().parameters[ Interface::ParamEqFailoverHost ].in( m_equipmentParameters.c_str() ).getValue( m_hostname );
	}

	m_timeout = connectRequest->sEquipment[0].ulTimeOut;
	if (m_timeout == 0)
		m_timeout = Interface::global().defaultTimeout();

	m_requestPendingAlarms = Interface::global().parameters[Interface::ParamEqRequestPendingAlarms].in( m_equipmentParameters.c_str() ).isSet();

	Interface::global().parameters[ Interface::ParamIeEqPutDirectory ].in( m_equipmentParameters.c_str() ).getValue( m_putDirectory );
	if (m_putDirectory.empty())
		m_putDirectory = Interface::global().putDirectory();

	Interface::global().parameters[ Interface::ParamIeEqGetDirectory ].in( m_equipmentParameters.c_str() ).getValue( m_getDirectory );
	if (m_getDirectory.empty())
		m_getDirectory = Interface::global().getDirectory();

	Interface::global().parameters[ Interface::ParamEqPathAlarms ].in( m_equipmentParameters.c_str() ).getValue( m_alarmsPath );

	std::string userDomainName = (PCSTR) connectRequest->sEquipment[0].aucUser;
	size_t pos;
	if ((pos = userDomainName.find('\\')) != std::string::npos)
	{
		m_loginfo.userName = userDomainName.substr(pos + 1);
		m_loginfo.domain = userDomainName.substr(0, pos);
	}
	else
	{
		m_loginfo.userName = userDomainName;
		m_loginfo.domain = "";
	}
	//*** Login params userName & pwd
	m_loginfo.loginDefault = m_loginfo.userName.length() == 0;
	m_loginfo.passwordBase64 = (PCSTR) connectRequest->sEquipment[0].aucPassword;
	m_PrvKeyFile = Interface::global().PRVKfile();
	m_PubKeyFile = Interface::global().PUBKfile();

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
		catch ( ServNT::Error & e )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error while processing event for Equipment(%s)\n %s")
				% id
				% e;

			// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
			m_actions.front()->cleanAction();
		}

		// L'action est terminée. Dépiler l'action, avant de commencer l'action suivante.
		m_actions.pop();
	}
}

bool Equipment::isUnneeded() const
{
	return !m_connected && m_actions.empty();
}

void Equipment::processEvent(const EventTimerEquipment & event)
{
	processEventForEquipment( event, *this, m_actions, &Equipment::startNextAction );
}

void Equipment::processEvent(const EventRpc & event)
{
	processEventForEquipment( event, *this, m_actions, &Equipment::startNextAction );
}

void Equipment::processEvent(const EventRpcComplete & event)
{
	processEventForEquipment( event, *this, m_actions, &Equipment::startNextAction );
}

void Equipment::processEvent(const EventReadWriteData & event)
{
	processEventForEquipment( event, *this, m_actions, &Equipment::startNextAction );
}


void Equipment::recordAlarmNumbers(PDEVIO_SRV_WRITE request)
{
	std::string possibleAlarms;
	for (int i = 0; i < request->usNumberOfData; ++i)
	{
		std::string address( (PSZ)request->sObject[i].aucAddress );
		if (address.find("ALARM_") != 0)
			continue;

		address.erase(0, 6);
		std::istringstream iss(address);
		long number;
		iss >> number;
		if (iss.fail() || !iss.eof())
			continue;

		if (!possibleAlarms.empty())
			possibleAlarms += ", ";
		possibleAlarms += address;
		m_alarmNumbers.insert( number );
	}

	if (!possibleAlarms.empty())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n Equipment(%s) - possible alarms : %s")
					% id
					% possibleAlarms;
	}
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

long Equipment::parseInt(const std::string& value)
{
	long v;
	std::istringstream iss( value );
	iss >> v;
	return v;
}

time_t Equipment::parseDate(const std::string& value)
{
	std::istringstream iss(value);
	USHORT annee, mois = 0, jour, heure, minute, seconde;
	char c1, c2, c4, c5;
	iss >> annee >> c1>> mois >> c2>> jour >> heure >> c4>> minute >> c5>> seconde;
	if (c1 != '.' || c2 != '.' || c4 != ':' || c5 != ':')
		return 0;

	if (mois < 1 && mois > 12)
		return 0;

	tm sTm;
	sTm.tm_year	= annee - 1900;
	sTm.tm_mon	= mois - 1;
	sTm.tm_mday	= jour;
	sTm.tm_hour	= heure;
	sTm.tm_min	= minute;
	sTm.tm_sec	= seconde;
	sTm.tm_isdst = -1;

	return mktime( &sTm );
}

void Equipment::processUnsolicited(const EventRpc & event)
{
	if (event.m_kind == EventRpc::EndOfRead)
		processUnsolicitedEndOfRead(event);
	else if (event.m_kind == EventRpc::Report)
		processAlarmReport(event);
	else if (event.m_kind == EventRpc::MachineStatus)
		processUnsolicitedMachineStatus(event);
}

void Equipment::processUnsolicitedEndOfRead(const EventRpc & event)
{
	std::vector<std::string> values;
	Equipment::tokenize(values, event.m_varData, '|');
	_DEVIO_TIME now;
	DevIOGetTime( &now );

	for (unsigned short i = 0; i < values.size(); ++i)
	{
		if (values[i].empty())
			continue;

		std::string position = DevIO::kit::FormatedString("%s/%d") % event.m_varSet % i;

		unsigned long allocatedSize = sizeof DEVIO_SRV_READ;
		PDEVIO_SRV_READ psSrvRead = (PDEVIO_SRV_READ)DevIOMemAlloc(allocatedSize);
		memset( psSrvRead, 0, sizeof DEVIO_SRV_READ );

		psSrvRead->sHeader.usAcces				= DEVIO_ASYNCHRONE;
		psSrvRead->sHeader.sStatus.usEquipment	= DEVIO_OK;
		psSrvRead->hEquipmentHandle				= DEVIO_NO_HANDLE;
		psSrvRead->hBlocHandle					= DEVIO_NO_HANDLE;
		psSrvRead->sHeader.sPassport.ulNumBloc	= DEVIO_UNSIGNIFIANT;
		psSrvRead->usNumberOfData = 1;
		strcpy( (PSZ)psSrvRead->aucEquipmentAddress, event.m_machine.c_str() );

		psSrvRead->sObject[0].usState = DEVIO_OK;
		strcpy( (PSZ)psSrvRead->sObject[0].aucAddress, position.c_str() );
		psSrvRead->sObject[0].sTime = now;
		psSrvRead->sObject[0].usTypeIO = DEVIO_INPUT;

		bool ok = false;
		if (!ok)
		{
			DevIO::kit::AutoValue test( static_cast<e_DEVIO_Objects>(DEVIO_DATA_LONG) );
			USHORT status = test << values[i];
			if (status == DEVIO_OK)
			{
				psSrvRead->sObject[0].sValue.l = test.value().l;
				psSrvRead->sObject[0].usType = DEVIO_OBJECTS_INTEGER;
				ok = true;
			}
		}
		if (!ok)
		{
			DevIO::kit::AutoValue test( static_cast<e_DEVIO_Objects>(DEVIO_DATA_DOUBLE) );
			USHORT status = test << values[i];
			if (status == DEVIO_OK)
			{
				psSrvRead->sObject[0].sValue.d = test.value().d;
				psSrvRead->sObject[0].usType = DEVIO_OBJECTS_REAL;
				ok = true;
			}
		}
		if (!ok)
		{
			DevIO::kit::AutoValue test( static_cast<e_DEVIO_Objects>(DEVIO_DATA_ARRAY), 1024, DEVIO_DATA_UINT );
			USHORT status = test << values[i];
			if (status == DEVIO_OK)
			{
				psSrvRead->sObject[0].sValue.sBuffer = test.value().sBuffer;
				psSrvRead->sObject[0].usType = DEVIO_OBJECTS_ARRAY;

				allocatedSize = sizeof DEVIO_SRV_READ + psSrvRead->sObject[0].sValue.sBuffer.usLengthMax;
				psSrvRead = (PDEVIO_SRV_READ)DevIOMemReAlloc(psSrvRead, allocatedSize);
				psSrvRead->sObject[0].sValue.sBuffer.pvData = psSrvRead + 1;

				memcpy(psSrvRead->sObject[0].sValue.sBuffer.pvData, test.value().sBuffer.pvData, psSrvRead->sObject[0].sValue.sBuffer.usLength);

				ok = true;
			}
		}
		if (!ok)
		{
			DevIO::kit::AutoValue test( static_cast<e_DEVIO_Objects>(DEVIO_DATA_ARRAY), 1024, DEVIO_DATA_DOUBLE );
			USHORT status = test << values[i];
			if (status == DEVIO_OK)
			{
				psSrvRead->sObject[0].sValue.sBuffer = test.value().sBuffer;
				psSrvRead->sObject[0].usType = DEVIO_OBJECTS_ARRAY;

				allocatedSize = sizeof DEVIO_SRV_READ + psSrvRead->sObject[0].sValue.sBuffer.usLengthMax;
				psSrvRead = (PDEVIO_SRV_READ)DevIOMemReAlloc(psSrvRead, allocatedSize);
				psSrvRead->sObject[0].sValue.sBuffer.pvData = psSrvRead + 1;

				memcpy(psSrvRead->sObject[0].sValue.sBuffer.pvData, test.value().sBuffer.pvData, psSrvRead->sObject[0].sValue.sBuffer.usLength);

				ok = true;
			}
		}
		if (!ok)
		{
			allocatedSize = sizeof DEVIO_SRV_READ + 2 * values[i].size() + 2;
			psSrvRead = (PDEVIO_SRV_READ)DevIOMemReAlloc(psSrvRead, allocatedSize); // prévoir de la place pour une conversion dans l'API
			psSrvRead->sObject[0].sValue.sBuffer.pvData = psSrvRead + 1;
			psSrvRead->sObject[0].sValue.sBuffer.usLengthMax = static_cast<USHORT>(2 * values[i].size());
			psSrvRead->sObject[0].sValue.sBuffer.usLength = static_cast<USHORT>(values[i].size());
			psSrvRead->sObject[0].sValue.sBuffer.usObjectType = DEVIO_DATA_CHAR;
			strcpy((PSZ)psSrvRead->sObject[0].sValue.sBuffer.pvData, values[i].c_str());
			psSrvRead->sObject[0].usType = DEVIO_OBJECTS_ARRAY;
		}

		DevIOReqSendL( (PSZ) Interface::global().serverName().c_str(),
						DEVIO_RID_UNSOLLICITED_READ,
						psSrvRead,
						allocatedSize,
						DEVIO_PRIORITY_MIDDLE_HIGH
						);

		DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, psSrvRead);

		DevIOMemFree( (PCHAR)psSrvRead );
	}
}

void Equipment::processAlarmLine(boost::shared_array<char>& fileData, int i, int useableLineSize, AlarmMap& alarmMap)
{
	std::string line = std::string(&fileData[i], useableLineSize);

	std::vector<std::string> fields;
	tokenize(fields, line, '#');
	if (fields.size() <= 6)
		return;

	std::string& alarmNo = fields[0];
	AlarmMap::iterator r;
	if (( r = alarmMap.find( parseInt(alarmNo) )) == alarmMap.end() )
		return;

	std::string& message = fields[2];
	std::string& timestamp = fields[3];
	std::string& index = fields[5];
	std::string& status = fields[6];

	if (status == "NEW" && (r->second.status == 'C' || r->second.status == 'S'))
	{
		r->second.message = message;
	}
	else if (status == "NULL" && r->second.status == 'G')
	{
		r->second.message = message;
	}
}

void Equipment::processAlarmReport(const EventRpc & event)
{
	_DEVIO_TIME now;
	DevIOGetTime( &now );

	for (unsigned short i = 0; i < 10; ++i)
	{
		DEVIO_SRV_READ sSrvRead;
		memset( &sSrvRead, 0, sizeof DEVIO_SRV_READ );

		sSrvRead.sHeader.usAcces				= DEVIO_ASYNCHRONE;
		sSrvRead.sHeader.sStatus.usEquipment	= DEVIO_OK;
		sSrvRead.hEquipmentHandle				= DEVIO_NO_HANDLE;
		sSrvRead.hBlocHandle					= DEVIO_NO_HANDLE;
		sSrvRead.sHeader.sPassport.ulNumBloc	= DEVIO_UNSIGNIFIANT;
		sSrvRead.usNumberOfData = 1;
		strcpy( (PSZ)sSrvRead.aucEquipmentAddress, event.m_machine.c_str() );

		sSrvRead.sObject[0].usState = DEVIO_OK;
		if ( event.m_flag[i] == 'C' || event.m_flag[i] == 'S' )
			strcpy( (PSZ)sSrvRead.sObject[0].aucAddress, "ALARM_ON" );
		else if ( event.m_flag[i] == 'G' )
			strcpy( (PSZ)sSrvRead.sObject[0].aucAddress, "ALARM_OFF" );
		else if ( event.m_flag[i] == 'L' )
			strcpy( (PSZ)sSrvRead.sObject[0].aucAddress, "ALARM_ALL_OFF" );
		else
			continue;

		sSrvRead.sObject[0].sTime = now;
		sSrvRead.sObject[0].usTypeIO = DEVIO_INPUT;

		sSrvRead.sObject[0].sValue.l = event.m_number[i];
		sSrvRead.sObject[0].usType = DEVIO_OBJECTS_INTEGER;

		DevIOReqSendL( (PSZ) Interface::global().serverName().c_str(),
						DEVIO_RID_UNSOLLICITED_READ,
						&sSrvRead,
						sizeof sSrvRead,
						DEVIO_PRIORITY_MIDDLE_HIGH
						);

		DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, &sSrvRead);

		m_alarmMap[ event.m_number[i] ].newAlarm = true;
		m_alarmMap[ event.m_number[i] ].status = event.m_flag[i];
		m_alarmMap[ event.m_number[i] ].timestamp = event.m_time[i];

		if (m_alarmNumbers.find(event.m_number[i]) == m_alarmNumbers.end() || event.m_flag[i] == 'L')
			continue;

		memset( &sSrvRead, 0, sizeof DEVIO_SRV_READ );

		sSrvRead.sHeader.usAcces				= DEVIO_ASYNCHRONE;
		sSrvRead.sHeader.sStatus.usEquipment	= DEVIO_OK;
		sSrvRead.hEquipmentHandle				= DEVIO_NO_HANDLE;
		sSrvRead.hBlocHandle					= DEVIO_NO_HANDLE;
		sSrvRead.sHeader.sPassport.ulNumBloc	= DEVIO_UNSIGNIFIANT;
		sSrvRead.usNumberOfData = 1;
		strcpy( (PSZ)sSrvRead.aucEquipmentAddress, event.m_machine.c_str() );

		sSrvRead.sObject[0].usState = DEVIO_OK;

		sSrvRead.sObject[0].sTime = now;
		sSrvRead.sObject[0].usTypeIO = DEVIO_INPUT;

		sSrvRead.sObject[0].sValue.b = (event.m_flag[i] == 'C' || event.m_flag[i] == 'S');
		sSrvRead.sObject[0].usType = DEVIO_DATA_BOOL;
		strcpy( (PSZ)sSrvRead.sObject[0].aucAddress, DevIO::kit::FormatedString("ALARM_%s") % event.m_number[i] );

		DevIOReqSendL( (PSZ) Interface::global().serverName().c_str(),
						DEVIO_RID_UNSOLLICITED_READ,
						&sSrvRead,
						sizeof sSrvRead,
						DEVIO_PRIORITY_MIDDLE_HIGH
						);

		DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, &sSrvRead);
	}

	if (event.m_flag[0] == 'L')
	{
		for (AlarmMap::iterator ii = m_alarmMap.begin(); ii != m_alarmMap.end(); ++ii)
		{
			if ( ii->second.status == 'C' || ii->second.status == 'S' )
			{
				ii->second.newAlarm = true;
				ii->second.status = 'G';
				ii->second.timestamp = event.m_time[0];
			}

			if (m_alarmNumbers.find(ii->first) == m_alarmNumbers.end())
				continue;

			DEVIO_SRV_READ sSrvRead;
			memset( &sSrvRead, 0, sizeof DEVIO_SRV_READ );

			sSrvRead.sHeader.usAcces				= DEVIO_ASYNCHRONE;
			sSrvRead.sHeader.sStatus.usEquipment	= DEVIO_OK;
			sSrvRead.hEquipmentHandle				= DEVIO_NO_HANDLE;
			sSrvRead.hBlocHandle					= DEVIO_NO_HANDLE;
			sSrvRead.sHeader.sPassport.ulNumBloc	= DEVIO_UNSIGNIFIANT;
			sSrvRead.usNumberOfData = 1;
			strcpy( (PSZ)sSrvRead.aucEquipmentAddress, event.m_machine.c_str() );

			sSrvRead.sObject[0].usState = DEVIO_OK;

			sSrvRead.sObject[0].sTime = now;
			sSrvRead.sObject[0].usTypeIO = DEVIO_INPUT;

			sSrvRead.sObject[0].sValue.b = FALSE;
			sSrvRead.sObject[0].usType = DEVIO_DATA_BOOL;
			strcpy( (PSZ)sSrvRead.sObject[0].aucAddress, DevIO::kit::FormatedString("ALARM_%s") % ii->first );

			DevIOReqSendL( (PSZ) Interface::global().serverName().c_str(),
							DEVIO_RID_UNSOLLICITED_READ,
							&sSrvRead,
							sizeof sSrvRead,
							DEVIO_PRIORITY_MIDDLE_HIGH
							);

			DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, &sSrvRead);
		}
	}

	LogInfo loginfo = m_loginfo;
	std::string sharedFile = std::string( DevIO::kit::FormatedString("\\\\%s\\%s") % m_machineHostname % m_alarmsPath );
	if (m_alarmsPath.empty())
		return;

	size_t pos = sharedFile.find_last_of("\\/");
	if (pos != std::string::npos)
	{
		loginfo.sharedDirectory = sharedFile.substr(0, pos);
	}

	bool ok = true;

	Login login(id.equipmentAddress, loginfo);
	
	try {
		login.connect(m_session, Login::ForceNewLogin);
	}
	catch (ServNT::Error& e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Login::connect: connect error : %s")
			% e;
		ok = false;
	}

	while (ok && !m_alarmsPath.empty()) // 1 seule boucle, pour pouvoir utiliser break
	{
		struct stat fileInfos;
		stat(sharedFile.c_str(), &fileInfos);

		boost::shared_array<char> fileData( new char[fileInfos.st_size] );
		std::ifstream ifs( sharedFile.c_str(), std::ios::binary );
		if (!ifs)
			break;

		ifs.read(fileData.get(), fileInfos.st_size);
		if (!ifs)
		{
			ok = false;
			break;
		}

		int i = 0;
		bool hasCr = false;
		for (; i < fileInfos.st_size; ++i)
		{
			if (fileData[i] == '\r')
				hasCr = true;
			else if (fileData[i] == '\n')
				break;
		}

		int lineSize = i + 1;
		int useableLineSize = lineSize - (hasCr ? 2 : 1);


		if ((fileInfos.st_size % lineSize) != 0)
		{
			// problème de taille de fichier
			break;
		}


		int breakLine = -1;

		for (i = 0; i < fileInfos.st_size; i += lineSize)
		{
			if (fileData[i] == '+')
			{
				breakLine = i;
				break;
			}
		}

		int start =  ( breakLine != -1 ? breakLine + lineSize : 0 );
		int middle = ( breakLine != -1 ? 0 : fileInfos.st_size );
		int end =    ( breakLine != -1 ? breakLine : fileInfos.st_size );

		for ( i = start; i < fileInfos.st_size; i += lineSize )
		{
			processAlarmLine(fileData, i, useableLineSize, m_alarmMap);
		}
		for ( i = middle; i < end; i += lineSize )
		{
			processAlarmLine(fileData, i, useableLineSize, m_alarmMap);
		}

		break; // 1 seule boucle
	}

	for (AlarmMap::iterator ii = m_alarmMap.begin(); ii != m_alarmMap.end(); ++ii)
	{
		if (!ii->second.newAlarm)
			continue;

		USHORT usSeverity = ii->second.status == 'S' ? 900:
							ii->second.status == 'C' ? 500:
							ii->second.status == 'G' ? 0:
							0;

		if (!ok)
		{
			ii->second.message = std::string(DevIO::kit::FormatedString( "Alarm number %s received" ) % ii->first);
		}

		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s): Alarm(%s) : <%s>")
			% id
			% ii->second.status
			% ii->second.message;

		_DEVIO_TIME sTime;
		sTime.ulTimeT = static_cast<ULONG>(ii->second.timestamp);
		sTime.usMs = 0;
		DevIOReqUnsollicitedEvent(	(PSZ)Interface::global().serverName().c_str(), (PSZ)event.m_machine.c_str(), "", &sTime, usSeverity,
									3,
									DEVIO_DATA_ARRAY, DEVIO_DATA_CHAR, ii->second.message.size(), ii->second.message.c_str(),
									DEVIO_DATA_BOOL, (usSeverity != 0),
									DEVIO_DATA_ULONG, ii->first);
	}
}

void Equipment::processUnsolicitedMachineStatus(const EventRpc & event)
{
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

bool Equipment::bind()
{
	if ( !m_bound )
	{
		unsigned char *stringBinding;

		RPC_STATUS status = RpcStringBindingCompose(0,
													reinterpret_cast<unsigned char *>( "ncacn_ip_tcp" ),
													reinterpret_cast<unsigned char *>( const_cast<char *>(m_machineHostname.c_str()) ),
													reinterpret_cast<unsigned char *>( const_cast<char *>(m_port.c_str()) ),
													0,
													&stringBinding );

		if ( status != RPC_S_OK )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s): Erreur RpcStringBindingCompose(%s:%s)=%s, %s")
								% id
								% m_machineHostname
								% m_port
								% status
								% RpcHost::rpcErrorText(status);
		}
		else
		{
			status = RpcBindingFromStringBinding( stringBinding, &m_binding );

			if ( status != RPC_S_OK )
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s): Erreur RpcBindingFromStringBinding(%s:%s)=%s, %s")
									% id
									% m_machineHostname
									% m_port
									% status
									% RpcHost::rpcErrorText(status);
			}
			else
			{
				m_bound = true;
			}

			status = RpcStringFree( &stringBinding );

			if ( status != RPC_S_OK )
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s): Erreur RpcStringFree(%s:%s)=%s, %s")
									% id
									% m_machineHostname
									% m_port
									% status
									% RpcHost::rpcErrorText(status);
			}
		}
	}

	return m_bound;
}

bool Equipment::unbind()
{
	bool result = false;

	if ( !m_bound )
	{
		result = true;
	}
	else
	{
		RPC_STATUS status = RpcBindingFree( &m_binding );

		if ( status != RPC_S_OK )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s): Erreur RpcStringFree(%s:%s)=%s, %s")
								% id
								% m_machineHostname
								% m_port
								% status
								% RpcHost::rpcErrorText(status);
		}
		else
		{
			result = true;
		}

		m_bound = false;
	}

	return result;
}

RpcMachine::Ptr Equipment::getRpcMachine()
{
	return RpcHost::host.getMachine(m_version);
}

long Equipment::nextOrderNumber()
{
	if (m_nextOrderNumber >= 999)
		m_nextOrderNumber = 0;
	return ++m_nextOrderNumber;
}

RPC_BINDING_HANDLE Equipment::binding () const
{
	return m_binding;
}

} }
