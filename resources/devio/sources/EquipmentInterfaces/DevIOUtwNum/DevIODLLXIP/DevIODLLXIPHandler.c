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
/** FILE NAME: DEVIOIEDLLXIPHandler.c					V1.0				 **/	
/**																		     **/
/**   COMMENTS:															     **/
/**																		     **/
/**   Fichier couches Liaison / réseau XIP)				 					 **/
/**																			 **/
/**		Fonctions associées au expiration des TimeOut et Handler des 
		Requêtes issues des interfaces "canal" RS232 et/ou TAPI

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

extern DEVIO_STATEMACHINE_TRANSITIONS sUtwSlaveTransitions[];

#define UTW_TIME_RECEPT_LPDU	3000	// trame en trois secondes très maximal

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
	// on caste le contexte banalisé des Timer
	psContextChannel = (PUTW_CONTEXT_CHANNEL)pvCtxtTimer;

	usErreur = DosSemRequest(psContextChannel->hSemSynchroSendReceive,
								WAIT_MUTEX_INFINI);
	if(!usErreur)
	{
		// mémoriser cette erreur si aucune erreur précédente durant la session de com
		UTWComError(psContextChannel, DEVIO_TIMEOUT_RESPONSE) ;
		
		DevIOStateMachineRun(&(psContextChannel->hStateMachine),EVTS_SILENCE );
		
		DosSemClear(psContextChannel->hSemSynchroSendReceive);	
	}
}


// Timer associé au controle de flux de réception
VOID UTWHandlerTimerFluxRecept(USHORT usIdxTimer,PVOID   pvCtxtTimer)
{
PUTW_CONTEXT_CHANNEL psContextChannel;
USHORT usErreur;

	// on caste le contexte banalisé des Timer
	psContextChannel = (PUTW_CONTEXT_CHANNEL)pvCtxtTimer;
	
	usErreur = DosSemRequest(psContextChannel->hSemSynchroSendReceive,
								WAIT_MUTEX_INFINI);
	if(!usErreur)
	{
		// bon la trame tarde à arrivée : on déclare forfait...
		psContextChannel->usLenLPDUReceive = 0 ;
	
		DosSemClear(psContextChannel->hSemSynchroSendReceive);
	}
}

// Timer associé au controle de flux de réception
VOID UTWHandlerTimerPollingMaster(USHORT usIdxTimer,PVOID   pvCtxtTimer)
{
PUTW_CONTEXT_CHANNEL psContextChannel;
USHORT usErreur;

	// on caste le contexte banalisé des Timer
	psContextChannel = (PUTW_CONTEXT_CHANNEL)pvCtxtTimer;

	usErreur = DosSemRequest(psContextChannel->hSemSynchroSendReceive,
								WAIT_MUTEX_INFINI);
	if(!usErreur)
	{
		// mémoriser cette erreur si aucune erreur précédente durant la session de com
		UTWComError(psContextChannel, DEVIO_TIMEOUT_RESPONSE) ;
		
		DevIOStateMachineRun(&(psContextChannel->hStateMachine),EVTS_MASTER_FAILURE );
		
		DosSemClear(psContextChannel->hSemSynchroSendReceive);	
	}
}

USHORT UTWFinalisePDU(USHORT usLenLPDUReceive, BYTE abyLPDUReceive[], 
					  BYTE abyPduFinal[], PUSHORT pusLenPduFinal)
{
USHORT usErreur = DEVIO_OK;
		
	// Un message est une suite de caractère commençant par <DLE><STX> 
	// le HANDLER de réception assure qu'il commence par <DLE><STX> puisse qu'il filtre au préalable
	// les autres cas...

	// L'intégrité est assuré par le bit de parité par caractère 
	//	(géré par les couches "canaux" de DevIO : Rs232, tapi...) et un octet de 
	// checksum. Le Checksum se fait après bourrage des DLE (DLE inclus dans le checksum)
	
	// le calcul de longueur se fait avant bourrage des DLE (donc or DLE)

	// a-t-on au moins la longueur
	if(usLenLPDUReceive >= XIP_LPDU_OFFSET_LEN_DATA) //(UTW_LPDU_OFFSET_LEN_DATA + 1) )
	{
		memcpy(abyPduFinal,abyLPDUReceive,usLenLPDUReceive);
		*pusLenPduFinal = usLenLPDUReceive ;

		//		  |		
		//	UTW_LPDU_OFFSET_LEN_DATA
		// => + 1 pour long et +1 pour CK
		if( (BYTE)*pusLenPduFinal >= (XIP_LPDU_OFFSET_LEN_DATA + 1 + abyLPDUReceive[XIP_LPDU_OFFSET_LEN_DATA+1] ) )//(UTW_LPDU_OFFSET_LEN_DATA + 1+ abyPduFinal[UTW_LPDU_OFFSET_LEN_DATA]+ 1)) 
		{
			//(*pusLenPduFinal)++;
		}
		else
		{
			// pas de LPDU complet..
			usErreur = DEVIO_TOO_SMALL ;
		}
	}
	else
	{
		// pas de LPDU complet..
		usErreur = DEVIO_TOO_SMALL ;
	}

return(usErreur);
}
// traitement des octets reçus sur le canal (RS232, TAPI..)
// détection des PDU au sens du protocole
// détection des erreurs de PDU
// Activation de l'automate de communication sur erreur ou fin de PDU valide

VOID UTWProcessReceiveData(PUTW_CONTEXT_CHANNEL psContextChannel,PDEVIO_SRV_SEND psReceiveData)
{
ULONG ulCmp;
BOOL  bFinAnalyse = FALSE ; // indicateur de PDU potentiellement valide reçu
USHORT usPDUValide;
BYTE abyPduFinal[LEN_BUFFER_LPDU+1]; // PDU dépourvu de DLE
USHORT usLenPduFinal;

	ulCmp = 0;//XIP_LPDU_OFFSET_PROTOCOL_ID ; //+1

	// on analyse les caractères reçus
	while( (!bFinAnalyse) && (ulCmp < psReceiveData->ulNumberOfByte) )
	{
		if(psContextChannel->usLenLPDUReceive == 0)
		{
			ulCmp = XIP_LPDU_OFFSET_PROTOCOL_ID ;//+1;

			switch(psReceiveData->abyFrame[ulCmp+1])
			{
			case PROTOCOL_UNITE :
				memset(psContextChannel->abyLPDUReceive, 0, sizeof(psContextChannel->abyLPDUReceive));
			   memcpy(psContextChannel->abyLPDUReceive, psReceiveData->abyFrame, 4);
			   psContextChannel->usLenLPDUReceive = 4;
			   ulCmp += 2L ;
			   break;
			default:
			   break;
			}
		}
		else
		{
			// on copie les données reçues à la suite du PDU en cours de formation
			if( (psContextChannel->usLenLPDUReceive +		// ce qui est déjà reçu
				(psReceiveData->ulNumberOfByte - ulCmp) )// + ce qu'il reste
				< sizeof(psContextChannel->abyLPDUReceive) )
			{
				// prendre la suite du PDU
				memcpy(&psContextChannel->abyLPDUReceive[psContextChannel->usLenLPDUReceive] ,//+1
						&psReceiveData->abyFrame[ulCmp],(psReceiveData->ulNumberOfByte - ulCmp));
				
				// on incrément le compteur d'octet du PDU
				psContextChannel->usLenLPDUReceive += (USHORT)(psReceiveData->ulNumberOfByte - ulCmp) ;
				//psContextChannel->usLenLPDUReceive++;
				
				// a-t-on tout reçu ? et si oui, débarassons nous des DLE..
				usPDUValide= UTWFinalisePDU(psContextChannel->usLenLPDUReceive,
											psContextChannel->abyLPDUReceive,
											abyPduFinal,&usLenPduFinal);

				if(usPDUValide == DEVIO_OK)
				{
					DevIOTimerStop(psContextChannel->usIdxTimer);
					// ok on a une trame cohérente
					//DevIOTimerStop(psContextChannel->usIdxTimerFluxRecept);
					
					// en final dans le contexte, le PDU recu est le PDU epure les dle
					//memcpy(psContextChannel->abyLPDUReceive,abyPduFinal,usLenPduFinal);
					psContextChannel->usLenLPDUReceive = usLenPduFinal;

					// tout reçu, mis au propre et prêt pour expédition à la couche supérieure
					// est-ce seulement pour nous ?
					if((psContextChannel->byUTWCurrentAdrLiaison == UTW_ADR_LIAISON_DIFFUSION) ||
						(psContextChannel->asEquipmentContext[psContextChannel->byUTWCurrentAdrLiaison].bCnx ))
					{
						//c'est pour un esclave supporté...
						// réinit
						// UTWSlaveStateMachineSetup(psContextChannel);

						//DevIOStateMachineRun(&(psContextChannel->hStateMachine),EVTS_LPDU_OK);
						DevIOStateMachineRun(&(psContextChannel->hStateMachine),EVTS_ACK);
						// RAZ
						psContextChannel->usLenLPDUReceive = 0 ;
					}
					else
					{
						// dommage, il était beau le PDU reçu.. mais c'est pas nous
						// RAS de la réception
						psContextChannel->usLenLPDUReceive = 0;
					}

				}

				bFinAnalyse = TRUE;
			}
			else
			{
					DevIOTimerStop(psContextChannel->usIdxTimer);
				// ok on ne peut suivre....
				//DevIOTimerStop(psContextChannel->usIdxTimerFluxRecept);

				// réinit de l'au tomate et des poireaux pour faire propre
				// UTWSlaveStateMachineSetup(psContextChannel);

				// dépassement de capacité
				DevIOStateMachineRun(&(psContextChannel->hStateMachine),EVTS_INDEFINI);
				// sortir de la réception

				// on repart à zéro.
				psContextChannel->usLenLPDUReceive = 0 ;					

				bFinAnalyse = TRUE ;
			}
		}
	}
}

// Fonction de traitement des événement sur les canaux
VOID UTWEventChannel(PSZ pszChannelInterfaceName, PDEVIO_SRV_SEND psReceiveData)
{
USHORT usCarTrame = 0;
PUTW_CONTEXT_CHANNEL psContextChannel;
USHORT usErreur;	

	psContextChannel = UTWGetContextChannel(pszChannelInterfaceName,
									psReceiveData->aucChannelAddress);

	if(psContextChannel)
	{
		usErreur = DosSemRequest(psContextChannel->hSemSynchroSendReceive,
									WAIT_MUTEX_INFINI);
		if(!usErreur)
		{
			switch(psReceiveData->sStatus.usChannel)
			{
			case DEVIO_OK:
					// on a reçu des données.. attention ! c'est asynchrone, la trame n'est
					// pas forcément complète, comme il peut y avoir des "parasite" en modem...
					UTWProcessReceiveData(psContextChannel,psReceiveData);
					break;
				case DEVIO_OVERRUN_ERROR ://LNK_OVERRUN_ERROR	:
					DEVIO_OVERRUN_ERROR;
					UTWComError(psContextChannel, DEVIO_OVERRUN_ERROR) ;

					DevIOStateMachineRun(&(psContextChannel->hStateMachine),EVTS_LPDU_ERROR);
					// Scc saturé en réception
					break;
				case DEVIO_PARITY_ERROR  ://LNK_PARITY_ERROR   :
					// Erreur de parité
					DEVIO_PARITY_ERROR ;
					// mémoriser cette erreur si aucune erreur précédente durant la session de com
					UTWComError(psContextChannel, DEVIO_PARITY_ERROR) ;

					DevIOStateMachineRun(&(psContextChannel->hStateMachine),EVTS_LPDU_ERROR);
					break;
				case DEVIO_FRAMING_ERROR ://LNK_FRAMING_ERROR	:
					// Caractére incorrect
					// mémoriser cette erreur si aucune erreur précédente durant la session de com
					UTWComError(psContextChannel, DEVIO_FRAMING_ERROR) ;

					DevIOStateMachineRun(&(psContextChannel->hStateMachine),EVTS_LPDU_ERROR);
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
			
						DevIOStateMachineRun(&(psContextChannel->hStateMachine),EVTS_DISCONNECT);
					break;
				default :            
					
					break;
			}
		
		DosSemClear(psContextChannel->hSemSynchroSendReceive);
		}
	}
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


	do
	{
		pszName = DevIOGetNameMbxEvent(aucInternalName);
		usError = DevIOReqWait(pszName,pszSource,&usRid,&usLength,&usPriority,&ulId,
								DEVIO_REQUEST_WAIT);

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
							UTWEventChannel(pszSource,pRequest);
							break;
						default:
							break;
					}
				}
				DevIOMemFree(pRequest);
			}
		}

	}while( !bFin );

	return 0;
}
