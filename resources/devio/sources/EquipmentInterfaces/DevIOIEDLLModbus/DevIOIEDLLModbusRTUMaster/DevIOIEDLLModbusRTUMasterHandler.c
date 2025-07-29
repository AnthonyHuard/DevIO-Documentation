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
/** FILE NAME: DEVIOIEDLLModbusRTUmasterHandler.c			V1.0			 **/	
/**																		     **/
/**   COMMENTS:															     **/
/**																		     **/
/**   Fichier couches Liaison / réseau UNITELWAY Maître)					 **/
/**																			 **/
/**		Fonctions associées au expiration des TimeOut et Handler des 
		Requêtes issues des interfaces "canal" RS232 et/ou TAPI

/**		Serveur DevIO 
/**		-------------------------------									     
/**		IE DevIO : DevIOIEMODBUS.exe ou autre (DevIOIESofbusPL...)			 **/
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
/**	23/08/2006	Création en vue de la laison Maître							 **/
/******************************************************************************/
#define _DEVIO_MODBUS_DLL_

#include "windows.h"		// include standard WINDOWS

#include "stdio.h"

#include "devio.h"		// include API DevIO : pour application et IE, IC
#include "deviokit.h"	// include propre au IE et IC : interface entre les couches serveur, IE, IC

#include "DevioIEModbusAddress.h"	// include propre aux interfaces DLL Modbus

#include "DevioIEDLLModbus.h"		// include propre au protocole MODBUS toute liaison confondue
#include "DevioIEDLLModbusInternal.h"		// include propre au protocole MODBUS toute liaison confondue


#define MODBUS_RTU_TIME_RECEPT_LPDU	3000	// trame en trois secondes très maximal

BOOL bModbusProcessUnsollicitedData;	// certains protocole (ex : NAPBUS) ne sont pas de vrai MODBUS
										// RTU maître / esclave... ils traitent des données reçus sans demande initiale...		

// fonction de mémorisation de la première erreur de com survenu lors d'un échange
// Attention, une rreur de PARITY ou byBcc peut entraînes par suite un TIMEOUT.. on cherche
// à rester précis dans le diag des erreurs de comm

// L'erreur est remise à zéro en début de chaque session polling ou sélecting
// elle est utilisée pour être associée à la fin d'échange

VOID ModbusRTUComError(PMODBUS_CONTEXT_CHANNEL psContextChannel, USHORT usComError)
{
	if(!psContextChannel->usLastError)
		psContextChannel->usLastError = usComError;
}

// Fonction appelée sur expiration des TimeOut réponse.
VOID ModbusHandlerTimer(USHORT usIdxTimer,PVOID   pvCtxtTimer)
{
PMODBUS_CONTEXT_CHANNEL psContextChannel;

	// on caste le contexte banalisé des Timer
	psContextChannel = (PMODBUS_CONTEXT_CHANNEL)pvCtxtTimer;

	ModbusPushChannelEventStateMachine(psContextChannel, EVTRTUM_TIMEOUT_RESPONSE);
}

// Fonction appelée pour cadencer les communications
VOID ModbusHandlerTimerWait(USHORT usIdxTimer,PVOID   pvCtxtTimer)
{
PMODBUS_CONTEXT_CHANNEL psContextChannel;

	// on caste le contexte banalisé des Timer
	psContextChannel = (PMODBUS_CONTEXT_CHANNEL)pvCtxtTimer;

	ModbusPushChannelEventStateMachine(psContextChannel, EVTRTUM_END_WAIT);
}

// Timer associé au controle de flux de réception
VOID ModbusHandlerTimerFluxRecept(USHORT usIdxTimer,PVOID   pvCtxtTimer)
{
PMODBUS_CONTEXT_CHANNEL psContextChannel;
PMODBUS_CHANNEL_EVENT_FLUX_RECEPT pEvent;

	// on caste le contexte banalisé des Timer
	psContextChannel = (PMODBUS_CONTEXT_CHANNEL)pvCtxtTimer;

	pEvent = (PMODBUS_CHANNEL_EVENT_FLUX_RECEPT) DevIOMemAlloc(
		sizeof(MODBUS_CHANNEL_EVENT_FLUX_RECEPT)
		);

	pEvent->header.process = ModbusProcessChannelEventFluxRecept;
	pEvent->psContextChannel = psContextChannel;

	ModbusPushChannelEvent( &pEvent->header );
}

// traitement des octets reçus sur le canal (RS232, TAPI..)
// détection des PDU au sens du protocole
// détection des erreurs de PDU
// Activation de l'automate de communication sur erreur ou fin de PDU valide

VOID ModbusRTUProcessReceiveData(PMODBUS_CONTEXT_CHANNEL psContextChannel,
								 PDEVIO_SRV_SEND psReceiveData)
{
ULONG  ulCmpByte;
PMODBUS_CHANNEL_EVENT_FLUX_RECEPT pEvent;
BOOL bEndFrame = FALSE;

	// en MODBUS on reçoit de données normalement, si une demande a été émise (maitre-esclave)
	// les données reçues alors qu'aucun Send n'a été fait sont "perdues"..
	// recoît-on des données suite à une question (Normale en Maître-execlave conventionnel MODBUS
	// mais attention à certain propotocle type NAPBUS qui peuvent recevoir sans avoir émis (phase d'appel entrant..)
	if(psContextChannel->psCurrentRequest)
	{
		// on stoppe l'attente réponse : on le fait systématiquement, qu'il tourne ou non, car on peut avoir un
		// asynchronisme entre les actions ActSend qui emettent les données (et la réception qui peut arriver avant que le timer soit lancé ?)
		DevIOTimerStop(psContextChannel->usIdxTimer); 

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nMODBUS Receive %lu bytes on <%s> <%s> ",
			psReceiveData->ulNumberOfByte,
			psContextChannel->aucChannelInterface,
			psContextChannel->aucChannelAddress);
		ModbusPDUDump(psReceiveData->abyFrame, (USHORT)psReceiveData->ulNumberOfByte);

		ulCmpByte = 0 ;
		
		while ( ulCmpByte < psReceiveData->ulNumberOfByte )
		{
			// on lance le contrôle de FLUX temporel : en MODBUS, la fin de trame NORMALE ou
			// ANORMALE est décrété sur expiration d'un timeout inter-caractères..
			//
			// le temps inter-caractère est fixe = 1.5 caractères à 1200 bauds = 10 bits * 1.5
			// = 15 bits =  0.0125 s = environ 15 ms.. mais WINDOWS et nos tâches et les modems sont lents..
			// => 100 ms..

			// Le code fonction 0 correspond à l'émission d'une trame en "mode transparent": la trame d'émission
			// n'est pas formatée, et la trame de réception est intégralement retransmise 
			if ( psContextChannel->psCurrentRequest->byModbusFunction == 0 )
			{
				if ( psContextChannel->usLenLPDUReceive == 0 )
				{
					if ( psContextChannel->ulTimeFluxRecept )
						DevIOTimerStart(psContextChannel->usIdxTimerFluxRecept,FALSE, psContextChannel->ulTimeFluxRecept); 
					else
						DevIOTimerStart(psContextChannel->usIdxTimerFluxRecept,FALSE, DEFAULT_PARAMETER_TIME_FLOW);
				}

				if ( psContextChannel->usLenLPDUReceive < MODBUS_MAX_BYTES_EXTENDED_PDU )
				{
					// mémoriser l'adresse de l'esclave
					psContextChannel->abyLPDUReceive[ psContextChannel->usLenLPDUReceive ] = 
														psReceiveData->abyFrame[ulCmpByte];
					// un caractère de plus = adresse
					psContextChannel->usLenLPDUReceive += 1 ;
				}
			}
			// le modbus est de type maître esclave : on sait donc qui est supposé répondre...
			// on vérifie la cohérence du début de trame : ADR et FONCTION... pour se caler
			else if ( psContextChannel->usLenLPDUReceive == 0 )
			{
				// Démarrage du contrôle de flux
				if(psContextChannel->ulTimeFluxRecept)
					DevIOTimerStart(psContextChannel->usIdxTimerFluxRecept,FALSE, psContextChannel->ulTimeFluxRecept); 
				else
					DevIOTimerStart(psContextChannel->usIdxTimerFluxRecept,FALSE, DEFAULT_PARAMETER_TIME_FLOW); 

				// pas encore de caractères... on attend donc l'adresse de l'esclave
				// on filtre les éventuels caractères parasites amont..
				if (psContextChannel->psCurrentRequest->bSwitchFromVideotext ||
					psReceiveData->abyFrame[ulCmpByte] == 
										psContextChannel->byModbusCurrentLinkAddress)
				{
					// mémoriser l'adresse de l'esclave
					psContextChannel->abyLPDUReceive[psContextChannel->usLenLPDUReceive] = 
														psReceiveData->abyFrame[ulCmpByte];
					// un caractère de plus = adresse
					psContextChannel->usLenLPDUReceive += 1 ;
				}
			}
			else if(psContextChannel->usLenLPDUReceive == 1)
			{
				// on a reçu l'adresse... on reçoit normalement la FONCTION ou ( 0x80 | FONCTION )
				if (psContextChannel->psCurrentRequest->bSwitchFromVideotext ||
					(psReceiveData->abyFrame[ulCmpByte] == 
										psContextChannel->psCurrentRequest->byModbusFunction) || 
					(psReceiveData->abyFrame[ulCmpByte] == 
						(MODBUS_FUNCTION_ERROR | psContextChannel->psCurrentRequest->byModbusFunction)))
				{
					// mémoriser la fonction
					psContextChannel->abyLPDUReceive[psContextChannel->usLenLPDUReceive] = 
														psReceiveData->abyFrame[ulCmpByte];
					// un caractère de plus = Fonction
					psContextChannel->usLenLPDUReceive += 1 ;
				}
				else
				{
					// ce n'est pas le début de trame : on redébute pour se caler...
					psContextChannel->usLenLPDUReceive = 0 ;
					psContextChannel->usLenLPDUExpected = 0;
				}
			}
			else // on a l'adresse et la fonction.... on considère que la suite est la trame..
			{
				if(psContextChannel->usLenLPDUReceive < MODBUS_MAX_BYTES_EXTENDED_PDU)
				{
					psContextChannel->abyLPDUReceive[psContextChannel->usLenLPDUReceive] = 
														psReceiveData->abyFrame[ulCmpByte];
					// un caractère de plus
					psContextChannel->usLenLPDUReceive += 1 ;

					if ( !psContextChannel->psCurrentRequest->bSwitchFromVideotext )
					{
						switch(psContextChannel->psCurrentRequest->byModbusFunction)
						{
						case MODBUS_FCT_1_READ_BITS:
						case MODBUS_FCT_2_READ_BITS:
						case MODBUS_FCT_3_READ_WORDS:
						case MODBUS_FCT_4_READ_WORDS:
							// c'est une fonction Modbus connue : on optimise la réception.
							// on vient de recevoir ou on a déjà reçu le nombre d'octets de la partie "data"....
							// il est donc en indice derrière la FONCTION (indice 2)
							// il y a en plus le CRC sur 2 octets a recevoir, et on a recu 
							// l'@, la fonction, et le nombre d'octet de données=> + 5
							//
							// A-t-on tout reçu ?
							//
							if ( psContextChannel->abyLPDUReceive[1] == (MODBUS_FUNCTION_ERROR | psContextChannel->psCurrentRequest->byModbusFunction) )
							{
								if (  psContextChannel->usLenLPDUReceive == 5 )
									bEndFrame = TRUE;
							}
							else
							{
								if ( psContextChannel->abyLPDUReceive[MODBUS_RTU_LPDU_OFFSET_DATA_LIAISON] + 5 == psContextChannel->usLenLPDUReceive )
									bEndFrame = TRUE;
							}
							break;

						case MODBUS_FCT_5_WRITE_ONE_BIT:
						case MODBUS_FCT_6_WRITE_ONE_WORD:
						case MODBUS_FCT_15_WRITE_BITS:
						case MODBUS_FCT_16_WRITE_WORDS:
							if ( psContextChannel->abyLPDUReceive[1] == (MODBUS_FUNCTION_ERROR | psContextChannel->psCurrentRequest->byModbusFunction) )
							{
								if ( psContextChannel->usLenLPDUReceive == 5 )
									bEndFrame = TRUE;
							}
							else
							{
								if ( psContextChannel->usLenLPDUReceive == 8 )
									bEndFrame = TRUE;
							}
							break;

						default:
							// ne rien faire la fin de trame sera détectée sur TIMEOUTCAR
							// un caractère de plus
							break;
						}
						if ( bEndFrame )
						{
							// toute est on peut traiter...
							// on arrête le contrôle de flux..
							DevIOTimerStop(psContextChannel->usIdxTimerFluxRecept); 

							pEvent = (PMODBUS_CHANNEL_EVENT_FLUX_RECEPT) DevIOMemAlloc(
								sizeof(MODBUS_CHANNEL_EVENT_FLUX_RECEPT)
								);

							psContextChannel->usLenLPDUExpected = psContextChannel->usLenLPDUReceive;
							pEvent->header.process = ModbusProcessChannelEventEndReceptLg;
							pEvent->psContextChannel = psContextChannel;

							ModbusPushChannelEvent( &pEvent->header );

							ulCmpByte = psReceiveData->ulNumberOfByte; // fin de la boucle
						}
					}
				}
			}

			ulCmpByte += 1 ;
		}

		if (!bEndFrame)
			DevIOTimerRestart( psContextChannel->usIdxTimerFluxRecept ); 
	}
	else if(psContextChannel->bModbusProcessUnsollicitedData)
	{
		DevIOScreenMsg(DEVIO_SCR_BLACK,
			"\nMODBUS Receive UNSOLLICITED %lu bytes on <%s> <%s>=> Process them ",
			psReceiveData->ulNumberOfByte,
			psContextChannel->aucChannelInterface,
			psContextChannel->aucChannelAddress);
		ModbusPDUDump(psReceiveData->abyFrame, (USHORT)psReceiveData->ulNumberOfByte);
		
		// Démarrage redémarrage du contrôle de flux
		if(psContextChannel->ulTimeFluxRecept)
			DevIOTimerStart(psContextChannel->usIdxTimerFluxRecept,FALSE, psContextChannel->ulTimeFluxRecept); 
		else
			DevIOTimerStart(psContextChannel->usIdxTimerFluxRecept,FALSE, DEFAULT_PARAMETER_TIME_FLOW); 

		if((psContextChannel->usLenLPDUReceive + (USHORT)psReceiveData->ulNumberOfByte) 
													< MODBUS_MAX_BYTES_EXTENDED_PDU)
		{
			memcpy(&psContextChannel->abyLPDUReceive[psContextChannel->usLenLPDUReceive],  
							psReceiveData->abyFrame, (USHORT)psReceiveData->ulNumberOfByte);
			// un caractère de plus
			psContextChannel->usLenLPDUReceive += (USHORT)psReceiveData->ulNumberOfByte;

			if (psContextChannel->abyLPDUReceive[1] == MODBUS_FCT_25_EVENT_SOFBUS && 
				psContextChannel->abyLPDUReceive[MODBUS_RTU_LPDU_OFFSET_DATA_LIAISON] + 5 == psContextChannel->usLenLPDUReceive)
			{
				DevIOTimerStop(psContextChannel->usIdxTimerFluxRecept); 

				pEvent = (PMODBUS_CHANNEL_EVENT_FLUX_RECEPT) DevIOMemAlloc(
					sizeof(MODBUS_CHANNEL_EVENT_FLUX_RECEPT)
					);
				psContextChannel->usLenLPDUExpected = psContextChannel->usLenLPDUReceive;
				pEvent->header.process = ModbusProcessChannelEventEndReceptLg;
				pEvent->psContextChannel = psContextChannel;

				ModbusPushChannelEvent( &pEvent->header );
			}
		}
	}
	else
	{
		DevIOScreenMsg(DEVIO_SCR_RED,
			"\nMODBUS Receive UNSOLLICITED %lu bytes on <%s> <%s> => Garbage collector ",
			psReceiveData->ulNumberOfByte,
			psContextChannel->aucChannelInterface,
			psContextChannel->aucChannelAddress);
		ModbusPDUDump(psReceiveData->abyFrame, (USHORT)psReceiveData->ulNumberOfByte);
	}
}

// Fonction de traitement des événement sur les canaux
VOID ModbusRTUEventChannel(PSZ pszChannelInterfaceName, PDEVIO_SRV_SEND psReceiveData)
{
USHORT usErreur= DEVIO_OK;
USHORT usIndexChannel;
PMODBUS_CONTEXT_CHANNEL psContextChannel;

	usErreur = ModbusRTUGetIndexChannelByAddress(
		pszChannelInterfaceName,
		psReceiveData->aucChannelAddress,
		psReceiveData->aucEquipmentCallAddress,
		&usIndexChannel);

	if(usErreur == DEVIO_OK)
	{
		psContextChannel = &sChannelContext[usIndexChannel];

		psContextChannel->ulControlFlag = psReceiveData->ulControlFlag;

		switch(psReceiveData->sStatus.usChannel)
		{
		case DEVIO_OK:
				// on a reçu des données.. attention ! c'est asynchrone, la trame n'est
				// pas forcément complète, comme il peut y avoir des "parasite" en modem...
				ModbusRTUProcessReceiveData(psContextChannel,psReceiveData);
				break;

		case DEVIO_OVERRUN_ERROR :
			if(psContextChannel->psCurrentRequest)
			{
				// une requête en cours
				ModbusNotifyEquipmentStatus("",
					psContextChannel->psEquipmentContext[psContextChannel->usIndiceCourantEq].hObjectHandle,
					DEVIO_OVERRUN_ERROR);
			}

			DevIOStateMachineRun(&(psContextChannel->hStateMachine),EVTRTUM_LPDU_ERROR);
			break;
		case DEVIO_PARITY_ERROR  :  
			if(psContextChannel->psCurrentRequest)
			{
				// une requête en cours
				ModbusNotifyEquipmentStatus("",
					psContextChannel->psEquipmentContext[psContextChannel->usIndiceCourantEq].hObjectHandle,
					DEVIO_PARITY_ERROR);
			}

			DevIOStateMachineRun(&(psContextChannel->hStateMachine),EVTRTUM_LPDU_ERROR);
			break;
		case DEVIO_FRAMING_ERROR ://LNK_FRAMING_ERROR	:
			if(psContextChannel->psCurrentRequest)
			{
				// une requête en cours
				ModbusNotifyEquipmentStatus("",
					psContextChannel->psEquipmentContext[psContextChannel->usIndiceCourantEq].hObjectHandle,
					DEVIO_FRAMING_ERROR);
			}

			DevIOStateMachineRun(&(psContextChannel->hStateMachine),EVTRTUM_LPDU_ERROR);
			break;

		case DEVIO_INCOMING_CALL:
			// appel entrant
			DevIOStateMachineRun(&(psContextChannel->hStateMachine),EVTRTUM_INCOMING_CONNECTION);
			break;

		case DEVIO_CONNECTION   :
			//connexion sortante
			DevIOStateMachineRun(&(psContextChannel->hStateMachine),EVTRTUM_CONNECTION);
			// on signale la connexion
			break;
		
		case DEVIO_DISCONNECTION   :
			// déconnexion sortante ou non sollicitée
			DevIOStateMachineRun(&(psContextChannel->hStateMachine),EVTRTUM_DISCONNECTION);
			break;

		case DEVIO_ACCES_DENIED:
		case DEVIO_NO_CARRIER:
		case DEVIO_LINE_BUSY:
		case DEVIO_NOT_READY:
		case DEVIO_HARDWARE_FAILURE:
			// erreur de connexion.
			DevIOStateMachineRun(&(psContextChannel->hStateMachine),EVTRTUM_DISCONNECTION);
			break;

		default :            
			break;
		}
	}
}

DWORD WINAPI ModbusHandlerEventChannel(LPVOID unused)
{
BOOL bFin = FALSE;
USHORT usErreur = DEVIO_BAD_PARAMETERS;	// par défaut : simul pas d'arguments
UCHAR  pszSource[DEVIO_NAME_LAYER+1];	// émetteur de la requête
USHORT usRid;							// identifiant de la requête.
USHORT usLength;						// longueur de la requête
USHORT usPriority;						// priorité de la requête
ULONG  ulId	;							// Identifiant unique de la requete.	
PSZ pszName = NULL;						// Nom de la boite d'attente de la reponse du CI
PMODBUS_CHANNEL_EVENT_RECEIVE_DATA pEvent;
BOOL   bFreeEvent;

	do
	{
		pszName = DevIOGetNameMbxEvent(aucInternalName);
		usErreur = DevIOReqWait(pszName,pszSource,&usRid,&usLength,&usPriority,&ulId,
								DEVIO_REQUEST_WAIT);

		if (usErreur == DEVIO_OK)
		{					
			// on alloue la taille
			pEvent = (PMODBUS_CHANNEL_EVENT_RECEIVE_DATA) DevIOMemAlloc(
				sizeof(MODBUS_CHANNEL_EVENT_RECEIVE_DATA) + usLength
				);

			if(pEvent)
			{
				bFreeEvent = TRUE;
				pEvent->header.process = ModbusProcessChannelEventReceiveData;

				// une requête reçue: on la lit
				usErreur = DevIOReqReceiveId(pszName,pEvent->pszSource,&usRid,pEvent->pData,
													&usLength,&usPriority,ulId);						
				if(!usErreur)
				{
					// on traite la demande.
					switch(usRid)
					{
						case DEVIO_RID_EVENT_CHANNEL :
							//  réception
							ModbusPushChannelEvent( &pEvent->header );
							bFreeEvent = FALSE;
							break;
						default:
							break;
					}
						
				}

				if ( bFreeEvent ) DevIOMemFree( (PCHAR) pEvent );
			}
		}

	}while( !bFin );

	return 0;
}

DWORD WINAPI ModbusHandlerEventStateMachine(LPVOID unused)
{
	do
	{
		// Dépiler l'évenement
		PMODBUS_CHANNEL_EVENT pChannelEvent = ModbusPullChannelEvent();

		// Traiter l'évenement
		pChannelEvent->process(pChannelEvent);

		DevIOMemFree( (PCHAR) pChannelEvent );
	}
	while ( TRUE );

	return 0;
}

VOID ModbusProcessChannelEventReceiveData(PMODBUS_CHANNEL_EVENT_RECEIVE_DATA pEvent)
{
	ModbusRTUEventChannel(pEvent->pszSource, (PDEVIO_SRV_SEND) pEvent->pData);
}

VOID ModbusProcessChannelEventStateMachine(PMODBUS_CHANNEL_EVENT_STATE_MACHINE pEvent)
{
	DevIOStateMachineRun( &(pEvent->psContextChannel->hStateMachine), pEvent->eStateMachineEvent );
}

VOID ModbusProcessChannelEventEndRecept(PMODBUS_CHANNEL_EVENT_FLUX_RECEPT pEvent, BOOL lg)
{
USHORT	usErreur= DEVIO_OK;
USHORT	usCRC;
BOOL	bCRC16Ok = FALSE ;
PMODBUS_CONTEXT_CHANNEL psContextChannel = pEvent->psContextChannel;
USHORT	usLenLPDUReceive;

	if(lg)
		DevIOScreenMsg(
		DEVIO_SCR_BLACK,
		"\nExpected length received %d (current %d) for <%s><%s>",
		psContextChannel->usLenLPDUExpected,
		psContextChannel->usLenLPDUReceive,
		psContextChannel->aucChannelInterface,
		psContextChannel->aucChannelAddress
		);
	else
		DevIOScreenMsg(
		DEVIO_SCR_BLACK,
		"\nFlow Timeout for <%s><%s>",
		psContextChannel->aucChannelInterface,
		psContextChannel->aucChannelAddress
		);

	if(psContextChannel->usLenLPDUExpected)
		usLenLPDUReceive = psContextChannel->usLenLPDUExpected;
	else
		usLenLPDUReceive = psContextChannel->usLenLPDUReceive;


	if ( pEvent->psContextChannel->psCurrentRequest && pEvent->psContextChannel->psCurrentRequest->byModbusFunction == 0 )
	{
		DevIOStateMachineRun(&(pEvent->psContextChannel->hStateMachine),EVTRTUM_LPDU_OK );
		return;
	}

	// en modbus, la fin de trame est décrétée sur TIMEOUT de FLUX = 1.5 
	// Caractère si vitesse < 19200Bps et 750µs si >....
	//
	// on vérifie l'exactitude de la trame : les caractères amont ont été supprimés lors de la 
	// réception au fil de l'eau (callage sur ADRESSE et FONCTION)
	//
	// on suppose que les deux derniers caractères sont le CRC16 : on ote les CRC_f et CRC_F
	// du calcule =>  usLenLPDUReceive - 2
	if ( usLenLPDUReceive >= 4 )
	{
		usCRC = ModbusCRC16(
			psContextChannel->abyLPDUReceive,
			(USHORT)(usLenLPDUReceive - 2)
			);
		
		// on compare le CRC calculé avec le CRC reçu
		// Attention, la norme dit que le CRC est en little endian (Intel) alors que le reste des data est en big endian (Motorola)
		
		// Poids Faible ?
		if((usCRC % 256) == psContextChannel->abyLPDUReceive[usLenLPDUReceive-2])
		{
			// Poids fort ?
			if((usCRC / 256) == psContextChannel->abyLPDUReceive[usLenLPDUReceive-1])
			{
				bCRC16Ok = TRUE ;
			}
		}
		if ( !bCRC16Ok )
		{
			DevIOScreenMsg(
				DEVIO_SCR_RED,
				"<%s><%s> Bad CRC received %02X%02X - expected %04X on length %u",
				psContextChannel->aucChannelInterface,
				psContextChannel->aucChannelAddress,
				psContextChannel->abyLPDUReceive[usLenLPDUReceive-1],
				psContextChannel->abyLPDUReceive[usLenLPDUReceive-2],
				usCRC,
				usLenLPDUReceive - 2
				);
		}
		else if ( !lg )
		{
			// Vérifier que si on reconnait le code fonction, on a la bonne longueur
			if((usLenLPDUReceive < MODBUS_MAX_BYTES_EXTENDED_PDU)&&
			   (psContextChannel->psCurrentRequest)	)	
			{
				USHORT usExpectedLength = 0;
				BOOL bEndFrame = FALSE;
				switch(psContextChannel->psCurrentRequest->byModbusFunction)
				{
				case MODBUS_FCT_1_READ_BITS:
				case MODBUS_FCT_2_READ_BITS:
				case MODBUS_FCT_3_READ_WORDS:
				case MODBUS_FCT_4_READ_WORDS:
				case MODBUS_FCT_25_EVENT_SOFBUS:
					// c'est une fonction Modbus connue : on optimise la réception.
					// on vient de recevoir ou on a déjà reçu le nombre d'octets de la partie "data"....
					// il est donc en indice derrière la FONCTION (indice 2)
					// il y a en plus le CRC sur 2 octets a recevoir, et on a recu 
					// l'@, la fonction, et le nombre d'octet de données=> + 5
					//
					// A-t-on tout reçu ?
					//
					if ( psContextChannel->abyLPDUReceive[1] == (MODBUS_FUNCTION_ERROR | psContextChannel->psCurrentRequest->byModbusFunction) )
						usExpectedLength = 5;
					else
						usExpectedLength = psContextChannel->abyLPDUReceive[MODBUS_RTU_LPDU_OFFSET_DATA_LIAISON] + 5;

					if ( usLenLPDUReceive == usExpectedLength )
						bEndFrame = TRUE;
					break;

				case MODBUS_FCT_5_WRITE_ONE_BIT:
				case MODBUS_FCT_6_WRITE_ONE_WORD:
				case MODBUS_FCT_15_WRITE_BITS:
				case MODBUS_FCT_16_WRITE_WORDS:
					if ( psContextChannel->abyLPDUReceive[1] == (MODBUS_FUNCTION_ERROR | psContextChannel->psCurrentRequest->byModbusFunction) )
						usExpectedLength = 5;
					else
						usExpectedLength = 8;

					if ( usLenLPDUReceive == usExpectedLength )
						bEndFrame = TRUE;
					break;

				default:
					// Considérer que la longueur est bonne si elle n'est pas attendue dans la trame
					bEndFrame = TRUE;
					break;
				}
				if ( !bEndFrame )
				{
					// On n'a pas reçu une trame complète mais pourtant on a un bon CRC
					//  ça arrive !
					DevIOScreenMsg(
						DEVIO_SCR_RED,
						"<%s><%s> Bad frame length : received %u - expected %u",
						psContextChannel->aucChannelInterface,
						psContextChannel->aucChannelAddress,
						usLenLPDUReceive,
						usExpectedLength
						);

					bCRC16Ok = FALSE;
				}
			}
		}
	}

	if (psContextChannel->psCurrentRequest &&
		psContextChannel->psCurrentRequest->bSwitchFromVideotext)
	{
		// on vérifie la cohérence du début de trame : ADR et FONCTION
		if (psContextChannel->abyLPDUReceive[MODBUS_RTU_LPDU_OFFSET_ADR_LIAISON] !=
				psContextChannel->byModbusCurrentLinkAddress ||
			psContextChannel->abyLPDUReceive[MODBUS_RTU_LPDU_OFFSET_FUNCTION_LIAISON] !=
				psContextChannel->psCurrentRequest->byModbusFunction &&
			psContextChannel->abyLPDUReceive[MODBUS_RTU_LPDU_OFFSET_FUNCTION_LIAISON] !=
				(psContextChannel->psCurrentRequest->byModbusFunction | MODBUS_FUNCTION_ERROR) )
		{
			bCRC16Ok = FALSE;
		}
	}

	if(bCRC16Ok)
	{
		// trame OK
		DevIOStateMachineRun(&(psContextChannel->hStateMachine),EVTRTUM_LPDU_OK );
	}
	else
	{
		// trame NOK
		DevIOStateMachineRun(&(psContextChannel->hStateMachine),EVTRTUM_TIMEOUT_FLUX );
	}
}

VOID ModbusProcessChannelEventFluxRecept(PMODBUS_CHANNEL_EVENT_FLUX_RECEPT pEvent)
{
	ModbusProcessChannelEventEndRecept(pEvent, FALSE);
}

VOID ModbusProcessChannelEventEndReceptLg(PMODBUS_CHANNEL_EVENT_FLUX_RECEPT pEvent)
{
	ModbusProcessChannelEventEndRecept(pEvent, TRUE);
}
