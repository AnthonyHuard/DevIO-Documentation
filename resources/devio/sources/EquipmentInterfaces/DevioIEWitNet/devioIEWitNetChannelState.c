/***E0***********************************************************************
 *																			*
 *		Affaire : DEVIO														*
 *																			*
 ****E1**********************************************************************
 *																			*
 *	 Nom du Module				   : Protocole Wit-Net						*
 *	 Nom du Sous Module 		   :										*
 *	 Nom du fichier 			   : DevioIEWitNetAuto.C       				*
 *	 Numero de version			   : 0.00									*
 *	 Date de derniere modification : 21/11/2006								*
 *																			*
 ****E2**********************************************************************
 *																			*
 *	 Description : Ce fichier contient le squelette d'interface entre le	*
 *				   proto Wit-Net et le serveur DEVIO.						*
 *																			*
 ****E3**********************************************************************
 * | Date		  | Ver.Rev | Auteur | Origine								*
 * |--------------|---------|--------|------------------------------------| *
 * | 09/02/2005	  |   0.00	|	JR	 | Creation 						  | *
 * |			  | 		|		 |									  | *
 ****E4**********************************************************************
 * | Date		  | Ver.Rev | Verificateur du pseudo-code				  | *
 * |--------------|---------|---------------------------------------------| *
 * | AA/MM/JJ	  |  V.00	|  NNN										  | *
 * |			  | 		|											  | *
 ****E5**********************************************************************
 *																			*
 * Liste des fonctions du fichier : 										*
 *																			*
 *																			*
 ****E6**********************************************************************/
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

#include "DevIO.h"
#include "DevIOKit.h"
#include "DevIOKitXmlTimeZone.h"

#include "DevioIEWitNet.h"

#include "DevIOCreateThread.h"


extern DEVIO_WIT_GLOBAL_INFOS sDevioIEWit;		  // context global de fonctionnement
extern PDEVIO_EQUIP_WIT       pCtxEquip;          //contexte par equipements
extern USHORT		G_NumberOfEquipment;		   //nombre d'équipements

volatile PWIT_CONTEXT_CHANNEL	pChannelContext=NULL;
USHORT G_usNumberOfChannel = 0;

extern USHORT DevioWitFoundEqWithHandle(PSZ pszEquipmentAddress,PUSHORT pusIndiceEq);
extern USHORT DevioWITFoundEqAddrWithIDENT(PSZ pszPDUReceive,USHORT usLenPDUReceive,PSZ pszEqAddress);
extern VOID MyAutomateAMoi(USHORT usIndiceEq, INT iEvt); //PDEVIO_EQUIP_WIT pCtxEquip,
extern VOID DevioWITEncodeESCW06(PSZ pszPDUSend,PUSHORT usLenPDUSend);
// Action Automates
extern INT	ActSendPDU(PVOID);
extern INT  ActPourquoiPas(PVOID);
extern INT  ActInQUEUE(PVOID);
extern INT	ActReceivePDU(PVOID);
extern INT  ActTimeOutReceive(PVOID);
extern INT  ActReceivePDUError(PVOID);
extern INT  ActGoToReady(PVOID);
extern INT	ActFrameUnexepted(PVOID);

extern CRITICAL_SECTION	sChannelSection;



// automate d'état de la lecture
DEVIO_STATEMACHINE_TRANSITIONS TransitionsChannel[MAX_ETATS_CHANNEL * MAX_EVTS_CHANNEL] =
{
	//Etat de départ : ATT_CHANNEL_READY							
	{ATT_CHANNEL_BUSY		,	 ActSendPDU			},	//EVT_SEND,									
	{ATT_CHANNEL_READY		,	 ActPourquoiPas		},	//EVT_RECEIVE,	
	{ATT_CHANNEL_READY      ,    ActPourquoiPas		},  //EVT_RECEIVE_TRAME_ERROR
	{ATT_CHANNEL_READY		,    ActPourquoiPas		},	//EVT_TIME_OUT_RECEIVE,
	{ATT_CHANNEL_READY		,    ActPourquoiPas		},	//EVT_TRANSITION,
	{ATT_CHANNEL_READY		,    ActPourquoiPas		},	//EVT_FRAME_UNEXPECTED


	//Etat de départ : ATT_CHANNEL_BUSY							
	{ATT_CHANNEL_BUSY		,	 ActInQUEUE			},	//EVT_SEND,								
	{ATT_CHANNEL_PRESQUE_READY	,	 ActReceivePDU		},	//EVT_RECEIVE,	
	{ATT_CHANNEL_PRESQUE_READY  ,    ActReceivePDUError		},  //EVT_RECEIVE_TRAME_ERROR
	{ATT_CHANNEL_PRESQUE_READY	,	 ActTimeOutReceive	},	//EVT_TIME_OUT_RECEIVE,
	{ATT_CHANNEL_BUSY		,    ActPourquoiPas		},	//EVT_TRANSITION,
	{ATT_CHANNEL_BUSY		,    ActPourquoiPas		},  //EVT_FRAME_UNEXPECTED

	//Etat de départ : ATT_CHANNEL_PRESQUE_READY							
	{ATT_CHANNEL_BUSY		,	 ActSendPDU			},	//EVT_SEND,								
	{ATT_CHANNEL_PRESQUE_READY	,	 ActPourquoiPas		},	//EVT_RECEIVE,	
	{ATT_CHANNEL_PRESQUE_READY  ,    ActPourquoiPas		},  //EVT_RECEIVE_TRAME_ERROR
	{ATT_CHANNEL_PRESQUE_READY	,	 ActPourquoiPas	},	//EVT_TIME_OUT_RECEIVE,
	{ATT_CHANNEL_READY		,    ActGoToReady	},	//EVT_TRANSITION,
	{ATT_CHANNEL_BUSY		,    ActFrameUnexepted	},  //EVT_FRAME_UNEXPECTED





};

PCHAR pszStateString2[]={
	"ATT_CHANNEL_READY",		
	"ATT_CHANNEL_BUSY",	
	"ATT_CHANNEL_PRESQUE_READY",	
};

PCHAR pszEventString2[]={
// événements associés à la communication
	"EVT_SEND",		
	"EVT_RECEIVE",
	"EVT_RECEIVE_TRAME_ERROR",
	"EVT_TIME_OUT_RECEIVE",
	"EVT_TRANSITION",
	"EVT_FRAME_UNEXPECTED",
};


// protection de l'automate 
VOID MyChannelAutomateAMoi(PWIT_CONTEXT_CHANNEL pCtxChannel, INT iEvt)
{
	CHAR	szNomMutexAutomate[MAX_PATH];

	// Creation d'un Mutex de protection si pas déjà fait;
	if(pCtxChannel->hMutexAutomate==0)
	{
		sprintf(szNomMutexAutomate,"MUTEX_CHANNEL_AUTO_%d",pCtxChannel->usIndiceChannel);


		DevIOMutexCreate(szNomMutexAutomate, TRUE,&(pCtxChannel->hMutexAutomate));

		//pCtxEquip->hMutexAutomate = CreateMutex(NULL,FALSE,szNomMutexAutomate);
	}
	else
	{
		USHORT usErreur;
		// synchroniser les accès à la file
		usErreur = DevIOMutexRequest(pCtxChannel->hMutexAutomate,30000);
		if(usErreur != DEVIO_OK)
		{
			DevIOScreenMsg(DEVIO_SCR_RED,"\nMyChannelAutomateAMoi(%s) DevIOMutexRequest(hMutexAutomate,30000) return(%d,%s)",
							pCtxChannel->achNameStateMachine,
							usErreur,
							DevIOStatus2Text(usErreur));
			DevIOMutexRequest(pCtxChannel->hMutexAutomate,DEVIO_WAIT_MUTEX);
		}
	}
	// Attente bloquante du MUTEX
	//WaitForSingleObject(pCtxEquip->hMutexAutomate,INFINITE );
	// Appel de l'automate
	DevIOStateMachineRun(&(pCtxChannel->hStateMachine),iEvt);
	// Relache du MUTEX
	DevIOMutexRelease(pCtxChannel->hMutexAutomate);
}


// RETOURNE l'evenement correspondant à la requette empilée
// sinon retourne DEVIO_STATEMACHINE_OK
INT  DevioWITReturnTypeOfNextRequestCHANNEL(PWIT_CONTEXT_CHANNEL pCtxChannel)
{
USHORT usError;
ELT_CHANNEL_SEND strSend;
ULONG			ulenght;
USHORT			usPriority;
INT iEvt = EVT_TRANSITION; // retour par default transition


	ulenght = sizeof(ELT_CHANNEL_SEND);

	//on regarde dans la file 
	usError = DevIOListGetButNotExtract(*(pCtxChannel->pulPileSEND),&usPriority,&ulenght,(PVOID) &strSend);
	if(!usError)
	{
		iEvt = EVT_SEND;
	}
	
	return(iEvt);
}


INT ActFrameUnexepted(PVOID pvData)
{
	PWIT_CONTEXT_CHANNEL pCtxChannel;
	INT iEvt = DEVIO_STATEMACHINE_OK; // retour par default transition
	USHORT usError;

	pCtxChannel = (PWIT_CONTEXT_CHANNEL) pvData;
	if(sDevioIEWit.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nActFrameUnexepted(%s)",
						pCtxChannel->achNameStateMachine);

	//On sera toujour en BUSY (attente de reponce) donc relance du timer
	DevIOTimerStop(pCtxChannel->usIdxTimer );
	DevIOScreenMsg(DEVIO_SCR_GREEN,"\n(%s)DevIOTimerStop ",
				pCtxChannel->achNameStateMachine);

	usError = DevIOTimerStart(pCtxChannel->usIdxTimer,
				FALSE, // non périodique
				pCtxChannel->ulCurrentTimeOut);
	pCtxChannel->ulIdx = DevIOTimerStartId(pCtxChannel->usIdxTimer);
	DevIOScreenMsg(DEVIO_SCR_GREEN,"\n(%s)DevIOTimerStart ",
				pCtxChannel->achNameStateMachine);
	if(usError)
		iEvt = EVT_RECEIVE_TRAME_ERROR;
	return(iEvt);

}

extern VOID cleanEndSpaceIdent(PSZ pszIn,PSZ pszOut,int OutSize);

INT ActReceivePDU(PVOID pvData)
{
	INT iEvt;
	PWIT_CONTEXT_CHANNEL pCtxChannel;
	USHORT usError = DEVIO_OK;
	UCHAR  aucEqAddress[DEVIO_LEN_ADDRESS];
	_PDEVIO_LIST_CAll_ADDRESS psListElt,psNewElt;
	CHAR    achIdentClean[DEVIO_LEN_ADDRESS_EQUIPMENT+1];

	pCtxChannel = (PWIT_CONTEXT_CHANNEL) pvData;

	if(sDevioIEWit.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nActReceivePDU(%s)",
						pCtxChannel->achNameStateMachine);

	if(pCtxChannel->bUnsollIdent)
	{
		memset(aucEqAddress,0,DEVIO_LEN_ADDRESS);
		if(strncmp(pCtxChannel->pszLPDUReceive,"IDENT=",strlen("IDENT="))==0)
		{
			usError = DevioWITFoundEqAddrWithIDENT(	pCtxChannel->pszLPDUReceive,
													pCtxChannel->usLenLPDUReceive,
													aucEqAddress);
			if(!usError)
			{
				cleanEndSpaceIdent(aucEqAddress,achIdentClean,DEVIO_LEN_ADDRESS_EQUIPMENT+1);

				if(pCtxChannel->bIsTCPIP == TRUE)
				{
					//nous somme server TCPIP, l'equipement est client, nous sauvegardons ça call_addresse pour dialoguer avec lui!
					if(pCtxChannel->pListCallAddressForServerTCPIP)
					{
						psListElt = pCtxChannel->pListCallAddressForServerTCPIP;
						do
						{
							if(strcmp(achIdentClean,psListElt->aucEquipmentAddress)== 0)
							{
								// on a retrouvé cet equipement 
								// on lui remet à jour ça callAdresse!
								sprintf( psListElt->aucCallAddress,"%s", pCtxChannel->aucCallAddress);
								break;
							}

							psListElt = psListElt->psNextElt;	
						}while(psListElt);

						if(!psListElt)
						{
							// on ne l'a pas trouvé, on le met à la fin!
							psListElt = pCtxChannel->pListCallAddressForServerTCPIP;

							while(psListElt->psNextElt)
							{
								psListElt = psListElt->psNextElt;
							}

							psNewElt = (_PDEVIO_LIST_CAll_ADDRESS)DevIOMemAlloc(sizeof(_DEVIO_LIST_CAll_ADDRESS));
							sprintf( psNewElt->aucCallAddress,"%s", pCtxChannel->aucCallAddress);
							sprintf( psNewElt->aucEquipmentAddress,"%s", achIdentClean);
							psNewElt->psNextElt = 0;

							psListElt->psNextElt = psNewElt;


						}
						
					}
					else
					{
						psNewElt = (_PDEVIO_LIST_CAll_ADDRESS)DevIOMemAlloc(sizeof(_DEVIO_LIST_CAll_ADDRESS));
						sprintf( psNewElt->aucCallAddress,"%s", pCtxChannel->aucCallAddress);
						sprintf( psNewElt->aucEquipmentAddress,"%s", achIdentClean);
						psNewElt->psNextElt = 0;
						pCtxChannel->pListCallAddressForServerTCPIP = psNewElt;


					}
				}
				
				DevIOReqUnsollicitedCall(    sDevioIEWit.aucServerName,
											 DEVIO_RID_UNSOLLICITED_CONNECTION,
											 pCtxChannel->aucChannelInterface,
											 pCtxChannel->aucChannelAddress,
											 aucEqAddress,
											 "");

				/*if(strcmp(aucEqAddress,achIdentClean) != 0)
				{
					DevIOReqUnsollicitedCall(    sDevioIEWit.aucServerName,
											 DEVIO_RID_UNSOLLICITED_CONNECTION,
											 pCtxChannel->aucChannelInterface,
											 pCtxChannel->aucChannelAddress,
											 achIdentClean,
											 "");
				}*/

			}
			else
			{
				if(sDevioIEWit.bScreen)
					DevIOScreenMsg(DEVIO_SCR_RED,
								   "\nERROR [%s] fct DevioWITFoundEqAddrWithIDENT return(%d,%s)",
									pCtxChannel->achNameStateMachine,
									usError,
									DevIOStatus2Text(usError));

			}
		}
		else
		{
			//DDM3429
			if(sDevioIEWit.bScreen)
					DevIOScreenMsg(DEVIO_SCR_RED,
								   "\nERROR [%s] ActRepIdentEq FRAME is not IDENT=",
									pCtxChannel->achNameStateMachine);

		}

	}
	else
	{
		/*
		usError = DevioWitFoundEqWithHandle(pCtxChannel->aucEquipmentAddress,&usIndEq);
								
		if(!usError)
		{
			
			//DDM5204 pour eviter les décalages concécutifs à des retry!
			if((pCtxEquip[usIndEq].usNbRetryInCurrentCnx)&&(pCtxEquip[usIndEq].usCurrentRetry == 0))//si on a eu un Retry, mais pas sur la demande en cours
			{  

				if(pCtxEquip[usIndEq].usLenLPDUReceive == pCtxChannel->usLenLPDUReceive) //et que la trame ressu pour cet equipement fait la même longueur!  
				{
					
					if(strncmp(pCtxChannel->pszLPDUReceive,pCtxEquip[usIndEq].abyLPDUReceiveControl,min(pCtxChannel->usLenLPDUReceive,LEN_BUFFER_LPDU))==0)
					{
						//si les trames ou 1024 premier caractères sont identique
						DevIOScreenMsg(DEVIO_SCR_RED,
								   "\nERROR [%s]FRAME UNEXPECTED after retry number %d",
									pCtxChannel->achNameStateMachine,
									pCtxEquip[usIndEq].usNbRetryInCurrentCnx);
						pCtxEquip[usIndEq].usNbRetryInCurrentCnx--;
						return EVT_FRAME_UNEXPECTED;
					}
					else
					{
						pCtxEquip[usIndEq].usNbRetryInCurrentCnx = 0; //on est forcement en phase 
					}
					
				}
				else
				{
					pCtxEquip[usIndEq].usNbRetryInCurrentCnx = 0; //on est forcement en phase 
				}
			
			} 

			pCtxEquip[usIndEq].usLenLPDUReceive = pCtxChannel->usLenLPDUReceive;
			memcpy(pCtxEquip[usIndEq].abyLPDUReceiveControl,
					pCtxChannel->pszLPDUReceive,
					min(pCtxChannel->usLenLPDUReceive,LEN_BUFFER_LPDU));	
			pCtxEquip[usIndEq].pszLPDUReceive = pCtxChannel->pszLPDUReceive;
			MyAutomateAMoi(usIndEq,EVT_REPONSE);
			
			
		}
		else
		{
			if(sDevioIEWit.bScreen)
				DevIOScreenMsg(DEVIO_SCR_RED,
							   "\nERROR [%s] fct DevioWitFoundEqWithHandle return(%d,%s)",
								pCtxChannel->achNameStateMachine,
								usError,
								DevIOStatus2Text(usError));
			
		}
		*/
		DEVIO_WIT_RESPONSE sData;

		memset(&sData,0,sizeof(DEVIO_WIT_RESPONSE));
		strcpy(sData.aucEquipmentAddress,pCtxChannel->aucEquipmentAddress);
		sData.usLenLPDUReceive = pCtxChannel->usLenLPDUReceive;
		if(sData.usLenLPDUReceive)
		{
			sData.pszLPDUReceive =  (PSZ) DevIOMemAlloc(sData.usLenLPDUReceive);
			memcpy(sData.pszLPDUReceive,pCtxChannel->pszLPDUReceive,sData.usLenLPDUReceive);
		}

		DevIOReqSendL((PSZ)sDevioIEWit.aucInternalName,DEVIO_RID_WIT_REPONSE,
							 &sData,sizeof(DEVIO_WIT_RESPONSE),	DEVIO_PRIORITY_HIGHT);
	}
	iEvt = DevioWITReturnTypeOfNextRequestCHANNEL(pCtxChannel);
	return(iEvt);
}

INT ActReceivePDUError(PVOID pvData)
{
	INT iEvt;
	PWIT_CONTEXT_CHANNEL pCtxChannel;
	USHORT usError = DEVIO_OK;
	DEVIO_WIT_RESPONSE sData;

	pCtxChannel = (PWIT_CONTEXT_CHANNEL) pvData;

	if(sDevioIEWit.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nActReceivePDUError(%s)",
						pCtxChannel->achNameStateMachine);
	
	/*
	usError = DevioWitFoundEqWithHandle(pCtxChannel->aucEquipmentAddress,&usIndEq);
							
	if(!usError)
	{
		if(pCtxEquip[usIndEq].usCurrentRetry < pCtxEquip[usIndEq].usMaxRetry)
		{
			//on claque un evenemnt Erreur de trame dans l'automate Eq
			pCtxEquip[usIndEq].usCurrentRetry++;
				// on claque un evenemnt timeout dans l'automate channel
			MyAutomateAMoi(usIndEq,EVT_TRAME_ERROR);
		}
		else
		{
			// on claque un evenemnt timeout dans l'automate channel
			//on a atteint le maximum de reprise sur cet equipement
			MyAutomateAMoi(usIndEq,EVT_MAX_RETRY);
		}
	}
	else
	{
		if(sDevioIEWit.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,
						   "\nERROR [%s] fct DevioWitFoundEqWithHandle return(%d,%s)",
							pCtxChannel->achNameStateMachine,
							usError,
							DevIOStatus2Text(usError));
		

	}
	*/
	memset(&sData,0,sizeof(DEVIO_WIT_RESPONSE));
	strcpy(sData.aucEquipmentAddress,pCtxChannel->aucEquipmentAddress);		
	DevIOReqSendL((PSZ)sDevioIEWit.aucInternalName,DEVIO_RID_WIT_TRAME_ERROR,
							 &sData,sizeof(DEVIO_WIT_RESPONSE),	DEVIO_PRIORITY_HIGHT);

	iEvt = DevioWITReturnTypeOfNextRequestCHANNEL(pCtxChannel);
	return(iEvt);
}

INT ActSendPDU(PVOID pvData)
{
INT iEvt = DEVIO_STATEMACHINE_OK;
PWIT_CONTEXT_CHANNEL pCtxChannel;
ELT_CHANNEL_SEND strSend;
ULONG			ulenght;
USHORT			usPriority;
USHORT			usError;
USHORT	usCmp;
UCHAR	aucCallAddressToUse[DEVIO_LEN_CALL_ADDRESS+1];
_PDEVIO_LIST_CAll_ADDRESS psListElt;

	pCtxChannel = (PWIT_CONTEXT_CHANNEL) pvData;


	if(sDevioIEWit.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nActSendPDU(%s)",
						pCtxChannel->achNameStateMachine);

	ulenght = sizeof(ELT_CHANNEL_SEND);
	//on extrait de la file d'ENVOI
	usError = DevIOListGet(*(pCtxChannel->pulPileSEND),
								&usPriority,
								&ulenght,
								&strSend);
	if(!usError)
	{
		if(strSend.bUnsollIdent)
		{
			if(pCtxChannel->bIsTCPIP == TRUE)
				sprintf(aucCallAddressToUse,"%s",pCtxChannel->aucCallAddress);
			else
				sprintf(aucCallAddressToUse,"");
		}
		else
		{
			if(pCtxChannel->bIsTCPIP == TRUE)
			{
				if((pCtxChannel->pListCallAddressForServerTCPIP)&&(strSend.bIncoming))
				{
					psListElt = pCtxChannel->pListCallAddressForServerTCPIP;
					do
					{
						if(strncmp(strSend.aucEquipmentAddress,psListElt->aucEquipmentAddress,strlen(psListElt->aucEquipmentAddress))== 0)
						{
							// on a retrouvé cet equipement 
							// on lui remet à jour ça callAdresse!
							sprintf( aucCallAddressToUse,"%s", psListElt->aucCallAddress);
							if(sDevioIEWit.bScreen)
								DevIOScreenMsg(DEVIO_SCR_GREEN,"\nCanal is Server TCPIP this Equipemnt: {%s} use this CallAddress: {%s}",
										strSend.aucEquipmentAddress,aucCallAddressToUse);
							break;
						}

						psListElt = psListElt->psNextElt;	
					}while(psListElt);

					if(!psListElt)
					{
						if(sDevioIEWit.bScreen)
								DevIOScreenMsg(DEVIO_SCR_GREEN,"\nEquipemnt{%s} not found in pListCallAddressForServerTCPIP, we use this CallAddress: {%s}",
										strSend.aucEquipmentAddress,strSend.aucCallAddress);
						sprintf(aucCallAddressToUse,"%s",strSend.aucCallAddress);

					}
				}
				else
				{
					if(sDevioIEWit.bScreen)
						DevIOScreenMsg(DEVIO_SCR_RED,"\nNO pListCallAddressForServerTCPIP, we use this CallAddress: {%s}",
										strSend.aucCallAddress);
					sprintf(aucCallAddressToUse,"%s",strSend.aucCallAddress);
				}	

			}
			else
			{
				sprintf(aucCallAddressToUse,"%s",strSend.aucCallAddress);
			}
		}
		
		strcpy(pCtxChannel->aucEquipmentAddress,strSend.aucEquipmentAddress);
		pCtxChannel->ulCurrentTimeOut = strSend.ulTimeOut;
		pCtxChannel->usLenLPDUSend = strSend.usLenLPDUSend;
		memcpy(pCtxChannel->abyLPDUSend,strSend.abyLPDUSend,strSend.usLenLPDUSend);
		

		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nActSendPDU(%s) to %s",
						pCtxChannel->achNameStateMachine,strSend.aucEquipmentAddress);

		pCtxChannel->bUnsollIdent = strSend.bUnsollIdent;
		pCtxChannel->bESCW06 = FALSE;
		if(pCtxChannel->usLenLPDUSend == 4)
		{
			if(pCtxChannel->abyLPDUSend[0] == 27)
				pCtxChannel->bESCW06 = TRUE;
		}
		
		pCtxChannel->bStartReponse = FALSE;
		

			
		if(sDevioIEWit.bScreen)
		{
			DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSEND:");
			for(usCmp=0;usCmp<strSend.usLenLPDUSend;usCmp++)
			{
				DevIOScreenMsg(DEVIO_SCR_GREEN,
								   "%02x",
									strSend.abyLPDUSend[usCmp]);
			}
			DevIOScreenMsg(DEVIO_SCR_GREEN," to %s",pCtxChannel->aucEquipmentAddress);

		}
			
		usError = DevIOLnkSend(pCtxChannel->aucChannelInterface,		// IC
								   pCtxChannel->aucChannelAddress,// canal
								   aucCallAddressToUse,//pCtxChannel->aucCallAddress,
								   DEVIO_RID_SEND_WITH_NO_ACK,		// on n'a pas besoin
																	// de requête d'acquittement 
								   strSend.usLenLPDUSend, // longueur des data
								   strSend.abyLPDUSend, // Data a transmettre
								   0L);
			

		
		if(!usError)
		{
			DevIOTimerStop(pCtxChannel->usIdxTimer );
			DevIOScreenMsg(DEVIO_SCR_GREEN,"\n(%s)DevIOTimerStop ",
						pCtxChannel->achNameStateMachine);
			usError = DevIOTimerStart(pCtxChannel->usIdxTimer,
						FALSE, // non périodique
						pCtxChannel->ulCurrentTimeOut);
			pCtxChannel->ulIdx = DevIOTimerStartId(pCtxChannel->usIdxTimer);

			DevIOScreenMsg(DEVIO_SCR_GREEN,"\n(%s)DevIOTimerStart ",
						pCtxChannel->achNameStateMachine);

		}

		if(!usError)
		{
			//ENVOI OK
			iEvt = DEVIO_STATEMACHINE_OK;

		}
		else
		{
			if(sDevioIEWit.bScreen)
				DevIOScreenMsg(DEVIO_SCR_RED,
						   "\nERROR [%s] fct DevIOLnkSend or DevIOTimerStart return(%d,%s)",
							pCtxChannel->achNameStateMachine,
							usError,
							DevIOStatus2Text(usError));

			iEvt = EVT_RECEIVE_TRAME_ERROR;	
			
		}
		
	}
	else
	{
		if(sDevioIEWit.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,
						   "\nERROR [%s] fct DevIOListGet return(%d,%s)",
							pCtxChannel->achNameStateMachine,
							usError,
							DevIOStatus2Text(usError));
		iEvt = EVT_RECEIVE_TRAME_ERROR;
	}
	
return(iEvt);
}


INT ActInQUEUE(PVOID pvData)
{
INT iEvt = DEVIO_STATEMACHINE_OK;
PWIT_CONTEXT_CHANNEL pCtxChannel;

	pCtxChannel = (PWIT_CONTEXT_CHANNEL) pvData;

	if(sDevioIEWit.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nActInQUEUE(%s)",
						pCtxChannel->achNameStateMachine);
	
return(iEvt);
}
INT ActGoToReady(PVOID pvData)
{
INT iEvt = DEVIO_STATEMACHINE_OK;
PWIT_CONTEXT_CHANNEL pCtxChannel;

	pCtxChannel = (PWIT_CONTEXT_CHANNEL) pvData;

	if(sDevioIEWit.bScreen)
		DevIOScreenMsg(DEVIO_SCR_RED,"\nActGoToReady(%s)",
						pCtxChannel->achNameStateMachine);
	
return(iEvt);
}
INT ActPourquoiPas(PVOID pvData)
{
INT iEvt = DEVIO_STATEMACHINE_OK;
PWIT_CONTEXT_CHANNEL pCtxChannel;

	pCtxChannel = (PWIT_CONTEXT_CHANNEL) pvData;

	if(sDevioIEWit.bScreen)
		DevIOScreenMsg(DEVIO_SCR_RED,"\nActPourquoiPas(%s)",
						pCtxChannel->achNameStateMachine);
	
return(iEvt);
}








INT ActTimeOutReceive(PVOID pvData)
{
INT iEvt;
PWIT_CONTEXT_CHANNEL pCtxChannel;
USHORT usError=DEVIO_OK;
ELT_CHANNEL_SEND strSendESCW06;
ELT_CHANNEL_SEND strSendIDENT;


	pCtxChannel = (PWIT_CONTEXT_CHANNEL) pvData;


	if(pCtxChannel->bESCW06)
	{
		if(sDevioIEWit.bScreen)
			DevIOScreenMsg(DEVIO_SCR_GREEN,"\nActTimeOutReceive(%s) expected for ESCW06",
					pCtxChannel->achNameStateMachine);
		
	}
	else if(pCtxChannel->bUnsollIdent)
	{
		if(sDevioIEWit.bScreen)
		DevIOScreenMsg(DEVIO_SCR_RED,"\nActTimeOutReceive(%s) for incoming IDENT",
						pCtxChannel->achNameStateMachine);
	
		// Ajout CF 15/06/07 on remet dans la file d'ENVOI pour faire une nouvelle tentative
		if(!pCtxChannel->bRetryIncomingIdent)
		{
			pCtxChannel->bRetryIncomingIdent = TRUE;

			if(!pCtxChannel->bIsTCPIP)
			{
				memset(&strSendESCW06,0,sizeof(ELT_CHANNEL_SEND));
				DevioWITEncodeESCW06(strSendESCW06.abyLPDUSend,&(strSendESCW06.usLenLPDUSend));
				memset(strSendESCW06.aucEquipmentAddress,0,DEVIO_LEN_ADDRESS_EQUIPMENT+1);
				strSendESCW06.ulTimeOut = 2000;
				strSendESCW06.bUnsollIdent = TRUE;
				//on met dans la file d'ENVOI
				usError = DevIOListSet(*(pCtxChannel->pulPileSEND),
									0,
									(ULONG) sizeof(ELT_CHANNEL_SEND),
									&strSendESCW06);
			}
			memset(&strSendIDENT,0,sizeof(ELT_CHANNEL_SEND));
			strSendIDENT.ulTimeOut = DEFAULT_TIMEOUT;
			memset(strSendIDENT.aucEquipmentAddress,0,DEVIO_LEN_ADDRESS_EQUIPMENT+1);
			// Ajout CF 12/08/07 on change la sequence
			strSendIDENT.usLenLPDUSend = pCtxChannel->usLenLPDUSend;
			strSendIDENT.bUnsollIdent = TRUE;
			memcpy(strSendIDENT.abyLPDUSend,pCtxChannel->abyLPDUSend,strSendIDENT.usLenLPDUSend);

			usError = DevIOListSet(*(pCtxChannel->pulPileSEND),
								0,
								(ULONG) sizeof(ELT_CHANNEL_SEND),
								&strSendIDENT); 
		}
		else
		{
			pCtxChannel->bRetryIncomingIdent = FALSE;
		}


	}
	else
	{
		DEVIO_WIT_RESPONSE sData;
		if(sDevioIEWit.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,"\nActTimeOutReceive(%s)",
							pCtxChannel->achNameStateMachine);

		/*usError = DevioWitFoundEqWithHandle(pCtxChannel->aucEquipmentAddress,&usIndiceEq);
		
		if(!usError)
		{
			if(pCtxEquip[usIndiceEq].usCurrentRetry < pCtxEquip[usIndiceEq].usMaxRetry)
			{
				//on claque un evenemnt timeout dans l'automate Eq
				pCtxEquip[usIndiceEq].usCurrentRetry++;
				MyAutomateAMoi(usIndiceEq,EVT_TIMEOUT);
			}
			else
			{
			
				//on a atteint le maximum de reprise sur cet equipement
				MyAutomateAMoi(usIndiceEq,EVT_MAX_RETRY);
			}
		}*/
		memset(&sData,0,sizeof(DEVIO_WIT_RESPONSE));
		strcpy(sData.aucEquipmentAddress,pCtxChannel->aucEquipmentAddress);		
		DevIOReqSendL((PSZ)sDevioIEWit.aucInternalName,DEVIO_RID_WIT_TIMEOUT,
								 &sData,sizeof(DEVIO_WIT_RESPONSE),	DEVIO_PRIORITY_HIGHT);
	}
	
	iEvt = DevioWITReturnTypeOfNextRequestCHANNEL(pCtxChannel);
return(iEvt);
}





// Fonction appelée sur expiration des TimeOut réponse.
VOID WITHandlerTimer(USHORT usIdxTimer,PVOID   pvCtxtTimer,ULONG ulIdx)
{
PWIT_CONTEXT_CHANNEL psContextChannel;
USHORT usIndiceChannel;

	EnterCriticalSection(&sChannelSection);
	usIndiceChannel = (USHORT) pvCtxtTimer;
	// on caste le contexte banalisé des Timer
	psContextChannel = &(pChannelContext[usIndiceChannel]);
	DevIOScreenMsg(DEVIO_SCR_GREEN,"\n(%s)WITHandlerTimer current idx[%d] callback idx[%d] ",
						psContextChannel->achNameStateMachine,
						psContextChannel->ulIdx,
						ulIdx);

	if(psContextChannel->ulIdx == ulIdx)
	{
		// on claque un evenemnt timeout dans l'automate channel
		MyChannelAutomateAMoi(psContextChannel,EVT_TIME_OUT_RECEIVE);
	}
	LeaveCriticalSection(&sChannelSection);
	
}


/***F0***********************************************************************
 *																			*
 *	 Nom Module/Sous Module : Protocole WIT									*
 *	 Nom Fonction			: CALL back pour tracer 'automate logiciel   	*
 *																			*
 ****************************************************************************/
VOID pfnDbgStartTransition2(PSZ pszStateMachineName,
												  PSZ  pszCurrentStateString,
												  PSZ  pszEventString,
												  PVOID pvApplicationCtx)
{
	DevIOScreenMsg(DEVIO_SCR_STATE_MACHINE2,"\n## WIT <%s> Current State <%s> Event <%s>",
													pszStateMachineName,
													pszCurrentStateString,
													pszEventString);
}

VOID pfnDbgFinalState2(PSZ pszStateMachineName,
												PSZ  pszFinalStateString,
												PSZ  pszCascadeEventString,
												PVOID pvApplicationCtx)
{
	DevIOScreenMsg(DEVIO_SCR_STATE_MACHINE2,"\n## WIT <%s> Final State <%s> Cascade <%s>",
													pszStateMachineName,
													pszFinalStateString,
													pszCascadeEventString);
}
/***F0***********************************************************************
 *																			*
 *	 Nom Module/Sous Module : Protocole WIT									*
 *	 Nom Fonction			: InitAutomatesChannel									*
 *																			*
 ****************************************************************************
 *																			*
 *	 Description	:  Initialisation des automates lecture et ecriture     *
 *																			*
 *																			*
 *	 Valeurs de retour :													*
 *		-INT	AUTOM_OK													*
 *																			*
 *	 Parametres d'appel :                                                   *
 *																			*
 *																			*
 ****F1**********************************************************************
 *																			*
 *	 Pseudo code de la fonction :											*
 *																			*
 ****F2**********************************************************************/
VOID	InitAutomatesChannel(USHORT	usCmp )
	{

	DevIOStateMachineSetup(	&(pChannelContext[usCmp].hStateMachine),
                			TransitionsChannel,
							MAX_ETATS_CHANNEL,
                			MAX_EVTS_CHANNEL,
							pChannelContext[usCmp].achNameStateMachine,
                			ATT_CHANNEL_READY,
                			&pChannelContext[usCmp]);
	if(sDevioIEWit.bScreen)
	{
		// automate en debug
		sprintf(pChannelContext[usCmp].achNameStateMachine,
				"STATE_MACHINE_CHANNEL_<%s|%s|%s>",
				pChannelContext[usCmp].aucChannelInterface,
				pChannelContext[usCmp].aucChannelAddress,
				pChannelContext[usCmp].aucCallAddress);
		
		DevIOScreenMsg(DEVIO_SCR_STATE_MACHINE2,"\n## WIT <%s> INIT", pChannelContext[usCmp].achNameStateMachine);

		DevIOStateMachineDebugOn(
						   &pChannelContext[usCmp].hStateMachine,
                           pszStateString2,  
                           pszEventString2,  
                           pfnDbgStartTransition2,
                           pfnDbgFinalState2);
	}
	
	}




USHORT DevioWitChannelFoundCtxChannel(PSZ pszChannelInterface,
											 PSZ pszChannelAddress,
											 PSZ pszEquipmentCallAddress,
											 PUSHORT pusIndiceChannel)
{
USHORT	usError=DEVIO_NOT_FOUND;
USHORT  usCmp=0;
	

	for(usCmp=0; usCmp < G_usNumberOfChannel;usCmp++)
	{
		if(pChannelContext[usCmp].bIsTCPIP)
		{
			if(	(strcmp(pChannelContext[usCmp].aucChannelInterface,pszChannelInterface)==0)&&
				(strcmp(pChannelContext[usCmp].aucChannelAddress,pszChannelAddress)==0)&&
				(strcmp(pChannelContext[usCmp].aucCallAddress,pszEquipmentCallAddress)==0)	)
			{

				// Ajout CF 22/11/07 pour faire une reprise à chaque fois 
				// et ne pas hériter des tentatives lors des appels précédents 
				// (cas ou ActTimeOutReceiveIDENT est appelé une seule fois!!)
				pChannelContext[usCmp].bRetryIncomingIdent = FALSE;
			
				usError = DEVIO_OK;
				break;
			}
		}
		else
		{
			if(	(strcmp(pChannelContext[usCmp].aucChannelInterface,pszChannelInterface)==0)&&
				(strcmp(pChannelContext[usCmp].aucChannelAddress,pszChannelAddress)==0))
			{

				// Ajout CF 22/11/07 pour faire une reprise à chaque fois 
				// et ne pas hériter des tentatives lors des appels précédents 
				// (cas ou ActTimeOutReceiveIDENT est appelé une seule fois!!)
				pChannelContext[usCmp].bRetryIncomingIdent = FALSE;
			
				usError = DEVIO_OK;
				break;
			}

		}
	}
	*pusIndiceChannel = usCmp;

return(usError);
}



USHORT DevioWitChannelFoundOrCreateCtxChannel(PSZ pszChannelInterface,
											 PSZ pszChannelAddress,
											 PSZ pszEquipmentCallAddress,
											 PSZ pszEquipmentAddress,
											 BOOL bIncoming,
											 PUSHORT pusIndiceChannel)
{
USHORT	usError=DEVIO_NOT_FOUND;
USHORT  usCmp=0;
CHAR    achIdentClean[DEVIO_LEN_ADDRESS_EQUIPMENT+1];
	cleanEndSpaceIdent(pszEquipmentAddress,achIdentClean,DEVIO_LEN_ADDRESS_EQUIPMENT+1);
	

	for(usCmp=0; usCmp < G_usNumberOfChannel;usCmp++)
	{
		if(pChannelContext[usCmp].bIsTCPIP)
		{
			if(	(strcmp(pChannelContext[usCmp].aucChannelInterface,pszChannelInterface)==0)&&
				(strcmp(pChannelContext[usCmp].aucChannelAddress,pszChannelAddress)==0) )
			{
				if((strcmp(pChannelContext[usCmp].aucCallAddress,pszEquipmentCallAddress)==0) && !bIncoming )
				{
						
					// Ajout CF 22/11/07 pour faire une reprise à chaque fois 
					// et ne pas hériter des tentatives lors des appels précédents 
					// (cas ou ActTimeOutReceiveIDENT est appelé une seule fois!!)
					pChannelContext[usCmp].bRetryIncomingIdent = FALSE;
			
					usError = DEVIO_OK;
					break;
				}
				else if((pChannelContext[usCmp].pListCallAddressForServerTCPIP) && bIncoming )
				{
					_PDEVIO_LIST_CAll_ADDRESS psListElt;
					psListElt = pChannelContext[usCmp].pListCallAddressForServerTCPIP;
					do
					{
						if(strcmp(achIdentClean,psListElt->aucEquipmentAddress)== 0)
						{
							// on a retrouvé cet equipement 
							
							usError = DEVIO_OK;
							break;
						}

						psListElt = psListElt->psNextElt;	
					}while(psListElt);
					if(usError == DEVIO_OK)
						break;
				}
			}
		}
		else
		{
			if(	(strcmp(pChannelContext[usCmp].aucChannelInterface,pszChannelInterface)==0)&&
				(strcmp(pChannelContext[usCmp].aucChannelAddress,pszChannelAddress)==0))
			{

				// Ajout CF 22/11/07 pour faire une reprise à chaque fois 
				// et ne pas hériter des tentatives lors des appels précédents 
				// (cas ou ActTimeOutReceiveIDENT est appelé une seule fois!!)
				pChannelContext[usCmp].bRetryIncomingIdent = FALSE;
			
				usError = DEVIO_OK;
				break;
			}

		}
	}

	if(usError)
	{
		if(pChannelContext == NULL)
			pChannelContext = (PWIT_CONTEXT_CHANNEL) DevIOMemAlloc(sizeof(WIT_CONTEXT_CHANNEL));
		else
		{
			
			pChannelContext = (PWIT_CONTEXT_CHANNEL) DevIOMemReAlloc(pChannelContext,(G_usNumberOfChannel+1)*sizeof(WIT_CONTEXT_CHANNEL));
			//chgt de contexte 
			if(pChannelContext)
			{
				USHORT usCmp2;
				for(usCmp2=0;usCmp2<G_usNumberOfChannel;usCmp2++)
				{

					DevIOStateMachineCtx(&(pChannelContext[usCmp2].hStateMachine), 
										TransitionsChannel,
										pChannelContext[usCmp2].achNameStateMachine,
										&pChannelContext[usCmp2]); 
				}
			}
			
		}

		if(pChannelContext)
		{
			usCmp = G_usNumberOfChannel;
			//on ne la pas trouver alors on le créé
			memset(&pChannelContext[usCmp],0,sizeof(WIT_CONTEXT_CHANNEL));
			sprintf(pChannelContext[usCmp].aucChannelInterface,"%s",
					pszChannelInterface);
			sprintf(pChannelContext[usCmp].aucChannelAddress,"%s",
					pszChannelAddress);
			sprintf(pChannelContext[usCmp].aucCallAddress,"%s",
					pszEquipmentCallAddress);

			if(strstr(pszEquipmentCallAddress, "-TCP"))
			{
				DevIOScreenMsg(DEVIO_SCR_BLACK,
								   "\nDevioWitChannelFoundOrCreateCtxChannel for a channel Server TCPIP");
				pChannelContext[usCmp].bIsTCPIP = TRUE;
			}
			else
			{
				pChannelContext[usCmp].bIsTCPIP = FALSE;
			}

			//juste pour le mutex de l'automate
			pChannelContext[usCmp].usIndiceChannel = usCmp;

			pChannelContext[usCmp].ulSizeBufferLPDUReceive = LEN_BUFFER_LPDU;

			pChannelContext[usCmp].pszLPDUReceive = DevIOMemAlloc(pChannelContext[usCmp].ulSizeBufferLPDUReceive+1000);


			pChannelContext[usCmp].pListCallAddressForServerTCPIP = 0;

			

			InitAutomatesChannel(usCmp);

			pChannelContext[usCmp].bRetryIncomingIdent = FALSE;

			pChannelContext[usCmp].pulPileSEND = (PULONG) DevIOMemAlloc(sizeof(ULONG));

			DevIOListAlloc(pChannelContext[usCmp].pulPileSEND,DEVIO_LIST_FIFO);
			// créer un TIMER utile au controle de flux de la réception des trames
			usError = DevIOTimerAlloc2(WITHandlerTimer, // fonction appelée sur expiration
								&pChannelContext[usCmp].usIdxTimer , // numéro de timer alloué
								(PVOID) usCmp); // context rappelé lors de l'appel à USHandlerTimer

			G_usNumberOfChannel++;
		}
		else
			usError = DEVIO_TOO_SMALL; 

	}
	*pusIndiceChannel = usCmp;

return(usError);
}

DWORD WINAPI WITHandlerEvtSend(LPVOID paramThread)
{
	USHORT usIndiceChannel= (USHORT) paramThread;
	EnterCriticalSection(&sChannelSection);
	MyChannelAutomateAMoi(&pChannelContext[usIndiceChannel],EVT_SEND);
	LeaveCriticalSection(&sChannelSection);
	return 0;
}
DWORD WINAPI WITHandlerEvtReceiveTrameError(LPVOID paramThread)
{
	USHORT usIndiceChannel= (USHORT) paramThread;
	EnterCriticalSection(&sChannelSection);
	MyChannelAutomateAMoi(&pChannelContext[usIndiceChannel],EVT_RECEIVE_TRAME_ERROR);
	LeaveCriticalSection(&sChannelSection);
	return 0;
}
DWORD WINAPI WITHandlerEvtReceive(LPVOID paramThread)
{
	USHORT usIndiceChannel= (USHORT) paramThread;
	EnterCriticalSection(&sChannelSection);
	MyChannelAutomateAMoi(&pChannelContext[usIndiceChannel],EVT_RECEIVE);
	LeaveCriticalSection(&sChannelSection);
	return 0;
}


USHORT DevioWitChannelSend(	PSZ pszChannelInterface,
							PSZ pszChannelAddress,
							PSZ pszEquipmentCallAddress,
							PSZ pszEquipmentAddress,
							ULONG  ulTimeOut,
							USHORT usLenLPDUSend,
							PBYTE  pbyLPDUSend,
							BOOL   bSequence,
							BOOL   bIncoming)
{
USHORT usError;
USHORT usIndiceChannel;
ELT_CHANNEL_SEND strSend;
ELT_CHANNEL_SEND strSendESCW06;

	EnterCriticalSection(&sChannelSection);
	usError = DevioWitChannelFoundOrCreateCtxChannel(pszChannelInterface,
											 pszChannelAddress,
											 pszEquipmentCallAddress,
											 pszEquipmentAddress,	
											 bIncoming,
											 &usIndiceChannel);
	LeaveCriticalSection(&sChannelSection);
	if(!usError)
	{
		EnterCriticalSection(&sChannelSection);
		DevIOScreenMsg(DEVIO_SCR_GREEN,
							   "\nDevioWitChannelSend channel %s%s for eq %s",
								pChannelContext[usIndiceChannel].aucChannelAddress,
								pChannelContext[usIndiceChannel].aucCallAddress,
								pszEquipmentAddress);

		if(bSequence)
		{
			memset(&strSendESCW06,0,sizeof(ELT_CHANNEL_SEND));
			DevioWITEncodeESCW06(strSendESCW06.abyLPDUSend,&(strSendESCW06.usLenLPDUSend));
			strcpy(strSendESCW06.aucEquipmentAddress,pszEquipmentAddress);
			strSendESCW06.bIncoming = bIncoming;
			sprintf(strSendESCW06.aucCallAddress,"%s",pszEquipmentCallAddress);
			if(pChannelContext[usIndiceChannel].bIsTCPIP)
				strSendESCW06.ulTimeOut = 1000;
			else
				strSendESCW06.ulTimeOut = 2000;

			usError = DevIOListSet(*(pChannelContext[usIndiceChannel].pulPileSEND),
									0,
									(ULONG) sizeof(ELT_CHANNEL_SEND),
									&strSendESCW06);

			if(!pChannelContext[usIndiceChannel].bIsTCPIP)
			{
				usError = DevIOListSet(*(pChannelContext[usIndiceChannel].pulPileSEND),
									0,
									(ULONG) sizeof(ELT_CHANNEL_SEND),
									&strSendESCW06);
			}
		}
		memset(&strSend,0,sizeof(ELT_CHANNEL_SEND));
		memcpy(strSend.abyLPDUSend,pbyLPDUSend,usLenLPDUSend);
		strSend.usLenLPDUSend = usLenLPDUSend;
		strSend.ulTimeOut = ulTimeOut;
		strcpy(strSend.aucEquipmentAddress,pszEquipmentAddress);
		strSend.bIncoming = bIncoming;
		sprintf(strSend.aucCallAddress,"%s",pszEquipmentCallAddress);
		strSend.bUnsollIdent = FALSE;
		
		//on met dans la file d'ENVOI
		usError = DevIOListSet(*(pChannelContext[usIndiceChannel].pulPileSEND),
								0,
								(ULONG) sizeof(ELT_CHANNEL_SEND),
								&strSend);

		if(!usError)
		{
			MyChannelAutomateAMoi(&pChannelContext[usIndiceChannel],EVT_SEND);
		}
		LeaveCriticalSection(&sChannelSection);

	}
	

return(usError);
}