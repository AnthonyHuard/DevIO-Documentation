/******************************************************************************/
//
// NOM DU FICHIER: Algo.C			
//								
//   COMMENTAIRES:				
//
//   Fichier des fonctions de gestion des algorithmes de DEVIO
//	
//
//   COMPILATION :	
//					
//   LIBRAIRIE   :	
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette -    S.MERIAUX			03/01/2005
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
#include "DevioLangage.h"

_PDEVIO_ALGO	G_psDevioAlgo=NULL;
USHORT			G_usNbAlgo=0;

USHORT DevIOExecuteInfoAlgos(_PDEVIO_PASSPORT	psPassport,
					_PDEVIO_VALUE psValue,_PDEVIO_STATE pusState,
					_PDEVIO_TIME psTime, PBOOL pbChangeAlgo)
{
USHORT	usErreur = DEVIO_OK;
PS_ALGO_EXT_LIST psAlgoExtList;
PVOID pDataExtension;
PFCT_DEVIO_EXEC_DLL pFctExecDll;
S_ALGO_EXEC	sAlgoExec;
PS_ALGO_EXT	psAlgoExt;
USHORT usCmp;

	// S'il y a une extension, il y a peut etre des algorithmes
	// externes à appeler.
	usErreur = DevIOGetExtension( NULL, psPassport->sMem.psHeader->hHandle, 
									DEVIO_UNSIGNIFIANT_S, DEVIO_REFERENCE_EXTENSION_ALGORITHM,
									&pDataExtension );
	if( !usErreur )
	{
		if( G_psDevioAlgo && pDataExtension )
		{
			psAlgoExtList = (PS_ALGO_EXT_LIST)pDataExtension;
			psAlgoExt = psAlgoExtList->psAlgoExt;

			// On execute chaque algorithmes associés à cette information
			for( usCmp=0; usCmp<psAlgoExtList->usAlgoNb; usCmp++ )
			{
				//Adr de la fontion appele dans la dll
				pFctExecDll = (PFCT_DEVIO_EXEC_DLL)GetProcAddress(G_psDevioAlgo[psAlgoExt->usIDAlgo].hIDDll,
															G_psDevioAlgo[psAlgoExt->usIDAlgo].aucFctMain);
				if( pFctExecDll != NULL )
				{
					sAlgoExec.sPassPort = *psPassport;
					sAlgoExec.sValue = *psValue;
					sAlgoExec.usState = *pusState;
					sAlgoExec.sTime = *psTime;
					sAlgoExec.bChange = TRUE;
					sAlgoExec.usAlgoState = DEVIO_OK;
					sAlgoExec.pvParam = psAlgoExt->pvParam;
					psAlgoExt = psAlgoExt->pNext;
					//Appel de la fonction dans la dll
					usErreur = pFctExecDll( &sAlgoExec );
					if(usErreur)
					{
						printf("\n Echec Execution de l'algo : %s", G_psDevioAlgo[psAlgoExtList->psAlgoExt[usCmp].usIDAlgo].aucDllName);
						usErreur = DEVIO_SYSTEM_ERROR;
					}
					else
					{
						// Recopie des champs valeurs, état et horodatage
						*psValue = sAlgoExec.sValue;
						*pusState = sAlgoExec.usState;
						*psTime = sAlgoExec.sTime;
						*pbChangeAlgo = sAlgoExec.bChange;
					}
				}
				else
				{
					printf("\n Echec Execution de l'algo : %s", G_psDevioAlgo[psAlgoExtList->psAlgoExt[usCmp].usIDAlgo].aucDllName);
					usErreur = DEVIO_SYSTEM_ERROR;
				}					
			}
		}
		else
			usErreur = DEVIO_SYSTEM_ERROR;
	}
	else
		usErreur = DEVIO_SYSTEM_ERROR;

return usErreur;
}

/********************* DevIOAddExtension() **********************************/ 
DEVIO_API USHORT DevIOAddExtension(PSZ pszName, _DEVIO_OBJECT_HANDLE hDevIOHandle, 
							       _DEVIO_CLIENT_HANDLE hDevIOClient, 
							       ULONG ulRefExtension, PVOID pDataExtension)

{
	USHORT					usErreur = DEVIO_OK;
	USHORT					usObjectType;
	DEVIO_OBJECT_NUMBER		usObjectNumber;
	BOOL					bTrouve;
	PVOID					pvSart, pvObject;
	_PDEVIO_OBJECT_HEADER	psHeader;
	_PDEVIO_EXTENSION		psExtension, psLastExtension;
	_DEVIO_ID				sDevIOId;
	PS_ALGO_EXT				psAlgoExt, psLastAlgoExt;
	PS_ALGO_EXT_LIST		psAlgoExtList;

	/* Recherche de l'identité de l'objet */
	usErreur = DevIOGetIdentity(pszName,hDevIOHandle,&sDevIOId);
		
	if(!usErreur)
	{
		usObjectType	= sDevIOId.usObjectType;
		pvSart			= sDevIODb[usObjectType].sMem.pVoid;
		usObjectNumber	= sDevIOId.ulObjectNumber;

		/* Récupération de l'objet dans la base de donnée en mémoire */
		usErreur = DevIOGetMemoryObjectInDataBase(pvSart, usObjectType, usObjectNumber, &pvObject);

		if(!usErreur)
		{
			psHeader = (_PDEVIO_OBJECT_HEADER)pvObject;
			psExtension = psHeader->pExtension;

			/* On regarde si l'extension n'est pas déjà définie */
			bTrouve = FALSE;
			while (psExtension && !bTrouve)
			{
				if(  (psExtension->hDevIOClient == hDevIOClient) 
				   &&(psExtension->ulReference == ulRefExtension) )
				{
					/* Référence identique pour le même client */
					bTrouve = TRUE;
				}
				else
				{
					/* On passe au suivant */
					psExtension = (_PDEVIO_EXTENSION)(psExtension->pNext);
				}
			}

			/* Si l'extension n'est pas déjà créée */
			if(!bTrouve)
			{
				/* Il faut la créer */
				psExtension = MemAlloc(sizeof(_DEVIO_EXTENSION));
			}

			if(psExtension)
			{
				if(!bTrouve)
				{				
					/* On renseigne les champs */
					psExtension->hDevIOClient	= hDevIOClient;
					psExtension->ulReference	= ulRefExtension;
					// Les algorithmes sont chainés dans une même extension
					if( psExtension->ulReference == DEVIO_REFERENCE_EXTENSION_ALGORITHM )
					{
						psAlgoExt				= (PS_ALGO_EXT)pDataExtension;
						psAlgoExt->pNext		= NULL;
						psAlgoExtList			= MemAlloc( sizeof(S_ALGO_EXT_LIST) );
						psAlgoExtList->usAlgoNb	= 1;
						psAlgoExtList->psAlgoExt= psAlgoExt;
						psExtension->pData		= (PVOID)psAlgoExtList;
					}
					else
						psExtension->pData		= pDataExtension;
					psExtension->pNext			= NULL;

					/* On l'insère en fin de liste */
					if (psHeader->pExtension)
					{
						/* La liste n'est pas vide, il faut chercher le dernier élément */
						psLastExtension = psHeader->pExtension;
						while (psLastExtension->pNext)
						{
							psLastExtension = psLastExtension->pNext;
						}
						psLastExtension->pNext = psExtension;
					}
					else
					{
						/* La liste est vide */
						psHeader->pExtension = psExtension;
					}
				}
				else
				{
					// On ajoute dans la même extension
					if( psExtension->ulReference == DEVIO_REFERENCE_EXTENSION_ALGORITHM )
					{
						// Récupération de la liste des algo
						psAlgoExtList = (PS_ALGO_EXT_LIST)psExtension->pData;
						// On en rajoute un
						psAlgoExtList->usAlgoNb += 1;
						
						// On rajoute cet algo en fin de liste
						psLastAlgoExt = psAlgoExtList->psAlgoExt;
						while (psLastAlgoExt->pNext)
						{
							psLastAlgoExt = psLastAlgoExt->pNext;
						}
						
						psAlgoExt = (PS_ALGO_EXT)pDataExtension;
						psAlgoExt->pNext = NULL;
						psLastAlgoExt->pNext = psAlgoExt;
					}
				}
			}
			else
			{
				usErreur = DEVIO_SYSTEM_ERROR;
			}
		}
	}

	return (usErreur);
}

/*********************************************************************/
//
//   FONCTION: DevIOInitDefaultAlgo	
//
//   COMMENTAIRES: Initialisation des DLL d'algorithmes externes à DevI/O
//
//   PARAMETRES: Chemin de la base
//				 Init à chaud, froid ou defaut
//				 Type du fichier algorithme.dvo (binaire ou ascii)
//
//   CODE DE RETOUR: Erreurs rencontrées.
//
//*********************************************************************/
HANDLE DevIOLoadLibrary(LPSTR pszFunction, PSZ pszSourceFile);

USHORT DevIOInitDefaultAlgo( PUCHAR pszDataBase, USHORT usTypeInitialisation, BOOL bBinary )
{
USHORT			usErreur = DEVIO_OK;
UCHAR			pszFileName[MAX_PATH+1];
FILE			*pFile;
struct			stat StatFile;
USHORT			usNoFile;
ULONG			ulLenFile;
USHORT			usCmp;
UCHAR			szBuffer[sizeof( _DEVIO_ALGO )+1];
PCHAR			pszToken;
CHAR			pszSeps[]   = " ,\t\n";
CHAR			szAdrDll[MAX_PATH+1];
PFCT_DEVIO_INIT_DLL	pFctInitDll;
S_ALGO_INIT		sAlgoInit;
UCHAR			aucParamFileName[MAX_PATH+1];
UCHAR			aucShrMemName[MAX_PATH+1];

	// Ouverture du fichier algorithme.dvo
	sprintf( pszFileName, "%s\\%s" , pszDataBase, DEVIO_DB_FILE_ALGO );
   	
	if( bBinary )
		pFile = fopen(pszFileName,"rb");
	else
		pFile = fopen(pszFileName,"r");

   	if (pFile != NULL)
   	{
      	usNoFile	= _fileno(pFile);
      	usErreur	= fstat(usNoFile,&StatFile);
      	ulLenFile = StatFile.st_size;
      	if(ulLenFile)
		{
			// Lecture du fichier en binaire
			if( bBinary )
			{
				G_usNbAlgo = (USHORT)(ulLenFile / sizeof( _DEVIO_ALGO ));
				G_psDevioAlgo = MemAlloc( ulLenFile );
				if( G_psDevioAlgo )
				{
					for( usCmp=0; usCmp<G_usNbAlgo; usCmp++ )
					{
						fread( &G_psDevioAlgo[usCmp].aucAlgoName, 1, sizeof( MAX_PATH+1 ), pFile );
						fread( &G_psDevioAlgo[usCmp].aucDllName, 1, sizeof( MAX_PATH+1 ), pFile );
						fread( &G_psDevioAlgo[usCmp].aucFctInit, 1, sizeof( MAX_PATH+1 ), pFile );
						fread( &G_psDevioAlgo[usCmp].aucFctMain, 1, sizeof( MAX_PATH+1 ), pFile );
						fread( &G_psDevioAlgo[usCmp].aucFctEtat, 1, sizeof( MAX_PATH+1 ), pFile );
						fread( &G_psDevioAlgo[usCmp].aucParamFileName, 1, sizeof( MAX_PATH+1 ), pFile );
					}
				}
			}
			// Lecture du fichier en ASCII
			else
			{
				while( fgets( szBuffer, sizeof( _DEVIO_ALGO )+1, pFile) )
				{
					// Si la ligne est lue complètement (soit dernière ligne du fichier soit terminée par LF)
					if(szBuffer[strlen(szBuffer)-1]==0x0A || !fgets(szBuffer,2,pFile))
					{
						if( G_psDevioAlgo == NULL )
							G_psDevioAlgo = MemAlloc( sizeof( _DEVIO_ALGO ) );
						else
							G_psDevioAlgo = MemRealloc( G_psDevioAlgo, (G_usNbAlgo+1)*sizeof( _DEVIO_ALGO ) );

						if( G_psDevioAlgo )
						{
							pszToken = strtok( szBuffer, pszSeps);
							if( pszToken )
							{
								// Nom de l'algo
								strcpy( G_psDevioAlgo[G_usNbAlgo].aucAlgoName, pszToken );

								pszToken = strtok( NULL, pszSeps);
								if( pszToken )
								{
									// Nom de la DLL
									strcpy( G_psDevioAlgo[G_usNbAlgo].aucDllName, pszToken );

									pszToken = strtok (NULL, pszSeps);
									if( pszToken )
									{
										// Nom de la fonction d'init
										strcpy( G_psDevioAlgo[G_usNbAlgo].aucFctInit, pszToken );

										pszToken = strtok (NULL, pszSeps);
										if( pszToken )
										{
											// Nom de la fonction principale de la DLL
											strcpy( G_psDevioAlgo[G_usNbAlgo].aucFctMain, pszToken );

											pszToken = strtok (NULL, pszSeps);
											if( pszToken )
											{
												// Nom de la fonction d'état de l'algo
												strcpy( G_psDevioAlgo[G_usNbAlgo].aucFctEtat, pszToken );
												
												pszToken = strtok (NULL, pszSeps);
												if( pszToken )
												{
													// Nom du fichier de paramétrage
													strcpy( G_psDevioAlgo[G_usNbAlgo].aucParamFileName, pszToken );
													G_usNbAlgo++;
												}
											}
										}
									}
								}
							}
						}					
					}
					else // La ligne est trop longue, on l'ignore 
					{
						if(szBuffer[0]!=0x0A)
							// On passe à la ligne suivante (pour les 2 fichiers )
							while(fgets(szBuffer,MAX_PATH+1,pFile)&&szBuffer[strlen(szBuffer)-1]!=0x0A);
					}
				}			
			}

			// Chargement dynamique des DLL
			if( G_usNbAlgo > 0 && G_psDevioAlgo != NULL )
			{
				for( usCmp=0; usCmp<G_usNbAlgo; usCmp++ )
				{
					SIZE_T algoSize;
					// Chargement en mémoire du fichier de paramètre
					sprintf( aucParamFileName, "%s\\%s", pszDataBase, G_psDevioAlgo[usCmp].aucParamFileName );
					strcpy( aucShrMemName, G_psDevioAlgo[usCmp].aucDllName );

					usErreur = DevIOLoadFile( aucShrMemName, aucParamFileName,
												&(PCHAR)G_psDevioAlgo[usCmp].pvParamFile, 
												&algoSize);
					G_psDevioAlgo[usCmp].ulSize = (ULONG)algoSize;
					if( !usErreur )
					{
						sprintf(szAdrDll, "%s", G_psDevioAlgo[usCmp].aucDllName );

						//Chargement de la dll
						G_psDevioAlgo[usCmp].hIDDll = DevIOLoadLibrary("DevIOInitDefaultAlgo", szAdrDll);
						if( G_psDevioAlgo[usCmp].hIDDll != NULL )
						{
							//Adr de la fontion appele dans la dll
							pFctInitDll = (PFCT_DEVIO_INIT_DLL)GetProcAddress(G_psDevioAlgo[usCmp].hIDDll, 
																		G_psDevioAlgo[usCmp].aucFctInit);
							if( pFctInitDll != NULL )
							{					
								// Appel de la fonction d'init dans la dll
								// En argument : l'indice de l'algo, son nom,
								//				 le nom de son fichier de paramétrage
								//				 et le type de démarrage
								sAlgoInit.usIDDll = usCmp;
								strcpy( sAlgoInit.aucDllName, G_psDevioAlgo[usCmp].aucDllName );
								sAlgoInit.usTypeInitialisation = usTypeInitialisation;
								sAlgoInit.pFctDevioInitAlgo = DevioInitAlgoData;
								sAlgoInit.pvParam = G_psDevioAlgo[usCmp].pvParamFile;
								sAlgoInit.ulParamSize = G_psDevioAlgo[usCmp].ulSize;

								usErreur = pFctInitDll( &sAlgoInit );
								if(usErreur)
								{
									printf("\n Echec Initialisation de l'algo : %s", G_psDevioAlgo[usCmp].aucDllName );							
								}
							}
							else
							{
								printf("\n Echec Initialisation de l'algo : %s", G_psDevioAlgo[usCmp].aucDllName );
							}					
						}
						else
						{
							printf("\n Erreur de chargement de la dll %s", szAdrDll );
							usErreur = DEVIO_ERROR_LOAD;
						}
					}
					else
					{
						printf("\n Erreur de chargement du fichier de parametres %s", aucParamFileName );
						usErreur = DEVIO_ERROR_LOAD;
					}
				}
			}
		}
      	else
			// fichier vide ?
			usErreur = DEVIO_ERROR_LOAD;

		fclose(pFile);
	}
    else
		// pas de fichier.....
		usErreur = DEVIO_ERROR_LOAD;

return usErreur;
}

/*********************************************************************/
//
//   FONCTION: DevIOGetEtatAlgo	
//
//   COMMENTAIRES: Récupère l'état d'un algo
//
//   PARAMETRES: Nom de l'algo, handle de l'info, et adresse du résultat
//
//   CODE DE RETOUR: Erreurs rencontrées.
//
//*********************************************************************/
USHORT DEVIO_API DevIOGetEtatAlgo( PSZ pszAlgoName, 
								  _DEVIO_OBJECT_HANDLE hDevioHandle, 
								  PVALEUR pValeur )
{
USHORT					usErreur = DEVIO_NOT_FOUND;
USHORT					usCmp;
PFCT_DEVIO_STATE_DLL	pFctStateDll;

	if( G_psDevioAlgo )
	{
		for( usCmp=0; usCmp<G_usNbAlgo; usCmp++ )
		{
			// Recherche de l'algorithme
			if( _stricmp( G_psDevioAlgo[usCmp].aucAlgoName, pszAlgoName ) == 0 )
			{
				//Adr de la fontion appele dans la dll
				pFctStateDll = (PFCT_DEVIO_STATE_DLL)GetProcAddress(G_psDevioAlgo[usCmp].hIDDll,
																	G_psDevioAlgo[usCmp].aucFctEtat);
				if( pFctStateDll != NULL )
				{
					//Appel de la fonction dans la dll
					pValeur->d = (DOUBLE)pFctStateDll( hDevioHandle );
					usErreur = DEVIO_OK;
					break;
				}
			}
		}
	}

return usErreur;
}