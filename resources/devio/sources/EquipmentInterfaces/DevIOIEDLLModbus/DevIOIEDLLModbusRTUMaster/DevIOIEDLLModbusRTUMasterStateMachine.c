//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 01 69 18 73 00				                  |
//                      Fax:   01 69 07 85 53					              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2006					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------
/******************************************************************************/
/**																		     **/
/** FILE NAME: DEVIOIEDLLModbusRTUmasterStateMachine.c			V1.0		 **/	
/**																		     **/
/**   COMMENTS:															     **/
/**																		     **/
/**   Fichier couches Liaison / réseau UNITELWAY Maître)					 **/
/**																			 **/
/**		Automate et actions associé à la fonction mâitre ModbusRTU			 **/

/**		Serveur DevIO 
/**		-------------------------------									     
/**		IE DevIO : DevIOIEMODBUS.exe ou autre (DevIOIExxxxxx...)			 **/
/**		-------------------------------
/**		IEDLL :    DevIOIEDLLModbusRTUMaster.dll 
/**		-------------------------------
/**		IC DevIO : DevIOICRs232.exe ou DevIOICTapi.exe
/**																		     **/
/**																			 **/
/**		WINDOWS :		DEVIOIEDLLModbusRTUMaster (.lib)	(.DLL)			 **/
/**																		     **/
/**   REFERENCES  :														     **/
/**																		     **/
/** (c) Technilog - Gif Sur Yvette -							2006		 **/
/**--------------------------------------------------------------------------**/																	
/**	Historicals Informations :												 **/
/**	23/08/2004	Création en vue de la laison Maître							 **/
/******************************************************************************/

#include "windows.h"		// include standard WINDOWS

#include "devio.h"		// include API DevIO : pour application et IE, IC
#include "deviokit.h"	// include propre au IE et IC : interface entre les couches serveur, IE, IC

#include "DevioIEModbusAddress.h"	// include propre à  ModbusRTU : prefixe d'adressage en configuration


#include "DevioIEDLLModbus.h"	// include propre aux interfaces DLL ModbusRTU maître - esclave
#include "DevioIEDLLModbusInternal.h"	// include propre à la DLL ModbusRTU Maître


// Définition de l'automate associé à la communication du maître (liaison - réseau) avec un équipement
// esclave

DEVIO_STATEMACHINE_TRANSITIONS sModbusRTUMasterTransitions[MAX_STATE_RTU_MASTER*MAX_EVT_RTU_MASTER] = {
//Etat de départ : ETAT_NEUTRE								Evénement:						cascades
{ETAT_NEUTRE,			ActConnection				},	//  EVTRTUM_CONNECTION,
{ETAT_NEUTRE,			ActDisconnection			},	//  EVTRTUM_DISCONNECTION,
{ETAT_NEUTRE,			ActIncomingConnection		},	//  EVTRTUM_INCOMING_CONNECTION,
{ETAT_WAIT_RESPONSE,	ActSend						},	//  EVTRTUM_REQUEST,				EVTRTUM_WAIT_SWITCH_SLAVE_TO_MASTER, EVTRTUM_LPDU_OK, EVTRTUM_ERROR, EVTRTUM_MAX_RETRY, DEVIO_STATEMACHINE_INHIBIT
{ETAT_NEUTRE,			ActUnsolicitedOk			},	//	EVTRTUM_LPDU_OK,
{ETAT_NEUTRE,			ActUnsolicitedErr			},	//	EVTRTUM_LPDU_ERROR,
{ETAT_NEUTRE,			ActInattendu				},	//	EVTRTUM_TIMEOUT_RESPONSE,
{ETAT_NEUTRE,			ActUnsolicitedErr			},	//	EVTRTUM_TIMEOUT_FLUX,
{ETAT_NEUTRE,			ActInattendu				},	//	EVTRTUM_MAX_RETRY
{ETAT_NEUTRE,			ActInattendu				},	//	EVTRTUM_ERROR
{ETAT_NEUTRE,			ActInattendu				},	//	EVTRTUM_END_WAIT
{ETAT_NEUTRE,			ActInattendu				},	//	EVTRTUM_WAIT_VIDEOTEXT
{ETAT_NEUTRE,			ActInattendu				},	//	EVTRTUM_WAIT_SWITCH_SLAVE_TO_MASTER

//Etat de départ : ETAT_WAIT_RESPONSE						Evénement:
{ETAT_WAIT_RESPONSE,	ActInattendu				},	//  EVTRTUM_CONNECTION,
{ETAT_NEUTRE,			ActDisconnection			},	//  EVTRTUM_DISCONNECTION,
{ETAT_WAIT_RESPONSE,	ActIncomingConnection		},	//  EVTRTUM_INCOMING_CONNECTION,
{ETAT_WAIT_RESPONSE,	ActNoAction					},	//  EVTRTUM_REQUEST,
{ETAT_WAIT,				ActPDUOk					},	//	EVTRTUM_LPDU_OK,
{ETAT_NEUTRE,			ActNoAnswer					},	//	EVTRTUM_LPDU_ERROR,
{ETAT_NEUTRE,			ActNoAnswer					},	//	EVTRTUM_TIMEOUT_RESPONSE,
{ETAT_WAIT,				ActPDUErr					},	//	EVTRTUM_TIMEOUT_FLUX,
{ETAT_WAIT,				ActMaxRetry					},	//	EVTRTUM_MAX_RETRY
{ETAT_NEUTRE,			ActSendError				},	//	EVTRTUM_ERROR,					EVTRTUM_REQUEST
{ETAT_NEUTRE,			ActNoAction					},	//	EVTRTUM_END_WAIT
{ETAT_WAIT,				ActWaitSwitchSlaveToMaster	},	//	EVTRTUM_WAIT_VIDEOTEXT
{WAIT_SLAVE_TO_MASTER,	ActWaitSwitchSlaveToMaster	},	//	EVTRTUM_WAIT_SWITCH_SLAVE_TO_MASTER

//Etat de départ : ETAT_WAIT								Evénement:
{ETAT_WAIT,				ActInattendu				},	//  EVTRTUM_CONNECTION,
{ETAT_NEUTRE,			ActDisconnection			},	//  EVTRTUM_DISCONNECTION,
{ETAT_WAIT,				ActIncomingConnection		},	//  EVTRTUM_INCOMING_CONNECTION,
{ETAT_WAIT,				ActNoAction					},	//  EVTRTUM_REQUEST,
{ETAT_WAIT,				ActUnsolicitedErr			},	//	EVTRTUM_LPDU_OK,
{ETAT_WAIT,				ActUnsolicitedErr			},	//	EVTRTUM_LPDU_ERROR,
{ETAT_WAIT,				ActInattendu				},	//	EVTRTUM_TIMEOUT_RESPONSE,
{ETAT_WAIT,				ActUnsolicitedErr			},	//	EVTRTUM_TIMEOUT_FLUX,
{ETAT_WAIT,				ActInattendu				},	//	EVTRTUM_MAX_RETRY
{ETAT_WAIT,				ActInattendu				},	//	EVTRTUM_ERROR
{ETAT_NEUTRE,			ActNextRequest				},	//	EVTRTUM_END_WAIT,				EVTRTUM_REQUEST
{ETAT_WAIT,				ActInattendu				},	//	EVTRTUM_WAIT_VIDEOTEXT
{WAIT_SLAVE_TO_MASTER,	ActWaitSwitchSlaveToMaster	},	//	EVTRTUM_WAIT_SWITCH_SLAVE_TO_MASTER

//Etat de départ : WAIT_SLAVE_TO_MASTER						Evénement:
{WAIT_SLAVE_TO_MASTER,	ActInattendu				},	//  EVTRTUM_CONNECTION,
{ETAT_NEUTRE,			ActDisconnection			},	//  EVTRTUM_DISCONNECTION,
{WAIT_SLAVE_TO_MASTER,	ActIncomingConnection		},	//  EVTRTUM_INCOMING_CONNECTION,
{WAIT_SLAVE_TO_MASTER,	ActNoAction					},	//  EVTRTUM_REQUEST,
{WAIT_SLAVE_TO_MASTER,	ActUnsolicitedErr			},	//	EVTRTUM_LPDU_OK,
{WAIT_SLAVE_TO_MASTER,	ActUnsolicitedErr			},	//	EVTRTUM_LPDU_ERROR,
{WAIT_SLAVE_TO_MASTER,	ActInattendu				},	//	EVTRTUM_TIMEOUT_RESPONSE,
{WAIT_SLAVE_TO_MASTER,	ActUnsolicitedErr			},	//	EVTRTUM_TIMEOUT_FLUX,
{WAIT_SLAVE_TO_MASTER,	ActInattendu				},	//	EVTRTUM_MAX_RETRY
{WAIT_SLAVE_TO_MASTER,	ActInattendu				},	//	EVTRTUM_ERROR
{ETAT_NEUTRE,			ActPDUOk					},	//	EVTRTUM_END_WAIT,				EVTRTUM_REQUEST
{WAIT_SLAVE_TO_MASTER,	ActInattendu				},	//	EVTRTUM_WAIT_VIDEOTEXT
{WAIT_SLAVE_TO_MASTER,	ActInattendu				}	//	EVTRTUM_WAIT_SWITCH_SLAVE_TO_MASTER
};


USHORT ModbusStartPLStateMachine(PMODBUS_CONTEXT_CHANNEL psContextChannel)
{
USHORT usErreur = DEVIO_OK;
	
	DevIOStateMachineSetup(
						&psContextChannel->hStateMachine,
						sModbusRTUMasterTransitions,
						MAX_STATE_RTU_MASTER,
						MAX_EVT_RTU_MASTER,  
						"Modbus", 
						ETAT_NEUTRE,
						psContextChannel);

return(usErreur);
}

INT ActInattendu(PVOID pvApplicationCtx) // événement inattendu (et normalement impossible !)
{
INT iEvtCascade = DEVIO_STATEMACHINE_OK; // par défaut l'automate évolue en fonction de la table
PMODBUS_CONTEXT_CHANNEL psContextChannel;

	// on caste le contexte banalisé des actions automates 
	psContextChannel = (PMODBUS_CONTEXT_CHANNEL)pvApplicationCtx;

	DevIOScreenMsg(DEVIO_SCR_RED,"\nMODBUS ActInattendu : State machine event ? <%s><%s> ",
									psContextChannel->aucChannelInterface,
									psContextChannel->aucChannelAddress) ;			

return(iEvtCascade);
}

INT ActSend(PVOID pvApplicationCtx) // émission de la trame de "selecting"
{
INT iEvtCascade = DEVIO_STATEMACHINE_OK; // par défaut l'automate évolue en fonction de la table
PMODBUS_CONTEXT_CHANNEL psContextChannel;
USHORT usErreur;
PDEVIOIEDLLSENDRECEIVE psRequestSend;
USHORT usCRC,usIndiceEq;

	// on caste le contexte banalisé des actions automates 
	psContextChannel = (PMODBUS_CONTEXT_CHANNEL)pvApplicationCtx;

	if(!psContextChannel->psCurrentRequest)
	{
		// on dépile la demande la plus ancienne, en attente d'émission sur cette voie.
		DevIOMutexRequest(psContextChannel->hSemSynchroFifo, DEVIO_WAIT_MUTEX);

		psRequestSend =	ModbusGetRequestInQueue(psContextChannel,
												&usIndiceEq);

		DevIOMutexRelease(psContextChannel->hSemSynchroFifo);

		if(psRequestSend)
		{
			if(psRequestSend->bModbusSlaveReponse)
			{
				// temps intercaractère : 
				psContextChannel->ulTimeFluxRecept = DEFAULT_PARAMETER_TIME_FLOW;
			}
			else
			{
				// on a une demande, on mémorise l'indice de l'équipement concerné, dans le contexte du canal..
				psContextChannel->usIndiceCourantEq = usIndiceEq; 
				
				// temps intercaractère : 
				psContextChannel->ulTimeFluxRecept = (INT)ModbusExtractParameterInt(
													psRequestSend->aucEquipmentParameters,
													PARAMETER_TIME_FLOW,DEFAULT_PARAMETER_TIME_FLOW);
			}

			if(psContextChannel->ulTimeFluxRecept == DEFAULT_PARAMETER_TIME_FLOW)
			{
				// pas de paramètre spécifié pour l'équipement ou valeur par défaut du paramètre =>
				// on regarde si une valeur est précisée pour l'interface IE
				psContextChannel->ulTimeFluxRecept = (INT)ModbusExtractParameterInt(
												sIEInitialisation.sEquipmentInterface.aucArguments,
												PARAMETER_TIME_FLOW,DEFAULT_PARAMETER_TIME_FLOW);
			}

			// une requête en cours
			psContextChannel->psCurrentRequest = psRequestSend;

			if ( psRequestSend->byModbusFunction != 0 )
			{
				// on formatte la trame a émettre

				// adresse de l'équipement au sens liaison MODBUS RTU maître
				// on mémorise pour comparaison avec la trame reçue...cf handler
				//
				psContextChannel->byModbusCurrentLinkAddress
					= psContextChannel->abyLPDUSend[MODBUS_RTU_LPDU_OFFSET_ADR_LIAISON]
					= psRequestSend->byModbusAddress;

				// Fonction MODBUS 
				psContextChannel->abyLPDUSend[MODBUS_RTU_LPDU_OFFSET_FUNCTION_LIAISON] 
										= psRequestSend->byModbusFunction ;	

				// copy des longueurs et data
				memcpy(&psContextChannel->abyLPDUSend[MODBUS_RTU_LPDU_OFFSET_DATA_LIAISON],
							psRequestSend->abyPDU,psRequestSend->usPDULen);

				// insersion du CRC : calcul sur tout le message => longueur des data + Adr + Fct 
				// soit LEN_DATA + 2 ;
				usCRC = ModbusCRC16(&psContextChannel->abyLPDUSend[MODBUS_RTU_LPDU_OFFSET_ADR_LIAISON],
									(USHORT)(psRequestSend->usPDULen + 2) );

				// poids Faible du CRC en premier
				psContextChannel->abyLPDUSend[MODBUS_RTU_LPDU_OFFSET_DATA_LIAISON
										+ psRequestSend->usPDULen]	=  usCRC % 256 ;
				// poids FORT du CRC en second
				psContextChannel->abyLPDUSend[MODBUS_RTU_LPDU_OFFSET_DATA_LIAISON
										+ psRequestSend->usPDULen+1] =  usCRC / 256 ;

				// longueur totale du PDU modbus 
				// ADR FCT DATA CRC16_F CRC16_f
				psContextChannel->usLenLPDUSend = psRequestSend->usPDULen + 4 ;
			}
			else
			{
				// copy des longueurs et data
				memcpy(&psContextChannel->abyLPDUSend[0],
							psRequestSend->abyPDU,psRequestSend->usPDULen);

				psContextChannel->usLenLPDUSend = psRequestSend->usPDULen;
			}

			psContextChannel->usRetryCounter = 0 ;	// pas de reprise à ce stade..

			// Fonctionnement ou non en VRAI maître-esclave :
			psContextChannel->bModbusProcessUnsollicitedData = psRequestSend->bModbusProcessUnsollicitedData ;

			psContextChannel->bSwitchFromVideotext = FALSE;
		}
	}
	else
	{
		psRequestSend = psContextChannel->psCurrentRequest;
	}

	if(psRequestSend)
	{
		if(	psRequestSend->bModbusSlaveReponse ||
			psContextChannel->usRetryCounter
				< psContextChannel->psEquipmentContext[psContextChannel->usIndiceCourantEq].usMaxRetry )
		{
			if( psContextChannel->bSwitchFromVideotext )
			{
				psContextChannel->bSwitchFromVideotext = FALSE;

				DevIOScreenMsg(DEVIO_SCR_BLACK,"\nMODBUS ActSend Switching from videotext on <%s> <%s> ",
												psContextChannel->aucChannelInterface,
												psContextChannel->aucChannelAddress);
				ModbusPDUDump( NAPBUS_SWITCH_FROM_VIDEOTEXT, (USHORT) strlen(NAPBUS_SWITCH_FROM_VIDEOTEXT) );

				//Emission d'une trame de fin de videotext vers la couche canal (RS232 ou TAPI ?)
				usErreur = DevIOLnkSend(psContextChannel->aucChannelInterface,		// IC
												psContextChannel->aucChannelAddress,// canal
												psRequestSend->aucEquipmentCallAddress,
												DEVIO_RID_SEND_WITH_NO_ACK,		 // on n'a pas besoin
																				 // de requête d'acquittement
												strlen(NAPBUS_SWITCH_FROM_VIDEOTEXT), // longueur des data
												NAPBUS_SWITCH_FROM_VIDEOTEXT, // Data a transmettre
												0L);

				if(!usErreur)
				{
					iEvtCascade = EVTRTUM_WAIT_VIDEOTEXT;
				}
				else
				{
					DevIOScreenMsg(DEVIO_SCR_RED,"\nMODBUS ActSend videotext EVTRTUM_ERROR <%u>/<%u> on <%s> <%s>",
						psContextChannel->usRetryCounter,
						psContextChannel->psEquipmentContext[psContextChannel->usIndiceCourantEq].usMaxRetry,
						psContextChannel->aucChannelInterface,
						psContextChannel->aucChannelAddress) ;			

					// un gros problème système : retour vers le futur....
					iEvtCascade = EVTRTUM_ERROR ;
				}
			}
			else
			{
				if(	psRequestSend->bModbusSlaveReponse )
				{
					DevIOScreenMsg(DEVIO_SCR_BLACK,"\nMODBUS ActSend <%s><%s>=>@%u Fct%u Len%u on <%s><%s> TFLUX=%lu ",
												psRequestSend->aucEquipmentCallAddress,
												psRequestSend->aucEquipmentAddress,
												psRequestSend->byModbusAddress,
												psRequestSend->byModbusFunction,
												psRequestSend->usPDULen,
												psContextChannel->aucChannelInterface,
												psContextChannel->aucChannelAddress,
												psContextChannel->ulTimeFluxRecept) ;			
				}
				else
				{
					DevIOScreenMsg(DEVIO_SCR_BLACK,"\nMODBUS ActSend %u/%u <%s><%s>=>@%u Fct%u Len%u on <%s><%s> TFLUX=%lu ",
												psContextChannel->usRetryCounter,
												psContextChannel->psEquipmentContext[psContextChannel->usIndiceCourantEq].usMaxRetry,
												psRequestSend->aucEquipmentCallAddress,											
												psRequestSend->aucEquipmentAddress,
												psRequestSend->byModbusAddress,
												psRequestSend->byModbusFunction,
												psRequestSend->usPDULen,
												psContextChannel->aucChannelInterface,
												psContextChannel->aucChannelAddress,
												psContextChannel->ulTimeFluxRecept) ;			

					psContextChannel->usRetryCounter++;
				}

				ModbusPDUDump(psContextChannel->abyLPDUSend, psContextChannel->usLenLPDUSend);

				psContextChannel->usLenLPDUReceive = 0 ; // zéro octets reçus
				psContextChannel->usLenLPDUExpected  = 0; // zéro octets attendu pour l'instant
				DevIOTimerStop(psContextChannel->usIdxTimerFluxRecept); 

				//Emission complete vers la couche canal (RS232 ou TAPI ?)
				usErreur = DevIOLnkSend(psContextChannel->aucChannelInterface,		// IC
												psContextChannel->aucChannelAddress,// canal
												psRequestSend->aucEquipmentCallAddress,
												DEVIO_RID_SEND_WITH_NO_ACK,		 // on n'a pas besoin
																				 // de requête d'acquittement 
												psContextChannel->usLenLPDUSend, // longueur des data
												psContextChannel->abyLPDUSend, // Data a transmettre
												psContextChannel->ulControlFlag);

				if(!usErreur)
				{
					if(	!psRequestSend->bModbusSlaveReponse &&
						psContextChannel->abyLPDUSend[MODBUS_RTU_LPDU_OFFSET_ADR_LIAISON]
							!= MODBUS_ADR_LIAISON_DIFFUSION )
					{
						// utiliser le timer associé au canal, avec le temps de réponse configuré pour
						// l'équipmeent
						// on le démarre après la transmission car il y a probablement un temps de traitement 
						// par la couche canal et le timeout peut être petit...
						usErreur = DevIOTimerStart(
							psContextChannel->usIdxTimer,
							FALSE, // non périodique
							psContextChannel->psEquipmentContext[psContextChannel->usIndiceCourantEq].ulTimeout);
					}
					else
					{
						if ( psContextChannel->psCurrentRequest->bModbusSlaveReponse &&
							!psContextChannel->psCurrentRequest->bModbusProcessUnsollicitedData )
						{
							// Dernière trame émise en mode esclave. La prochaine sera en mode maître
							iEvtCascade = EVTRTUM_WAIT_SWITCH_SLAVE_TO_MASTER;
						}
						else
						{
							// diffusion d'un PDU ou trame émise en mode esclave => pas d'attente de réponse...
							iEvtCascade = EVTRTUM_LPDU_OK ;
						}
					}
				}
				else
				{
					DevIOScreenMsg(DEVIO_SCR_RED,"\nMODBUS ActSend EVTRTUM_ERROR <%u>/<%u> on <%s> <%s>",
						psContextChannel->usRetryCounter,
						psContextChannel->psEquipmentContext[psContextChannel->usIndiceCourantEq].usMaxRetry,
						psContextChannel->aucChannelInterface,
						psContextChannel->aucChannelAddress) ;			

					// un gros problème système : retour vers le futur....
					iEvtCascade = EVTRTUM_ERROR ;
				}
			}
		}
		else
		{
			DevIOScreenMsg(DEVIO_SCR_RED,"\nMODBUS ActSend MAX Retry <%u>/<%u> on <%s> <%s>",
					psContextChannel->usRetryCounter,
					psContextChannel->psEquipmentContext[psContextChannel->usIndiceCourantEq].usMaxRetry,
					psContextChannel->aucChannelInterface,
					psContextChannel->aucChannelAddress) ;			

			// toutes les reprises ont été faites....
			iEvtCascade = EVTRTUM_MAX_RETRY ;
		}
	}
	else
	{
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nMODBUS ActSend Nothing ?? on <%s> <%s>",
									psContextChannel->aucChannelInterface,
									psContextChannel->aucChannelAddress) ;			
		// rien en file à émettre
		iEvtCascade = DEVIO_STATEMACHINE_INHIBIT;
	}

return(iEvtCascade);
}

INT ActNoAnswer(PVOID pvApplicationCtx) // pas de réponse ou erreur de com
{
INT iEvtCascade = DEVIO_STATEMACHINE_OK; // par défaut l'automate évolue en fonction de la table
PMODBUS_CONTEXT_CHANNEL psContextChannel;

	// on caste le contexte banalisé des actions automates 
	psContextChannel = (PMODBUS_CONTEXT_CHANNEL)pvApplicationCtx;

	// on arrête le timer de contrôle de flux
	DevIOTimerStop(psContextChannel->usIdxTimerFluxRecept);

	// on arrête le timer d'attente réponse
	DevIOTimerStop(psContextChannel->usIdxTimer);

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\nMODBUS ActNoAnswer on <%s> <%s>",
				psContextChannel->aucChannelInterface,
				psContextChannel->aucChannelAddress) ;			

	psContextChannel->usLenLPDUReceive = 0 ; // zéro octets reçus
	psContextChannel->usLenLPDUExpected = 0;

	// on considère la trame comme non reçue....
	// on repart pour un tour d'émission du dernier PDU ou pour un MAX reprises...

	// on empile un événement EVTRTUM_REQUEST
	ModbusPushChannelEventStateMachine( psContextChannel, EVTRTUM_REQUEST );

return(iEvtCascade);
}

INT ActPDUErr(PVOID pvApplicationCtx) // mauvais PDU
{
INT iEvtCascade = DEVIO_STATEMACHINE_OK; // par défaut l'automate évolue en fonction de la table
PMODBUS_CONTEXT_CHANNEL psContextChannel;

	// on caste le contexte banalisé des actions automates 
	psContextChannel = (PMODBUS_CONTEXT_CHANNEL)pvApplicationCtx;

	// on arrête le timer de contrôle de flux
	DevIOTimerStop(psContextChannel->usIdxTimerFluxRecept);

	// on arrête le timer d'attente réponse
	DevIOTimerStop(psContextChannel->usIdxTimer);

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\nMODBUS ActPDUErr on <%s> <%s>",
				psContextChannel->aucChannelInterface,
				psContextChannel->aucChannelAddress) ;			

	psContextChannel->usLenLPDUReceive = 0 ; // zéro octets reçus
	psContextChannel->usLenLPDUExpected = 0;

	// On attendait un PDU Napbus mais on a reçu autre chose (probablement du Videotext)
	if ( psContextChannel && psContextChannel->psCurrentRequest )
		psContextChannel->bSwitchFromVideotext = psContextChannel->psCurrentRequest->bSwitchFromVideotext;

	// on considère la trame comme non reçue....
	// on repart pour un tour d'émission du dernier PDU ou pour un MAX reprises...

	if ( psContextChannel->ulTimeFluxRecept )
	{
		// on déclenche le timer d'attente inter cycle
		DevIOTimerStart(psContextChannel->usIdxTimerWait,
						FALSE, // non périodique
						psContextChannel->ulTimeFluxRecept);
	}
	else
	{
		// on empile un événement EVTRTUM_END_WAIT immédiatement
		ModbusPushChannelEventStateMachine( psContextChannel, EVTRTUM_END_WAIT );
	}

return(iEvtCascade);
}

INT ActPDUOk(PVOID pvApplicationCtx) // réception d'un PDU qui est correct
{
INT		iEvtCascade = DEVIO_STATEMACHINE_OK; // par défaut l'automate évolue en fonction de la table
PMODBUS_CONTEXT_CHANNEL psContextChannel;
USHORT	usErreur;
BOOL	bModbusSlaveReponse;
BOOL	bSwitchFromSlaveToMasterMode = FALSE;

	// on caste le contexte banalisé des actions automates 
	psContextChannel = (PMODBUS_CONTEXT_CHANNEL)pvApplicationCtx;

	// on a reçu une trame en réponse, correcte		
	// la trame est dans le buffer de réception du contexte canal
	// erreur sur l'adresse modbus => on acquitte négativement la couche supérieure
	//
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\nMODBUS ActPDUOk on <%s> <%s>",
				psContextChannel->aucChannelInterface,
				psContextChannel->aucChannelAddress) ;			

	// Attention, le code fonction peut indiquer une erreur !! on considère néanmoins l'équipement comme
	// OK, puisqu'il répond correctement...
	//
	psContextChannel->psCurrentRequest->sStatus.usEquipment				= DEVIO_OK ;
	psContextChannel->psCurrentRequest->sStatus.usEquipmentInterface	= DEVIO_OK ;
	psContextChannel->psCurrentRequest->sStatus.usChannelInterface		= DEVIO_OK ;
	psContextChannel->psCurrentRequest->sStatus.usChannel				= DEVIO_OK ;

	bModbusSlaveReponse = psContextChannel->psCurrentRequest->bModbusSlaveReponse;

	if(	!bModbusSlaveReponse && psContextChannel->psCurrentRequest->byModbusFunction != 0 &&
		psContextChannel->abyLPDUSend[MODBUS_RTU_LPDU_OFFSET_ADR_LIAISON] != MODBUS_ADR_LIAISON_DIFFUSION )
	{
		// on ne communique que les données et le code fonction : 
		//	ATTENTION le code fonction peut indiquer une erreur ( == 0x80 + Fonction)
		//
		psContextChannel->psCurrentRequest->byModbusFunction = 
						psContextChannel->abyLPDUReceive[MODBUS_RTU_LPDU_OFFSET_FUNCTION_LIAISON];
		//
		// Il y a quatre octets en moins : ( ADR FCT ... CRC16_F CRC16_f )
		//
		// Du PDU on ote les caractères de liaison : ADR FCT ... CRCF CRCf = 4 octets
		if(psContextChannel->usLenLPDUExpected)
			psContextChannel->psCurrentRequest->usPDULen = psContextChannel->usLenLPDUExpected - 4 ;
		else
			psContextChannel->psCurrentRequest->usPDULen = psContextChannel->usLenLPDUReceive - 4 ;

		memcpy(psContextChannel->psCurrentRequest->abyPDU,
				&psContextChannel->abyLPDUReceive[MODBUS_RTU_LPDU_OFFSET_DATA_LIAISON],
				psContextChannel->psCurrentRequest->usPDULen);

		psContextChannel->usLenLPDUReceive = 0 ; // zéro octets reçus
		psContextChannel->usLenLPDUExpected = 0;
	}
	else if ( !bModbusSlaveReponse && psContextChannel->psCurrentRequest->byModbusFunction == 0 )
	{
		if(psContextChannel->usLenLPDUExpected)
			psContextChannel->psCurrentRequest->usPDULen = psContextChannel->usLenLPDUExpected;
		else
			psContextChannel->psCurrentRequest->usPDULen = psContextChannel->usLenLPDUReceive;

		memcpy(psContextChannel->psCurrentRequest->abyPDU,
				psContextChannel->abyLPDUReceive,
				psContextChannel->psCurrentRequest->usPDULen);

		psContextChannel->usLenLPDUReceive = 0 ; // zéro octets reçus
		psContextChannel->usLenLPDUExpected = 0;
	}

	if ( bModbusSlaveReponse &&
		!psContextChannel->psCurrentRequest->bModbusProcessUnsollicitedData )
	{
		// Dernière trame émise en mode esclave. La prochaine sera en mode maître
		bSwitchFromSlaveToMasterMode = TRUE;
	}

	//
	// 	On communique les données à la couche supérieure  
	//
	ModbusRTUApplicationAcknowledge(psContextChannel->psCurrentRequest);

	// on ote la requête de la file
	//
	usErreur = DevIOMutexRequest(psContextChannel->hSemSynchroFifo,
											DEVIO_WAIT_MUTEX);
	if(!usErreur)
	{
		ModbusRemoveRequestInQueue(psContextChannel,&psContextChannel->psQueueSelecting, 
												psContextChannel->psCurrentRequest);
		
		DevIOMutexRelease(psContextChannel->hSemSynchroFifo);

		// aucune requête en traitement
		psContextChannel->psCurrentRequest = NULL ;
	}

	if ( bModbusSlaveReponse )
	{
		if ( bSwitchFromSlaveToMasterMode )
		{
			iEvtCascade = EVTRTUM_REQUEST;
		}
		else
		{
			// on empile un événement EVTRTUM_END_WAIT immédiatement
			ModbusPushChannelEventStateMachine( psContextChannel, EVTRTUM_END_WAIT );
		}
	}
	else
	{
		if ( ulWaitTimeAfterEchange )
		{
			// on déclenche le timer d'attente inter cycle
			DevIOTimerStart(psContextChannel->usIdxTimerWait,
							FALSE, // non périodique
							ulWaitTimeAfterEchange);
		}
		else
		{
			// on empile un événement EVTRTUM_END_WAIT immédiatement
			ModbusPushChannelEventStateMachine( psContextChannel, EVTRTUM_END_WAIT );
		}
	}

return(iEvtCascade);
}

INT ActUnsolicitedOk(PVOID pvApplicationCtx) // réception d'un PDU non sollicité qui est correct
{
INT iEvtCascade = DEVIO_STATEMACHINE_OK; // par défaut l'automate évolue en fonction de la table
PMODBUS_CONTEXT_CHANNEL psContextChannel;
DEVIOIEDLLSENDRECEIVE sReceiveUnsolicited;

	// on caste le contexte banalisé des actions automates 
	psContextChannel = (PMODBUS_CONTEXT_CHANNEL)pvApplicationCtx;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\nMODBUS ActUnsolicitedOk on <%s> <%s>",
				psContextChannel->aucChannelInterface,
				psContextChannel->aucChannelAddress) ;			

	memset(&sReceiveUnsolicited, 0, sizeof(sReceiveUnsolicited) );

	strcpy(sReceiveUnsolicited.aucChannelInterface, psContextChannel->aucChannelInterface);
	strcpy(sReceiveUnsolicited.aucChannelAddress, psContextChannel->aucChannelAddress);
	strcpy(sReceiveUnsolicited.aucEquipmentCallAddress, psContextChannel->aucEquipmentCallAddress);

	sReceiveUnsolicited.byModbusAddress
		= psContextChannel->abyLPDUReceive[MODBUS_RTU_LPDU_OFFSET_ADR_LIAISON];

	sReceiveUnsolicited.byModbusFunction
		= psContextChannel->abyLPDUReceive[MODBUS_RTU_LPDU_OFFSET_FUNCTION_LIAISON];

	// Il y a quatre octets en moins : ( ADR FCT ... CRC16_F CRC16_f )
	//
	// Du PDU on ote les caractères de liaison : ADR FCT ... CRCF CRCf = 4 octets
	if(psContextChannel->usLenLPDUExpected)
		sReceiveUnsolicited.usPDULen = psContextChannel->usLenLPDUExpected - 4 ;
	else
		sReceiveUnsolicited.usPDULen = psContextChannel->usLenLPDUReceive - 4 ;

	memcpy(	sReceiveUnsolicited.abyPDU,
			&psContextChannel->abyLPDUReceive[MODBUS_RTU_LPDU_OFFSET_DATA_LIAISON],
			sReceiveUnsolicited.usPDULen );

	psContextChannel->usLenLPDUReceive = 0 ; // zéro octets reçus
	psContextChannel->usLenLPDUExpected = 0;

	sReceiveUnsolicited.ulControlFlag = psContextChannel->ulControlFlag;

	ModbusRTUApplicationAcknowledge(&sReceiveUnsolicited);

return(iEvtCascade);
}

INT ActUnsolicitedErr(PVOID pvApplicationCtx) // réception d'un PDU non sollicité qui est incorrect
{
INT iEvtCascade = DEVIO_STATEMACHINE_OK; // par défaut l'automate évolue en fonction de la table
PMODBUS_CONTEXT_CHANNEL psContextChannel;

	// on caste le contexte banalisé des actions automates 
	psContextChannel = (PMODBUS_CONTEXT_CHANNEL)pvApplicationCtx;

	// on arrête le timer de contrôle de flux
	DevIOTimerStop(psContextChannel->usIdxTimerFluxRecept);

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\nMODBUS ActUnsolicitedErr on <%s> <%s>",
				psContextChannel->aucChannelInterface,
				psContextChannel->aucChannelAddress) ;			

	psContextChannel->usLenLPDUReceive = 0 ; // zéro octets reçus
	psContextChannel->usLenLPDUExpected = 0;

return(iEvtCascade);
}

INT ActNextRequest(PVOID pvApplicationCtx) // test si une autre requête de la couche supérieure 
											// est en cours d'attente dans la file
{
INT iEvtCascade = DEVIO_STATEMACHINE_OK; // par défaut l'automate évolue en fonction de la table
PMODBUS_CONTEXT_CHANNEL psContextChannel;

	// on caste le contexte banalisé des actions automates 
	psContextChannel = (PMODBUS_CONTEXT_CHANNEL)pvApplicationCtx;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\nMODBUS ActNextRequest on <%s> <%s>",
				psContextChannel->aucChannelInterface,
				psContextChannel->aucChannelAddress) ;			

	iEvtCascade = EVTRTUM_REQUEST;

return(iEvtCascade);
}

INT ActSendError(PVOID pvApplicationCtx) // erreur programme , irremédiable
									 // détectée durant le traitement de la demande ou de la réponse
{
INT iEvtCascade = DEVIO_STATEMACHINE_OK; // par défaut l'automate évolue en fonction de la table
PMODBUS_CONTEXT_CHANNEL psContextChannel;
USHORT usErreur;

	// on caste le contexte banalisé des actions automates 
	psContextChannel = (PMODBUS_CONTEXT_CHANNEL)pvApplicationCtx;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\nMODBUS ActSendError, application acknowledge on <%s> <%s>.. ",
			psContextChannel->aucChannelInterface,
			psContextChannel->aucChannelAddress) ;			

	// erreur sur l'adresse modbus => on acquitte négativement la couche supérieure
	psContextChannel->psCurrentRequest->sStatus.usEquipment				= DEVIO_SYSTEM_ERROR ;
	psContextChannel->psCurrentRequest->sStatus.usEquipmentInterface	= DEVIO_OK ;
	psContextChannel->psCurrentRequest->sStatus.usChannelInterface		= DEVIO_OK ;
	psContextChannel->psCurrentRequest->sStatus.usChannel				= DEVIO_OK ;
	
	ModbusRTUApplicationAcknowledge(psContextChannel->psCurrentRequest);

	usErreur = DevIOMutexRequest(psContextChannel->hSemSynchroFifo, DEVIO_WAIT_MUTEX);
	
	if(!usErreur)
	{
		// ON ôte la requête de la file
		ModbusRemoveRequestInQueue(psContextChannel,&psContextChannel->psQueueSelecting, 
									psContextChannel->psCurrentRequest);

		DevIOMutexRelease(psContextChannel->hSemSynchroFifo);

		// aucune requête en traitement		
		psContextChannel->psCurrentRequest = NULL ;
	}

	// On enchaine sur la requête suivante
	iEvtCascade = EVTRTUM_REQUEST;

return(iEvtCascade);
}

INT ActMaxRetry(PVOID pvApplicationCtx) // toutes les reprises sont effectuées : 
										// la cause et perdue..
{
INT iEvtCascade = DEVIO_STATEMACHINE_OK; // par défaut l'automate évolue en fonction de la table
PMODBUS_CONTEXT_CHANNEL psContextChannel;
USHORT usErreur;

	// on caste le contexte banalisé des actions automates 
	psContextChannel = (PMODBUS_CONTEXT_CHANNEL)pvApplicationCtx;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\nMODBUS ActMaxRetry, application acknowledge on <%s> <%s>.. ",
			psContextChannel->aucChannelInterface,
			psContextChannel->aucChannelAddress) ;			

	// erreur sur l'adresse modbus => on acquitte négativement la couche supérieure
	psContextChannel->psCurrentRequest->sStatus.usEquipment				= DEVIO_MAX_ECHANGES ;
	psContextChannel->psCurrentRequest->sStatus.usEquipmentInterface	= DEVIO_OK ;
	psContextChannel->psCurrentRequest->sStatus.usChannelInterface		= DEVIO_OK ;
	psContextChannel->psCurrentRequest->sStatus.usChannel				= DEVIO_OK ;
	
	ModbusRTUApplicationAcknowledge(psContextChannel->psCurrentRequest);

	usErreur = DevIOMutexRequest(psContextChannel->hSemSynchroFifo, DEVIO_WAIT_MUTEX);

	if(!usErreur)
	{
		// ON ôte la requête de la file
		ModbusRemoveRequestInQueue(psContextChannel,&psContextChannel->psQueueSelecting, 
									psContextChannel->psCurrentRequest);
	
		DevIOMutexRelease(psContextChannel->hSemSynchroFifo);

		// aucune requête en traitement
		psContextChannel->psCurrentRequest = NULL ;
	}

	if(ulWaitTimeAfterEchange)
	{
		// on déclenche le timer d'attente inter cycle
		DevIOTimerStart(psContextChannel->usIdxTimerWait,
								FALSE, // non périodique
								ulWaitTimeAfterEchange);
	}
	else
	{
		// on empile un événement EVTRTUM_END_WAIT immédiatement
		ModbusPushChannelEventStateMachine( psContextChannel, EVTRTUM_END_WAIT );
	}

return(iEvtCascade);
}

INT ActNoAction(PVOID pvApplicationCtx) // émission de la trame de "selecting"
{
INT iEvtCascade = DEVIO_STATEMACHINE_OK; // par défaut l'automate évolue en fonction de la table
PMODBUS_CONTEXT_CHANNEL psContextChannel;

	// on caste le contexte banalisé des actions automates 
	psContextChannel = (PMODBUS_CONTEXT_CHANNEL)pvApplicationCtx;

return(iEvtCascade);
}

INT ActDisconnection(PVOID pvApplicationCtx) // perte de la connexion physique avec l'équipement
											// le serveur devra reconnecter l'équipement.
{
INT iEvtCascade = DEVIO_STATEMACHINE_OK; // par défaut l'automate évolue en fonction de la table
PMODBUS_CONTEXT_CHANNEL psContextChannel;
USHORT usErreur;
DEVIOIEDLLSENDRECEIVE sReceiveDcnx;
PDEVIOIEDLLSENDRECEIVE psRequestSend;
USHORT usIndiceEq;
	// on caste le contexte banalisé des actions automates 
	psContextChannel = (PMODBUS_CONTEXT_CHANNEL)pvApplicationCtx;

	// on arrête le timer d'attente inter cycle
	DevIOTimerStop(psContextChannel->usIdxTimerWait);

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\nMODBUS ActDisconnection on <%s> <%s>",
				psContextChannel->aucChannelInterface,
				psContextChannel->aucChannelAddress) ;			

	// On vérifie si une requête est en cours (casou deux évenements simultanés conduisent
	// à la fin des traitements...
	if(psContextChannel->psCurrentRequest)
	{
		// on arrête le timer de contrôle de flux
		DevIOTimerStop(psContextChannel->usIdxTimerFluxRecept);

		// on arrête le timer d'attente réponse
		DevIOTimerStop(psContextChannel->usIdxTimer);

		// aucune requête en traitement	
		psContextChannel->psCurrentRequest = NULL ;
	}

	psContextChannel->usLenLPDUReceive = 0 ; // zéro octets reçus
	psContextChannel->usLenLPDUExpected = 0;

	// acquitter les éventuelles requêtes restantes empilées sur le canal.
	usErreur = DevIOMutexRequest(psContextChannel->hSemSynchroFifo, DEVIO_WAIT_MUTEX);

	if(!usErreur)
	{
		while( psRequestSend = ModbusGetRequestInQueue(psContextChannel, &usIndiceEq) )
		{
			DevIOScreenMsg(DEVIO_SCR_BLACK,
					"\nActDisconnection %s %s: fifo req. aborted and Application Ack.",
					psContextChannel->aucChannelInterface,
					psContextChannel->aucChannelAddress) ;			

			psRequestSend->sStatus.usEquipment			= DEVIO_EQUIPMENT_DISCONNECTION ;
			psRequestSend->sStatus.usEquipmentInterface	= DEVIO_OK ;
			psRequestSend->sStatus.usChannelInterface	= DEVIO_OK ;
			psRequestSend->sStatus.usChannel			= DEVIO_DISCONNECTION ;

			ModbusRTUApplicationAcknowledge(psRequestSend);

			// ON ôte la requête de la file
			ModbusRemoveRequestInQueue(psContextChannel,&psContextChannel->psQueueSelecting, 
										psRequestSend);
		}

		// Indiquer que le canal est déconnecté pour refuser toute nouvelle requête
		psContextChannel->bCnx = FALSE;

		// on reprend la politique Maître-esclave par défaut
		psContextChannel->bModbusProcessUnsollicitedData = bModbusProcessUnsollicitedData;

		DevIOMutexRelease(psContextChannel->hSemSynchroFifo);
	}

	// on recevra du serveur un ordre de déconnection pour tous les équipements associés
	// à ce canal..on informe la couche applicative de l'état de déconnexion (y compris si aucune demande n'est
	// en cours..
	memset(&sReceiveDcnx,0,sizeof(sReceiveDcnx) );

	strcpy(sReceiveDcnx.aucChannelInterface,psContextChannel->aucChannelInterface);
	strcpy(sReceiveDcnx.aucChannelAddress,psContextChannel->aucChannelAddress);
	strcpy(sReceiveDcnx.aucEquipmentCallAddress,psContextChannel->aucEquipmentCallAddress);

	sReceiveDcnx.sStatus.usChannel	= DEVIO_DISCONNECTION ;

	sReceiveDcnx.ulControlFlag = psContextChannel->ulControlFlag;

	ModbusRTUApplicationAcknowledge(&sReceiveDcnx);

return(iEvtCascade);
}

INT ActConnection(PVOID pvApplicationCtx) // détection d'une connexion physique sollicitée
{
INT iEvtCascade = DEVIO_STATEMACHINE_OK; // par défaut l'automate évolue en fonction de la table
PMODBUS_CONTEXT_CHANNEL psContextChannel;

	// on caste le contexte banalisé des actions automates 
	psContextChannel = (PMODBUS_CONTEXT_CHANNEL)pvApplicationCtx;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\nMODBUS ActConnection on <%s> <%s>",
				psContextChannel->aucChannelInterface,
				psContextChannel->aucChannelAddress) ;			

	// Connection sortante.... R.A.S.

return(iEvtCascade);
}

INT ActIncomingConnection(PVOID pvApplicationCtx) // détection d'une connexion physique 
												   // non-sollicitée
{
INT iEvtCascade = DEVIO_STATEMACHINE_OK; // par défaut l'automate évolue en fonction de la table
PMODBUS_CONTEXT_CHANNEL psContextChannel;
DEVIOIEDLLSENDRECEIVE sRequestIncoming ;

	// on caste le contexte banalisé des actions automates 
	psContextChannel = (PMODBUS_CONTEXT_CHANNEL)pvApplicationCtx;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\nMODBUS ActIncomingConnection on <%s> <%s> <%s>",
				psContextChannel->aucChannelInterface,
				psContextChannel->aucChannelAddress,
				psContextChannel->aucEquipmentCallAddress) ;			

	// Connection entrante.... on prévient la couche protocole supérieure
	//
	memset(&sRequestIncoming,0,sizeof(sRequestIncoming) );
	//
	strcpy(sRequestIncoming.aucChannelInterface, psContextChannel->aucChannelInterface);
	strcpy(sRequestIncoming.aucChannelAddress, psContextChannel->aucChannelAddress);
	strcpy(sRequestIncoming.aucEquipmentCallAddress, psContextChannel->aucEquipmentCallAddress);

	sRequestIncoming.sStatus.usEquipment			= DEVIO_INCOMING_CALL ;
	sRequestIncoming.sStatus.usEquipmentInterface	= DEVIO_OK ;
	sRequestIncoming.sStatus.usChannelInterface	= DEVIO_OK ;
	sRequestIncoming.sStatus.usChannel				= DEVIO_INCOMING_CALL ;

	sRequestIncoming.ulControlFlag = psContextChannel->ulControlFlag;

	//
	// On prévient la couche supérieure...
	//
	ModbusRTUApplicationAcknowledge(&sRequestIncoming);

return(iEvtCascade);
}

INT ActWaitSwitchSlaveToMaster(PVOID pvApplicationCtx)
{
INT iEvtCascade = DEVIO_STATEMACHINE_OK; // par défaut l'automate évolue en fonction de la table
PMODBUS_CONTEXT_CHANNEL psContextChannel;

	// on caste le contexte banalisé des actions automates 
	psContextChannel = (PMODBUS_CONTEXT_CHANNEL)pvApplicationCtx;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\nMODBUS ActWaitSwitchSlaveToMaster on <%s> <%s> %s=%lu",
				psContextChannel->aucChannelInterface,
				psContextChannel->aucChannelAddress,
				PARAMETER_WAIT_SLAVE,
				ulWaitTimeBetweenSlaveAndMaster);

	if ( ulWaitTimeBetweenSlaveAndMaster )
	{
		// on déclenche le timer d'attente inter cycle
		DevIOTimerStart(psContextChannel->usIdxTimerWait,
						FALSE, // non périodique
						ulWaitTimeBetweenSlaveAndMaster);
	}
	else
	{
		// on empile un événement EVTRTUM_END_WAIT immédiatement
		ModbusPushChannelEventStateMachine( psContextChannel, EVTRTUM_END_WAIT );
	}

return(iEvtCascade);
}
