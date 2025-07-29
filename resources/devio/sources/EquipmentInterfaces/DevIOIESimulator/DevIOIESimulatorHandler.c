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
/** FILE NAME: DEVIOIESimulatorHandler.c					V1.O			 **/	
/**																		     **/
/**   COMMENTS:															     **/
/**																		     **/
/**   Interface d'échange de simulation, venant en remplacement de n'importe
/**   quelle interface d'échange donnée. Utilisabledans tout type de 
/**   configuration réelle établie. Nécessite de lancer l'application réelle
/**   avec sa base DEVIO réelle, et  sur la même machine ou une autre machine
/**   DeviO avec la même base lancée avec l'OPTION SIMUL...

/**   Simulation des connexion, déconexion logiques équipements
/**																			 **/
/**		Serveur DevIO 
/**		-------------------------------									     
/**		IE DevIO : DevIOIESimulator.exe
/**		-------------------------------
/**		IC DevIO : DevIOICRs232.exe ou DevIOICTapi.exe ou DevIOICTcpIP.exe	 
/**																			 **/
/**		WINDOWS :		DEVIOIEUNI_TE.EXE
/**																		     **/
/**   REFERENCES  :														     **/
/**																		     **/
/** (c) Technilog - Gif Sur Yvette -							2004		 **/
/**--------------------------------------------------------------------------**/																	
/**	Historicals Informations :												 **/
/**	23/08/2004	Création en vue de la laison Maître							 **/
/******************************************************************************/
#define INCL_BASE

#include <windows.h>	      

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>
#include <conio.h>

#include <sys\types.h>
#include <sys\stat.h>
#include <sys/timeb.h>

#include "servren.h"
#include "serv.h"
#include "os2like.h"

#include "DevIO.h"
#include "DevIOKit.h"

#include "DevIOIESimulator.h"

// Timer associé au controle de flux de réception
VOID DevIOSimulatorHandlerTimerFluxRecept(USHORT usIdxTimer,PVOID   pvCtxtTimer)
{
PDEVIO_SIMULATOR_CONTEXT_CHANNEL psContextChannel;
USHORT usErreur;

	// on caste le contexte banalisé des Timer
	psContextChannel = (PDEVIO_SIMULATOR_CONTEXT_CHANNEL)pvCtxtTimer;

	usErreur = DosSemRequest(psContextChannel->hSemSynchroSendReceive,
								WAIT_MUTEX_INFINI);
	if(!usErreur)
	{
		// bon la trame tarde à arrivée : on déclare forfait...
		psContextChannel->usLenLPDUReceive = 0 ;

		DevIOScreenMsg(DEVIO_SCR_RED,"\nFlow control Timeout  on <%s><%s> ",
										psContextChannel->aucChannelInterface,
										psContextChannel->aucChannelAddress) ;			
		
		DosSemClear(psContextChannel->hSemSynchroSendReceive);
	}
}

// traitement des octets reçus sur le canal (RS232, TAPI..)
// détection des PDU au sens du protocole
// détection des erreurs de PDU
VOID DevIOSimulatorProcessReceiveData(PDEVIO_SIMULATOR_CONTEXT_CHANNEL psContextChannel,PDEVIO_SRV_SEND psReceiveData)
{
ULONG ulCmp;
BOOL  bFinAnalyse = FALSE ; // indicateur de PDU potentiellement valide reçu
PBYTE pbySeparateur;
USHORT usRid;
USHORT usLenPDU,usLenRid;

	ulCmp = 0 ; 

	// on analyse les caractères reçus
	while( (!bFinAnalyse) && (ulCmp < psReceiveData->ulNumberOfByte) )
	{
		if(psContextChannel->usLenLPDUReceive == 0)
		{
			// aucun octet de PDU reçus jusqu'alors
			// on se cale sur un début de trame valide (<DLE><STX>...)
			switch(psReceiveData->abyFrame[ulCmp])
			{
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
											DEVIOSIMULATOR_TIME_RECEPT_LPDU);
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
		else if(psReceiveData->abyFrame[ulCmp] == EOT)
		{
			// fin de trame.. on transforme la demande pour le serveur DEVIO
			// ok on a un trame cohérente
			DevIOTimerStop(psContextChannel->usIdxTimerFluxRecept);

			// la trame est de type DLESTXRID avec DLE et STX sur deux caracères BINAIRES
			usRid = atoi(&psContextChannel->abyLPDUReceive[2]);	

			pbySeparateur = strchr(psContextChannel->abyLPDUReceive,'|');
		
			if(pbySeparateur)
			{
				// calculer la longeur de la chaine associé au RID + un |
				//
				usLenRid = (pbySeparateur - psContextChannel->abyLPDUReceive) + 1 ;

				switch(usRid)
				{
				case DEVIO_RID_WRITE:
					{
					// décoder la trame  et  faire suivre les données écrites au serveur
					// on ote le DLE STX et décompte le EOT
					usLenPDU = DevIOUnsollicitedRead(pbySeparateur+1);
					}
					break;
				}
			}

			// y-a-il plusieurs trames bout à bout
			// la longueur = deux caractères entètes + RID + un | + PDU analysé.
			if((usLenRid + usLenPDU ) < psContextChannel->usLenLPDUReceive)
			{
				memmove(psContextChannel->abyLPDUReceive,
					&psContextChannel->abyLPDUReceive[(usLenRid + usLenPDU )],
					psContextChannel->usLenLPDUReceive - (usLenRid + usLenPDU ));
				
				psContextChannel->usLenLPDUReceive -= (usLenRid + usLenPDU ) ;					
			}
			else
			{
				// RAZ
				psContextChannel->usLenLPDUReceive = 0 ;					
			}


			bFinAnalyse = TRUE;
		}
		else
		{
			// on copie les données reçues à la suite du PDU en cours de formation
			if( (psContextChannel->usLenLPDUReceive +	1)	// ce qui est déjà reçu
				< sizeof(psContextChannel->abyLPDUReceive) )
			{
				psContextChannel->abyLPDUReceive[psContextChannel->usLenLPDUReceive] = 
							psReceiveData->abyFrame[ulCmp++] ;					;

				// prendre la suite du PDU
				// on incrément le compteur d'octet du PDU
				psContextChannel->usLenLPDUReceive += 1 ;
			}
		}
	}
}

// Fonction de traitement des événement sur les canaux
VOID DevIOSimulatorEventChannel(PSZ pszChannelInterfaceName, PDEVIO_SRV_SEND psReceiveData)
{
USHORT usCarTrame = 0;
USHORT usErreur;
PDEVIO_SIMULATOR_CONTEXT_CHANNEL psContextChannel;

	psContextChannel = DevIOSimulatorGetContextChannel(pszChannelInterfaceName,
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
					DevIOSimulatorProcessReceiveData(psContextChannel,psReceiveData);
					break;
				case DEVIO_OVERRUN_ERROR ://LNK_OVERRUN_ERROR	:
					DEVIO_OVERRUN_ERROR;
					// Scc saturé en réception
					break;
				case DEVIO_PARITY_ERROR  ://LNK_PARITY_ERROR   :
					// Erreur de parité
					DEVIO_PARITY_ERROR ;
					// mémoriser cette erreur si aucune erreur précédente durant la session de com
					break;
				case DEVIO_FRAMING_ERROR ://LNK_FRAMING_ERROR	:
					// Caractére incorrect
					// mémoriser cette erreur si aucune erreur précédente durant la session de com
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
					break;
				default :            
					
					break;
			}

		DosSemClear(psContextChannel->hSemSynchroSendReceive);
		}
	}
}


VOID DevIOSimulatorHandlerEventChannel(VOID)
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
		pszName = DevIOGetNameMbxEvent(sSimulator.aucInternalName);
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
							DevIOSimulatorEventChannel(pszSource,pRequest);
							break;
						default:
							break;
					}
						
				}
				DevIOMemFree(pRequest);
			}
		}

	}while( !bFin );
}
