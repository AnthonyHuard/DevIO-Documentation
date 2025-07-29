/******************************************************************************/
//
// NOM DU FICHIER: TelyoXmlImportDllSetup			
//								
//   COMMENTAIRES:				
//
//   Fichier des fonctions d'initialisation des Librairies dynamiques 
//  de gestion de l'import des équipements pilotés par DEVIO dans le
//  cadre du projet TELYO III (ELYO PARIS sous sous-traitance CGI PARIS).
//
//   COMPILATION :	XmlImportDll.dwp sous Visual Studio V6 Microsoft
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

#include "libxml/parser.h"
#include "libxml/tree.h"

#include "TelyoXmlDiscoveryImportSetupDll.h"

extern DWORD WINAPI ImportThreadProcessRequest(LPVOID unused);

TELYO_DISCOVERY_CONTEXT TelyoImport;	// contexte de données globales de la DLL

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

PATH_XML/import/Request " : répertoire associé à la dépose des fichiers de demande d'import.
PATH_XML/import/Response " : répertoire associé à la dépose des fichiers de réponse d'import.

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
	TelyoImport.sParameters = sParameters ;

	// on reçoit les arguments de lancement du serveur : on recherche 
	// -PATH_XML et -MODELS

	// problème de temps de chargement si les répertoires ne sont pas précisés
	// par defaut, base modèle = base devio et chemin XML = chemin base (meme niveau que _DB_BIN)
	sprintf( TelyoImport.achRootPathXml, "%s_XML", sParameters.achDataBase );
	strcpy( TelyoImport.achDirDbModels, sParameters.achDataBase );

	TelyoImport.hsemStop = CreateSemaphore(0, 0, 1, 0);

	while(iCmp < sParameters.iArgc )
	{
		if(_stricmp(sParameters.ppcArgv[iCmp],ARG_PATH_XML) == 0 )
		{	
			// on reçoit le répertoire racine : on mémorise ce répertoire.
			strcpy(TelyoImport.achRootPathXml, sParameters.ppcArgv[iCmp+1]);
					
			iCmp += 1;
		}

		if(_stricmp(sParameters.ppcArgv[iCmp],ARG_DB_MODELS) == 0 )
		{	
			// on reçoit le répertoire associé à la base des models d'équipements.
			strcpy(TelyoImport.achDirDbModels, sParameters.ppcArgv[iCmp+1]);
					
			iCmp += 1;
		}

		if(_stricmp(sParameters.ppcArgv[iCmp],ARG_EXPORT_CSV) == 0 )
		{	
			// L'autoconf est exportée en CSV
			TelyoImport.bExportToCSV = TRUE;
		}

	iCmp += 1;
	}

	DevIOLogMsg( "DevIODllPlugInSetup","Auto \"Import\" folder models: %s", TelyoImport.achDirDbModels );

	// il peut exister à un instant T plusieurs DLL d'auto découverte, associée chacune à des
	// mécanismes de demande / réponse diffents (XML, HTTP, SQL...). Dans le cas de TELYO, il 
	// existe une seule DLL, associées aux échanges par fichiers XML (cette DLL).

	// On crée le cas échant les répertoires associés aux échanges de fichiers XML (demande / réponse)
	if( TelyoImport.achRootPathXml[0] != '\0' )
	{
		sprintf(achPathXml,"%s/%s/%s",TelyoImport.achRootPathXml,DIR_IMPORT_XML,
													DIR_REQUEST_XML);
		
		// xxx/discovery
		if( TelyoCreateDir(achPathXml) )
		{
			if( errno != EEXIST )
				usErreur = DEVIO_BAD_PARAMETERS;
		}

		if( !usErreur )
		{
			sprintf(achPathXml,"%s/%s/%s",TelyoImport.achRootPathXml,DIR_IMPORT_XML,DIR_RESPONSE_XML);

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
		DevIOLogMsg( "DevIODllPlugInSetup","Auto \"Import\" folder XML: %s\\%s\\", TelyoImport.achRootPathXml, DIR_IMPORT_XML );

		// ok nos deux répertoires sont créés,
		// on active le Thread de surveillance des demandes

		TelyoImport.hThread = DevIOCreateThread((LPSECURITY_ATTRIBUTES)NULL,
					0, 
					ImportThreadProcessRequest,
					NULL,		// paramètres du thread
					0,	
					&TelyoImport.dwThread);
		DevIOLogMsg( "XmlImport.DevIODllPlugInSetup", "DevIOCreateThread %u : %s", TelyoImport.dwThread, "ThreadProcessRequest" );

		if(TelyoImport.hThread)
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
		DevIOLogMsg( "DevIODllPlugInSetup","Error Auto \"Import\" folder XML: %s\\%s\\", TelyoImport.achRootPathXml, DIR_IMPORT_XML );

return(usErreur);
}

DEVIO_DISCOVERY USHORT DevIODllPlugInClose(PSZ pszErrorMsg)
{
USHORT usErreur = DEVIO_OK;
BOOL bSuccess;
DWORD dwExitCode, oldCount;

	TelyoImport.bDevIOStopRequest = TRUE; // une demande d'arrêt est issue de DevI/O : on arrête 
							  // le Thread..qui remet à ZERO cet indicateur global
	ReleaseSemaphore(TelyoImport.hsemStop, 1, &oldCount );

	if (TelyoImport.hThread)
	{
		WaitForSingleObject(TelyoImport.hThread, INFINITE);

		bSuccess = GetExitCodeThread(TelyoImport.hThread,
									&dwExitCode);
		CloseHandle(TelyoImport.hThread);
	}

return(usErreur);
}
