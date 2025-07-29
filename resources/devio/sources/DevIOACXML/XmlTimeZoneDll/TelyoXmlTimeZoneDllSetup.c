/******************************************************************************/
//
// NOM DU FICHIER: TelyoXmlTimeZoneDllSetup			
//								
//   COMMENTAIRES:				
//
//   Fichier des fonctions d'initialisation des Librairies dynamiques 
//  de gestion des programmes horaires des équipements pilotés par DEVIO dans le
//  cadre du projet TELYO III (ELYO PARIS sous sous-traitance CGI PARIS).
//
//   COMPILATION :	XmlTimeZoneDll.dwp sous Visual Studio V6 Microsoft
//					
//   LIBRAIRIE   :	DevIOApi.lib, DevIODiscoveryTelyo.lib
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette -    E.DECKE			28/09/2007

// Rq : DevIO est un produit déposé à l'Agence de Protection des Programmes.
//
/******************************************************************************/
#pragma warning(disable: 4091)
#define INCL_BASE

#include <windows.h>	       

#include <direct.h>

#include <errno.H>

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>

#include <sys\types.h>
#include <sys\stat.h>

 
#include "DevIOCreateThread.h"
#include "DevIO.h"
#include "DevIoKit.h"

#include "DevIODbManagement.h"
#include "DevIOKitXMLTimeZone.h"

#include "libxml/parser.h"

#include "libxml/tree.h"

#include "TelyoXmlDiscoveryImportSetupDll.h"

TELYO_DISCOVERY_CONTEXT TelyoTimeZone;	// contexte de données globales de la DLL


extern VOID TelyoSaveAllTimeZoneXml(CHAR aucDirFileBusy[]);
extern VOID TelyoSetupResult(PCHAR pcXmlFileName,xmlDocPtr psXMLDocument,xmlNode *psXMLRootElement,
					  USHORT usErreur);

extern DEVIO_API USHORT DevIODisconnect2(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
										enum e_DEVIO_Access usAcces,
										_PDEVIO_STATUS psStatus,PUSHORT pusObjectState,
										_PDEVIO_TIME psTime,_PDEVIO_ID psDevIOId,
										 PSZ pszConnectionName);

extern VOID TelyoXMLSetErrorOnNode(xmlNode *psNode,USHORT usErreur);

extern DWORD WINAPI PlanningThreadProcessRequest(LPVOID unused);


INT TelyoCreateDir(CHAR achPathXml[])
{
INT iRet=TRUE;
PCHAR pchSubDir,pchEndSubDir;
USHORT usCmp;

	pchSubDir = pchEndSubDir = achPathXml ;

	// on crée successivement les répertoires et sous répertoires...
	for(usCmp = 0 ; usCmp < strlen(achPathXml) ; usCmp++)
	{
		if((achPathXml[usCmp] == '/') || (achPathXml[usCmp] == '\\') )
		{
			pchEndSubDir = &achPathXml[usCmp] ;
			*pchEndSubDir = 0 ;

			iRet = _mkdir(pchSubDir);

			if(iRet)
			{
				if(errno == EEXIST)
				{
					// pas d'erreur, le répertoire existe déjà.
					iRet = FALSE ;
				}
			}

			*pchEndSubDir = '/' ;
		}
	}

	iRet = _mkdir(pchSubDir);

return(iRet);
}

/*

	ENTREES :

-PATH_XML : paramètres de lancement de type "-PATH_XML <répertoire racine des fichiers XML >",
			précisé dans le fichier <ServerStartArg.txt>, fichier standard de DevI/O.
			Ce paramètre précise le répertoire racine des sous-répertoires associés
			aux échanges de fichiers entre le serveur DevI/O et TELYO III.
			Ces répertoires et fichiers sont stockés sur un serveur physique différent 
			des serveurs d'acquisition. 
			Un répertoire est associé à chaque serveur physique d'acquisition.

	SORTIES :

PATH_XML/TimeZone/Request " : répertoire associé à la dépose des fichiers de demande d'TimeZone.
PATH_XML/TimeZone/Response " : répertoire associé à la dépose des fichiers de réponse d'TimeZone.

	TRAITEMENT :

-Mémorisation des différents chemins " PATH_XML/xxxx/Request et " PATH_XML/xxxx/Response ",
  DEVIO_DB_TELYO et DEVIO_DB_TELYO_MODELS ;
-Lancement du traitement d'abonnement aux modifications du contenu du répertoire
  PATH_XML/discovery/Request associé à la dépose des fichiers de demande d'auto découverte

*/




DEVIO_DISCOVERY USHORT DevIODllPlugInSetup(DEVIO_DISCOVERY_DLL_SETUP_PARAMETERS sParameters,
										   PSZ pszErrorMsg)
{
USHORT usErreur = DEVIO_OK;
USHORT iCmp = 0 ;
CHAR achPathXml[MAX_PATH+1];

	// mémoriser les paramètres reçus
	TelyoTimeZone.sParameters = sParameters ;

	// on reçoit les arguments de lancement du serveur : on recherche 
	// -PATH_XML 

	// problème de temps de chargement si les répertoires ne sont pas précisés
	// par defaut, base modèle = base devio et chemin XML = chemin base (meme niveau que _DB_BIN)
	sprintf( TelyoTimeZone.achRootPathXml, "%s_XML", sParameters.achDataBase );

	TelyoTimeZone.hsemStop = CreateSemaphore(0, 0, 1, 0);

	while(iCmp < sParameters.iArgc )
	{
		if(_stricmp(sParameters.ppcArgv[iCmp],ARG_PATH_XML) == 0 )
		{	
			// on reçoit le répertoire racine : on mémorise ce répertoire.
			strcpy(TelyoTimeZone.achRootPathXml, sParameters.ppcArgv[iCmp+1]);
					
			iCmp += 1;
		}

	iCmp += 1;
	}

	// il peut exister à un instant T plusieurs DLL associée chacune à des
	// mécanismes de demande / réponse diffents (XML, HTTP, SQL...). Dans le cas de TELYO, il 
	// existe une seule DLL, associées aux échanges par fichiers XML (cette DLL).

	// On crée le cas échant les répertoires associés aux échanges de fichiers XML (demande / réponse)
	if( TelyoTimeZone.achRootPathXml[0] != '\0' )
	{
		sprintf(achPathXml,"%s/%s/%s",TelyoTimeZone.achRootPathXml,DIR_TIMEZONE_XML,
													DIR_REQUEST_XML);
		
		// xxx/discovery
		if( TelyoCreateDir(achPathXml) )
		{
			if( errno != EEXIST )
				usErreur = DEVIO_BAD_PARAMETERS;
		}

		if( !usErreur )
		{
			sprintf(achPathXml,"%s/%s/%s",TelyoTimeZone.achRootPathXml,DIR_TIMEZONE_XML,
											DIR_RESPONSE_XML);

			if( TelyoCreateDir(achPathXml) )
			{
				if( errno != EEXIST )
					usErreur = DEVIO_BAD_PARAMETERS;
			}
		}

		if( !usErreur )
		{
			// création d'un répertoire time zone de sauvegarde des fichiers programmes horaires lus, pour chaque transmetteur
			strcpy(TelyoTimeZone.achTimeZoneUnloadSave,TelyoTimeZone.sParameters.achDataBase);
			sprintf(&(TelyoTimeZone.achTimeZoneUnloadSave[strlen(TelyoTimeZone.achTimeZoneUnloadSave)]),"\\%s",DIR_TIMEZONE_XML);

			if( TelyoCreateDir(TelyoTimeZone.achTimeZoneUnloadSave) )
			{
				if( errno != EEXIST )
					usErreur = DEVIO_BAD_PARAMETERS;
			}
		}
	}
	else
		usErreur = DEVIO_BAD_CONFIG;

	if( !usErreur )
	{
		DevIOLogMsg( "DevIODllPlugInSetup","Auto \"TimeZone\" folder XML: %s\\%s\\", TelyoTimeZone.achRootPathXml, DIR_TIMEZONE_XML );
		DevIOLogMsg( "DevIODllPlugInSetup","Auto \"TimeZone\" folder TimeZone: %s", TelyoTimeZone.achTimeZoneUnloadSave );

		// ok nos répertoires sont créés,
		// on active le Thread de surveillance des demandes

		TelyoTimeZone.hThread = DevIOCreateThread((LPSECURITY_ATTRIBUTES)NULL,
					0, 
					PlanningThreadProcessRequest,
					NULL,		// paramètres du thread
					0,	
					&TelyoTimeZone.dwThread);

		if(TelyoTimeZone.hThread)
		{
			//  ok, la fonction d'auto découverte est initalisée..
			//
			usErreur = DEVIO_OK ;
		}
		else
		{
			usErreur = DEVIO_SYSTEM_ERROR ;
		}
	}
	else
	{
		DevIOLogMsg( "DevIODllPlugInSetup","Error Auto \"TimeZone\" folder XML: %s\\%s\\", TelyoTimeZone.achRootPathXml, DIR_TIMEZONE_XML );
		DevIOLogMsg( "DevIODllPlugInSetup","Error Auto \"TimeZone\" folder TimeZone: %s", TelyoTimeZone.achTimeZoneUnloadSave );
	}

return(usErreur);
}

DEVIO_DISCOVERY USHORT DevIODllPlugInClose(PSZ pszErrorMsg)
{
USHORT usErreur = DEVIO_OK;
BOOL bSuccess;
DWORD dwExitCode, oldCount;

	TelyoTimeZone.bDevIOStopRequest = TRUE; // une demande d'arrêt est issue de DevI/O : on arrête 
							  // le Thread..qui remet à ZERO cet indicateur global
	ReleaseSemaphore(TelyoTimeZone.hsemStop, 1, &oldCount );

	if (TelyoTimeZone.hThread)
	{
		WaitForSingleObject(TelyoTimeZone.hThread, INFINITE);

		bSuccess = GetExitCodeThread(TelyoTimeZone.hThread,
									&dwExitCode);
		CloseHandle(TelyoTimeZone.hThread);
	}

return(usErreur);
}


DEVIO_DISCOVERY USHORT DevIODiscoveryStop(PTELYO_XML_PLANNING_REQUEST psRequest,_DEVIO_EQUIPMENT sDevioEquipment,
						   USHORT usStatus)
{
USHORT usErreur = DEVIO_OK ;
CHAR achRepFileTimeZoneDll[MAX_PATH+1];
CHAR achFileRename[MAX_PATH+1];
CHAR achFileXmlResponse[MAX_PATH+1];
CHAR achFileBusyResponse[MAX_PATH+1];
CHAR achFileEquipmentSave[MAX_PATH+1];
PSZ pszDirRequest;
PCHAR pchDot;
INT iRet;

	DevIOLogMsg("DevIODiscoveryStop (XmlTimeZone)","%s",psRequest->achDevIOFileLongName);
	strcpy(achRepFileTimeZoneDll,psRequest->achRepFileTimeZoneDll);
	strcpy(achFileRename, achRepFileTimeZoneDll);
	usErreur = usStatus;
	DevIOLogMsg("DevIODiscoveryStop (XmlTimeZone)","Status %u",usStatus);

	if((psRequest->bConnect)&&(usErreur != DEVIO_EQUIPMENT_DISCONNECTION))
	{
		// c'est ce service qui a connecté, donc par défaut on déconnecte..
		DevIODisconnect2(psRequest->achEquipmentName,DEVIO_NO_HANDLE,
								DEVIO_ASYNCHRONE ,	// timeout, session = par défaut dans la base
								NULL,NULL,NULL,NULL,NULL);

	}

	if((psRequest->sFileAttributs.usIoCtrl == DEVIO_LOAD) && (usErreur == DEVIO_OK))
	{
		CHAR achPartDirFileRequest[MAX_PATH+1];
		sprintf(achPartDirFileRequest,"%s\\%s",DIR_TIMEZONE_XML,DIR_REQUEST_XML);
		// le fichier a été chargé avec succès. Il devient la référence sauvegardée du fichier contenant l'ensemble des programme
		// horaire de l'équipement, sauvegardé sous la base binaire de devio (répertoire xxx\xxx_db_bin\TimeZone)
		if(!(strstr(psRequest->sFileAttributs.aucDirFileSource,achPartDirFileRequest)))
			TelyoSaveAllTimeZoneXml(psRequest->sFileAttributs.aucDirFileSource);
	}
	

	if(usErreur)
	{
		CHAR pszErrorMsg[1024];
		xmlDocPtr psXMLDocument;
		xmlNode *psXMLRootElement = NULL;
		xmlNode *psNode = NULL;
		xmlNode *psNode2 = NULL;
		BOOL bDone=FALSE;

		psXMLDocument = xmlReadFile( achRepFileTimeZoneDll, NULL, 1 );

		if(psXMLDocument)
		{
			
			psXMLRootElement = xmlDocGetRootElement(psXMLDocument);

		

			if(psXMLRootElement)
			{
			
				for (psNode = psXMLRootElement; psNode && !bDone; psNode = psNode2) 
				{
					if (psNode->type == XML_ELEMENT_NODE) 
					{
						if(_stricmp(psNode->name,DEVIO_XML_TIME_ZONE_NODE_FILE) == 0 )
						{
							TelyoXMLSetErrorOnNode(psNode,usErreur);
							bDone=TRUE;
						}
					}
					psNode2 = psNode->next;
					if(!psNode2)
						psNode2 = psNode->children;
				}
				TelyoSetupResult(achRepFileTimeZoneDll,psXMLDocument,psXMLRootElement,usErreur);

			}
			else
			{
				// PB... on n'a pas le modèle : on utilise les items d'erreur du serveur pour le mentionner
				sprintf(pszErrorMsg,"Root not found in %s",achRepFileTimeZoneDll);
				//DevIOSetErrorTags(TELYO_BAD_MODEL,pszErrorMsg);
			}
			xmlFreeDoc(psXMLDocument);
		}
		else
		{
			// PB... on n'a pas tout...
			sprintf(pszErrorMsg,"XML File %s syntax error.",achRepFileTimeZoneDll);
			//DevIOSetErrorTags(TELYO_FILE_XML_ERROR,pszErrorMsg);
		}
	
	}
	else
	{		
		// on crée le fichier associé à la réponse.	
		// référence de la demande XML
		// référence fichier de la réponse qui sera associée
		pszDirRequest = strstr(	achFileRename,DIR_REQUEST_XML);
					
		if(pszDirRequest)
		{
			// X:/xx/xx/xxxxx/request/xxx.xml
			*(pszDirRequest - 1 ) = 0 ; // on remplace le '\' précédent
			strcpy(achFileBusyResponse,achFileRename);
			*(pszDirRequest - 1 ) = '\\';
			strcat(achFileBusyResponse,"\\");
			strcat(achFileBusyResponse,DIR_RESPONSE_XML);
			strcat(achFileBusyResponse,"\\");
			strcat(achFileBusyResponse,&pszDirRequest[strlen(DIR_REQUEST_XML)+1]);

			// on renomme le fichier en ".XML"
			strcpy(achFileXmlResponse,achFileBusyResponse);
			pchDot = strstr(achFileXmlResponse,FILE_REQUEST_BUSY);
						
			if(pchDot)
			{
				// passer la réponse en .XML
				strcpy(pchDot,FILE_REQUEST_XML);
				
				if(psRequest->sFileAttributs.usIoCtrl == DEVIO_UNLOAD)
				{
					// ED le 23/01/2008 : on conserve le dernier fichier programme lu pour chaque transmetteur;
					// Lors d'une écriture, les programmes sont écrits un à un...on remplace donc le programmes écrit dans
					// le fichier contenant l'ensemble des programmes avant de transmettre ce dernier..
					sprintf(achFileEquipmentSave,"%s\\%s%s",TelyoTimeZone.achTimeZoneUnloadSave,psRequest->achEquipmentName,FILE_REQUEST_XML);
					iRet = CopyFile(achFileRename,achFileEquipmentSave,FALSE);
				}
				
				// transmatter dans Response pour ElyoVision
				CopyFile(achFileRename,achFileXmlResponse,FALSE);
			}
		}
	}

	// on renomme le fichier en ".ENDED"
	pchDot = strstr(achFileRename,FILE_REQUEST_BUSY);
	
	if(pchDot)
	{
		pchDot = strstr(achFileRename,FILE_REQUEST_BUSY);
		strcpy(pchDot,FILE_REQUEST_DONE);
		iRet = TelyoFileRename( achRepFileTimeZoneDll, achFileRename );
	}
	// on libère ce que l'on a alloué :
	DevIOLogMsg("DevIODiscoveryStop (XmlTimeZone)","DevIOMemFree psRequest");

	DevIOMemFree((PCHAR)psRequest);


return(usErreur);
}