//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2010					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4503 4251 )
#endif

#include "Interface.h"
#include "EventConnect.h"
#include "EventChannel.h"
#include <DevIOKitTrace.h>
#include "Equipment.h"
#include <iostream>

namespace DevIO { namespace IEWdav {

class InitError : public ServNT::ErrorMessage<InitError> {};

//-----------------------------------------------------------------------------
// class Interface
//-----------------------------------------------------------------------------
PCSTR  Interface::m_szVersion = "V1.0b";

DevIOParameterDescription Interface::m_parametersDescription[] =
{
	// Paramètres de la ligne de commande
	{ ParamIeServer,					"-SERVER" },
	{ ParamIeName,						"-NAME" },
	{ ParamIeLog,						DEVIO_PREFIXE_LOG,	DevIOParameterDescription::NoValue },
	{ ParamIeDataMode,					"-DATA",			DevIOParameterDescription::NoValue },
	{ paramIeFileSend,					"-SEND",			DevIOParameterDescription::NoValue },
	{ ParamIePathToFiles,				"-SPOOL"},
	
	// Dernier paramètre
	{ ParamLast }
};

Interface * Interface::pInterface = 0;

//*************************************************************************************************************
Interface::Interface()
	: parameters( sizeof(m_parametersDescription) / sizeof(m_parametersDescription[0]), m_parametersDescription )
	, m_defaultTimeout( 30000 )
	, m_defaultMaxRetry( 3 )
	, m_bLog(false)
	, m_stopChannelProcessing( false )
	, m_stopPollingDir( false )
	, m_lock(false)
	, m_DataMode(false)
	, m_FileSend(false)
	, m_inactivityTimeout(30)
{
}

VOID Interface::main(INT argc, CHAR *argv[])
{
	pInterface = this;
	try
	{

		DevIOScreenSet(TRUE); // à l'init on force l'affichage

		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "(c) TECHNILOG 1999-2017 %s %s" ) % "WebDav Drives Interface" % m_szVersion;

		if (!parameters[Interface::ParamIeServer].in(argc, argv).getValue(DevIOParameter::vc8ToVc6(m_szServerName)) ||
			!parameters[Interface::ParamIeName].in(argc, argv).getValue(DevIOParameter::vc8ToVc6(m_szInternalName)) )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Bad parameters");
			throw InitError::create("Error: Bad parameters");
		}

		m_bLog  = parameters[Interface::ParamIeLog].in(argc, argv).isSet();
		parameters[ParamIePathToFiles].in(argc, argv).getValue(DevIOParameter::vc8ToVc6( m_pathXML ));
		parameters[Interface::ParamIeEqInactivityTimeout ].in(argc, argv).getValue(m_inactivityTimeout);
		m_DataMode=parameters[Interface::ParamIeDataMode].in(argc, argv).isSet();//NFP
		m_FileSend=parameters[Interface::paramIeFileSend].in(argc, argv).isSet();//NFP

		m_prgPath=argv[0];//need pour initialiser la dll archives
		
		if(m_DataMode){m_FileSend=false;}//si mode data, pas de tranmission fichier
	
		// Démarrer les threads
		Initializer initializer(m_szInternalName, m_szServerName);

		DevIOAutoRequest<DEVIO_SRV_HEADER> stopRequest;
		DevIOTimerInitializer timerInitializer( TRUE );
		EquipmentsInitializer equipmentsInitializer(equipments);
		EventManagerStarter eventManagerStarter(eventManager);
		ChannelInitializer channelInitialize(m_channelProcessingThread);
			
		e_DEVIO_Status usErreur;

		do
		{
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
						// eventManager.pushEvent( new EventReadWriteData( request ) );
						break;

					case DEVIO_RID_STOP :
						// arret de l'interface
						usErreur = DEVIO_WAIT_INIT; 
						stopRequest = request;
						m_lock=true;
						this->ARCHdllattach(m_lock);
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

	m_dataBasePath = setupRequest->pszDataBase;
	m_defaultTimeout = setupRequest->sEquipmentInterface.ulTimeOut;
	m_defaultMaxRetry = setupRequest->sEquipmentInterface.usMaxRetry;
	setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
	this->SpoolerInit();
	if(!m_DataMode)
	{
		// mode NODATA, on active la liaison directe avec la Dll 

		if(m_FileSend)
		{
			// si mode NODATA + transf fichier active la liaison directe avec la Dll  
			if(this->ARCHdllattach(m_lock)==DEVIO_OK)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n DevIOIEDLLThingworx.dll loaded successfully \n");
			}
		}
	}
	else
	{
		if(m_pathXML.length()>0)
		{
			//mode data et path ok on démarre le traitement fichiers
			//	this->startFileProcessing();
			//}else{//pas de path en parametre
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Bad parameters path to files missing \n");
		}
		//aucun mode correct
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Bad parameters or DevIOIEDLLThingworx missing \n");
			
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
			eventManager.pushEvent( new EventConnect(connectRequest) );
			break;
		}

		case DEVIO_DISCNX:
		case DEVIO_DCNX_UNSOLLICITED:
		{
			eventManager.pushEvent( new EventDisconnect(connectRequest) );
			break;
		}

		default:
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Unsupported request");
			connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_NOT_SUPPORTED;
	}
}
//------------------------------------------------------------------------------
//	class  files process
//------------------------------------------------------------------------------
//*** Démarrage du thread de recherche des fichier .
VOID Interface::startFileProcessing() volatile
{
	m_pollingDirThread.start( this,&Interface::fileProcessing );
};

//*** Arrêt du thread de recherche des fichiers.
VOID Interface::stopFileProcessing() volatile
{
	m_stopPollingDir = true;
	m_pollingDirThread.wait();
};

//*** Recherche des fichiers  dans le chemin passé en parametre au démarrage.
DWORD Interface::fileProcessing( LPVOID lpParameter ) volatile 
{
	std::string pathFile, pathLastFile, fileExt, fileFullName;
	HANDLE hFirstFile;
	BOOL bNextFile;
	WIN32_FIND_DATA sJobInfos;
	std::string* sfilePath = const_cast<std::string*>(&m_pathXML);
	pathFile = *sfilePath;
	fileFullName=*sfilePath;
	fileFullName+="\\";
	fileExt += "\\*.xml";

	pathFile+= fileExt;
	DevIOScreenMsg( DEVIO_SCR_BLACK, "\n Starting files polling  : %s", pathFile.c_str() );
	const char* sSearchCrit=pathFile.c_str();
	do
	{
		try
		{
			hFirstFile = FindFirstFile( sSearchCrit, &sJobInfos );
			if( hFirstFile != INVALID_HANDLE_VALUE )
			{
				do
				{	
					std::string cfName;cfName+=sJobInfos.cFileName;					
					std::string fName=fileFullName+cfName;					
					DevIOScreenMsg( DEVIO_SCR_BLACK, "\nFound file: %s", fName.c_str());
					cfName.clear();fName.clear();
					bNextFile = FindNextFile( hFirstFile, &sJobInfos );
				} while( bNextFile );

				FindClose( hFirstFile ); 
				Sleep( 2000 );
			}
		}
		catch ( const std::exception &e )
		{
		std::cout << std::endl << " " << e.what() << std::endl;
		}
	}while ( !m_stopPollingDir );

	return 0;
};
//-----------------------------------------------------------------------------
// class Initializer
//-----------------------------------------------------------------------------
Interface::Initializer::Initializer(const std::string & szInternalName, const std::string & szServerName)
{
	e_DEVIO_Status usErreur = (e_DEVIO_Status) DevIOOpen( (PUCHAR)szInternalName.c_str(), (PUCHAR)szServerName.c_str() );

	DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n(c) TECHNILOG 1999-2017 WebDav Drives Interface %s" ) % m_szVersion;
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
	m_stopChannelProcessing = true;
	m_channelProcessingThread.wait();
}

DWORD Interface::ChannelInitializer::channelProcessing(LPVOID unused)
{
	char * nameMbxEvent = DevIOGetNameMbxEvent( (PSZ) Interface::global().internalName().c_str() );
	e_DEVIO_Status usErreur;
	
	do {
		DevIOAutoRequest<DEVIO_SRV_SEND> channelData = DevIOAutoRequestGeneric::waitForRequest(
			nameMbxEvent, "", usErreur, DEVIO_REQUEST_NO_WAIT );
		
		if ( usErreur == DEVIO_OK && channelData.rid() == DEVIO_RID_EVENT_CHANNEL  )
		{
			try 
			{
				switch ( channelData->sStatus.usChannel )
				{
				case DEVIO_OK:
				case DEVIO_DISCONNECTION:
					Interface::global().eventManager.pushEvent( new EventChannel(channelData) );
					break;
				case DEVIO_INCOMING_CALL:
				//	Interface::global().eventManager.pushEvent( new EventIncomingFile(channelData) );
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
	}
	while ( !m_stopChannelProcessing );

	return 0;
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

void Interface::SpoolerInit()
{
	//Scan le filepath	et reinitialise le statur des fichiers non traités ou partiellement par une cession interrompue
	WIN32_FIND_DATA File;
	HANDLE hSearch;
	std::string strRpath = m_pathXML + "\\*.xls";
	LPCSTR sSearchCrit = strRpath.c_str();
	std::string ShortFileName, oldFileName, FailName;
	hSearch = FindFirstFile(sSearchCrit, &File);
	USHORT maxNbFiles = 10;		
	if (hSearch != INVALID_HANDLE_VALUE)
	{
		do {//* liste des fichiers a traiter
			ShortFileName = File.cFileName;
			size_t found = ShortFileName.rfind("FAIL_");
			size_t found2 = ShortFileName.rfind("BUSY_");
			size_t found3 = ShortFileName.rfind("ERROR_");
			size_t found4 = ShortFileName.rfind("SENDING_");
			if (found <= ShortFileName.size()||found2 <= ShortFileName.size()||found3 <= ShortFileName.size()||found4 <= ShortFileName.size())
			{
				//* fichier statut FAIL BUSY ou ERROR traités par la DLL
			}
			else
			{
				FailName = m_pathXML + ("\\FAIL_") + ShortFileName;
				oldFileName = m_pathXML + ("\\") + ShortFileName;
				USHORT rname = rename(oldFileName.c_str(), FailName.c_str());
				if(rname !=0)
				{
					FailName = m_pathXML + ("\\ERROR_") + ShortFileName;
					USHORT rname = rename(oldFileName.c_str(), FailName.c_str());
				}
			}
			//* réinitialise les fichiers "SENDING_" en "FAIL_"
			if(found4 <= ShortFileName.size())
			{
				oldFileName = m_pathXML + ("\\") + ShortFileName;
				ShortFileName.erase(0, 8);
				FailName = m_pathXML + ("\\FAIL_") + ShortFileName;
				USHORT rname = rename(oldFileName.c_str(), FailName.c_str());
				if(rname !=0)
				{
					FailName = m_pathXML + ("\\ERROR_") + ShortFileName;
					USHORT rname = rename(oldFileName.c_str(), FailName.c_str());
				}
			}
		} while (FindNextFile(hSearch, &File));

		FindClose(hSearch);
	}
}

USHORT Interface::ARCHdllattach(bool &m_lock)
{
	USHORT usError;
	PSZ P1,P2,P3;
	if(!m_lock)
	{
		DLLhdl = LoadLibrary("DevIOIEDLLThingworx");
		if (DLLhdl != NULL)
		{
			archdllinit = (ARCHDLLINIT)GetProcAddress(DLLhdl, "DevIOArchivesDBOpen");
			archdlltrigg = (ARCHDLLTRIGG)GetProcAddress(DLLhdl, "DevIOArchivesTrigger");
			if (!archdlltrigg | !archdllinit)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ERROR Dll DevIOArchivesThingWorx not loaded");
				FreeLibrary(DLLhdl);
				m_lock = false;
				usError=DEVIO_NO_OK;
			}
			else
			{
				size_t found = m_prgPath.rfind("\\DevIOIEWebDav.exe");//--
				std::string strv = m_prgPath.substr(0, found);
				P3 = (PSZ)"";
				P2 = (PSZ)m_dataBasePath.c_str();
				P1 = (PSZ)strv.c_str();
				usError = this->archdllinit(P1,P2,P3);
				m_lock = true;
				usError = DEVIO_OK;
			}
		}
		else
		{
			usError = DEVIO_NO_OK;
		}
	}
	else
	{
		FreeLibrary(DLLhdl);
		m_lock = false;
		usError = DEVIO_OK;
	}

	return usError;
}

USHORT Interface::SetDllTrigger(std::string ftsend, std::string equipName) 
{
USHORT usretval; 
	
	if(m_lock && !m_DataMode && m_FileSend)
	{
		usretval = archdlltrigg((PSZ)ftsend.c_str(),(PSZ)equipName.c_str());

		if(usretval == DEVIO_OK)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n dll trigged for file processing");
						
		}
		else
		{
			if(usretval==DEVIO_BUSY)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n dll BUSY");
				std::string busyName = m_pathXML + ("\\BUSY_") + ftsend;
				std::string oldFileName = m_pathXML + ("\\") + ftsend;
				USHORT rname = rename(oldFileName.c_str(), busyName.c_str());

				if(rname !=0)
				{
					std::string errorName = m_pathXML + ("\\ERROR_") + ftsend;
					std::string oldFileName = m_pathXML + ("\\") + ftsend;
					USHORT rname = rename(oldFileName.c_str(), errorName.c_str());
				}
			}
			if (usretval == DEVIO_NO_OK)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n dll trig error");
			}
		}
	}
	else
	{
		if (!m_lock && !m_DataMode && m_FileSend)
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ERROR Dll DevioArchivesThingworx not loaded");
		usretval = DEVIO_NO_OK;
	}

	return usretval;
}

} }
