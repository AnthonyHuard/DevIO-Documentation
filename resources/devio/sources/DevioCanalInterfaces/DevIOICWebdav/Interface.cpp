//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2010					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4503 4251 4800 4996)
#endif
#include "Interface.h"
#include "DevIOKitTrace.h"
#include "DevIOKit.h"
#include "EventDeconnect.h"
#include "EventFileFound.h"
#include <vector>

namespace DevIO { namespace ICWebd {

//-----------------------------------------------------------------------------
// class Interface
//-----------------------------------------------------------------------------
PCSTR Interface::m_szVersion = "1.0";

DevIOParameterDescription Interface::m_parametersDescription[] =
{
	// Paramètres de la ligne de commande
	{ ParamIeServer,					"-SERVER" },
	{ ParamIeName,						"-NAME" },
	{ ParamIeHandle,					"-HANDLE" },
	{ ParamIeLog,						DEVIO_PREFIXE_LOG,	DevIOParameterDescription::NoValue },
	{ ParamIeSPdir,						"-SPOOL" },
	{ ParamIeDel,						"-DEL",	DevIOParameterDescription::NoValue},
	{ ParamIeArch,						"-ARCH"},
	// Dernier paramètre
	{ ParamLast }
};

Interface * Interface::pInterface = 0;

Interface::Interface()
	: parameters( sizeof(m_parametersDescription) / sizeof(m_parametersDescription[0]), m_parametersDescription )
	, m_timeToReceiveCaract(0)
	, m_FirstFreeIndex(0)
{
}

VOID Interface::main(INT argc, CHAR *argv[])
{

	pInterface = this;
	try
	{
		DevIOScreenSet( TRUE ); // à l'init on force l'affichage

		DevIOScreenMsg( DEVIO_SCR_RED, "(c) TECHNILOG 1999-2016 IC WebDav %s", m_szVersion );

		if (!parameters[ParamIeServer].in(argc, argv).getValue(DevIOParameter::vc8ToVc6( m_szServerName) ) ||
			!parameters[ParamIeName].in(argc, argv).getValue(DevIOParameter::vc8ToVc6(m_szInternalName)) ||
			!parameters[ParamIeHandle].in(argc, argv).getValue(m_hHandle))
		{
			throw InitError("Error: Bad parameters");
		}
		
		Initializer initializer(m_szInternalName, m_szServerName);
		m_bLog = parameters[ParamIeLog].in(argc, argv).isSet();
		m_DelFiles=parameters[ParamIeDel].in(argc, argv).isSet();
		parameters[ParamIeArch].in(argc, argv).getValue(DevIOParameter::vc8ToVc6(m_Archdir));
		m_timer = std::auto_ptr<DevIOTimer>(new DevIOTimer);
		m_timer->setCallBack(this, &Interface::timerTimeout);
		parameters[ParamIeSPdir].in(argc, argv).getValue(DevIOParameter::vc8ToVc6(m_spooldir));
			
		
		// Démarrer les threads
		DevIOTimerInit(TRUE);
		eventManager.startEventProcessing();
		DevIOAutoRequest<DEVIO_SRV_HEADER> stopRequest;
		e_DEVIO_Status usErreur;
				
		do
		{			
			// on est déclaré dans le système DEVIO
			// on se place à l'écoute de demandes issues du serveur
			DevIOAutoRequest<DEVIO_SRV_HEADER> request = DevIOAutoRequestGeneric::waitForRequest(
				m_szInternalName.c_str(), m_szServerName.c_str(), usErreur, DEVIO_REQUEST_WAIT, false );

			if ( usErreur == DEVIO_OK )
			{
				// on traite la demande.
				switch ( request.rid() )
				{
					case DEVIO_RID_INIT_INTERFACE_CHANNEL:
						// Initialisation de l'interface canal
						initInterface( request );
						break;
					
					case DEVIO_RID_CONNECTION:
						// Connexion du canal
						eventManager.pushEvent( new EventConnection( request ) );
						break;
					
					case DEVIO_RID_DISCONNECTION:
						// Arrêt du polling de drives Webdav et Déconnexion du canal
						eventManager.pushEvent( new EventDeconnect( request ) );
						break;

					case DEVIO_RID_STOP :
						// arret de l'interface
						usErreur = DEVIO_WAIT_INIT; 
						stopRequest = request;
						break;

					default :
						// la demande est inconnue : on signale l'erreur dans le statut
						request->sStatus.usChannelInterface = DEVIO_NOT_SUPPORTED;
						break;
				}
			}
		}
		while( (usErreur == DEVIO_OK) || (usErreur == DEVIO_NO_DATA) );


		m_timer->stop();
		m_timer.release();
		// Arrêter les threads
		eventManager.stopEventProcessing();
		webdrvs.clear();
		DevIOTimerUninit();
	}
	catch (const InitError &)
	{
		// en erreur de lancement !!
		Beep(1000,1000);
		Sleep(20000);
	}
}

void Interface::initInterface(DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_CHANNEL> initInterfaceRequest)
{
	std::string parameterTime = PRAM_TIME;
	PSZ logPath = DevIOSetGetLogPathFromDataBase( initInterfaceRequest->pszDataBase );

	DevIOSetDataBasePath(initInterfaceRequest->pszDataBase);
	DevIOScreenMsgLog(m_bLog, (PSZ)m_szInternalName.c_str(), DEVIO_DEFAULT_LOG_SIZE);

	m_logPath = std::string(initInterfaceRequest->pszDataBase);
	m_channelInterface = initInterfaceRequest->sChannelInterface;
	m_channel = initInterfaceRequest->sChannel;
	m_defaultChannelParameters = initInterfaceRequest->sChannelParameters;

	this->spollStack.ClearStack();this->spollStack.m_already=false;
	this->spollStack.m_StopPolling=false;this->spollStack.m_skip=false;

	initInterfaceRequest->sHeader.sStatus.usBoard = DEVIO_OK;
	initInterfaceRequest->sHeader.sStatus.usChannel = DEVIO_OK;
	initInterfaceRequest->sHeader.sStatus.usChannelInterface = DEVIO_OK;
}

Interface::Initializer::Initializer(const std::string & szInternalName, const std::string & szServerName)
{
	e_DEVIO_Status usErreur = (e_DEVIO_Status) DevIOOpen( (PUCHAR)szInternalName.c_str(), (PUCHAR)szServerName.c_str() );
	
	DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n(c) TECHNILOG 1999-2014 IC WEBDAV %s" ) % m_szVersion;
	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n <%s> - Server DevIO Connection %s \n")
		% szInternalName % DevIOStatus2Text(usErreur);

	if ( usErreur != DEVIO_OK ) throw InitError("Error: Initialization error");
}

Interface::Initializer::~Initializer()
{
	DevIOClose();
}

void Interface::timerTimeout(const DevIOTimerEvent & event)
{
	
}

void Interface::startTimer(unsigned long delay)
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n -> WAIT %i secondes OK \n")% (delay/1000);
	m_timer->start(delay);
}

void Interface::stopTimer()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Stop Timer s in INTERFACE");
	m_timer->stop();
}

void Interface::SpollStack::ClearStack()
{
	m_stvStackDrv.clear();m_stvStackUsr.clear();m_stvStackPwd.clear();
	m_stvStackCid.clear();m_Stacksize=0;
}

void Interface::SpollStack::AddWebDrvStack(std::vector<std::string>drvParams)
{
	try{
		this->m_skip=true;
		USHORT fIndex = pInterface->m_FirstFreeIndex;
		if(fIndex>0)
		{//reuse uniquement le dernier index libéré
			m_stvStackDrv[fIndex] = drvParams[0];
			m_stvStackUsr[fIndex] = drvParams[1];
			m_stvStackPwd[fIndex] = drvParams[2];
			m_stvStackCid[fIndex] = drvParams[3];
			pInterface->m_FirstFreeIndex = 0;
		}else{
			m_stvStackDrv.push_back(drvParams[0]);
			m_stvStackUsr.push_back(drvParams[1]);
			m_stvStackPwd.push_back(drvParams[2]);
			m_stvStackCid.push_back(drvParams[3]);
		}
		m_Stacksize=m_stvStackDrv.size();
		this->m_skip=false;
	}
	catch(std::exception &e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n -> Error when tryng to add wedrive to stack %s\n")%e.what();

	}
}

void Interface::SpollStack::RemWebDrvStack(const int &indx){
	this->m_skip=true;
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n -> %s Removed from polling stack \n")%m_stvStackDrv[indx];
	std::string strEqAddress = m_stvStackCid[indx];
	WebDrvInListPtr webdrv = Interface::global().webdrvs.findOrCreate(strEqAddress);
	m_stvStackDrv[indx]="";//chemin réseau
	m_stvStackUsr[indx]="";//user
	m_stvStackPwd[indx]="";//password
	m_stvStackCid[indx]="";//Equ calladdress
	pInterface->m_FirstFreeIndex = indx;
	webdrv->notifyUnsolicitedDisconnection();
	this->m_skip=false;
}

void Interface::StartPollWdrv(std::vector<std::string> &strparams)
{	
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n -> %s Added to polling stack \n")%strparams[0];
	this->spollStack.m_StopPolling=true;//arret du polling
	this->spollStack.AddWebDrvStack(strparams);//mise a jour stack
	this->spollStack.m_skip=false;
	this->spollStack.m_StopPolling=false;
	if(!this->spollStack.m_already){
	//lancement du thread de polling des drives Webdav
	m_fileProcessingThread.start( this, &Interface::checkfiles );}
}

void Interface::StopPollWdrv(void)
{
	//arret du polling et clear stack
	this->spollStack.m_StopPolling=true;
	this->spollStack.ClearStack();
	WNetCancelConnection2(m_locdrv.c_str(),0,true);
}

DWORD Interface::checkfiles( LPVOID lpParameter ) volatile
{
	WIN32_FIND_DATA File;
	HANDLE hSearch;
	spollStack.m_already=true;
	std::string stwdfile;
	int Didx=0;int nbFiles=0;
	do{
		if(!pInterface->spollStack.m_skip){
		//monter le webdrv
		int Maxidx=pInterface->spollStack.m_Stacksize;
		if(pInterface->connectDrv(Didx)==NO_ERROR){
				Sleep(1000);
				stwdfile=pInterface->m_locdrv +"\\*.xls" ;
				LPCSTR sSearchCrit = stwdfile.c_str();
				hSearch = FindFirstFile(sSearchCrit, &File);
				if (hSearch != INVALID_HANDLE_VALUE)
					{
						do {
							nbFiles++;
							pInterface->m_stvFileStack.push_back(File.cFileName);
							} while (FindNextFile(hSearch, &File));
				
						if(nbFiles>0){	//on traite les fichiers trouvés avant de démonter le WdDrive
						
								std::string srcdrv =  pInterface->spollStack.m_stvStackDrv[Didx];
								DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n -> PROCESSING %s FILES FROM ->  %s\n")%nbFiles%srcdrv;

									if(pInterface->processWdFiles( pInterface->m_stvFileStack, pInterface->m_stvFileStack.size(),Didx)==NO_ERROR)
									{
										pInterface->m_stvFileStack.clear();
									}else{	
										std::string srcdrv = pInterface->spollStack.m_stvStackDrv[Didx];
										DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n -> ERROR WHILE PROCESSING FILES-> Bad files setup for drive %s\n")% srcdrv;
									}
						}else{
								
								pInterface->m_stvFileStack.clear();
						}
					}else{
							std::string srcdrv =  pInterface->spollStack.m_stvStackDrv[Didx];
							DevIO::kit::ScreenMsg(DEVIO_SCR_WHITE, "\n ->  No files found on ->  %s\n")%srcdrv;
				}
				FindClose(hSearch);
				}
		Didx++;nbFiles=0;
		if(Didx==Maxidx)Didx=0;
		
		}
	Sleep(1500);
	}while (!pInterface->spollStack.m_StopPolling);
	
	pInterface->spollStack.m_already=false;
	pInterface->spollStack.m_StopPolling=false;
	return NO_ERROR;
}

USHORT Interface::processWdFiles(std::vector<std::string> wdfiles,int nbFiles,int IdxStack)
{
 
	USHORT usError;

	for (int i=0;i<=nbFiles-1;i++)
	{
	
		try{	
					std::string LocName=m_locdrv+('\\')+ wdfiles[i];
					LPCSTR cName = LocName.c_str();
					std::string ForName=m_spooldir+('\\')+wdfiles[i];
					LPCSTR rName = ForName.c_str();
				//***		si PARAMETRE m_DelFiles sur le lecteur webdav	
				if(m_DelFiles){
						if(MoveFileA(cName,rName)!=ERROR_ACCESS_DENIED){
							//*** Notification fichier trouvé 
							eventManager.pushEvent( new EventFileFound(this->spollStack.m_stvStackCid[IdxStack],ForName) );	
							usError=DEVIO_OK;
						}else{
							//***si pas de droits pour effacer le fichier ou effacement en echec on démonte le webdrive
							DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n -> PERMISSION DENIED-> Unable to delete files WebDav drive %s removed from stack \n")% spollStack.m_stvStackDrv[IdxStack];
							pInterface->spollStack.RemWebDrvStack(IdxStack);//remove drive form stack
							usError=DEVIO_NO_OK;
						}
				}//*** archivage des fichiers sur le Webdrive
				 else{
					 if(this->spollStack.m_stvStackDrv[IdxStack].length()>0)
					 {
						bool chkdir = createBackupDir(this->spollStack.m_stvStackDrv[IdxStack],IdxStack);
						if(!chkdir){
							DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ->Unable to create archive folder on WebDav drive\n");
							return DEVIO_NO_OK;
						}
					 }else{
						return DEVIO_NO_OK;
					 }
								std::string strDirectory;
								if(m_Archdir.length()==0){
										strDirectory= m_backdrv+"\\historical\\";
								}else{
										strDirectory= m_backdrv+"\\" + m_Archdir + ("\\");
								}
			
						std::string ArchName=strDirectory + wdfiles[i];
						LPCSTR Aname = ArchName.c_str();
			
						//*** copie du fichier vers le dossier historical
						Sleep(250);
						BOOL chkf = CopyFile(cName,Aname,false);
						Sleep(250);
						if(chkf){//*** copie de sauvegarde effectuée on peut déplacer le fichier	
							BOOL chkMove = CopyFile(cName,rName,false);
							Sleep(250);
							//*** Notification fichier trouvé 
							if(chkMove){
										DeleteFile(cName);
										eventManager.pushEvent( new EventFileFound(this->spollStack.m_stvStackCid[IdxStack],ForName) );
										usError=DEVIO_OK;
							}else{
										DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n -> PERMISSION DENIED-> Unable to archive file %s on WebDav drive %s \n")%rName%GetLastError();
										usError=DEVIO_NO_OK;
							}
				
						}else{	
								DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n -> Unable to archive file %s Error %s \n")%cName%GetLastError();
								DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n -> Unable to archive file %s on WebDav drive %s \n")%cName% Aname;
								pInterface->spollStack.RemWebDrvStack(IdxStack);//remove drive form stack
								usError=DEVIO_NO_OK;
				
						}
						//*** OP terminée on démonte le drive
						 WNetCancelConnection2(m_backdrv.c_str(),0,true);
		
					}
		}
		catch(...)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n -> Error while processing file \n");
			usError=DEVIO_NO_OK;
		}
	}//for
	return usError;
}

int Interface::connectDrv(int &DrvIdx) 
{
	if(this->spollStack.m_stvStackDrv[DrvIdx].length()==0)return ERROR_INVALID_PARAMETER;//pas de params ->exit
	DWORD dwRetValcreate, dwRetValdelete;
	NETRESOURCE nr; DWORD dwFlags;
	memset(&nr, 0, sizeof (NETRESOURCE));
	LPSTR srpath = const_cast<char *>(this->spollStack.m_stvStackDrv[DrvIdx].c_str());
	nr.lpLocalName ="";
    nr.lpRemoteName =srpath;
	m_locdrv=srpath;
	nr.lpProvider = NULL;
	nr.dwType = RESOURCETYPE_DISK;
	dwFlags = CONNECT_TEMPORARY;
	USHORT usError = NO_ERROR;
	dwRetValcreate = WNetAddConnection2(&nr,this->spollStack.m_stvStackPwd[DrvIdx].c_str(),
									this->spollStack.m_stvStackUsr[DrvIdx].c_str(), dwFlags);

	if(dwRetValcreate==ERROR_BAD_NETPATH)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n -> NETWORK_ERROR-> Unable to connect WebDav drive %s removed from stack \n")% srpath;
		usError = ERROR_INVALID_PARAMETER;
	}

	if(dwRetValcreate==ERROR_ALREADY_ASSIGNED)//drive is already mounted
	{
		dwRetValdelete = WNetCancelConnection2(nr.lpRemoteName,0,true);
		if(dwRetValdelete==NO_ERROR)
		{

			dwRetValcreate = WNetAddConnection2(&nr,this->spollStack.m_stvStackPwd[DrvIdx].c_str(), this->spollStack.m_stvStackUsr[DrvIdx].c_str(), dwFlags);
			
				if(dwRetValcreate!=NO_ERROR){
					DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n -> INVALID_PARAMETERS-> Unable to connect WebDav drive %s removed from stack \n")% srpath;
					usError = ERROR_INVALID_PARAMETER;
				}
		}
			
	}else{
	
		if( dwRetValcreate!= NO_ERROR)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n -> INVALID_PARAMETERS-> Unable to connect WebDav drive %s removed from stack \n")% srpath;
			usError = ERROR_INVALID_PARAMETER;
		}
	}
	
	if(usError!= NO_ERROR)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n -> ERROR while connecting WebDav drive %s \n")% srpath;
		this->spollStack.RemWebDrvStack(DrvIdx);
	}else{
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n -> Polling WebDav drive %s \n")% srpath;
	}
	return usError;
}

bool Interface::createBackupDir(std::string strFullPath, int &drvindex){
if(!m_DelFiles){// archive fichier sur le Webdrive
	DWORD dwRetValcreate2;
	std::string drvback;
	NETRESOURCE nr2; DWORD dwFlags2;
	memset(&nr2, 0, sizeof (NETRESOURCE));
	size_t found = strFullPath.rfind("\\");
	
	if(found != std::string::npos)
		strFullPath.erase(found);
	
	drvback=strFullPath;
	LPSTR srpath = const_cast<char *>(strFullPath.c_str());
	nr2.lpLocalName ="";
    nr2.lpRemoteName =srpath;
	pInterface->m_backdrv=srpath;
	nr2.lpProvider = NULL;
	nr2.dwType = RESOURCETYPE_DISK;
	dwFlags2 = CONNECT_TEMPORARY;

	dwRetValcreate2 = WNetAddConnection2(&nr2,this->spollStack.m_stvStackPwd[drvindex].c_str(),	this->spollStack.m_stvStackUsr[drvindex].c_str(), dwFlags2);
	std::string strDirectory;

	if(dwRetValcreate2 == ERROR_ALREADY_ASSIGNED){
		WNetCancelConnection2(m_backdrv.c_str(),0,true);
		dwRetValcreate2 = WNetAddConnection2(&nr2,this->spollStack.m_stvStackPwd[drvindex].c_str(),	this->spollStack.m_stvStackUsr[drvindex].c_str(), dwFlags2);
	}

	if(dwRetValcreate2 == NO_ERROR){ 

		if(m_Archdir.length()==0){

						strDirectory = drvback+("\\historical\\");
		
		}else{
						
						strDirectory = drvback + ("\\") + m_Archdir + ("\\");
		
		}
		LPCTSTR backDirectory=strDirectory.c_str();
		
		CreateDirectory(backDirectory,NULL);

	}else{

	return false;

	}

}
	return true;
	
}


} }
