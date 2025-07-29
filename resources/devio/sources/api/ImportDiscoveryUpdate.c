/******************************************************************************/
//
// NOM DU FICHIER: Import16Update.c			
//								
//   COMMENTAIRES:				
//
//   Fichier des fonctions de gestion des DLL d'auto découverte, d'import et d'auto configuration
//
//   COMPILATION :	
//					
//   LIBRAIRIE   :	
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette -    E.DECKE			21/08/2007
//	Produit déposé APP
//
/******************************************************************************/
#define _DEVIO_API_

#define INCL_BASE

#include <windows.h>	       
#include "nsecure.h"

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>

#include <sys\types.h>
#include <sys\stat.h>

#include "servren.h"
#include "serv.h"

#include "DevIO.h"
#include "DevIoKit.h"
#include "DevIO_srv.h"

#include "DevIOdbmanagement.h"

extern BOOL DevioSearchInRegistryDevIO(PSZ pszCle,PSZ pszValue);
extern USHORT DevIOInternalCommand(_DEVIO_PASSPORT sPassport,
					  enum e_DEVIO_Access usAccess,_PDEVIO_VALUE psPhysicalValue,
					  _PDEVIO_STATUS pusStatus,_PDEVIO_STATE pusObjectState,
					  _PDEVIO_TIME psTime,_PDEVIO_ID psDevIOId,PBOOL pbInternalCmd);

#define DEVIO_MAX_DISCOVERY_DLL			25 // nombre de DLL de type autodécouverte simultanées pour le serveur

typedef struct DevIODiscoveryDll{
	CHAR						achName[MAX_PATH+1];			// nom de la DLL : DevIODiscoveryXXXX.dll
	HANDLE						hHandle;						// handle de la DLL
	DEVIODISCOVERYDLLFUNCTIONSETUP	hFunctionSetup;				// handle de la fonction d'initialisation de la DLL
	DEVIODISCOVERYDLLFUNCTIONCLOSE	hFunctionClose;				// handle de la fonction de fermeture de la DLL
	DEVIODISCOVERYDLLFUNCTIONSTOP	hFunctionStop;				// handle de la fonction de fin d'auto découverte d'un équipement
	DEVIODISCOVERYDLLFUNCTIONOBJECT	hFunctionObject;			// handle de la fonction de fin d'auto découverte d'un équipement
	DEVIODISCOVERYDLLFUNCTIONGETIMPORTFILE	hFunctionGetImportFile;		// handle de la fonction de recupération du fichier d'import
}DEVIO_DISCOVERY_DLL, *PDEVIO_DISCOVERY_DLL ;

typedef struct DevIODiscoveryContext{
	CHAR   acRepBin[MAX_PATH+1]; // chemin des binaires avec DLL de type DevioDiscoveryXXXX.dll
	USHORT usNumberOfDiscoveryDLL;	// nombre de prefixe XXXX
	HANDLE hSem;
	DEVIO_DISCOVERY_DLL sDll[DEVIO_MAX_DISCOVERY_DLL];
	USHORT	iArgc;
	CHAR   	apchArguments[0][MAX_PATH+1];
}DEVIO_DISCOVERY_CONTEXT, *PDEVIO_DISCOVERY_CONTEXT ;

PDEVIO_DISCOVERY_CONTEXT psDevIODiscoveryContext = 0;



// Fonction d'initialisation des DLL
//
HANDLE DevIOLoadLibrary(LPSTR pszFunction, PSZ pszSourceFile);

USHORT DevIODiscoveryImportUpdateDllSetup(PSZ pszDllTypeName,INT iArgc,CHAR  pcArgv[][MAX_PATH+1], PSZ pszRepBin,
										PSZ pszDataBase,USHORT usInitialisationType)
{
USHORT usErreur = DEVIO_NOT_FOUND;
HANDLE hFileFind  = NULL  ;// Handle de la recherche sur les fichiers DLL
BOOL   bFind;
WIN32_FIND_DATA		sJobInfos ;// Informations sur le fichier DLL trouvé.
CHAR achRepFileDiscoveryDll[MAX_PATH+1];
DEVIO_DISCOVERY_DLL_SETUP_PARAMETERS sDllSetupParameters;
CHAR  achErrorMsg[DEVIO_LEN_OBJECT_DESCRIPTION+1];

	// on obtient le répertoire des binaires de DevI/O, dans la base de registres.
	if(strlen(pszRepBin))
	{
		// le chemin n'est pas vide
		strcpy(psDevIODiscoveryContext->acRepBin,pszRepBin);
	}
	else
	{
		// retrouver le chemin dans le registre WINDOWS
		if(DevioSearchInRegistryDevIO("PATH_BIN",psDevIODiscoveryContext->acRepBin) == FALSE)
		{
			// pas de chemin... ca va être dur dur...
			strcpy(psDevIODiscoveryContext->acRepBin,"");
		}
	}

	if(!strlen(psDevIODiscoveryContext->acRepBin))
	{
		strcpy(psDevIODiscoveryContext->acRepBin,".");
	}	


	if(strlen(psDevIODiscoveryContext->acRepBin))
	{
		sprintf(achRepFileDiscoveryDll,"%s\\%s*.dll",psDevIODiscoveryContext->acRepBin,
														pszDllTypeName);
		//  * recherche de la première DLL
		hFileFind = FindFirstFile(achRepFileDiscoveryDll,&sJobInfos);

		if(hFileFind != INVALID_HANDLE_VALUE)
		{
			psDevIODiscoveryContext->hSem = CreateSemaphore(NULL, DEVIO_MAX_DISCOVERY_DLL, DEVIO_MAX_DISCOVERY_DLL, "Global\\DEVIO_XML_SEM");

			// OK,, les suivantes...
			usErreur = DEVIO_OK;

			strcpy(sDllSetupParameters.pszDevIONameServeur,pszDevIONameServeur);
			sDllSetupParameters.iArgc  = iArgc ;
			sDllSetupParameters.ppcArgv = pcArgv ;
			strcpy(sDllSetupParameters.achDataBase,pszDataBase);
			strcpy(sDllSetupParameters.achRepBin,pszRepBin);
			sDllSetupParameters.usInitialisationType = usInitialisationType;

			do{
				// Chargement de la DLL sJobInfos.cFileName
				psDevIODiscoveryContext->sDll[psDevIODiscoveryContext->usNumberOfDiscoveryDLL].hHandle
						= DevIOLoadLibrary("DevIODiscoveryImportUpdateDllSetup", sJobInfos.cFileName);  

				if(psDevIODiscoveryContext->sDll[psDevIODiscoveryContext->usNumberOfDiscoveryDLL].hHandle)
				{
					// rechercher les points d'entrées sur les fonction d'init...
					psDevIODiscoveryContext->sDll[psDevIODiscoveryContext->usNumberOfDiscoveryDLL].hFunctionSetup = 
									(DEVIODISCOVERYDLLFUNCTIONSETUP)GetProcAddress(
										psDevIODiscoveryContext->sDll[psDevIODiscoveryContext->usNumberOfDiscoveryDLL].hHandle, 
										DEVIODISCOVERYDLLFUNCTIONSETUPNAME);	   // function name

					if(psDevIODiscoveryContext->sDll[psDevIODiscoveryContext->usNumberOfDiscoveryDLL].hFunctionSetup)
					{
						psDevIODiscoveryContext->sDll[psDevIODiscoveryContext->usNumberOfDiscoveryDLL].hFunctionClose = 
										(DEVIODISCOVERYDLLFUNCTIONCLOSE)GetProcAddress(
											psDevIODiscoveryContext->sDll[psDevIODiscoveryContext->usNumberOfDiscoveryDLL].hHandle, 
											DEVIODISCOVERYDLLFUNCTIONCLOSENAME);	   // function name

						if(psDevIODiscoveryContext->sDll[psDevIODiscoveryContext->usNumberOfDiscoveryDLL].hFunctionClose)
						{
							psDevIODiscoveryContext->sDll[psDevIODiscoveryContext->usNumberOfDiscoveryDLL].hFunctionStop = 
											(DEVIODISCOVERYDLLFUNCTIONSTOP)GetProcAddress(
												psDevIODiscoveryContext->sDll[psDevIODiscoveryContext->usNumberOfDiscoveryDLL].hHandle, 
												DEVIODISCOVERYDLLFUNCTIONSTOPNAME);	   // function name

							if(psDevIODiscoveryContext->sDll[psDevIODiscoveryContext->usNumberOfDiscoveryDLL].hFunctionStop || 
								(	(_stricmp(pszDllTypeName,DEVIO_DISCOVERY_DLL_TYPE_NAME)!=0)&&
									(_stricmp(pszDllTypeName,DEVIO_UPDATE_DLL_TYPE_NAME)!=0)&&
									(_stricmp(pszDllTypeName,DEVIO_APPLICATION_DLL_TYPE_NAME)!=0)&&
									(_stricmp(pszDllTypeName,DEVIO_CONTROL_DLL_TYPE_NAME)!=0)	)	)
							{
								psDevIODiscoveryContext->sDll[psDevIODiscoveryContext->usNumberOfDiscoveryDLL].hFunctionObject = 
																	(DEVIODISCOVERYDLLFUNCTIONOBJECT)GetProcAddress(
																		psDevIODiscoveryContext->sDll[psDevIODiscoveryContext->usNumberOfDiscoveryDLL].hHandle, 
																		DEVIODISCOVERYDLLFUNCTIONOBJECTNAME);	   // function name

								if(psDevIODiscoveryContext->sDll[psDevIODiscoveryContext->usNumberOfDiscoveryDLL].hFunctionObject ||
										(_stricmp(pszDllTypeName,DEVIO_DISCOVERY_DLL_TYPE_NAME)!=0))
								{
									psDevIODiscoveryContext->sDll[psDevIODiscoveryContext->usNumberOfDiscoveryDLL].hFunctionGetImportFile = 
																	(DEVIODISCOVERYDLLFUNCTIONGETIMPORTFILE)GetProcAddress(
																		psDevIODiscoveryContext->sDll[psDevIODiscoveryContext->usNumberOfDiscoveryDLL].hHandle, 
																		DEVIODISCOVERYDLLFUNCTIONGETIMPORTFILENAME);	   // function name

									if(psDevIODiscoveryContext->sDll[psDevIODiscoveryContext->usNumberOfDiscoveryDLL].hFunctionGetImportFile ||
										(_stricmp(pszDllTypeName,DEVIO_DISCOVERY_DLL_TYPE_NAME)!=0))
									{
										// Setup de la DLL sJobInfos.cFileName
										//  
										sDllSetupParameters.hDiscoveryDLL = (HANDLE)psDevIODiscoveryContext->usNumberOfDiscoveryDLL;
										//
										strcpy(sDllSetupParameters.achDllName,sJobInfos.cFileName);

										usErreur = psDevIODiscoveryContext->sDll[psDevIODiscoveryContext->usNumberOfDiscoveryDLL].hFunctionSetup(sDllSetupParameters,achErrorMsg);

										// CT: c'est pas parce que la fonction d'init se passe mal
										// qu'il ne faut pas appeler la fonction de sortie !!! (cf TECHNET)
										//if(!usErreur)
										{
											strcpy(psDevIODiscoveryContext->sDll[psDevIODiscoveryContext->usNumberOfDiscoveryDLL].achName, sJobInfos.cFileName);

											// une DLL initialisée..
											psDevIODiscoveryContext->usNumberOfDiscoveryDLL += 1 ;
										}
									}
								}
							}
						}
					}
				}

				// Suite de la recherche :
				bFind = FindNextFile(hFileFind,&sJobInfos);
		
			}while(bFind);
		
			FindClose(hFileFind);
		}
	}

return(usErreur);
}

HANDLE DevIODiscoveryImportUpdateDllFind(PSZ pszName)
{
	HANDLE hResult = INVALID_HANDLE_VALUE;
	int i;
	size_t len = strlen(pszName);

	for (i = 0; i < psDevIODiscoveryContext->usNumberOfDiscoveryDLL; ++i)
	{
		if (strncmp(psDevIODiscoveryContext->sDll[i].achName, pszName, len) == 0)
		{
			hResult = (HANDLE)i;
			break;
		}
	}

	return hResult;
}

VOID DevIODiscoveryImportUpdateArguments(INT iArgc, CHAR  *pcArgv[])
{
INT iCmp;

	// mémorisation des arguments de DevIO pour les fournir uax divers DLL d'auto xxxx..
	psDevIODiscoveryContext = MemAlloc(sizeof(DEVIO_DISCOVERY_CONTEXT) + iArgc * sizeof psDevIODiscoveryContext->apchArguments[0]);
	psDevIODiscoveryContext->iArgc = iArgc ;

	for(iCmp = 0 ; iCmp < iArgc ; iCmp++)
		strncpy(psDevIODiscoveryContext->apchArguments[iCmp],pcArgv[iCmp], sizeof psDevIODiscoveryContext->apchArguments[iCmp]);
}

USHORT DevIODiscoveryImportUpdateStart( PSZ pszRepBin,
										PSZ pszDataBase,USHORT usInitialisationType)
{
USHORT usErreur = DEVIO_NOT_FOUND ;

	// chargement et initialisation des DLL de type auto découverte, si existantes
	usErreur = DevIODiscoveryImportUpdateDllSetup(DEVIO_DISCOVERY_DLL_TYPE_NAME,
													psDevIODiscoveryContext->iArgc,
													psDevIODiscoveryContext->apchArguments,pszRepBin,
													pszDataBase,usInitialisationType);

	// chargement et initialisation des DLL de type import, si existantes
	usErreur = DevIODiscoveryImportUpdateDllSetup(DEVIO_IMPORT_DLL_TYPE_NAME,
													psDevIODiscoveryContext->iArgc,
													psDevIODiscoveryContext->apchArguments,pszRepBin,
													pszDataBase,usInitialisationType);

	// chargement et initialisation des DLL de type auto configuration, si existantes
	usErreur = DevIODiscoveryImportUpdateDllSetup(DEVIO_UPDATE_DLL_TYPE_NAME,
													psDevIODiscoveryContext->iArgc,
													psDevIODiscoveryContext->apchArguments,pszRepBin,
													pszDataBase,usInitialisationType);

	// chargement et initialisation des DLL de type effacement, si existantes
	usErreur = DevIODiscoveryImportUpdateDllSetup(DEVIO_DELETE_DLL_TYPE_NAME,
													psDevIODiscoveryContext->iArgc,
													psDevIODiscoveryContext->apchArguments,pszRepBin,
													pszDataBase,usInitialisationType);

	// chargement et initialisation des DLL de type application, si existantes
	usErreur = DevIODiscoveryImportUpdateDllSetup(DEVIO_APPLICATION_DLL_TYPE_NAME,
													psDevIODiscoveryContext->iArgc,
													psDevIODiscoveryContext->apchArguments,pszRepBin,
													pszDataBase,usInitialisationType);

		// chargement et initialisation des DLL de type CONTROL, si existantes
	usErreur = DevIODiscoveryImportUpdateDllSetup(DEVIO_CONTROL_DLL_TYPE_NAME,
													psDevIODiscoveryContext->iArgc,
													psDevIODiscoveryContext->apchArguments,pszRepBin,
													pszDataBase,usInitialisationType);	

return(usErreur);
}

USHORT DevIODiscoveryImportUpdateStop ()
{
USHORT	usError = DEVIO_OK;
USHORT	usIndex;
CHAR	achErrorMsg[DEVIO_LEN_OBJECT_DESCRIPTION + 1];

	// appel des fonctions d'arret de chaque DLL chargee
	for (usIndex = 0; usIndex < psDevIODiscoveryContext->usNumberOfDiscoveryDLL; usIndex++)
	{
		if (!psDevIODiscoveryContext->sDll[usIndex].hFunctionClose (achErrorMsg))
		{
			FreeLibrary (psDevIODiscoveryContext->sDll[usIndex].hHandle);
		}
	}
	
return (usError);
}

USHORT DevIOSetEquipmentDiscoveryRequest(HANDLE hDiscoveryDLL,HANDLE hHandleRequest,
										 _DEVIO_OBJECT_HANDLE hDevIOEquipmentHandle,
										 PDEVIO_DISCOVERY_EXTENSION *ppsDiscoveryExtention)
{
USHORT usErreur;

 	*ppsDiscoveryExtention = (PDEVIO_DISCOVERY_EXTENSION)MemAlloc(sizeof(DEVIO_DISCOVERY_EXTENSION) );

	if(*ppsDiscoveryExtention)
	{
		// on crée une extention de l'entité Equipement.
		(*ppsDiscoveryExtention)->hDiscoveryDll  = hDiscoveryDLL ;
		(*ppsDiscoveryExtention)->hHandleRequest = hHandleRequest ;

		DevIOLogMsg("DevIOSetEquipmentDiscoveryRequest","psDiscoveryExtension=%p hHandleRequest=%p hDiscoveryDLL=%p",
								(*ppsDiscoveryExtention),hHandleRequest,hDiscoveryDLL);


		usErreur = DevIOSetExtension(DEVIO_NO_NAME,hDevIOEquipmentHandle, 
									DEVIO_UNSIGNIFIANT_S,
									DEVIO_REFERENCE_EXTENSION_DISCOVERY,
									(*ppsDiscoveryExtention));

	}
	else
	{
		usErreur = DEVIO_SYSTEM_ERROR ;
	}

return(usErreur);
}

USHORT DevIOSetEquipmentPlanningRequest(HANDLE hDiscoveryDLL,HANDLE hHandleRequest,
										 _DEVIO_OBJECT_HANDLE hDevIOEquipmentHandle,
										 PDEVIO_PLANNING_EXTENSION *ppsPlanningExtention)
{
USHORT usErreur;

 	*ppsPlanningExtention = (PDEVIO_PLANNING_EXTENSION)MemAlloc(sizeof(DEVIO_PLANNING_EXTENSION) );

	if(*ppsPlanningExtention)
	{
		// on crée une extention de l'entité Equipement.
		(*ppsPlanningExtention)->hDiscoveryDll  = hDiscoveryDLL ;
		(*ppsPlanningExtention)->hHandleRequest = hHandleRequest ;

		DevIOLogMsg("DevIOSetEquipmentPlanningRequest","ppsPlanningExtention=%p hHandleRequest=%p hDiscoveryDLL=%p",
								(*ppsPlanningExtention),hHandleRequest,hDiscoveryDLL);


		usErreur = DevIOSetExtension(DEVIO_NO_NAME,hDevIOEquipmentHandle, 
									DEVIO_UNSIGNIFIANT_S,
									DEVIO_REFERENCE_EXTENSION_PLANNING,
									(*ppsPlanningExtention));

	}
	else
	{
		usErreur = DEVIO_SYSTEM_ERROR ;
	}

return(usErreur);
}

USHORT DevIOSetEquipmentDncRequest(HANDLE hDiscoveryDLL,HANDLE hHandleRequest,
									_DEVIO_OBJECT_HANDLE hDevIOEquipmentHandle,
									PDEVIO_DNC_EXTENSION *ppsDncExtention)
{
USHORT usErreur;

 	*ppsDncExtention = (PDEVIO_DNC_EXTENSION)MemAlloc(sizeof(DEVIO_DNC_EXTENSION) );

	if(*ppsDncExtention)
	{
		// on crée une extention de l'entité Equipement.
		(*ppsDncExtention)->hDiscoveryDll  = hDiscoveryDLL ;
		(*ppsDncExtention)->hHandleRequest = hHandleRequest ;

		DevIOLogMsg("DevIOSetEquipmentDncRequest","ppsDncExtention=%p hHandleRequest=%p hDiscoveryDLL=%p",
								(*ppsDncExtention),hHandleRequest,hDiscoveryDLL);


		usErreur = DevIOSetExtension(DEVIO_NO_NAME,hDevIOEquipmentHandle, 
									DEVIO_UNSIGNIFIANT_S, 
									DEVIO_REFERENCE_EXTENSION_DNC,
									(*ppsDncExtention));

	}
	else
	{
		usErreur = DEVIO_SYSTEM_ERROR ;
	}

return(usErreur);
}

USHORT DevIOSetEquipmentControlRequest(HANDLE hDiscoveryDLL,HANDLE hHandleRequest,
										 _DEVIO_OBJECT_HANDLE hDevIOEquipmentHandle,
										 PDEVIO_CONTROL_EXTENSION *ppsControlExtention)
{
USHORT usErreur;

 	*ppsControlExtention = (PDEVIO_CONTROL_EXTENSION)MemAlloc(sizeof(DEVIO_CONTROL_EXTENSION) );

	if(*ppsControlExtention)
	{
		// on crée une extention de l'entité Equipement.
		(*ppsControlExtention)->hDiscoveryDll  = hDiscoveryDLL ;
		(*ppsControlExtention)->hHandleRequest = hHandleRequest ;

		DevIOLogMsg("DevIOSetEquipmentControlRequest","ppsControlExtention=%p hHandleRequest=%p hDiscoveryDLL=%p",
								(*ppsControlExtention),hHandleRequest,hDiscoveryDLL);


		usErreur = DevIOSetExtension(DEVIO_NO_NAME,hDevIOEquipmentHandle, 
									DEVIO_UNSIGNIFIANT_S,
									DEVIO_REFERENCE_EXTENSION_CONTROL,
									(*ppsControlExtention));

	}
	else
	{
		usErreur = DEVIO_SYSTEM_ERROR ;
	}

return(usErreur);
}
// cette fonction transmet la demande de planning à l'interface équipement.
// L'équipement est à ce stade connecté, au sens du protocole.
//
USHORT DevIOSendInterfaceEquipmentPlanningRequest(_PDEVIO_PASSPORT psEquipmentPassport,
												PDEVIO_PLANNING_EXTENSION psPlanningExtension)
{
USHORT usErreur = DEVIO_OK;
_DEVIO_STATUS sDevIOStatus;
USHORT usFileState;
PTELYO_XML_PLANNING_REQUEST pPlanningRequest;

	if(psEquipmentPassport->psEquipmentInterface)
	{

		// on teste si l'interface équipment est opérationnel
		if(psEquipmentPassport->psEquipmentInterface->sHeader.usStatus == DEVIO_OK )
		{
			// on teste si l'équipement est connecté

			if(psEquipmentPassport->psEquipment->usStateConnection == DEVIO_EQUIPMENT_CONNECTION)
			{
				pPlanningRequest = (PTELYO_XML_PLANNING_REQUEST) psPlanningExtension->hHandleRequest;

				usErreur = DevIOFile2(pPlanningRequest->achDevIOFileLongName,DEVIO_NO_HANDLE,
														DEVIO_ASYNCHRONE,&(pPlanningRequest->sFileAttributs),
														&sDevIOStatus,&usFileState,NULL,NULL);

			
			}
			else
			{
				// l'équipement est déconnecté !!
				usErreur = DEVIO_DISCONNECTION ;
			}
		}
		else
		{
			// l'interface est en défaut.
			usErreur = DEVIO_SYSTEM_ERROR ;
		}
	}
	else
	{
		// l'équipement ne possède pas d'interface !! donc n'est pas auto découvrable..
		usErreur = DEVIO_ILLEGAL;
	}

	if(usErreur)
	{
		DevIODbSetEquipementStatut("",psEquipmentPassport->sId.ulObjectNumber,DEVIO_DISCOVERY_START);
		DevIODbSetEquipementStatut("",psEquipmentPassport->sId.ulObjectNumber,usErreur);
		DevIODbSetEquipementStatut("",psEquipmentPassport->sId.ulObjectNumber,DEVIO_DISCOVERY_STOP);

	}

return(usErreur);
}

USHORT DevIOSendInterfaceEquipmentDncRequest(_PDEVIO_PASSPORT psEquipmentPassport,
												PDEVIO_DNC_EXTENSION psDncExtension)
{
USHORT usErreur = DEVIO_OK;
_DEVIO_STATUS sDevIOStatus;
USHORT usFileState;
PTELYO_XML_DNC_REQUEST pDncRequest;
_DEVIO_PASSPORT		sPassport;
_DEVIO_VALUE		sValue;

	if(psEquipmentPassport->psEquipmentInterface)
	{

		// on teste si l'interface équipment est opérationnel
		if(psEquipmentPassport->psEquipmentInterface->sHeader.usStatus == DEVIO_OK )
		{
			// on teste si l'équipement est connecté

			if(psEquipmentPassport->psEquipment->usStateConnection == DEVIO_EQUIPMENT_CONNECTION)
			{
				pDncRequest = (PTELYO_XML_DNC_REQUEST) psDncExtension->hHandleRequest;

				if( (usErreur = DevIOGetPassport( pDncRequest->achDevIOObjectName, DEVIO_NO_HANDLE, &sPassport )) == DEVIO_OK )
				{
					sValue.i = pDncRequest->fileType;
					usErreur = DevIOWrite2( pDncRequest->achDevIOObjectName, DEVIO_NO_HANDLE, DEVIO_MEMORY, &sValue, NULL, NULL, NULL, NULL );

					if( !usErreur )
					{
						usErreur = DevIOFile2(pDncRequest->achDevIOFileLongName,DEVIO_NO_HANDLE,
														DEVIO_ASYNCHRONE,&(pDncRequest->sFileAttributs),
														&sDevIOStatus,&usFileState,NULL,NULL);
					}
				}
			}
			else
			{
				// l'équipement est déconnecté !!
				usErreur = DEVIO_DISCONNECTION ;
			}
		}
		else
		{
			// l'interface est en défaut.
			usErreur = DEVIO_SYSTEM_ERROR ;
		}
	}
	else
	{
		// l'équipement ne possède pas d'interface !! donc n'est pas auto découvrable..
		usErreur = DEVIO_ILLEGAL;
	}

	if(usErreur)
	{
		DevIODbSetEquipementStatut("",psEquipmentPassport->sId.ulObjectNumber,DEVIO_DISCOVERY_START);
		DevIODbSetEquipementStatut("",psEquipmentPassport->sId.ulObjectNumber,usErreur);
		DevIODbSetEquipementStatut("",psEquipmentPassport->sId.ulObjectNumber,DEVIO_DISCOVERY_STOP);

	}

return(usErreur);
}
// cette fonction transmet la demande de planning à l'interface équipement.
// L'équipement est à ce stade connecté, au sens du protocole.
//
USHORT DevIOSendInterfaceEquipmentControlRequest(_PDEVIO_PASSPORT psEquipmentPassport,
												PDEVIO_CONTROL_EXTENSION psControlExtension)
{
USHORT usErreur = DEVIO_OK;
PTELYO_XML_CONTROL_REQUEST pControlRequest;
CHAR   pszObjectName[DEVIO_LEN_OBJECT_LONG_NAME+1];
_DEVIO_PASSPORT sPassportInfo;
_DEVIO_VALUE sPhysicalValue;



	if(psEquipmentPassport->psEquipmentInterface)
	{

		// on teste si l'interface équipment est opérationnel
		if(psEquipmentPassport->psEquipmentInterface->sHeader.usStatus == DEVIO_OK )
		{
			// on teste si l'équipement est connecté

			if(psEquipmentPassport->psEquipment->usStateConnection == DEVIO_EQUIPMENT_CONNECTION)
			{
					// indiquer le début d'auto découverte de l'équipement.
				DevIODbSetEquipementStatut("",psEquipmentPassport->sId.ulObjectNumber,DEVIO_CONTROL_START);

				pControlRequest = (PTELYO_XML_CONTROL_REQUEST) psControlExtension->hHandleRequest;
				// on indique la déconnexion..
				sPhysicalValue.us = pControlRequest->usIoctrlFunction;
				sprintf( pszObjectName, "%s:%s", pControlRequest->achEquipmentName, DEVIO_ENTITY_IOCTRL );
				usErreur = DevIOGetPassport( pszObjectName, DEVIO_NO_HANDLE, &sPassportInfo );
				if(!usErreur)
					usErreur = DevIOWrite2( pszObjectName, DEVIO_NO_HANDLE, DEVIO_MEMORY, &sPhysicalValue, NULL, NULL, NULL, NULL );


			
			}
			else
			{
				// l'équipement est déconnecté !!
				usErreur = DEVIO_DISCONNECTION ;
			}
		}
		else
		{
			// l'interface est en défaut.
			usErreur = DEVIO_SYSTEM_ERROR ;
		}
	}
	else
	{
		// l'équipement ne possède pas d'interface !! donc n'est pas auto découvrable..
		usErreur = DEVIO_ILLEGAL;
	}

	if(usErreur)
	{
		DevIODbSetEquipementStatut("",psEquipmentPassport->sId.ulObjectNumber,DEVIO_CONTROL_START);
		DevIODbSetEquipementStatut("",psEquipmentPassport->sId.ulObjectNumber,usErreur);
		DevIODbSetEquipementStatut("",psEquipmentPassport->sId.ulObjectNumber,DEVIO_CONTROL_STOP);

	}

return(usErreur);
}


// cette fonction transmet la demande d'auto découverte à l'interface équipement.
// L'équipement est à ce stade connecté, au sens du protocole.
//
USHORT DevIOSendInterfaceEquipmentDiscoveryRequest(_PDEVIO_PASSPORT psEquipmentPassport,
												PDEVIO_DISCOVERY_EXTENSION psDiscoveryExtension)
{
USHORT usErreur = DEVIO_OK;
DEVIO_SRV_EQUIPMENT_DISCOVERY sSrvEquipmentDiscovery;


	if(psEquipmentPassport->psEquipmentInterface)
	{
		memset(&sSrvEquipmentDiscovery,0,sizeof(sSrvEquipmentDiscovery));

		// on teste si l'interface équipment est opérationnel
		if(psEquipmentPassport->psEquipmentInterface->sHeader.usStatus == DEVIO_OK )
		{
			// on teste si l'équipement est connecté

			if(psEquipmentPassport->psEquipment->usStateConnection == DEVIO_EQUIPMENT_CONNECTION)
			{
				/* ED 16/4/2008: se sera plus simple et homogène avec les autres services.. 
				A OTER LORSQUE JULIAN SERA OK EN GENERATION SUR TREND, VOIR AVEC LUI...*/

				sSrvEquipmentDiscovery.hEquipmentHandle = psEquipmentPassport->psEquipment->sHeader.hHandle;

				/* ED 16/4/2008: se sera plus simple et homogène avec les autres services..
				// handle de l'équipement
				// adesse sur l'équipement en mémoire DB
				sSrvEquipmentDiscovery.psEquipement = psEquipmentPassport->psEquipment;
				*/
				sSrvEquipmentDiscovery.psDiscoveryExtension = psDiscoveryExtension ;

				// on crée la requête de lecture à émettre vers l'interface protocole
				// adresse de l'équipement
				strcpy(sSrvEquipmentDiscovery.aucEquipmentAddress,
									psEquipmentPassport->psEquipment->aucAddress);

				strcpy(sSrvEquipmentDiscovery.aucEquipmentParameters,
									psEquipmentPassport->psEquipment->aucParameters);

				// possibilité d'appel entrant sur un canal qui n'est pas
				// réservé en sortant pour l'équipement..
				if((psEquipmentPassport->psEquipment->usEquipmentChannelOffset != DEVIO_UNSIGNIFIANT_S) &&
					(psEquipmentPassport->psEquipment->ausChannelNumber[psEquipmentPassport->psEquipment->usEquipmentChannelOffset] 
						== psEquipmentPassport->psEquipment->usChannelNumberInUse))
				{
					strcpy(sSrvEquipmentDiscovery.aucEquipmentCallAddress,
						psEquipmentPassport->psEquipment->aucCallAddress[psEquipmentPassport->psEquipment->usEquipmentChannelOffset]);
				}
				else if (psEquipmentPassport->psEquipment->usEquipmentChannelOffset == DEVIO_UNSIGNIFIANT_S &&
						psEquipmentPassport->psEquipment->ausChannelNumber[0] == 0 &&
						psEquipmentPassport->psEquipment->aucCallAddress[0][0] != '\0')
				{
					strcpy(sSrvEquipmentDiscovery.aucEquipmentCallAddress, psEquipmentPassport->psEquipment->aucCallAddress[0]);
				}
				else
				{
					// le canal sur lequel on est connecté ne correspond pas à un canal possible en  sortant => 
					// on ne connait pas la CALL adresse..
					strcpy(sSrvEquipmentDiscovery.aucEquipmentCallAddress,"");
				}

				// identité de la variable pour une mise à jour en retour interface
				sSrvEquipmentDiscovery.sHeader.sPassport = *psEquipmentPassport;
				
				DevIOLogMsg("DevIOSendInterfaceEquipmentDiscoveryRequest","%s psDiscoveryExtension=%p",sSrvEquipmentDiscovery.sHeader.sPassport.sId.aucName,
																			sSrvEquipmentDiscovery.psDiscoveryExtension );


				// initialisation des statuts aux dernières valeurs connues
				sSrvEquipmentDiscovery.sHeader.sStatus.usBoard	= 
						psEquipmentPassport->psBoard->sHeader.usStatus;
			
			
				if(psEquipmentPassport->ulNumChannel != DEVIO_UNSIGNIFIANT)
				{
					sSrvEquipmentDiscovery.sHeader.sStatus.usChannel		=  DEVIO_OK; 
					// nom de la couche de gestion du canal (nom de la boite APIRIC)
					sprintf(sSrvEquipmentDiscovery.sHeader.aucChannelInterface,"%s%s",
						pszDevIONameServeur,
						psEquipmentPassport->psChannel->sHeader.aucName);
					// adresse du canal ex COM1
					strcpy(sSrvEquipmentDiscovery.sHeader.aucChannelAddress,
									psEquipmentPassport->psChannel->aucAddress);

					sSrvEquipmentDiscovery.sHeader.ulInactivityDelay = 
						sDevIODb[DEVIO_CHANNEL_PARAMETERS].sMem.psChannelParameters[psEquipmentPassport->psChannel->usChannelParametersNumber].ulInactivityDetectionDelay;

					sSrvEquipmentDiscovery.sHeader.ulSessionDelay = 
						sDevIODb[DEVIO_CHANNEL_PARAMETERS].sMem.psChannelParameters[psEquipmentPassport->psChannel->usChannelParametersNumber].ulTimeOutSession;
				}
				else
				{
					//pas de canal !! pourtant l'équipement est connecté !!!)
					sSrvEquipmentDiscovery.sHeader.sStatus.usChannel = DEVIO_NO_DATA ;
							psEquipmentPassport->psChannel->sHeader.usStatus; 
					// nom de la couche de gestion du canal (nom de la boite APIRIC)
					strcpy(sSrvEquipmentDiscovery.sHeader.aucChannelInterface,"");
					// adresse du canal ex COM1
					strcpy(sSrvEquipmentDiscovery.sHeader.aucChannelAddress,"");

					sSrvEquipmentDiscovery.sHeader.ulInactivityDelay = 0 ;
					sSrvEquipmentDiscovery.sHeader.ulSessionDelay = 0 ;
				}
				// attention ne pas recpier le statut de l'équipement qui peut
				// etre DEVIO_CONNECT et durant l'échange passe à DEVIO_DECONNECT
				// mais si l'interface equipement oublie la mise à jour
				// on reconnecte !!!
				sSrvEquipmentDiscovery.sHeader.sStatus.usEquipment	= DEVIO_OK ;

				sSrvEquipmentDiscovery.sHeader.sStatus.usEquipmentInterface = 
						psEquipmentPassport->psEquipmentInterface->sHeader.usStatus;

				sSrvEquipmentDiscovery.sHeader.ulTimeOut = psEquipmentPassport->psEquipment->ulTimeOut;		
				sSrvEquipmentDiscovery.sHeader.usNumberOfRetry = psEquipmentPassport->psEquipment->usMaxRetry ;


				if( psDevIODiscoveryContext->sDll[(USHORT) psDiscoveryExtension->hDiscoveryDll ].hFunctionGetImportFile( psDiscoveryExtension->hHandleRequest,(PSZ) sSrvEquipmentDiscovery.achDiscoveryArguments) != DEVIO_OK)
					strcpy(sSrvEquipmentDiscovery.achDiscoveryArguments,psEquipmentPassport->psEquipmentInterface->aucArguments);

				// indiquer le début d'auto découverte de l'équipement.
				DevIODbSetEquipementStatut("",psEquipmentPassport->sId.ulObjectNumber,DEVIO_DISCOVERY_START);

				// émission et traitement de l'accès
				usErreur = DevIOProcessReqInterfaceEq(psEquipmentPassport,
									psEquipmentPassport->psEquipmentInterface->sHeader.aucName,
											DEVIO_RID_DISCOVERY,
											(PDEVIO_SRV_HEADER)&sSrvEquipmentDiscovery, 
											sizeof(sSrvEquipmentDiscovery),
											DEVIO_ASYNCHRONE,NULL,
											NULL,0);
			}
			else
			{
				// l'équipement est déconnecté !!
				usErreur = DEVIO_DISCONNECTION ;
			}
		}
		else
		{
			// l'interface est en défaut.
			usErreur = DEVIO_SYSTEM_ERROR ;
		}
	}
	else
	{
		// l'équipement ne possède pas d'interface !! donc n'est pas auto découvrable..
		usErreur = DEVIO_ILLEGAL;
	}

	if(usErreur)
	{
		DevIODbSetEquipementStatut("",psEquipmentPassport->sId.ulObjectNumber,DEVIO_DISCOVERY_START);
		DevIODbSetEquipementStatut("",psEquipmentPassport->sId.ulObjectNumber,usErreur);
		DevIODbSetEquipementStatut("",psEquipmentPassport->sId.ulObjectNumber,DEVIO_DISCOVERY_STOP);

	}

return(usErreur);
}
// Cette fonction est appelée par les DLL planning, lors qu'elle perçoit une demande 
// de lecture ecriture de planning.
// la DLL a l'origine de la demande est identifiée par hDiscoveryDLL.
// la demande interne à cette DLL est identifiée par psHandleRequest
DEVIO_API USHORT DevIODBStartEquipmentPlanning(HANDLE hDiscoveryDLL,
													   HANDLE psHandleRequest,
													   _DEVIO_EQUIPMENT sDevioEquipment)
{
USHORT usErreur = DEVIO_OK;
_DEVIO_PASSPORT sEquipmentPassport;
_DEVIO_ID sPlanningId;
PDEVIO_PLANNING_EXTENSION psPlanningExtension;
PTELYO_XML_PLANNING_REQUEST pPlanningRequest = (PTELYO_XML_PLANNING_REQUEST)psHandleRequest;

	usErreur = DevIOGetIdentity(pPlanningRequest->achDevIOFileLongName, DEVIO_NO_HANDLE, &sPlanningId);
	if (usErreur != DEVIO_OK)
		return usErreur;

	// traitement d'une demande d'auto découverte, issue d'une DLL d'auto découverte 
	// identifiée par son Handle 
	DevIOLogMsg("DevIODBStartEquipmentPlanning","%s",sDevioEquipment.sHeader.aucName);

	// La DLL fournit une structure Equipement totalement renseignée (avec les liens qui
	// vont bien !!

	// L'équipement peut ou non existé au préalable.. S'il n'existe pas, le serveur crée
	// un équipement vide d'E/S et du reste..

	usErreur = DevIOGetPassport(sDevioEquipment.sHeader.aucName,DEVIO_NO_HANDLE,
								&sEquipmentPassport) ;

	if(!usErreur)
	{
		//  on vérifie si pas déja un autodécouverte en cours...
		usErreur = DevIOGetExtension(DEVIO_NO_NAME,
							sEquipmentPassport.sId.hObjectHandle,
							DEVIO_UNSIGNIFIANT_S,
							DEVIO_REFERENCE_EXTENSION_PLANNING,&psPlanningExtension);
		
		if(usErreur == DEVIO_NOT_FOUND)
		{
			// L'équipement est-il en connexion ?
			if(DevIOStateConnection(DEVIO_NO_NAME,sEquipmentPassport.sId.hObjectHandle,
										 NULL,NULL,NULL,NULL,NULL))
			{
				//  On mémorise qu'une demande de planning est effective sur l'équipement.
				//
				DevIOLogMsg("DevIODBStartEquipmentPlanning","DevIOSetEquipmentPlanningRequest (1) %s",sDevioEquipment.sHeader.aucName);

				usErreur = DevIOSetEquipmentPlanningRequest(hDiscoveryDLL,
															psHandleRequest,
															sEquipmentPassport.sId.hObjectHandle,
															&psPlanningExtension);
 
				if(!usErreur)
				{
					PTELYO_XML_PLANNING_REQUEST pPlanningRequest = (PTELYO_XML_PLANNING_REQUEST) psHandleRequest;

					// l'équipement est-connecté... : envoyer la demande de planning
					// l'interface IE.
					usErreur = DevIOSendInterfaceEquipmentPlanningRequest(&sEquipmentPassport,psPlanningExtension);

					if (usErreur != DEVIO_OK)
					{
						DevIOFreeAllPlanningRequest(&sEquipmentPassport);
					}
				}
			}
			else
			{
				PTELYO_XML_PLANNING_REQUEST pPlanningRequest;
				pPlanningRequest = (PTELYO_XML_PLANNING_REQUEST) psHandleRequest;
				pPlanningRequest->bConnect = TRUE;
				DevIOLogMsg("DevIODBStartEquipmentPlanning","DevIOSetEquipmentPlanningRequest (2) %s",sDevioEquipment.sHeader.aucName);

				//  on mémorise avant connection pour plus de clarté en trace..;(de toute façon on est bloqué par Sem Event...)
				//  On mémorise qu'une demande de planning est effective sur l'équipement.
				//
				usErreur = DevIOSetEquipmentPlanningRequest(hDiscoveryDLL,
															psHandleRequest,
															sEquipmentPassport.sId.hObjectHandle,
															&psPlanningExtension);

				if(!usErreur)
				{
					// la connexion est en cours.;;
					// On connecte l'équipement au préalable. Après connexion positive (cf ConnexionV6.c),
					// la demande sera transmise à l'interface IE
					// connexion de l'équipement.
					

					usErreur = DevIOConnect2(DEVIO_NO_NAME,sEquipmentPassport.sId.hObjectHandle,
											DEVIO_ASYNCHRONE ,
											0,0,0,	// timeout, session = par défaut dans la base
											NULL,NULL,NULL,&sEquipmentPassport.sId,NULL);

					DevIOLogMsg("DevIODBStartEquipmentPlanning","DevIOConnect2 %s = %u...",sDevioEquipment.sHeader.aucName,usErreur);

					if(usErreur == DEVIO_BUSY)
					{
						// connexion en cours..
						usErreur = DEVIO_OK;
						
					}
					if((usErreur == DEVIO_NOT_AVAILABLE)||(usErreur == DEVIO_BAD_CONFIG))
						DevIOResetExtension(DEVIO_NO_NAME,sEquipmentPassport.sId.hObjectHandle, 
										DEVIO_UNSIGNIFIANT_S,
										DEVIO_REFERENCE_EXTENSION_PLANNING,
										psPlanningExtension);
				}
			}
		}
		else
		{
			// unne autodécouverte déja en cours
			DevIOLogMsg("DevIODBStartEquipmentPlanning","error %s : Request Planning in process... ",sDevioEquipment.sHeader.aucName);
			usErreur = DEVIO_DISCOVERY_START;
		}
	}

return(usErreur);
}

// Cette fonction est appelée par les DLL Dnc, 
// la DLL a l'origine de la demande est identifiée par hDiscoveryDLL.
// la demande interne à cette DLL est identifiée par psHandleRequest
DEVIO_API USHORT DevIODBStartEquipmentDnc(HANDLE hDiscoveryDLL,
													   HANDLE psHandleRequest,
													   _DEVIO_EQUIPMENT sDevioEquipment)
{
USHORT usErreur = DEVIO_OK;
_DEVIO_PASSPORT sEquipmentPassport;
PDEVIO_DNC_EXTENSION psDncExtension;

	// traitement d'une demande d'auto découverte, issue d'une DLL d'auto découverte 
	// identifiée par son Handle 
	DevIOLogMsg("DevIODBStartEquipmentDnc","%s",sDevioEquipment.sHeader.aucName);

	// La DLL fournit une structure Equipement totalement renseignée (avec les liens qui
	// vont bien !!

	// L'équipement peut ou non existé au préalable.. S'il n'existe pas, le serveur crée
	// un équipement vide d'E/S et du reste..

	usErreur = DevIOGetPassport(sDevioEquipment.sHeader.aucName,DEVIO_NO_HANDLE,
								&sEquipmentPassport) ;

	if(!usErreur)
	{
		//  on vérifie si pas déja un autodécouverte en cours...
		usErreur = DevIOGetExtension(DEVIO_NO_NAME,
							sEquipmentPassport.sId.hObjectHandle,
							DEVIO_UNSIGNIFIANT_S, 
							DEVIO_REFERENCE_EXTENSION_DNC,&psDncExtension);
		
		if(usErreur == DEVIO_NOT_FOUND)
		{
			// L'équipement est-il en connexion ?
			if(DevIOStateConnection(DEVIO_NO_NAME,sEquipmentPassport.sId.hObjectHandle,
										 NULL,NULL,NULL,NULL,NULL))
			{
				//  On mémorise qu'une demande est effective sur l'équipement.
				//
				DevIOLogMsg("DevIODBStartEquipmentDnc","DevIOSetEquipmentDncRequest (1) %s",sDevioEquipment.sHeader.aucName);

				usErreur = DevIOSetEquipmentDncRequest(hDiscoveryDLL,
															psHandleRequest,
															sEquipmentPassport.sId.hObjectHandle,
															&psDncExtension);

				if(!usErreur)
				{
					// l'équipement est-connecté... : envoyer la demande
					// l'interface IE.
					usErreur = DevIOSendInterfaceEquipmentDncRequest(&sEquipmentPassport,psDncExtension);
				}
			}
			else
			{
				PTELYO_XML_DNC_REQUEST pDncRequest;
				pDncRequest = (PTELYO_XML_DNC_REQUEST) psHandleRequest;
				pDncRequest->bConnect = TRUE;
				DevIOLogMsg("DevIODBStartEquipmentDnc","DevIOSetEquipmentDncRequest (2) %s",sDevioEquipment.sHeader.aucName);

				//  on mémorise avant connection pour plus de clarté en trace..;(de toute façon on est bloqué par Sem Event...)
				//  On mémorise qu'une demande est effective sur l'équipement.
				//
				usErreur = DevIOSetEquipmentDncRequest(hDiscoveryDLL,
															psHandleRequest,
															sEquipmentPassport.sId.hObjectHandle,
															&psDncExtension);

				if(!usErreur)
				{
					// la connexion est en cours.;;
					// On connecte l'équipement au préalable. Après connexion positive (cf ConnexionV6.c),
					// la demande sera transmise à l'interface IE
					// connexion de l'équipement.
					

					usErreur = DevIOConnect2(DEVIO_NO_NAME,sEquipmentPassport.sId.hObjectHandle,
											DEVIO_ASYNCHRONE ,
											0,0,0,	// timeout, session = par défaut dans la base
											NULL,NULL,NULL,&sEquipmentPassport.sId,NULL);

					DevIOLogMsg("DevIODBStartEquipmentDnc","DevIOConnect2 %s = %u...",sDevioEquipment.sHeader.aucName,usErreur);

					if(usErreur == DEVIO_BUSY)
					{
						// connexion en cours..
						usErreur = DEVIO_OK;
						
					}
					if((usErreur == DEVIO_NOT_AVAILABLE)||(usErreur == DEVIO_BAD_CONFIG))
					{
						DevIOResetExtension(DEVIO_NO_NAME,sEquipmentPassport.sId.hObjectHandle, 
										DEVIO_UNSIGNIFIANT_S, 
										DEVIO_REFERENCE_EXTENSION_DNC,
										psDncExtension);
					}
				}
			}
		}
		else
		{
			// une autodécouverte déja en cours
			DevIOLogMsg("DevIODBStartEquipmentDnc","error %s : Request Dnc Operation in process... ",sDevioEquipment.sHeader.aucName);
			usErreur = DEVIO_DISCOVERY_START;
		}
	}

return(usErreur);
}
// Cette fonction est appelée par les DLL control, lors qu'elle perçoit une demande 
// de IOCTRL.
// la DLL a l'origine de la demande est identifiée par hDiscoveryDLL.
// la demande interne à cette DLL est identifiée par psHandleRequest
DEVIO_API USHORT DevIODBStartEquipmentControl(HANDLE hDiscoveryDLL,
													   HANDLE psHandleRequest,
													   _DEVIO_EQUIPMENT sDevioEquipment)
{
USHORT usErreur = DEVIO_OK;
_DEVIO_PASSPORT sEquipmentPassport;
PDEVIO_CONTROL_EXTENSION psControlExtension;

	// traitement d'une demande d'auto découverte, issue d'une DLL d'auto découverte 
	// identifiée par son Handle 
	DevIOLogMsg("DevIODBStartEquipmentControl","%s",sDevioEquipment.sHeader.aucName);

	// La DLL fournit une structure Equipement totalement renseignée (avec les liens qui
	// vont bien !!

	// L'équipement peut ou non existé au préalable.. S'il n'existe pas, le serveur crée
	// un équipement vide d'E/S et du reste..

	usErreur = DevIOGetPassport(sDevioEquipment.sHeader.aucName,DEVIO_NO_HANDLE,
								&sEquipmentPassport) ;

	if(!usErreur)
	{
		//  on vérifie si pas déja un autodécouverte en cours...
		usErreur = DevIOGetExtension(DEVIO_NO_NAME,
							sEquipmentPassport.sId.hObjectHandle,
							DEVIO_UNSIGNIFIANT_S,
							DEVIO_REFERENCE_EXTENSION_CONTROL,&psControlExtension);
		
		if(usErreur == DEVIO_NOT_FOUND)
		{
			// L'équipement est-il en connexion ?
			if(DevIOStateConnection(DEVIO_NO_NAME,sEquipmentPassport.sId.hObjectHandle,
										 NULL,NULL,NULL,NULL,NULL))
			{
				//  On mémorise qu'une demande de planning est effective sur l'équipement.
				//
				DevIOLogMsg("DevIODBStartEquipmentControl","DevIOSetEquipmentControlRequest (1) %s",sDevioEquipment.sHeader.aucName);

				usErreur = DevIOSetEquipmentControlRequest(hDiscoveryDLL,
															psHandleRequest,
															sEquipmentPassport.sId.hObjectHandle,
															&psControlExtension);
 
				if(!usErreur)
				{
					// l'équipement est-connecté... : envoyer la demande 
					// l'interface IE.
					usErreur = DevIOSendInterfaceEquipmentControlRequest(&sEquipmentPassport,psControlExtension);
				}
			}
			else
			{
				PTELYO_XML_CONTROL_REQUEST pControlRequest;
				pControlRequest = (PTELYO_XML_CONTROL_REQUEST) psHandleRequest;
				pControlRequest->bConnect = TRUE;
				DevIOLogMsg("DevIODBStartEquipmentControl","DevIOSetEquipmentControlRequest (2) %s",sDevioEquipment.sHeader.aucName);

				//  on mémorise avant connection pour plus de clarté en trace..;(de toute façon on est bloqué par Sem Event...)
				//  On mémorise qu'une demande de Control est effective sur l'équipement.
				//
				usErreur = DevIOSetEquipmentControlRequest(hDiscoveryDLL,
															psHandleRequest,
															sEquipmentPassport.sId.hObjectHandle,
															&psControlExtension);

				if(!usErreur)
				{
					// la connexion est en cours.;;
					// On connecte l'équipement au préalable. Après connexion positive (cf ConnexionV6.c),
					// la demande sera transmise à l'interface IE
					// connexion de l'équipement.
					

					usErreur = DevIOConnect2(DEVIO_NO_NAME,sEquipmentPassport.sId.hObjectHandle,
											DEVIO_ASYNCHRONE ,
											0,0,0,	// timeout, session = par défaut dans la base
											NULL,NULL,NULL,&sEquipmentPassport.sId,NULL);

					DevIOLogMsg("DevIODBStartEquipmentControl","DevIOConnect2 %s = %u...",sDevioEquipment.sHeader.aucName,usErreur);

					if(usErreur == DEVIO_BUSY)
					{
						// connexion en cours..
						usErreur = DEVIO_OK;
						
					}
					if((usErreur == DEVIO_NOT_AVAILABLE)||(usErreur == DEVIO_BAD_CONFIG))
						DevIOResetExtension(DEVIO_NO_NAME,sEquipmentPassport.sId.hObjectHandle, 
										DEVIO_UNSIGNIFIANT_S,
										DEVIO_REFERENCE_EXTENSION_CONTROL,
										psControlExtension);
				}
			}
		}
		else
		{
			// une demande déja en cours
			DevIOLogMsg("DevIODBStartEquipmentControl","error %s : Request Control in process... ",sDevioEquipment.sHeader.aucName);
			usErreur = DEVIO_CONTROL_START;
		}
	}

return(usErreur);
}
// Cette fonction est appelée par les DLL d'auto découverte, lors qu'elle perçoit une demande 
// d'auto découverte d'un équipement.
// la DLL a l'origine de la demande est identifiée par hDiscoveryDLL.
// la demande interne à cette DLL est identifiée par psHandleRequest
DEVIO_API USHORT DevIODBStartEquipmentDiscovery(HANDLE hDiscoveryDLL,
													   HANDLE psHandleRequest,
													   _DEVIO_EQUIPMENT sDevioEquipment,
													   PSZ pszErrorMsg)
{
USHORT usErreur = DEVIO_OK;
_DEVIO_PASSPORT sEquipmentPassport ;
_DEVIO_ID sDevIOId;
PDEVIO_DISCOVERY_EXTENSION psDiscoveryExtension;
USHORT usCmpChannel;

	// traitement d'une demande d'auto découverte, issue d'une DLL d'auto découverte 
	// identifiée par son Handle 
	DevIOLogMsg("DevIODBStartEquipmentDiscovery","%s",sDevioEquipment.sHeader.aucName);

	// La DLL fournit une structure Equipement totalement renseignée (avec les liens qui
	// vont bien !!

	// L'équipement peut ou non existé au préalable.. S'il n'existe pas, le serveur crée
	// un équipement vide d'E/S et du reste..

	usErreur = DevIOGetPassport(sDevioEquipment.sHeader.aucName,DEVIO_NO_HANDLE,
								&sEquipmentPassport) ;

	if(usErreur ||
		( sEquipmentPassport.psEquipment->usStateConnection != DEVIO_EQUIPMENT_CONNECTION &&
		  sEquipmentPassport.psEquipment->usStateConnection != DEVIO_BUSY &&
		  sEquipmentPassport.psEquipment->usStateConnection != DEVIO_PROCEEDING &&
		  sEquipmentPassport.psEquipment->usStateConnection != DEVIO_CONNECTION ) )
	{
		// l'équipement n'existe pas => on le crée au préalable.
		DevIOLogMsg("DevIODBStartEquipmentDiscovery","Create %s",sDevioEquipment.sHeader.aucName);

		usErreur = DevIoDBCreate(sDevioEquipment.sHeader.aucName, // nom de l'entité (entrée)
							   DEVIO_EQUIPMENT, // type d'entité (entrée)
							   &sDevioEquipment,		 // données de configuration
	  						   &sDevIOId);

		if(!usErreur)
		{
			// on relit le passport car comme l'équipement n'était pas créé, il n'est pas complé : i n'y a pas
			// les liens..
			usErreur = DevIOGetPassport(sDevioEquipment.sHeader.aucName,DEVIO_NO_HANDLE,
								&sEquipmentPassport) ;
		}
	}
	else
	{
		// l'équipement existe : est-il de même protocole que celui spécifié pour 
		// l'auto découverte ?
		sDevIOId = sEquipmentPassport.sId ;

		if(sEquipmentPassport.psEquipment->ulEquipmentInterfaceNumber != 
				sDevioEquipment.ulEquipmentInterfaceNumber )
		{
			// on ne peut traiter car il faut que cela coïncide !!
			sprintf(pszErrorMsg,"Discovery error : %s is existing but interfaces are in conflict (%s / %s) ",
								sDevioEquipment.sHeader.aucName,
								sDevIODb[DEVIO_EQUIPMENT_INTERFACE].sMem.psEquipmentInterface[sEquipmentPassport.ulNumEquipmentInterface].sHeader.aucName,
								sDevIODb[DEVIO_EQUIPMENT_INTERFACE].sMem.psEquipmentInterface[sDevioEquipment.ulEquipmentInterfaceNumber].sHeader.aucName);

			usErreur = DEVIO_BAD_CONFIG ;
		}
	}

// ED le 6//12/2007		: plutôt comme cela, car attention gros PB si une auto-découverte est déjà en cours sur l'équipement...
	if(!usErreur)
	{
		// ED le 24/8/2007 : on vérifie si pas déja un autodécouverte en cours...
		usErreur = DevIOGetExtension(DEVIO_NO_NAME,
							sEquipmentPassport.sId.hObjectHandle,
							DEVIO_UNSIGNIFIANT_S,
							DEVIO_REFERENCE_EXTENSION_DISCOVERY,&psDiscoveryExtension);
		
		if(usErreur == DEVIO_NOT_FOUND)
		{

			//ED le 20/11/2007: C'est mieux ainsi car on peut redécouvrir en changeant le numéro de TEL sur erreur de frappe...
			// on ré-attribut le numéro de Téléphone de la présent demande.
			// Dans le cas de TELYO III V1, les équipements sont tous sur RTC
			for(usCmpChannel = 0 ; usCmpChannel < DEVIO_MAX_CHANNEL_EQ ; usCmpChannel++)
			{
				sprintf(sEquipmentPassport.psEquipment->aucCallAddress[usCmpChannel],
							sDevioEquipment.aucCallAddress[usCmpChannel]); 
			}

			// ED le 28/11/2005: on tient compte des adresses et paramètres refournis.
			sprintf(sEquipmentPassport.psEquipment->aucAddress,sDevioEquipment.aucAddress);
			sprintf(sEquipmentPassport.psEquipment->aucParameters,sDevioEquipment.aucParameters);

			// L'équipement est-il en connexion ?
			if(DevIOStateConnection(DEVIO_NO_NAME,sDevIOId.hObjectHandle,
										 NULL,NULL,NULL,NULL,NULL))
			{
				//  On mémorise qu'une demande d'auto découverte est effective sur l'équipement.
				//
				DevIOLogMsg("DevIODBStartEquipmentDiscovery","DevIOSetEquipmentDiscoveryRequest (1) %s",sDevioEquipment.sHeader.aucName);

				usErreur = DevIOSetEquipmentDiscoveryRequest(hDiscoveryDLL,
															psHandleRequest,
															sDevIOId.hObjectHandle,
															&psDiscoveryExtension);
 
				if(!usErreur)
				{
					// l'équipement est-connecté... : envoyer la demande d'auto découverte à
					// l'interface IE.
					DevIOSendInterfaceEquipmentDiscoveryRequest(&sEquipmentPassport,psDiscoveryExtension);
				}
			}
			else
			{
				DevIOLogMsg("DevIODBStartEquipmentDiscovery","DevIOSetEquipmentDiscoveryRequest (2) %s",sDevioEquipment.sHeader.aucName);

				// ED le 28/4 : on mémorise avant connection pour plus de clarté en trace..;(de toute façon on est bloqué par Sem Event...)
				//  On mémorise qu'une demande d'auto découverte est effective sur l'équipement.
				//
				usErreur = DevIOSetEquipmentDiscoveryRequest(hDiscoveryDLL,
															psHandleRequest,
															sDevIOId.hObjectHandle,
															&psDiscoveryExtension);

				if(!usErreur)
				{
					// la connexion est en cours.;;
					// On connecte l'équipement au préalable. Après connexion positive (cf ConnexionV6.c),
					// la demande sera transmise à l'interface IE
					// connexion de l'équipement.
					usErreur = DevIOConnect2(DEVIO_NO_NAME,sDevIOId.hObjectHandle,
											DEVIO_ASYNCHRONE ,
											0,0,0,	// timeout, session = par défaut dans la base
											NULL,NULL,NULL,&sDevIOId,NULL);

					DevIOLogMsg("DevIODBStartEquipmentDiscovery","DevIOConnect2 %s = %u...",sDevioEquipment.sHeader.aucName,usErreur);

					if(usErreur == DEVIO_BUSY)
					{
						// connexion en cours..
						usErreur = DEVIO_OK;
					}
					if((usErreur == DEVIO_NOT_AVAILABLE)||(usErreur == DEVIO_BAD_CONFIG))
						DevIOResetExtension(DEVIO_NO_NAME,sEquipmentPassport.sId.hObjectHandle, 
										DEVIO_UNSIGNIFIANT_S,
										DEVIO_REFERENCE_EXTENSION_DISCOVERY,
										psDiscoveryExtension);
				}
			}
		}
		else
		{
			// unne autodécouverte déja en cours
			DevIOLogMsg("DevIODBStartEquipmentDiscovery","error %s : discovery in process... ",sDevioEquipment.sHeader.aucName);
			usErreur = DEVIO_DISCOVERY_START;
		}
	}

return(usErreur);
}
USHORT DevIOFreePlanningRequest(_PDEVIO_PASSPORT psEquipmentPassport,
								 PDEVIO_PLANNING_EXTENSION psPlanningExtension,
								 USHORT usStatus)
{
USHORT usErreur;
PDEVIO_PLANNING_EXTENSION psEqPlanningExtension;

	// on libère le contexte d'auto découverte d'un équipement, en l'indiquant à la 
	// DLL d'auto découverte cliente de la demande initiale.
	//
	// on vérifie s'il y a au moins une autodécouverte en cours (cas d'un asynchronisme de raccrochage de ligne avec StopDiscovery,
	// alors que l'IE traite le planning
	usErreur = DevIOGetExtension(DEVIO_NO_NAME,
						psEquipmentPassport->sId.hObjectHandle,
						DEVIO_UNSIGNIFIANT_S,
						DEVIO_REFERENCE_EXTENSION_PLANNING,&psEqPlanningExtension);
	

	// ED le 28/4/2008: pour permettre un cas possible en simulation...(déconnexion en OPC durant une autodécouverte, avec une IE qui ne traite
	// pas les déconnexion...
	if((usErreur != DEVIO_NOT_FOUND) && (psPlanningExtension ==psEqPlanningExtension))
	{

		// à ce stade, on peut signalerer la fin  de l'autodécouverte, à la DLL à l'initiative de la demande.
		DevIOLogMsg("DevIOFreePlanningRequest","hFunctionStop %s psPlanningExtension=%p hHandleRequest=%p",
			psEquipmentPassport->sId.aucName,psPlanningExtension,psPlanningExtension->hHandleRequest );

		usErreur = psDevIODiscoveryContext->sDll[(USHORT)(psPlanningExtension->hDiscoveryDll)].hFunctionStop(
											psPlanningExtension->hHandleRequest,
											*(psEquipmentPassport->psEquipment),
											usStatus);

		// on libère l'extension DISCOVERY
		usErreur = DevIOResetExtension(DEVIO_NO_NAME,psEquipmentPassport->psEquipment->sHeader.hHandle, 
										DEVIO_UNSIGNIFIANT_S,
										DEVIO_REFERENCE_EXTENSION_PLANNING,
										psPlanningExtension);

		if(!usErreur)
		{
			DevIOLogMsg("DevIOFreePlanningRequest","%s MemFree psPlanningExtension=%p ",
				psEquipmentPassport->sId.aucName,psPlanningExtension);

			// libérer les données 
			MemFree(psPlanningExtension);

		}
	}
	else
	{
		DevIOLogMsg("DevIOFreePlanningRequest","Already done %s psPlanningExtension=%p hHandleRequest=%p",
			psEquipmentPassport->sId.aucName,psPlanningExtension,psPlanningExtension->hHandleRequest );

	}

return(usErreur);
}

USHORT DevIOFreeDncRequest(_PDEVIO_PASSPORT psEquipmentPassport,
								 PDEVIO_DNC_EXTENSION psDncExtension,
								 USHORT usStatus)
{
USHORT usErreur;
PDEVIO_DNC_EXTENSION psEqDncExtension;

	// on libère le contexte d'auto découverte d'un équipement, en l'indiquant à la 
	// DLL d'auto découverte cliente de la demande initiale.
	//
	// on vérifie s'il y a au moins une autodécouverte en cours (cas d'un asynchronisme de raccrochage de ligne avec StopDiscovery,
	// alors que l'IE traite le planning
	usErreur = DevIOGetExtension(DEVIO_NO_NAME,
						psEquipmentPassport->sId.hObjectHandle,
						DEVIO_UNSIGNIFIANT_S, 
						DEVIO_REFERENCE_EXTENSION_DNC,&psEqDncExtension);
	

	// ED le 28/4/2008: pour permettre un cas possible en simulation...(déconnexion en OPC durant une autodécouverte, avec une IE qui ne traite
	// pas les déconnexion...
	if((usErreur != DEVIO_NOT_FOUND) && (psDncExtension ==psEqDncExtension))
	{

		// à ce stade, on peut signalerer la fin  de l'autodécouverte, à la DLL à l'initiative de la demande.
		DevIOLogMsg("DevIOFreeDncRequest","hFunctionStop %s psDncExtension=%p hHandleRequest=%p",
			psEquipmentPassport->sId.aucName,psDncExtension,psDncExtension->hHandleRequest );

		usErreur = psDevIODiscoveryContext->sDll[(USHORT)(psDncExtension->hDiscoveryDll)].hFunctionStop(
											psDncExtension->hHandleRequest,
											*(psEquipmentPassport->psEquipment),
											usStatus);

		// on libère l'extension DISCOVERY
		usErreur = DevIOResetExtension(DEVIO_NO_NAME,psEquipmentPassport->psEquipment->sHeader.hHandle, 
										DEVIO_UNSIGNIFIANT_S, 
										DEVIO_REFERENCE_EXTENSION_DNC,
										psDncExtension);

		if(!usErreur)
		{
			DevIOLogMsg("DevIOFreeDncRequest","%s MemFree psDncExtension=%p ",
				psEquipmentPassport->sId.aucName,psDncExtension);

			// libérer les données 
			MemFree(psDncExtension);

		}
	}
	else
	{
		DevIOLogMsg("DevIOFreeDncRequest","Already done %s psDnxExtension=%p hHandleRequest=%p",
			psEquipmentPassport->sId.aucName,psDncExtension,psDncExtension->hHandleRequest );

	}

return(usErreur);
}

USHORT DevIOFreeControlRequest(_PDEVIO_PASSPORT psEquipmentPassport,
								 PDEVIO_CONTROL_EXTENSION psControlExtension,
								 USHORT usStatus)
{
USHORT usErreur;
PDEVIO_CONTROL_EXTENSION psEqControlExtension;

	// on libère le contexte d'auto découverte d'un équipement, en l'indiquant à la 
	// DLL d'auto découverte cliente de la demande initiale.
	//
	// on vérifie s'il y a au moins une autodécouverte en cours (cas d'un asynchronisme de raccrochage de ligne avec StopDiscovery,
	// alors que l'IE traite le planning
	usErreur = DevIOGetExtension(DEVIO_NO_NAME,
						psEquipmentPassport->sId.hObjectHandle,
						DEVIO_UNSIGNIFIANT_S,
						DEVIO_REFERENCE_EXTENSION_CONTROL,&psEqControlExtension);
	

	// ED le 28/4/2008: pour permettre un cas possible en simulation...(déconnexion en OPC durant une autodécouverte, avec une IE qui ne traite
	// pas les déconnexion...
	if((usErreur != DEVIO_NOT_FOUND) && (psControlExtension ==psEqControlExtension))
	{
		//DDM5686
		/*PTELYO_XML_CONTROL_REQUEST pControlRequest;
		pControlRequest = (PTELYO_XML_CONTROL_REQUEST)psControlExtension->hHandleRequest;*/

		// à ce stade, on peut signalerer la fin  de l'autodécouverte, à la DLL à l'initiative de la demande.
		DevIOLogMsg("DevIOFreeControlRequest","hFunctionStop %s psControlExtension%p hHandleRequest=%p",
			psEquipmentPassport->sId.aucName,psControlExtension,psControlExtension->hHandleRequest );

		//DDM5686
		/*if(psEquipmentPassport->psEquipment->usChannelNumberInUse != DEVIO_UNSIGNIFIANT)
		{
			USHORT usNumChannel = psEquipmentPassport->psEquipment->usChannelNumberInUse;

			if(usNumChannel < sDevIODb[DEVIO_CHANNEL].ulNumber)
			{
				strcpy(pControlRequest->achChannelName,
							sDevIODb[DEVIO_CHANNEL].sMem.psChannel[usNumChannel].sHeader.aucName);
				
				pControlRequest->usChannelState = sDevIODb[DEVIO_CHANNEL].sMem.psChannel[usNumChannel].sHeader.usStatus;
			}
			
		}*/

		usErreur = psDevIODiscoveryContext->sDll[(USHORT)(psControlExtension->hDiscoveryDll)].hFunctionStop(
											psControlExtension->hHandleRequest,
											*(psEquipmentPassport->psEquipment),
											usStatus);

		// on libère l'extension DISCOVERY
		usErreur = DevIOResetExtension(DEVIO_NO_NAME,psEquipmentPassport->psEquipment->sHeader.hHandle, 
										DEVIO_UNSIGNIFIANT_S,
										DEVIO_REFERENCE_EXTENSION_CONTROL,
										psControlExtension);

		if(!usErreur)
		{
			DevIOLogMsg("DevIOFreeControlRequest","%s MemFree psControlExtension=%p ",
				psEquipmentPassport->sId.aucName,psControlExtension);

			// libérer les données 
			MemFree(psControlExtension);

		}
	}
	else
	{
		DevIOLogMsg("DevIOFreeControlRequest","Already done %s psControlExtension=%p hHandleRequest=%p",
			psEquipmentPassport->sId.aucName,psControlExtension,psControlExtension->hHandleRequest );

	}

return(usErreur);
}

USHORT DevIOFreeDiscoveryRequest(_PDEVIO_PASSPORT psEquipmentPassport,
								 PDEVIO_DISCOVERY_EXTENSION psDiscoveryExtension,
								 USHORT usStatus)
{
USHORT usErreur;
PDEVIO_DISCOVERY_EXTENSION psEqDiscoveryExtension;

	// on libère le contexte d'auto découverte d'un équipement, en l'indiquant à la 
	// DLL d'auto découverte cliente de la demande initiale.
	//
	// on vérifie s'il y a au moins une autodécouverte en cours (cas d'un asynchronisme de raccrochage de ligne avec StopDiscovery,
	// alors que l'IE traite l'autodécouverte...
	usErreur = DevIOGetExtension(DEVIO_NO_NAME,
						psEquipmentPassport->sId.hObjectHandle,
						DEVIO_UNSIGNIFIANT_S,
						DEVIO_REFERENCE_EXTENSION_DISCOVERY,&psEqDiscoveryExtension);
	

	// ED le 28/4/2008: pour permettre un cas possible en simulation...(déconnexion en OPC durant une autodécouverte, avec une IE qui ne traite
	// pas les déconnexion...
	if((usErreur != DEVIO_NOT_FOUND) && (psDiscoveryExtension ==psEqDiscoveryExtension))
	{

		// à ce stade, on peut signalerer la fin  de l'autodécouverte, à la DLL à l'initiative de la demande.
		DevIOLogMsg("DevIOFreeDiscoveryRequest","hFunctionStop %s psDiscoveryExtension=%p hHandleRequest=%p",
			psEquipmentPassport->sId.aucName,psDiscoveryExtension,psDiscoveryExtension->hHandleRequest );

		usErreur = psDevIODiscoveryContext->sDll[(USHORT)(psDiscoveryExtension->hDiscoveryDll)].hFunctionStop(
											psDiscoveryExtension->hHandleRequest,
											*(psEquipmentPassport->psEquipment),
											usStatus);

		// on libère l'extension DISCOVERY
		usErreur = DevIOResetExtension(DEVIO_NO_NAME,psEquipmentPassport->psEquipment->sHeader.hHandle, 
										DEVIO_UNSIGNIFIANT_S,
										DEVIO_REFERENCE_EXTENSION_DISCOVERY,
										psDiscoveryExtension);

		if(!usErreur)
		{
			DevIOLogMsg("DevIOFreeDiscoveryRequest","%s MemFree psDiscoveryExtension=%p ",
				psEquipmentPassport->sId.aucName,psDiscoveryExtension);

			// libérer les données 
			MemFree(psDiscoveryExtension);

		}
	}
	else
	{
		DevIOLogMsg("DevIOFreeDiscoveryRequest","Already done %s psDiscoveryExtension=%p hHandleRequest=%p",
			psEquipmentPassport->sId.aucName,psDiscoveryExtension,psDiscoveryExtension->hHandleRequest );

	}

return(usErreur);
}

USHORT DevIOFreeAllDiscoveryRequest( _PDEVIO_PASSPORT psEquipmentPassport )
{
USHORT usErreur;
PDEVIO_DISCOVERY_EXTENSION psDiscoveryExtension;

	// ED le 24/8/2007 : on vérifie si l'on doit faire de l'auto découverte de cet équipement.
	// on vérifie s'il y a au moins une extension de client quelconque
	usErreur = DevIOGetFirstExtension( DEVIO_NO_NAME,
						psEquipmentPassport->psEquipment->sHeader.hHandle,
						DEVIO_UNSIGNIFIANT_S,
						DEVIO_REFERENCE_EXTENSION_DISCOVERY, &psDiscoveryExtension );
	
	if ( usErreur != DEVIO_NOT_FOUND )
	{
		do {
			// on acquitte le Client a l'initiative de la demande de Découverte.
			DevIOFreeDiscoveryRequest( psEquipmentPassport, psDiscoveryExtension, DEVIO_EQUIPMENT_DISCONNECTION );

			// Comme la fonction précédente à supprimé l'élément courant, il faut recommencer depuis le début
			usErreur = DevIOGetFirstExtension( DEVIO_NO_NAME,
						psEquipmentPassport->psEquipment->sHeader.hHandle,
						DEVIO_UNSIGNIFIANT_S,
						DEVIO_REFERENCE_EXTENSION_DISCOVERY, &psDiscoveryExtension );

		} while ( usErreur != DEVIO_NOT_FOUND );
		
		// indiquer la Fin d'auto découverte de l'équipement.
		DevIODbSetEquipementStatut( "", psEquipmentPassport->ulNumEquipment, DEVIO_DISCOVERY_STOP );
	}
	else
	{
		usErreur = DEVIO_OK;
	}
	return usErreur;
}

USHORT DevIOFreeAllPlanningRequest( _PDEVIO_PASSPORT psEquipmentPassport )
{
USHORT usErreur;
PDEVIO_PLANNING_EXTENSION psPlanningExtension;

	// ED le 24/8/2007 : on vérifie si l'on doit faire de l'auto découverte de cet équipement.
	// on vérifie s'il y a au moins une extension de client quelconque
	usErreur = DevIOGetFirstExtension( DEVIO_NO_NAME,
						psEquipmentPassport->psEquipment->sHeader.hHandle,
						DEVIO_UNSIGNIFIANT_S,
						DEVIO_REFERENCE_EXTENSION_PLANNING, &psPlanningExtension );
	
	if ( usErreur != DEVIO_NOT_FOUND )
	{
		do {
			// on acquitte le Client a l'initiative de la demande de Découverte.
			DevIOFreePlanningRequest( psEquipmentPassport, psPlanningExtension, DEVIO_EQUIPMENT_DISCONNECTION );

			// Comme la fonction précédente à supprimé l'élément courant, il faut recommencer depuis le début
			usErreur = DevIOGetFirstExtension( DEVIO_NO_NAME,
						psEquipmentPassport->psEquipment->sHeader.hHandle,
						DEVIO_UNSIGNIFIANT_S,
						DEVIO_REFERENCE_EXTENSION_PLANNING, &psPlanningExtension );

		} while ( usErreur != DEVIO_NOT_FOUND );
		
		// indiquer la Fin d'auto découverte de l'équipement.
		DevIODbSetEquipementStatut( "", psEquipmentPassport->ulNumEquipment, DEVIO_DISCOVERY_STOP );
	}
	else
	{
		usErreur = DEVIO_OK;
	}
	return usErreur;
}
USHORT DevIOFreeAllDncRequest( _PDEVIO_PASSPORT psEquipmentPassport )
{
USHORT usErreur;
PDEVIO_DNC_EXTENSION psDncExtension;

	// on vérifie s'il y a au moins une extension de client quelconque
	usErreur = DevIOGetFirstExtension( DEVIO_NO_NAME,
						psEquipmentPassport->psEquipment->sHeader.hHandle,
						DEVIO_UNSIGNIFIANT_S, 
						DEVIO_REFERENCE_EXTENSION_DNC, &psDncExtension );
	
	if ( usErreur != DEVIO_NOT_FOUND )
	{
		do {
			// on acquitte le Client a l'initiative de la demande de Découverte.
			DevIOFreeDncRequest( psEquipmentPassport, psDncExtension, DEVIO_EQUIPMENT_DISCONNECTION );

			// Comme la fonction précédente à supprimé l'élément courant, il faut recommencer depuis le début
			usErreur = DevIOGetFirstExtension( DEVIO_NO_NAME,
						psEquipmentPassport->psEquipment->sHeader.hHandle,
						DEVIO_UNSIGNIFIANT_S, 
						DEVIO_REFERENCE_EXTENSION_DNC, &psDncExtension );

		} while ( usErreur != DEVIO_NOT_FOUND );
		
		// indiquer la Fin d'auto découverte de l'équipement.
		DevIODbSetEquipementStatut( "", psEquipmentPassport->ulNumEquipment, DEVIO_DISCOVERY_STOP );
	}
	else
	{
		usErreur = DEVIO_OK;
	}
	return usErreur;
}
USHORT DevIOFreeAllControlRequest( _PDEVIO_PASSPORT psEquipmentPassport )
{
USHORT usErreur;
PDEVIO_CONTROL_EXTENSION psControlExtension;

	// ED le 24/8/2007 : on vérifie si l'on doit faire de l'auto découverte de cet équipement.
	// on vérifie s'il y a au moins une extension de client quelconque
	usErreur = DevIOGetFirstExtension( DEVIO_NO_NAME,
						psEquipmentPassport->psEquipment->sHeader.hHandle,
						DEVIO_UNSIGNIFIANT_S, 
						DEVIO_REFERENCE_EXTENSION_CONTROL, &psControlExtension );
	
	if ( usErreur != DEVIO_NOT_FOUND )
	{
		do {
			// on acquitte le Client a l'initiative de la demande de Découverte.
			DevIOFreeControlRequest( psEquipmentPassport, psControlExtension, DEVIO_EQUIPMENT_DISCONNECTION );

			// Comme la fonction précédente à supprimé l'élément courant, il faut recommencer depuis le début
			usErreur = DevIOGetFirstExtension( DEVIO_NO_NAME,
						psEquipmentPassport->psEquipment->sHeader.hHandle,
						DEVIO_UNSIGNIFIANT_S, 
						DEVIO_REFERENCE_EXTENSION_CONTROL, &psControlExtension );

		} while ( usErreur != DEVIO_NOT_FOUND );
		
		// indiquer la Fin d'auto découverte de l'équipement.
		DevIODbSetEquipementStatut( "", psEquipmentPassport->ulNumEquipment, DEVIO_CONTROL_STOP );
	}
	else
	{
		usErreur = DEVIO_OK;
	}
	return usErreur;
}
USHORT DevIOServerEventControl(UCHAR aucName[],USHORT usStatus)
{
USHORT usErreur=DEVIO_OK;
PDEVIO_CONTROL_EXTENSION psControlExtension;
_DEVIO_PASSPORT sPassport;
_DEVIO_ID sIdEquipment;

	usErreur = DevIOGetPassport(aucName,DEVIO_NO_HANDLE,&sPassport);

	if(!usErreur)
	{		
		usErreur = DevIOGetExtension(aucName,
							DEVIO_NO_HANDLE,
							DEVIO_UNSIGNIFIANT_S, 
							DEVIO_REFERENCE_EXTENSION_CONTROL,&psControlExtension);
	  
		if ( usErreur != DEVIO_NOT_FOUND && psControlExtension)
		{
			PTELYO_XML_CONTROL_REQUEST pControlRequest;
			pControlRequest = (PTELYO_XML_CONTROL_REQUEST)psControlExtension->hHandleRequest;
						
			
			DevIOLogMsg("DevIOServerEventControl","%s psControlExtension=%p hHandleRequest=%p",
				aucName,psControlExtension,
				psControlExtension->hHandleRequest);

			//DDM5686
			/*if(sPassport.psEquipment->usChannelNumberInUse != DEVIO_UNSIGNIFIANT)
			{
				USHORT usNumChannel = sPassport.psEquipment->usChannelNumberInUse;

				if(usNumChannel < sDevIODb[DEVIO_CHANNEL].ulNumber)
				{
					strcpy(pControlRequest->achChannelName,
								sDevIODb[DEVIO_CHANNEL].sMem.psChannel[usNumChannel].sHeader.aucName);
					
					pControlRequest->usChannelState = sDevIODb[DEVIO_CHANNEL].sMem.psChannel[usNumChannel].sHeader.usStatus;
				}
				
			}*/


			pControlRequest->usIoctrlResult = usStatus;

			usErreur = psDevIODiscoveryContext->sDll[ (USHORT)psControlExtension->hDiscoveryDll ].hFunctionStop( 
												psControlExtension->hHandleRequest,
												*(sPassport.psEquipment),
												DEVIO_OK);	//on a traité la commande quelque soit le resultat!
			
			DevIOGetIdentity(aucName,DEVIO_NO_HANDLE,&sIdEquipment) ;
			DevIODbSetEquipementStatut("",sIdEquipment.ulObjectNumber,DEVIO_CONTROL_STOP);

			// on libère l'extension CONTROL
			usErreur = DevIOResetExtension(aucName,
											DEVIO_NO_HANDLE,
											DEVIO_UNSIGNIFIANT_S, 
											DEVIO_REFERENCE_EXTENSION_CONTROL,
											psControlExtension);
			if(!usErreur)
			{
				// libérer les données 
				DevIOLogMsg("DevIOServerEventControl","%s MemFree psControlExtension=%p ",
				aucName,psControlExtension);
				MemFree(psControlExtension);
			}
			
		}
		else
		{
			DevIOLogMsg("DevIOServerEventControl","Already done...%s psControlExtension=%p ",
				aucName,psControlExtension);

		}
	}
return(usErreur);
}

USHORT DevIOServerEventPlanning(UCHAR aucName[], PDEVIO_SRV_FILE	psReqEquipmentPlanning)
{
USHORT usErreur=DEVIO_OK;
_DEVIO_ID sIdEquipment;
PDEVIO_PLANNING_EXTENSION psPlanningExtension;

	usErreur = DevIOGetIdentity(DEVIO_NO_NAME,
					psReqEquipmentPlanning->sHeader.sPassport.sId.hObjectHandle,
					&sIdEquipment);

	if(!usErreur)
	{
		
		usErreur = DevIOGetExtension(DEVIO_NO_NAME,
							psReqEquipmentPlanning->hEquipmentHandle,
							DEVIO_UNSIGNIFIANT_S, 
							DEVIO_REFERENCE_EXTENSION_PLANNING,&psPlanningExtension);

		  
		if ( usErreur != DEVIO_NOT_FOUND && psPlanningExtension)
		{
			PTELYO_XML_PLANNING_REQUEST pPlanningRequest;
			pPlanningRequest = (PTELYO_XML_PLANNING_REQUEST)psPlanningExtension->hHandleRequest;
			if(strcmp(psReqEquipmentPlanning->sFile.aucDirFileSource,pPlanningRequest->sFileAttributs.aucDirFileSource) == 0)
			{
				// on traite le bon fichier Planning!
				DevIOLogMsg("DevIOServerEventPlanning","%s psPlanningExtension=%p hHandleRequest=%p",
					sIdEquipment.aucName,psPlanningExtension,
					psPlanningExtension->hHandleRequest);

				usErreur = psDevIODiscoveryContext->sDll[ (USHORT)psPlanningExtension->hDiscoveryDll ].hFunctionStop( 
													psPlanningExtension->hHandleRequest,
													*(psReqEquipmentPlanning->sHeader.sPassport.psEquipment),
													psReqEquipmentPlanning->usState);


				// on libère l'extension PLANNING
				usErreur = DevIOResetExtension(DEVIO_NO_NAME,
												psReqEquipmentPlanning->hEquipmentHandle,
												DEVIO_UNSIGNIFIANT_S, 
												DEVIO_REFERENCE_EXTENSION_PLANNING,
												psPlanningExtension);

				if(!usErreur)
				{
					// libérer les données 
					DevIOLogMsg("DevIOServerEventPlanning","%s MemFree psPlanningExtension=%p ",
					sIdEquipment.aucName,psPlanningExtension);

					MemFree(psPlanningExtension);
				}
			}
			else
			{
				DevIOLogMsg("DevIOServerEventPlanning","Not the good job...%s psPlanningExtension=%p hHandleRequest=%p",
				sIdEquipment.aucName,psPlanningExtension,psPlanningExtension->hHandleRequest);
			}
		}
		else
		{
			// à ce stade, on peut signalerer la fin  de l'autodécouverte, à la DLL à l'initiative de la demande.
			DevIOLogMsg("DevIOServerEventPlanning","Already done...%s psPlanningExtension=%p ",
				sIdEquipment.aucName,psPlanningExtension);

		}
	}

return(usErreur);
}
USHORT DevIOServerEventDnc(UCHAR aucName[], PDEVIO_SRV_FILE	psReqEquipmentDnc)
{
USHORT usErreur=DEVIO_OK;
_DEVIO_ID sIdEquipment;
PDEVIO_DNC_EXTENSION psDncExtension;

	usErreur = DevIOGetIdentity(DEVIO_NO_NAME,
					psReqEquipmentDnc->sHeader.sPassport.sId.hObjectHandle,
					&sIdEquipment);

	if(!usErreur)
	{
		
		usErreur = DevIOGetExtension(DEVIO_NO_NAME,
							psReqEquipmentDnc->hEquipmentHandle,
							DEVIO_UNSIGNIFIANT_S, 
							DEVIO_REFERENCE_EXTENSION_DNC,&psDncExtension);

		  
		if ( usErreur != DEVIO_NOT_FOUND && psDncExtension)
		{
			PTELYO_XML_DNC_REQUEST pDncRequest;
			pDncRequest = (PTELYO_XML_DNC_REQUEST)psDncExtension->hHandleRequest;
			if(strcmp(psReqEquipmentDnc->sFile.aucDirFileSource,pDncRequest->sFileAttributs.aucDirFileSource) == 0)
			{
				// on traite le bon fichier DNC!
				DevIOLogMsg("DevIOServerEventDnc","%s psDncExtension=%p hHandleRequest=%p",
					sIdEquipment.aucName,psDncExtension,
					psDncExtension->hHandleRequest);

				usErreur = psDevIODiscoveryContext->sDll[ (USHORT)psDncExtension->hDiscoveryDll ].hFunctionStop( 
													psDncExtension->hHandleRequest,
													*(psReqEquipmentDnc->sHeader.sPassport.psEquipment),
													psReqEquipmentDnc->usState);


				// on libère l'extension DNC
				usErreur = DevIOResetExtension(DEVIO_NO_NAME,
												psReqEquipmentDnc->hEquipmentHandle,
												DEVIO_UNSIGNIFIANT_S, 
												DEVIO_REFERENCE_EXTENSION_DNC,
												psDncExtension);

				if(!usErreur)
				{
					// libérer les données 
					DevIOLogMsg("DevIOServerEventDnc","%s MemFree psDncExtension=%p ",
					sIdEquipment.aucName,psDncExtension);

					MemFree(psDncExtension);
				}
			}
			else
			{
				DevIOLogMsg("DevIOServerEventDnc","Not the good job...%s psDncExtension=%p hHandleRequest=%p",
				sIdEquipment.aucName,psDncExtension,psDncExtension->hHandleRequest);
			}
		}
		else
		{
			// à ce stade, on peut signalerer la fin  de l'autodécouverte, à la DLL à l'initiative de la demande.
			DevIOLogMsg("DevIOServerEventDnc","Already done...%s psDncExtension=%p ",
				sIdEquipment.aucName,psDncExtension);

		}
	}

return(usErreur);
}
USHORT DevIOServerEventDiscovery(UCHAR aucName[], PDEVIO_SRV_EQUIPMENT_DISCOVERY	psReqEquipmentDiscovery)
{
USHORT usErreur=DEVIO_OK;
_DEVIO_ID sIdEquipment;
PDEVIO_DISCOVERY_EXTENSION psDiscoveryExtension;

	// retour de la demande d'autodécouverte équipement : la requête est transmise sur fin d'auto-découverte
	// normale (tous les objets remontés) ou anormale (remontée partielle ou néante d'objets).

	usErreur = DevIOGetIdentity(DEVIO_NO_NAME,
//ED 16/4/2008	plus simple et homogène	((_PDEVIO_EQUIPMENT)(psReqEquipmentDiscovery)->psEquipement)->sHeader.hHandle,
					psReqEquipmentDiscovery->sHeader.sPassport.sId.hObjectHandle,
					&sIdEquipment);

	if(!usErreur)
	{

		// on vérifie s'il y a au moins une autodécouverte en cours (cas d'un asynchronisme de raccrochage de ligne avec StopDiscovery,
		// alors que l'IE traite l'autodécouverte...
		usErreur = DevIOGetExtension(DEVIO_NO_NAME,
							psReqEquipmentDiscovery->sHeader.sPassport.sId.hObjectHandle,
							DEVIO_UNSIGNIFIANT_S, 
							DEVIO_REFERENCE_EXTENSION_DISCOVERY,&psDiscoveryExtension);
		
		// ED le 28/4/2008: pour permettre un cas possible en simulation...(déconnexion en OPC durant une autodécouverte, avec une IE qui ne traite
		// pas les déconnexion...
		if ( usErreur != DEVIO_NOT_FOUND && psReqEquipmentDiscovery->psDiscoveryExtension == psDiscoveryExtension )
		{
			// à ce stade, on peut signalerer la fin  de l'autodécouverte, à la DLL à l'initiative de la demande.
			DevIOLogMsg("DevIOServerEventDiscovery","%s psDiscoveryExtension=%p hHandleRequest=%p",
				sIdEquipment.aucName,psReqEquipmentDiscovery->psDiscoveryExtension,
				psDiscoveryExtension->hHandleRequest);

			usErreur = psDevIODiscoveryContext->sDll[ (USHORT)psDiscoveryExtension->hDiscoveryDll ].hFunctionStop( 
												psDiscoveryExtension->hHandleRequest,
												*(psReqEquipmentDiscovery->sHeader.sPassport.psEquipment),
 												psReqEquipmentDiscovery->sHeader.sStatus.usEquipment);

			DevIODbSetEquipementStatut("",sIdEquipment.ulObjectNumber,psReqEquipmentDiscovery->sHeader.sStatus.usEquipment);
			DevIODbSetEquipementStatut("",sIdEquipment.ulObjectNumber,DEVIO_DISCOVERY_STOP);


			// on libère l'extension DISCOVERY

			usErreur = DevIOResetExtension(DEVIO_NO_NAME,
		//ED 16/4/2008	plus simple et homogène		psReqEquipmentDiscovery->hEquipmentHandle, 
											psReqEquipmentDiscovery->sHeader.sPassport.sId.hObjectHandle,
											DEVIO_UNSIGNIFIANT_S, 
											DEVIO_REFERENCE_EXTENSION_DISCOVERY,
											psReqEquipmentDiscovery->psDiscoveryExtension);

			if(!usErreur)
			{
				// libérer les données 
				DevIOLogMsg("DevIOServerEventDiscovery","%s MemFree psDiscoveryExtension=%p ",
				sIdEquipment.aucName,psReqEquipmentDiscovery->psDiscoveryExtension);

				MemFree(psReqEquipmentDiscovery->psDiscoveryExtension);
			}
		}
		else
		{
			// à ce stade, on peut signalerer la fin  de l'autodécouverte, à la DLL à l'initiative de la demande.
			DevIOLogMsg("DevIOServerEventDiscovery","Already done...%s psDiscoveryExtension=%p hHandleRequest=%p",
				sIdEquipment.aucName,psReqEquipmentDiscovery->psDiscoveryExtension,((PDEVIO_DISCOVERY_EXTENSION)(psReqEquipmentDiscovery->psDiscoveryExtension))->hHandleRequest);

		}
	}

return(usErreur);
}


USHORT DevIOServerEventDiscoveryRecord(UCHAR aucName[],	PDEVIO_SRV_EQUIPMENT_DISCOVERY_OBJECTS psReqDiscoveryObjects)					
{
USHORT usErreur=DEVIO_OK;
USHORT usCmpObjets;
PBYTE  psDBStruct;
PDEVIO_DISCOVERY_OTHERS_PARAMETERS psOtherParameters; // adresse sur le premier paramètre suplémentaire
USHORT usCmpParameters;
PCHAR  pchValue;
PDEVIO_DISCOVERY_EXTENSION psDiscoveryExtension;

	for(usCmpObjets = 0 ; usCmpObjets < psReqDiscoveryObjects->usNumberOfObjects ; usCmpObjets++)
	{
		// calculer l'adresse ou est stocquée la structure DB décrivant l'entité
		psDBStruct = ((PBYTE)psReqDiscoveryObjects) + 
									psReqDiscoveryObjects->sObject[usCmpObjets].ulOffsetStructDB ;

		psOtherParameters = (PDEVIO_DISCOVERY_OTHERS_PARAMETERS)(((PBYTE)psReqDiscoveryObjects) + 
									psReqDiscoveryObjects->sObject[usCmpObjets].ulOffsetStructParameters) ;

		// première valeur de paramètre derrière dernière structure Paramètre..
		pchValue = (PCHAR)(&(psOtherParameters[psReqDiscoveryObjects->sObject[usCmpObjets].usNumberOfOthersParameters]));

		for(usCmpParameters = 0 ; usCmpParameters < psReqDiscoveryObjects->sObject[usCmpObjets].usNumberOfOthersParameters ; usCmpParameters++)
		{
			// on recale les pointeurs sur les paramètres;
			psOtherParameters[usCmpParameters].pszValue = pchValue ;
			// passer à la valeur suivante qui est derrière
			pchValue += strlen(pchValue) + 1 ; // ne pas oublier '/0'
		}

		// on vérifie s'il y a au moins une autodécouverte en cours (cas d'un asynchronisme de raccrochage de ligne avec StopDiscovery,
		// alors que l'IE traite l'autodécouverte...
		usErreur = DevIOGetExtension(DEVIO_NO_NAME,
							psReqDiscoveryObjects->sDiscovery.sHeader.sPassport.sId.hObjectHandle,
							DEVIO_UNSIGNIFIANT_S, 
							DEVIO_REFERENCE_EXTENSION_DISCOVERY,&psDiscoveryExtension);

		DevIOLogMsg("DevIOServerEventDiscoveryRecord","%s psDiscoveryExtension=%p (?= %p) hHandleRequest=%p",
			psReqDiscoveryObjects->sDiscovery.sHeader.sPassport.sId.aucName,psReqDiscoveryObjects->sDiscovery.psDiscoveryExtension,
			psDiscoveryExtension,
			((PDEVIO_DISCOVERY_EXTENSION)(psReqDiscoveryObjects->sDiscovery.psDiscoveryExtension))->hHandleRequest);


		// ED le 28/4/2008: pour permettre un cas possible en simulation...(déconnexion en OPC durant une autodécouverte, avec une IE qui ne traite
		// pas les déconnexion...
		if((usErreur != DEVIO_NOT_FOUND)&&
			(psReqDiscoveryObjects->sDiscovery.psDiscoveryExtension == psDiscoveryExtension))
		{
			usErreur = psDevIODiscoveryContext->sDll[(USHORT)((PDEVIO_DISCOVERY_EXTENSION)(psReqDiscoveryObjects->sDiscovery.psDiscoveryExtension))->hDiscoveryDll].hFunctionObject(
											((PDEVIO_DISCOVERY_EXTENSION)(psReqDiscoveryObjects->sDiscovery.psDiscoveryExtension))->hHandleRequest,
											aucName,
										   psReqDiscoveryObjects->sObject[usCmpObjets].usStartStop,
										   psReqDiscoveryObjects->sObject[usCmpObjets].usObjectType, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
										   psDBStruct, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
										   psReqDiscoveryObjects->sObject[usCmpObjets].usNumberOfOthersParameters,
										   psOtherParameters, // paramètres suplémentaire associé à l'objet.
										   psReqDiscoveryObjects->sObject[usCmpObjets].usStatus,
										   psReqDiscoveryObjects->sObject[usCmpObjets].ulInfoFlags); // 
		}	
		else
		{
			// à ce stade, on peut signalerer la fin  de l'autodécouverte, à la DLL à l'initiative de la demande.
		DevIOLogMsg("DevIOServerEventDiscoveryRecord","Already done %s psDiscoveryExtension=%p hHandleRequest=%p",
			psReqDiscoveryObjects->sDiscovery.sHeader.sPassport.sId.aucName,psReqDiscoveryObjects->sDiscovery.psDiscoveryExtension,
			((PDEVIO_DISCOVERY_EXTENSION)(psReqDiscoveryObjects->sDiscovery.psDiscoveryExtension))->hHandleRequest);

		}
		
	}
	
return(usErreur);
}

DEVIO_API VOID DevIOApplicationSetEquipementStatut(UCHAR auchName[],_DEVIO_OBJECT_HANDLE hDevIOEquipmentHandle,USHORT usStatus)
{
_DEVIO_ID sId;
USHORT usErreur;
	
	usErreur = DevIOGetIdentity(auchName,hDevIOEquipmentHandle,&sId);

	if(!usErreur)
	{
		DevIODbSetEquipementStatut(auchName,sId.ulObjectNumber,usStatus);
	}
}


// Cette fonction est appelée par les DLL de suppression, lors qu'elle perçoit une demande de suppression.
DEVIO_API USHORT DevIODBStartEntityDelete( PSZ pszLongName, _PDEVIO_ID psDevioID )
{
USHORT			usError = DEVIO_OK;
_DEVIO_PASSPORT	sPassport;

	// traitement d'une demande de suppression, issue d'une DLL identifiée par son Handle 
	DevIOLogMsg( "DevIODBStartEntityDelete", "%s", pszLongName );

	// verif si l'entite existe
	usError = DevIOGetPassport( pszLongName, DEVIO_NO_HANDLE, &sPassport);

	if( !usError )
	{
		switch( sPassport.sId.usObjectType )
		{
		case DEVIO_BOARD:
		case DEVIO_CHANNEL_INTERFACE:
		case DEVIO_CHANNEL_PARAMETERS:
		case DEVIO_CHANNEL:
		case DEVIO_EQUIPMENT_INTERFACE:
			usError = DEVIO_NOT_SUPPORTED;
			break;

		case DEVIO_EQUIPMENT:
		case DEVIO_BLOC:
		case DEVIO_DATA_BOOL:
		case DEVIO_DATA_BYTE:
		case DEVIO_DATA_UCHAR:
		case DEVIO_DATA_CHAR:
		case DEVIO_DATA_USHORT:
		case DEVIO_DATA_SHORT:
		case DEVIO_DATA_UINT:
		case DEVIO_DATA_INT:
		case DEVIO_DATA_ULONG:
		case DEVIO_DATA_LONG:
		case DEVIO_DATA_FLOAT:
		case DEVIO_DATA_DOUBLE:
		case DEVIO_DATA_STRING:
		case DEVIO_DATA_ARRAY:
		case DEVIO_DATA_STRUCTURE:
		case DEVIO_DATA_DAY_TIME:
		case DEVIO_DATA_HISTORICAL:
		case DEVIO_LINK_HISTORICAL:
		case DEVIO_DATA_FILE:
		case DEVIO_DATA_PHYSICAL:
		case DEVIO_DATA_LOGICAL:
		case DEVIO_DATA_ALARM:
		case DEVIO_DATA_COUNTER:
		case DEVIO_DATA_CHRONOMETER:
			// l'equipement ne doit pas etre en cours de comm
			// ce if permet de sauter les variables globales
			if( sPassport.ulNumEquipment != DEVIO_UNSIGNIFIANT )
			{
				if( ( sPassport.psEquipment->usStateConnection == DEVIO_EQUIPMENT_CONNECTION ) ||
					( sPassport.psEquipment->usStateConnection == DEVIO_BUSY ) ||
					( sPassport.psEquipment->usStateConnection == DEVIO_PROCEEDING ) ||
					( sPassport.psEquipment->usStateConnection == DEVIO_CONNECTION ) )
				{
					usError = sPassport.psEquipment->usStateConnection;
				}
			}
			break;

		case DEVIO_TASK:
		case DEVIO_GROUP:
		case DEVIO_SCRIPT:
		case DEVIO_GROUP_CONTEXT:
		case DEVIO_CURVE_XY:
		case DEVIO_CURVE_XYZ:
			usError = DEVIO_NOT_SUPPORTED;
			break;

		default:
			usError = DEVIO_NOT_SUPPORTED;
			break;
		}
	}

	if( !usError )
	{
		usError = DevIoDBSuppress( pszLongName, DEVIO_NO_HANDLE, psDevioID, TRUE );
	}

return( usError );
}
