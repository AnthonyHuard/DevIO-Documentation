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
/** FILE NAME: DEVIOIEDLLUTWmasterStateMachine.c			V1.0			 **/	
/**																		     **/
/**   COMMENTS:															     **/
/**																		     **/
/**   Fichier couches Liaison / réseau UNITELWAY Maître)					 **/
/**																			 **/
/**		Automate et actions associé à la fonction mâitre UTW				 **/

/**		Serveur DevIO 
/**		-------------------------------									     
/**		IE DevIO : DevIOIEUNI_TE.exe
/**		-------------------------------
/**		IEDLL :    DevIOIEDLLUtwMaster.dll 
/**		-------------------------------
/**		IC DevIO : DevIOICRs232.exe ou DevIOICTapi.exe
/**																		     **/
/**																			 **/
/**		WINDOWS :		DEVIOIEDLLUtwMaster (.lib)	(.DLL)					 **/
/**																		     **/
/**   REFERENCES  :														     **/
/**																		     **/
/** (c) Technilog - Gif Sur Yvette -							2004		 **/
/**--------------------------------------------------------------------------**/																	
/**	Historicals Informations :												 **/
/**	23/08/2004	Création en vue de la laison Maître							 **/
/******************************************************************************/

#include "windows.h"		// include standard WINDOWS

#include "devio.h"		// include API DevIO : pour application et IE, IC
#include "deviokit.h"	// include propre au IE et IC : interface entre les couches serveur, IE, IC


#include "DevioIEDLLUTW.h"	// include propre aux interfaces DLL UTW maître - esclave
#include "DevioIEDLLUTWMasterSlave.h"	// include propre à la DLL UTW Maître

#include "DevioIEUTWaddress.h"	// include propre à  UTW : prefixe d'adressage en configuration

#include "servren.h"
#include "serv.h"		// apiric pour portages éventuels

// Définition de l'automate associé à la communication du maître (liaison - réseau) avec un équipement
// esclave


// définition des états de l'automate
enum UTW_STATE{
	ETAT_NEUTRE,			// rien en cours
	ETAT_WAIT_ACK_POLLING,	// en attente de la réponse de l'esclave au polling
	ETAT_WAIT_ACK_SELECTING,// en attente de la réponse de l'esclave au selecting
	MAX_ETAT
};


DEVIO_STATEMACHINE_TRANSITIONS sUtwMasterTransitions[MAX_ETAT*MAX_EVTM] = {
	//Etat de départ : ETAT_NEUTRE											Evénement:
	{ETAT_WAIT_ACK_POLLING,				ActPolling			},				//  EVTM_POLLING
	{ETAT_WAIT_ACK_SELECTING,			ActSelecting		},				//  EVTM_SELECTING
	{ETAT_NEUTRE,						ActInattendu		},				//  EVTM_ACK
	{ETAT_NEUTRE,						ActInattendu		},				//  EVTM_NACK
	{ETAT_NEUTRE,						ActInattendu		},				//  EVTM_EOT
	{ETAT_NEUTRE,						ActInattendu		},				//  EVTM_LPDU_OK
	{ETAT_NEUTRE,						ActInattendu		},				//  EVTM_LPDU_ERROR
	{ETAT_NEUTRE,						ActInattendu		},				//  EVTM_SILENCE
	{ETAT_NEUTRE,						ActInattendu		},				//  EVTM_INDEFINI
	{ETAT_NEUTRE,						ActInattendu		},				//  EVTM_MAX_RETRY
	{ETAT_NEUTRE,						ActInattendu		},				//  EVTM_WAIT
	{ETAT_NEUTRE,						ActInattendu		},				//  EVTM_DISCONNECT

	//Etat de départ : ETAT_WAIT_ACK_POLLING								Evénement:				cascade
	{ETAT_WAIT_ACK_POLLING,				ActInattendu		},				//  EVTM_POLLING
	{ETAT_WAIT_ACK_POLLING,				ActInattendu		},				//  EVTM_SELECTING
	{ETAT_WAIT_ACK_POLLING,				ActRetry			},				//  EVTM_ACK			EVTM_MAX_RETRY	
	{ETAT_WAIT_ACK_POLLING,				ActRetry			},				//  EVTM_NACK			EVTM_MAX_RETRY
	{ETAT_WAIT_ACK_POLLING,				ActRienADire		},				//  EVTM_EOT			EVT_WAIT
	{ETAT_WAIT_ACK_POLLING,				ActPDUAuPollingOk	},				//  EVTM_LPDU			EVT_WAIT
	{ETAT_WAIT_ACK_POLLING,				ActPDUAuPollingNok	},				//  EVTM_LPDU_ERROR		EVTM_INDEFINI
	{ETAT_WAIT_ACK_POLLING,				ActRetry		 	},				//  EVTM_SILENCE		EVTM_MAX_RETRY
	{ETAT_WAIT_ACK_POLLING,				ActRetry	    	},				//  EVTM_INDEFINI		EVTM_MAX_RETRY
	{ETAT_NEUTRE,						ActMaxRetryPolling	},				//  EVTM_MAX_RETRY
	{ETAT_NEUTRE,						ActWait				},				//  EVTM_WAIT
	{ETAT_NEUTRE,						ActDeconnecte		},				//  EVTM_DISCONNECT

	//Etat de départ : ETAT_WAIT_ACK_SELECTING								Evénement:				cascade
	{ETAT_WAIT_ACK_SELECTING,			ActInattendu		},				//  EVTM_POLLING
	{ETAT_WAIT_ACK_SELECTING,			ActInattendu		},				//  EVTM_SELECTING
	{ETAT_WAIT_ACK_SELECTING,			ActAckSelecting		},				//  EVTM_ACK			EVTM_WAIT
	{ETAT_WAIT_ACK_SELECTING,			ActRetry			},				//  EVTM_NACK			
	{ETAT_WAIT_ACK_SELECTING,			ActRetry			},				//  EVTM_EOT			EVTM_MAX_RETRY
	{ETAT_WAIT_ACK_SELECTING,			ActRetry			},				//  EVTM_LPDU			EVTM_MAX_RETRY
	{ETAT_WAIT_ACK_SELECTING,			ActRetry			},				//  EVTM_LPDU_ERROR		
	{ETAT_WAIT_ACK_SELECTING,			ActRetry			},				//  EVTM_SILENCE		EVTM_MAX_RETRY
	{ETAT_WAIT_ACK_SELECTING,			ActRetry			},				//  EVTM_INDEFINI		EVTM_MAX_RETRY
	{ETAT_NEUTRE,						ActMaxRetrySelecting},				//  EVTM_MAX_RETRY	
	{ETAT_NEUTRE,						ActWait				},				//  EVTM_WAIT
	{ETAT_NEUTRE,						ActDeconnecte		},				//  EVTM_DISCONNECT
};

// Notifie au serveur DEvIO le status de l'équipement en cours de communication sur un canal donné

VOID UTWNotifyCurrentEquipmentStatus(PUTW_CONTEXT_CHANNEL psContextChannel, USHORT usStatus)
{
	if(psContextChannel->asEquipmentContext[psContextChannel->usIndiceEq].usLastStatus != usStatus)
	{
		UTWNotifyEquipmentStatus(psContextChannel->asEquipmentContext[psContextChannel->usIndiceEq].aucName,
						psContextChannel->asEquipmentContext[psContextChannel->usIndiceEq].hObjectHandle,
						usStatus);
	}

	psContextChannel->asEquipmentContext[psContextChannel->usIndiceEq].usLastStatus = usStatus ;

}

// Cette fonction décode l'adresse de l'équipement introduite dans DevIo Studio pour
// initialiser les différénts champs du PDU niveau réseau (NPDU)
// Spécification de l'adressage réseau....(Réseau, station, porte, module, voie)
/*
UTWFillAddrAndGATE(UCHAR *pucFrame, UCHAR* pucAddrStation, UCHAR ucGate)
{
PCHAR pcStr;

    if (strncmp(pucAddrStation, UTW_PREFIXE_CONF_ADR, 
		strlen(UTW_PREFIXE_CONF_ADR)) == 0)
    {
		// l'adresse commence par l'entete 'UTW' : 
		// c'est une adresse standard sans spécification
		// de l'adressage réseau....(Réseau, station, porte, module, voie)

        pucFrame[UTW_LPDU_OFFSET_ADR_LIAISON]  = (UCHAR)atoi(&pucAddrStation[strlen(UTW_PREFIXE_CONF_ADR)] );
        // on positionne les valeurs par défaut
        pucFrame[UTW_NPDU_OFFSET_TYPE] = UTW_ADRESSAGE_STANDARD;
        pucFrame[UTW_NPDU_OFFSET_NET]  = 0;
        pucFrame[UTW_NPDU_OFFSET_STAT] = 0xFE;
        pucFrame[UTW_NPDU_OFFSET_GATE] = ucGate;
        pucFrame[UTW_NPDU_OFFSET_MOD]  = 0xFE;
        pucFrame[UTW_NPDU_OFFSET_VOIE] = 0x64 + pucFrame[UTW_LPDU_OFFSET_ADR_LIAISON];
    }
    else
    {
		// l'adresse ne commence pas par l'entete 'UTW' 
		// Spécification de l'adressage réseau....(Réseau, station, porte, module, voie)

        pucFrame[UTW_NPDU_OFFSET_TYPE] = UTW_ADRESSAGE_STANDARD;

        if (pcStr = strstr(pucAddrStation,UTW_PREFIXE_CONF_NET))
            pucFrame[UTW_NPDU_OFFSET_NET]  = atoi(pcStr+3);
        else
            pucFrame[UTW_NPDU_OFFSET_NET]  = 0;
 
        if (pcStr = strstr(pucAddrStation,UTW_PREFIXE_CONF_STAT))
            pucFrame[UTW_NPDU_OFFSET_STAT]  = atoi(pcStr+4);
        else
            pucFrame[UTW_NPDU_OFFSET_STAT] = 0xFE;

        if (pcStr = strstr(pucAddrStation,UTW_PREFIXE_CONF_GATE))
            pucFrame[UTW_NPDU_OFFSET_GATE]  = atoi(pcStr+4);
        else
            pucFrame[UTW_NPDU_OFFSET_GATE] = ucGate;

        if (pcStr = strstr(pucAddrStation,UTW_PREFIXE_CONF_MODULE))
            pucFrame[UTW_NPDU_OFFSET_MOD]  = atoi(pcStr+3);
        else
            pucFrame[UTW_NPDU_OFFSET_MOD]  = 0xFE;

        if (pcStr = strstr(pucAddrStation,UTW_PREFIXE_CONF_CHANNEL))
            pucFrame[UTW_NPDU_OFFSET_VOIE]  = atoi(pcStr+4);
        else
            pucFrame[UTW_NPDU_OFFSET_VOIE] = 0x64;

        pucFrame[UTW_LPDU_OFFSET_ADR_LIAISON]  = pucFrame[UTW_NPDU_OFFSET_VOIE] - 0x64;
    }
}
*/
// Fonction associé au démarrage d'un polling sur un équipement donné

INT ActPolling(PVOID pvApplicationCtx) // émission de la trame de "polling"
{
INT iEvtCascade = DEVIO_STATEMACHINE_OK ; // par défaut l'automate évolue en fonction
USHORT usErreur;							 // de la table de transition.
PUTW_CONTEXT_CHANNEL psContextChannel;

	// on caste le contexte banalisé des actions automates 
	psContextChannel = (PUTW_CONTEXT_CHANNEL)pvApplicationCtx;


	// création de la trame de polling <DLE><ENQ><ADR_liaison>

	psContextChannel->abyLPDUSend[UTW_LPDU_OFFSET_DLE] = DLE ;
	psContextChannel->abyLPDUSend[UTW_LPDU_OFFSET_ENQ] = ENQ ;
	psContextChannel->abyLPDUSend[UTW_LPDU_OFFSET_ADR_LIAISON] =  psContextChannel->byUTWCurrentAdrLiaison;

	psContextChannel->usLenLPDUSend = UTW_LEN_LPDU_POLLING ; // longeur totale de la trame à émettre
	psContextChannel->usLenLPDUReceive = 0 ; // zéro octets reçus

	psContextChannel->usRetryCounter = 0 ;	// pas de reprises

	//Emission complete vers la couche canal (RS232 ou TAPI ?)
	usErreur = DevIOLnkSend(psContextChannel->aucChannelInterface,		// IC
									psContextChannel->aucChannelAddress,// canal
									"",
									DEVIO_RID_SEND_WITH_NO_ACK,		 // on n'a pas besoin
																	 // de requête d'acquittement 
									psContextChannel->usLenLPDUSend, // longueur des data
									psContextChannel->abyLPDUSend, // Data a transmettre
									0L);

	if(usErreur)
	{
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Problemes LnkSend ?? ");
	}

	// utiliser le timer associé au canal, avec le temps de réponse configuré pour
	// l'équipmeent
	// on le démarre après la transmission car il y a probablement un temps de traitement 
	// par la couche canal et le timeout peut être petit...
	usErreur = DevIOTimerStart(psContextChannel->usIdxTimer,
							FALSE, // non périodique
							psContextChannel->asEquipmentContext[psContextChannel->usIndiceEq].ulTimeout);
	
return(iEvtCascade);
}

INT ActSelecting(PVOID pvApplicationCtx) // émission de la trame de "selecting"
{
INT iEvtCascade = DEVIO_STATEMACHINE_OK; // par défaut l'automate évolue en fonction
USHORT usErreur;							 // de la table de transition.
PUTW_CONTEXT_CHANNEL psContextChannel;
BYTE   abyLPDUSend[LEN_BUFFER_LPDU+1];
	
	// on caste le contexte banalisé des actions automates 
	psContextChannel = (PUTW_CONTEXT_CHANNEL)pvApplicationCtx;	


	if(!psContextChannel->psCurrentSelecting->bSlave2Slave)
	{
		

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nSelecting Id %u for %u  <%s><%s> ",
										psContextChannel->psCurrentSelecting->byIdQuestionReponse,
										psContextChannel->byUTWCurrentAdrLiaison,
										psContextChannel->aucChannelInterface,
										psContextChannel->aucChannelAddress) ;			


		// création de la trame de sélecting
		abyLPDUSend[UTW_LPDU_OFFSET_DLE] = DLE ;
		abyLPDUSend[UTW_LPDU_OFFSET_STX] = STX ;

		// on crée l'adresse du NPDU (niveau adressage complet réseau)
		// la fonction retourne le numéro de PORTE calculé : ce numéro est utilisé pour association
		// des requêtes et réponses aux requêtes.
		UTWFillAddrAndGATE (abyLPDUSend,
			psContextChannel->asEquipmentContext[psContextChannel->usIndiceEq].aucEquipmentAddress,
			psContextChannel->psCurrentSelecting->byIdQuestionReponse) ; // le numéro de PORTE est calculé automatiquement : il est utilisé pour les associations
						  // entre requête et réponse requète.	

		// initialisation du code requête , catégorie et des données à emettre, crées par la couche UNI-TE supérieure
		memcpy(&abyLPDUSend[UTW_NPDU_OFFSET_REQ],psContextChannel->psCurrentSelecting->aucPDU,
				psContextChannel->psCurrentSelecting->usPDULen);

		// taille des DATA dans le LPDU, avant bourrage des DLE
		psContextChannel->abyLPDUSend[UTW_LPDU_OFFSET_LEN_DATA] = 
								(BYTE)psContextChannel->psCurrentSelecting->usPDULen ;  

		// longeur du champs <data_liaison> au sens LPDU = <réseau, station, porte, module, voie> +
		// <code requête + catégorie + datas>, créer par couche UNI-TE
		abyLPDUSend[ UTW_LPDU_OFFSET_LEN_DATA] = (UTW_NPDU_OFFSET_VOIE - UTW_LPDU_OFFSET_LEN_DATA) +
					(BYTE)psContextChannel->psCurrentSelecting->usPDULen ;

		// finaliser la trame en placant les DLE de transparences et en calculant le BCC
		// obtenir la taille des données..
		psContextChannel->usLenLPDUSend = UTWDLEAndBCC(abyLPDUSend,psContextChannel->abyLPDUSend) ;  

	}
	else
	{
		// le PDU est prêt car il provient d'un esclave : c'est du routage interesclave
		// la longeur est initialisée à la recption
		psContextChannel->usLenLPDUSend = psContextChannel->psCurrentSelecting->usPDULen;
		memcpy(psContextChannel->abyLPDUSend, psContextChannel->psCurrentSelecting->aucPDU,psContextChannel->usLenLPDUSend);

	}
	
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
		// utiliser le timer associé au canal, avec le temps de réponse configuré pour
		// l'équipmeent
		// on le démarre après la transmission car il y a probablement un temps de traitement 
		// par la couche canal et le timeout peut être petit...
		usErreur = DevIOTimerStart(psContextChannel->usIdxTimer,
						FALSE, // non périodique
						psContextChannel->asEquipmentContext[psContextChannel->usIndiceEq].ulTimeout);

	}
	else
	{
		// un gros problème système : pas d'évolution de l'automate.
		iEvtCascade = EVTM_MAX_RETRY ;
	}
	
return(iEvtCascade);
}


// ACK suite à émission de la trame de "selecting"
// Si cela était une réponse à une question, on libère de la FIFO des sélecting
INT ActAckSelecting(PVOID pvApplicationCtx) 
{
INT iEvtCascade = EVTM_WAIT; // on cascade sur une action d'attente.. comme spécifié par UNTWPUTW_CONTEXT_CHANNEL psContextChannel;
PUTW_CONTEXT_CHANNEL psContextChannel;
_DEVIO_STATUS sStatus;

	// on caste le contexte banalisé des actions automates 
	psContextChannel = (PUTW_CONTEXT_CHANNEL)pvApplicationCtx;

	// pas d'erreurs de communication a signaler
	memset(&sStatus,0,sizeof(sStatus) );

	UTWApplicationReponseRequest(psContextChannel,sStatus,FALSE);

return(iEvtCascade);
}

INT ActInattendu(PVOID pvApplicationCtx) // événement inattendu (et normalement impossible !)
{
INT iEvtCascade = DEVIO_STATEMACHINE_OK; // par défaut l'automate évolue en fonction de la table
PUTW_CONTEXT_CHANNEL psContextChannel;

	// on caste le contexte banalisé des actions automates 
	psContextChannel = (PUTW_CONTEXT_CHANNEL)pvApplicationCtx;

	DevIOScreenMsg(DEVIO_SCR_RED,"\nState machine event ? <%s><%s> ",
									psContextChannel->aucChannelInterface,
									psContextChannel->aucChannelAddress) ;			

return(iEvtCascade);
}

// on a reçu EOT au polling : l'esclave n'a rien à dire au polling (fin normale de polling)
INT ActRienADire(PVOID pvApplicationCtx) 
{
INT iEvtCascade = EVTM_WAIT; // on cascade sur une action d'attente.. comme spécifié par UNTW
PUTW_CONTEXT_CHANNEL psContextChannel;

	// on caste le contexte banalisé des actions automates 
	psContextChannel = (PUTW_CONTEXT_CHANNEL)pvApplicationCtx;

	// on débloque la fonction UTWpolling() et par indirection le thread de gestion de commuication du
	// canal qui passe au polling ou sélecting suivant..

	// on démarque cet équipement de l'éventuelle erreur de polling
	psContextChannel->asEquipmentContext[psContextChannel->usIndiceEq].bErroPolling = FALSE ;

	// on place l'équipement en Statut OK.
	UTWNotifyCurrentEquipmentStatus(psContextChannel,DEVIO_OK);

return(iEvtCascade);
}


// Fonction associé à la réception de données correctes lors d'un polling.
// à ce stade les caractères de bourrage ont été otés par la callback de réception canal.

INT ActPDUAuPollingOk(PVOID pvApplicationCtx) //l'esclave a émis un PDU valide
{
INT iEvtCascade = EVTM_WAIT; // on cascade sur une action d'attente.. comme spécifié par UNTWPUTW_CONTEXT_CHANNEL psContextChannel;
PDEVIOIEDLLSENDRECEIVE psRequestSelecting ;	 // sélecting en attente pour l'équipement
DEVIOIEDLLSENDRECEIVE sUnsollicitedRequest;		
USHORT usErreur;
BYTE byAck;
_DEVIO_STATUS sStatus;
PUTW_CONTEXT_CHANNEL psContextChannel;
USHORT usChannelUTWwithOffset,usChannelUTW;
USHORT usIndiceEquipement;
USHORT usModuleUTW;

	// on caste le contexte banalisé des actions automates 
	psContextChannel = (PUTW_CONTEXT_CHANNEL)pvApplicationCtx;

	// stopper le timer associé au canal.
	DevIOTimerStop(psContextChannel->usIdxTimer);

	usChannelUTWwithOffset = psContextChannel->abyLPDUReceive[UTW_NPDU_OFFSET_VOIE];
	usModuleUTW			   = psContextChannel->abyLPDUReceive[UTW_NPDU_OFFSET_MOD];
	if(usChannelUTWwithOffset >= UTW_OFFSET_CHANNEL_UTW)
		usChannelUTW = usChannelUTWwithOffset - UTW_OFFSET_CHANNEL_UTW;
	else
		usChannelUTW = usChannelUTWwithOffset;


//JR test pour connetre le destinateur de la requete 
	if((usChannelUTW != 0)&&
		(usChannelUTW != psContextChannel->byUTWCurrentAdrLiaison)	)   
	{
		// communication interesclave
		if(!psContextChannel->asEquipmentContextCnx[usChannelUTW].bCnx)
		{
			// on acquitte négativement l'équipement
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
		else
		{

			//
			usIndiceEquipement = UTWRetrieveIndexEq(psContextChannel,usChannelUTW,usModuleUTW,usChannelUTW);
			if(usIndiceEquipement == UTW_MAX_EQUIPEMENT_LOGIQUE )
				usIndiceEquipement = UTWRetrieveIndexEq(psContextChannel,usChannelUTW,usModuleUTW,0);

			if(usIndiceEquipement != UTW_MAX_EQUIPEMENT_LOGIQUE)
			{
				// on acquitte l'équipement
				byAck = ACK ;

			}
			else
			{
				// on acquitte l'équipement
				byAck = NACK ;
			}

			usErreur = DevIOLnkSend(psContextChannel->aucChannelInterface,		// IC
												psContextChannel->aucChannelAddress,// canal
												"",
												DEVIO_RID_SEND_WITH_NO_ACK,		 // on n'a pas besoin
																				 // de requête d'acquittement 
												1, // longueur des data
												&byAck, // Data a transmettre
												0L);
			if(byAck == ACK )
			{
				// pour faire propre en debug
				memset(&sUnsollicitedRequest,0,sizeof(sUnsollicitedRequest));

				sUnsollicitedRequest.bSlave2Slave = TRUE ;


				psContextChannel->abyLPDUReceive[UTW_NPDU_OFFSET_VOIE ] = psContextChannel->abyLPDUReceive[UTW_LPDU_OFFSET_ADR_LIAISON]+UTW_OFFSET_CHANNEL_UTW;
				psContextChannel->abyLPDUReceive[UTW_LPDU_OFFSET_ADR_LIAISON] = (BYTE) usChannelUTW;

				sUnsollicitedRequest.usPDULen = (USHORT) UTWDLEAndBCC(psContextChannel->abyLPDUReceive, sUnsollicitedRequest.aucPDU);

				//JR pour ne pas remonter la requete à l'application
				sUnsollicitedRequest.usRid = DEVIO_RID_UNSOLLICITED_READ;
				//???sUnsollicitedRequest.usPDULen = psContextChannel->usLenLPDUReceive-UTW_NPDU_OFFSET_REQ;// longueur des DATA application	

				DevIOScreenMsg(DEVIO_SCR_BLACK,"\n (slave to slave) !! ") ;
				
				// la fonction est protégée car le sémaphore de synchronisation SendReceive et pris dans le handler 
				// avant de faire tourner l'automate..
				UTWAddApplicationRequest(
						&(psContextChannel->asEquipmentContext[usIndiceEquipement].psQueueSelecting),
						&sUnsollicitedRequest);
				
			}
		}
	}
	else
	{
		// emission vers UNI-TE

		// on acquitte l'équipement
		byAck = ACK ;

		usErreur = DevIOLnkSend(psContextChannel->aucChannelInterface,		// IC
											psContextChannel->aucChannelAddress,// canal
											"",
											DEVIO_RID_SEND_WITH_NO_ACK,		 // on n'a pas besoin
																			 // de requête d'acquittement 
											1, // longueur des data
											&byAck, // Data a transmettre
											0L);

		// on teste le numéro de PORTE : ce dernier placé lors du sélecting (question)
		// permet de faire l'association entre les requêtes et les réponses aux requêtes
		// il se peut bien sur que le distant cause sans qu'on lui ai demandé quelque chose...
		
		// pas d'erreurs de communication a signaler
		memset(&sStatus,0,sizeof(sStatus) );

		psRequestSelecting = UTWApplicationReponseRequest(psContextChannel,sStatus,TRUE);

		// on démarque cet équipement de l'éventuelle erreur de polling
		psContextChannel->asEquipmentContext[psContextChannel->usIndiceEq].bErroPolling = FALSE ;
		// on place l'équipement en Statut OK.
		UTWNotifyCurrentEquipmentStatus(psContextChannel,DEVIO_OK);

		if(psRequestSelecting == NULL)
		{
			// pour faire propre en debug
			memset(&sUnsollicitedRequest,0,sizeof(sUnsollicitedRequest));

			// on n'a pas trouvé de question en regard de cette réponse => c'est pas une réponse
			// mais une demande de l'équipement => on la fournie à la couche supérieure
			strcpy(sUnsollicitedRequest.aucEquipmentAddress,
				psContextChannel->asEquipmentContext[psContextChannel->usIndiceEq].aucEquipmentAddress);
			strcpy(sUnsollicitedRequest.aucEquipmentParameters,"");

			// identifier le canal pour la couche supérieure
			strcpy(sUnsollicitedRequest.aucChannelInterface,psContextChannel->aucChannelInterface);
			strcpy(sUnsollicitedRequest.aucChannelAddress,psContextChannel->aucChannelAddress);

			sUnsollicitedRequest.bProcess = FALSE ;
			// recopier l'ID mis dans le champs GATE d'adressage réseau pour associéation 
			// question / réponse
			sUnsollicitedRequest.byIdQuestionReponse =  psContextChannel->abyLPDUReceive[UTW_NPDU_OFFSET_GATE];
			sUnsollicitedRequest.byCodeRequete = 0 ;
			sUnsollicitedRequest.pNext = NULL ;
			sUnsollicitedRequest.psServerDevIORequest = NULL ;
			sUnsollicitedRequest.usRid = DEVIO_RID_UNSOLLICITED_READ ;
			// on ne communique pas l'enete, les adresses réseaux ni le BCC.. à la couche UNI-TE
			memcpy(sUnsollicitedRequest.aucPDU,
						&psContextChannel->abyLPDUReceive[UTW_NPDU_OFFSET_REQ],    // DATA application
						psContextChannel->usLenLPDUReceive-UTW_NPDU_OFFSET_REQ); // longueur des DATA application					

			sUnsollicitedRequest.usPDULen = psContextChannel->usLenLPDUReceive-UTW_NPDU_OFFSET_REQ;// longueur des DATA application	

			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n(unsollicited) Receive selecting Id %u from %u on <%s><%s> ",
										sUnsollicitedRequest.byIdQuestionReponse,
										psContextChannel->byUTWCurrentAdrLiaison,
										psContextChannel->aucChannelInterface,
										psContextChannel->aucChannelAddress) ;			


			// pour la couche supérieure
			pUTWApplicationReceive(&sUnsollicitedRequest);
		}
	}

return(iEvtCascade);
}

INT ActPDUAuPollingNok(PVOID pvApplicationCtx)	// réception d'un PDU incorrecte
{
INT iEvtCascade = DEVIO_STATEMACHINE_OK; // par défaut l'automate évolue en fonction
PUTW_CONTEXT_CHANNEL psContextChannel;
BYTE	byAck;
USHORT	usErreur;

	// on caste le contexte banalisé des actions automates 
	psContextChannel = (PUTW_CONTEXT_CHANNEL)pvApplicationCtx;

	// on acquitte négativement l'équipement et on reprend le polling de cet équipement
	// on acquitte l'équipement
	byAck = NACK ;

	usErreur = DevIOLnkSend(psContextChannel->aucChannelInterface,		// IC
										psContextChannel->aucChannelAddress,// canal
										"",
										DEVIO_RID_SEND_WITH_NO_ACK,		 // on n'a pas besoin
																		 // de requête d'acquittement 
										1, // longueur des data
										&byAck, // Data a transmettre
										0L);

	DevIOScreenMsg(DEVIO_SCR_RED,"\nPDU recept error on <%s><%s> ",
									psContextChannel->aucChannelInterface,
									psContextChannel->aucChannelAddress) ;			


	// on cascade sur l'action de reprise ActRetry.
	iEvtCascade = EVTM_INDEFINI ;

return(iEvtCascade);
}


INT ActRetryPolling(PVOID pvApplicationCtx)
{
INT iEvtCascade = DEVIO_STATEMACHINE_OK; // par défaut l'automate évolue en fonction
PUTW_CONTEXT_CHANNEL psContextChannel;
USHORT usErreur;

	// on caste le contexte banalisé des actions automates 
	psContextChannel = (PUTW_CONTEXT_CHANNEL)pvApplicationCtx;

	// stopper le timer associé au canal, dans le cas ou l'erreur n'est pas une extiration du temps 
	// de réponse...
	DevIOTimerStop(psContextChannel->usIdxTimer);

	DevIOScreenMsg(DEVIO_SCR_RED,"\n Retry %u polling for %u on <%s><%s> ",
									psContextChannel->usRetryCounter,
									psContextChannel->byUTWCurrentAdrLiaison,
									psContextChannel->aucChannelInterface,
									psContextChannel->aucChannelAddress) ;			

	// l'équipement est un peu dur d'oreille...
	// incrémenter le compteur de reprises
	psContextChannel->usRetryCounter += 1 ;

	if( (psContextChannel->usRetryCounter <= 
		psContextChannel->asEquipmentContext[psContextChannel->usIndiceEq].usMaxRetry) )
		//%MODIF
	{
		// Bon, on lui laisse encore une chance.. Réemettre le LPDU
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
			// utiliser le timer associé au canal, avec le temps de réponse configuré pour
			// l'équipmeent
			// on le démarre après la transmission car il y a probablement un temps de traitement 
			// par la couche canal et le timeout peut être petit...
			usErreur = DevIOTimerStart(psContextChannel->usIdxTimer,
							FALSE, // non périodique
							psContextChannel->asEquipmentContext[psContextChannel->usIndiceEq].ulTimeout);

		}
		//%MODIF
		else
		{
			// un gros problème système : on arrêt là...
			iEvtCascade = EVTM_MAX_RETRY ;
		 	DevIOScreenMsg(DEVIO_SCR_RED,"\n\n un gros problème système : on arrêt là... %u \n",psContextChannel->usRetryCounter);
		}
	}
	//%MODIF
	else
	{
		// on cascade sur l'action ActMaxRetry.
		iEvtCascade = EVTM_MAX_RETRY ;
	 	DevIOScreenMsg(DEVIO_SCR_RED,"\n\n on cascade sur l'action ActMaxRetry. %u \n",psContextChannel->usRetryCounter);
	}

return(iEvtCascade);
}


// Fonction associée à la gestion des reprises des émissions de la dernire LPDU émise
// Si toute les reprises ont été consommées, la fonction cascade lévénement EVTM_%AX_REPRISE et
// l'échange en court sera estimé infructueus (cf ActMaxRetry().

INT ActRetry(PVOID pvApplicationCtx)	// reprise de la dernière séquence
{
INT iEvtCascade = DEVIO_STATEMACHINE_OK; // par défaut l'automate évolue en fonction
PUTW_CONTEXT_CHANNEL psContextChannel;
USHORT usErreur;

	// on caste le contexte banalisé des actions automates 
	psContextChannel = (PUTW_CONTEXT_CHANNEL)pvApplicationCtx;

	// stopper le timer associé au canal, dans le cas ou l'erreur n'est pas une extiration du temps 
	// de réponse...
	DevIOTimerStop(psContextChannel->usIdxTimer);

	DevIOScreenMsg(DEVIO_SCR_RED,"\n Retry %u polling for %u on <%s><%s> ",
									psContextChannel->usRetryCounter,
									psContextChannel->byUTWCurrentAdrLiaison,
									psContextChannel->aucChannelInterface,
									psContextChannel->aucChannelAddress) ;			

	// l'équipement est un peu dur d'oreille...
	// incrémenter le compteur de reprises
	psContextChannel->usRetryCounter += 1 ;

	if((psContextChannel->usRetryCounter <= 
		psContextChannel->asEquipmentContext[psContextChannel->usIndiceEq].usMaxRetry)
		&& ! psContextChannel->asEquipmentContext[psContextChannel->usIndiceEq].bErroPolling)
		//%MODIF
	{
		// Bon, on lui laisse encore une chance.. Réemettre le LPDU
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
			// utiliser le timer associé au canal, avec le temps de réponse configuré pour
			// l'équipmeent
			// on le démarre après la transmission car il y a probablement un temps de traitement 
			// par la couche canal et le timeout peut être petit...
			usErreur = DevIOTimerStart(psContextChannel->usIdxTimer,
							FALSE, // non périodique
							psContextChannel->asEquipmentContext[psContextChannel->usIndiceEq].ulTimeout);

		}
		//%MODIF
		else
		{
			// un gros problème système : on arrêt là...
			iEvtCascade = EVTM_MAX_RETRY ;
		 	DevIOScreenMsg(DEVIO_SCR_RED,"\n\n un gros problème système : on arrêt là... %u \n",psContextChannel->usRetryCounter);
		}
	}
	//%MODIF
	else
	{
		// on cascade sur l'action ActMaxRetry.
		iEvtCascade = EVTM_MAX_RETRY ;
	 	DevIOScreenMsg(DEVIO_SCR_RED,"\n\n on cascade sur l'action ActMaxRetry. %u \n",psContextChannel->usRetryCounter);
	}

return(iEvtCascade);
}


// fonction associée à la consommation de toutes les reprises de communication sur le LDPU
//  L'équipement est décrété en "indisponibilité" et on augmente son cycle de polling.

INT ActMaxRetryPolling(PVOID pvApplicationCtx)	// toutes les reprises consommées;
{
INT iEvtCascade = DEVIO_STATEMACHINE_OK; // par défaut l'automate évolue en fonction
PUTW_CONTEXT_CHANNEL psContextChannel;
USHORT usErreur;
_DEVIO_STATUS sStatus;

	memset(&sStatus,0,sizeof(sStatus) );

	// on caste le contexte banalisé des actions automates 
	psContextChannel = (PUTW_CONTEXT_CHANNEL)pvApplicationCtx;

	// il faudra attendre N cycle sur l'ensemble des équipements avant de tenter un polling ou sélecting
	// sur cet équipement.
	psContextChannel->asEquipmentContextCnx[psContextChannel->usIndiceEq].usWaitCycle =
		psContextChannel->asEquipmentContext[psContextChannel->usIndiceEq].usNumberOfCycle ;

	DevIOScreenMsg(DEVIO_SCR_RED,"\nMax retry polling for %u on <%s><%s> ",
									psContextChannel->byUTWCurrentAdrLiaison,
									psContextChannel->aucChannelInterface,
									psContextChannel->aucChannelAddress) ;			

	// on n'a rien à communiquer à la couche UTW APPLICATION supérieure car l'activité de polling
	// n'est pas liée à cette couche.

	// on marque cet équipement en erreur de polling
	psContextChannel->asEquipmentContext[psContextChannel->usIndiceEq].bErroPolling = TRUE ;

	// on place l'équipement en Statut MAX_ECHANGES.
	UTWNotifyCurrentEquipmentStatus(psContextChannel,DEVIO_NOT_READY);

	// on débloque la fonction UTWpolling() et par indirection le thread de gestion de com  muication du
	// canal qui passe au polling ou sélecting suivant..
	// on initialise le sémaphore de synchro sur la fin d'attente polling
	psContextChannel->psCurrentSelecting = NULL ;

	sStatus.usEquipment = DEVIO_NOT_READY ;

	// on acquitte négativement tous les sélecting émis, en attente de réponse couche UNI-TE...
	UTWApplicationFreeAllNok(psContextChannel, sStatus);

	usErreur = DosSemClear(psContextChannel->hSemSynchro);

return(iEvtCascade);
}

INT ActMaxRetrySelecting(PVOID pvApplicationCtx)	// toutes les reprises consommées;
{
INT iEvtCascade = DEVIO_STATEMACHINE_OK; // par défaut l'automate évolue en fonction
PUTW_CONTEXT_CHANNEL psContextChannel;
USHORT usErreur;
_DEVIO_STATUS sStatus;

	// on caste le contexte banalisé des actions automates 
	psContextChannel = (PUTW_CONTEXT_CHANNEL)pvApplicationCtx;

	// il faudra attendre N cycle sur l'ensemble des équipements avant de tenter un polling ou sélecting
	// sur cet équipement.
	psContextChannel->asEquipmentContextCnx[psContextChannel->usIndiceEq].usWaitCycle =
		psContextChannel->asEquipmentContext[psContextChannel->usIndiceEq].usNumberOfCycle ;

	// on notifie à la couche supérieure que le sélecting en cours n'est pas passé.
	// on libère le sélecting

	// erreurs de communication a signaler
	memset(&sStatus,0,sizeof(sStatus) );
	sStatus.usEquipment = psContextChannel->usLastError ;

	DevIOScreenMsg(DEVIO_SCR_RED,"\nMax retry selecting for %u on <%s><%s> ",
									psContextChannel->byUTWCurrentAdrLiaison,
									psContextChannel->aucChannelInterface,
									psContextChannel->aucChannelAddress) ;			


	UTWApplicationReponseRequest(psContextChannel,sStatus,FALSE);

	// plus de sélecting en cours
	psContextChannel->psCurrentSelecting = NULL ;

	// on débloque la fonction UTWSelecting() et par indirection le thread de gestion de communication du
	// canal qui passe au polling ou sélecting suivant..
	// on initialise le sémaphore de synchro sur la fin d'attente selecting
	usErreur = DosSemClear(psContextChannel->hSemSynchro);


return(iEvtCascade);
}


INT ActWait(PVOID pvApplicationCtx)	// reprise de la dernière séquence
{
INT iEvtCascade = DEVIO_STATEMACHINE_OK; // par défaut l'automate évolue en fonction
PUTW_CONTEXT_CHANNEL psContextChannel;
USHORT usErreur;

	// on caste le contexte banalisé des actions automates 
	psContextChannel = (PUTW_CONTEXT_CHANNEL)pvApplicationCtx;

	// on temporise avant de passer au suivant
	Sleep((ULONG)psContextChannel->asEquipmentContext[psContextChannel->usIndiceEq].ulWaitTimeAfterEchange);

	// on débloque la fonction UTWpolling() ou UTWSelectiing,
	// et par indirection le thread de gestion de communication du
	// canal qui passe au polling ou sélecting suivant..
	
	// on initialise le sémaphore de synchro sur la fin d'attente polling ou selecting
	psContextChannel->psCurrentSelecting = NULL ;

	usErreur = DosSemClear(psContextChannel->hSemSynchro);

return(iEvtCascade);
}


INT ActDeconnecte(PVOID pvApplicationCtx)	// reprise de la dernière séquence
{
INT iEvtCascade = DEVIO_STATEMACHINE_OK; // par défaut l'automate évolue en fonction
PUTW_CONTEXT_CHANNEL psContextChannel;
USHORT usErreur;

	// on caste le contexte banalisé des actions automates 
	psContextChannel = (PUTW_CONTEXT_CHANNEL)pvApplicationCtx;

	DevIOScreenMsg(DEVIO_SCR_RED,"\nDisconnect %u on <%s><%s> ",
									psContextChannel->byUTWCurrentAdrLiaison,
									psContextChannel->aucChannelInterface,
									psContextChannel->aucChannelAddress) ;			

	// on débloque la fonction UTWpolling() et par indirection le thread de gestion de commuication du
	// canal qui passe au polling ou sélecting suivant..
	// on initialise le sémaphore de synchro sur la fin d'attente polling
	psContextChannel->psCurrentSelecting = NULL ;

	DevIOScreenMsg(DEVIO_SCR_BLACK,	"\n Free cycle on disconnection  ");

/* ED le 10/06/2005 Pourquoi n'est pas traité ?????????
 
	sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION ;

	// on acquitte négativement tous les sélecting émis, en attente de réponse couche UNI-TE...
	UTWApplicationFreeAllNok(psContextChannel, sStatus);
*/

	usErreur = DosSemClear(psContextChannel->hSemSynchro);

return(iEvtCascade);
}




// Fonction de gestion d'un polling ou d'un sélecting complet (qestion/réponse) sur un équipement
// la fonction est bloquante sur sémaphore tant que la trasaction n'est pas terminée
// bien sûr, les activités de communication sont parallélisées sur les différentes voies;
// la fonction est débloquée dans les actions automates, dans les actions de fin de transactions

VOID	UTWCycleCom(USHORT usAdrLiaisonUTW, USHORT usIndiceEq,
					PUTW_CONTEXT_CHANNEL psContextChannel, INT iPollingOrSelecting)
{
USHORT usErreur;

	// on demande un polliing ou un sélecting de l'équipement sur le canal
	// nombre de reprises en cours pour cet équipement
	psContextChannel->usRetryCounter = 0 ;
	psContextChannel->usLastError = DEVIO_OK ; // pas d'erreur par défaut

	// RAZ des buffer de PDU
	psContextChannel->usLenLPDUReceive = 0 ;
	memset(psContextChannel->abyLPDUReceive,0,sizeof(psContextChannel->abyLPDUReceive));
	psContextChannel->usLenLPDUSend = 0 ;
	memset(psContextChannel->abyLPDUSend,0,sizeof(psContextChannel->abyLPDUSend));

	// on passe cet équipement dans le context de communication courante du canal
	// équipement en cours de polling
	psContextChannel->byUTWCurrentAdrLiaison = (BYTE)usAdrLiaisonUTW;
	psContextChannel->usIndiceEq = usIndiceEq ;


	if(iPollingOrSelecting == EVTM_SELECTING)
	{
		if(psContextChannel->psCurrentSelecting->usRid != DEVIO_RID_UNSOLLICITED_READ)
		{
			DevIOScreenMsg(DEVIO_SCR_BLACK,
					"\n Selecting for %u on <%s><%s> ",usAdrLiaisonUTW,
					psContextChannel->aucChannelInterface,
					psContextChannel->aucChannelAddress) ;			
		}
		else
		{
			DevIOScreenMsg(DEVIO_SCR_BLACK,
					"\n Response for %u on <%s><%s> ",usAdrLiaisonUTW,
					psContextChannel->aucChannelInterface,
					psContextChannel->aucChannelAddress) ;			
		}
	}
/**/	
	// on initialise le sémaphore de synchro sur la fin d'attente polling/sélecting
	usErreur = DosSemSet(psContextChannel->hSemSynchro);

	if(!usErreur)
	{
		// c'est parti pour une session de polling  ou sélecting
		usErreur = DevIOStateMachineRun(&psContextChannel->hStateMachine,iPollingOrSelecting);

		// On attend la fin du cycle de polling de l'équipement : 
		// la dernière action associée au polling ou sélecting
		// débloque le sémaphore. Le polling ou le sélecting est traité de manière événementiel..

		// On se place en attente de fin de polling.
		usErreur = DosSemRequest(psContextChannel->hSemSynchro,WAIT_MUTEX_INFINI);


	}
}


VOID UTWSetStateMachine(PUTW_CONTEXT_CHANNEL psContextChannel)
{
	// on réinitialise l'automates d'états finis (ou presque fini ?...)
	// petite ruse car d'habitude on ne fait qu'une initialisation par programme,
	DevIOStateMachineSetup(
				&psContextChannel->hStateMachine,
				sUtwMasterTransitions,
				MAX_ETAT,MAX_EVTM,
				"UniTelWay", 
				ETAT_NEUTRE,
				(PVOID)psContextChannel);
}