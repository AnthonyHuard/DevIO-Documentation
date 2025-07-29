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

#include <windows.h>	       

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

USHORT DevIOIndexRequest(PDEVIO_SRV_HEADER psRequest, USHORT usRid, LPCSTR pchName);

/*********************************************************************/
//
//   FONCTION: DevIOChannelInterfaceInitialisation	
//
//   COMMENTAIRES: Initialisation des canaux de communication
//
//   PARAMETRES:
//
//   CODE DE RETOUR:
//
//*********************************************************************/
VOID	 DevIOChannelInterfaceInitialisation(DEVIO_OBJECT_NUMBER usNumInterface)
{
USHORT usErreur = DEVIO_OK;
DEVIO_OBJECT_NUMBER usCmpChannel;
BOOL	bSucces ;
DEVIO_SRV_INIT_INTERFACE_CHANNEL	sInitInterfaceChannel; // message pour l'interface
DEVIO_OBJECT_NUMBER  usNumBoard ;
_PDEVIO_CHANNEL_PARAMETERS pChannelParameters ;
_PDEVIO_CHANNEL_INTERFACE  pChannelInterface ;
_PDEVIO_CHANNEL			 pChannel ;
_PDEVIO_BOARD pBoard;
ULONG ulStartTime;
UCHAR aucArguments[DEVIO_LEN_PARAMETERS*2+MAX_PATH];
UCHAR pszRepFile[MAX_PATH+1];
BOOL bUsed = FALSE;
USHORT usCmpEq, usCmp, usCmpIncomingCall;
_PDEVIO_EQUIPMENT psEquipment;
DEVIO_OBJECT_NUMBER usIndiceStartInterface, usIndiceStopInterface;
UCHAR  achApiricName[LENMNEMO+1];
BOOL bDebugVisual;
_DEVIO_OBJECT_HANDLE hHandle;

	switch (usNumInterface)
	{
	case ID_NULL_ENTITY:
		// IC NULL non concernee
		return;

	case DEVIO_UNSIGNIFIANT:
		// on démarre toute les IC
		usIndiceStartInterface = 1 ;
		usIndiceStopInterface = sDevIODb[DEVIO_CHANNEL].ulNumber;
		break;
	default:
		// démarre 1 IC
		usIndiceStartInterface = usNumInterface ;
		usIndiceStopInterface = usIndiceStartInterface + 1 ;
		if (usIndiceStopInterface > sDevIODb[DEVIO_CHANNEL].ulNumber)
			return;
		break;
	}

	// on parcourt tout les canaux déclarés (un canal = COMx ou NumSocket ou ...)
	for(usCmpChannel = usIndiceStartInterface ; usCmpChannel < usIndiceStopInterface ; usCmpChannel++)
	{
		pChannel = &(sDevIODb[DEVIO_CHANNEL].sMem.psChannel[usCmpChannel]) ;

		// on vérifie si l'interface doit être chargée : depuis le ED 8/10/2007, possibilité de charger tout même
		// si non utilisé (car par suite auto configuration..
		// CT 12/09/08: attention incompatibilite avec la suppression dans DevIOStudio en compilation partielle
		bUsed = FALSE;
		hHandle = pChannel->sHeader.hHandle;
		DevIOLogMsg ("DevIOChannelInterfaceInitialisation", "IC (handle %lu): %s",
					hHandle,
					pChannel->sHeader.aucName);

		if (psDevIODico[hHandle].aucName[0] != '\0')
		{
			bUsed = sDevIOInitialisation.bLoadAll;

			for(usCmpIncomingCall = 0; !bUsed && usCmpIncomingCall < DEVIO_MAX_INCOMING_CALL_DESTINATION; usCmpIncomingCall++)
			{
				bUsed = (pChannel->ausEquipmentInterfaceNumber[usCmpIncomingCall] != 0 &&
						 pChannel->ausEquipmentInterfaceNumber[usCmpIncomingCall] != DEVIO_UNSIGNIFIANT);
			}

			// on vérifie si cette interface est utilisée par un équipement au moins
				for(usCmpEq = 0 ; !bUsed && usCmpEq < sDevIODb[DEVIO_EQUIPMENT].ulNumber ; usCmpEq++)
			{
				// pour chaque équipement
				psEquipment = &(sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usCmpEq]);
				for(usCmp = 0 ; !bUsed && usCmp < DEVIO_MAX_CHANNEL_EQ ; usCmp++)
					bUsed = (psEquipment->ausChannelNumber[usCmp] == usCmpChannel);
			}
		}

		if(bUsed)
		{
			pChannelParameters = 
			&(sDevIODb[DEVIO_CHANNEL_PARAMETERS].sMem.psChannelParameters[pChannel->usChannelParametersNumber]) ;
					
			// les canaux sont associés à une interface executable.
			// Chaque interface exécutable peut gérer un et un seul canal.
			// l'interface canal est lancée pour chaque canal.		
			sInitInterfaceChannel.usInterfaceNumber =	pChannel->usChannelInterfaceNumber;
			pChannelInterface = 
			&(sDevIODb[DEVIO_CHANNEL_INTERFACE].sMem.psChannelInterface[sInitInterfaceChannel.usInterfaceNumber]) ;
			
			DevIOLogMsg ("DevIOChannelInterfaceInitialisation", "IC start: %s channel %s...",
						psDevIODico[pChannelInterface->sHeader.hHandle].aucName,
						pChannel->sHeader.aucName);

			//ED30112005 : pour permettre un même nom sur une même machine (multiserveur)
			sprintf(achApiricName,"%s%s",pszDevIONameServeur,pChannel->sHeader.aucName);
			
			// on lance l'interface canal pour ce canal
			sprintf(aucArguments,"-SERVER %s -NAME %s -HANDLE %lu -NUMBER %u %s %s",
				pszDevIONameServeur,
				achApiricName,
				//ED30112005 : pour permettre un même nom sur une même machine (multiserveur)
				//pChannel->sHeader.aucName,
				pChannel->sHeader.hHandle,usCmpChannel,
				pChannelInterface->aucArguments,pChannel->aucArguments);

			// on n'a pas pu trouver l'interface 
			DevIODbSetChannelStatut("", usCmpChannel,DEVIO_WAIT_INIT, "" );				

			if(sDevIOInitialisation.pszRepBin[0] != '\0')
			{
				// le chemin n'est pas vide
				sprintf(pszRepFile,"%s\\%s",sDevIOInitialisation.pszRepBin,
											pChannelInterface->aucDirFile);
			}
			else
			{
				// faire confiance au PATH
				sprintf(pszRepFile,"%s",pChannelInterface->aucDirFile);
			}

			//ED le 13/9/2006
			if(strstr(pChannel->aucArguments,"-VISUAL") )
			{
				bSucces = bDebugVisual = TRUE ;
				// l'interface sera lancé sous le projet VISUAL STUDIO de Microsoft
			}
			else
			{
				bDebugVisual = FALSE ;

				// on charge l'interface en mémoire
				bSucces = DevIOLoadProcess(pszRepFile,
										aucArguments,
										// debug général pour cette interface executable
										// ou debug pour ce canal
										(pChannelInterface->bScreen | pChannel->bScreen) && sDevIOInitialisation.achOpcService[0] == '\0',
										&pChannel->hWntHandle);
			}

			if(bSucces)
			{
				// on ouvre la bôite à lettres d'échanges
				ulStartTime = GetTickCount();

				do{
					// donner la main au processus lancé
					Sleep(100);
					//ED30112005 : pour permettre un même nom sur une même machine (multiserveur)
//					usErreur = MbxOpen(pChannel->sHeader.aucName);
					usErreur = MbxOpen(achApiricName);
				}while(usErreur && ( ((GetTickCount()-ulStartTime)< DEVIO_MAX_TIME_START_PROCESSUS ) || bDebugVisual));

				if(!usErreur)
				{
					// base en cours d'utilisation.
					strcpy(sInitInterfaceChannel.pszDataBase,sDevIOInitialisation.pszDataBase);
					sInitInterfaceChannel.usChannelNumber = usCmpChannel ;

					// initialiser la requête						
	//				usNumParameters = pChannel->usChannelParametersNumber;
	//				pChannelParameters = 
	//					&(sDevIODb[DEVIO_CHANNEL_PARAMETERS].sMem.psChannelParameters[usNumParameters]);
					
					usNumBoard = pChannel->usBoardNumber ;
					pBoard = &(sDevIODb[DEVIO_BOARD].sMem.psBoard[usNumBoard]);

					// si la liaison est de type série, elle est pourvue des paramètres COM
					sInitInterfaceChannel.sBoard		=	*pBoard ;
					sInitInterfaceChannel.sChannelInterface	=	*pChannelInterface ;
					sInitInterfaceChannel.sChannelParameters =	*pChannelParameters;
					sInitInterfaceChannel.sChannel		=	*pChannel ;

					sInitInterfaceChannel.sChannelInterface.sHeader.usStatus = DEVIO_WAIT_INIT ;
					sInitInterfaceChannel.sChannel.sHeader.usStatus = DEVIO_WAIT_INIT ;

					DevIOIndexRequest(&sInitInterfaceChannel.sHeader, DEVIO_RID_INIT_INTERFACE_CHANNEL, achApiricName);

					usErreur  = MbxSendL(
					//ED30112005 : pour permettre un même nom sur une même machine (multiserveur)
									//pChannel->sHeader.aucName,
									  achApiricName,
									  DEVIO_RID_INIT_INTERFACE_CHANNEL,
									  &sInitInterfaceChannel,sizeof(sInitInterfaceChannel),
									  DEVIO_PRIORITY_HIGHT);
					if(usErreur)
					{
						// On attend le retour d'initialisation : on est en cours d'init
						DevIODbSetChannelStatut("", usCmpChannel,DEVIO_NOT_FOUND, "" );
					}
				}
			}
			else
			{
				DevIOLogMsg("DevIOChannelInterfaceInitialisation", "Error loading <%s> : %d",
					pChannel->sHeader.aucName, GetLastError());
				// on n'a pas pu charger cette interface
				DevIODbSetChannelStatut("", usCmpChannel,DEVIO_ERROR_LOAD, "" );
			}
		}
		else
		{
			// on n'a pas pu charger cette interface car elle n'est pas utilisée
			// elle reste en attente d'initialisation.
			DevIODbSetChannelStatut("", usCmpChannel,DEVIO_WAIT_INIT, "" );
		}
	}
}

VOID DevIOSendInitIncomingCall( DEVIO_OBJECT_NUMBER usNumChannel, DEVIO_OBJECT_NUMBER usNumEqInterface )
{
	DEVIO_OBJECT_NUMBER i;
	DEVIO_OBJECT_NUMBER usBeginChannel = 1;
	DEVIO_OBJECT_NUMBER usEndChannel = sDevIODb[DEVIO_CHANNEL].ulNumber - 1;

	if (usNumChannel != DEVIO_UNSIGNIFIANT)
		usBeginChannel = usEndChannel = usNumChannel;

	for ( i = usBeginChannel; i <= usEndChannel; ++i )
	{
		USHORT j, k;
		DEVIO_SRV_INCOMING_CALL_DESTINATION sIncomingCalls;
		_PDEVIO_CHANNEL pChannel = &(sDevIODb[DEVIO_CHANNEL].sMem.psChannel[i]) ;
		_PDEVIO_CHANNEL_INTERFACE pChannelInterface = 
					&(sDevIODb[DEVIO_CHANNEL_INTERFACE].sMem.psChannelInterface[pChannel->usChannelInterfaceNumber]) ;
		_PDEVIO_CHANNEL_PARAMETERS pChannelParameters  = 
					&(sDevIODb[DEVIO_CHANNEL_PARAMETERS].sMem.psChannelParameters[pChannel->usChannelParametersNumber]);

		memset(&sIncomingCalls, 0, sizeof sIncomingCalls);

		k = 0 ;
		// ED JR 13/04/2006 on regarde si une table spécifie les appels entrants vers le IE/
		for (j = 0 ; j < DEVIO_MAX_INCOMING_CALL_DESTINATION ;  j++)
		{
			if( (usNumEqInterface == DEVIO_UNSIGNIFIANT || pChannel->ausEquipmentInterfaceNumber[j] == usNumEqInterface) && 
				pChannel->ausEquipmentInterfaceNumber[j] != 0  &&
				pChannel->ausEquipmentInterfaceNumber[j] != DEVIO_UNSIGNIFIANT)
			{
				// une interface IE pour les appels entrants
				strcpy( sIncomingCalls.aucEquipmentInterfaceParameters[k], pChannel->aucEquipmentInterfaceParameters[j] );
				sprintf( sIncomingCalls.aucEquipmentInterface[k],"%s%s",
							pszDevIONameServeur,         
							sDevIODb[DEVIO_EQUIPMENT_INTERFACE].sMem.psEquipmentInterface[pChannel->ausEquipmentInterfaceNumber[j]].sHeader.aucName);

				++k;
			}
		}

		if (k != 0)
		{
			UCHAR  achApiricName[LENMNEMO+1];

			memset(&sIncomingCalls.sHeader,0,sizeof(sIncomingCalls.sHeader));
			sIncomingCalls.sChannel = *pChannel ;
			sIncomingCalls.sChannelInterface  = *pChannelInterface;
			sIncomingCalls.sChannelParameters = *pChannelParameters;
			sIncomingCalls.usNumberOfEquipmentInterface = k;

			sprintf(achApiricName,"%s%s",pszDevIONameServeur, pChannel->sHeader.aucName);

			DevIOIndexRequest(&sIncomingCalls.sHeader, DEVIO_RID_INCOMING_CALL_DESTINATION, achApiricName);

			MbxSendL(
						  achApiricName,
						  DEVIO_RID_INCOMING_CALL_DESTINATION,
						  &sIncomingCalls,sizeof(sIncomingCalls),
						  DEVIO_PRIORITY_MIDLE_HIGHT);
		}
	}
}

/*********************************************************************/
//
//   FONCTION: DevIOServerEventEndInitialisationInterfaceChannel	
//
//   COMMENTAIRES: Initialisation des canaux de communication
//
//   PARAMETRES:
//
//   CODE DE RETOUR:
//
//*********************************************************************/

USHORT	DevIOServerEventEndInitialisationInterfaceChannel(CHAR auchName[],
									PDEVIO_SRV_INIT_INTERFACE_CHANNEL psInitChannel)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED ;

	DevIODbSetChannelStatut(auchName,	psInitChannel->usChannelNumber ,
										psInitChannel->sHeader.sStatus.usChannel, "" );	
	
	DevIODbSetChannelInterfaceStatut(auchName,psInitChannel->usInterfaceNumber ,
										psInitChannel->sHeader.sStatus.usChannelInterface);	


	// on a reçue une réponse de plus..
	sDevIOInitialisation.usNumAckInterfaceChannel += 1 ;
	
	// on teste si c'est la fin d'initialisation de la base.
	// DevIOEventEndInit();

return(usErreur);
}


/******************************************************************************/
//									     
//   FONCTION: DevIOCanalInterfaceArrêt		
//
//   COMMENTAIRES: Arrêt des interfaces canaux
//									     
//   PARAMETRES:						
//									     
//   CODE DE RETOUR:					
//									    
//									     
/******************************************************************************/
USHORT	 DevIOCanalInterfaceStop (DEVIO_OBJECT_NUMBER usNumCanal)
{
USHORT	  usErreur = DEVIO_OK;
DEVIO_OBJECT_NUMBER usCmpChannel;
DEVIO_SRV_INIT_INTERFACE_CHANNEL	sInitInterfaceChannel; // message pour l'interface
_PDEVIO_CHANNEL_PARAMETERS pChannelParameters ;
_PDEVIO_CHANNEL_INTERFACE  pChannelInterface ;
_PDEVIO_CHANNEL			 pChannel ;
_PDEVIO_BOARD pBoard;
ULONG ulStartTime;
UCHAR pszRepFile[MAX_PATH+1];
BOOL bUsed = FALSE;
USHORT usCmpEq, usCmp, usCmpIncomingCall;
_PDEVIO_EQUIPMENT psEquipment;
CHAR  achApiricName[LENMNEMO+1];
BOOL bDebugVisual;
DEVIO_OBJECT_NUMBER usIndiceStartCanal, usIndiceStopCanal;
_DEVIO_OBJECT_HANDLE hHandle;

	switch (usNumCanal)
	{
	case ID_NULL_ENTITY:
		// IC NULL non concernee
		return DEVIO_BAD_PARAMETERS;

	case DEVIO_UNSIGNIFIANT:
		// on arrete toute les IC
		usIndiceStartCanal = 1 ;
		usIndiceStopCanal = sDevIODb[DEVIO_CHANNEL].ulNumber;
		break;
	default:
		// arrete 1 IC
		usIndiceStartCanal = usNumCanal ;
		usIndiceStopCanal = usIndiceStartCanal + 1 ;
		if (usIndiceStopCanal > sDevIODb[DEVIO_CHANNEL].ulNumber)
			return DEVIO_BAD_PARAMETERS;
		break;
	}

	// pour l'interface équipement spécifiées, on mémorise le
	// nombre de services empilables avant acquittement.

	//!!!!  on ne démarre pa m'interface NULLE => on commence à 1
	for(usCmpChannel = usIndiceStartCanal ; usCmpChannel < usIndiceStopCanal ; usCmpChannel++)
	{
		pChannel = &(sDevIODb[DEVIO_CHANNEL].sMem.psChannel[usCmpChannel]) ;

		// on vérifie si l'interface doit être chargée : depuis le ED 8/10/2007, possibilité de charger tout même
		// si non utilisé (car par suite auto configuration..

		// CT 12/09/08: attention incompatibilite avec la suppression dans DevIOStudio en compilation partielle
		bUsed = FALSE ;
		hHandle = pChannel->sHeader.hHandle;
		DevIOLogMsg ("DevIOCanalInterfaceStop", "Channel stop (handle %lu): %s",
					hHandle,
					pChannel->sHeader.aucName);

		if (psDevIODico[hHandle].aucName[0] != '\0')
		{
			bUsed = sDevIOInitialisation.bLoadAll;

			for(usCmpIncomingCall = 0; !bUsed && usCmpIncomingCall < DEVIO_MAX_INCOMING_CALL_DESTINATION; usCmpIncomingCall++)
			{
				bUsed = (pChannel->ausEquipmentInterfaceNumber[usCmpIncomingCall] != 0 &&
						 pChannel->ausEquipmentInterfaceNumber[usCmpIncomingCall] != DEVIO_UNSIGNIFIANT);
			}

			// on vérifie si cette interface est utilisée par un équipement au moins
				for(usCmpEq = 0 ; !bUsed && usCmpEq < sDevIODb[DEVIO_EQUIPMENT].ulNumber ; usCmpEq++)
			{
				// pour chaque équipement
				psEquipment = &(sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usCmpEq]);
				for(usCmp = 0 ; !bUsed && usCmp < DEVIO_MAX_CHANNEL_EQ ; usCmp++)
					bUsed = (psEquipment->ausChannelNumber[usCmp] == usCmpChannel);
			}

			if(bUsed == FALSE && pChannel->sHeader.usStatus != DEVIO_TASK_STOP && pChannel->sHeader.usStatus != DEVIO_ERROR_LOAD)
			{
				pChannel = &(sDevIODb[DEVIO_CHANNEL].sMem.psChannel[usCmpChannel]) ;
				pChannelParameters = 
				&(sDevIODb[DEVIO_CHANNEL_PARAMETERS].sMem.psChannelParameters[pChannel->usChannelParametersNumber]) ;
						
				// les canaux sont associés à une interface executable.
				// Chaque interface exécutable peut gérer un et un seul canal.
				// l'interface canal est lancée pour chaque canal.		
				sInitInterfaceChannel.usInterfaceNumber =	pChannel->usChannelInterfaceNumber;
				pChannelInterface = 
				&(sDevIODb[DEVIO_CHANNEL_INTERFACE].sMem.psChannelInterface[sInitInterfaceChannel.usInterfaceNumber]) ;

				pBoard = &(sDevIODb[DEVIO_BOARD].sMem.psBoard[ pChannel->usBoardNumber]);
					
				sprintf(pszRepFile,"%s\\%s",sDevIOInitialisation.pszRepBin,
												pChannelInterface->aucDirFile);

				ulStartTime = GetTickCount();

				//  Le protocole est lancé. on lui envoie le message d'Arrêt
				// récupéréer le passport de l'interface
				DevIOGetPassport("",pChannelInterface->sHeader.hHandle,
								&(sInitInterfaceChannel.sHeader.sPassport)) ;
				// Statut non significatifs par défaut.
				DevIOUnsignifiant(&(sInitInterfaceChannel.sHeader.sStatus),NULL,NULL);
							
				// par défaut
				sInitInterfaceChannel.sHeader.usClientRid = 0 ;
				sInitInterfaceChannel.sBoard			 =	*pBoard ;
				sInitInterfaceChannel.sChannelInterface	 =	*pChannelInterface ;
				sInitInterfaceChannel.sChannelParameters =	*pChannelParameters;
				sInitInterfaceChannel.sChannel			 =	*pChannel ;

				sInitInterfaceChannel.sChannelInterface.sHeader.usStatus = DEVIO_BUSY ;
				sInitInterfaceChannel.sChannel.sHeader.usStatus = DEVIO_DISCONNECTION ;

				//ED30112005 : pour permettre un même nom sur une même machine (multiserveur)
				sprintf(achApiricName,"%s%s",pszDevIONameServeur,pChannel->sHeader.aucName);

				DevIOIndexRequest(&sInitInterfaceChannel.sHeader, DEVIO_RID_STOP, achApiricName);

				usErreur = MbxSendL(achApiricName,
							//ED30112005 : pour permettre un même nom sur une même machine (multiserveur)
							//pChannel->sHeader.aucName,
							DEVIO_RID_STOP,
							&sInitInterfaceChannel,sizeof(sInitInterfaceChannel),
							DEVIO_PRIORITY_HIGHT);

				// on se place en attente de modification du statut de l'interface, déclenchée par
				// la réception de l'acquittement (cf thread dans evenement.c)
				// on laisse le temps d'une minute au maximum avant de tuer l'interface par la fonction
				// appelante.
				//ED le 13/9/2006
				if(strstr(pChannel->aucArguments,"-VISUAL") )
				{
					bDebugVisual = TRUE ;
					// l'interface sera lancé sous le projet VISUAL STUDIO de Microsoft
				}
				else
				{
					bDebugVisual = FALSE ;
				}

				while (!bDebugVisual &&
					pChannel->sHeader.usStatus != DEVIO_WAIT_INIT && pChannel->sHeader.usStatus != DEVIO_TASK_STOP &&
					GetTickCount() - ulStartTime < 60000)
				{
					Sleep(1000);
				}

				// Status CANAL
				DevIODbSetChannelStatut("", usCmpChannel,DEVIO_OK, "" );
			}
			// Status INTERFACE Canal à laquelle le Canal est rattachée
			DevIODbSetChannelInterfaceStatut("", pChannel->usChannelInterfaceNumber,DEVIO_OK);
		}
	}

	return usErreur;
}

USHORT	 DevIOCanalInterfaceRestart(PSZ pszExeName)			
{
USHORT	  usErreur = DEVIO_OK;
DEVIO_OBJECT_NUMBER usCmpChannel;
DEVIO_SRV_INIT_INTERFACE_CHANNEL	sInitInterfaceChannel; // message pour l'interface
_PDEVIO_CHANNEL_PARAMETERS pChannelParameters ;
_PDEVIO_CHANNEL_INTERFACE  pChannelInterface ;
_PDEVIO_CHANNEL			 pChannel ;
_PDEVIO_BOARD pBoard;
ULONG ulStartTime;
UCHAR pszRepFile[MAX_PATH+1];
BOOL bUsed = FALSE;
USHORT  usCmp, usCmpIncomingCall;
DEVIO_OBJECT_NUMBER usCmpEq;
_PDEVIO_EQUIPMENT psEquipment;
CHAR  achApiricName[LENMNEMO+1];
DEVIO_OBJECT_NUMBER usIndiceStartInterface, usIndiceStopInterface;

	// on réinitialise toutes les interfaces TAPI
	usIndiceStartInterface = 1 ;
	usIndiceStopInterface = sDevIODb[DEVIO_CHANNEL].ulNumber;

	// pour l'interface équipement spécifiées, on mémorise le
	// nombre de services empilables avant acquittement.

	//!!!!  on ne démarre pa m'interface NULLE => on commence à 1
	for(usCmpChannel = usIndiceStartInterface ; usCmpChannel < usIndiceStopInterface ; usCmpChannel++)
	{
		pChannel = &(sDevIODb[DEVIO_CHANNEL].sMem.psChannel[usCmpChannel]) ;

		// on vérifie si l'interface doit être chargée : depuis le ED 8/10/2007, possibilité de charger tout même
		// si non utilisé (car par suite auto configuration..
		if(!sDevIOInitialisation.bLoadAll)
		{
			// on vérifie si cette interface est utilisée par un équipement au moins
			bUsed = FALSE ;

			for(usCmpEq = 0 ; usCmpEq < sDevIODb[DEVIO_EQUIPMENT].ulNumber ; usCmpEq++)
			{
				// pour chaque équipement
				psEquipment = &(sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usCmpEq]);
				for(usCmp = 0 ; usCmp < DEVIO_MAX_CHANNEL_EQ ; usCmp++)
				{
					if(psEquipment->ausChannelNumber[usCmp]  == usCmpChannel)
					{
						// le canal est utilisé
						bUsed = TRUE;
						break; // on sort de la recherche
					}
				}

				if(bUsed)// on sort de la recherche
					break;
			}


			if(!bUsed)
			{
				for(usCmpIncomingCall = 0 ; usCmpIncomingCall < DEVIO_MAX_INCOMING_CALL_DESTINATION ;  usCmpIncomingCall++)
				{
					if((pChannel->ausEquipmentInterfaceNumber[usCmpIncomingCall] != 0 ) &&
							(pChannel->ausEquipmentInterfaceNumber[usCmpIncomingCall] != DEVIO_UNSIGNIFIANT) ) 
					{
						bUsed = TRUE;
						break;
					}
				}
			}

		}
		else
		{
			bUsed = TRUE ;
		}


		if(bUsed)
		{
			// les canaux sont associés à une interface executable.
			// Chaque interface exécutable peut gérer un et un seul canal.
			// l'interface canal est lancée pour chaque canal.		
			sInitInterfaceChannel.usInterfaceNumber =	pChannel->usChannelInterfaceNumber;

			pBoard = &(sDevIODb[DEVIO_BOARD].sMem.psBoard[ pChannel->usBoardNumber]);

			pChannelInterface = 
			&(sDevIODb[DEVIO_CHANNEL_INTERFACE].sMem.psChannelInterface[sInitInterfaceChannel.usInterfaceNumber]) ;
			pChannel = &(sDevIODb[DEVIO_CHANNEL].sMem.psChannel[usCmpChannel]) ;
			pChannelParameters = 
			&(sDevIODb[DEVIO_CHANNEL_PARAMETERS].sMem.psChannelParameters[pChannel->usChannelParametersNumber]) ;
					

			if(strstr(pChannelInterface->aucDirFile,pszExeName))
			{
					
				sprintf(pszRepFile,"%s\\%s",sDevIOInitialisation.pszRepBin,
												pChannelInterface->aucDirFile);

				ulStartTime = GetTickCount();

				//  Le protocole est lancé. on lui envoie le message d'Arrêt
				// récupéréer le passport de l'interface
				DevIOGetPassport("",pChannelInterface->sHeader.hHandle,
								&(sInitInterfaceChannel.sHeader.sPassport)) ;
				// Statut non significatifs par défaut.
				DevIOUnsignifiant(&(sInitInterfaceChannel.sHeader.sStatus),NULL,NULL);
							
				// par défaut
				sInitInterfaceChannel.sHeader.usClientRid = 0 ;
				sInitInterfaceChannel.sBoard			 =	*pBoard ;
				sInitInterfaceChannel.sChannelInterface	 =	*pChannelInterface ;
				sInitInterfaceChannel.sChannelParameters =	*pChannelParameters;
				sInitInterfaceChannel.sChannel			 =	*pChannel ;

				sInitInterfaceChannel.sChannelInterface.sHeader.usStatus = DEVIO_BUSY ;
				sInitInterfaceChannel.sChannel.sHeader.usStatus = DEVIO_DISCONNECTION ;

				//ED30112005 : pour permettre un même nom sur une même machine (multiserveur)
				sprintf(achApiricName,"%s%s",pszDevIONameServeur,pChannel->sHeader.aucName);

				DevIOIndexRequest(&sInitInterfaceChannel.sHeader, DEVIO_RID_RESTART, achApiricName);

				usErreur = MbxSendL(achApiricName,
							//ED30112005 : pour permettre un même nom sur une même machine (multiserveur)
							//pChannel->sHeader.aucName,
							DEVIO_RID_RESTART,
							&sInitInterfaceChannel,sizeof(sInitInterfaceChannel),
							DEVIO_PRIORITY_HIGHT);
			}	
		}
	}

return(usErreur);
}


USHORT	DevIOServerEventStopInterfaceChannel(CHAR auchName[],
						PDEVIO_SRV_INIT_INTERFACE_CHANNEL psReqInitInterf)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED ;
_DEVIO_ID sId;

	// l'interface est arrété : on se place en attente d'une nouvelle initialisatin
	usErreur = DevIOGetIdentity(&auchName[strlen(pszDevIONameServeur)],DEVIO_NO_HANDLE,&sId);	

	DevIODbSetChannelStatut(auchName,sId.ulObjectNumber,DEVIO_WAIT_INIT, "" );	

return(usErreur);
}

