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
   #pragma warning( disable : 4786 4275 4251 )
#endif

#include "DevIOIENapbusInterface.h"

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h> 
#include <conio.h>

#include <sys\types.h>
#include <sys\stat.h>

//-----------------------------------------------------------------------------
// class DevIOIENapbusInterface
//-----------------------------------------------------------------------------
PCSTR DevIOIENapbusInterface::m_szVersion		= "V1.0";
PCSTR DevIOIENapbusInterface::m_szVariantType	= "33";

DevIOParameterDescription DevIOIENapbusInterface::m_parametersDescription[] =
{
	// Paramètres de la ligne de commande
	{ ParamIeServer,					"-SERVER" },
	{ ParamIeName,						"-NAME" },
	{ ParamIeNumber,					"-NUMBER" },
	{ ParamIeLog,						DEVIO_PREFIXE_LOG,	DevIOParameterDescription::NoValue },

	// Paramètres des interfaces
	{ ParamIeInterFrameTimeout,			"-WAIT",			DEVIO_PARAMETER_NUMBER( 0 ) },
	{ ParamIeSlaveToMasterTimeout,		"-WSLAVE",			DEVIO_PARAMETER_NUMBER( 500 ) },

	// Paramètres des interfaces, ou des des équipements
	{ ParamIeEndFrameTimeout,			"-TFLOW",			DEVIO_PARAMETER_NUMBER( 50 ) },
	{ ParamIeEndFrameRetry,				"-RFLOW",			DEVIO_PARAMETER_NUMBER( 5 ) },
	{ ParamIeDiscoWithDesc,				"-DESC",			DevIOParameterDescription::NoValue },

	// Paramètres des équipements
	{ ParamEquipmentModbusAddress,		"-MOD" },
	{ ParamEquipmentConfFile,			"-CF" },
	{ ParamNapbusFrameSize,				"-FS",				DEVIO_PARAMETER_NUMBER( NAPBUS_MAX_BYTES_EXTENDED_PDU ) },
	{ ParamNapbusFrameSizeMargin,		"-FSS",				DEVIO_PARAMETER_NUMBER( 10 ) },
	{ ParamEquipmentNoCrypt,			"-NC",				DevIOParameterDescription::NoValue },
	{ ParamEquipmentXflowConTimeout,	"-XCT",				DEVIO_PARAMETER_NUMBER( 10000 ) },
	{ ParamEquipmentXflowRecordOp,		"-XRO",				DevIOParameterDescription::NoValue },

	// Adresses des données, ou des blocs, ou paramètres des équipements
	{ ParamDataTableIndex,				"-TI" },
	{ ParamDataLineIndex,				"-LI" },
	{ ParamDataColumnIndex,				"-CI" },

	// Paramètres des données, ou des blocs, ou des équipements
	{ ParamDataColumnType,				"-CT",				DevIOIENapbusInterface::m_szVariantType },
	{ ParamDataBooleanInverse,			"-BI",				DevIOParameterDescription::NoValue },
	{ ParamDataSkipAlarmAckOnError,		"-SA",				DevIOParameterDescription::NoValue },

	// Paramètres des données, ou des blocs, ou adresses des données historiques
	{ ParamConvertAlarm,				"-CA",				DevIOParameterDescription::NoValue },

	// Paramètres des historiques, ou des équipements
	{ ParamHistoFileTableIndex,			"-FTI" },
	{ ParamHistoRecordMaxIndex,			"-RMI" },
	{ ParamHistoRecordMaxType,			"-RMT" },
	{ ParamHistoRecordNumberIndex,		"-RNI" },
	{ ParamHistoRecordNumberType,		"-RNT" },
	{ ParamHistoRecordPointerIndex,		"-RPI" },
	{ ParamHistoRecordPointerType,		"-RPT" },
	{ ParamHistoDumpStruct,				"-HDS",				DevIOParameterDescription::NoValue },
	{ ParamHistoOffsetInByte,			"-HOB",				DevIOParameterDescription::NoValue },

	// Paramètres des historiques
	{ ParamHistoTimeIndex,				"-HTI" },
	{ ParamHistoNameIndex,				"-HNI" },
	{ ParamHistoAcknowledgeAlarms,		"-HAA",				DevIOParameterDescription::NoValue },

	// Paramètres des historiques, ou adresses des données historiques
	{ ParamHistoValueIndex,				"-HVI" },
	{ ParamHistoIsAlarm,				"-HIA",				DevIOParameterDescription::NoValue },

	// Adresses des données historiques
	{ ParamHistoValueName,				"-HVN" },
	{ ParamHistoValueOp,				"-HVO" },

	// Adresses des données historiques non sollicitées
	{ ParamUnsolicitedAlarmType,		"-UAT" },
	{ ParamUnsolicitedAlarmNature,		"-UAN" },
	{ ParamUnsolicitedAlarmLevel,		"-UAL" },
	{ ParamUnsolicitedAlarmValue,		"-UAV" },

	// Arguments de la requête DEVIO_RID_DISCOVERY
	{ ParamDiscoveryItemHistoricalDataCreate,	DEVIO_PREFIXE_DISCOVERY_ITEM_HISTORICAL_DATA_CREATE,	DevIOParameterDescription::NoValue },

	// Dernier paramètre
	{ ParamLast }
};

DevIOIENapbusInterface * DevIOIENapbusInterface::pNapbusInterface = 0;

DevIOIENapbusInterface::DevIOIENapbusInterface()
: m_stopChannelProcessing( false )
, parameters( sizeof(m_parametersDescription) / sizeof(m_parametersDescription[0]), m_parametersDescription )
{
}

VOID DevIOIENapbusInterface::main(INT argc, CHAR *argv[])
{
	pNapbusInterface = this;

	try
	{
		DevIOScreenSet(TRUE); // à l'init on force l'affichage

		DevIOScreenMsg( DEVIO_SCR_RED, "(c) TECHNILOG 1999-2006 NAPBUS %s",
						m_szVersion );

		setupBinPath();

		if (!parameters[ParamIeServer].in(argc, argv).getValue(m_szServerName) ||
			!parameters[ParamIeName].in(argc, argv).getValue(m_szInternalName) ||
			!parameters[ParamIeNumber].in(argc, argv).getValue(m_usNumber) )
		{
			DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad parameters");
			throw InitError();
		}

		DevIOKitInitializer devIOKitInitializer(m_szInternalName, m_szServerName);

		m_bLog = parameters[ParamIeLog].in(argc, argv).isSet();

		// Démarrer les threads
		DevIOTimerInit(TRUE);
		m_connectedEquipments.startEventProcessing();
		m_channelProcessingThread.start(this, &DevIOIENapbusInterface::channelProcessing);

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
						m_connectedEquipments.pushConnectDisconnectEvent(request);
						break;

					case DEVIO_RID_READ:
					case DEVIO_RID_WRITE:
						// lecture/écriture de données
						m_connectedEquipments.pushReadWriteDataEvent(request);
						break;

					case DEVIO_RID_READ_DAYTIME:
					case DEVIO_RID_WRITE_DAYTIME:
						// lecture/écriture de l'heure équipement
						m_connectedEquipments.pushReadWriteTimeEvent(request);
						break;

					case DEVIO_RID_HISTORICAL:
						// lecture d'historique
						m_connectedEquipments.pushHistoricalEvent(request);
						break;

					case DEVIO_RID_FILE:
						// lecture/écriture de fichier
						m_connectedEquipments.pushReadWriteFileEvent(request);
						break;

					case DEVIO_RID_DISCOVERY:
						// auto-découverte
						m_connectedEquipments.pushDiscoveryEvent(request);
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
		m_connectedEquipments.stopEventProcessing();

		m_stopChannelProcessing = true;
		m_channelProcessingThread.wait();
		m_connectedChannels.clean();
		
		DevIOTimerUninit();
	}
	catch (const InitError &)
	{
		// en erreur de lancement !!
		Beep(1000,1000);
		Sleep(5000);
	}
}

VOID DevIOIENapbusInterface::setupBinPath()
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

VOID DevIOIENapbusInterface::setup(DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_EQ> setupRequest)
{
	// mémoriser le chemin pour les affichages des "descriptions" en mode trace
	DevIOSetDataBasePath(setupRequest->pszDataBase);
	DevIOScreenMsgLog(m_bLog, (PSZ)m_szInternalName.c_str(), DEVIO_DEFAULT_LOG_SIZE);
	DevIOScreenSet(setupRequest->sEquipmentInterface.bScreen);

	m_dataBasePath = setupRequest->pszDataBase;

	// Obtenir le timeout inter trame
	if ( !parameters[ ParamIeInterFrameTimeout ]
		.in( (PCSTR) setupRequest->sEquipmentInterface.aucArguments )
		.getValue(m_ulInterFrameTimeout) )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad parameter");
		setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_BAD_PARAMETERS;
		return;
	}

	// Obtenir le timeout esclave vers maître
	if ( !parameters[ ParamIeSlaveToMasterTimeout ]
		.in( (PCSTR) setupRequest->sEquipmentInterface.aucArguments )
		.getValue(m_ulSlaveToMasterTimeout) )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad parameter");
		setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_BAD_PARAMETERS;
		return;
	}

	// Obtenir le timeout de fin de trame
	if ( !parameters[ ParamIeEndFrameTimeout ]
		.in( (PCSTR) setupRequest->sEquipmentInterface.aucArguments )
		.getValue(m_ulEndFrameTimeout) )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad parameter");
		setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_BAD_PARAMETERS;
		return;
	}

	// Obtenir le nombre de tentatives de fin de trame
	if ( !parameters[ ParamIeEndFrameRetry ]
		.in( (PCSTR) setupRequest->sEquipmentInterface.aucArguments )
		.getValue(m_ulEndFrameRetry) )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad parameter");
		setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_BAD_PARAMETERS;
		return;
	}

	m_useDesc = parameters[ ParamIeDiscoWithDesc ]
		.in( (PCSTR) setupRequest->sEquipmentInterface.aucArguments )
		.isSet();

	setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
}

USHORT DevIOIENapbusInterface::sendReceiveConnectDisconnect(USHORT usAction, const DevIOIENapbusChannelId & id)
{
	return m_connectedChannels.connectDisconnect(usAction, id);
}

USHORT DevIOIENapbusInterface::sendReceiveRequest(PDevIOIENapbusSendReceive pSend)
{
	return m_connectedChannels.sendRequest(pSend);
}

VOID DevIOIENapbusInterface::sendReceiveCallBack(PDevIOIENapbusSendReceive pReceive)
{
	switch ( pReceive->sStatus.usChannel )
	{
		case DEVIO_OK:
		case DEVIO_DISCONNECTION:
		case DEVIO_INCOMING_CALL:
			m_connectedEquipments.pushModbusEvent(pReceive);
			break;
	}
}

VOID DevIOIENapbusInterface::pushTimerEvent(const DevIOIENapbusChannelId & channelId, const DevIOTimerEvent & timerEvent)
{
	m_connectedEquipments.pushTimerEvent(channelId, timerEvent);
}

DWORD DevIOIENapbusInterface::channelProcessing(LPVOID)
{
	char * nameMbxEvent = DevIOGetNameMbxEvent( (PSZ) m_szInternalName.c_str() );
	e_DEVIO_Status usErreur;
	
	do
	{
		DevIOAutoRequest<DEVIO_SRV_SEND> channelData = DevIOAutoRequestGeneric::waitForRequest(
			nameMbxEvent, "", usErreur, DEVIO_REQUEST_NO_WAIT );
		
		if ( usErreur == DEVIO_OK && channelData.rid() == DEVIO_RID_EVENT_CHANNEL  )
		{
			m_connectedEquipments.pushChannelEvent(channelData);
		}
	}
	while ( !m_stopChannelProcessing );

	return 0;
}


//-----------------------------------------------------------------------------
// class DevIOIENapbusInterface::DevIOKitInitializer
//-----------------------------------------------------------------------------
DevIOIENapbusInterface::DevIOKitInitializer::DevIOKitInitializer(const std::string & szInternalName, const std::string & szServerName)
{
	e_DEVIO_Status usErreur = (e_DEVIO_Status) DevIOOpen( (PUCHAR)szInternalName.c_str(), (PUCHAR)szServerName.c_str() );

	DevIOScreenMsg( DEVIO_SCR_RED, "\n <%s> - Server DevIO Connection %s \n",
					szInternalName.c_str(),
					DevIOStatus2Text(usErreur) );

	if ( usErreur != DEVIO_OK ) throw InitError();
}

DevIOIENapbusInterface::DevIOKitInitializer::~DevIOKitInitializer()
{
	DevIOClose();
}
