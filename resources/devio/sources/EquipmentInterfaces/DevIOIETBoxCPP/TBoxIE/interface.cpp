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

#include "TBoxIE/interface.h"
#include "TBoxIE/EventConnect.h"
#include "TBoxIE/EventDownloadDB2.h"
#include "TBoxIE/Error.h"
#include "TBoxIE/EventAlternateTComm.h"
#include "TBoxIE/EventReadWriteData.h"
#include "TBoxIE/EventReadWriteTime.h"
#include "TBoxIE/EventReadHistorical.h"
#include "TBoxIE/EventChannel.h"
#include "TBoxIE/ActionReadHistorical.h"

#include "DevIOKitTrace.h"
#include "DevIOKit.h"

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h> 
#include <conio.h>

#include <sys\types.h>
#include <sys\stat.h>

#include <memory>

namespace DevIO { namespace TBoxIE {


const char * TypeOfRtuToText(int aTypeOfRtu)
{
	#define RETURN_TYPE_OF_RTU_AS_TEXT( name, value ) case value: return #name;

	switch ( aTypeOfRtu )
	{
		FOR_EACH_TYPE_OF_RTU( RETURN_TYPE_OF_RTU_AS_TEXT )
		default: return "Unknown type Of RTU";
	}

	#undef RETURN_TYPE_OF_RTU_AS_TEXT
}

//-----------------------------------------------------------------------------
// Alternate API
//-----------------------------------------------------------------------------

BOOL WINAPI AlternateReadFile(HANDLE hFile,LPVOID lpBuffer,DWORD nNumberOfBytesToRead,LPDWORD lpNumberOfBytesRead,LPOVERLAPPED lpOverlapped)
{

	DevIOSemaphore		m_Semaphore;
	bool bRet;
	Interface::global().eventManager.pushEvent( new EventReadFile(&bRet,&m_Semaphore,hFile,lpBuffer,nNumberOfBytesToRead,lpNumberOfBytesRead) ); 
	DevIO::kit::ScreenMsg(DEVIO_SCR_WHITE, "\n pushEvent EventReadFile");
	m_Semaphore.wait();
	return bRet;
/*	DevIOScopedLock scopedLock(Interface::global().m_mutexaltchannel);
	FileAlternateChannelAutoErasePtr AltChannel = Interface::global().AlternateChannels.find(hFile);
	if(!AltChannel)
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n AlternateReadFile hFile=(%d) not found => return FALSE" ) % (INT) hFile;
		return FALSE;
	}
	DevIOScopedUnLock scopedUnLock(Interface::global().m_mutexaltchannel);
	if(!AltChannel->PullBuffer(nNumberOfBytesToRead,(PCHAR) lpBuffer))
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n AlternateReadFile PullBuffer for hFile=(%d)(%s) return FALSE" ) % (INT) hFile % AltChannel->m_id;
		*lpNumberOfBytesRead = 0;
		return true;
	}
	else
	{
		*lpNumberOfBytesRead = nNumberOfBytesToRead; 
		DevIO::kit::ScreenMsg( DEVIO_SCR_GREEN, "\n AlternateReadFile PullBuffer for hFile=(%d)(%s) read (%d) Byte(s):\n%s")% (INT) hFile % AltChannel->m_id % *lpNumberOfBytesRead % DevIO::kit::dump((PCHAR) lpBuffer, nNumberOfBytesToRead, "	");
		return true;
	}*/
	
};


BOOL WINAPI AlternateWriteFile(HANDLE hFile,LPCVOID lpBuffer,DWORD nNumberOfBytesToWrite,LPDWORD lpNumberOfBytesWritten,LPOVERLAPPED lpOverlapped)
{
	DevIOSemaphore		m_Semaphore;
	bool bRet;
	Interface::global().eventManager.pushEvent( new EventWriteFile(&bRet,&m_Semaphore,hFile,lpBuffer,nNumberOfBytesToWrite,lpNumberOfBytesWritten) );
	DevIO::kit::ScreenMsg(DEVIO_SCR_WHITE, "\n pushEvent EventWriteFile");
	m_Semaphore.wait();
	return bRet;
	/*DevIOScopedLock scopedLock(Interface::global().m_mutexaltchannel);
	FileAlternateChannelAutoErasePtr AltChannel = Interface::global().AlternateChannels.find(hFile);
	if(!AltChannel)
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n AlternateWriteFile hFile=(%d) not found => return FALSE" ) % (INT) hFile;
		return FALSE;
	}

	if(Interface::global().parameters[ Interface::ParamIcTCP ]
		.in( AltChannel->m_id.equipmentCallAddress.c_str() )
		.isSet())
	{
		AltChannel->PurgeBuffer();
	}
	
	USHORT usErreur = DevIOLnkSend(	(PCHAR)	AltChannel->m_id.channelInterface.c_str(),		// IC
										(PCHAR)	AltChannel->m_id.channelAddress.c_str(),// canal
										(PCHAR)	AltChannel->m_id.equipmentCallAddress.c_str(),//pCtxChannel->aucCallAddress,
										DEVIO_RID_SEND_WITH_NO_ACK,
										(ULONG)	nNumberOfBytesToWrite,
										(PBYTE)		lpBuffer,
										0L);
	if(!usErreur)
	{
			*lpNumberOfBytesWritten = nNumberOfBytesToWrite;
			DevIO::kit::ScreenMsg( DEVIO_SCR_GREEN, "\n WriteFile send to [%d][%s] (%d)Byte(s):\n%s") 
				% (INT) hFile % AltChannel->m_id % nNumberOfBytesToWrite % DevIO::kit::dump((PCHAR) lpBuffer, nNumberOfBytesToWrite, "	");
	}
	else
	{
			*lpNumberOfBytesWritten=0;
			DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n WriteFile error=%s\n not send to [%d][%s] (%d)Byte(s):\n%s")  
				% DevIOStatus2Text((enum	e_DEVIO_Status) usErreur) % (INT) hFile % AltChannel->m_id % nNumberOfBytesToWrite % DevIO::kit::dump((PCHAR) lpBuffer, nNumberOfBytesToWrite, "	");

	}									
	return true;*/
};

BOOL WINAPI AlternatePurgeComm(HANDLE hFile,DWORD dwFlags)
{

	DevIOSemaphore		m_Semaphore;
	bool bRet;
	Interface::global().eventManager.pushEvent( new EventPurge(&bRet,&m_Semaphore,hFile) ); DevIO::kit::ScreenMsg(DEVIO_SCR_WHITE, "\n pushEvent EventPurge");
	m_Semaphore.wait();
	return bRet;


/*	DevIO::kit::ScreenMsg( DEVIO_SCR_BLACK, "\n PurgeComm");

	DevIOScopedLock scopedLock(Interface::global().m_mutexaltchannel);
	FileAlternateChannelAutoErasePtr AltChannel = Interface::global().AlternateChannels.find(hFile);
	if(!AltChannel)
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n AlternatePurgeComm hFile=(%d) not found => return FALSE" ) % (INT) hFile;
		return FALSE;
	}
	AltChannel->PurgeBuffer();
	DevIO::kit::ScreenMsg( DEVIO_SCR_GREEN, "\n AlternatePurgeComm PurgeBuffer hFile=(%d)(%s)" ) % (INT) hFile % AltChannel->m_id;

	return bRet;*/
	
};


BOOL WINAPI AlternateGetCommModemStatus(HANDLE hFile,LPDWORD lpModemStat)
{
	DevIO::kit::ScreenMsg( DEVIO_SCR_BLACK, "\n GetCommModemStatus");
	return true;
};


//-----------------------------------------------------------------------------
// class Interface
//-----------------------------------------------------------------------------
PCSTR Interface::m_szVersion = "V1.0";

DevIOParameterDescription Interface::m_parametersDescription[] =
{
	// Paramètres de la ligne de commande
	{ ParamIeServer,					"-SERVER" },
	{ ParamIeName,						"-NAME" },
	{ ParamIeHandle,					"-HANDLE" },
	{ ParamIeNumber,					"-NUMBER" },
	{ ParamIeLog,						DEVIO_PREFIXE_LOG,	DevIOParameterDescription::NoValue },

	// fichier debug ou error TREND générer par le KIT
	{ ParamDiagnosticErrors,			"-ERRORS",	DevIOParameterDescription::NoValue },
	{ ParamDiagnosticDebug,				"-DEBUG",	DevIOParameterDescription::NoValue },
	{ ParamDiagnosticPathFile,			"-DIAG_FILE" },

	
	// Paramètres de l'équipement
	{ ParamIeEqPwd,						"-PWD",	DEVIO_PARAMETER_NUMBER( 0 ) },
	{ ParamIeEqUser,					"-USER", ""	},
	{ ParamIeEqPSTN,					"-PSTN", DevIOParameterDescription::NoValue }, 		
	{ ParamIeJbusAddress,				"/" },
	{ ParamIeAckByAla_On,				"-Ala_On"},
	{ ParamIeAckByAlaCur,				"-AlaCur"},
	{ ParamIeAckByAlaRec,				"-AlaRec"},
	{ ParamIeAckDestNumber,				"-Dest"  },

	//Paramètre de l'IC
	{ ParamIcTCP,						"-TCP", DevIOParameterDescription::NoValue },

	// adresse data Real time
	{ ParamIODigital,				"DIG" ,	DevIOParameterDescription::NoValue	},
	{ ParamIOAnalog16,				"ANA16",	DevIOParameterDescription::NoValue  },
	{ ParamIOAnalog32,				"ANA32",	DevIOParameterDescription::NoValue  },
	{ ParamIOText,					"TEXT", DevIOParameterDescription::NoValue  },

	//adresse || parametre de l'historique
	{ ParamAlarms,					DEVIO_PARAMETER_ALARMS,	DevIOParameterDescription::NoValue  },
	{ ParamHistoChroDig,			"CHRO_DIG", DevIOParameterDescription::NoValue		}, 
	{ ParamHistoChroAna,			"CHRO_ANA", DevIOParameterDescription::NoValue		},
	{ ParamHistoSampling,			"SAMPLING", DevIOParameterDescription::NoValue		},
	{ ParamRecTypeMean,				"MEAN", DevIOParameterDescription::NoValue		},
	{ ParamRecTypeMin,				"MIN" , DevIOParameterDescription::NoValue		},
	{ ParamRecTypeMax,				"MAX" , DevIOParameterDescription::NoValue		},
	{ ParamRecTypeInst,				"INST", DevIOParameterDescription::NoValue		},
	{ ParamRecTypeIncr,				"INCR", DevIOParameterDescription::NoValue		},

	//alerts system
	{ ParamAlertPowerUp,			"POWER_UP", DevIOParameterDescription::NoValue		},
	{ ParamAlertReset,				"RESET", DevIOParameterDescription::NoValue		},
	{ ParamAlertPowerFail,			"POWERFAIL", DevIOParameterDescription::NoValue		},
	{ ParamAlertBatteryFail,		"BATTERY_FAIL", DevIOParameterDescription::NoValue		},
	{ ParamAlertLadderAlarm,		"LADDER_ALARM", DevIOParameterDescription::NoValue		},
	{ ParamAlertDebug,				"DEBUG", DevIOParameterDescription::NoValue		},
	{ ParamAlertLogon,				"LOGON", DevIOParameterDescription::NoValue		},
	{ ParamAlertLogoff,				"LOGOFF", DevIOParameterDescription::NoValue		},
	{ ParamAlertNewProgram,			"NEW_PROGRAM", DevIOParameterDescription::NoValue		},
	{ ParamAlertAIPowerFailure,		"AI_POWER_FAILURE", DevIOParameterDescription::NoValue		},
	{ ParamAlertBlacklistNumber,	"BLACKLIST_NUMBER", DevIOParameterDescription::NoValue		},

	// Dernier paramètre
	{ ParamLast }
};

Interface * Interface::pInterface = 0;

Interface::Interface()
	: parameters( sizeof(m_parametersDescription) / sizeof(m_parametersDescription[0]), m_parametersDescription )
	, m_stopChannelProcessing( false ) 
	, m_dwTimeout(0)
{
}

VOID Interface::main(INT argc, CHAR *argv[])
{
	pInterface = this;

	try
	{
		DevIOScreenSet(TRUE); // à l'init on force l'affichage

		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "(c) TECHNILOG 1999-2008 TBox %s" ) % m_szVersion;

		setupBinPath();

		if (!parameters[ParamIeServer].in(argc, argv).getValue(m_szServerName) ||
			!parameters[ParamIeName].in(argc, argv).getValue(m_szInternalName) ||
			!parameters[ParamIeNumber].in(argc, argv).getValue(m_usNumber) )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Bad parameters");
			throw InitError();
		}

		if(parameters[ParamDiagnosticPathFile].in(argc, argv).getValue(m_szDiagnosticFile))
		{
			char Filename[MAX_PATH];
			m_szDiagnosticFile.copy(Filename,MAX_PATH);
			TCommSetDiagnosticFilename((const char *)Filename);
		}

		if(parameters[ParamDiagnosticErrors].in(argc, argv).isSet())
			m_iDiagnosticMode = TCOMM_DIAGNOSTIC_ERRORS;
		else if(parameters[ParamDiagnosticDebug].in(argc, argv).isSet())
			m_iDiagnosticMode = TCOMM_DIAGNOSTIC_DEBUG;
		else
			m_iDiagnosticMode = TCOMM_DIAGNOSTIC_NONE;
		TCommSetDiagnosticMode(m_iDiagnosticMode);

		
		

		Initializer initializer(m_szInternalName, m_szServerName);

		m_bLog = parameters[ParamIeLog].in(argc, argv).isSet();

		// Démarrer les threads
		DevIOTimerInit(TRUE);
		eventManager.startEventProcessing();
		m_channelProcessingThread.start(this, &Interface::channelProcessing);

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
						connectOrDisconnect( request ); 
						break;

					case DEVIO_RID_READ:
					case DEVIO_RID_WRITE:
						// lecture/écriture de données
						eventManager.pushEvent( new EventReadWriteData( request ) ); 
						DevIO::kit::ScreenMsg(DEVIO_SCR_WHITE, "\n pushEvent EventReadWriteData");
						break;

					case DEVIO_RID_HISTORICAL:
						// lecture d'historique
						eventManager.pushEvent( new EventReadHistorical( request ) ); 
						DevIO::kit::ScreenMsg(DEVIO_SCR_WHITE, "\n pushEvent EventReadHistorical");
						break;

					case DEVIO_RID_READ_DAYTIME:	
					case DEVIO_RID_WRITE_DAYTIME:
						// lecture/écriture de date/time de l'equipement
						eventManager.pushEvent( new EventReadWriteTime( request ) ); 
						DevIO::kit::ScreenMsg(DEVIO_SCR_WHITE, "\n pushEvent EventReadWriteTime");	
						break;
					case DEVIO_RID_FILE:
						// lecture/écriture de fichier
						//eventManager.pushEvent( new EventReadWriteFile( request ) );
						break;

					case DEVIO_RID_DISCOVERY:
						// auto-découverte
						//eventManager.pushEvent( new EventDiscovery( request ) );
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

		// Arrêter les threads
		eventManager.stopEventProcessing();
		m_stopChannelProcessing = true;
		m_channelProcessingThread.wait();

		try
		{
			equipments.clear();
		}
		catch ( Error & )
		{
		}
		try
		{
			AlternateChannels.clear();
		}
		catch ( Error & )
		{
		}

		DevIOTimerUninit();
	}
	catch (const InitError &)
	{
		// en erreur de lancement !!
		Beep(1000,1000);
		Sleep(5000);
	}
}

VOID Interface::setupBinPath()
{
	HKEY hKey;
	LONG rc = RegOpenKeyEx( HKEY_LOCAL_MACHINE,
		"Software\\TECHNILOG\\DevIOParameters",
		0,
		KEY_QUERY_VALUE,
		&hKey );

	if ( rc != ERROR_SUCCESS )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Can't open HKLM\\Software\\TECHNILOG\\DevIOParameters");
		throw InitError();
	}

	DWORD size = 0;
	rc = RegQueryValueEx( hKey, "PATH_BIN", 0, 0, 0, &size );

	if ( rc != ERROR_SUCCESS && rc != ERROR_MORE_DATA )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Can't query value HKLM\\Software\\TECHNILOG\\DevIOParameters\\PATH_BIN");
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
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Can't query value HKLM\\Software\\TECHNILOG\\DevIOParameters\\PATH_BIN");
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

VOID Interface::setup(DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_EQ> setupRequest)
{
	DevIOSetDataBasePath(setupRequest->pszDataBase);
	DevIOScreenMsgLog(m_bLog, (PSZ)m_szInternalName.c_str(), DEVIO_DEFAULT_LOG_SIZE);
	DevIOScreenSet(setupRequest->sEquipmentInterface.bScreen);

	m_dataBasePath = setupRequest->pszDataBase;

	AlternateAPISet.pfnReadFile = AlternateReadFile;
	AlternateAPISet.pfnWriteFile = AlternateWriteFile;
	AlternateAPISet.pfnPurgeComm = AlternatePurgeComm;
	AlternateAPISet.pfnGetCommModemStatus = NULL;//AlternateGetCommModemStatus;
	AlternateAPISet.cbSize = sizeof(TCOMM_ALTAPISET);
	//pfnDownloadDb2CallBack = TboxCallBack2;

	m_dwTimeout = (DWORD)setupRequest->sEquipmentInterface.ulTimeOut;
	if(setupRequest->sEquipmentInterface.usMaxRetry)
		TCommSetNumberOfRetries((INT) setupRequest->sEquipmentInterface.usMaxRetry);

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Interface::setup number of retries=%d")% TCommGetNumberOfRetries();

	if(TCommSetAlternateCommAPISet(&AlternateAPISet))
		setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
	else
	{
		setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_SYSTEM_ERROR;

		ErrorTComm( GetLastError(), "TCommSetAlternateCommAPISet()" );

	}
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
			if( ( connectRequest->sIoCtrl.usFunction == DEVIO_CNX_UNSOLLICITED )&&
				( std::string( (PSZ) connectRequest->sEquipment[0].aucEquipmentCallAddress).find("-TCP C") != std::string::npos )	)
			{
				eventManager.pushEvent( new EventSlaveCnx(connectRequest) ); 	
				DevIO::kit::ScreenMsg(DEVIO_SCR_WHITE, "\n pushEvent EventSlaveCnx");	
			}
			else
			{
				eventManager.pushEvent( new EventConnect(connectRequest) ); 
				DevIO::kit::ScreenMsg(DEVIO_SCR_WHITE, "\n pushEvent EventConnect");
			}
			break;
		}
		case DEVIO_DISCNX:
		{
			if( ( connectRequest->sIoCtrl.usFunction == DEVIO_DCNX_UNSOLLICITED )&&
				( std::string( (PSZ) connectRequest->sEquipment[0].aucEquipmentCallAddress).find("-TCP C") != std::string::npos )	)
			{
				eventManager.pushEvent( new EventSlaveDcnx(connectRequest) ); 
				DevIO::kit::ScreenMsg(DEVIO_SCR_WHITE, "\n pushEvent EventSlaveDcnx");
			}
			else
			{
				eventManager.pushEvent( new EventDisconnect(connectRequest) );
				DevIO::kit::ScreenMsg(DEVIO_SCR_WHITE, "\n pushEvent EventDisconnect");
			}
			break;
		}

		default:
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Unsupported request");
			connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_NOT_SUPPORTED;
	}
}

DWORD Interface::channelProcessing(LPVOID unused)
{
	char * nameMbxEvent = DevIOGetNameMbxEvent( (PSZ) m_szInternalName.c_str() );
	e_DEVIO_Status usErreur;
	
	do
	{
		DevIOAutoRequest<DEVIO_SRV_SEND> channelData = DevIOAutoRequestGeneric::waitForRequest(
			nameMbxEvent, "", usErreur, DEVIO_REQUEST_NO_WAIT );
		
		if ( usErreur == DEVIO_OK && channelData.rid() == DEVIO_RID_EVENT_CHANNEL  )
		{
			eventManager.pushEvent( new EventChannel(channelData) ); 
			DevIO::kit::ScreenMsg(DEVIO_SCR_WHITE, "\n pushEvent EventChannel");
		}
	}
	while ( !m_stopChannelProcessing );

	return 0;
}


//-----------------------------------------------------------------------------
// class Initializer
//-----------------------------------------------------------------------------
Interface::Initializer::Initializer(const std::string & szInternalName, const std::string & szServerName)
{
	e_DEVIO_Status usErreur = (e_DEVIO_Status) DevIOOpen( (PUCHAR)szInternalName.c_str(), (PUCHAR)szServerName.c_str() );

	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n <%s> - Server DevIO Connection %s \n")
		% szInternalName % DevIOStatus2Text(usErreur);

	if ( usErreur != DEVIO_OK ) throw InitError();
}

BOOL Interface::findTCommRegisterInAdd(std::string aDataAddress,PULONG apulRegister)
{
	if((aDataAddress.find("(")!= std::string::npos)&&(aDataAddress.find(")")!= std::string::npos)) 
	{					
		std::string s = aDataAddress.substr( (aDataAddress.find("(")+1) , (aDataAddress.find(")")-1) - (aDataAddress.find("(")) );
		std::istringstream iss(s);
		if( (iss >> *apulRegister)) 
			return TRUE;
	}
	return FALSE;
}

BOOL Interface::findFirstTCommRegister(PDEVIO_SRV_READWRITE aReadWriteDataRequest, PINT apiAddress,USHORT aIgnoreIOType)
{
	USHORT usNbFoundAData=0;
	ULONG ulMinRegister;
	for(USHORT usCmp=0;usCmp < aReadWriteDataRequest->usNumberOfData;usCmp++)
	{
		if(aReadWriteDataRequest->sObject[usCmp].usTypeIO != aIgnoreIOType)
		{
			std::string DataAddress((PCHAR) aReadWriteDataRequest->sObject[usCmp].aucAddress); 
			if((DataAddress.find("(")!= std::string::npos)&&(DataAddress.find(")")!= std::string::npos)) 
			{	
				ULONG ulRegister;
				std::string s = DataAddress.substr( (DataAddress.find("(")+1) , (DataAddress.find(")")-1) - (DataAddress.find("(")) );
				std::istringstream iss(s);
				if( !(iss >> ulRegister)) 
					return FALSE;		//on a une donnée avec une adresse invalide

				usNbFoundAData++;
				if(usNbFoundAData==1)
					ulMinRegister = ulRegister;
				if(ulMinRegister > ulRegister)
				{
					ulMinRegister = ulRegister; 	
				}
			}
		}
	}
	if(usNbFoundAData)
	{
		*apiAddress = (INT) ulMinRegister; //registre de 0 à 65535 mais stocker dans un INT!
		return TRUE;
	}
	return FALSE;

}
BOOL Interface::findLengthOfBlockTCommRegister(PDEVIO_SRV_READWRITE aReadWriteDataRequest,INT iTypeRegister,INT iFirstRegister,PINT apiLength,USHORT aIgnoreIOType)
{
	ULONG ulMaxRegister;
	ULONG ulFirst= (ULONG) iFirstRegister;
	ulMaxRegister = ulFirst;
	BOOL bFoundAData=FALSE;
	for(USHORT usCmp=0;usCmp < aReadWriteDataRequest->usNumberOfData;usCmp++)
	{
		if(aReadWriteDataRequest->sObject[usCmp].usTypeIO != aIgnoreIOType)
		{
			std::string DataAddress((PCHAR) aReadWriteDataRequest->sObject[usCmp].aucAddress); 
			if((DataAddress.find("(")!= std::string::npos)&&(DataAddress.find(")")!= std::string::npos)) 
			{	
				ULONG ulRegister;
				std::string s = DataAddress.substr( (DataAddress.find("(")+1) , (DataAddress.find(")")-1) - (DataAddress.find("(")) );
				std::istringstream iss(s);
				if( !(iss >> ulRegister)) 
					return FALSE;		//on a une donnée avec une adresse invalide

				bFoundAData = TRUE;
				if(ulRegister > ulMaxRegister)
				{
					ulMaxRegister = ulRegister; 	
				}
			}
		}
	}
	if(ulFirst == ulMaxRegister)
	{
		*apiLength = 1;
		return TRUE;
	}
	if(ulMaxRegister < ulFirst)
		return FALSE;

	if(bFoundAData)
	{
		ULONG ulLength;
		if(iTypeRegister == TCOMM_IO_ANALOG32)
			ulLength = ((ulMaxRegister - ulFirst)/2)+1; //une entité ANALOG32 prend 2 block!
		else
			ulLength = (ulMaxRegister - ulFirst)+1;

		*apiLength = (INT) ulLength; //
		return TRUE;
	}
	return FALSE;
}
USHORT Interface::ErrorTCommToDevIO(ULONG aErrorTComm)
{
	USHORT usError;
	switch(aErrorTComm)
	{
		case	ERR_TCOMM_INVALIDDEVICE:
		case	ERR_TCOMM_INVALIDTABLE:             
		case	ERR_TCOMM_INVALIDARGUMENT: 
			usError = DEVIO_BAD_CONFIG;
			break;
		case	ERR_TCOMM_OUTOFMEMORY:
			usError = DEVIO_TOO_SMALL;
			break;
		case	ERR_TCOMM_NOTIMPLEMENTED: 
			usError = DEVIO_NOT_SUPPORTED;
			break;
		case	ERR_TCOMM_UNKNOWNANSWERVERSION:
			usError = DEVIO_AUTHENTICATION_FAILURE;
			break;
		case	ERR_TCOMM_REQUESTNOTCOMPLETED: 
			usError = DEVIO_AUTHENTICATION_FAILURE;
			break;
		case	ERR_TCOMM_NOTFOUND:
			usError = DEVIO_TOO_SMALL;
			break;
		case	ERR_TCOMM_TBOXMEMORYCORRUPTED:      
		case	ERR_TCOMM_FILEERROR:                
		case	ERR_TCOMM_EOF:
			usError = DEVIO_SYSTEM_ERROR;
			break;
		case	ERR_TCOMM_ILLEGALREPLYLENGTH: 
			usError = DEVIO_TOO_SMALL;
			break;;
		case	ERR_TCOMM_NEGOTIATIONFAILED: 
			usError = DEVIO_NO_ANSWER;
			break;
		case	ERR_TCOMM_REQUEST46ERROR:
			usError = DEVIO_NO_OK;
			break;
		case	ERR_TCOMM_USERBREAK:
			usError = DEVIO_EQUIPMENT_DISCONNECTION;
			break;
		case	ERR_TCOMM_COMMERROR: 
			usError = DEVIO_TIMEOUT_RESPONSE;
			break;
		case	ERR_TCOMM_DISCONNECTED: 
            	usError = DEVIO_EQUIPMENT_DISCONNECTION;
			break;
		case	ERR_TCOMM_ILLEGALFUNCTION:	       
		case	ERR_TCOMM_ILLEGALDATAADDRESS:       
				usError = DEVIO_ILLEGAL;
			break;
		case	ERR_TCOMM_ILLEGALDATAVALUE:  
				usError = DEVIO_BAD_CONFIG;
			break;
		case	ERR_TCOMM_SLAVEDEVICEFAILURE: 
				usError = DEVIO_SYSTEM_ERROR;
			break;
		case	ERR_TCOMM_ACKNOWLEDGE:  
            	usError = DEVIO_OK;
			break;
		case	ERR_TCOMM_SLAVEDEVICEBUSY:
				usError = DEVIO_SYSTEM_ERROR;
			break;
		case	ERR_TCOMM_NEGATIVEACKNOWLEDGE:
			usError = DEVIO_NO_OK;
			break;
		case	ERR_TCOMM_MEMORYPARITYERROR:
			usError = DEVIO_FRAMING_ERROR;
			break;
		case	ERR_TCOMM_ILLEGALDATANUMBER:        
		case	ERR_TCOMM_ILLEGALLENGTH:            
		case	ERR_TCOMM_ILLEGALBYTECOUNT: 
				usError = DEVIO_ILLEGAL;
			break;
		case	ERR_TCOMM_TEMPORARYERROR:  
			usError = DEVIO_SYSTEM_ERROR;
			break;
		case	ERR_TCOMM_ACCESSDENIED:
			usError = DEVIO_ACCES_DENIED;
			break;
		case	ERR_TCOMM_ERASEFLASHFAILED:         
		case	ERR_TCOMM_WRITEFLASHFAILED:         
		case	ERR_TCOMM_FLASHCODEVOID:            
			usError = DEVIO_SYSTEM_ERROR;
			break;
		default:
			usError = DEVIO_NO_OK;
		break;
	}
	return usError;
}


Interface::Initializer::~Initializer()
{
	DevIOClose();
}

} }
