//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2017					  |
//                           All Rights Reserved                              |
//                                                                            |
/******************************************************************************/
/**																			 **/
/** FILE NAME: SincomDNCDLLSetup.c			V1.0						     **/
/**																			 **/
/******************************************************************************/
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
#include "DevIOKitXmlDnc.h"

#include "libxml/parser.h"

#include "libxml/tree.h"

#include "TelyoXmlDiscoveryImportSetupDll.h"

extern DWORD WINAPI DncThreadProcessRequest(LPVOID unused);


TELYO_DISCOVERY_CONTEXT TelyoDnc;	// contexte de données globales de la DLL

extern VOID TelyoSetupResult(PCHAR pcXmlFileName,xmlDocPtr psXMLDocument,xmlNode *psXMLRootElement,
					  USHORT usErreur);

extern DEVIO_API USHORT DevIODisconnect2(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
										enum e_DEVIO_Access usAcces,
										_PDEVIO_STATUS psStatus,PUSHORT pusObjectState,
										_PDEVIO_TIME psTime,_PDEVIO_ID psDevIOId,
										 PSZ pszConnectionName);

extern VOID TelyoXMLSetErrorOnNode(xmlNode *psXMLRootElement,USHORT usErreur);

extern VOID TelyoDeleteDir(CHAR repertoire[]);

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

PATH_XML/DncOperation/Request " : répertoire associé à la dépose des fichiers de demande.
PATH_XML/DncOperation/Response " : répertoire associé à la dépose des fichiers de réponse.

	TRAITEMENT :

-Mémorisation des différents chemins " PATH_XML/xxxx/Request et " PATH_XML/xxxx/Response ",
  DEVIO_DB_TELYO et DEVIO_DB_TELYO_MODELS ;
*/

DEVIO_DISCOVERY USHORT DevIODllPlugInSetup(DEVIO_DISCOVERY_DLL_SETUP_PARAMETERS sParameters,
										   PSZ pszErrorMsg)
{
USHORT usErreur = DEVIO_OK;
USHORT iCmp = 0 ;
CHAR achPathXml[MAX_PATH+1];

	// mémoriser les paramètres reçus
	TelyoDnc.sParameters = sParameters ;

	// on reçoit les arguments de lancement du serveur : on recherche 
	// -PATH_XML 

	// problème de temps de chargement si les répertoires ne sont pas précisés
	// par defaut, base modèle = base devio et chemin XML = chemin base (meme niveau que _DB_BIN)
	sprintf( TelyoDnc.achRootPathXml, "%s_XML", sParameters.achDataBase );

	TelyoDnc.hsemStop = CreateSemaphore(0, 0, 1, 0);

	while(iCmp < sParameters.iArgc )
	{
		if(_stricmp(sParameters.ppcArgv[iCmp],ARG_PATH_XML) == 0 )
		{	
			// on reçoit le répertoire racine : on mémorise ce répertoire.
			strcpy(TelyoDnc.achRootPathXml, sParameters.ppcArgv[iCmp+1]);
					
			iCmp += 1;
		}

	iCmp += 1;
	}

	// On crée le cas échant les répertoires associés aux échanges de fichiers XML (demande / réponse)
	if( TelyoDnc.achRootPathXml[0] != '\0' )
	{
		sprintf(achPathXml,"%s/%s/%s",TelyoDnc.achRootPathXml,DIR_DNC_XML,
													DIR_REQUEST_XML);
		
		if( TelyoCreateDir(achPathXml) )
		{
			if( errno != EEXIST )
				usErreur = DEVIO_BAD_PARAMETERS;
		}

		if( !usErreur )
		{
			sprintf(achPathXml,"%s/%s/%s",TelyoDnc.achRootPathXml,DIR_DNC_XML,
											DIR_RESPONSE_XML);

			if( TelyoCreateDir(achPathXml) )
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
		DevIOLogMsg( "DevIODllPlugInSetup","Auto \"DncOperation\" folder XML: %s\\%s\\", TelyoDnc.achRootPathXml, DIR_DNC_XML );

		// ok nos répertoires sont créés,
		// on active le Thread de surveillance des demandes

		TelyoDnc.hThread = DevIOCreateThread((LPSECURITY_ATTRIBUTES)NULL,
					0, 
					DncThreadProcessRequest,
					NULL,		// paramètres du thread
					0,	
					&TelyoDnc.dwThread);

		if(TelyoDnc.hThread)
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
		DevIOLogMsg( "DevIODllPlugInSetup","Error Auto \"DncOperation\" folder XML: %s\\%s\\", TelyoDnc.achRootPathXml, DIR_DNC_XML );	
	}

	return(usErreur);
}


DEVIO_DISCOVERY USHORT DevIODllPlugInClose(PSZ pszErrorMsg)
{
USHORT usErreur = DEVIO_OK;
BOOL bSuccess;
DWORD dwExitCode, oldCount;

	TelyoDnc.bDevIOStopRequest = TRUE; // une demande d'arrêt est issue de DevI/O : on arrête 
							  // le Thread..qui remet à ZERO cet indicateur global
	ReleaseSemaphore(TelyoDnc.hsemStop, 1, &oldCount );

	if (TelyoDnc.hThread)
	{
		WaitForSingleObject(TelyoDnc.hThread, INFINITE);

		bSuccess = GetExitCodeThread(TelyoDnc.hThread,
									&dwExitCode);
		CloseHandle(TelyoDnc.hThread);
	}

	return(usErreur);
}

DEVIO_DISCOVERY USHORT DevIODiscoveryStop(PTELYO_XML_DNC_REQUEST psRequest,_DEVIO_EQUIPMENT sDevioEquipment,
						   USHORT usStatus)
{
USHORT usErreur = DEVIO_OK ;
CHAR achRepFileDncDll[MAX_PATH+1];
CHAR achFileRename[MAX_PATH+1];
CHAR achFileXmlResponse[MAX_PATH+1];
CHAR achFileBusyResponse[MAX_PATH+1];
CHAR achPathSAP[MAX_PATH+1];
PSZ pszDirRequest;
PCHAR pchDot;
INT iRet;

	DevIOLogMsg("DevIODiscoveryStop (XmlDnc)","%s",psRequest->achDevIOFileLongName);
	strcpy(achRepFileDncDll,psRequest->achRepFileDncDll);
	strcpy(achFileRename, achRepFileDncDll);
	usErreur = usStatus;
	DevIOLogMsg("DevIODiscoveryStop (XmlDnc)","Status %u",usStatus);

	if((psRequest->bConnect)&&(usErreur != DEVIO_EQUIPMENT_DISCONNECTION))
	{
		// c'est ce service qui a connecté, donc par défaut on déconnecte..
		DevIODisconnect2(psRequest->achEquipmentName,DEVIO_NO_HANDLE,
								DEVIO_ASYNCHRONE ,	// timeout, session = par défaut dans la base
								NULL,NULL,NULL,NULL,NULL);

	}

	if(usErreur)
	{
	
		CHAR pszErrorMsg[1024];
		xmlDocPtr psXMLDocument;
		xmlNode *psXMLRootElement = NULL;
		xmlNode *psNode = NULL;
		xmlNode *psNode2 = NULL;
		BOOL bDone=FALSE;

		psXMLDocument = xmlReadFile( achRepFileDncDll, NULL, 1 );

		if(psXMLDocument)
		{	
			psXMLRootElement = xmlDocGetRootElement(psXMLDocument);

			if(psXMLRootElement)
			{
				for (psNode = psXMLRootElement; psNode && !bDone; psNode = psNode2) 
				{
					if (psNode->type == XML_ELEMENT_NODE) 
					{
						if(_stricmp(psNode->name,DEVIO_XML_DNC_NODE_RESULT) == 0 )
						{
							TelyoXMLSetErrorOnNode(psNode,usErreur);
							bDone=TRUE;
						}
					}
					psNode2 = psNode->next;
					if(!psNode2)
						psNode2 = psNode->children;
				}
				TelyoSetupResult(achRepFileDncDll,psXMLDocument,psXMLRootElement,usErreur);

			}
			else
			{
				// PB... on n'a pas le modèle : on utilise les items d'erreur du serveur pour le mentionner
				sprintf(pszErrorMsg,"Root not found in %s",achRepFileDncDll);
			}
			xmlFreeDoc(psXMLDocument);
		}
		else
		{
			// PB... on n'a pas tout...
			sprintf(pszErrorMsg,"XML File %s syntax error.",achRepFileDncDll);
		}
	
	}
	else
	{	
		CHAR pszErrorMsg[1024];
		xmlDocPtr psXMLDocument;
		xmlNode *psXMLRootElement = NULL;

		psXMLDocument = xmlReadFile( achRepFileDncDll, NULL, 1 );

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

			if(psXMLDocument)
			{	
				psXMLRootElement = xmlDocGetRootElement(psXMLDocument);

				if(psXMLRootElement)
				{
					// on descent la demande XML d'auto configuration dans le fichier résultat,
					// après avoir mis à jour le compte rendu..
					TelyoXMLSetErrorOnNode(psXMLRootElement,usErreur);

					xmlSaveFormatFileEnc(achFileBusyResponse,psXMLDocument, "UTF-8",1);

				}
				else
				{
					// PB... on n'a pas le modèle : on utilise les items d'erreur du serveur pour le mentionner
					sprintf(pszErrorMsg,"Root not found in %s",achRepFileDncDll);
				}
				xmlFreeDoc(psXMLDocument);
			}
			else
			{
				// PB... on n'a pas tout...
				sprintf(pszErrorMsg,"XML File %s syntax error.",achRepFileDncDll);
			}
			
			// on renomme le fichier en ".XML"
			strcpy(achFileXmlResponse,achFileBusyResponse);
			pchDot = strstr(achFileXmlResponse,FILE_REQUEST_BUSY);
			

			if(pchDot)
			{
				// passer la réponse en .XML
				strcpy(pchDot,FILE_REQUEST_XML);
				
				TelyoFileRename( achFileBusyResponse, achFileXmlResponse );
			}
		}
	}

	// on renomme le fichier en ".ENDED"
	pchDot = strstr(achFileRename,FILE_REQUEST_BUSY);
	
	if(pchDot)
	{
		pchDot = strstr(achFileRename,FILE_REQUEST_BUSY);
		strcpy(pchDot,FILE_REQUEST_DONE);
		iRet = TelyoFileRename( achRepFileDncDll, achFileRename );
	}

	// on libère ce que l'on a alloué :
	DevIOLogMsg("DevIODiscoveryStop (XmlDnc)","DevIOMemFree psRequest");

	DevIOMemFree((PCHAR)psRequest);

	if(TelyoDnc.bIsSAP)
	{
		sprintf(achPathSAP,"%s\\%s\\%s\\%s",TelyoDnc.achRootPathXml,DIR_DNC_XML,
				DIR_REQUEST_XML,DIR_REQUEST_SAP_XML);
		TelyoDeleteDir(achPathSAP);
	}

return(usErreur);
}
