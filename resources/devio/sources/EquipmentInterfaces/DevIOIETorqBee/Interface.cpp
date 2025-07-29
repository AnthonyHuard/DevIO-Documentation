//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2024					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4503 4251 )
#endif

#include "Interface.h"
#include "EventConnect.h"
#include "EventReadWriteData.h"
#include "EventChannel.h"

#include <DevIOKitTrace.h>

#include <iostream>


namespace DevIO { namespace HSTechnikIE {

class InitError : public ServNT::ErrorMessage<InitError> {};

//-----------------------------------------------------------------------------
// class Interface
//-----------------------------------------------------------------------------
PCSTR  Interface::m_szVersion = "v3.5.4";

DevIOParameterDescription Interface::m_parametersDescription[] =
{
	// Paramètres de la ligne de commande
	{ ParamIeServer,					"-SERVER" },
	{ ParamIeName,						"-NAME" },
	{ ParamIeLog,						DEVIO_PREFIXE_LOG,	DevIOParameterDescription::NoValue },
	{ ParamIeIhdc,						"-IHDC",			DevIOParameterDescription::NoValue },
	{ ParamIeTraceAllData,				"-TA",				DevIOParameterDescription::NoValue },
	{ ParamIeEqInactivityTimeout,		"-KA",				DEVIO_PARAMETER_NUMBER( 15 ) },
	{ ParamIeNoCRC,						"-NCRC",			DevIOParameterDescription::NoValue },
	{ ParamIeNocheckTelegramNumber,		"-NCTN",			DevIOParameterDescription::NoValue },
	{ ParamIeErrorSize,					"-ES",				DEVIO_PARAMETER_NUMBER(200) },
	{ ParamEqProtocolVersion,			"-V",				DEVIO_PARAMETER_NUMBER(1) },
	// Dernier paramètre
	{ ParamLast }
};

Interface * Interface::pInterface = 0;

//*************************************************************************************************************
Interface::Interface()
	: parameters( sizeof(m_parametersDescription) / sizeof(m_parametersDescription[0]), m_parametersDescription )
	, m_defaultTimeout( 5000 )
	, m_defaultMaxRetry( 3 )
	, m_bLog(false)
	, m_Ihdc(false)
	, m_traceAllData(false)
	, m_stopChannelProcessing( false )
	, m_noCRC(false)
	, m_noCheckTelegramNumber(false)
{
}

VOID Interface::main(INT argc, CHAR *argv[])
{
	pInterface = this;

	try
	{
		DevIOScreenSet(TRUE); // à l'init on force l'affichage

		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "(c) TECHNILOG 1999-2024 %s %s" ) % "HS-Technik" % m_szVersion;

		if (!parameters[Interface::ParamIeServer].in(argc, argv).getValue(DevIOParameter::vc8ToVc6(m_szServerName)) ||
			!parameters[Interface::ParamIeName].in(argc, argv).getValue(DevIOParameter::vc8ToVc6(m_szInternalName)) )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Bad parameters");
			throw InitError::create("Error: Bad parameters");
		}

		m_bLog  = parameters[Interface::ParamIeLog].in(argc, argv).isSet();
		m_traceAllData = parameters[Interface::ParamIeTraceAllData].in(argc, argv).isSet();
		m_noCRC = parameters[Interface::ParamIeNoCRC].in(argc, argv).isSet();
		m_noCheckTelegramNumber = parameters[Interface::ParamIeNocheckTelegramNumber].in(argc, argv).isSet();
		parameters[ Interface::ParamIeEqInactivityTimeout].in(argc, argv).getValue(m_inactivityTimeout);
		parameters[Interface::ParamIeErrorSize].in(argc, argv).getValue(m_errorSize);

		// Démarrer les threads
		Initializer initializer(m_szInternalName, m_szServerName);

		DevIOAutoRequest<DEVIO_SRV_HEADER> stopRequest;

		DevIOTimerInitializer timerInitializer( TRUE );
		EquipmentsInitializer equipmentsInitializer(equipments);
		EventManagerStarter eventManagerStarter(eventManager);
		ChannelInitializer channelInitialize(m_channelProcessingThread);

		e_DEVIO_Status usErreur;
		USHORT usLastRid = 0;

		do
		{
			// on est déclaré dans le système DEVIO
			// on se place à l'écoute de demandes issues du serveur
			DevIOAutoRequest<DEVIO_SRV_HEADER> request = DevIOAutoRequestGeneric::waitForRequest(
				m_szInternalName.c_str(), m_szServerName.c_str(), usErreur);
			usLastRid = request.rid();

			if (usErreur == DEVIO_OK)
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
					case DEVIO_RID_DISCOVERY:
						// auto-découverte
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
		while((usErreur == DEVIO_OK) || (usErreur == DEVIO_NO_DATA));

		if (usLastRid != DEVIO_RID_STOP)
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Leaving main loop on RID = <%s>") % usLastRid;
	}
	catch (const ServNT::Error &e)
	{
		// en erreur de lancement !!
		std::cout << std::endl << " " << e << std::endl;
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Exception ServNT::Error = <%s>") % e;
		Beep(1000,1000);
		Sleep(5000);
	}
	catch (const std::exception &e)
	{
		std::cout << std::endl << " " << e.what() << std::endl;
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Exception std::exception = <%s>") % e.what();
		Beep(1000,1000);
		Sleep(5000);
	}
}

VOID Interface::setup(DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_EQ> setupRequest)
{
	DevIOSetDataBasePath(setupRequest->pszDataBase);
	DevIOScreenMsgLog(m_bLog, (PSZ)m_szInternalName.c_str(), DEVIO_DEFAULT_LOG_SIZE);
	DevIOScreenSet(setupRequest->sEquipmentInterface.bScreen);

	m_dataBasePath = setupRequest->pszDataBase;

	m_defaultTimeout = setupRequest->sEquipmentInterface.ulTimeOut;
	m_defaultMaxRetry = setupRequest->sEquipmentInterface.usMaxRetry;

	m_Ihdc = parameters[ Interface::ParamIeIhdc ]
		.in( (PCSTR) setupRequest->sEquipmentInterface.aucArguments )
		.isSet();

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
			if (connectRequest->sIoCtrl.usFunction == DEVIO_CNX)
			{
				EquipmentId equipmentId(
					connectRequest->sHeader.aucChannelInterface,
					connectRequest->sHeader.aucChannelAddress,
					connectRequest->sEquipment[0].aucAddress,
					connectRequest->sEquipment[0].aucEquipmentCallAddress);
				pendingConnect.insert(equipmentId);
			}
			eventManager.pushEvent(new EventConnect(connectRequest));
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

//-----------------------------------------------------------------------------
// class Initializer
//-----------------------------------------------------------------------------
Interface::Initializer::Initializer(const std::string & szInternalName, const std::string & szServerName)
{
	e_DEVIO_Status usErreur = (e_DEVIO_Status) DevIOOpen( (PUCHAR)szInternalName.c_str(), (PUCHAR)szServerName.c_str() );

	DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n(c) TECHNILOG 1999-2024 HS-Technik %s" ) % m_szVersion;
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
	try {
		char* nameMbxEvent = DevIOGetNameMbxEvent((PSZ)Interface::global().internalName().c_str());
		e_DEVIO_Status usErreur;

		do {
			DevIOAutoRequest<DEVIO_SRV_SEND> channelData = DevIOAutoRequestGeneric::waitForRequest(
				nameMbxEvent, "", usErreur, DEVIO_REQUEST_WAIT);

			if (usErreur == DEVIO_OK && channelData.rid() == DEVIO_RID_EVENT_CHANNEL)
			{
				try
				{
					switch (channelData->sStatus.usChannel)
					{
					case DEVIO_OK:
					case DEVIO_DISCONNECTION:
						Interface::global().eventManager.pushEvent(new EventChannel(channelData));
						break;
					case DEVIO_INCOMING_CALL:
						DevIOScreenMsg(DEVIO_SCR_BLACK, "\n sStatus.usChannel INCOMING_CALL");
						break;
					default:
						DevIOScreenMsg(DEVIO_SCR_BLACK, "\n sStatus.usChannel %u", channelData->sStatus.usChannel);
						break;
					}
				}
				catch (ServNT::Error& e)
				{
					DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error while processing channel event from %s\n %s")
						% channelData.source()
						% e;
				}
			}
			else if (usErreur == DEVIO_OK && channelData.rid() == DEVIO_RID_EVENT_CHANNEL_INFO)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Received DEVIO_RID_EVENT_CHANNEL_INFO from %s")
					% channelData.source();
			}
			else if (usErreur == DEVIO_OK && channelData.rid() == DEVIO_RID_STOP)
			{
				break;
			}
		} while (!m_stopChannelProcessing);
	}
	catch (...)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Exception in channel processing");

	}

	return 0;
}

void Interface::resetEqFromAddress(const std::string& ad, long h)
{
	std::map<std::string, std::map<long, std::string> >::iterator i1 = m_addressMap.find(ad);
	if (i1 == m_addressMap.end())
		return;

	std::map<long, std::string>::iterator i2 = i1->second.find(h);
	if (i2 == i1->second.end())
		return;

	i1->second.erase(i2);
	if (i1->second.size() == 0)
		m_addressMap.erase(i1);
}

std::string Interface::wrenchStartMessage(const std::string& ad)
{
	std::string startMessage = m_wrenchMap[ad];
	m_wrenchMap.erase(ad);
	return startMessage;
}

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
