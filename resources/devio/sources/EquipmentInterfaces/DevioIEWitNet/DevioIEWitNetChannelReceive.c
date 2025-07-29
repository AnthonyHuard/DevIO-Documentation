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
#include "DevIOCreateThread.h"

#include "DevioIEWitNet.h"


extern DEVIO_WIT_GLOBAL_INFOS sDevioIEWit;		  // context global de fonctionnement
extern PDEVIO_EQUIP_WIT       pCtxEquip;          //contexte par equipements
extern USHORT		G_NumberOfEquipment;		   //nombre d'équipements

extern volatile PWIT_CONTEXT_CHANNEL	pChannelContext;
extern USHORT G_usNumberOfChannel;


extern USHORT DevioWitFoundEqWithHandle(PSZ pszEquipmentAddress,PUSHORT pusIndiceEq);
extern VOID MyAutomateAMoi(USHORT usIndiceEq, INT iEvt); //PDEVIO_EQUIP_WIT pCtxEquip,
extern VOID MyChannelAutomateAMoi(PWIT_CONTEXT_CHANNEL pCtxChannel, INT iEvt);
extern USHORT DevioWitChannelFoundOrCreateCtxChannel(PSZ pszChannelInterface,
											 PSZ pszChannelAddress,
											 PSZ pszEquipmentCallAddress,
											 PSZ pszEquipmentAddress,
											 BOOL bIncoming,
											 PUSHORT usIndiceChannel);

extern USHORT DevioWitChannelFoundCtxChannel(PSZ pszChannelInterface,
											 PSZ pszChannelAddress,
											 PSZ pszEquipmentCallAddress,
											 PUSHORT usIndiceChannel);



extern VOID DevioWITEncodeDemIDENTforIncoming(PSZ pszPDUSend,PUSHORT usLenPDUSend);
extern VOID DevioWITEncodeESCW06(PSZ pszPDUSend,PUSHORT usLenPDUSend);





extern DWORD WINAPI WITHandlerEvtReceiveTrameError(LPVOID paramThread);
extern DWORD WINAPI WITHandlerEvtReceive(LPVOID paramThread);
extern DWORD WINAPI WITHandlerEvtSend(LPVOID paramThread);

extern CRITICAL_SECTION	sChannelSection;



//----------------------------------------------------------------------------
//    FONCTION :
//       WITVerifCheckSum()
//
//    DESCRIPTION :
//		calcul CRC
//
//    PARAMETRES:
//      USHORT : Lg de la trame.
//		PBYTE : pointeur sur la trame
//
//    CODE DE RETOUR :
//		CRC calculé
//
//----------------------------------------------------------------------------
BYTE WITVerifChecksum(USHORT LongueurChaine,PBYTE pChaine)
{
	USHORT i;
	USHORT Somme;
	BYTE byCrc16 = 0;


	Somme = 0x0000;
	for(i=0;i<LongueurChaine;i++)
	  Somme +=(USHORT)(pChaine[i]);

	byCrc16=(BYTE)((64-(Somme%64))+64);
	//Modif CF 17/10/06
	if (byCrc16 == 128) byCrc16 =64;

	return (byCrc16);
}

USHORT DevIOWitReturnEqAddrSend(PSZ pszData)
{
	USHORT usRet=0;
	PSZ pszFirstCote;
	PSZ pszSecondCote;

	pszFirstCote = strchr(pszData,'"');

	if(pszFirstCote)
	{
		if(strlen(pszFirstCote)>= 2)
		{
			pszSecondCote = strchr(&pszFirstCote[1],'"');
			if(pszSecondCote)
			{
				usRet = (pszSecondCote - pszFirstCote)+1;
			}
		}
	}

	return(usRet);
}



// Fonction de traitement des événement sur les canaux
VOID WITEventChannel(PSZ pszChannelInterfaceName, PDEVIO_SRV_SEND psReceiveData)
{
USHORT usCarTrame = 0;
USHORT usError,usIndCanal ;
BOOL bEmplacementCanalLibre = FALSE;
BOOL	bCheckSumOK = TRUE;
ELT_CHANNEL_SEND strSendIDENT;
ELT_CHANNEL_SEND strSendESCW06;
USHORT usCmp;

	// Attention si appel Entrant (reperer par le statut du canal a DEVIO_INCOMING_CALL)

	if(psReceiveData->sStatus.usChannel == DEVIO_INCOMING_CALL)
	{
		if(sDevioIEWit.bScreen)
			DevIOScreenMsg(DEVIO_SCR_GREEN,"\n->DEVIO_INCOMING_CALL IE[%s] CHANNEL[%s]",
						pszChannelInterfaceName,
						psReceiveData->aucChannelAddress);


		EnterCriticalSection(&sChannelSection);

		usError = DevioWitChannelFoundOrCreateCtxChannel(pszChannelInterfaceName,
											 psReceiveData->aucChannelAddress,
											 psReceiveData->aucEquipmentCallAddress,"",FALSE,
											 &usIndCanal);

		LeaveCriticalSection(&sChannelSection);

		if(!usError)
		{	
			EnterCriticalSection(&sChannelSection);
			sprintf(pChannelContext[usIndCanal].aucCallAddress,"%s",
									psReceiveData->aucEquipmentCallAddress);

			if(!pChannelContext[usIndCanal].bIsTCPIP)
			{
				memset(&strSendESCW06,0,sizeof(ELT_CHANNEL_SEND));
				DevioWITEncodeESCW06(strSendESCW06.abyLPDUSend,&(strSendESCW06.usLenLPDUSend));
				memset(strSendESCW06.aucEquipmentAddress,0,DEVIO_LEN_ADDRESS_EQUIPMENT+1);
				strSendESCW06.ulTimeOut = 2000;
				strSendESCW06.bUnsollIdent = TRUE;
				//on met dans la file d'ENVOI
				usError = DevIOListSet(*(pChannelContext[usIndCanal].pulPileSEND),
									0,
									(ULONG) sizeof(ELT_CHANNEL_SEND),
									&strSendESCW06);
				//on met dans la file d'ENVOI
				usError = DevIOListSet(*(pChannelContext[usIndCanal].pulPileSEND),
									0,
									(ULONG) sizeof(ELT_CHANNEL_SEND),
									&strSendESCW06);
			}
			// on a trouvé un contexte ou créé
			memset(&strSendIDENT,0,sizeof(ELT_CHANNEL_SEND));
			DevioWITEncodeDemIDENTforIncoming(strSendIDENT.abyLPDUSend,&(strSendIDENT.usLenLPDUSend));
			memset(strSendIDENT.aucEquipmentAddress,0,DEVIO_LEN_ADDRESS_EQUIPMENT+1);
			strSendIDENT.bUnsollIdent = TRUE;
			strSendIDENT.ulTimeOut = DEFAULT_TIMEOUT;
			//on met dans la file d'ENVOI
			usError = DevIOListSet(*(pChannelContext[usIndCanal].pulPileSEND),
								0,
								(ULONG) sizeof(ELT_CHANNEL_SEND),
								&strSendIDENT);			

			if(!usError)
			{
				MyChannelAutomateAMoi(&pChannelContext[usIndCanal],EVT_SEND);
			}
			LeaveCriticalSection(&sChannelSection);
		}
	}
	else if((psReceiveData->sStatus.usChannel == DEVIO_DISCONNECTION)||
			(psReceiveData->sStatus.usEquipment == DEVIO_DISCONNECTION)	)
	{
		PCHAR	pszToken;
		if(sDevioIEWit.bScreen)
			DevIOScreenMsg(DEVIO_SCR_GREEN,"\n->DEVIO_DISCONNECTION IC[%s] CHANNEL[%s] CALLADD[%s]",
						pszChannelInterfaceName,
						psReceiveData->aucChannelAddress,
						psReceiveData->aucEquipmentCallAddress);

		pszToken = strstr (psReceiveData->aucEquipmentCallAddress, "-TCP");
		if(pszToken)
			DevIOReqUnsollicitedCall(    sDevioIEWit.aucServerName,
									 DEVIO_RID_UNSOLLICITED_DISCONNECTION,
									 pszChannelInterfaceName,
									 psReceiveData->aucChannelAddress,
									 "",
									 psReceiveData->aucEquipmentCallAddress);
		else
			DevIOReqUnsollicitedCall(    sDevioIEWit.aucServerName,
									 DEVIO_RID_UNSOLLICITED_DISCONNECTION,
									 pszChannelInterfaceName,
									 psReceiveData->aucChannelAddress,
									 "",
									 "");
	}
//JR avec le modem muttitech pour le EASY j'ai des parity error en permanence
//mais la trame semble bonne!
// si j'ai des carractères pourquoi pas regarder 
// ce que raconte le modem?
	else if(	(psReceiveData->sStatus.usChannel == DEVIO_OK)||
				(psReceiveData->ulNumberOfByte)	)
	{
		
		EnterCriticalSection(&sChannelSection);

		usError = DevioWitChannelFoundCtxChannel( pszChannelInterfaceName,
												psReceiveData->aucChannelAddress,
												psReceiveData->aucEquipmentCallAddress,
												&usIndCanal);
		LeaveCriticalSection(&sChannelSection);

		if(!usError)
		{
			EnterCriticalSection(&sChannelSection);
			sprintf(pChannelContext[usIndCanal].aucCallAddress,"%s",
									psReceiveData->aucEquipmentCallAddress);
			LeaveCriticalSection(&sChannelSection);

			for(usCarTrame = 0;usCarTrame < psReceiveData->ulNumberOfByte;usCarTrame++ )
			{
				EnterCriticalSection(&sChannelSection);
				if(pChannelContext[usIndCanal].bESCW06 == TRUE)
				{
					if(sDevioIEWit.bScreen)
							DevIOScreenMsg(DEVIO_SCR_YELLOW,"\n->RECEIVE IC[%s] CHANNEL[%s] CALLADD[%s]: Receive unexpected FRAME",
											pszChannelInterfaceName,
											psReceiveData->aucChannelAddress,
											psReceiveData->aucEquipmentCallAddress);
					LeaveCriticalSection(&sChannelSection);

				}
				else if(pChannelContext[usIndCanal].bStartReponse == FALSE)
				{
					//si on a pas dectecté le debut de la trame
					pChannelContext[usIndCanal].usLenLPDUReceive = 0;
					if( (psReceiveData->abyFrame[usCarTrame] == pChannelContext[usIndCanal].abyLPDUSend[0])||
						(psReceiveData->abyFrame[usCarTrame] == 'S')||
						(psReceiveData->abyFrame[usCarTrame] == 's')	)
					{
						//restart timeout
						DevIOTimerRestart(pChannelContext[usIndCanal].usIdxTimer);
						pChannelContext[usIndCanal].ulIdx = DevIOTimerStartId(pChannelContext[usIndCanal].usIdxTimer);
						
						if(sDevioIEWit.bScreen)
							DevIOScreenMsg(DEVIO_SCR_YELLOW,"\n->RECEIVE IC[%s] CHANNEL[%s] CALLADD[%s]: STARTTRAME(%02x)",
											pszChannelInterfaceName,
											psReceiveData->aucChannelAddress,
											psReceiveData->aucEquipmentCallAddress,
											psReceiveData->abyFrame[usCarTrame]);

						pChannelContext[usIndCanal].bStartReponse = TRUE;
						pChannelContext[usIndCanal].pszLPDUReceive[pChannelContext[usIndCanal].usLenLPDUReceive] = psReceiveData->abyFrame[usCarTrame]; 
						pChannelContext[usIndCanal].usLenLPDUReceive++;

					}
					LeaveCriticalSection(&sChannelSection);
				}
				else
				{
					LeaveCriticalSection(&sChannelSection);
					//restart timeout
					if(usCarTrame == 0)
					{
						USHORT usLenEnteteEqInTrame=0;
						//JR 26 juin 2008, PB cas du force qui nous envoit un flux minitel						
// et L'on croit traiter une trame TRSII car on a reçu dans ce flux un debut de trame
// on reamorce le timer de la trame qui est quand meme utile pour les trames tres longues du WIT (histo) 	
						EnterCriticalSection(&sChannelSection);
						
						usLenEnteteEqInTrame = DevIOWitReturnEqAddrSend(pChannelContext[usIndCanal].abyLPDUSend);
						if(usLenEnteteEqInTrame)
						{
							if(pChannelContext[usIndCanal].usLenLPDUReceive >= usLenEnteteEqInTrame)
							{
								//on peut comparer le debut de la trame reçu avec le debut de la trame envoye
								if(strncmp(pChannelContext[usIndCanal].pszLPDUReceive,pChannelContext[usIndCanal].abyLPDUSend,usLenEnteteEqInTrame)==0)
								{
									//on est sur que le trame en cour est une reponse TRSII! on patiente donc 
									// en redémmarrant le timer
									DevIOTimerRestart(pChannelContext[usIndCanal].usIdxTimer);
									pChannelContext[usIndCanal].ulIdx = DevIOTimerStartId(pChannelContext[usIndCanal].usIdxTimer);
									
								}
							}
							else
							{
								DevIOTimerRestart(pChannelContext[usIndCanal].usIdxTimer);
								pChannelContext[usIndCanal].ulIdx = DevIOTimerStartId(pChannelContext[usIndCanal].usIdxTimer);
								
							}
						}
						else
						{
							DevIOTimerRestart(pChannelContext[usIndCanal].usIdxTimer);
							pChannelContext[usIndCanal].ulIdx = DevIOTimerStartId(pChannelContext[usIndCanal].usIdxTimer);
							
						}
						LeaveCriticalSection(&sChannelSection);
						
						
						
					}

					EnterCriticalSection(&sChannelSection);
					// securite 
					if(pChannelContext[usIndCanal].usLenLPDUReceive > (pChannelContext[usIndCanal].ulSizeBufferLPDUReceive - 1))
					{
						pChannelContext[usIndCanal].ulSizeBufferLPDUReceive += LEN_BUFFER_LPDU;

						pChannelContext[usIndCanal].pszLPDUReceive = DevIOMemReAlloc(pChannelContext[usIndCanal].pszLPDUReceive,
																					pChannelContext[usIndCanal].ulSizeBufferLPDUReceive);
					}
					LeaveCriticalSection(&sChannelSection);
					//si on a detecté lA FIN de la trame
					if((psReceiveData->abyFrame[usCarTrame] == sDevioIEWit.byEndCar )||
						(psReceiveData->abyFrame[usCarTrame] == CAR_CR )||	  // cas particulier rencontré chez VEOLIA certaines reponses de trace T sont reourné avec 	
						(psReceiveData->abyFrame[usCarTrame] == CAR_ETX)	) // le caractère de fin <0D><0A> tandis que le reste avec <03>!!!!!!!!!!!!
					{   //si dernier caractère
						// si calcul checksum 
						EnterCriticalSection(&sChannelSection);
						if(sDevioIEWit.bScreen)
							DevIOScreenMsg(DEVIO_SCR_YELLOW,"\n->RECEIVE IC[%s] CHANNEL[%s] CALLADD[%s]: STOPTRAME(%02h)",
											pszChannelInterfaceName,
											psReceiveData->aucChannelAddress,
											psReceiveData->aucEquipmentCallAddress,
											psReceiveData->abyFrame[usCarTrame]);

						// stop le timer
						DevIOTimerStop(pChannelContext[usIndCanal].usIdxTimer );
						DevIOScreenMsg(DEVIO_SCR_GREEN,"\n(%s)DevIOTimerStop ",
						pChannelContext[usIndCanal].achNameStateMachine);
						LeaveCriticalSection(&sChannelSection);
						if(sDevioIEWit.bChecksum )
						{
							EnterCriticalSection(&sChannelSection);
							// on le verifie
							if(pChannelContext[usIndCanal].pszLPDUReceive[pChannelContext[usIndCanal].usLenLPDUReceive - 1] == 
								WITVerifChecksum((USHORT)(pChannelContext[usIndCanal].usLenLPDUReceive - 1), (PBYTE)pChannelContext[usIndCanal].pszLPDUReceive))
							{
								bCheckSumOK = TRUE;
								
							}
							else
							{
								bCheckSumOK = FALSE;
								// @@ BG trace pour test
								DevIOScreenMsg(DEVIO_SCR_RED,"\n Checksum ERROR !!! ");
								// ajout CF pour sauvegarde de la trame
								/*DevIOScreenMsg(DEVIO_SCR_RED,"\nRECEIVE:");
								DevIOScreenMsg(DEVIO_SCR_RED,
													   "\nlg%d",
														sChannelContext[usIndCanal].usLenLPDUReceive);

								for(usCmp=0;usCmp<sChannelContext[usIndCanal].usLenLPDUReceive;usCmp++)
								{
									DevIOScreenMsg(DEVIO_SCR_RED,
													   "%c",
														sChannelContext[usIndCanal].pszLPDUReceive[usCmp]);
								}
								*/

							}
							LeaveCriticalSection(&sChannelSection);
						}
						if(bCheckSumOK)
						{
							CHAR aucStatutFrameErrorCheksum[255];
							// on stocke le caract de fin
							EnterCriticalSection(&sChannelSection);
							pChannelContext[usIndCanal].pszLPDUReceive[pChannelContext[usIndCanal].usLenLPDUReceive] = psReceiveData->abyFrame[usCarTrame];
							pChannelContext[usIndCanal].usLenLPDUReceive++;

							// il faut traiter la trame reçue
							if(sDevioIEWit.bScreen)
							{
								DevIOScreenMsg(DEVIO_SCR_GREEN,"\nRECEIVE:");
								for(usCmp=0;usCmp<pChannelContext[usIndCanal].usLenLPDUReceive;usCmp++)
								{
									DevIOScreenMsg(DEVIO_SCR_GREEN,
													   "%02x",
														pChannelContext[usIndCanal].pszLPDUReceive[usCmp]);
								}
							}
							LeaveCriticalSection(&sChannelSection);
							///on debloque
							sprintf(aucStatutFrameErrorCheksum,"%s%c%d",WIT_STATUT,sDevioIEWit.bySeparator,130);

							EnterCriticalSection(&sChannelSection);
							if(strstr(pChannelContext[usIndCanal].pszLPDUReceive ,aucStatutFrameErrorCheksum)) // 1er champ	
								MyChannelAutomateAMoi(&pChannelContext[usIndCanal],EVT_RECEIVE_TRAME_ERROR);			
							else
								MyChannelAutomateAMoi(&pChannelContext[usIndCanal],EVT_RECEIVE);	
					
							pChannelContext[usIndCanal].bStartReponse = FALSE;
							LeaveCriticalSection(&sChannelSection);

						}
						else
						{
							
							EnterCriticalSection(&sChannelSection);
							//pour ne pas bloquer!
							MyChannelAutomateAMoi(&pChannelContext[usIndCanal],EVT_RECEIVE_TRAME_ERROR);
							//si on a pas dectecté le debut de la trame
							pChannelContext[usIndCanal].usLenLPDUReceive = 0;
							pChannelContext[usIndCanal].bStartReponse = FALSE;
							LeaveCriticalSection(&sChannelSection);

							// erreur de checksum
							usError = DEVIO_CHECKSUM_ERROR;
						}
					}
					else
					{
						EnterCriticalSection(&sChannelSection);
						// on stocke le caract
						pChannelContext[usIndCanal].pszLPDUReceive[pChannelContext[usIndCanal].usLenLPDUReceive] = psReceiveData->abyFrame[usCarTrame];
						pChannelContext[usIndCanal].usLenLPDUReceive++;
						LeaveCriticalSection(&sChannelSection);
					}
					
				}
			
			}

		}
	}

}
//THREAD de reception des interfaces canaux
DWORD WINAPI WITHandlerEventChannel(LPVOID unused)
{
BOOL bFin = FALSE;
USHORT usErreur = DEVIO_BAD_PARAMETERS;	// par défaut : simul pas d'arguments
UCHAR  pszSource[DEVIO_NAME_LAYER+1];	// émetteur de la requête
USHORT usRid;							// identifiant de la requête.
ULONG ulLength;						// longueur de la requête
USHORT usPriority;						// priorité de la requête
ULONG  ulId	;							// Identifiant unique de la requete.	
PVOID  pRequest;						// pointeur sur les requêtes reçues.
PSZ pszName = NULL;						// Nom de la boite d'attente de la reponse du CI

	do
	{
		pszName = DevIOGetNameMbxEvent(sDevioIEWit.aucInternalName);
		usErreur = DevIOReqWaitL(pszName,pszSource,&usRid,&ulLength,&usPriority,&ulId,
								DEVIO_REQUEST_WAIT);


		if (usErreur == DEVIO_OK)
		{
			// on alloue la taille
			pRequest = DevIOMemAlloc((ULONG)ulLength);

			if(pRequest)
			{
				// une requête reçue: on la lit
				usErreur = DevIOReqReceiveIdL(pszName,pszSource,&usRid,pRequest,
													&ulLength,&usPriority,ulId);
				if(!usErreur)
				{
					// on traite la demande.
					switch(usRid)
					{
						case DEVIO_RID_EVENT_CHANNEL :
							//DevIOScreenMsg(DEVIO_SCR_BLUE,"\n Receive Event on Channel" );
							WITEventChannel(pszSource,pRequest);
							break;
						default:
							break;
					}
						
				}
				DevIOMemFree(pRequest);
			}
		}

	}while( 1 );

	return 0;
}