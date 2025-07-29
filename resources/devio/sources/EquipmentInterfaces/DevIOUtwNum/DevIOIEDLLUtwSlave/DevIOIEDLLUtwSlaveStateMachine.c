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
/** FILE NAME: DEVIOIEDLLUTWSlaveStateMachine.c				V1.0			 **/	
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
/**		IEDLL :    DevIOIEDLLUtwSlave.dll 
/**		-------------------------------
/**		IC DevIO : DevIOICRs232.exe ou DevIOICTapi.exe
/**																		     **/
/**																			 **/
/**		WINDOWS :		DEVIOIEDLLUtwSlave (.lib)	(.DLL)					 **/
/**																		     **/
/**   REFERENCES  :														     **/
/**																		     **/
/** (c) Technilog - Gif Sur Yvette -							2004		 **/
/**--------------------------------------------------------------------------**/																	
/**	Historicals Informations :												 **/
/**	23/08/2004	Création en vue de la laison Esclave						 **/
/******************************************************************************/

#include "windows.h"		// include standard WINDOWS

#include "devio.h"		// include API DevIO : pour application et IE, IC
#include "deviokit.h"	// include propre au IE et IC : interface entre les couches serveur, IE, IC


#include "DevioIEDLLUTW.h"	// include propre aux interfaces DLL UTW maître - esclave
#include "DevioIEDLLUTWMasterSlave.h" // include propre à la DLL UTW Maître et esclave

#include "DevioIEUTWaddress.h"	// include propre à  UTW : prefixe d'adressage en configuration
#include "tectracec.h"

#define UTW_NB_POLLING_MASTER_ALIVE			3
#define UTW_NB_POLLING_WITHOUT_RESPONSE		8
USHORT usComptagePolling;	// pour surveillance du maître

// Définition de l'automate associé à la communication du maître (liaison - réseau) avec un équipement
// esclave
DEVIO_STATEMACHINE_TRANSITIONS sUtwSlaveTransitions[MAX_ETATS*MAX_EVTS] = {
	//Etat de départ : ETATS_NEUTRE											Evénement:					Cascade
	{ETATS_WAIT_ACK,					ActPolling			},				//  EVTS_POLLING			(INHIBIT)
	{ETATS_NEUTRE,						ActInattendu		},				//  EVTS_ACK
	{ETATS_NEUTRE,						ActAcqSelecting		},				//  EVTS_LPDU_OK
	{ETATS_NEUTRE,						ActInattendu		},				//  EVTS_SILENCE
	{ETATS_NEUTRE,						ActInattendu		},				//  EVTS_INDEFINI
	{ETATS_NEUTRE,						ActMaxRetryPolling	},				//  EVTS_MAX_RETRY
	{ETATS_NEUTRE,						ActInattendu		},				//  EVTS_DISCONNECT
	{ETATS_NEUTRE,						ActMasterFailure	},				//  EVTS_MASTER_FAILURE

	//Etat de départ : ETATS_WAIT_ACK										Evénement:					cascade
	{ETATS_NEUTRE,						ActInattendu		},				//  EVTS_POLLING
	{ETATS_NEUTRE,						ActPDUPollingSend	},				//  EVTS_ACK
	{ETATS_NEUTRE,						ActInattendu		},				//  EVTS_LPDU_OK
	{ETATS_NEUTRE,						ActRetry			},				//  EVTS_SILENCE			EVTS_MAX_RETRY
	{ETATS_NEUTRE,						ActRetry			},				//  EVTS_INDEFINI			EVTS_MAX_RETRY
	{ETATS_NEUTRE,						ActInattendu		},				//  EVTS_MAX_RETRY
	{ETATS_NEUTRE,						ActDeconnecte		},				//  EVTS_DISCONNECT
	{ETATS_NEUTRE,						ActMasterFailure	},				//  EVTS_MASTER_FAILURE
};

// Notifie au serveur DEvIO le status de l'équipement en cours de communication sur un canal donné

VOID UTWNotifyCurrentEquipmentStatus(PUTW_CONTEXT_CHANNEL psContextChannel, USHORT usStatus)
{

	UTWNotifyEquipmentStatus(psContextChannel->asEquipmentContext[psContextChannel->byUTWCurrentAdrLiaison].aucName,
						psContextChannel->asEquipmentContext[psContextChannel->byUTWCurrentAdrLiaison].hObjectHandle,
						usStatus);
}

// Cette fonction décode l'adresse de l'équipement introduite dans DevIo Studio pour
// initialiser les différénts champs du PDU niveau réseau (NPDU)
// Spécification de l'adressage réseau....(Réseau, station, porte, module, voie)
/*
VOID UTWFillAddrAndGATE(UCHAR *pucFrame, UCHAR* pucAddrStation, UCHAR ucGate)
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
            pucFrame[UTW_NPDU_OFFSET_NET]  = atoi(pcStr+strlen(UTW_PREFIXE_CONF_NET) );
        else
            pucFrame[UTW_NPDU_OFFSET_NET]  = 0;
 
        if (pcStr = strstr(pucAddrStation,UTW_PREFIXE_CONF_STAT))
            pucFrame[UTW_NPDU_OFFSET_STAT]  = atoi(pcStr+strlen(UTW_PREFIXE_CONF_STAT));
        else
            pucFrame[UTW_NPDU_OFFSET_STAT] = 0xFE;

        if (pcStr = strstr(pucAddrStation,UTW_PREFIXE_CONF_GATE))
            pucFrame[UTW_NPDU_OFFSET_GATE]  = atoi(pcStr+strlen(UTW_PREFIXE_CONF_GATE));
        else
            pucFrame[UTW_NPDU_OFFSET_GATE] = ucGate;

        if (pcStr = strstr(pucAddrStation,UTW_PREFIXE_CONF_MODULE))
            pucFrame[UTW_NPDU_OFFSET_MOD]  = atoi(pcStr+strlen(UTW_PREFIXE_CONF_MODULE));
        else
            pucFrame[UTW_NPDU_OFFSET_MOD]  = 0xFE;

        if (pcStr = strstr(pucAddrStation,UTW_PREFIXE_CONF_CHANNEL))
            pucFrame[UTW_NPDU_OFFSET_VOIE]  = atoi(pcStr+strlen(UTW_PREFIXE_CONF_CHANNEL));
        else
            pucFrame[UTW_NPDU_OFFSET_VOIE] = 0x64;

        pucFrame[UTW_LPDU_OFFSET_ADR_LIAISON]  = pucFrame[UTW_NPDU_OFFSET_VOIE] - 0x64;
    }
}
*/

// Fonction associé à la réception d'un polling

INT ActPolling(PVOID pvApplicationCtx)
{
INT iEvtCascade = DEVIO_STATEMACHINE_INHIBIT; // par défaut l'automate reste au NEUTRE
USHORT usErreur;							 // de la table de transition.
PUTW_CONTEXT_CHANNEL psContextChannel;
BYTE   abyLPDUSend[LEN_BUFFER_LPDU+1];
USHORT usStartIndice;
USHORT usIndiceEq;

	TECH_PROFILE_FUNC_BEGIN("ActPolling");

	memset(abyLPDUSend,0,sizeof(abyLPDUSend));

	// on caste le contexte banalisé des actions automates 
	psContextChannel = (PUTW_CONTEXT_CHANNEL)pvApplicationCtx;

	// création de la trame de réponse au polling <EOT> ou
	//	<DLE><STX><ADR_liaison><long><data_liaison><BCC>
	// ou silence si l'esclave n'est pas simulé par l'IE

	// Doit-on répondre au polling
	if(psContextChannel->asEquipmentContextCnx[psContextChannel->byUTWCurrentAdrLiaison].bCnx)
	{
		// oui cet esclave est connecté donc supporté par l'IE

//ED21102005 suite Bug introduction multi esclaves
		if ( psContextChannel->asEquipmentContextCnx[psContextChannel->byUTWCurrentAdrLiaison].bErroPolling )
		{
			psContextChannel->asEquipmentContextCnx[psContextChannel->byUTWCurrentAdrLiaison].bErroPolling = FALSE ;

			usStartIndice = 0;
			do
			{
				usIndiceEq = UTWFoundOneIndexEqWithAdrLiason(psContextChannel,psContextChannel->byUTWCurrentAdrLiaison,usStartIndice);
				// a-t-on des données à émettre :
				if(usIndiceEq < (UTW_MAX_EQUIPEMENT_LOGIQUE ))
				{
					// le maître est opérationnel
					psContextChannel->asEquipmentContext[usIndiceEq].bErroPolling = FALSE ;

					UTWNotifyEquipmentStatus(
						psContextChannel->asEquipmentContext[usIndiceEq].aucName,
						psContextChannel->asEquipmentContext[usIndiceEq].hObjectHandle,
						DEVIO_OK);
				}

				usStartIndice = usIndiceEq+1;

			}while(usIndiceEq != (UTW_MAX_EQUIPEMENT_LOGIQUE ));
		}

//JR   On peut avoir plusieur equipement logique à cette adresse on cherche sur tous les equipement logique si on a quelquechose
//	   à emmettre
	
		usIndiceEq = UTWFoundOneRequetWithAdrLiason(psContextChannel,psContextChannel->byUTWCurrentAdrLiaison,
													psContextChannel->asEquipmentContextCnx[psContextChannel->byUTWCurrentAdrLiaison].usStartIndice);

		psContextChannel->asEquipmentContextCnx[psContextChannel->byUTWCurrentAdrLiaison].usStartIndice = usIndiceEq + 1 ;

		if(psContextChannel->asEquipmentContextCnx[psContextChannel->byUTWCurrentAdrLiaison].usStartIndice >= UTW_MAX_EQUIPEMENT_LOGIQUE)
			psContextChannel->asEquipmentContextCnx[psContextChannel->byUTWCurrentAdrLiaison].usStartIndice = 0 ;


		if(psContextChannel->psCurrentSelecting)
		{
			psContextChannel->usIndiceEq = usIndiceEq;
			// création de la trame de sélecting
			abyLPDUSend[UTW_LPDU_OFFSET_DLE] = DLE ;
			abyLPDUSend[UTW_LPDU_OFFSET_STX] = STX ;

			// on crée l'adresse du NPDU (niveau adressage complet réseau)
			// la fonction retourne le numéro de PORTE calculé : ce numéro est utilisé pour association
			// des requêtes et réponses aux requêtes.
			UTWFillAddrAndGATE (abyLPDUSend,
				psContextChannel->asEquipmentContext[usIndiceEq].aucEquipmentAddress,
				psContextChannel->psCurrentSelecting->byIdQuestionReponse) ; // le numéro de PORTE est calculé automatiquement : il est utilisé pour les associations
							  // entre requête et réponse requète.	

			// initialisation des données à emettre, crées par la couche UNI-TE supérieure
			memcpy(&abyLPDUSend[UTW_NPDU_OFFSET_REQ],
					psContextChannel->psCurrentSelecting->aucPDU,
					psContextChannel->psCurrentSelecting->usPDULen);

			// taille des DATA dans le LPDU, avant bourrage des DLE, intégrant l'adressage réseau
			abyLPDUSend[UTW_LPDU_OFFSET_LEN_DATA] = 
									(BYTE)psContextChannel->psCurrentSelecting->usPDULen 
									+ (UTW_NPDU_OFFSET_REQ - UTW_NPDU_OFFSET_TYPE );  

			// finaliser la trame en placant les DLE de transparences et en calculant le BCC
			// obtenir la taille des données..
			psContextChannel->usLenLPDUSend = UTWDLEAndBCC(abyLPDUSend,psContextChannel->abyLPDUSend) ;  
			
			psContextChannel->usRetryCounter = psContextChannel->psCurrentSelecting->usRetryCounter ;	// première reprise

			//Emission complete vers la couche canal (RS232 ou TAPI ?)
			if ( ulMaxTimeMasterWait && psContextChannel->dMaxSendTime )
			{
				TECH_PROFILE_FUNC_BEGIN("DevIOLnkSendTime");
				TECH_PROFILE_DUMP(psContextChannel->abyLPDUSend, psContextChannel->usLenLPDUSend);
				usErreur = DevIOLnkSendTime(psContextChannel->aucChannelInterface,		// IC
					psContextChannel->aucChannelAddress,// canal
					"",
					DEVIO_RID_SEND_WITH_NO_ACK_TIME, // on n'a pas besoin
													 // de requête d'acquittement 
					psContextChannel->usLenLPDUSend, // longueur des data
					psContextChannel->abyLPDUSend, // Data a transmettre
					0L,
					psContextChannel->dMaxSendTime);
				TECH_PROFILE_FUNC_END;
			}
			else
			{
				TECH_PROFILE_FUNC_BEGIN("DevIOLnkSend");
				TECH_PROFILE_DUMP(psContextChannel->abyLPDUSend, psContextChannel->usLenLPDUSend);
				usErreur = DevIOLnkSend(psContextChannel->aucChannelInterface,		// IC
											psContextChannel->aucChannelAddress,// canal
											"",
											DEVIO_RID_SEND_WITH_NO_ACK,		 // on n'a pas besoin
																			 // de requête d'acquittement 
											psContextChannel->usLenLPDUSend, // longueur des data
											psContextChannel->abyLPDUSend, // Data a transmettre
											0L);
				TECH_PROFILE_FUNC_END;
			}

			if(!usErreur)
			{
				// utiliser le timer associé au canal, avec le temps de réponse ACK NACK configuré pour
				// l'équipement
				// on le démarre après la transmission car il y a probablement un temps de traitement 
				// par la couche canal et le timeout peut être petit...
				usErreur = DevIOTimerStart(psContextChannel->usIdxTimer,
							FALSE, // non périodique
							psContextChannel->asEquipmentContext[usIndiceEq].ulTimeout);

				if(!usErreur)
				{
					// on cascade avec l'événement indiquant qu'une trame a été émise.
					iEvtCascade = DEVIO_STATEMACHINE_OK;
				}
			}
		}
		else
		{
			// répondre par <EOT> : rien à dire...
			BYTE byEot = EOT;

			//Emission complete vers la couche canal (RS232 ou TAPI ?)
			if ( ulMaxTimeMasterWait && psContextChannel->dMaxSendTime )
			{
				TECH_PROFILE_FUNC_BEGIN("DevIOLnkSendTime");
				TECH_PROFILE_DUMP(&byEot, 1);
				usErreur = DevIOLnkSendTime(psContextChannel->aucChannelInterface,		// IC
					psContextChannel->aucChannelAddress,// canal
					"",
					DEVIO_RID_SEND_WITH_NO_ACK_TIME, // on n'a pas besoin
													 // de requête d'acquittement 
					1, // longueur des data
					&byEot, // Data a transmettre
					0L,
					psContextChannel->dMaxSendTime);
				TECH_PROFILE_FUNC_END;
			}
			else
			{
				TECH_PROFILE_FUNC_BEGIN("DevIOLnkSend");
				TECH_PROFILE_DUMP(&byEot, 1);
				usErreur = DevIOLnkSend(psContextChannel->aucChannelInterface,		// IC
										psContextChannel->aucChannelAddress,// canal
										"",
										DEVIO_RID_SEND_WITH_NO_ACK,		 // on n'a pas besoin
																		 // de requête d'acquittement 
										1, // longueur des data
										&byEot, // Data a transmettre
										0L);
				TECH_PROFILE_FUNC_END;
			}

		}

	}

	// surveillance du maitre
	DevIOTimerStop(psContextChannel->usIdxTimerPollingMaster);
	DevIOTimerStart(psContextChannel->usIdxTimerPollingMaster,
						FALSE, // non périodique
						ulTimeMasterPolling);

//JR
	// pour comptage des polling et sur un certain nombre,indiquer que le maître est "vivant"...
	usComptagePolling += 1  ;

	if((usComptagePolling % UTW_NB_POLLING_WITHOUT_RESPONSE) == 0)
	{
//JR	
		for(usIndiceEq = 0 ; usIndiceEq < UTW_MAX_EQUIPEMENT_LOGIQUE ; usIndiceEq++)
		{
			if(psContextChannel->asEquipmentContext[usIndiceEq].psQueueSelecting)
			{
				// tout les N polling, on vérifie si des questions ne sont pas restées sans réponses
				UTWFreeFifo(&psContextChannel->asEquipmentContext[usIndiceEq].psQueueSelecting,
								FALSE); // vidage sur temps maxi de présence
			}
		}
	}

	// par défaut iCascade = INHIBIT (si pas de PDU à émettre ou erreur)	

	TECH_PROFILE_FUNC_END;

return(iEvtCascade);
}

INT ActInattendu(PVOID pvApplicationCtx) // événement inattendu (et normalement impossible !)
{
INT iEvtCascade = DEVIO_STATEMACHINE_OK; // par défaut l'automate évolue en fonction de la table
PUTW_CONTEXT_CHANNEL psContextChannel;

	TECH_PROFILE_FUNC_BEGIN("ActInattendu");

	// on caste le contexte banalisé des actions automates 
	psContextChannel = (PUTW_CONTEXT_CHANNEL)pvApplicationCtx;

	TECH_PROFILE_FUNC_END;

return(iEvtCascade);
}

INT ActAcqSelecting(PVOID pvApplicationCtx) // réception d'un trame de "selecting" correcte issue du maître
{
INT iEvtCascade = DEVIO_STATEMACHINE_OK; // par défaut l'automate évolue en fonction
PUTW_CONTEXT_CHANNEL psContextChannel;
PDEVIOIEDLLSENDRECEIVE psRequestSelecting ;	 // sélecting en attente pour l'équipement
DEVIOIEDLLSENDRECEIVE sUnsollicitedRequest;		
USHORT usErreur;
BYTE byAck;
_DEVIO_STATUS sStatus;
USHORT usChannelUTWwithOffset,usChannelUTW;
USHORT usModuleUTW;

	TECH_PROFILE_FUNC_BEGIN("ActAcqSelecting");

	// on caste le contexte banalisé des actions automates 
	psContextChannel = (PUTW_CONTEXT_CHANNEL)pvApplicationCtx;

	// on acquitte l'équipement avec un ack, s'il ne s'agit pas d'une diffusion
	if(psContextChannel->byUTWCurrentAdrLiaison != UTW_ADR_LIAISON_DIFFUSION)
	{
		byAck = ACK ;

		if ( ulMaxTimeMasterWait && psContextChannel->dMaxSendTime )
		{
			TECH_PROFILE_FUNC_BEGIN("DevIOLnkSendTime");
			TECH_PROFILE_DUMP(&byAck, 1);
			usErreur = DevIOLnkSendTime(psContextChannel->aucChannelInterface,		// IC
				psContextChannel->aucChannelAddress,// canal
				"",
				DEVIO_RID_SEND_WITH_NO_ACK_TIME, // on n'a pas besoin
												 // de requête d'acquittement 
				1, // longueur des data
				&byAck, // Data a transmettre
				0L,
				psContextChannel->dMaxSendTime);
			TECH_PROFILE_FUNC_END;
		}
		else
		{
			TECH_PROFILE_FUNC_BEGIN("DevIOLnkSend");
			TECH_PROFILE_DUMP(&byAck, 1);
			usErreur = DevIOLnkSend(psContextChannel->aucChannelInterface,		// IC
												psContextChannel->aucChannelAddress,// canal
												"",
												DEVIO_RID_SEND_WITH_NO_ACK,		 // on n'a pas besoin
																				 // de requête d'acquittement 
												1, // longueur des data
												&byAck, // Data a transmettre
												0L);
			TECH_PROFILE_FUNC_END;
		}
	}
	// on teste le numéro de PORTE : ce dernier placé lors du sélecting (question)
	// permet de faire l'association entre les requêtes et les réponses aux requêtes
	// il se peut bien sur que le distant cause sans qu'on lui ai demandé quelque chose...
	
	// pas d'erreurs de communication a signaler
	memset(&sStatus,0,sizeof(sStatus) );

//JR il faut retrouver l'index de l'équipement pour identifier le psRequestSelecting
	usChannelUTWwithOffset = psContextChannel->abyLPDUReceive[UTW_NPDU_OFFSET_VOIE];
	usModuleUTW			   = psContextChannel->abyLPDUReceive[UTW_NPDU_OFFSET_MOD];
	if(usChannelUTWwithOffset >= UTW_OFFSET_CHANNEL_UTW)
		usChannelUTW = usChannelUTWwithOffset - UTW_OFFSET_CHANNEL_UTW;
	else
		usChannelUTW = usChannelUTWwithOffset;

	psContextChannel->usIndiceEq = UTWRetrieveIndexEq(psContextChannel,psContextChannel->byUTWCurrentAdrLiaison,usModuleUTW,usChannelUTW);

	psRequestSelecting = UTWApplicationReponseRequest(psContextChannel,sStatus,TRUE);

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
		
		// pour la couche supérieure
		pUTWApplicationReceive(&sUnsollicitedRequest);
	}

	TECH_PROFILE_FUNC_END;

return(iEvtCascade);
}

// Fonction associée à la gestion des reprises des émissions de la dernire LPDU émise
// Si toute les reprises ont été consommées, la fonction cascade lévénement EVTS_MAX_REPRISE et
// l'échange du selecting en attente  sera estimé infructueux (cf ActMaxRetry().

INT ActRetry(PVOID pvApplicationCtx)	// reprise de la dernière séquence
{
INT iEvtCascade = DEVIO_STATEMACHINE_OK; // par défaut l'automate évolue en fonction
PUTW_CONTEXT_CHANNEL psContextChannel;

	TECH_PROFILE_FUNC_BEGIN("ActRetry");

	// on caste le contexte banalisé des actions automates 
	psContextChannel = (PUTW_CONTEXT_CHANNEL)pvApplicationCtx;

	// stopper le timer associé au canal, dans le cas ou l'erreur n'est pas une extiration du temps 
	// de réponse... exemple : NACK
	DevIOTimerStop(psContextChannel->usIdxTimer);

	// l'équipement est un peu dur d'oreille...
	// incrémenter le compteur de reprises
	psContextChannel->usRetryCounter += 1 ;

	if(psContextChannel->usRetryCounter > 
		psContextChannel->asEquipmentContext[psContextChannel->usIndiceEq].usMaxRetry)
	{
		// on cascade sur l'action ActMaxRetry.
		iEvtCascade = EVTS_MAX_RETRY ;
	}
	else
	{
		psContextChannel->psCurrentSelecting->bProcess = FALSE;
		psContextChannel->psCurrentSelecting->usRetryCounter = psContextChannel->usRetryCounter;

		// RAZ des contextes d'émission
		psContextChannel->usLenLPDUSend = 0 ;
	}

	TECH_PROFILE_FUNC_END;

return(iEvtCascade);
}

// fonction associée à la consommation de toutes les reprises de communication sur le LDPU
// Le selecting en attente est estimé comme non transférable.
INT ActMaxRetryPolling(PVOID pvApplicationCtx)	// toutes les reprises consommées;
{
INT iEvtCascade = DEVIO_STATEMACHINE_OK; // par défaut l'automate évolue en fonction
PUTW_CONTEXT_CHANNEL psContextChannel;
_DEVIO_STATUS sStatus;

	TECH_PROFILE_FUNC_BEGIN("ActMaxRetryPolling");

	// on caste le contexte banalisé des actions automates 
	psContextChannel = (PUTW_CONTEXT_CHANNEL)pvApplicationCtx;

	// on notifie à la couche supérieure que le sélecting en cours n'est pas passé.
	// on libère le sélecting

	// erreurs de communication a signaler
	memset(&sStatus,0,sizeof(sStatus) );
	sStatus.usEquipment = DEVIO_MAX_ECHANGES;

	UTWApplicationReponseRequest(psContextChannel,sStatus,FALSE);

	// plus de sélecting en cours
	psContextChannel->psCurrentSelecting = NULL ;

	// RAZ des contextes d'émission
	psContextChannel->usLenLPDUSend = 0 ;

	TECH_PROFILE_FUNC_END;

return(iEvtCascade);
}

// Le selecting en attente est transféré
INT ActPDUPollingSend(PVOID pvApplicationCtx)	// toutes les reprises consommées;
{
INT iEvtCascade = DEVIO_STATEMACHINE_OK; // par défaut l'automate évolue en fonction
PUTW_CONTEXT_CHANNEL psContextChannel;
_DEVIO_STATUS sStatus;

	TECH_PROFILE_FUNC_BEGIN("ActPDUPollingSend");

	// on caste le contexte banalisé des actions automates 
	psContextChannel = (PUTW_CONTEXT_CHANNEL)pvApplicationCtx;

	// on notifie à la couche supérieure que le sélecting en cours n'est pas passé.
	// on libère le sélecting

	// erreurs de communication a signaler : pas d'erreur
	memset(&sStatus,0,sizeof(sStatus) );

	UTWApplicationReponseRequest(psContextChannel,sStatus,FALSE);

	// plus de sélecting en cours
	psContextChannel->psCurrentSelecting = NULL ;

	// RAZ des contextes d'émission
	psContextChannel->usLenLPDUSend = 0 ;

	TECH_PROFILE_FUNC_END;

return(iEvtCascade);
}

INT ActDeconnecte(PVOID pvApplicationCtx)	// reprise de la dernière séquence
{
INT iEvtCascade = DEVIO_STATEMACHINE_OK; // par défaut l'automate évolue en fonction
PUTW_CONTEXT_CHANNEL psContextChannel;

	TECH_PROFILE_FUNC_BEGIN("ActDeconnecte");

	// on caste le contexte banalisé des actions automates 
	psContextChannel = (PUTW_CONTEXT_CHANNEL)pvApplicationCtx;

	// RAZ des contextes d'émission
	psContextChannel->usLenLPDUSend = 0 ;

	TECH_PROFILE_FUNC_END;

return(iEvtCascade);
}

INT ActMasterFailure(PVOID pvApplicationCtx)	// perte du maître
{
INT iEvtCascade = DEVIO_STATEMACHINE_OK; // par défaut l'automate évolue en fonction
PUTW_CONTEXT_CHANNEL psContextChannel;
_DEVIO_STATUS sStatus;
USHORT usCmp;
USHORT usStartIndice, usIndiceEq ;

	TECH_PROFILE_FUNC_BEGIN("ActMasterFailure");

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
		if(psContextChannel->asEquipmentContextCnx[usCmp].bCnx)
		{

			if ( !psContextChannel->asEquipmentContextCnx[usCmp].bErroPolling )
			{
				psContextChannel->asEquipmentContextCnx[usCmp].bErroPolling = TRUE ;

				usStartIndice = 0 ;
				do
				{
					usIndiceEq = UTWFoundOneIndexEqWithAdrLiason(psContextChannel,usCmp,usStartIndice);
					// a-t-on des données à émettre :
					if(usIndiceEq < (UTW_MAX_EQUIPEMENT_LOGIQUE ))
					{
						// le maître est opérationnel
						psContextChannel->asEquipmentContext[usIndiceEq].bErroPolling = TRUE ;

						UTWNotifyEquipmentStatus(psContextChannel->asEquipmentContext[usIndiceEq].aucName,
										psContextChannel->asEquipmentContext[usIndiceEq].hObjectHandle,
										sStatus.usEquipment);
					}

					usStartIndice = usIndiceEq+1;

				}while(usIndiceEq != (UTW_MAX_EQUIPEMENT_LOGIQUE ));
			}
		}
	}


	// on acquitte négativement tous les sélecting émis, en attente de réponse couche UNI-TE...
	for(usIndiceEq = 0 ; usIndiceEq < UTW_MAX_EQUIPEMENT_LOGIQUE ; usIndiceEq++)
	{
		if(psContextChannel->asEquipmentContext[usIndiceEq].psQueueSelecting)
		{
			UTWFreeFifo(&psContextChannel->asEquipmentContext[usIndiceEq].psQueueSelecting, TRUE);
		}
	}

	// plus de sélecting en cours
	psContextChannel->psCurrentSelecting = NULL ;
	// RAZ des contextes d'émission
	psContextChannel->usLenLPDUSend = 0 ;

	// pour comptage des polling et sur un certain nombre,indiquer que le maître est "vivant"...
	usComptagePolling = 0 ;

	TECH_PROFILE_FUNC_END;

return(iEvtCascade);
}


VOID UTWSlaveStateMachineSetup(PUTW_CONTEXT_CHANNEL psContextChannel)
{
	// on réinitialise l'automates d'états finis (ou presque fini ?...)
	// petite ruse car d'habitude on ne fait qu'une initialisation par programme,
	DevIOStateMachineSetup(
				&psContextChannel->hStateMachine,
				sUtwSlaveTransitions,
				MAX_ETATS,MAX_EVTS,
				"UniTelWay", 
				ETATS_NEUTRE,
				(PVOID)psContextChannel);
}