/******************************************************************************/
//
// NOM DU FICHIER: TelyoXmlSetupDllSetup			
//								
//   COMMENTAIRES:				
//
//   Fichier des fonctions d'initialisation des Librairies dynamiques 
//  de gestion de l'autoconfiguration des équipements pilotés par DEVIO dans le
//  cadre du projet TELYO III (ELYO PARIS sous sous-traitance CGI PARIS).
//
//   COMPILATION :	XmlSetupDll.dwp sous Visual Studio V6 Microsoft
//					
//   LIBRAIRIE   :	DevIOApi.lib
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

extern VOID TelyoSaveAllTimeZoneXml(CHAR aucDirFileBusy[]);
extern VOID TelyoSetupResult(PCHAR pcXmlFileName,xmlDocPtr psXMLDocument,xmlNode *psXMLRootElement,
					  USHORT usErreur);
extern VOID TelyoXMLSetErrorOnNodeFilePlanning(xmlNode *psNode,USHORT usErreur);
extern VOID TelyoXMLSetErrorOnNode(xmlNode *psNode,USHORT usErreur);

extern DWORD WINAPI SetupThreadProcessRequest(LPVOID unused);


extern DEVIO_API USHORT DevIODisconnect2(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
										enum e_DEVIO_Access usAcces,
										_PDEVIO_STATUS psStatus,PUSHORT pusObjectState,
										_PDEVIO_TIME psTime,_PDEVIO_ID psDevIOId,
										 PSZ pszConnectionName);
DEVIO_API USHORT 	DevIOGetPassport(PSZ pszName,_DEVIO_OBJECT_HANDLE hDevIOHandle,
						 _PDEVIO_PASSPORT psPassport);


TELYO_SETUP_CONTEXT TelyoSetup;	// contexte de données globales de la DLL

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

-MODELS : paramètre de lancement de type -MODELS <répertoire de la base associée aux modèles 
			d'équipements (DEVIO_DB_TELYO_MODELS). 
			<répertoire_installation_devio>\devio\Data\Bases\
			TELYO_III_MODELS\TELYO_III_MODELS _DB_BIN > : 
			modèles des équipements pouvant être découverts.
			Les modèles apportent un complément de paramétrage au données issues de 
			l'auto découverte ou de l'import, en terme d'informations pré définies.
			Ces fichiers sont stockés sur chaque serveur physique d'acquisition.

	SORTIES :

PATH_XML/Setup/Request " : répertoire associé à la dépose des fichiers de demande d'auto découverte.
PATH_XML/Setup/Response " : répertoire associé à la dépose des fichiers de réponse d'auto découverte.

	TRAITEMENT :

-Mémorisation des différents chemins " PATH_XML/xxxx/Request et " PATH_XML/xxxx/Response ",
  DEVIO_DB_TELYO et DEVIO_DB_TELYO_MODELS ;
-Lancement du traitement d'abonnement aux modifications du contenu du répertoire
  PATH_XML/Setup/Request associé à la dépose des fichiers de demande d'auto découverte

*/

DEVIO_DISCOVERY USHORT DevIODllPlugInSetup(DEVIO_DISCOVERY_DLL_SETUP_PARAMETERS sParameters,
									   PSZ pszErrorMsg)
{
USHORT usErreur = DEVIO_OK;
USHORT iCmp = 0 ;
CHAR achPathXml[MAX_PATH+1];

	// mémoriser les paramètres reçus
	TelyoSetup.sParameters = sParameters ;

	// on reçoit les arguments de lancement du serveur : on recherche 
	// -PATH_XML et -MODELS

	// problème de temps de chargement si les répertoires ne sont pas précisés
	// par defaut, base modèle = base devio et chemin XML = chemin base (meme niveau que _DB_BIN)
	sprintf( TelyoSetup.achRootPathXml, "%s_XML", sParameters.achDataBase );
	strcpy( TelyoSetup.achDirDbModels, sParameters.achDataBase );

	TelyoSetup.hsemStop = CreateSemaphore(0, 0, 1, 0);

	TelyoSetup.bNoTimeZone = FALSE;

	while(iCmp < sParameters.iArgc )
	{
		if(_stricmp(sParameters.ppcArgv[iCmp],ARG_PATH_XML) == 0 )
		{	
			// on reçoit le répertoire racine : on mémorise ce répertoire.
			strcpy(TelyoSetup.achRootPathXml, sParameters.ppcArgv[iCmp+1]);
					
			iCmp += 1;
		}

		if(_stricmp(sParameters.ppcArgv[iCmp],ARG_DB_MODELS) == 0 )
		{	
			// on reçoit le répertoire associé à la base des models d'équipements.
			strcpy(TelyoSetup.achDirDbModels, sParameters.ppcArgv[iCmp+1]);
					
			iCmp += 1;
		}

		if(_stricmp(sParameters.ppcArgv[iCmp],ARG_NO_TIMEZONE) == 0 )
		{	
			// Les programmes horaires sont optionnels
			TelyoSetup.bNoTimeZone = TRUE;
		}

		if(_stricmp(sParameters.ppcArgv[iCmp],ARG_EXPORT_CSV) == 0 )
		{	
			// L'autoconf est exportée en CSV
			TelyoSetup.bExportToCSV = TRUE;
		}

		if(_stricmp(sParameters.ppcArgv[iCmp],ARG_NO_DIFF_UPDATE) == 0 )
		{	
			// L'autoconf n'est pas différentielle
			TelyoSetup.bNoDifferential = TRUE;
		}


	iCmp += 1;
	}

	DevIOLogMsg( "DevIODllPlugInSetup","Auto \"Update\" folder models: %s", TelyoSetup.achDirDbModels );

	// il peut exister à un instant T plusieurs DLL d'auto découverte, associée chacune à des
	// mécanismes de demande / réponse diffents (XML, HTTP, SQL...). Dans le cas de TELYO, il 
	// existe une seule DLL, associées aux échanges par fichiers XML (cette DLL).

	// On crée le cas échant les répertoires associés aux échanges de fichiers XML (demande / réponse)
	if( TelyoSetup.achRootPathXml[0] != '\0' )
	{
		sprintf(achPathXml,"%s/%s/%s",TelyoSetup.achRootPathXml,DIR_SETUP_XML,
													DIR_REQUEST_XML);
		
		// xxx/Setup
		if( TelyoCreateDir(achPathXml) )
		{
			if( errno != EEXIST )
				usErreur = DEVIO_BAD_PARAMETERS;
		}

		if( !usErreur )
		{
			sprintf(achPathXml,"%s/%s/%s",TelyoSetup.achRootPathXml,DIR_SETUP_XML,DIR_RESPONSE_XML);

			if( TelyoCreateDir(achPathXml) )
			{
				if( errno != EEXIST )
					usErreur = DEVIO_BAD_PARAMETERS;
			}

			if( !usErreur && TelyoSetup.bExportToCSV )
			{
				sprintf(achPathXml,"%s/%s/%s",TelyoSetup.achRootPathXml,DIR_SETUP_XML,DIR_RESPONSE_CSV);

				if( TelyoCreateDir(achPathXml) )
				{
					if( errno != EEXIST )
						usErreur = DEVIO_BAD_PARAMETERS;
				}
			}
		}

		if( !usErreur )
		{
			// création d'un répertoire time zone de sauvegarde des fichiers programmes horaires lus, pour chaque transmetteur
			strcpy(TelyoSetup.achTimeZoneUnloadSave, TelyoSetup.sParameters.achDataBase);
			sprintf(&(TelyoSetup.achTimeZoneUnloadSave[strlen(TelyoSetup.achTimeZoneUnloadSave)]),"\\%s",DIR_TIMEZONE_XML);

			if( TelyoCreateDir(TelyoSetup.achTimeZoneUnloadSave) )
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
		DevIOLogMsg( "DevIODllPlugInSetup","Auto \"Update\" folder XML: %s\\%s\\", TelyoSetup.achRootPathXml, DIR_SETUP_XML );

		// ok nos deux répertoires sont créés,
		// on active le Thread de surveillance des demandes

		TelyoSetup.hThread = DevIOCreateThread((LPSECURITY_ATTRIBUTES)NULL,
					0, 
					SetupThreadProcessRequest,
					NULL,		// paramètres du thread
					0,	
					&TelyoSetup.dwThread);
		DevIOLogMsg( "XmlSetup.DevIODllPlugInSetup", "DevIOCreateThread %u : %s", TelyoSetup.dwThread, "ThreadProcessRequest" );

		if(TelyoSetup.hThread)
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
		DevIOLogMsg( "DevIODllPlugInSetup","Error Auto \"Update\" folder XML: %s\\%s\\", TelyoSetup.achRootPathXml, DIR_SETUP_XML );

return(usErreur);
}

DEVIO_DISCOVERY USHORT DevIODiscoveryStop(PTELYO_XML_PLANNING_REQUEST psRequest,_DEVIO_EQUIPMENT sDevioEquipment,
						   USHORT usStatus)
{
USHORT usErreur = DEVIO_OK ;
CHAR achRepFileTimeZoneDll[MAX_PATH+1];
CHAR achFileRename[MAX_PATH+1];
PCHAR pchDot;
INT iRet;
CHAR achFileEquipmentSave[MAX_PATH+1];
CHAR   pszObjectName[DEVIO_LEN_OBJECT_LONG_NAME+1];
_DEVIO_PASSPORT sPassportInfo ;

	DevIOLogMsg("DevIODiscoveryStop (XmlSetup)","%s",psRequest->achDevIOFileLongName);
	strcpy(achRepFileTimeZoneDll,psRequest->achRepFileTimeZoneDll);
	strcpy(achFileRename, achRepFileTimeZoneDll);
	usErreur = usStatus;
	DevIOLogMsg("DevIODiscoveryStop (XmlSetup)","Status %u",usStatus);

	if((psRequest->bConnect)&&(usErreur != DEVIO_EQUIPMENT_DISCONNECTION))
	{
		// c'est ce service qui a connecté, donc par défaut on déconnecte..
		DevIODisconnect2(psRequest->achEquipmentName,DEVIO_NO_HANDLE,
								DEVIO_ASYNCHRONE ,	// timeout, session = par défaut dans la base
								NULL,NULL,NULL,NULL,NULL);
	}

	sprintf( pszObjectName, "%s%c%s", psRequest->achEquipmentName, DEVIO_LONG_NAME_SEPARATION_CHAR, "_Polling" );
	usErreur = DevIOGetPassport(pszObjectName, DEVIO_NO_HANDLE, &sPassportInfo);
	if ( !usErreur )
	{
		BOOL bPollingValue = sPassportInfo.sMem.psData->sPhysicalValue.b;
		if (bPollingValue)
		{
			DevIOActivePeriodic( psRequest->achEquipmentName, DEVIO_NO_HANDLE, NULL );
		}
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
				TelyoXMLSetErrorOnNodeFilePlanning(psXMLRootElement,usErreur);
				xmlSaveFormatFileEnc(psRequest->sFileAttributs.aucDirFileSource,psXMLDocument, "UTF-8",1);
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

	// On conserve le dernier fichier programme lu pour chaque transmetteur;
	// Lors d'une écriture, les programmes sont écrits un à un...on remplace donc le programmes écrit dans
	// le fichier contenant l'ensemble des programmes avant de transmettre ce dernier..
	sprintf(achFileEquipmentSave, "%s\\%s%s", TelyoSetup.achTimeZoneUnloadSave, psRequest->achEquipmentName, FILE_REQUEST_XML);
	DevIOLogMsg("TelyoReadPlanning", "CopyFile <%s> <%s>",achRepFileTimeZoneDll, achFileEquipmentSave);

	iRet = CopyFile(achRepFileTimeZoneDll, achFileEquipmentSave, FALSE);

	// on renomme le fichier en ".XML"
	pchDot = strstr(achFileRename,FILE_REQUEST_BUSY);
	
	if(pchDot)
	{
		strcpy(pchDot,FILE_REQUEST_XML);
		iRet = TelyoFileRename( achRepFileTimeZoneDll, achFileRename );
	}
	// on libère ce que l'on a alloué :
	DevIOLogMsg("DevIODiscoveryStop (XmlSetup)","DevIOMemFree psRequest");

	DevIOMemFree((PCHAR)psRequest);


return(usErreur);
}

DEVIO_DISCOVERY USHORT DevIODllPlugInClose(PSZ pszErrorMsg)
{
USHORT usErreur = DEVIO_OK;
BOOL bSuccess;
DWORD dwExitCode, oldCount;

	TelyoSetup.bDevIOStopRequest = TRUE; // une demande d'arrêt est issue de DevI/O : on arrête 
							  // le Thread..qui remet à ZERO cet indicateur global
	ReleaseSemaphore(TelyoSetup.hsemStop, 1, &oldCount );

	if (TelyoSetup.hThread)
	{
		WaitForSingleObject(TelyoSetup.hThread, INFINITE);

		bSuccess = GetExitCodeThread(TelyoSetup.hThread,
									&dwExitCode);
		CloseHandle(TelyoSetup.hThread);
	}

return(usErreur);
}
