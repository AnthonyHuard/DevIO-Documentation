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
/** FILE NAME: DEVIOIEDLLUTWmasterHandler.c			V1.0					 **/	
/**																		     **/
/**   COMMENTS:															     **/
/**																		     **/
/**   Fichier couches Liaison / réseau UNITELWAY Maître)					 **/
/**																			 **/
/**		Fonctions associées au expiration des TimeOut et Handler des 
		Requêtes issues des interfaces "canal" RS232 et/ou TAPI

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

#include "servren.h"
#include "serv.h"		// apiric pour portages éventuels

#include "os2like.h"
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
	
	// mémoriser cette erreur si aucune erreur précédente durant la session de com
	UTWComError(psContextChannel, DEVIO_TIMEOUT_RESPONSE) ;
	
	DevIOScreenMsg(DEVIO_SCR_RED,"\nTimeout for %u ? <%s><%s> ",
									psContextChannel->byUTWCurrentAdrLiaison,
									psContextChannel->aucChannelInterface,
									psContextChannel->aucChannelAddress) ;			

	usErreur = DosSemRequest(psContextChannel->hSemSynchroSendReceive,
								WAIT_MUTEX_INFINI);
	if(!usErreur)
	{
		DevIOStateMachineRun(&(psContextChannel->hStateMachine),EVTM_SILENCE );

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

	DevIOScreenMsg(DEVIO_SCR_RED,"\nFlow Timeout for %u ? <%s><%s> ",
									psContextChannel->byUTWCurrentAdrLiaison,
										psContextChannel->aucChannelInterface,
											psContextChannel->aucChannelAddress) ;			

	usErreur = DosSemRequest(psContextChannel->hSemSynchroSendReceive,
								WAIT_MUTEX_INFINI);
	if(!usErreur)
	{
		
		// bon la trame tarde à arrivée : on déclare forfait...
		psContextChannel->usLenLPDUReceive = 0 ;

		
		DosSemClear(psContextChannel->hSemSynchroSendReceive);
	}
}




USHORT UTWFinalisePDU(USHORT usLenLPDUReceive, BYTE abyLPDUReceive[], 
					  BYTE abyPduFinal[], PUSHORT pusLenPduFinal)
{
USHORT usErreur = DEVIO_OK;
USHORT usCmp;
BYTE byBcc; 
USHORT usCmpDLETransparence;
		
	// Un message est une suite de caractère commençant par <DLE><STX> 
	// le HANDLER de réception assure qu'il commence par <DLE><STX> puisse qu'il filtre au préalable
	// les autres cas...

	// L'intégrité est assuré par le bit de parité par caractère 
	//	(géré par les couches "canaux" de DevIO : Rs232, tapi...) et un octet de 
	// checksum. Le Checksum se fait après bourrage des DLE (DLE inclus dans le checksum)
	
	// le calcul de longueur se fait avant bourrage des DLE (donc or DLE)

	// a-t-on au moins la longueur et le Bcc ??
	if(usLenLPDUReceive >= (UTW_LPDU_OFFSET_LEN_DATA + 1) )
	{
		// créer le PDU sans DLE de bourrage
		usCmpDLETransparence = 0 ;

		// remettre l'entete LIAISON tel quel
		memcpy(abyPduFinal,abyLPDUReceive,UTW_LPDU_OFFSET_LEN_DATA);
		*pusLenPduFinal = UTW_LPDU_OFFSET_LEN_DATA ;

		// Le PDU est complétement bourré !!... On le cuve... enfin on gère la transparence 
		// DLE je veux dire..
		// La transparence est assurée par l'insertion / retrait de caractères <DLE> 
		// (Le caractère DLE est dupliqué dans le champs <data_liaison> 
		// Si le champ longueur vaut DLE, il est double. 
		// Les champs <ADR> et <byBcc> ne sont jamais doubles.

		for(usCmp = UTW_LPDU_OFFSET_LEN_DATA ; usCmp < usLenLPDUReceive  ; usCmp++)
		{
			if(abyLPDUReceive[usCmp] == DLE)
			{
				if(abyLPDUReceive[usCmp+1] == DLE)
				{
					// doublage de DLE => on enlève un DLE dans le PDU final, donc on passe un DLE
					usCmpDLETransparence += 1 ;

					//%%MODIF
					abyPduFinal[*pusLenPduFinal] = abyLPDUReceive[usCmp];
					*pusLenPduFinal += 1 ;

					//Deux DLE passés, on passe ces 2 caracteres!
					usCmp+=1;
				}
				else
				{
					// DLE épuré normalement du DLE précédent
					abyPduFinal[*pusLenPduFinal] = abyLPDUReceive[usCmp];
					*pusLenPduFinal += 1 ;
				}
			}
			else
			{
				// caractère autre que DLE.
				abyPduFinal[*pusLenPduFinal] = abyLPDUReceive[usCmp];
				*pusLenPduFinal += 1 ;
			}
		}

		// a-t-on un PDU entier ? attention on a peut-être plus si des parasites derrière...
		// 0 -- LONG <DATA><CK> 
		//		  |		
		//	UTW_LPDU_OFFSET_LEN_DATA
		// => + 1 pour long et +1 pour CK
		if((BYTE)*pusLenPduFinal >= (UTW_LPDU_OFFSET_LEN_DATA + 1+ abyPduFinal[UTW_LPDU_OFFSET_LEN_DATA]+ 1)) 
		{
			// on vérifie le byBcc avant débourrage
			// BCC = somme modulo 256 des octets du LPDU, du DLE d'entete au dernier octet de <data_liaison>
			
			byBcc =  0 ;
			
			// en toute théorie, si le LPDU est complet, le dernier caractère et le BCC... et n'est
			// pas pris en compte dans le calcul
			for(usCmp = 0 ; 
				usCmp < UTW_LPDU_OFFSET_LEN_DATA + (abyPduFinal[UTW_LPDU_OFFSET_LEN_DATA] + usCmpDLETransparence+1);
				usCmp++)
			{
				byBcc += abyLPDUReceive[usCmp];
			}

			// l'intégrité est-elle vérifiée ?
			if(byBcc ==
				abyLPDUReceive[UTW_LPDU_OFFSET_LEN_DATA + (abyPduFinal[UTW_LPDU_OFFSET_LEN_DATA])+usCmpDLETransparence+1])
			{
				// PDU complet et BCC ok
				
				// longueur du PDU hors DLE et BCC
				*pusLenPduFinal = UTW_LPDU_OFFSET_LEN_DATA + abyPduFinal[UTW_LPDU_OFFSET_LEN_DATA] +1;
				usErreur = DEVIO_OK ;
			}
			else
			{
				// BCC non ok
				usErreur = DEVIO_CHECKSUM_ERROR ;
				DevIOScreenMsg(DEVIO_SCR_RED,"\nBCC error !! ") ;			

			}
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


	ulCmp = 0 ; 

	if(psReceiveData->ulNumberOfByte > 1)
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nReceive %u byte(s) ",psReceiveData->ulNumberOfByte);
	
	// on analyse les caractères reçus
	while( (!bFinAnalyse) && (ulCmp < psReceiveData->ulNumberOfByte) )
	{
		if(psContextChannel->usLenLPDUReceive == 0)
		{
			// aucun octet de PDU reçus jusqu'alors
			// on se cale sur un début de trame valide (ACK, NACK, EOT, <DLE><STX>)
			switch(psReceiveData->abyFrame[ulCmp])
			{
			case ACK :
				//%MODIF
				// caractère reçu valide..
				if( psReceiveData->ulNumberOfByte == 1 )
				{
					// Un seul caractere recu !
					bFinAnalyse = TRUE ;
					DevIOStateMachineRun(&(psContextChannel->hStateMachine),EVTM_ACK);
				}
				else
				{
					//Un ack et une suite... 
					DevIOStateMachineRun(&(psContextChannel->hStateMachine),EVTM_ACK);
					//Moins un caractere a prendre en compte dans la trame
					psReceiveData->ulNumberOfByte-=1;
					//Nouvelle trame 
					memcpy(psReceiveData->abyFrame,&psReceiveData->abyFrame[1], psReceiveData->ulNumberOfByte);
				}
				break;
			case NACK :
				// caractère reçu valide..
				bFinAnalyse = TRUE ;
				DevIOStateMachineRun(&(psContextChannel->hStateMachine),EVTM_NACK);
				break;

			case EOT :
				// caractère reçu valide..
				bFinAnalyse = TRUE ;
				DevIOStateMachineRun(&(psContextChannel->hStateMachine),EVTM_EOT);
				break;

			case DLE :
				// c'est peut-être un début de PDU...
				psContextChannel->abyLPDUReceive[0] = DLE ; // premier caractère de PDU
				psContextChannel->usLenLPDUReceive = 1 ;					
				// passer au suivant..
				ulCmp += 1L ;
				// amorcer la surveillance de flux de réception : les trames doivent être
				// reues en X millisecondes
				DevIOTimerStart(psContextChannel->usIdxTimerFluxRecept,
											FALSE, // non périodique
											UTW_TIME_RECEPT_LPDU);
				break;
			default:
				// caractère inattendu en première position. Passer au suivant
				ulCmp += 1L ;
				break;
			}
		}
		else if(psContextChannel->usLenLPDUReceive == 1)
		{
			// au moins un octet reçu précédemment, donc un DLE puisque le reste est filtré
			switch(psReceiveData->abyFrame[ulCmp])
			{
			case STX:
				psContextChannel->abyLPDUReceive[1] = STX ; // second caractère du PDU bien parti..
				psContextChannel->usLenLPDUReceive = 2 ;					
				// carcatère reçu suivant				
				ulCmp += 1L ;
				break;
			default:
				// bizarre, on considère donc aucune réception valide (car le premier était un DLE)
				psContextChannel->usLenLPDUReceive = 0 ;					
				// carcatère reçu suivant
				ulCmp += 1L ;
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
				memcpy(&psContextChannel->abyLPDUReceive[psContextChannel->usLenLPDUReceive] ,
						&psReceiveData->abyFrame[ulCmp],(psReceiveData->ulNumberOfByte - ulCmp));
				
				// on incrément le compteur d'octet du PDU
				psContextChannel->usLenLPDUReceive += (USHORT)(psReceiveData->ulNumberOfByte - ulCmp) ;
				
				// a-t-on tout reçu ? et si oui, débarassons nous des DLE..
				usPDUValide= UTWFinalisePDU(psContextChannel->usLenLPDUReceive,
											psContextChannel->abyLPDUReceive,
											abyPduFinal,&usLenPduFinal);

				if(usPDUValide == DEVIO_OK)
				{
					// ok on a un trame cohérente
					DevIOTimerStop(psContextChannel->usIdxTimerFluxRecept);
					// 
					// en final dans le contexte, le PDU recu est le PDU épuré des DLE
					memcpy(psContextChannel->abyLPDUReceive,abyPduFinal,usLenPduFinal);
					psContextChannel->usLenLPDUReceive = usLenPduFinal;


					
					// tout reçu, mis au propre et prêt pour expédition à la couche supérieure
					DevIOStateMachineRun(&(psContextChannel->hStateMachine),EVTM_LPDU_OK);
				
					// RAZ
					psContextChannel->usLenLPDUReceive = 0 ;					

				}
				else if(usPDUValide == DEVIO_CHECKSUM_ERROR)
				{
					// ok on a un trame incohérente
					DevIOTimerStop(psContextChannel->usIdxTimerFluxRecept);

					// tout reçu avec erreur byBcc.
					UTWComError(psContextChannel, DEVIO_CHECKSUM_ERROR) ;
					DevIOStateMachineRun(&(psContextChannel->hStateMachine),EVTM_LPDU_ERROR);

					// RAZ
					psContextChannel->usLenLPDUReceive = 0 ;					
				}

				bFinAnalyse = TRUE;
			}
			else
			{
				// ok on a un trame cohérente
				DevIOTimerStop(psContextChannel->usIdxTimerFluxRecept);
				// dépassement de capacité
				DevIOStateMachineRun(&(psContextChannel->hStateMachine),EVTM_INDEFINI);
				// RAZ
				psContextChannel->usLenLPDUReceive = 0 ;					
				// sortir de la réception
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

					DevIOStateMachineRun(&(psContextChannel->hStateMachine),EVTM_LPDU_ERROR);
					// Scc saturé en réception
					break;
				case DEVIO_PARITY_ERROR  ://LNK_PARITY_ERROR   :
					// Erreur de parité
					DEVIO_PARITY_ERROR ;
					// mémoriser cette erreur si aucune erreur précédente durant la session de com
					UTWComError(psContextChannel, DEVIO_PARITY_ERROR) ;

					DevIOStateMachineRun(&(psContextChannel->hStateMachine),EVTM_LPDU_ERROR);
					break;
				case DEVIO_FRAMING_ERROR ://LNK_FRAMING_ERROR	:
					// Caractére incorrect
					// mémoriser cette erreur si aucune erreur précédente durant la session de com
					UTWComError(psContextChannel, DEVIO_FRAMING_ERROR) ;

					DevIOStateMachineRun(&(psContextChannel->hStateMachine),EVTM_LPDU_ERROR);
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
			
						DevIOStateMachineRun(&(psContextChannel->hStateMachine),EVTM_DISCONNECT);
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
USHORT usErreur = DEVIO_BAD_PARAMETERS;	// par défaut : simul pas d'arguments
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
		usErreur = DevIOReqWait(pszName,pszSource,&usRid,&usLength,&usPriority,&ulId,
								DEVIO_REQUEST_WAIT);

		if (usErreur == DEVIO_OK)
		{					
			// on alloue la taille
			pRequest = DevIOMemAlloc((ULONG)usLength);

			if(pRequest)
			{
				// une requête reçue: on la lit
				usErreur = DevIOReqReceiveId(pszName,pszSource,&usRid,pRequest,
													&usLength,&usPriority,ulId);						
				if(!usErreur)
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
