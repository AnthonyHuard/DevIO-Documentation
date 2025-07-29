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
   #pragma warning( disable : 4786 4275 4503 )
#endif
#include <sstream>
#include "Equipment.h"
#include "Error.h"
#include "Interface.h"
#include "DevIOKitTrace.h"
#include "DevIoKitTime.h"
#include "Tex.h"

namespace DevIO { namespace TexIE {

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
	, m_incomingConnection( false )
	, m_wantToStop( false )
	, m_localStationNr( 255 ) // incoming call address
	, m_updateTime( false )
	, m_fullHisto( false )
	, m_ackAlarms( false )
	, m_station_read( false )
	, m_status( DEVIO_NO_OK )
	, countRealTimeError(0)
	, countWriteError(0)
	, MakeWrite(false)
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n Equipment(%s): constructor called")
		% id;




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

void Equipment::setConnected(bool connected, bool stop)
{
	if ( stop )
		m_timerConnect.stop();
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


bool Equipment::needsAuthentication()
{
	return false;
}


const std::string & Equipment::equipmentParameters() const
{
	return m_equipmentParameters;
}

bool Equipment::setEquipmentParameters(PUCHAR pszEquipmentParameters)
{
	m_equipmentParameters = (PCSTR) pszEquipmentParameters;

	Interface::global().parameters[ Interface::ParamEqNumberOfSensors ]
		.in( m_equipmentParameters.c_str() ).getValue(m_sensorNumber);


	m_updateTime = Interface::global().parameters[ Interface::ParamEqUpdateTime ]
		.in( m_equipmentParameters.c_str() ).isSet();

	m_fullHisto = Interface::global().parameters[ Interface::ParamEqFullHisto ]
		.in( m_equipmentParameters.c_str() ).isSet();

	m_ackAlarms = Interface::global().parameters[ Interface::ParamEqAcqAlarms ]
		.in( m_equipmentParameters.c_str() ).isSet();

	

	return true;
}

extern std::string TEXAddress(unsigned int HEXaddress, int bitoffset = -1 );

void Equipment::sendUnsolicitedRefresh()
{
	PDEVIO_SRV_READ unsolicitedData;
	ULONG allocSize = sizeof( DEVIO_SRV_READ );
	unsolicitedData = (PDEVIO_SRV_READ) DevIOMemAlloc( allocSize ); 
	if ( unsolicitedData )
	{
		memset(unsolicitedData,0,sizeof(DEVIO_SRV_READ));
		unsolicitedData->hEquipmentHandle = DEVIO_NO_HANDLE ;
		unsolicitedData->hBlocHandle = DEVIO_NO_HANDLE ;
		unsolicitedData->usNumberOfData = 1;

		
		
		memcpy((PSZ)unsolicitedData->aucEquipmentAddress,id.equipmentAddress.c_str(),id.equipmentAddress.length());	
		strcpy((PSZ)unsolicitedData->aucBlocAddress,TEXAddress(STATION).c_str());
		unsolicitedData->usBlocTypeIO = DEVIO_INPUT_OUTPUT;

		
		unsolicitedData->sObject[0].usTypeIO = DEVIO_INPUT_OUTPUT;
		unsolicitedData->sObject[0].sTime = DevIOTime::now();
		

		strcpy((PSZ)unsolicitedData->sObject[0].aucAddress , "REFRESH");
		unsolicitedData->sObject[0].usType = DEVIO_DATA_BOOL;
		unsolicitedData->sObject[0].sValue.b = TRUE;

		// transmision des données vers le serveur
		DevIOReqSendL((PSZ)Interface::global().serverName().c_str(),
							(USHORT)DEVIO_RID_UNSOLLICITED_READ,
							(PVOID)unsolicitedData,
							allocSize,
							(USHORT)DEVIO_PRIORITY_MIDLE_HIGHT);

		DevIOMemFree((PCHAR)unsolicitedData);
	}
}
void Equipment::sendUnsolicitedUpdate()
{
	PDEVIO_SRV_READ unsolicitedData;
	ULONG allocSize = sizeof( DEVIO_SRV_READ );
	unsolicitedData = (PDEVIO_SRV_READ) DevIOMemAlloc( allocSize ); 
	if ( unsolicitedData )
	{
		memset(unsolicitedData,0,sizeof(DEVIO_SRV_READ));
		unsolicitedData->hEquipmentHandle = DEVIO_NO_HANDLE ;
		unsolicitedData->hBlocHandle = DEVIO_NO_HANDLE ;
		unsolicitedData->usNumberOfData = 1;

		
		
		memcpy((PSZ)unsolicitedData->aucEquipmentAddress,id.equipmentAddress.c_str(),id.equipmentAddress.length());	
		strcpy((PSZ)unsolicitedData->aucBlocAddress,TEXAddress(STATION).c_str());
		unsolicitedData->usBlocTypeIO = DEVIO_INPUT_OUTPUT;

		
		unsolicitedData->sObject[0].usTypeIO = DEVIO_INPUT_OUTPUT;
		unsolicitedData->sObject[0].sTime = DevIOTime::now();
		

		strcpy((PSZ)unsolicitedData->sObject[0].aucAddress , "UPDATE");
		unsolicitedData->sObject[0].usType = DEVIO_DATA_BOOL;
		unsolicitedData->sObject[0].sValue.b = TRUE;

		// transmision des données vers le serveur
		DevIOReqSendL((PSZ)Interface::global().serverName().c_str(),
							(USHORT)DEVIO_RID_UNSOLLICITED_READ,
							(PVOID)unsolicitedData,
							allocSize,
							(USHORT)DEVIO_PRIORITY_MIDLE_HIGHT);

		DevIOMemFree((PCHAR)unsolicitedData);
	}
}
void Equipment::sendUnsolicitedResultCmdHistory(USHORT TypeHisto)
{
	PDEVIO_SRV_READ unsolicitedData;
	ULONG allocSize = sizeof( DEVIO_SRV_READ );
	unsolicitedData = (PDEVIO_SRV_READ) DevIOMemAlloc( allocSize ); 
	if ( unsolicitedData )
	{
		memset(unsolicitedData,0,sizeof(DEVIO_SRV_READ));
		unsolicitedData->hEquipmentHandle = DEVIO_NO_HANDLE ;
		unsolicitedData->hBlocHandle = DEVIO_NO_HANDLE ;
		unsolicitedData->usNumberOfData = 1;

		
		
		memcpy((PSZ)unsolicitedData->aucEquipmentAddress,id.equipmentAddress.c_str(),id.equipmentAddress.length());	
		switch(TypeHisto)
		{
			case 1:
				strcpy((PSZ)unsolicitedData->aucBlocAddress,ADDRESS_BLOC_HISTO_PRESSURE);
				strcpy((PSZ)unsolicitedData->sObject[0].aucAddress , "LectureP");
				break;
			case 2:
				strcpy((PSZ)unsolicitedData->aucBlocAddress,ADDRESS_BLOC_HISTO_STATISTIC_PRESSURE);
				strcpy((PSZ)unsolicitedData->sObject[0].aucAddress , "LectureSP");
				break;
			case 3:
				strcpy((PSZ)unsolicitedData->aucBlocAddress,ADDRESS_BLOC_HISTO_TOR);
				strcpy((PSZ)unsolicitedData->sObject[0].aucAddress , "LectureT");
				break;
			case 4:
				strcpy((PSZ)unsolicitedData->aucBlocAddress,ADDRESS_BLOC_HISTO_VOLUME);
				strcpy((PSZ)unsolicitedData->sObject[0].aucAddress , "LectureV");
				break;
			case 5:
				strcpy((PSZ)unsolicitedData->aucBlocAddress,ADDRESS_BLOC_JOURNAL);
				strcpy((PSZ)unsolicitedData->sObject[0].aucAddress , "LectureJ");
				break;
			default:
				return;
		}
		
		unsolicitedData->usBlocTypeIO = DEVIO_INPUT_OUTPUT;

		
		unsolicitedData->sObject[0].usTypeIO = DEVIO_INPUT_OUTPUT;
		unsolicitedData->sObject[0].sTime = DevIOTime::now();
		
		unsolicitedData->sObject[0].usType = DEVIO_DATA_BOOL;
		unsolicitedData->sObject[0].sValue.b = FALSE;

		// transmision des données vers le serveur
		DevIOReqSendL((PSZ)Interface::global().serverName().c_str(),
							(USHORT)DEVIO_RID_UNSOLLICITED_READ,
							(PVOID)unsolicitedData,
							allocSize,
							(USHORT)DEVIO_PRIORITY_MIDLE_HIGHT);

		DevIOMemFree((PCHAR)unsolicitedData);
	}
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



void Equipment::processEvent(const EventModbus & event)
{
	processEventForEquipment( event, *this, m_actions, startNextAction );
}

void Equipment::incomingConnection( bool )
{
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
	
}

void Equipment::timerConnect(const DevIOTimerEvent & event)
{
	
}

DevIOTime Equipment::getTexTime(ULONG texFormatTime)
{
	ULONG seconds1970  = texFormatTime + OFFSET_TIME;
	return DevIOTime(seconds1970,0);
}

USHORT Equipment::GetBitMask( USHORT pbit)
{
	USHORT usMask=0;
	switch(pbit)
	{
		case 0:
			usMask = 0x0001;
			break;
		case 1:
			usMask = 0x0002;
			break;
		case 2:
			usMask = 0x0004;
			break;
		case 3:
			usMask = 0x0008;
			break;
		case 4:
			usMask = 0x0010;
			break;
		case 5:
			usMask = 0x0020;
			break;
		case 6:
			usMask = 0x0040;
			break;
		case 7:
			usMask = 0x0080;
			break;
		case 8:
			usMask = 0x0100;
			break;
		case 9:
			usMask = 0x0200;
			break;
		case 10:
			usMask = 0x0400;
			break;
		case 11:
			usMask = 0x0800;
			break;
		case 12:
			usMask = 0x1000;
			break;
		case 13:
			usMask = 0x2000;
			break;
		case 14:
			usMask = 0x4000;
			break;
		case 15:
			usMask = 0x8000;
			break;
		default:
			break;
	}
	
	return usMask;
}

bool Equipment::decodeAddress( std::string address,  PUSHORT pusNum, PUSHORT pbit)
{
	if ( address.length() < 4  )
		return false;

	std::istringstream iss (address);
	std::string::size_type p = address.find( '/' );

	try{	
		if ( p != std::string::npos )
		{
			char slash;
			iss >> std::hex>> *pusNum >> slash >> std::dec >> *pbit;
			
		}
		else
		{
			iss >> std::hex>> *pusNum;
			*pbit = 16; //en dehors du mot!! on compte à partir de 0
		}
	}
	catch( exception e)
	{
		return false;
	}

	return true;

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
}

} }
