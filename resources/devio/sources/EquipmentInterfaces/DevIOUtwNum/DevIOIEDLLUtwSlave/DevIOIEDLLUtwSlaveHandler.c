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
/** FILE NAME: DEVIOIEDLLUTWSlaveHandler.c					V1.0			 **/	
/**																		     **/
/**   COMMENTS:															     **/
/**																		     **/
/**   Fichier couches Liaison / réseau UNITELWAY Esclave)					 **/
/**																			 **/
/**		Fonctions associées au expiration des TimeOut et Handler des 
		Requêtes issues des interfaces "canal" RS232 et/ou TAPI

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

#include "servren.h"
#include "serv.h"		// apiric pour portages éventuels
#include "tectracec.h"

extern DEVIO_STATEMACHINE_TRANSITIONS sUtwSlaveTransitions[];

// fonction de mémorisation de la première erreur de com survenu lors d'un échange
// Attention, une rreur de PARITY ou byBcc peut entraînes par suite un TIMEOUT.. on cherche
// à rester précis dans le diag des erreurs de comm

// L'erreur est remise à zéro en début de chaque session polling ou sélecting
// elle est utilisée pour être associée à la fin d'échange

VOID UTWComError(PUTW_CONTEXT_CHANNEL psContextChannel, USHORT usComError)
{
	if(!psContextChannel->usLastError)
		psContextChannel->usLastError = usComError;
}

// Fonction appelée sur expiration des TimeOut réponse.
VOID UTWHandlerTimer(USHORT usIdxTimer,PVOID   pvCtxtTimer)
{
PUTW_CONTEXT_CHANNEL psContextChannel;
USHORT usErreur;

	TECH_PROFILE_FUNC_BEGIN("UTWHandlerTimer");

	// on caste le contexte banalisé des Timer
	psContextChannel = (PUTW_CONTEXT_CHANNEL)pvCtxtTimer;

	{
		TECH_PROFILE_FUNC_BEGIN("DosSemRequest(hSemSynchroSendReceive)");
		usErreur = DosSemRequest(psContextChannel->hSemSynchroSendReceive,
									WAIT_MUTEX_INFINI);
		TECH_PROFILE_FUNC_END;
	}

	if(!usErreur)
	{
		// mémoriser cette erreur si aucune erreur précédente durant la session de com
		UTWComError(psContextChannel, DEVIO_TIMEOUT_RESPONSE) ;
		
		DevIOStateMachineRun(&(psContextChannel->hStateMachine),EVTS_SILENCE );

		{
			TECH_PROFILE_FUNC_BEGIN("DosSemClear(hSemSynchroSendReceive)");
			DosSemClear(psContextChannel->hSemSynchroSendReceive);	
			TECH_PROFILE_FUNC_END;
		}
	}

	TECH_PROFILE_FUNC_END;
}


// Timer associé au controle de flux de réception
VOID UTWHandlerTimerPollingMaster(USHORT usIdxTimer,PVOID   pvCtxtTimer)
{
PUTW_CONTEXT_CHANNEL psContextChannel;
USHORT usErreur;

	TECH_PROFILE_FUNC_BEGIN("UTWHandlerTimerPollingMaster");

	// on caste le contexte banalisé des Timer
	psContextChannel = (PUTW_CONTEXT_CHANNEL)pvCtxtTimer;

	{
		TECH_PROFILE_FUNC_BEGIN("DosSemRequest(hSemSynchroSendReceive)");
		usErreur = DosSemRequest(psContextChannel->hSemSynchroSendReceive,
									WAIT_MUTEX_INFINI);
		TECH_PROFILE_FUNC_END;
	}

	if(!usErreur)
	{
		// mémoriser cette erreur si aucune erreur précédente durant la session de com
		UTWComError(psContextChannel, DEVIO_TIMEOUT_RESPONSE) ;
		
		psContextChannel->lpduState = LPDU_STATE_DESYNCHRO;
		DevIOStateMachineRun(&(psContextChannel->hStateMachine),EVTS_MASTER_FAILURE );

		{
			TECH_PROFILE_FUNC_BEGIN("DosSemClear(hSemSynchroSendReceive)");
			DosSemClear(psContextChannel->hSemSynchroSendReceive);	
			TECH_PROFILE_FUNC_END;
		}
	}

	TECH_PROFILE_FUNC_END;
}

VOID UTWProcessReceiveData(PUTW_CONTEXT_CHANNEL psContextChannel,PDEVIO_SRV_SEND psReceiveData, double dReceiveTime)
{
ULONG ulCmp;
BOOL bEventSent;

	TECH_PROFILE_FUNC_BEGIN("UTWProcessReceiveData");

	ulCmp = 0;
	while( ulCmp < psReceiveData->ulNumberOfByte )
	{
		bEventSent = FALSE;

		switch (psContextChannel->lpduState)
		{
		case LPDU_STATE_DESYNCHRO:
			// On n'est pas synchronisé: on attend un caractère != DLE
			if ( psReceiveData->abyFrame[ulCmp] != DLE )
			{
				psContextChannel->lpduState = LPDU_STATE_NOT_DLE;
			}
			break;

		case LPDU_STATE_NOT_DLE:
			// On attend un caractère == DLE
			if ( psReceiveData->abyFrame[ulCmp] == DLE )
			{
				psContextChannel->lpduState = LPDU_STATE_DLE;
				psContextChannel->usLenLPDUReceive = 0;
				psContextChannel->abyLPDUReceive[psContextChannel->usLenLPDUReceive++] = psReceiveData->abyFrame[ulCmp];
				psContextChannel->byBcc = psReceiveData->abyFrame[ulCmp];
			}
			break;

		case LPDU_STATE_DLE:
			// Début de LPDU possible: on attend un caractère de commande == ENQ ou STX
			if ( psReceiveData->abyFrame[ulCmp] == ENQ )
			{
				psContextChannel->lpduState = LPDU_STATE_ENQ;
			}
			else if ( psReceiveData->abyFrame[ulCmp] == STX )
			{
				psContextChannel->lpduState = LPDU_STATE_STX;
			}
			else if ( psReceiveData->abyFrame[ulCmp] == DLE )
			{
				psContextChannel->lpduState = LPDU_STATE_DESYNCHRO;
			}
			else
			{
				psContextChannel->lpduState = LPDU_STATE_NOT_DLE;
			}
			psContextChannel->abyLPDUReceive[psContextChannel->usLenLPDUReceive++] = psReceiveData->abyFrame[ulCmp];
			psContextChannel->byBcc += psReceiveData->abyFrame[ulCmp];
			break;

		case LPDU_STATE_ENQ:
			// Début de polling possible: on attend un caractère d'adresse != 0
			if ( psReceiveData->abyFrame[ulCmp] != 0 )
			{
				// On traite le polling
				psContextChannel->byUTWCurrentAdrLiaison = psReceiveData->abyFrame[ulCmp];
				if ( dReceiveTime )
					{
					if ( ulCmp + 1 < psReceiveData->ulNumberOfByte )
						{
						// Le maitre a déja repris la parole.
						// L'heure de reception des derniers caractères reçus correspond à
						// des caractères pas encore traités
						psContextChannel->dMaxSendTime = dReceiveTime;
						}
					else
						{
						psContextChannel->dMaxSendTime = dReceiveTime + ulMaxTimeMasterWait / 1000.0;
						}
					}
				else
					{
					psContextChannel->dMaxSendTime = 0;
					}
				DevIOStateMachineRun(&(psContextChannel->hStateMachine),EVTS_POLLING);
				bEventSent = TRUE;
			}
			psContextChannel->lpduState = LPDU_STATE_NOT_DLE;
			break;

		case LPDU_STATE_STX:
			// Début de selecting possible: on attend un caractère d'adresse != 0
			if ( psReceiveData->abyFrame[ulCmp] == DLE )
			{
				psContextChannel->lpduState = LPDU_STATE_DLE_OR_ADR_SELECTING;
			}
			else if ( psReceiveData->abyFrame[ulCmp] == 0 )
			{
				psContextChannel->lpduState = LPDU_STATE_NOT_DLE;
			}
			else
			{
				psContextChannel->lpduState = LPDU_STATE_ADR_SELECTING;
			}
			psContextChannel->abyLPDUReceive[psContextChannel->usLenLPDUReceive++] = psReceiveData->abyFrame[ulCmp];
			psContextChannel->byBcc += psReceiveData->abyFrame[ulCmp];
			break;

		case LPDU_STATE_DLE_OR_ADR_SELECTING:
			// Début de LPDU ou adresse du selecting:
			// on attend un caractère de commande ou la longueur du selecting
			if ( psReceiveData->abyFrame[ulCmp] == ENQ )
			{
				psContextChannel->lpduState = LPDU_STATE_ENQ_OR_LENGTH;
			}
			else if ( psReceiveData->abyFrame[ulCmp] == STX )
			{
				psContextChannel->lpduState = LPDU_STATE_STX_OR_LENGTH;
			}
			else if ( psReceiveData->abyFrame[ulCmp] == DLE )
			{
				psContextChannel->lpduState = LPDU_STATE_DESYNCHRO_OR_LENGTH;
			}
			else if ( psReceiveData->abyFrame[ulCmp] == 0 )
			{
				psContextChannel->lpduState = LPDU_STATE_NOT_DLE;
			}
			else
			{
				psContextChannel->lpduState = LPDU_STATE_NPDU;
			}
			psContextChannel->abyLPDUReceive[psContextChannel->usLenLPDUReceive++] = psReceiveData->abyFrame[ulCmp];
			psContextChannel->byBcc += psReceiveData->abyFrame[ulCmp];
			break;

		case LPDU_STATE_ENQ_OR_LENGTH:
			// Commande de polling ou longueur du selecting:
			// on attend une adresse ou un type == 0
			if ( psReceiveData->abyFrame[ulCmp] == 0 )
			{
				// Début de trame valide.
				// On est dans le cas particulier d'une trame qui commence par:
				// 10 02 10 05 00 ...
				psContextChannel->lpduState = LPDU_STATE_NPDU;
				psContextChannel->abyLPDUReceive[psContextChannel->usLenLPDUReceive++] = psReceiveData->abyFrame[ulCmp];
				psContextChannel->byBcc += psReceiveData->abyFrame[ulCmp];
			}
			else
			{
				// Début de trame invalide.
				// On se resynchronise sur les 3 derniers octets: 10 05 <nn>
				// On traite le polling
				psContextChannel->byUTWCurrentAdrLiaison = psReceiveData->abyFrame[ulCmp];
				if ( dReceiveTime )
					{
					if ( ulCmp + 1 < psReceiveData->ulNumberOfByte )
						{
						// Le maitre a déja repris la parole.
						// L'heure de reception des derniers caractères reçus correspond à
						// des caractères pas encore traités
						psContextChannel->dMaxSendTime = dReceiveTime;
						}
					else
						{
						psContextChannel->dMaxSendTime = dReceiveTime + ulMaxTimeMasterWait / 1000.0;
						}
					}
				else
					{
					psContextChannel->dMaxSendTime = 0;
					}
				DevIOStateMachineRun(&(psContextChannel->hStateMachine),EVTS_POLLING);
				bEventSent = TRUE;
				psContextChannel->lpduState = LPDU_STATE_NOT_DLE;
			}
			break;

		case LPDU_STATE_STX_OR_LENGTH:
			// Commande de selecting ou longueur du selecting:
			// on attend une adresse ou un type == 0
			if ( psReceiveData->abyFrame[ulCmp] == 0 )
			{
				// Début de trame valide.
				// On est dans le cas particulier d'une trame qui commence par:
				// 10 02 10 02 00 ...
				psContextChannel->lpduState = LPDU_STATE_NPDU;
				psContextChannel->abyLPDUReceive[psContextChannel->usLenLPDUReceive++] = psReceiveData->abyFrame[ulCmp];
				psContextChannel->byBcc += psReceiveData->abyFrame[ulCmp];
			}
			else if ( psReceiveData->abyFrame[ulCmp] == DLE )
			{
				// Début de trame invalide.
				// On se resynchronise sur les 3 derniers octets: 10 02 10
				psContextChannel->lpduState = LPDU_STATE_DLE_OR_ADR_SELECTING;
				psContextChannel->usLenLPDUReceive = UTW_LPDU_OFFSET_ADR_LIAISON + 1;
				psContextChannel->byBcc = DLE;
				psContextChannel->byBcc += STX;
				psContextChannel->byBcc += DLE;
			}
			else
			{
				// Début de trame invalide.
				// On se resynchronise sur les 3 derniers octets: 10 02 <nn>
				psContextChannel->lpduState = LPDU_STATE_ADR_SELECTING;
				psContextChannel->usLenLPDUReceive = UTW_LPDU_OFFSET_ADR_LIAISON;
				psContextChannel->abyLPDUReceive[psContextChannel->usLenLPDUReceive++] = psReceiveData->abyFrame[ulCmp];
				psContextChannel->byBcc = DLE;
				psContextChannel->byBcc += STX;
				psContextChannel->byBcc += psReceiveData->abyFrame[ulCmp];
			}
			break;

		case LPDU_STATE_DESYNCHRO_OR_LENGTH:
			// On n'est pas synchronisé ou on a une longueur == DLE
			if ( psReceiveData->abyFrame[ulCmp] == DLE )
			{
				// Caractère de bourrage
				psContextChannel->lpduState = LPDU_STATE_NPDU;
				psContextChannel->byBcc += psReceiveData->abyFrame[ulCmp];
			}
			else
			{
				// Trame invalide
				psContextChannel->lpduState = LPDU_STATE_NOT_DLE;
			}
			break;

		case LPDU_STATE_ADR_SELECTING:
			// Adresse du selecting:
			// on attend la longueur du selecting
			if ( psReceiveData->abyFrame[ulCmp] == DLE )
			{
				psContextChannel->lpduState = LPDU_STATE_DLE_OR_LENGTH;
			}
			else if ( psReceiveData->abyFrame[ulCmp] == 0 )
			{
				// Trame invalide
				psContextChannel->lpduState = LPDU_STATE_NOT_DLE;
			}
			else
			{
				psContextChannel->lpduState = LPDU_STATE_NPDU;
			}
			psContextChannel->abyLPDUReceive[psContextChannel->usLenLPDUReceive++] = psReceiveData->abyFrame[ulCmp];
			psContextChannel->byBcc += psReceiveData->abyFrame[ulCmp];
			break;

		case LPDU_STATE_DLE_OR_LENGTH:
			// Début de LPDU ou longueur == DLE:
			if ( psReceiveData->abyFrame[ulCmp] == DLE )
			{
				// Caractère de bourrage
				psContextChannel->lpduState = LPDU_STATE_NPDU;
				psContextChannel->byBcc += psReceiveData->abyFrame[ulCmp];
			}
			else if ( psReceiveData->abyFrame[ulCmp] == ENQ )
			{
				// Trame invalide
				// On se resynchronise sur les 2 derniers octets: 10 05
				psContextChannel->lpduState = LPDU_STATE_ENQ;
				psContextChannel->usLenLPDUReceive = UTW_LPDU_OFFSET_ENQ;
				psContextChannel->abyLPDUReceive[psContextChannel->usLenLPDUReceive++] = psReceiveData->abyFrame[ulCmp];
			}
			else if ( psReceiveData->abyFrame[ulCmp] == STX )
			{
				// Trame invalide
				// On se resynchronise sur les 2 derniers octets: 10 02
				psContextChannel->lpduState = LPDU_STATE_STX;
				psContextChannel->usLenLPDUReceive = UTW_LPDU_OFFSET_STX;
				psContextChannel->abyLPDUReceive[psContextChannel->usLenLPDUReceive++] = psReceiveData->abyFrame[ulCmp];
				psContextChannel->byBcc = DLE;
				psContextChannel->byBcc += psReceiveData->abyFrame[ulCmp];
			}
			else
			{
				// Trame invalide
				psContextChannel->lpduState = LPDU_STATE_NOT_DLE;
			}
			break;

		case LPDU_STATE_NPDU:
			// On attend un caractère du NPDU
			if ( psReceiveData->abyFrame[ulCmp] == DLE )
			{
				psContextChannel->lpduState = LPDU_STATE_DLE_OR_NPDU;
			}
			else
			{
				if ( psContextChannel->usLenLPDUReceive >= psContextChannel->abyLPDUReceive[UTW_LPDU_OFFSET_LEN_DATA] + UTW_LPDU_OFFSET_LEN_DATA )
				{
					psContextChannel->lpduState = LPDU_STATE_BCC;
				}
				psContextChannel->abyLPDUReceive[psContextChannel->usLenLPDUReceive++] = psReceiveData->abyFrame[ulCmp];
			}
			psContextChannel->byBcc += psReceiveData->abyFrame[ulCmp];
			break;

		case LPDU_STATE_DLE_OR_NPDU:
			// Début de LPDU ou caractère de bourrage:
			if ( psReceiveData->abyFrame[ulCmp] == DLE )
			{
				// Caractère de bourrage
				if ( psContextChannel->usLenLPDUReceive >= psContextChannel->abyLPDUReceive[UTW_LPDU_OFFSET_LEN_DATA] + UTW_LPDU_OFFSET_LEN_DATA )
				{
					psContextChannel->lpduState = LPDU_STATE_BCC;
				}
				else
				{
					psContextChannel->lpduState = LPDU_STATE_NPDU;
				}
				psContextChannel->abyLPDUReceive[psContextChannel->usLenLPDUReceive++] = psReceiveData->abyFrame[ulCmp];
				psContextChannel->byBcc += psReceiveData->abyFrame[ulCmp];
			}
			else
			{
				// Trame invalide
				if ( psContextChannel->abyLPDUReceive[psContextChannel->usLenLPDUReceive - 1] != DLE )
				{
					if ( psReceiveData->abyFrame[ulCmp] == ENQ )
					{
						// On se resynchronise sur les 2 derniers octets: 10 05
						psContextChannel->lpduState = LPDU_STATE_ENQ;
						psContextChannel->usLenLPDUReceive = UTW_LPDU_OFFSET_ENQ;
						psContextChannel->abyLPDUReceive[psContextChannel->usLenLPDUReceive++] = psReceiveData->abyFrame[ulCmp];
					}
					else if ( psReceiveData->abyFrame[ulCmp] == STX )
					{
						// On se resynchronise sur les 2 derniers octets: 10 02
						psContextChannel->lpduState = LPDU_STATE_STX;
						psContextChannel->usLenLPDUReceive = UTW_LPDU_OFFSET_STX;
						psContextChannel->abyLPDUReceive[psContextChannel->usLenLPDUReceive++] = psReceiveData->abyFrame[ulCmp];
						psContextChannel->byBcc = DLE;
						psContextChannel->byBcc += psReceiveData->abyFrame[ulCmp];
					}
					else
					{
						psContextChannel->lpduState = LPDU_STATE_NOT_DLE;
					}
				}
				else
				{
					psContextChannel->lpduState = LPDU_STATE_NOT_DLE;
				}
			}
			break;

		case LPDU_STATE_BCC:
			// NPDU complet:
			// On attend un caractère de BCC
			if ( psReceiveData->abyFrame[ulCmp] == psContextChannel->byBcc )
			{
				// Trame reçu complete
				psContextChannel->byUTWCurrentAdrLiaison = psContextChannel->abyLPDUReceive[UTW_LPDU_OFFSET_ADR_LIAISON];

				if ((psContextChannel->byUTWCurrentAdrLiaison == UTW_ADR_LIAISON_DIFFUSION) ||
					(psContextChannel->asEquipmentContextCnx[psContextChannel->byUTWCurrentAdrLiaison].bCnx))
				{
					// On traite le selecting
					if ( dReceiveTime )
						{
						if ( ulCmp + 1 < psReceiveData->ulNumberOfByte )
							{
							// Le maitre a déja repris la parole.
							// L'heure de reception des derniers caractères reçus correspond à
							// des caractères pas encore traités
							psContextChannel->dMaxSendTime = dReceiveTime;
							}
						else
							{
							psContextChannel->dMaxSendTime = dReceiveTime + ulMaxTimeMasterWait / 1000.0;
							}
						}
					else
						{
						psContextChannel->dMaxSendTime = 0;
						}
					DevIOStateMachineRun(&(psContextChannel->hStateMachine),EVTS_LPDU_OK);
					bEventSent = TRUE;
				}
				else
				{
					// Pas pour nous, ou non connecté au sens application: silence
				}
				psContextChannel->lpduState = LPDU_STATE_NOT_DLE;
			}
			else
			{
				// Erreur de BCC
				TECH_PROFILE_OUT("Erreur de BCC");
				if ( psReceiveData->abyFrame[ulCmp] == DLE )
				{
					// La trame est invalide, la longueur est peut etre fausse,
					// le caractère de BCC n'est peut etre pas un caractère de BCC
					// mais un DLE de début de trame
					if ( psContextChannel->abyLPDUReceive[psContextChannel->usLenLPDUReceive - 1] == DLE )
					{
						psContextChannel->lpduState = LPDU_STATE_DESYNCHRO;
					}
					else
					{
						psContextChannel->lpduState = LPDU_STATE_DLE;
						psContextChannel->usLenLPDUReceive = 0;
						psContextChannel->abyLPDUReceive[psContextChannel->usLenLPDUReceive++] = psReceiveData->abyFrame[ulCmp];
						psContextChannel->byBcc = psReceiveData->abyFrame[ulCmp];
					}
				}
				else
				{
					psContextChannel->lpduState = LPDU_STATE_NOT_DLE;
				}
			}
			break;
		}

		if ( !bEventSent && psContextChannel->hStateMachine.iCurrentState == ETATS_WAIT_ACK )
		{
			if ( psReceiveData->abyFrame[ulCmp] == ACK )
			{
				DevIOStateMachineRun(&(psContextChannel->hStateMachine),EVTS_ACK);
			}
			else
			{
				DevIOStateMachineRun(&(psContextChannel->hStateMachine),EVTS_INDEFINI);
			}
		}

		ulCmp += 1L;
	}

	TECH_PROFILE_FUNC_END;
}

// Fonction de traitement des événement sur les canaux
VOID UTWEventChannel(PSZ pszChannelInterfaceName, PDEVIO_SRV_SEND psReceiveData, double dReceiveTime)
{
USHORT usCarTrame = 0;
PUTW_CONTEXT_CHANNEL psContextChannel;
USHORT usErreur;	

	TECH_PROFILE_FUNC_BEGIN("UTWEventChannel");
	if ( dReceiveTime )
	{
		TECH_PROFILE_OUT1("ReceiveTime = %.06f", dReceiveTime);
	}
	TECH_PROFILE_DUMP(psReceiveData->abyFrame, psReceiveData->ulNumberOfByte);

	psContextChannel = UTWGetContextChannel(pszChannelInterfaceName,
									psReceiveData->aucChannelAddress);

	if(psContextChannel)
	{
		{
			TECH_PROFILE_FUNC_BEGIN("DosSemRequest(hSemSynchroSendReceive)");
			usErreur = DosSemRequest(psContextChannel->hSemSynchroSendReceive,
										WAIT_MUTEX_INFINI);
			TECH_PROFILE_FUNC_END;
		}

		if(!usErreur)
		{
			switch(psReceiveData->sStatus.usChannel)
			{
			case DEVIO_OK:
				// on a reçu des données.. attention ! c'est asynchrone, la trame n'est
				// pas forcément complète, comme il peut y avoir des "parasite" en modem...
				UTWProcessReceiveData(psContextChannel,psReceiveData,dReceiveTime);
				break;
			case DEVIO_OVERRUN_ERROR ://LNK_OVERRUN_ERROR	:
				DEVIO_OVERRUN_ERROR;
				UTWComError(psContextChannel, DEVIO_OVERRUN_ERROR) ;

				TECH_PROFILE_OUT("DEVIO_OVERRUN_ERROR");
				psContextChannel->lpduState = LPDU_STATE_DESYNCHRO;
				DevIOStateMachineRun(&(psContextChannel->hStateMachine),EVTS_INDEFINI);
				// Scc saturé en réception
				break;
			case DEVIO_PARITY_ERROR  ://LNK_PARITY_ERROR   :
				// Erreur de parité
				DEVIO_PARITY_ERROR ;
				// mémoriser cette erreur si aucune erreur précédente durant la session de com
				UTWComError(psContextChannel, DEVIO_PARITY_ERROR) ;

				TECH_PROFILE_OUT("DEVIO_PARITY_ERROR");
				psContextChannel->lpduState = LPDU_STATE_DESYNCHRO;
				DevIOStateMachineRun(&(psContextChannel->hStateMachine),EVTS_INDEFINI);
				break;
			case DEVIO_FRAMING_ERROR ://LNK_FRAMING_ERROR	:
				// Caractére incorrect
				// mémoriser cette erreur si aucune erreur précédente durant la session de com
				UTWComError(psContextChannel, DEVIO_FRAMING_ERROR) ;

				TECH_PROFILE_OUT("DEVIO_FRAMING_ERROR");
				psContextChannel->lpduState = LPDU_STATE_DESYNCHRO;
				DevIOStateMachineRun(&(psContextChannel->hStateMachine),EVTS_INDEFINI);
				break;
			case  DEVIO_CONNECTION   ://LNK_CONNECT:
				//connexion sortante
				// on signale la connexion
				break;
			case  DEVIO_EQUIPMENT_CONNECTION://LNK_CONNECT_IN:
				//connexion entrante
				// on signale la connexion
				break;
				
			case DEVIO_ACCES_DENIED:
			case DEVIO_NO_CARRIER:
			case DEVIO_DISCONNECTION:
			case DEVIO_LINE_BUSY:
			case DEVIO_NOT_READY:
			case DEVIO_HARDWARE_FAILURE :
				// erreur de connexion.
				UTWComError(psContextChannel, DEVIO_EQUIPMENT_DISCONNECTION );
	
				TECH_PROFILE_OUT1("DEVIO_HARDWARE_FAILURE(%d)", psReceiveData->sStatus.usChannel);
				psContextChannel->lpduState = LPDU_STATE_DESYNCHRO;
				DevIOStateMachineRun(&(psContextChannel->hStateMachine),EVTS_DISCONNECT);
				break;
			default :            
				
				break;
			}
		
			{
				TECH_PROFILE_FUNC_BEGIN("DosSemClear(hSemSynchroSendReceive)");
				DosSemClear(psContextChannel->hSemSynchroSendReceive);
				TECH_PROFILE_FUNC_END;
			}
		}
	}

	TECH_PROFILE_FUNC_END;
}


DWORD WINAPI UTWHandlerEventChannel(LPVOID unused)
{
BOOL bFin = FALSE;
USHORT usError = DEVIO_BAD_PARAMETERS;	// par défaut : simul pas d'arguments
UCHAR  pszSource[DEVIO_NAME_LAYER+1];	// émetteur de la requête
USHORT usRid;							// identifiant de la requête.
USHORT usLength;						// longueur de la requête
USHORT usPriority;						// priorité de la requête
ULONG  ulId	;							// Identifiant unique de la requete.	
PVOID  pRequest;						// pointeur sur les requêtes reçues.
PSZ pszName = NULL;						// Nom de la boite d'attente de la reponse du CI

	TECH_PROFILE_FUNC_BEGIN("UTWHandlerEventChannel");

	do
	{
		pszName = DevIOGetNameMbxEvent(aucInternalName);

		{
			TECH_PROFILE_FUNC_BEGIN("DevIOReqWait");
			usError = DevIOReqWait(pszName,pszSource,&usRid,&usLength,&usPriority,&ulId,
									DEVIO_REQUEST_WAIT);
			TECH_PROFILE_FUNC_END;
		}

		if (usError == DEVIO_OK)
		{					
			// on alloue la taille
			pRequest = DevIOMemAlloc((ULONG)usLength);

			if(pRequest)
			{
				// une requête reçue: on la lit
				usError = DevIOReqReceiveId(pszName,pszSource,&usRid,pRequest,
													&usLength,&usPriority,ulId);						
				if(!usError)
				{
					// on traite la demande.
					switch(usRid)
					{
						case DEVIO_RID_EVENT_CHANNEL :
							//  réception
							UTWEventChannel(pszSource,pRequest,0);
							break;
						case DEVIO_RID_EVENT_CHANNEL_TIME :
							//  réception
							UTWEventChannel(
								pszSource,
								&((PDEVIO_SRV_SEND_TIME)pRequest)->sSendReceive,
								((PDEVIO_SRV_SEND_TIME)pRequest)->dTime);
							break;
						default:
							break;
					}
				}
				DevIOMemFree(pRequest);
			}
		}

	}while( !bFin );

	TECH_PROFILE_FUNC_END;

	return 0;
}
