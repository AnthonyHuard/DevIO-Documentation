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

#include "stdafx.h"

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4251 )
#endif

#include "IESintonyInterface.h"
#include "DevIOCreateThread.h"

//-----------------------------------------------------------------------------
// class IESintonyInterface
//-----------------------------------------------------------------------------
PCSTR IESintonyInterface::szVersion = "V1.1";
const unsigned long IESintonyInterface::defaultMaxRetry = 3;
const unsigned long IESintonyInterface::defaultWaitResponseDelay = 2000;

DevIOParameterDescription IESintonyInterface::m_parametersDescription[] =
{
	// Paramètres de la ligne de commande
	{ ParamIeServer,					"-SERVER" },
	{ ParamIeName,						"-NAME" },
	{ ParamIeNumber,					"-NUMBER" },
	{ ParamIeLog,						DEVIO_PREFIXE_LOG,	DevIOParameterDescription::NoValue },
	
	// Paramètres des équipements
	{ ParamEquipmentUser,				"-USER" },
	{ ParamInterGoodFrameTimeout,		"-IGF",				DEVIO_PARAMETER_NUMBER( 200 ) },
	{ ParamInterBadFrameTimeout,		"-IBF",				DEVIO_PARAMETER_NUMBER( 3000 ) },
	{ ParamSessionTimeout,				"-Session" },
	
	// Adresses des blocs (en lecture)
	{ ParamBlocType,					"-T" },
	{ ParamBlocStart,					"-S" },
	{ ParamBlocEnd,						"-E" },
	
	// Adresses des données
	{ ParamDataCommand,					"-C" },
	{ ParamDataIndex,					"-I" },
	{ ParamDataField,					"-F" },

	// Dernier paramètre
	{ ParamLast }
};

IESintonyInterface * IESintonyInterface::pSintonyInterface = 0;

IESintonyInterface::IESintonyInterface()
: m_stopChannelProcessing( false )
, parameters( sizeof(m_parametersDescription) / sizeof(m_parametersDescription[0]), m_parametersDescription )
{
}

VOID IESintonyInterface::main(INT argc, CHAR *argv[])
{
	pSintonyInterface = this;

	try
	{
		DevIOScreenSet(TRUE); // à l'init on force l'affichage

		setupBinPath();

		if (!parameters[ParamIeServer].in(argc, argv).getValue( DevIOParameter::vc8ToVc6(m_szServerName) ) ||
			!parameters[ParamIeName].in(argc, argv).getValue( DevIOParameter::vc8ToVc6(m_szInternalName) ) ||
			!parameters[ParamIeNumber].in(argc, argv).getValue(m_usNumber) )
		{
			DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad parameters");
			throw InitError();
		}
		
		DevIOKitInitializer devIOKitInitializer(m_szInternalName, m_szServerName);

		m_bLog = parameters[ParamIeLog].in(argc, argv).isSet();

		// Démarrer les threads
		DevIOTimerInit(TRUE);
		m_eventManager.startEventProcessing();
		m_channelProcessingThread = DevIOCreateThread(0, 0, channelProcessing, 0, 0, 0);

		DevIOAutoRequest<DEVIO_SRV_HEADER> stopRequest;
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
						connectOrDisconnect(request);
						break;

					case DEVIO_RID_READ:
					case DEVIO_RID_WRITE:
						// écriture de données
						readWriteData(request);
						break;

					case DEVIO_RID_STOP :
						// arret de l'interface
						usErreur = DEVIO_WAIT_INIT; 
						stopRequest = request;
						break;

					default :
						// la demande est inconnue : on signale l'erreur dans le statut
						DevIOScreenMsg(DEVIO_SCR_RED, "\n unsupported request");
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

		// Arrêter les threads
		m_eventManager.stopEventProcessing();
		
		m_stopChannelProcessing = true;
		WaitForSingleObject(m_channelProcessingThread, INFINITE);
		
		DevIOTimerUninit();
	}
	catch (const InitError &)
	{
		// en erreur de lancement !!
		Beep(1000,1000);
		Sleep(5000);
	}
}

void IESintonyInterface::setupBinPath()
{
	HKEY hKey;
	LONG rc = RegOpenKeyEx( HKEY_LOCAL_MACHINE,
		"Software\\TECHNILOG\\DevIOParameters",
		0,
		KEY_QUERY_VALUE,
		&hKey );

	if ( rc != ERROR_SUCCESS )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Can't open HKLM\\Software\\TECHNILOG\\DevIOParameters");
		throw InitError();
	}

	DWORD size = 0;
	rc = RegQueryValueEx( hKey, "PATH_BIN", 0, 0, 0, &size );

	if ( rc != ERROR_SUCCESS && rc != ERROR_MORE_DATA )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Can't query value HKLM\\Software\\TECHNILOG\\DevIOParameters\\PATH_BIN");
		RegCloseKey(hKey);
		throw InitError();
	}

	std::auto_ptr<char> buffer( new char[ size ] );

	rc = RegQueryValueEx(   hKey,
							"PATH_BIN",
							0,
							0,
							reinterpret_cast<BYTE *>( buffer.get() ),
							&size );

	if ( (rc != ERROR_SUCCESS) || (size < 1) )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Can't query value HKLM\\Software\\TECHNILOG\\DevIOParameters\\PATH_BIN");
		RegCloseKey(hKey);
		throw InitError();
	}

	m_binPath = std::string(buffer.get(), size - 1);

	if ( !m_binPath.empty() && *m_binPath.rbegin() != '\\' )
	{
		m_binPath += '\\';
	}

	RegCloseKey(hKey);
}

void IESintonyInterface::setup(DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_EQ> setupRequest)
{
	// mémoriser le chemin pour les affichages des "descriptions" en mode trace
	DevIOSetDataBasePath(setupRequest->pszDataBase);
	DevIOScreenMsgLog(m_bLog, (PSZ)m_szInternalName.c_str(), DEVIO_DEFAULT_LOG_SIZE);
	DevIOScreenSet(setupRequest->sEquipmentInterface.bScreen); // à l'init on force l'affichage

	m_dataBasePath = setupRequest->pszDataBase;

	setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
}

void IESintonyInterface::connectOrDisconnect(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
{
	if ( connectRequest->usNumberOfEquipment != 1 )
	{
		connectRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_BAD_CONFIG;
		DevIOScreenMsg(DEVIO_SCR_RED, "\n No equipment to connect or disconnect");
		return;
	}

	switch ( connectRequest->sIoCtrl.usClass )
	{
		case DEVIO_CNX:
		{
			m_eventManager.pushEvent( new IESintonyEventConnect(connectRequest) );
			break;
		}

		case DEVIO_DISCNX:
		{
			m_eventManager.pushEvent( new IESintonyEventDisconnect(connectRequest) );
			break;
		}

		default:
			DevIOScreenMsg(DEVIO_SCR_RED, "\n Unsupported request");
			connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_NOT_SUPPORTED;
	}
}

void IESintonyInterface::readWriteData(DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
{
	if ( readWriteRequest->usNumberOfData == 0 )
	{
		readWriteRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_BAD_CONFIG;
		DevIOScreenMsg(DEVIO_SCR_RED, "\n No data to read or write");
		return;
	}

	switch ( readWriteRequest.rid() )
	{
		case DEVIO_RID_READ:
		{
			m_eventManager.pushEvent( new IESintonyEventReadData(readWriteRequest) );
			break;
		}
		
		case DEVIO_RID_WRITE:
		{
			m_eventManager.pushEvent( new IESintonyEventWriteData(readWriteRequest) );
			break;
		}
	}
}

DWORD WINAPI IESintonyInterface::channelProcessing(LPVOID)
{
	IESintonyInterface::global().channelProcessing();
	return 0;
}

void IESintonyInterface::channelProcessing()
{
	char * nameMbxEvent = DevIOGetNameMbxEvent( (PSZ) m_szInternalName.c_str() );
	e_DEVIO_Status usErreur;
	
	do
	{
		DevIOAutoRequest<DEVIO_SRV_SEND> channelData = DevIOAutoRequestGeneric::waitForRequest(
			nameMbxEvent, "", usErreur, DEVIO_REQUEST_NO_WAIT );
		
		if ( usErreur == DEVIO_OK && channelData.rid() == DEVIO_RID_EVENT_CHANNEL  )
		{
			m_eventManager.pushEvent( new IESintonyEventChannel(channelData) );
		}
	}
	while ( !m_stopChannelProcessing );
}


//-----------------------------------------------------------------------------
// class IESintonyInterface::DevIOKitInitializer
//-----------------------------------------------------------------------------
IESintonyInterface::DevIOKitInitializer::DevIOKitInitializer(const std::string & szInternalName, const std::string & szServerName)
{
	e_DEVIO_Status usErreur = (e_DEVIO_Status) DevIOOpen( (PUCHAR)szInternalName.c_str(), (PUCHAR)szServerName.c_str() );

	DevIOScreenMsg( DEVIO_SCR_RED, "\n <%s> - Server DevIO Connection %s \n",
					szInternalName.c_str(),
					DevIOStatus2Text(usErreur) );

	if ( usErreur != DEVIO_OK ) throw InitError();
}

IESintonyInterface::DevIOKitInitializer::~DevIOKitInitializer()
{
	DevIOClose();
}
