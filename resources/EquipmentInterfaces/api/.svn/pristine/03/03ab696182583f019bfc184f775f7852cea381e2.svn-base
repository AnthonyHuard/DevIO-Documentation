/******************************************************************************/
//
// NOM DU FICHIER: InterfaceEquipement.c
//								
//   COMMENTAIRES:				
//
//   Fichier des fonctions d'échanges avec les interfaces équipements (protocole,
//			interface pour cartes...)	
//	
//
//   COMPILATION :	
//					
//   LIBRAIRIE   :	
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette -    E.DECKE			27/11/2001
//	Produit déposé APP
//
/******************************************************************************/
#define _DEVIO_API_

#define INCL_BASE

#include <windows.h>	       // déclarations OS2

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

extern DEVIO_API BOOL DevioSearchInRegistryPathDevIO (PSZ pszPath, PSZ pszCle,PSZ pszValue);
extern USHORT DevioGetTaskList (PS_TASK_LIST tlist);
extern VOID DevioProcExtKill (PSZ pszProcExt, USHORT usTaskCount, PS_TASK_LIST psTaskList);

USHORT DevIOIndexRequest(PDEVIO_SRV_HEADER psRequest, USHORT usRid, LPCSTR pchName);

VOID DevIOSetSrvEquipment(PDEVIO_SRV_EQUIPMENT psSrvEquipment, _PDEVIO_EQUIPMENT psEquipment, PSZ pszCallAddress, BOOL bCallback);

/******************************************************************************/
//									     
//   FONCTION: DevIOQuInterfaceEqActivityAll		
//
//   COMMENTAIRES: Initialisation des nombres maximum de services empilables, intrenes serveur
//				   pour l'ensemble des interafces Equipements.
//					Ce nombre est précisé par aguments déclarés par la
//					fonction DevIOArguments() de DevIOInit.c						
//									     
//   PARAMETRES:						
//									     
//	 usNbMaxServices	: nombre de services empilables, hors demandes application
//
//   CODE DE RETOUR:					
//									    
//									     
/******************************************************************************/

VOID DevIOQuInterfaceEqActivityAll(USHORT usNbMaxServices)
{
DEVIO_OBJECT_NUMBER usCmp ;

	// pour toutes les interfaces équipements, on mémorise le
	// nombre de services empilables avant acquittement.
	for(usCmp = 0 ; usCmp < sDevIODb[DEVIO_EQUIPMENT_INTERFACE].ulNumber ; usCmp++)
	{
		sDevIODb[DEVIO_EQUIPMENT_INTERFACE].sMem.psEquipmentInterface[usCmp].usNbMaxServices
														= usNbMaxServices;
	}
}

/******************************************************************************/
//									     
//   FONCTION: DevIOEqInterfaceInitialisation		
//
/******************************************************************************/
//									     
//   FONCTION: DevIOQuInterfaceEqActivityAll		
//
//   COMMENTAIRES: Initialisation des nombres maximum de services empilables internes serveur
//				   pour l'ensemble des interafces Equipements.
//					Les noms d'interface et nombre sont précisés par aguments déclarés par la
//					fonction DevIOArguments() de DevIOInit.c						
//									     
//   PARAMETRES:						
//									     
//	 pszNomInterfaceEq	: nom de l'interface au sens de la coniguration
//	 usNbMaxServices	: nombre de services empilables, hors demandes application
//
//   CODE DE RETOUR:					
//									     
/******************************************************************************/

VOID DevIOQuInterfaceEqActivity(UCHAR pszNomInterfaceEq[],USHORT usNbMaxServices)
{
DEVIO_OBJECT_NUMBER usCmp;

	// pour l'interface équipement spécifiées, on mémorise le
	// nombre de services empilables avant acquittement.

	for(usCmp = 0 ; usCmp < sDevIODb[DEVIO_EQUIPMENT_INTERFACE].ulNumber ; usCmp++)
	{
		if(_stricmp(pszNomInterfaceEq,
		sDevIODb[DEVIO_EQUIPMENT_INTERFACE].sMem.psEquipmentInterface[usCmp].sHeader.aucName)==0)
		{
			sDevIODb[DEVIO_EQUIPMENT_INTERFACE].sMem.psEquipmentInterface[usCmp].usNbMaxServices 
												= usNbMaxServices;
			// sortie de la recherche
			break;
		}
	}
}

PDEVIO_SRV_INIT_INTERFACE_EQ DevIOAllocReqInitInterfaceEq(DEVIO_OBJECT_NUMBER usCmpIE, BOOL bWithEquipments, PULONG pulTailleRequete)
{
	PDEVIO_SRV_INIT_INTERFACE_EQ psReqInitInterfEq = 0;
	if (bWithEquipments)
	{
		DEVIO_OBJECT_NUMBER usCmpEq, usNbEquipments = 0;
		for (usCmpEq = 0; usCmpEq < sDevIODb[DEVIO_EQUIPMENT].ulNumber; ++usCmpEq)
		{
			_PDEVIO_EQUIPMENT psEquipment = &sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usCmpEq];
			if (psEquipment->ulEquipmentInterfaceNumber == usCmpIE)
				usNbEquipments += 1;
		}
		*pulTailleRequete = sizeof(DEVIO_SRV_INIT_INTERFACE_EQ) + (usNbEquipments - 1) * sizeof(DEVIO_SRV_EQUIPMENT);
		psReqInitInterfEq = (PDEVIO_SRV_INIT_INTERFACE_EQ)MemAlloc(*pulTailleRequete);
		memset(psReqInitInterfEq, 0, *pulTailleRequete);
		for (usCmpEq = 0; usCmpEq < sDevIODb[DEVIO_EQUIPMENT].ulNumber; ++usCmpEq)
		{
			_PDEVIO_EQUIPMENT psEquipment = &sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usCmpEq];
			if (psEquipment->ulEquipmentInterfaceNumber == usCmpIE)
			{
				memcpy(&psReqInitInterfEq->sEquipment[psReqInitInterfEq->usNumberOfEquipment].aucCallAddress, &psEquipment->aucCallAddress, sizeof(psEquipment->aucCallAddress));
				memcpy(&psReqInitInterfEq->sEquipment[psReqInitInterfEq->usNumberOfEquipment].ausChannelNumber, &psEquipment->ausChannelNumber, sizeof(psEquipment->ausChannelNumber));
				memcpy(&psReqInitInterfEq->sEquipment[psReqInitInterfEq->usNumberOfEquipment].ausChannelParametersNumber, &psEquipment->ausChannelParametersNumber, sizeof(psEquipment->ausChannelParametersNumber));

				DevIOSetSrvEquipment(&psReqInitInterfEq->sEquipment[psReqInitInterfEq->usNumberOfEquipment++], psEquipment, psEquipment->aucCallAddress[0], FALSE);
			}
		}
	}
	else
	{
		*pulTailleRequete = sizeof(DEVIO_SRV_INIT_INTERFACE_EQ);
		psReqInitInterfEq = (PDEVIO_SRV_INIT_INTERFACE_EQ)MemAlloc(*pulTailleRequete);
		memset(psReqInitInterfEq, 0, *pulTailleRequete);
	}

	return psReqInitInterfEq;
}

/******************************************************************************/
//									     
//   FONCTION: DevIOEqInterfaceInitialisation		
//
//   COMMENTAIRES: Initialisation des interfaces équipements :
//									     
//   PARAMETRES:						
//									     
//   CODE DE RETOUR:					
//									    
//									     
/******************************************************************************/
USHORT	 DevIOEqInterfaceInitialisation(DEVIO_OBJECT_NUMBER usNumInterface)
{
USHORT	  usErreur = DEVIO_OK;
DEVIO_OBJECT_NUMBER usCmp,usCmpEq;
PDEVIO_SRV_INIT_INTERFACE_EQ psReqInitInterfEq = 0;	// requête d'initialisation des protocoles
BOOL	bSucces ;
ULONG ulStartTime;
_PDEVIO_EQUIPMENT_INTERFACE psEquipmentInterface;
UCHAR aucArguments[DEVIO_LEN_PARAMETERS*2+MAX_PATH];
_PDEVIO_BOARD psBoard;
UCHAR pszRepFile[MAX_PATH+1];
BOOL bUsed;
_PDEVIO_EQUIPMENT psEquipment;
DEVIO_OBJECT_NUMBER usIndiceStartInterface, usIndiceStopInterface;
UCHAR  achApiricName[LENMNEMO+1];
BOOL bDebugVisual;
_DEVIO_OBJECT_HANDLE hHandleIE;

	switch (usNumInterface)
	{
	case ID_NULL_ENTITY:
		// IE NULL non concernee
		return DEVIO_BAD_PARAMETERS;
		break;
	case DEVIO_UNSIGNIFIANT:
		// on démarre toute les interfaces équipements
		usIndiceStartInterface = 1 ;
		usIndiceStopInterface = sDevIODb[DEVIO_EQUIPMENT_INTERFACE].ulNumber;
		break;
	default:
		// démarre 1 IE
		usIndiceStartInterface = usNumInterface ;
		usIndiceStopInterface = usIndiceStartInterface + 1 ;
		if (usIndiceStopInterface > sDevIODb[DEVIO_EQUIPMENT_INTERFACE].ulNumber)
			return DEVIO_BAD_PARAMETERS;
		break;
	}

	// pour l'interface équipement spécifiées, on mémorise le
	// nombre de services empilables avant acquittement.

	//!!!!  on ne démarre pa m'interface NULLE => on commence à 1
	for(usCmp = usIndiceStartInterface ; usCmp < usIndiceStopInterface ; usCmp++)
	{
		// on vérifie si l'interface doit être chargée : depuis le ED 8/10/2007, possibilité de charger tout même
		// si non utilisé (car par suite auto configuration..
		// CT 04/06/08: attention incompatibilite avec la suppression dans DevIOStudio en compilation partielle
		bUsed = FALSE;
		hHandleIE = sDevIODb[DEVIO_EQUIPMENT_INTERFACE].sMem.psEquipmentInterface[usCmp].sHeader.hHandle;
		DevIOLogMsg ("DevIOEqInterfaceInitialisation", "IE (handle %lu): %s",
					hHandleIE,
					sDevIODb[DEVIO_EQUIPMENT_INTERFACE].sMem.psEquipmentInterface[usCmp].sHeader.aucName);
		if (strlen(psDevIODico[hHandleIE].aucName))
		{
			if(!sDevIOInitialisation.bLoadAll)
			{
				// on vérifie si cette interface est utilisée par un équipement au moins
				//bUsed = FALSE ;

					for(usCmpEq = 0 ; usCmpEq < sDevIODb[DEVIO_EQUIPMENT].ulNumber ; usCmpEq++)
				{
					// pour chaque équipement
					psEquipment = &(sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usCmpEq]);
						if(psEquipment->ulEquipmentInterfaceNumber  == usCmp)
					{
					psEquipment->sHeader.sTime.ulTimeT;

						// le canal est utilisé
						bUsed = TRUE;
						break; // on sort de la recherche
					}
				}
			}
			else
			{
				bUsed = TRUE;
			}
		}

		if(bUsed)
		{
			psEquipmentInterface = 
				&(sDevIODb[DEVIO_EQUIPMENT_INTERFACE].sMem.psEquipmentInterface[usCmp]);

			psBoard = &(sDevIODb[DEVIO_BOARD].sMem.psBoard[ psEquipmentInterface->usBoardNumber ]);

			DevIOLogMsg ("DevIOEqInterfaceInitialisation", "IE start: %s ...",
						psDevIODico[psEquipmentInterface->sHeader.hHandle].aucName);
	
			//ED30112005 : pour permettre un même nom sur une même machine (multiserveur)
			sprintf(achApiricName,"%s%s",pszDevIONameServeur,psEquipmentInterface->sHeader.aucName);

			// création des araguments de lancement
			sprintf(aucArguments,"-SERVER %s -NAME %s -HANDLE %lu -NUMBER %u %s",
				pszDevIONameServeur,
				achApiricName,
				//ED30112005 : pour permettre un même nom sur une même machine (multiserveur)
				//	psEquipmentInterface->sHeader.aucName,
				psEquipmentInterface->sHeader.hHandle,
				usCmp,
				psEquipmentInterface->aucArguments);

			// On attend le retour d'initialisation : on est en cours d'init
			DevIODbSetInterfaceEqStatut("", usCmp,DEVIO_WAIT_INIT);				
			
			if(strlen(sDevIOInitialisation.pszRepBin))
			{
				// le chemin n'est pas vide
				sprintf(pszRepFile,"%s\\%s",sDevIOInitialisation.pszRepBin,
											psEquipmentInterface->aucDirFile);
			}
			else
			{
				// faire confiance au PATH
				sprintf(pszRepFile,"%s",psEquipmentInterface->aucDirFile);
			}

			//ED le 13/9/2006
			if(strstr(psEquipmentInterface->aucArguments,"-VISUAL") )
			{
				bSucces = bDebugVisual = TRUE ;
				// l'interface sera lancé sous le projet VISUAL STUDIO de Microsoft
			}
			else
			{
				bDebugVisual = FALSE ;
				// on charge l'interface en mémoire
				bSucces = DevIOLoadProcess(pszRepFile,aucArguments,
									psEquipmentInterface->bScreen && sDevIOInitialisation.achOpcService[0] == '\0',
									&(psEquipmentInterface->hWntHandle));

			}

			if(bSucces)
			{
				ulStartTime = GetTickCount();

				do{
					// on ouvre la bôite à lettres d'échanges
					//ED30112005 : pour permettre un même nom sur une même machine (multiserveur)
//					usErreur = MbxOpen(psEquipmentInterface->sHeader.aucName);
					usErreur = MbxOpen(achApiricName);
				}while(usErreur && (((GetTickCount()-ulStartTime)< DEVIO_MAX_TIME_START_PROCESSUS ) || bDebugVisual) );

				if(!usErreur)
					{
					PCHAR pt;
					BOOL bWithEquipments = (pt = strstr(psEquipmentInterface->aucArguments, "-EQS")) != 0 && (pt[4] == ' ' || pt[4] == '\0');
					ULONG ulTailleRequete = 0;
					psReqInitInterfEq = DevIOAllocReqInitInterfaceEq(usCmp, bWithEquipments, &ulTailleRequete);

					//  Le protocole est lancé. on lui envoie le message d'initialisation
					// récupéréer le passport de l'interface
					DevIOGetPassport("",psEquipmentInterface->sHeader.hHandle,
									&(psReqInitInterfEq->sHeader.sPassport)) ;
					// Statut non significatifs par défaut.
					DevIOUnsignifiant(&(psReqInitInterfEq->sHeader.sStatus),NULL,NULL);

					psReqInitInterfEq->cRedundancy = sDevIOInitialisation.cRedundancy;
					psReqInitInterfEq->sRedundancy = sDevIOInitialisation.sRedundancy;
					strcpy( psReqInitInterfEq->achRDHostName, sDevIOInitialisation.achRDHostName );
					strcpy( psReqInitInterfEq->achComputerName, sDevIOInitialisation.achComputerName );

					// par défaut
					psReqInitInterfEq->sHeader.usClientRid = 0 ;
					strcpy(psReqInitInterfEq->sHeader.aucChannelAddress,"");
					strcpy(psReqInitInterfEq->sHeader.aucChannelInterface,"");
					psReqInitInterfEq->sHeader.usAcces = DEVIO_ASYNCHRONE ;

					// base en cours d'utilisation.
					strcpy(psReqInitInterfEq->pszDataBase,sDevIOInitialisation.pszDataBase);
					
					psReqInitInterfEq->sBoard = *psBoard ;
					// inforations sur l'interface
					psReqInitInterfEq->sEquipmentInterface = *psEquipmentInterface ;
					if (sDevIOInitialisation.achOpcService[0] != '\0')
						psReqInitInterfEq->sEquipmentInterface.bScreen = FALSE;
					
					psReqInitInterfEq->usInterfaceNumber = usCmp ;
					psReqInitInterfEq->sEquipmentInterface.sHeader.usStatus = DEVIO_WAIT_INIT ;

					DevIOIndexRequest(&psReqInitInterfEq->sHeader, DEVIO_RID_INIT_INTERFACE_EQUIPMENT, achApiricName);

					usErreur = MbxSendL(
								//ED30112005 : pour permettre un même nom sur une même machine (multiserveur)
								//psEquipmentInterface->sHeader.aucName,
								achApiricName,
								DEVIO_RID_INIT_INTERFACE_EQUIPMENT,
								psReqInitInterfEq, ulTailleRequete,
								DEVIO_PRIORITY_HIGHT);

					MemFree(psReqInitInterfEq);

					DevIOLogMsg("DevIOEqInterfaceInitialisation","MbxSendL DEVIO_RID_INIT_INTERFACE_EQUIPMENT for %s return usErreur = %d",achApiricName,usErreur);
					}

				if(usErreur)
				{
					DevIOLogMsg("DevIOEqInterfaceInitialisation","MbxOpen  for %s return usErreur = %d",achApiricName,usErreur);
					// on n'a pas pu trouver l'interface 
					DevIODbSetInterfaceEqStatut("", usCmp,DEVIO_NOT_FOUND);
				}
			}
			else
			{
				DevIOLogMsg("DevIOEqInterfaceInitialisation","ERROR LOAD  for %s ",achApiricName);
				// on n'a pas pu charger cette interface
				DevIODbSetInterfaceEqStatut("", usCmp,DEVIO_ERROR_LOAD);
				
			}
		}
	}

	return usErreur;
}


/******************************************************************************/
//									     
//   FONCTION: DevIOEqInterfaceArrêt		
//
//   COMMENTAIRES: Arrêt des interfaces équipements :
//									     
//   PARAMETRES:						
//									     
//   CODE DE RETOUR:					
//									    
//									     
/******************************************************************************/
USHORT	 DevIOEqInterfaceStop (DEVIO_OBJECT_NUMBER usNumInterface)
{
USHORT	  usErreur = DEVIO_OK;
DEVIO_OBJECT_NUMBER usCmp,usCmpEq;
PDEVIO_SRV_INIT_INTERFACE_EQ psReqInitInterfEq ;	// requête d'initialisation des protocoles
ULONG ulStartTime;
_PDEVIO_EQUIPMENT_INTERFACE psEquipmentInterface;
_PDEVIO_BOARD psBoard;
UCHAR pszRepFile[MAX_PATH+1];
BOOL bUsed;
_PDEVIO_EQUIPMENT psEquipment;
UCHAR  achApiricName[LENMNEMO+1];
BOOL bDebugVisual;
DEVIO_OBJECT_NUMBER usIndiceStartInterface, usIndiceStopInterface;
_DEVIO_OBJECT_HANDLE hHandleIE;

CHAR	achProcess[MAX_PATH + 1];
CHAR	achProcExt[MAX_PATH + 1];
CHAR	achRegPath[MAX_PATH + 1];
USHORT	usTaskCount = 0;
S_TASK_LIST sTaskList[PROC_MAX]; // contient toutes les tâches

	switch (usNumInterface)
	{
	case ID_NULL_ENTITY:
		// IE NULL non concernee
		return DEVIO_BAD_PARAMETERS;
	case DEVIO_UNSIGNIFIANT:
		// on arrete toute les interfaces équipements
		usIndiceStartInterface = 1 ;
		usIndiceStopInterface = sDevIODb[DEVIO_EQUIPMENT_INTERFACE].ulNumber;
		break;
	default:
		// arrete 1 IE
		usIndiceStartInterface = usNumInterface ;
		usIndiceStopInterface = usIndiceStartInterface + 1 ;
		if (usIndiceStopInterface > sDevIODb[DEVIO_EQUIPMENT_INTERFACE].ulNumber)
			return DEVIO_BAD_PARAMETERS;
		break;
	}

	// pour l'interface équipement spécifiées, on mémorise le
	// nombre de services empilables avant acquittement.

	//!!!!  on ne démarre pas l'interface NULLE => on commence à 1
	for(usCmp = usIndiceStartInterface ; usCmp < usIndiceStopInterface ; usCmp++)
	{
		// on vérifie si cette interface est utilisée par un équipement au moins
		bUsed = FALSE ;
		// CT 04/06/08: attention incompatibilite avec la suppression dans DevIOStudio en compilation partielle
		hHandleIE = sDevIODb[DEVIO_EQUIPMENT_INTERFACE].sMem.psEquipmentInterface[usCmp].sHeader.hHandle;
		DevIOLogMsg ("DevIOEqInterfaceStop", "IE (handle %lu): %s",
					hHandleIE,
					sDevIODb[DEVIO_EQUIPMENT_INTERFACE].sMem.psEquipmentInterface[usCmp].sHeader.aucName);
		if (psDevIODico[hHandleIE].aucName[0] != '\0')
		{
				for (usCmpEq = 0; usCmpEq < sDevIODb[DEVIO_EQUIPMENT].ulNumber ; usCmpEq++)
			{
				// pour chaque équipement
				psEquipment = &(sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usCmpEq]);
					if(psEquipment->ulEquipmentInterfaceNumber == usCmp)
				{
					// le canal est utilisé
					bUsed = TRUE;
					break; // on sort de la recherche
				}
			}

			if (bUsed == FALSE && sDevIODb[DEVIO_EQUIPMENT_INTERFACE].sMem.psEquipmentInterface[usCmp].sHeader.usStatus != DEVIO_TASK_STOP
				 && sDevIODb[DEVIO_EQUIPMENT_INTERFACE].sMem.psEquipmentInterface[usCmp].sHeader.usStatus != DEVIO_ERROR_LOAD)
			{
				PCHAR pt;
				BOOL bWithEquipments;
				ULONG ulTailleRequete = 0;

				psEquipmentInterface = 
					&(sDevIODb[DEVIO_EQUIPMENT_INTERFACE].sMem.psEquipmentInterface[usCmp]);

				bWithEquipments = (pt = strstr(psEquipmentInterface->aucArguments, "-EQS")) != 0 && (pt[4] == ' ' || pt[4] == '\0');
				psReqInitInterfEq = DevIOAllocReqInitInterfaceEq(usCmp, bWithEquipments, &ulTailleRequete);

				psBoard = &(sDevIODb[DEVIO_BOARD].sMem.psBoard[ psEquipmentInterface->usBoardNumber ]);
				
				DevIOLogMsg ("DevIOEqInterfaceStop", "IE stop: %s ...",
							psDevIODico[psEquipmentInterface->sHeader.hHandle].aucName);
				
				sprintf(pszRepFile,"%s\\%s",sDevIOInitialisation.pszRepBin,
												psEquipmentInterface->aucDirFile);

				ulStartTime = GetTickCount();

				//  Le protocole est lancé. on lui envoie le message d'Arrêt
				// récupéréer le passport de l'interface
				DevIOGetPassport("",psEquipmentInterface->sHeader.hHandle,
								&(psReqInitInterfEq->sHeader.sPassport)) ;
				// Statut non significatifs par défaut.
				DevIOUnsignifiant(&(psReqInitInterfEq->sHeader.sStatus),NULL,NULL);

				psReqInitInterfEq->cRedundancy = sDevIOInitialisation.cRedundancy;
				psReqInitInterfEq->sRedundancy = sDevIOInitialisation.sRedundancy;
				strcpy( psReqInitInterfEq->achRDHostName, sDevIOInitialisation.achRDHostName );
				strcpy( psReqInitInterfEq->achComputerName, sDevIOInitialisation.achComputerName );

				// par défaut
				psReqInitInterfEq->sHeader.usClientRid = 0 ;
				strcpy(psReqInitInterfEq->sHeader.aucChannelAddress,"");
				strcpy(psReqInitInterfEq->sHeader.aucChannelInterface,"");
				psReqInitInterfEq->sHeader.usAcces = DEVIO_ASYNCHRONE ;

				// base en cours 
				strcpy(psReqInitInterfEq->pszDataBase,sDevIOInitialisation.pszDataBase);
				
				psReqInitInterfEq->sBoard = *psBoard ;
				// inforations sur l'interface
				psReqInitInterfEq->sEquipmentInterface = *psEquipmentInterface ;
				
				psReqInitInterfEq->usInterfaceNumber = usCmp ;
				psReqInitInterfEq->sEquipmentInterface.sHeader.usStatus = DEVIO_BUSY ;

				//ED30112005 : pour permettre un même nom sur une même machine (multiserveur)
				sprintf(achApiricName,"%s%s",pszDevIONameServeur,psEquipmentInterface->sHeader.aucName);

				DevIOIndexRequest(&psReqInitInterfEq->sHeader, DEVIO_RID_STOP, achApiricName);

				usErreur = MbxSendL(
							//ED30112005 : pour permettre un même nom sur une même machine (multiserveur)	
							achApiricName,
							//psEquipmentInterface->sHeader.aucName,
							DEVIO_RID_STOP,
							psReqInitInterfEq, ulTailleRequete,
							DEVIO_PRIORITY_HIGHT);

				//ED le 13/9/2006
				if((pt = strstr(psEquipmentInterface->aucArguments,"-VISUAL")) != 0 && (pt[7] == ' ' || pt[7] == '\0'))
				{
					bDebugVisual = TRUE ;
					// l'interface sera lancé sous le projet VISUAL STUDIO de Microsoft
				}
				else
				{
					bDebugVisual = FALSE ;
				}

				// on se place en attente de modification du statut de l'interface, déclenchée par
				// la réception de l'acquittement (cf thread dans evenement.c)
				// on laisse le temps d'une minute au maximum avant de tuer l'interface par la fonction
				// appelante.
				while (!bDebugVisual &&
					psEquipmentInterface->sHeader.usStatus != DEVIO_WAIT_INIT && psEquipmentInterface->sHeader.usStatus != DEVIO_TASK_STOP &&
					GetTickCount() - ulStartTime < 20000)
							Sleep(100);
								
					
				// On attend le retour d'initialisation : on est en cours d'init dans tout les cas...
				DevIODbSetInterfaceEqStatut("", usCmp,DEVIO_OK);				

				// tuer tous les process externes utilises par l'IE, mentionnes dans la registry
				if (strlen(psEquipmentInterface->aucDirFile) > strlen(DEVIO_FILE_INTERFACE_EXT))
				{
					memset (achProcess, 0, MAX_PATH + 1);
					strncpy (achProcess, psEquipmentInterface->aucDirFile, strlen(psEquipmentInterface->aucDirFile) - strlen(".exe"));

					sprintf (achRegPath, "SOFTWARE\\TECHNILOG\\DevIOOptions\\%s", achProcess);
					if (DevioSearchInRegistryPathDevIO (achRegPath, "PROCEXT", achProcExt))
					{
						if (strlen (achProcExt))
						{
							// recup de la liste des taches
							if (!usTaskCount)
							{
								usTaskCount = DevioGetTaskList (sTaskList);
							}

							if (usTaskCount)
							{
								DevioProcExtKill (achProcExt, usTaskCount, sTaskList);
							}
						}
					}
				}

				MemFree(psReqInitInterfEq);
			}
		}	
	}

	return usErreur;
}


USHORT	DevIOServerEventEndInitialisationInterfaceEquipment(CHAR auchName[],
						PDEVIO_SRV_INIT_INTERFACE_EQ psReqInitInterfEq)
{
USHORT usErreur = DEVIO_OK;
DEVIO_OBJECT_NUMBER usCmp;

	DevIODbSetInterfaceEqStatut(auchName,psReqInitInterfEq->usInterfaceNumber,
			  psReqInitInterfEq->sHeader.sStatus.usEquipmentInterface);	

	// on a reçue une réponse de plus..
	sDevIOInitialisation.usNumberAckInterfaceEquipment += 1 ;
	
	// on teste si c'est la fin d'initialisation de la base et si pour le protocole donné
	// DevIOEventEndInit();

	for (usCmp = 0; usCmp < sDevIODb[DEVIO_EQUIPMENT].ulNumber ; ++usCmp)
	{
		CHAR pszObjectName[DEVIO_LEN_OBJECT_LONG_NAME+1];
		_DEVIO_VALUE sValue;
		_DEVIO_PASSPORT sPassport;
		_PDEVIO_EQUIPMENT pEq = &sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usCmp];

		if (pEq->ulEquipmentInterfaceNumber != psReqInitInterfEq->usInterfaceNumber)
			continue;

		sprintf( pszObjectName, "%s%c%s", pEq->sHeader.aucName, DEVIO_LONG_NAME_SEPARATION_CHAR, DEVIO_CNX_COMMAND );
		
		usErreur = DevIOGetPassport(pszObjectName, DEVIO_NO_HANDLE, &sPassport);

		if (usErreur == DEVIO_OK && sPassport.sMem.psData != 0 && sPassport.sMem.psData->sPhysicalValue.b != FALSE)
		{
			sValue.b = TRUE;
			if( DevIOWrite2( pszObjectName, DEVIO_NO_HANDLE, DEVIO_MEMORY, &sValue, NULL, NULL, NULL, NULL ))
				DevIOLogMsg( "DevIOServerEventEndInitialisationInterfaceEquipment", "Error write data to connect equipment");
		}
	}


	return usErreur;
}






USHORT	DevIOServerEventStopInterfaceEquipment(CHAR auchName[],
						PDEVIO_SRV_INIT_INTERFACE_EQ psReqInitInterfEq)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED ;

	// l'interface est arrété : on se place en attente d'une nouvelle initialisatin
	DevIODbSetInterfaceEqStatut(auchName,psReqInitInterfEq->usInterfaceNumber,
									DEVIO_WAIT_INIT);	

return(usErreur);
}



