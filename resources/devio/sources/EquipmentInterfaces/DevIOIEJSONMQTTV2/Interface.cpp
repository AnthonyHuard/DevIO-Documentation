//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2020					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4503 )
#endif

#include "stdafx.h"
#include "Interface.h"
#include "EventConnect.h"
#include "EventIncomingCall.h"
#include "EventReadWriteData.h"
#include "EventReadHistorical.h"
#include "EventDiscovery.h"
#include "DevioOPCserver.h"

namespace DevIO { namespace JsonMQTTIE {

class InitError : public ServNT::ErrorMessage<InitError> {};

//-----------------------------------------------------------------------------
// class Interface
//-----------------------------------------------------------------------------
PCSTR  Interface::m_szVersion = "V1.0";
DevIOParameterDescription Interface::m_parametersDescription[] =
{
	// Paramètres de la ligne de commande
	{ ParamIeServer,					"-SERVER"																},
	{ ParamIeName,						"-NAME"																	},
	{ ParamIeLog,						DEVIO_PREFIXE_LOG,	DevIOParameterDescription::NoValue					},
	{ ParamIeReplyTopic,				"-RPT",				"jsonMQTT/discover/response"						},
	{ ParamIeRequestTopic,				"-RQT",				"jsonMQTT/discover/request"							},
	{ ParamIeWriteTopic,				"-WT",				"jsonMQTT/write"									},
	{ ParamIePushPeriod,				"-PP",				DEVIO_PARAMETER_NUMBER(45)							},
	{ ParamIeIncomingRemoteCnx,			"-IRCNX",			DevIOParameterDescription::NoValue					},
	{ ParamIeUnsollData,				"-UD",				DevIOParameterDescription::NoValue					},
	{ ParamIeReadData,					"-RD",				DevIOParameterDescription::NoValue					},
	{ ParamIeNoSynchronization,			"-NS",				DevIOParameterDescription::NoValue					},
	{ ParamIeDiscoverParam,				"-DP",				DevIOParameterDescription::NoValue					},
	{ ParamIeIOCTRL,					"-IOC",				DEVIO_PARAMETER_NUMBER( 15 )},
	{ ParamIeDeviceIdKey,				"-E",				"equipmentName"										},
	{ ParamIeBlocIdKey,					"-B",				"blocName"											},
	{ ParamIeSensorIdKey,				"-D",				"dataName"											},
	{ ParamIeValueKey,					"-V",				"dataValue"											},
	{ ParamIeStateKey,					"-S",				"dataState"											},
	{ ParamIeTsmpKey,					"-T",				"timestamp"											},
	{ ParamIeTypeKey,					"-TYP",				"dataType"											},
	{ ParamIeDescrKey,					"-DESCR",			"dataDescr"											},
	{ ParamIeHistoValue,				"-H",				"histoValue"										},	
	{ ParamIeRecordType,				"-R",				"recordType"										},	
	{ ParamIeEqInactivityTimeout,		"-IT",				DEVIO_PARAMETER_NUMBER( 60 )						},
	{ ParamEqRemoteCnx,					"-RCNX",			DevIOParameterDescription::NoValue					},
	{ ParamIeDeviceIdTopic,				"-ET",				DEVIO_PARAMETER_NUMBER(-1)							},
	{ ParamLast }
};

Interface * DevIO::JsonMQTTIE::Interface::pInterface = 0;

//*************************************************************************************************************
Interface::Interface()
	: parameters( sizeof(m_parametersDescription) / sizeof(m_parametersDescription[0]), m_parametersDescription )
	, m_defaultTimeout( 5000 )
	, m_defaultMaxRetry( 3 )
	, m_defaultMaxDay(0)
	, m_bLog(false)
	, m_noRefresh(false)
	, m_stopChannelProcessing( false )
	, m_stopThreads(false)
	, m_unsollData(false)
	, m_readData(false)
	, m_discoverParam(false)
	, m_noSynchronization(false)
	, m_deviceIdTopic(-1)
{
}

VOID Interface::main(INT argc, CHAR *argv[])
{
	pInterface = this;

	try
	{
		DevIOScreenSet(TRUE); // à l'init on force l'affichage

		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "(c) TECHNILOG 1999-2019 %s %s" ) % "JSONMQTT" % m_szVersion;

		if (!parameters[Interface::ParamIeServer].in(argc, argv).getValue(DevIOParameter::vc8ToVc6(m_szServerName)) ||
			!parameters[Interface::ParamIeName].in(argc, argv).getValue(DevIOParameter::vc8ToVc6(m_szInternalName)) )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Bad parameters");
			throw InitError::create("Error: Bad parameters");
		}

		m_bLog  = parameters[Interface::ParamIeLog].in(argc, argv).isSet();
		m_noRefresh = parameters[Interface::ParamIeNoRefresh].in(argc, argv).isSet();
		m_incomingRemoteCnx = parameters[Interface::ParamIeIncomingRemoteCnx].in(argc, argv).isSet();
		m_unsollData = parameters[Interface::ParamIeUnsollData].in(argc, argv).isSet();
		m_readData = parameters[Interface::ParamIeReadData].in(argc, argv).isSet();
		m_discoverParam = parameters[Interface::ParamIeDiscoverParam].in(argc, argv).isSet();
		m_noSynchronization = parameters[Interface::ParamIeNoSynchronization].in(argc, argv).isSet();
		parameters[ Interface::ParamIeEqInactivityTimeout ].in(argc, argv).getValue(m_inactivityTimeout);
		parameters[ Interface::ParamIeReplyTopic ].in(argc, argv).getValue(m_replyTopic);
		parameters[ Interface::ParamIeRequestTopic ].in(argc, argv).getValue(m_requestTopic);
		parameters[ Interface::ParamIeWriteTopic ].in(argc, argv).getValue(m_writeTopic);
		parameters[ Interface::ParamIePushPeriod].in(argc, argv).getValue(m_pushPeriod);
		parameters[ Interface::ParamIeIOCTRL ].in(argc, argv).getValue(m_ioctrl);
		parameters[ Interface::ParamIeDeviceIdKey ].in(argc, argv).getValue(m_deviceIdKey);
		parameters[ Interface::ParamIeBlocIdKey ].in(argc, argv).getValue(m_blocIdKey);
		parameters[ Interface::ParamIeSensorIdKey ].in(argc, argv).getValue(m_sensorIdKey);
		parameters[ Interface::ParamIeValueKey ].in(argc, argv).getValue(m_valueKey);
		parameters[ Interface::ParamIeStateKey ].in(argc, argv).getValue(m_stateKey);
		parameters[ Interface::ParamIeTsmpKey ].in(argc, argv).getValue(m_timestampKey);
		parameters[ Interface::ParamIeTypeKey].in(argc, argv).getValue(m_typeKey);
		parameters[ Interface::ParamIeDescrKey].in(argc, argv).getValue(m_descrKey);
		parameters[ Interface::ParamIeDeviceIdTopic ].in(argc, argv).getValue(m_deviceIdTopic);
		parameters[ Interface::ParamIeHistoValue].in(argc, argv).getValue(m_histoValue);
		parameters[ Interface::ParamIeRecordType].in(argc, argv).getValue(m_recordType);

		// Démarrer les threads
		Initializer initializer(m_szInternalName, m_szServerName);

		m_delayedWriteThread.start(this, &Interface::pushAllProperties);
		DevIOAutoRequest<DEVIO_SRV_HEADER> stopRequest;

		DevIOTimerInitializer timerInitializer( TRUE );
		EquipmentsInitializer equipmentsInitializer(equipments);
		EventManagerStarter eventManagerStarter(eventManager);
		ChannelInitializer channelInitialize(m_channelProcessingThread);
		e_DEVIO_Status usErreur;

		do
		{
			// on est déclaré dans le système DEVIO
			// on se place à l'écoute de demandes issues du serveur
			DevIOAutoRequest<DEVIO_SRV_HEADER> request = DevIOAutoRequestGeneric::waitForRequest(
				m_szInternalName.c_str(), m_szServerName.c_str(), usErreur );

			if ( usErreur == DEVIO_OK )
			{
				// on traite la demande.
				switch ( request.rid() )
				{
					case DEVIO_RID_INIT_INTERFACE_EQUIPMENT :
						// initialisation de l'interface equipement	
						setup(request);		
						break;
					case DEVIO_RID_EQUIPMENT:
						// commande de connexion/déconnexion logique équipement
						connectOrDisconnect( request );
						break;
					case DEVIO_RID_READ:
					case DEVIO_RID_WRITE:
						// lecture/écriture de données
						eventManager.pushEvent( new EventReadWriteData( request ) );
						break;
					case DEVIO_RID_HISTORICAL:
						// lecture d'historique
						eventManager.pushEvent( new EventReadHistorical( request ) );
						break;
					case DEVIO_RID_DISCOVERY:
						// auto-découverte
						eventManager.pushEvent( new EventDiscovery( request ) );
						break;
					case DEVIO_RID_STOP :
						// arret de l'interface
						usErreur = DEVIO_WAIT_INIT; 
						stopRequest = request;
						break;

					default :
						// la demande est inconnue : on signale l'erreur dans le statut
						request->sStatus.usEquipmentInterface = DEVIO_NOT_SUPPORTED;
				}

				if ( request->sStatus.usEquipmentInterface != DEVIO_OK )
				{
					// arret de l'interface
					usErreur = DEVIO_WAIT_INIT;
				}
			}
		}
		while( (usErreur == DEVIO_OK) || (usErreur == DEVIO_NO_DATA) );
	}
	catch (const ServNT::Error &e)
	{
		// en erreur de lancement !!
		std::cout << std::endl << " " << e << std::endl;
		Beep(1000,1000);
		Sleep(5000);
	}
	catch (const std::exception &e)
	{
		std::cout << std::endl << " " << e.what() << std::endl;
		Beep(1000,1000);
		Sleep(5000);
	}
}

VOID Interface::setup(DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_EQ> setupRequest)
{
	DevIOSetDataBasePath(setupRequest->pszDataBase);
	DevIOScreenMsgLog(m_bLog, (PSZ)m_szInternalName.c_str(), DEVIO_DEFAULT_LOG_SIZE);
	DevIOScreenSet(setupRequest->sEquipmentInterface.bScreen);

	if (setupRequest->sEquipmentInterface.ulTimeOut != 0) 
		m_defaultTimeout = setupRequest->sEquipmentInterface.ulTimeOut;

	if (setupRequest->sEquipmentInterface.usMaxRetry != 0) 
		m_defaultMaxRetry = setupRequest->sEquipmentInterface.usMaxRetry;

	setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
}
void Interface::connectOrDisconnect(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
{
	if ( connectRequest->usNumberOfEquipment != 1 )
	{
		connectRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_BAD_CONFIG;
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n No equipment to connect or disconnect");
		return;
	}

	switch ( connectRequest->sIoCtrl.usClass )
	{
		case DEVIO_CNX:
		{
			eventManager.pushEvent( new EventConnect(connectRequest) );
			break;
		}

		case DEVIO_DISCNX:
		{
			eventManager.pushEvent( new EventDisconnect(connectRequest) );
			break;
		}

		default:
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Unsupported request");
			connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_NOT_SUPPORTED;
	}
}

void Interface::opcState2DevioState(enum e_DEVIO_Status & usDevioStatus, USHORT usOPCState)
{
	switch(usOPCState)
	{
		case OPCDEVIO_QUALITY_BAD:
			usDevioStatus = DEVIO_NO_OK;
			break;
		case OPCDEVIO_QUALITY_UNCERTAIN:
			usDevioStatus = DEVIO_ILLEGAL;
			break;
		case OPCDEVIO_QUALITY_GOOD:
			usDevioStatus = DEVIO_OK;
			break;
		case OPCDEVIO_QUALITY_CONFIG_ERROR:
			usDevioStatus = DEVIO_BAD_CONFIG;
			break;
		case OPCDEVIO_QUALITY_NOT_CONNECTED:
			usDevioStatus = DEVIO_DISCONNECTION;
			break;
		case OPCDEVIO_QUALITY_OUT_OF_SERVICE:
			usDevioStatus = DEVIO_BAD_OBJECT;
			break;
		case OPCDEVIO_QUALITY_LAST_USABLE:
			usDevioStatus = DEVIO_TEMPORIZE;
			break;
		default:
			 usDevioStatus = DEVIO_NO_OK;
			break;
	}
}

bool Interface::getTime(const std::string& timestamp, _DEVIO_TIME& sTime)
{
	const boost::regex itemUNIX("([0-9]{10})(\\.([0-9]{3}))?");
	const boost::regex itemMS("([0-9]{13})");
	const boost::regex itemISO("([0-9]{4})-([0-9]{2})-([0-9]{2})T([0-9]{2}):([0-9]{2}):([0-9]{2})\\.?([0-9]{3})?([-+][0-9]{2}\\:?[0-9]{2}|Z)?");
	boost::smatch what;
	if (boost::regex_search(timestamp, what, itemUNIX)) // UNIX timestamp : 1644446763.036
	{
		unsigned long ultimestamp;
		if (!Action::StringToValue<unsigned long>(what[1].str().c_str(), ultimestamp))
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n getTime: Bad time %s, format(UNIX timestamp)") 
				% timestamp;
			return false;
		}
		sTime.ulTimeT = ultimestamp;
		
		std::string ms = what[3].str();
		sTime.usMs = ms.empty() ? 0 : (USHORT)atoi(ms.c_str());
	}
	else if (boost::regex_search(timestamp, what, itemMS))// Timestamp in milliseconds
	{
		unsigned long long ultimestamp;
		if (!Action::StringToValue<unsigned long long>(what[1].str().c_str(), ultimestamp))
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n getTime: Bad time %s, format(Timestamp in milliseconds)")
				% timestamp;
			return false;
		}

		//1000 milliseconds in a second
		sTime.ulTimeT = ULONG(ultimestamp / 1000);
		sTime.usMs = USHORT(ultimestamp - 1000 * sTime.ulTimeT);
	}
	else if (boost::regex_search(timestamp, what, itemISO)) // ISO : aaaa-mm-qqThh:mm:ss+01:00 (T09:00:00+01:00 correspond à T08:00:00Z)
	{
		struct tm t;
		t.tm_year = atoi(what[1].str().c_str()) - 1900;
		t.tm_mon = atoi(what[2].str().c_str()) - 1;
		t.tm_mday = atoi(what[3].str().c_str());
		t.tm_hour = atoi(what[4].str().c_str());
		t.tm_min = atoi(what[5].str().c_str());
		t.tm_sec = atoi(what[6].str().c_str());
		t.tm_isdst = -1;
		sTime.ulTimeT = (ULONG)mktime(&t);

		std::string utc = what[8].str();
		if (!utc.empty())
		{
			sTime.ulTimeT = (ULONG)_mkgmtime(&t);
			if (utc != "Z") sTime.ulTimeT -= timeZone(utc);
		}

		std::string ms = what[7].str();
		sTime.usMs = ms.empty() ? 0 : (USHORT)atoi(ms.c_str());
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n getTime: Bad time %s") 
			% timestamp;
		return false;
	}

	return true;
}

long Interface::timeZone(const std::string& tz)
{
	long offset = 0;
	const boost::regex itemTZ("([-+][0-9]{2})\\:?([0-9]{2})");
	boost::smatch what;
	if (boost::regex_match(tz, what, itemTZ))
	{
		std::string h = what[1].str();
		std::string s = what[2].str();
			
		if (!h.empty())
			offset = atoi(h.c_str()) * 3600;

		if (!s.empty())
		{
			if (offset < 0)
				offset -= atoi(s.c_str()) * 60;
			else
				offset += atoi(s.c_str()) * 60;
		}
	}

	return offset;
}

void Interface::queueDelayedWrite(Event::Ptr evnt)
{
	DevIOScopedLock sl(m_delayedWriteMutex);
	m_delayedWrite.push(evnt);
}

bool Interface::executeDelayedWrites()
{
	bool ret = false;
	EventQueue delayedWrite;
	{
		DevIOScopedLock sl(m_delayedWriteMutex);
		std::swap(m_delayedWrite, delayedWrite);
	}
	ret = !delayedWrite.empty();
	while (!delayedWrite.empty())
	{
		Event::Ptr evnt = delayedWrite.front();
		evnt->process();
		delayedWrite.pop();
	}
	return ret;
}

DWORD Interface::pushAllProperties(LPVOID unused)
{
	while (!m_stopThreads)
	{
		bool hasMessages = executeDelayedWrites();
		if (hasMessages)
		{
			Equipment::AllBlocList allBlocList;
			Equipment::getAllBlocList(allBlocList); // Récupérer la liste des bloc
			for (Equipment::AllBlocList::iterator it = allBlocList.begin(); it != allBlocList.end(); ++it)
			{
				Equipment::BlocList& blocListe = it->second;
				for (Equipment::BlocList::iterator it2 = blocListe.begin(); it2 != blocListe.end(); ++it2)
				{
					Equipment::BlocPtr bloc = it2->second;
					if (bloc.get() == 0 || bloc->request.get() == 0 || bloc->request->usNumberOfData == 0)
						continue;

					//UNSOLLICITED_READ BLOC
					Equipment::readBloc(bloc);
				}
			}

			Equipment::getAllBlocList(allBlocList); // La remettre à sa place
			if (!allBlocList.empty())
			{
				/** problem **/
			}
		}

		Sleep(m_pushPeriod);
	}
	return 0;
}
//-----------------------------------------------------------------------------
// class Initializer
//-----------------------------------------------------------------------------
Interface::Initializer::Initializer(const std::string & szInternalName, const std::string & szServerName)
{
	e_DEVIO_Status usErreur = (e_DEVIO_Status) DevIOOpen( (PUCHAR)szInternalName.c_str(), (PUCHAR)szServerName.c_str() );

	DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n(c) TECHNILOG 1999-2019 JSONMQTT %s" ) % m_szVersion;
	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n <%s> - Server DevIO Connection %s \n")
		% szInternalName % DevIOStatus2Text(usErreur);

	if ( usErreur != DEVIO_OK ) throw InitError::create("Error: Initialization error");
}

Interface::Initializer::~Initializer()
{
	DevIOClose();
}
//-----------------------------------------------------------------------------
// class ChannelInitializer
//-----------------------------------------------------------------------------
Interface::ChannelInitializer::ChannelInitializer(volatile DevIO::kit::Thread& channelProcessingThread)
	: m_channelProcessingThread( channelProcessingThread )
	, m_stopChannelProcessing(false)
{
	m_channelProcessingThread.start(this, &ChannelInitializer::channelProcessing);
}

Interface::ChannelInitializer::~ChannelInitializer()
{
	DEVIO_SRV_SEND req = {0};
	char * nameMbxEvent = DevIOGetNameMbxEvent( (PSZ) Interface::global().internalName().c_str() );
	DevIOReqSendL(	nameMbxEvent, DEVIO_RID_STOP, &req, sizeof req, 0 );

	m_stopChannelProcessing = true;
	m_channelProcessingThread.wait();
}

DWORD Interface::ChannelInitializer::channelProcessing(LPVOID unused)
{
	char * nameMbxEvent = DevIOGetNameMbxEvent( (PSZ) Interface::global().internalName().c_str() );
	e_DEVIO_Status usErreur;
	
	do {
		DevIOAutoRequest<DEVIO_SRV_SEND> channelData = DevIOAutoRequestGeneric::waitForRequest(
			nameMbxEvent, "", usErreur, DEVIO_REQUEST_WAIT );
		
		if ( usErreur == DEVIO_OK && channelData.rid() == DEVIO_RID_EVENT_CHANNEL )
		{
			try 
			{
				USHORT as = channelData->sStatus.usChannel;
				switch ( channelData->sStatus.usChannel )
				{
					case DEVIO_OK:
					case DEVIO_DISCONNECTION:
						break;
					case DEVIO_INCOMING_CALL:
						Interface::global().queueDelayedWrite(Event::Ptr(new EventIncomingCall(channelData)));
						break;
					default:
						DevIOScreenMsg( DEVIO_SCR_BLACK,"\n sStatus.usChannel %u", channelData->sStatus.usChannel );
						break;
				}
			}
			catch ( ServNT::Error &e )
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error while processing channel event from %s\n %s")
					% channelData.source()
					% e;
			}
		}
		else if ( usErreur == DEVIO_OK && channelData.rid() == DEVIO_RID_STOP )
		{
			break;
		}
	}
	while ( !m_stopChannelProcessing );

	return 0;
}

#pragma unmanaged
//-----------------------------------------------------------------------------
// class EquipmentsInitializer
//-----------------------------------------------------------------------------
Interface::EquipmentsInitializer::EquipmentsInitializer(Equipments& equipments)
	: m_equipments(equipments)
{
}

Interface::EquipmentsInitializer::~EquipmentsInitializer()
{
	m_equipments.clear();
}
} }
