//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 01 69 18 73 00				                  |
//                      Fax:   01 69 07 85 53					              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2004					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------
/******************************************************************************/
/**																		     **/
/** FILE NAME: DEVIOIEDLLXIPStateMachine.c				V1.0				 **/	
/**																		     **/
/**   COMMENTS:															     **/
/**																		     **/
/**   Fichier couches Liaison / réseau XIP)				 					 **/
/**																			 **/
/**		Automate et actions associé à la fonction XIP						 **/

/**		Serveur DevIO 
/**		-------------------------------									     
/**		IE DevIO : DevIOIEUNI_TE.exe
/**		-------------------------------
/**		IEDLL :    DevIOIEDLLXIP.dll 
/**		-------------------------------
/**		IC DevIO :
/**																		     **/
/**																			 **/
/**		WINDOWS :		DEVIOIEDLLXIP (.lib)	(.DLL)						 **/
/**																		     **/
/**   REFERENCES  :														     **/
/**																		     **/
/** (c) Technilog - Gif Sur Yvette -							2005		 **/
/**--------------------------------------------------------------------------**/																	
/**	Historicals Informations :												 **/
/**																	 		 **/
/******************************************************************************/

#include "windows.h"		// include standard WINDOWS

#include "devio.h"		// include API DevIO : pour application et IE, IC
#include "deviokit.h"	// include propre au IE et IC : interface entre les couches serveur, IE, IC


#include "DevIOIEDLLUtw.h"
#include "DevIODLLXIP.h"
#include "DevIODLLXIPAddress.h"

#include "servren.h"
#include "serv.h"		// apiric pour portages éventuels

#define UTW_NB_POLLING_MASTER_ALIVE			3
#define UTW_NB_POLLING_WITHOUT_RESPONSE		10
USHORT usComptagePolling;	// pour surveillance du maître

// Définition de l'automate associé à la communication du maître (liaison - réseau) avec un équipement
// esclave


// définition des états de l'automate
enum UTW_STATE{
	ETAT_NEUTRE,			// rien en cours, en attente de POLLING du maître
	ETAT_WAIT_ACK,			// en attente de l'acquiitement du Maître
	MAX_ETAT
};

DEVIO_STATEMACHINE_TRANSITIONS sUtwSlaveTransitions[MAX_ETAT*MAX_EVTS] = {
	//Etat de départ : ETAT_NEUTRE											Evénement:				Cascade
	{ETAT_WAIT_ACK,						ActPolling			},				//  EVTS_POLLING		(INHIBIT)
	{ETAT_NEUTRE,						ActInattendu		},				//  EVTS_ACK
	{ETAT_NEUTRE,						ActInattendu		},				//  EVTS_NACK
	{ETAT_NEUTRE,						ActAcqSelecting		},				//  EVTS_LPDU_OK
	{ETAT_NEUTRE,						ActNackSelecting	},				//  EVTS_LPDU_ERROR
	{ETAT_NEUTRE,						ActInattendu		},				//  EVTS_SILENCE
	{ETAT_NEUTRE,						ActInattendu		},				//  EVTS_RETRY_POLL
	{ETAT_NEUTRE,						ActInattendu		},				//  EVTS_INDEFINI
	{ETAT_NEUTRE,						ActInattendu		},				//  EVTS_MAX_RETRY
	{ETAT_NEUTRE,						ActInattendu		},				//  EVTS_DISCONNECT
	{ETAT_NEUTRE,						ActMasterFailure	},				//  EVTS_MASTER_FAILURE

	//Etat de départ : ETAT_WAIT_ACK										Evénement:				cascade
	{ETAT_WAIT_ACK,						ActInattendu		},				//  EVTS_POLLING
	{ETAT_NEUTRE,						ActPDUPollingSend	},				//  EVTS_ACK					
	{ETAT_NEUTRE,						ActRetry			},				//  EVTS_NACK			EVTS_MAX_RETRY
	{ETAT_WAIT_ACK,						ActInattendu		},				//  EVTS_LPDU
	{ETAT_WAIT_ACK,						ActInattendu		},				//  EVTS_LPDU_ERROR	   
	{ETAT_WAIT_ACK,						ActRetrySil			},				//  EVTS_SILENCE			EVTS_MAX_RETRY
	{ETAT_WAIT_ACK,						ActRetryPoll		},				//  EVTS_RETRY_POLL
	{ETAT_NEUTRE,						ActRetry			},				//  EVTS_INDEFINI		EVTS_MAX_RETRY
	{ETAT_NEUTRE,						ActMaxRetryPolling	},				//  EVTS_MAX_RETRY
	{ETAT_NEUTRE,						ActDeconnecte		},				//  EVTS_DISCONNECT
	{ETAT_NEUTRE,						ActMasterFailure	},				//  EVTS_MASTER_FAILURE

};

// Notifie au serveur DEvIO le status de l'équipement en cours de communication sur un canal donné

VOID UTWNotifyCurrentEquipmentStatus(PUTW_CONTEXT_CHANNEL psContextChannel, USHORT usStatus)
{
	UTWNotifyEquipmentStatus(psContextChannel->asEquipmentContext[psContextChannel->byUTWCurrentAdrLiaison].aucName,
						psContextChannel->asEquipmentContext[psContextChannel->byUTWCurrentAdrLiaison].hObjectHandle,
						usStatus);
}


// Fonction associé à la réception d'un polling

INT ActPolling(PVOID pvApplicationCtx)
{
INT		 iEvtCascade = DEVIO_STATEMACHINE_INHIBIT; // par défaut l'automate reste au NEUTRE
USHORT	 usErreur;							 // de la table de transition.
PUTW_CONTEXT_CHANNEL psContextChannel;
BYTE	 abyLPDUSend[LEN_BUFFER_LPDU+1];
UCHAR	 aucEquipementParam[DEVIO_LEN_PARAMETERS+1];
USHORT	 usLenOffSetReq = 0;
PCHAR	 pcStr;

	memset(abyLPDUSend,0,sizeof(abyLPDUSend));

	// on caste le contexte banalisé des actions automates 
	psContextChannel = (PUTW_CONTEXT_CHANNEL)pvApplicationCtx;

	// Doit on répondre au polling
	if(psContextChannel->asEquipmentContext[psContextChannel->byUTWCurrentAdrLiaison].bCnx)
	{
		// oui cet esclave est connecté donc supporté par l'IE

		// a-t-on des données à émettre :
		
		// si des sélecting à faire sur cet équipement, on les fait un à un, sous réserve d'une
		// régulation du nombre de sélecting en attente à un instant donné.
/*		psContextChannel->psCurrentSelecting = 
			UTWSelectingPermission(
				psContextChannel->asEquipmentContext[psContextChannel->byUTWCurrentAdrLiaison].psQueueSelecting,
				psContextChannel->asEquipmentContext[psContextChannel->byUTWCurrentAdrLiaison].usMaxSelecting);
*/		
		if(psContextChannel->psCurrentSelecting)
		{

			//Creation du type de trame envoyé
			UTWFillNPDUType(abyLPDUSend,
							  psContextChannel->asEquipmentContext[psContextChannel->byUTWCurrentAdrLiaison].aucEquipmentParam);
			
			// on crée l'adresse du NPDU (niveau adressage complet réseau)
			// la fonction retourne le numéro de PORTE calculé : ce numéro est utilisé pour association
			// des requêtes et réponses aux requêtes.
			UTWFillAddrStatNetGate (abyLPDUSend, &usLenOffSetReq,
				 psContextChannel->asEquipmentContext[psContextChannel->byUTWCurrentAdrLiaison].aucEquipmentAddress, 
				psContextChannel->asEquipmentContext[psContextChannel->byUTWCurrentAdrLiaison].aucEquipmentParam,
				psContextChannel->psCurrentSelecting->byIdQuestionReponse) ; 
			
			memset(aucEquipementParam, 0, DEVIO_LEN_ADDRESS_EQUIPMENT);
			memcpy(aucEquipementParam, psContextChannel->asEquipmentContext[psContextChannel->byUTWCurrentAdrLiaison].aucEquipmentAddress, DEVIO_LEN_ADDRESS_EQUIPMENT);
			
			//Si version V2
		 	if(pcStr = strstr(aucEquipementParam,UTW_PREFIXE_CONF_V2))
		 	{
			   //id V2
			   abyLPDUSend[XIP_LPDU_LEN + usLenOffSetReq] = UTE_V2;
			   //transaction code
			   abyLPDUSend[XIP_LPDU_LEN + usLenOffSetReq + 1] = 39;
			   //id requete
			   abyLPDUSend[XIP_LPDU_LEN + usLenOffSetReq + 1] = psContextChannel->psCurrentSelecting->aucPDU[0];

			   // initialisation des données à emettre, crées par la couche UNI-TE supérieure
			   memcpy(&abyLPDUSend[UTW_NPDU_OFFSET_REQ],
			   		&psContextChannel->psCurrentSelecting->aucPDU[0],
			   		psContextChannel->psCurrentSelecting->usPDULen);

			   usLenOffSetReq+=2;
		 	}
			else
			{
			   // initialisation des données à emettre, crées par la couche UNI-TE supérieure
			   memcpy(&abyLPDUSend[UTW_NPDU_OFFSET_REQ],
			   		&psContextChannel->psCurrentSelecting->aucPDU[0],
			   		psContextChannel->psCurrentSelecting->usPDULen);
			}

			//***%MODIF Modifier la taille envoyé
			// taille des DATA dans le LPDU, avant bourrage des DLE, intégrant l'adressage réseau
			abyLPDUSend[XIP_LPDU_OFFSET_LEN_DATA+1] = 
									((BYTE)psContextChannel->psCurrentSelecting->usPDULen 
									+ (XIP_LPDU_LEN + usLenOffSetReq))-XIP_LPD_OFFSET_TYPE;//(UTW_NPDU_OFFSET_REQ - UTW_NPDU_OFFSET_TYPE );  

			// finaliser la trame en placant les DLE de transparences. pas de calcul du bcc !
			// obtenir la taille des données..
			psContextChannel->usLenLPDUSend = UTWDLEAndBCC(abyLPDUSend,psContextChannel->abyLPDUSend) ;  
			
			psContextChannel->usLenLPDUReceive = 0 ; // zéro octets reçus

			psContextChannel->usRetryCounter = 0 ;	// première reprise

			//Emission complete vers la couche canal (RS232 ou TAPI ?)
			usErreur = DevIOLnkSend(psContextChannel->aucChannelInterface,		// IC
										psContextChannel->aucChannelAddress,// canal
										"",
										DEVIO_RID_SEND_WITH_NO_ACK,		 // on n'a pas besoin
																		 // de requête d'acquittement 
										psContextChannel->usLenLPDUSend, // longueur des data
										psContextChannel->abyLPDUSend, // Data a transmettre
										0L);
			if(!usErreur)
			{
				// utiliser le timer associé au canal, avec le temps de réponse ACK NACK configuré pour
				// l'équipement
				// on le démarre après la transmission car il y a probablement un temps de traitement 
				// par la couche canal et le timeout peut être petit...
				usErreur = DevIOTimerStart(psContextChannel->usIdxTimer,
							FALSE, // non périodique
							psContextChannel->asEquipmentContext[psContextChannel->byUTWCurrentAdrLiaison].ulTimeout);

				if(!usErreur)
				{
				   // on cascade avec l'événement indiquant qu'une trame a été émise.
				  iEvtCascade = DEVIO_STATEMACHINE_OK;
				  //iEvtCascade = EVTS_ACK;
				}
			}
		}
	}

return(iEvtCascade);
}

// on a émis un PDU lors d'une demande de polling : on va attendre l'acquittement
INT ActSendData(PVOID pvApplicationCtx) 
{
INT iEvtCascade = DEVIO_STATEMACHINE_OK; // par défaut l'automate évolue en fonction
											 // de la table de transition.

return(iEvtCascade);
}


INT ActInattendu(PVOID pvApplicationCtx) // événement inattendu (et normalement impossible !)
{
INT iEvtCascade = DEVIO_STATEMACHINE_OK; // par défaut l'automate évolue en fonction de la table
PUTW_CONTEXT_CHANNEL psContextChannel;

	// on caste le contexte banalisé des actions automates 
	psContextChannel = (PUTW_CONTEXT_CHANNEL)pvApplicationCtx;

return(iEvtCascade);
}

INT ActAcqSelecting(PVOID pvApplicationCtx) // réception d'un trame de "selecting" correcte issue du maître
{
INT iEvtCascade = DEVIO_STATEMACHINE_OK; // par défaut l'automate évolue en fonction
PUTW_CONTEXT_CHANNEL psContextChannel;
PDEVIOIEDLLSENDRECEIVE psRequestSelecting ;	 // sélecting en attente pour l'équipement
DEVIOIEDLLSENDRECEIVE sUnsollicitedRequest;		
_DEVIO_STATUS sStatus;
USHORT usTaille=0;

	// on caste le contexte banalisé des actions automates 
	psContextChannel = (PUTW_CONTEXT_CHANNEL)pvApplicationCtx;


	// on teste le numéro de PORTE : ce dernier placé lors du sélecting (question)
	// permet de faire l'association entre les requêtes et les réponses aux requêtes
	// il se peut bien sur que le distant cause sans qu'on lui ai demandé quelque chose...
	
	// pas d'erreurs de communication a signaler
	memset(&sStatus,0,sizeof(sStatus) );

	psRequestSelecting = UTWApplicationReponseRequest(psContextChannel,sStatus );

	if(psRequestSelecting == NULL)
	{
		// pour faire propre en debug
		memset(&sUnsollicitedRequest,0,sizeof(sUnsollicitedRequest));

		// on n'a pas trouvé de question en regard de cette réponse => c'est pas une réponse
		// mais une demande de l'équipement => on la fournie à la couche supérieure
		strcpy(sUnsollicitedRequest.aucEquipmentAddress,
			psContextChannel->asEquipmentContext[psContextChannel->byUTWCurrentAdrLiaison].aucEquipmentAddress);
		strcpy(sUnsollicitedRequest.aucEquipmentParameters,"");

		// identifier le canal pour la couche supérieure
		strcpy(sUnsollicitedRequest.aucChannelInterface,psContextChannel->aucChannelInterface);
		strcpy(sUnsollicitedRequest.aucChannelAddress,psContextChannel->aucChannelAddress);

		sUnsollicitedRequest.bProcess = FALSE ;
		// recopier l'ID mis dans le champs GATE d'adressage réseau pour associéation 
		// question / réponse
		sUnsollicitedRequest.byIdQuestionReponse =  psContextChannel->abyLPDUReceive[XIP_LPDU_OFFSET_SENDER_ADDR + 1] & 0x0f;//UTW_NPDU_OFFSET_GATE];
		sUnsollicitedRequest.byCodeRequete = 0 ;
		sUnsollicitedRequest.pNext = NULL ;
		sUnsollicitedRequest.psServerDevIORequest = NULL ;
		sUnsollicitedRequest.usRid = DEVIO_RID_UNSOLLICITED_READ ;
		
		//%MODIF Retirer les Adr en fonction du niveau d'adressage
		// on ne communique pas l'entete, les adresses réseaux ni le BCC.. à la couche UNI-TE
		XIPRetirerAdr(psContextChannel->abyLPDUReceive,
					 psContextChannel->asEquipmentContext[psContextChannel->byUTWCurrentAdrLiaison].aucEquipmentParam,
					 &usTaille);

		if(usTaille != 0 )
		{
	  		memcpy(sUnsollicitedRequest.aucPDU,
				  		&psContextChannel->abyLPDUReceive[usTaille],    // DATA application
				  		psContextChannel->usLenLPDUReceive - usTaille); // longueur des DATA application					

	  		sUnsollicitedRequest.usPDULen = psContextChannel->usLenLPDUReceive - psContextChannel->usLenOffSetReq;//UTW_NPDU_OFFSET_REQ;// longueur des DATA application	
	  		
	  		// pour la couche supérieure
	  		pUTWApplicationReceive(&sUnsollicitedRequest);
		}
		 else
		 {
			//Erreur
		 }
	}

	// RAZ des contextes d'émission réception
	psContextChannel->usLenLPDUReceive = 0 ;
	psContextChannel->usLenLPDUSend = 0 ;

return(iEvtCascade);
}

INT ActNackSelecting(PVOID pvApplicationCtx) // réception d'un trame de "selecting" correcte issue du maître
{
INT iEvtCascade = DEVIO_STATEMACHINE_OK; // par défaut l'automate évolue en fonction
PUTW_CONTEXT_CHANNEL psContextChannel;
USHORT usErreur;
BYTE byAck;

	// on caste le contexte banalisé des actions automates 
	psContextChannel = (PUTW_CONTEXT_CHANNEL)pvApplicationCtx;

	// on acquitte l'équipement avec un ack, s'il ne s'agit pas d'une diffusion
	if(psContextChannel->byUTWCurrentAdrLiaison != UTW_ADR_LIAISON_DIFFUSION)
	{
		byAck = NACK ;

		usErreur = DevIOLnkSend(psContextChannel->aucChannelInterface,		// IC
											psContextChannel->aucChannelAddress,// canal
											"",
											DEVIO_RID_SEND_WITH_NO_ACK,		 // on n'a pas besoin
																			 // de requête d'acquittement 
											1, // longueur des data
											&byAck, // Data a transmettre
											0L);
	}

	// RAZ des contextes d'émission réception
	psContextChannel->usLenLPDUReceive = 0 ;
	psContextChannel->usLenLPDUSend = 0 ;


return(iEvtCascade);
}

// Fonction associée à la gestion des reprises des émissions de la dernire LPDU émise
// Si toute les reprises ont été consommées, la fonction cascade lévénement EVTS_MAX_REPRISE et
// l'échange du selecting en attente  sera estimé infructueux (cf ActMaxRetry().

INT ActRetry(PVOID pvApplicationCtx)	// reprise de la dernière séquence
{
INT iEvtCascade = DEVIO_STATEMACHINE_OK; // par défaut l'automate évolue en fonction
PUTW_CONTEXT_CHANNEL psContextChannel;

	// on caste le contexte banalisé des actions automates 
	psContextChannel = (PUTW_CONTEXT_CHANNEL)pvApplicationCtx;

	// stopper le timer associé au canal, dans le cas ou l'erreur n'est pas une extiration du temps 
	// de réponse... exemple : NACK
	DevIOTimerStop(psContextChannel->usIdxTimer);

	// l'équipement est un peu dur d'oreille...
	// incrémenter le compteur de reprises
	psContextChannel->usRetryCounter += 1 ;

	if(psContextChannel->usRetryCounter > 
		psContextChannel->asEquipmentContext[psContextChannel->byUTWCurrentAdrLiaison].usMaxRetry)
	{
		// on cascade sur l'action ActMaxRetry.
		iEvtCascade = EVTS_MAX_RETRY ;
	}

	// RAZ des contextes d'émission réception
	psContextChannel->usLenLPDUReceive = 0 ;
	psContextChannel->usLenLPDUSend = 0 ;

return(iEvtCascade);
}

INT ActRetrySil(PVOID pvApplicationCtx)
{
INT iEvtCascade = EVTS_RETRY_POLL; // par défaut l'automate évolue en fonction
PUTW_CONTEXT_CHANNEL psContextChannel;

	// on caste le contexte banalisé des actions automates 
	psContextChannel = (PUTW_CONTEXT_CHANNEL)pvApplicationCtx;

//	DevIOTimerStop(psContextChannel->usIdxTimer);

	// l'équipement est un peu dur d'oreille...
	// incrémenter le compteur de reprises
	psContextChannel->usRetryCounter += 1 ;

	if(psContextChannel->usRetryCounter > 
		psContextChannel->asEquipmentContext[psContextChannel->byUTWCurrentAdrLiaison].usMaxRetry)
	{
		// on cascade sur l'action ActMaxRetry.
		iEvtCascade = EVTS_MAX_RETRY ;

		// RAZ des contextes d'émission réception
		psContextChannel->usLenLPDUReceive = 0 ;
		psContextChannel->usLenLPDUSend = 0 ;
	}

return(iEvtCascade);
}

INT ActRetryPoll(PVOID pvApplicationCtx)
{
INT iEvtCascade = DEVIO_STATEMACHINE_OK;
PUTW_CONTEXT_CHANNEL psContextChannel;
USHORT usErreur;

	// on caste le contexte banalisé des actions automates 
	psContextChannel = (PUTW_CONTEXT_CHANNEL)pvApplicationCtx;

	// Doit on répondre au polling
	if(psContextChannel->asEquipmentContext[psContextChannel->byUTWCurrentAdrLiaison].bCnx)
	{
//		DevIOTimerStop(psContextChannel->usIdxTimer);

		//Emission complete vers la couche canal (RS232 ou TAPI ?)
		usErreur = DevIOLnkSend(psContextChannel->aucChannelInterface,		// IC
									psContextChannel->aucChannelAddress,// canal
									"",
									DEVIO_RID_SEND_WITH_NO_ACK,		 // on n'a pas besoin
																	 // de requête d'acquittement 
									psContextChannel->usLenLPDUSend, // longueur des data
									psContextChannel->abyLPDUSend, // Data a transmettre
									0L);
		if(!usErreur)
		{
			// utiliser le timer associé au canal
			usErreur = DevIOTimerStart(psContextChannel->usIdxTimer,
						FALSE, // non périodique
						psContextChannel->asEquipmentContext[psContextChannel->byUTWCurrentAdrLiaison].ulTimeout);

			if(!usErreur)
			{
			  iEvtCascade = DEVIO_STATEMACHINE_OK;
			}
		}
	}

return(iEvtCascade);
}

// fonction associée à la consommation de toutes les reprises de communication sur le LDPU
// Le selecting en attente est estimé comme non transférable.
INT ActMaxRetryPolling(PVOID pvApplicationCtx)	// toutes les reprises consommées;
{
INT iEvtCascade = DEVIO_STATEMACHINE_OK; // par défaut l'automate évolue en fonction
PUTW_CONTEXT_CHANNEL psContextChannel;
_DEVIO_STATUS sStatus;

	// on caste le contexte banalisé des actions automates 
	psContextChannel = (PUTW_CONTEXT_CHANNEL)pvApplicationCtx;

//	DevIOTimerStop(psContextChannel->usIdxTimer);
	// on notifie à la couche supérieure que le sélecting en cours n'est pas passé.
	// on libère le sélecting

	// erreurs de communication a signaler
	memset(&sStatus,0,sizeof(sStatus) );
	sStatus.usEquipment = psContextChannel->usLastError ;

	UTWApplicationReponseRequest(psContextChannel,sStatus);

	// plus de sélecting en cours
	psContextChannel->psCurrentSelecting = NULL ;

	// RAZ des contextes d'émission réception
	psContextChannel->usLenLPDUReceive = 0 ;
	psContextChannel->usLenLPDUSend = 0 ;


return(iEvtCascade);
}

// Le selecting en attente est transféré
INT ActPDUPollingSend(PVOID pvApplicationCtx)	// toutes les reprises consommées;
{
INT iEvtCascade = DEVIO_STATEMACHINE_OK; // par défaut l'automate évolue en fonction
PUTW_CONTEXT_CHANNEL psContextChannel;
_DEVIO_STATUS sStatus;

	// on caste le contexte banalisé des actions automates 
	psContextChannel = (PUTW_CONTEXT_CHANNEL)pvApplicationCtx;

	// on notifie à la couche supérieure que le sélecting en cours n'est pas passé.
	// on libère le sélecting

	// erreurs de communication a signaler : pas d'erreur
	memset(&sStatus,0,sizeof(sStatus) );

	UTWApplicationReponseRequest(psContextChannel,sStatus);

	// plus de sélecting en cours
	psContextChannel->psCurrentSelecting = NULL ;

	// RAZ des contextes d'émission réception
	psContextChannel->usLenLPDUReceive = 0 ;
	psContextChannel->usLenLPDUSend = 0 ;


return(iEvtCascade);
}

INT ActDeconnecte(PVOID pvApplicationCtx)	// reprise de la dernière séquence
{
INT iEvtCascade = DEVIO_STATEMACHINE_OK; // par défaut l'automate évolue en fonction
PUTW_CONTEXT_CHANNEL psContextChannel;

	// on caste le contexte banalisé des actions automates 
	psContextChannel = (PUTW_CONTEXT_CHANNEL)pvApplicationCtx;

	// RAZ des contextes d'émission réception
	psContextChannel->usLenLPDUReceive = 0 ;
	psContextChannel->usLenLPDUSend = 0 ;

return(iEvtCascade);
}

INT ActMasterFailure(PVOID pvApplicationCtx)	// perte du maître
{
INT iEvtCascade = DEVIO_STATEMACHINE_OK; // par défaut l'automate évolue en fonction
PUTW_CONTEXT_CHANNEL psContextChannel;
_DEVIO_STATUS sStatus;
USHORT usCmp;

	// on caste le contexte banalisé des actions automates 
	psContextChannel = (PUTW_CONTEXT_CHANNEL)pvApplicationCtx;

	// on notifie à la couche supérieure que le sélecting en cours n'est pas passé.
	// on libère le sélecting

	// erreurs de communication a signaler
	memset(&sStatus,0,sizeof(sStatus) );
	sStatus.usEquipment = DEVIO_NOT_READY ;

	for(usCmp = 0 ; usCmp < UTW_MAX_ADR_LIAISON ; usCmp++)
	{
		// disparition du grand mâitre !!
		if(psContextChannel->asEquipmentContext[usCmp].bCnx)
		{
			// 
			UTWNotifyEquipmentStatus(psContextChannel->asEquipmentContext[usCmp].aucName,
									psContextChannel->asEquipmentContext[usCmp].hObjectHandle,
									sStatus.usEquipment);
		}
	}

	// on acquitte négativement tous les sélecting émis, en attente de réponse couche UNI-TE...
	UTWApplicationFreeAllNok(psContextChannel, sStatus);

	// plus de sélecting en cours
	psContextChannel->psCurrentSelecting = NULL ;
	// RAZ des contextes d'émission réception
	psContextChannel->usLenLPDUReceive = 0 ;
	psContextChannel->usLenLPDUSend = 0 ;

	// pour comptage des polling et sur un certain nombre,indiquer que le maître est "vivant"...
	usComptagePolling = 0 ;

return(iEvtCascade);
}


VOID UTWSlaveStateMachineSetup(PUTW_CONTEXT_CHANNEL psContextChannel)
{
	// on réinitialise l'automates d'états finis (ou presque fini ?...)
	// petite ruse car d'habitude on ne fait qu'une initialisation par programme,
	DevIOStateMachineSetup(
				&psContextChannel->hStateMachine,
				sUtwSlaveTransitions,
				MAX_ETAT,MAX_EVTS,
				"UniTelWay", 
				ETAT_NEUTRE,
				(PVOID)psContextChannel);
}