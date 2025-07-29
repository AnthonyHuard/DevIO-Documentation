/******************************************************************************/
//
// NOM DU FICHIER: evenement.c
//								
//   COMMENTAIRES:				
//
//   Fichier des fonctions de traitements des evenementspour les clients.
// Lors des mises à jour d'entité (status E/S, Variables fichiesr, historiques...)
// les fonctions erveurs (DBSet.c) ou les protocoles générent des évenement sous
// forme de messages _DEVIO_EVENT.
//	
//
//   COMPILATION :	
//					
//   LIBRAIRIE   :	
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette -    E.DECKE			18/01/2002
//	Produit déposé APP
//
/******************************************************************************/
#define _DEVIO_API_

#define INCL_BASE

#include <windows.h>	       // déclarations OS2
#include "nsecure.h"

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>

#include <sys\types.h>
#include <sys\stat.h>

#include "servren.h"
#include "serv.h"

#include "DevIO.h"
#include "DevIoKit.h"

#include "DevIO_srv.h"

#include "DevioRD.h"


#define DEVIO_MAX_EVENT_ALLOC	100L // allocation par paquet de 100 événements par famille.

HANDLE hDevioSemEvent,hDevioSemEventAcces; // semaphore par client et global

extern BOOL bReadOnly;	// on ne peut que traiter les lectures..

extern DWORD	DevIOGetCurrentPID ();
extern VOID DevioPrintMemoryUsage(PCHAR pHead);

extern USHORT DevioRedundancyRouteEvent (PSZ pszSource, USHORT usRid, PVOID pRequest, USHORT usPriority);
extern BOOL DevioRedundancyCheckStopRequest (UCHAR aucName[], PS_DEVIO_RD_ID psDevioRedundancyID);
extern USHORT DevIOServerEventUnsolicitedHistoricalsRecordsIdentify(UCHAR aucName[], PDEVIO_SRV_HISTORICAL_RECORD psReqHistoricalsRecords);
extern VOID DevIOEnqueueHistoricalRecord(UCHAR aucName[], PDEVIO_SRV_HISTORICAL_RECORD psReqHistoRecord, ULONG ulTaille);
extern PDEVIO_SRV_HISTORICAL_RECORD DevIOBuildRequestHistoricalRecordsRD(UCHAR aucName[], PDEVIO_SRV_HISTORICAL_RECORD pReqHisto);
extern VOID DevIOEnqueueHistoricalRecordsRD(PDEVIO_SRV_HISTORICAL_RECORD pReqHR, ULONG ulTaille);

extern USHORT DevIOWriteCnxErrorToArchives( PSZ pszSource, PDEVIO_SRV_STATUS psSrvStatus );
extern USHORT DevIOSetCnxToArchives2( PDEVIO_SRV_CNX psCnx, USHORT usRid, PSZ pszSource );
extern USHORT DevIODisConnectChannelWithoutEq(PDEVIO_SRV_CNX psCnx);

extern USHORT DevIOServeurEventIncomingIoCtrl( PSZ pszSource, PDEVIO_SRV_INCOMING_IOCTRL psSrvIncomingIoctrl);

extern USHORT DevIOGetTimeDelta(_PDEVIO_TIME psDevioTime1, _PDEVIO_TIME psDevioTime2, _PDEVIO_TIME psDevioTimeDelta);
extern USHORT DevIOIndexDeleteRequest(PDEVIO_SRV_HEADER psRequest, USHORT usRid, LPCSTR pchName);

extern USHORT DevIOReqSetPointers2(PCHAR pchSource, USHORT usRid, PVOID pRequest, ULONG ulRequestSize);

extern ULONG ulLastRequestReceived;

USHORT	DevIOServerEventUnsolicitedHistoricals(UCHAR aucName[],
											   PVOID psReqHistoricals)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED ;


return(usErreur);
}

USHORT	DevIOServerEventHistoricals(UCHAR aucName[],
											   PVOID psReqHistoricals)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED ;


return(usErreur);
}


USHORT	DevIOServerEventSuspend(UCHAR aucName[],PVOID psReq)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED ;


return(usErreur);
}

USHORT	DevIOServerEventResume(UCHAR aucName[],PVOID psReq)
{					
USHORT usErreur = DEVIO_NOT_SUPPORTED ;



return(usErreur);
}


//													  (alloc DEVIO_EVENT_BUFFER)		
// sDevIOClientList.sInformations[X].psEventBuffer[0]------->usMaxNumberEvent
//													         usNumberEvent	(alloc   DEVIO_EVENT)
//	(pointeur sur des listes d'événements			         pEventList[0]---------->	

//													         pEventList[N]	








// sDevIOClientList.sInformations[X].psEventBuffer[255]


_PDEVIO_EVENT * DevioGetpEvenement(USHORT usFamilly)
{
BOOL	bFind = FALSE ;
_PDEVIO_EVENT  *ppEvenement ; // pointeur sur l'adresse de l'événement recu
PDEVIO_EVENT_BUFFER psEventBuffer ;

	// pointer sur le buffer d'vénement du client courant
	psEventBuffer = sDevIOClientList.sInformations[sDevIOClient.hHandle].psEventBuffer[usFamilly];

	ppEvenement = NULL;

	if(psEventBuffer == NULL)
	{
		// pas d'événements en attente pour cette famille
		// on alloue une table de DEVIO_MAX_EVENT_ALLOC événements pour cette famille.
		psEventBuffer =
				MemAlloc(sizeof(DEVIO_EVENT_BUFFER) +
								(DEVIO_MAX_EVENT_ALLOC * sizeof(_PDEVIO_EVENT) ));
		
		if(psEventBuffer == NULL)
		{
			// indiquer une erreur système SERVEUR.
			// essayer dans l'observateur d'événements de NT...
//			DevIOLogMsg("DevioGetpEvenement","Alloc event queue %u size %u ERROR",
//									usFamilly,
//									psEventBuffer->usMaxNumberEvent);
		}
		else
		{
//			DevIOLogMsg("DevioGetpEvenement","Alloc event queue %u  size %u",
//									usFamilly,
//									psEventBuffer->usMaxNumberEvent);

			// indiquer qu'on dispose de DEVIO_MAX_EVENT_ALLOC pointeurs d'événements
			psEventBuffer->usMaxNumberEvent =	DEVIO_MAX_EVENT_ALLOC ;
			// pas d'événements alloués dans la file
			psEventBuffer->usNumberEvent =	0 ;
			// Ok on pourra traiter l'événement
			bFind = TRUE ;
		}

	}
	else if(psEventBuffer->usNumberEvent == psEventBuffer->usMaxNumberEvent)
	{
		// il faut réallouer un packet de DEVIO_MAX_EVENT_ALLOC
		psEventBuffer =
				MemRealloc(psEventBuffer,sizeof(DEVIO_EVENT_BUFFER) +
							(DEVIO_MAX_EVENT_ALLOC * sizeof(_PDEVIO_EVENT) )+
						((INT)(psEventBuffer->usNumberEvent)
													* sizeof(_PDEVIO_EVENT) ));

		if(psEventBuffer)
		{
			// indiquer qu'on dispose de DEVIO_MAX_EVENT_ALLOC nouveaux pointeurs d'événements
			psEventBuffer->usMaxNumberEvent +=
							DEVIO_MAX_EVENT_ALLOC ;

//			DevIOLogMsg("DevioGetpEvenement","Realloc event queue %u  size %u",
//									usFamilly,
//									psEventBuffer->usMaxNumberEvent);

			// Ok on pourra traiter l'événement
			bFind = TRUE ;
		}
		else
		{
			// indiquer une erreur système SERVEUR.
			// essayer dans l'observateur d'événements de NT...
//			DevIOLogMsg("DevioGetpEvenement","Relloc event queue %u size %u ERROR",
//									usFamilly,
//									psEventBuffer->usMaxNumberEvent);

		}
	}
	else
	{
		// la liste existe pour ce client et cette famille
		// Ok on pourra traiter l'événement
		bFind = TRUE ;
	}

	if(bFind)
	{
		// il y a de la place dans la liste des pointeurs d'événements de la famille.
		
		ppEvenement = &(psEventBuffer->pEventList[psEventBuffer->usNumberEvent]);
		// on a donne un pointeur pour un nouvel événement
		psEventBuffer->usNumberEvent += 1 ;
	}

	sDevIOClientList.sInformations[sDevIOClient.hHandle].psEventBuffer[usFamilly] = psEventBuffer;

//	DevIOLogMsg("DevioGetpEvenement","event queue %u Max %u = %u",
//									usFamilly,
//									psEventBuffer->usMaxNumberEvent,
//									psEventBuffer->usNumberEvent);

return(ppEvenement);
}



DWORD WINAPI DevIOThreadFctEventClient(LPVOID unused)
{
CHAR   pszSource[LENMNEMO+1];
USHORT usRid,usPriorite ;
ULONG  ulTaille,ulId;
USHORT usErreur ;
PVOID  pReqData ;
_PDEVIO_EVENT  pReqEvent ;
_PDEVIO_EVENT  *ppEvenement ; // pointeur sur l'adresse de l'événement recu
USHORT usCmpDepile ;

	// les clients reçoivent les requêtes de type SYNCHRONE et les événements

	// tant que la fonction devIoStop n'a pas été appelée par le client
	while(!sDevIOClient.bStop)
	{
		// se placer en attente blocantes des requêtes evenements générées par les fonctions
		// serveur suite à la mises à jour de données (cf DBSet).
		// ou des événements non sollicités issus des protocoles ou liaison
//		DevIOLogMsg("DevIOThreadFctEventClient","Wait event...");
		
		usErreur = 
			MbxPeekInfoL(sDevIOClientList.sInformations[sDevIOClient.hHandle].achEvent,
							pszSource,&usRid,&ulTaille,&usPriorite,&ulId,
							MBX_WAIT);

		if(!usErreur && !sDevIOClient.bStop)
		{
			// se placer en attente de l'autorisation d'accès
			usErreur = DosSemRequest(hDevioSemEventAcces,SEM_INDEFINITE_WAIT);

			if(!usErreur && !sDevIOClient.bStop)
			{
				usCmpDepile = 0 ; //  on dépile par paquet pour la gestion de flux..

				do{

					// on alloue la requête : elle sera libérer par la fonction de lecture des
					// événement par le client..DevIOGetEvent

					pReqData = MemAlloc(ulTaille);

					if(pReqData)
					{
						// Prendre la requête
						usErreur = MbxGetIdL(
							sDevIOClientList.sInformations[sDevIOClient.hHandle].achEvent,
											pszSource,&usRid,pReqData,&ulTaille,&usPriorite,ulId);
							
						if(!usErreur)
						{

						// la liste des pointeurs sur les listes d'événements par famille
						// est dans la stucture de description du Client courant
						//
						// Liste des événements de la famille 0 du client C
						// sDevIOClientList.sInformations[C].psEventBuffer[0]---> Nb = X
						//														  PDEVIO_EVENT[0]--->DEVIO_EVENT
						//														  PDEVIO_EVENT[1]--->DEVIO_EVENT	
						//														  ........				
						//														  PDEVIO_EVENT[X]--->DEVIO_EVENT
						//
						//
						// Liste des événements de la famille 255 du client C
						// sDevIOClientList.sInformations[C].psEventBuffer[255]---> Nb = Y
						//															PDEVIO_EVENT[0]--->DEVIO_EVENT
						//														    PDEVIO_EVENT[1]--->DEVIO_EVENT	
						//														    ........				
						//														    PDEVIO_EVENT[Y]--->DEVIO_EVENT
						//

						switch(usRid)
							{	
							case DEVIO_RID_EVENT_DATA :
								// détection de changement de  valeur ou états suite à demande application
								// (BOITES CLIENTS ) 
								// ou reception de données non sollicitée (boite SERVEUR) ci dessous
								
								// signaler la présence d'événement dans la famille concernée..
								// pourrait-on dire qu'il s'agisse d'un heureux événement pour cette 
								// famille ??...
								// le client doit être informer : le test sur les famillles activées
								// a été fait avant émission de la requête par la fonction
								// DevIOEventAndClients dans DBSet.c
								pReqEvent = pReqData ;	
								// type d'événement
								pReqEvent->usEventType = DEVIO_EVENT_DATA;

								switch(pReqEvent->sId.usObjectType)
								{
									case DEVIO_DATA_ARRAY :
									case DEVIO_DATA_STRING :
									case DEVIO_DATA_STRUCTURE :
									case DEVIO_DATA_COUNTER :
									case DEVIO_DATA_CHRONOMETER :
//										DevIOLogMsg("DevIOThreadFctEventClient","Event Array...");
										// les données sont derrière la structure
										pReqEvent->uValue.sData.sBuffer.pvData =pReqEvent+1;
										break;
									default:
//										DevIOLogMsg("DevIOThreadFctEventClient","Event data...");
										break;
								}
							
								// obtenir un pointeur pour pointer sur l'événement associé
								// à la famille
								ppEvenement = 
									DevioGetpEvenement(pReqEvent->usEvenFamilly);

								// on mémorie l'événement dans la file associé à la famille.
								*ppEvenement = pReqData ;

								break ;

							case DEVIO_RID_EVENT_FILE :
//								DevIOLogMsg("DevIOThreadFctEventClient","Event file...");
								// changement d'état ou de caractéristiques d'un fichier.
								// détection de changement de  caractéristiques
								// ou états suite à demande application
								// (BOITES CLIENTS ) 
								// ou reception de données non sollicitée (boite SERVEUR) ci dessous
								
								// signaler la présence d'événement dans la famille concernée..
								// pourrait-on dire qu'il s'agisse d'un heureux événement pour cette 
								// famille ??...
								// le client doit être informer : le test sur les famillles activées
								// a été fait avant émission de la requête par la fonction
								// dans DBSet.c
								pReqEvent = pReqData ;		
								// type d'événement
								pReqEvent->usEventType = DEVIO_EVENT_FILE;

								// obtenir un pointeur pour pointer sur l'événement associé
								// à la famille
								ppEvenement = 
									DevioGetpEvenement(pReqEvent->usEvenFamilly);

								// on mémorie l'événement dans la file associé à la famille.
								*ppEvenement = pReqData ;

								break;

							case DEVIO_RID_EVENT_HISTORICAL :
//								DevIOLogMsg("DevIOThreadFctEventClient","Event Histo...");
								// changement d'état ou de caractéristiques d'un fichier.
								// détection de changement de  caractéristiques
								// ou états suite à demande application
								// (BOITES CLIENTS ) 
								// ou reception de données non sollicitée (boite SERVEUR) ci dessous
								
								// signaler la présence d'événement dans la famille concernée..
								// pourrait-on dire qu'il s'agisse d'un heureux événement pour cette 
								// famille ??...
								// le client doit être informer : le test sur les famillles activées
								// a été fait avant émission de la requête par la fonction
								// dans DBSet.c
								pReqEvent = pReqData ;		
								// type d'événement
								pReqEvent->usEventType = DEVIO_EVENT_HISTORICAL;

								// obtenir un pointeur pour pointer sur l'événement associé
								// à la famille
								ppEvenement = 
									DevioGetpEvenement(pReqEvent->usEvenFamilly);

								// on mémorie l'événement dans la file associé à la famille.
								*ppEvenement = pReqData ;

								break;

							case DEVIO_RID_EVENT_IOCTRL :
//								DevIOLogMsg("DevIOThreadFctEventClient","Event Ioctrl...");
								// Retour d'un IO CONTROLsuite à demande application
								// (BOITES CLIENTS ) 
								// ou reception de données non sollicitée (boite SERVEUR) ci dessous
								// pourrait-on dire qu'il s'agisse d'un heureux événement pour cette 
								// famille ??...
								// le client doit être informer : le test sur les famillles activées
								// a été fait avant émission de la requête par la fonction
								// dans DBSet.c
								pReqEvent = pReqData ;		
								// type d'événement
								pReqEvent->usEventType = DEVIO_EVENT_IOCTRL;

								// obtenir un pointeur pour pointer sur l'événement associé
								// à la famille
								ppEvenement = 
									DevioGetpEvenement(pReqEvent->usEvenFamilly);

								// on mémorie l'événement dans la file associé à la famille.
								*ppEvenement = pReqData ;

								// il faut rétablir les pointeurs sur données d'entrée et de sortie de l'IOCTRL
								pReqEvent->uValue.sIoCtrl.pvInput = pReqEvent+1;
								pReqEvent->uValue.sIoCtrl.pvOutput = 
										((PCHAR)(pReqEvent+1))+pReqEvent->uValue.sIoCtrl.usInputLength;

								break;


							default :
								// requêtes non attendues : on signle l'erreur par un événement serveur.
//								DevIOLogMsg("DevIOThreadFctEventClient","Event ????...");
								MemFree(pReqData);
								break ;
							}
						}
						else
						{
							MemFree(pReqData);
						}
					}
					else
					{
						// No-op
						pReqData = NULL;
					}

					/* EF F.D 27.08.2004 */
					// On traite jusqu'à 50 evt au max
					if(usCmpDepile < 50)
					{
						usErreur = 
							MbxPeekInfoL(sDevIOClientList.sInformations[sDevIOClient.hHandle].achEvent,
										pszSource,&usRid,&ulTaille,&usPriorite,&ulId,
										MBX_NO_WAIT);
					}
					usCmpDepile++;

				}while( (!usErreur) && (usCmpDepile <= 50) ); /* EF F.D 27.08.2004 */

		
			// on revalide
			usErreur = DosSemClear(hDevioSemEventAcces);			
			}

		// on claque le client ??? avec un mutex ???
		SetEvent(hDevioSemEvent);
		}
	}

	// un thread en moins..
	sDevIOClient.usNumberOfThreads -= 1 ;
//	DevIOLogMsg("DevIOThreadFctEventClient","Stop...");

	return 0;
}

// réception des données non sollicitées protocoles et liaisons.

CHAR achRid[128];

PSZ DevIORid2Text(USHORT usRid)
{
	sprintf(achRid,"Rid?=%u",usRid);

	switch(usRid)
	{
	case DEVIO_RID_INIT_INTERFACE_EQUIPMENT :
		strcpy(achRid,"DEVIO_RID_INIT_INTERFACE_EQUIPMENT");
		break;
	case DEVIO_RID_INIT_INTERFACE_CHANNEL:
		strcpy(achRid,"DEVIO_RID_INIT_INTERFACE_CHANNEL");
		break;
	case 	DEVIO_RID_CONNECTION:				// CONNECTION PHYSIQUE (interface canal) d'équipement ou de canal 
		strcpy(achRid,"DEVIO_RID_CONNECTION");
		break;
	case 	DEVIO_RID_DISCONNECTION:	// DECONNECTION PHYSIQUE (interface canal) d'équipement ou de canal 
		strcpy(achRid,"DEVIO_RID_DISCONNECTION");
		break;
	case 	DEVIO_RID_EQUIPMENT:			// commande d'initialisation logique d'une liste d'équipements
		strcpy(achRid,"DEVIO_RID_EQUIPMENT");
		break;
	case 	DEVIO_RID_READ:						// commande de lecture (bloc ou non)
		strcpy(achRid,"DEVIO_RID_READ");
		break;
	case 	DEVIO_RID_WRITE:					// commande d'écriture (bloc ou non)
		strcpy(achRid,"DEVIO_RID_WRITE");
		break;
	case 	DEVIO_RID_READ_DAYTIME:			// commande de lecture horodatatge
		strcpy(achRid,"DEVIO_RID_READ_DAYTIME");
		break;
	case 	DEVIO_RID_WRITE_DAYTIME:			// commande d'écriture horodatatge
		strcpy(achRid,"DEVIO_RID_WRITE_DAYTIME");
		break;
	case 	DEVIO_RID_FILE:						// transfert fichier
		strcpy(achRid,"DEVIO_RID_FILE");
		break;
	case 	DEVIO_RID_HISTORICAL:				// transfert d'historique
		strcpy(achRid,"DEVIO_RID_HISTORICAL");
		break;
	case 	DEVIO_RID_UNSOLLICITED_CONNECTION:	// CONNECTION d'équipement ou de canal spontanée 
		strcpy(achRid,"DEVIO_RID_UNSOLLICITED_CONNECTION");
		break;
	case 	DEVIO_RID_UNSOLLICITED_DISCONNECTION:// déCONNECTION d'équipement ou de canal spontanée 
		strcpy(achRid,"DEVIO_RID_UNSOLLICITED_DISCONNECTION");
		break;
	case 	DEVIO_RID_UNSOLLICITED_READ:		// commande de réception de données spontanées 
		strcpy(achRid,"DEVIO_RID_UNSOLLICITED_READ");
		break;
	case 	DEVIO_RID_UNSOLLICITED_FILE:		// commande de réception de fichiers spontanés 
		strcpy(achRid,"DEVIO_RID_UNSOLLICITED_FILE");
		break;
	case 	DEVIO_RID_UNSOLLICITED_HISTORICAL:	// commande de réception d'historiques spontanés 
		strcpy(achRid,"DEVIO_RID_UNSOLLICITED_HISTORICAL");
		break;
	case	DEVIO_RID_UNSOLLICITED_DAYTIME:	    // commande de réception de lecture horloge spontanées 
		strcpy(achRid,"DEVIO_RID_UNSOLLICITED_DAYTIME");
		break;
	case 	DEVIO_RID_UNSOLLICITED_IOCTRL:		// commande de réception de données de type IOCONTROL
		strcpy(achRid,"DEVIO_RID_UNSOLLICITED_IOCTRL");
		break;
	case 	DEVIO_RID_SUSPEND:					// arrêt temporaire de l'interface liaison ou protocole
		strcpy(achRid,"DEVIO_RID_SUSPEND");
		break;
	case 	DEVIO_RID_RESUME:					// Réactivation de l'interface liaison ou protocole
		strcpy(achRid,"DEVIO_RID_RESUME");
		break;
	case 	DEVIO_RID_IOCTRL:					// commandes diverses spécifiques aux protocoles et
		strcpy(achRid,"DEVIO_RID_IOCTRL");
		break;
	case 	DEVIO_RID_SEND_WITH_ACK:			// émission de données avec demande d'acquittement
		strcpy(achRid,"DEVIO_RID_SEND_WITH_ACK");
		break;										// de l'émission
	case 	DEVIO_RID_SEND_WITH_NO_ACK:			// émission sans besoin d'acquittement
		strcpy(achRid,"DEVIO_RID_SEND_WITH_NO_ACK");
		break;
	case 	DEVIO_RID_EVENT_CHANNEL:			// réception de données, changement de statuts
		strcpy(achRid,"DEVIO_RID_EVENT_CHANNEL");
		break;
	case 	DEVIO_RID_EVENT_DATA:				// internal use : data change
		strcpy(achRid,"DEVIO_RID_EVENT_DATA");
		break;
	case 	DEVIO_RID_EVENT_FILE:				// internal use : file change
		strcpy(achRid,"DEVIO_RID_EVENT_FILE");
		break;
	case 	DEVIO_RID_EVENT_HISTORICAL:			// internal use : historical change
		strcpy(achRid,"DEVIO_RID_EVENT_HISTORICAL");
		break;
	case 	DEVIO_RID_EVENT_IOCTRL:				// internal use : IO Control
		strcpy(achRid,"DEVIO_RID_EVENT_IOCTRL");
		break;
	case 	DEVIO_RID_STOP:
		strcpy(achRid,"DEVIO_RID_STOP");
		break;
	case 	DEVIO_RID_STATUS:					// modification de status de communication
		strcpy(achRid,"DEVIO_RID_STATUS");
		break;
	case 	DEVIO_RID_UNSOLLICITED_WRITE:		// commande de demande de fourniture de sortie en non sollicité
		strcpy(achRid,"DEVIO_RID_UNSOLLICITED_WRITE");
		break;
	case 	DEVIO_RID_HISTORICAL_RECORD:
		strcpy(achRid,"DEVIO_RID_HISTORICAL_RECORD");
		break;
	case 	DEVIO_RID_SEND_WITH_ACK_TIME:		// émission de données avec demande d'acquittement
		strcpy(achRid,"DEVIO_RID_SEND_WITH_ACK_TIME");
		break;
	case 	DEVIO_RID_SEND_WITH_NO_ACK_TIME:	// émission sans besoin d'acquittement, avec horodatage
		strcpy(achRid,"DEVIO_RID_SEND_WITH_NO_ACK_TIME");
		break;
	case 	DEVIO_RID_EVENT_CHANNEL_TIME:		// réception de données, changement de statuts, avec horodatage
		strcpy(achRid,"DEVIO_RID_EVENT_CHANNEL_TIME");
		break;
	case 	DEVIO_RID_INCOMING_CALL_DESTINATION:		// lien entre appels entrants sur les IC et les IE contactées.
		strcpy(achRid,"DEVIO_RID_INCOMING_CALL_DESTINATION");
		break;
	case 	DEVIO_RID_DISCOVERY:				// demande/réponse d'auto découverte d'un équipement
		strcpy(achRid,"DEVIO_RID_DISCOVERY");
		break;
	case 	DEVIO_RID_DISCOVERY_RECORD:			// transfert d'enregistrement de données en cours d'auto découverte.
		strcpy(achRid,"DEVIO_RID_DISCOVERY_RECORD");
		break;
	case 	DEVIO_RID_TASK_HISTORICAL:
		strcpy(achRid,"DEVIO_RID_TASK_HISTORICAL");
		break;
	// RID pour la redondance
	case 	DEVIO_RID_RD_IDENTITY:
		strcpy(achRid,"DEVIO_RID_RD_IDENTITY");
		break;
	case 	DEVIO_RID_RD_REALTIME:
		strcpy(achRid,"DEVIO_RID_RD_REALTIME");
		break;
	case 	DEVIO_RID_RD_ENTITY:
		strcpy(achRid,"DEVIO_RID_RD_ENTITY");
		break;
	case DEVIO_RID_RD_DATABASE:
		strcpy(achRid,"DEVIO_RID_RD_DATABASE");
		break;
	case DEVIO_RID_RD_STOP:
		strcpy(achRid,"DEVIO_RID_RD_STOP");
		break;
	case 	DEVIO_RID_RD_LIFE:
		strcpy(achRid,"DEVIO_RID_RD_LIFE");
		break;
	case 	DEVIO_RID_RESTART:					// Réinitialisation d'une interface
		strcpy(achRid,"DEVIO_RID_RESTART");
		break;
	case 	DEVIO_RID_INCOMING_CONNECTION_ERROR:
		strcpy(achRid,"DEVIO_RID_INCOMING_CONNECTION_ERROR");
		break;
	case 	DEVIO_RID_INCOMING_IOCTRL:
		strcpy(achRid,"DEVIO_RID_INCOMING_IOCTRL");
		break;
	case DEVIO_RID_INCOMING_FAIL_IDENT:
		strcpy(achRid,"DEVIO_RID_INCOMING_FAIL_IDENT");
		break;
	case DEVIO_RID_EVENT_CHANNEL_INFO:
		strcpy(achRid,"DEVIO_RID_EVENT_CHANNEL_INFO");
		break;
	case DEVIO_RID_STATISTICS:
		strcpy(achRid,"DEVIO_RID_STATISTICS");
		break;
	}

return(achRid);
}

DWORD WINAPI DevIOThreadFctReceptionServeur(LPVOID unused)
{
CHAR   pszSource[LENMNEMO+1];
USHORT usRid = 0,usPriorite ;
ULONG  ulTaille,ulId;
USHORT usErreur ;
PVOID  pReqData ;
_DEVIO_PASSPORT sPassport ;
PDEVIO_SRV_HISTORICAL_RECORD psReqHistoRecord;
PDEVIO_SRV_HEADER psHeader;
DEVIO_SRV_HEADER sDummyHeader;
BOOL bChannelConnected;
INT iCallback;
BOOL bEqFound;
BOOL bIdentByCall;
ULONG ulRidNumber = 0UL;
clock_t start;
_DEVIO_TIME sTimeDelta12, sTimeDelta13;
CHAR achDeltaTime3[20], *pchDeltaTime3;

	// le serveur reçoit les requêtes de type PERIODIC, ASYNCHRONE ou NON SOLLOCITE
	pszSource[0] = 0;
	memset(&sDummyHeader, 0, sizeof sDummyHeader);

	// tant que la fonction devIoStop n'a pas été appelée par le dernier client
	while(sDevIOInitialisation.usNbClients)
	{
		DevioPrintMemoryUsage("Event - ");
		// se placer en attente blocantes des requêtes evenements générées par les fonctions
		// serveur suite à la mises à jour de données (cf DBSet).
		// ou des événements non sollicités issus des protocoles ou liaison
		usErreur = 
			MbxPeekInfoL(pszDevIONameServeur,
							pszSource,&usRid,&ulTaille,&usPriorite,&ulId,
							MBX_WAIT);
		if(!usErreur)
		{
			// on alloue la requête 
			pReqData = MemAlloc(ulTaille);

			if(pReqData)
			{
				HANDLE hHandleRequest;

				// Prendre la requête
				usErreur = MbxGetIdL(pszDevIONameServeur, pszSource, &usRid, pReqData, &ulTaille, &usPriorite, ulId);

				psHeader = (PDEVIO_SRV_HEADER)pReqData;
				if (ulTaille < sizeof sDummyHeader) // Au cas où
					psHeader = &sDummyHeader;
				hHandleRequest = psHeader->hHandleRequest;
				DevIOGetTimeDelta(&psHeader->sTimeRequest, &psHeader->sTimeResponse, &sTimeDelta13);
				DevIOGetTimeDelta(&psHeader->sTimeRequest, &psHeader->sTimeRecept, &sTimeDelta12);
				if (psHeader->sTimeResponse.ulTimeT != 0 || psHeader->sTimeResponse.usMs != 0)
				{
					_DEVIO_TIME now, sTimeDelta3;
					DevIOGetTime(&now);
					DevIOGetTimeDelta(&psHeader->sTimeResponse, &now, &sTimeDelta3);
					sprintf(achDeltaTime3, "%lu.%03u", sTimeDelta3.ulTimeT, sTimeDelta3.usMs);
					pchDeltaTime3 = achDeltaTime3;
				}
				else
					pchDeltaTime3 = "?";
				DevIOLogMsg("DevIOThreadFctReceptionServeur","Source=<%s> Rid=%s Hdl=%08lX Time1=%lu.%03u Time2=%lu.%03u Time3=%lu.%03u Delta12=%lu.%03u Delta13=%lu.%03u Delta3=%s => begin (%lu)",
							pszSource, DevIORid2Text(usRid), hHandleRequest,
							psHeader->sTimeRequest.ulTimeT, psHeader->sTimeRequest.usMs, psHeader->sTimeRecept.ulTimeT, psHeader->sTimeRecept.usMs, psHeader->sTimeResponse.ulTimeT, psHeader->sTimeResponse.usMs,
							sTimeDelta12.ulTimeT, sTimeDelta12.usMs, sTimeDelta13.ulTimeT, sTimeDelta13.usMs, pchDeltaTime3, ++ulRidNumber);
				start = clock();

				DevIOIndexDeleteRequest(psHeader, usRid, pszSource);

				usErreur = DevIoDBLockEvent();

				if(!usErreur)
				{
					
					switch(usRid)
					{	
						case DEVIO_RID_INIT_INTERFACE_EQUIPMENT :
							// retour de l'initialisation d'un équipement (cf interface équipement.c)
							DevIOServerEventEndInitialisationInterfaceEquipment(pszSource,pReqData);
							break ;

						case DEVIO_RID_STOP :
							// identifier s'il s'agit d'un interface canal ou équipement
							// récupérer tous les adress DB liées à cette données et son
							// identité (Handle, type, num...

							// on passe le nom du serveur car l'interface est derrière.

							usErreur = DevIOGetPassport(&pszSource[strlen(pszDevIONameServeur)],
															DEVIO_NO_HANDLE,&sPassport) ;

							if(usErreur != DEVIO_NOT_FOUND)
							{
								if(sPassport.sId.usObjectType == DEVIO_EQUIPMENT_INTERFACE)
								{
									// retour de l'initialisation d'un équipement (cf interface équipement.c)
									DevIOServerEventStopInterfaceEquipment(pszSource,pReqData);
								}
								else if(sPassport.sId.usObjectType == DEVIO_CHANNEL)
								{
									// retour de l'initialisation d'un équipement (cf interface équipement.c)
									DevIOServerEventStopInterfaceChannel(pszSource,pReqData);
								}
							}
							break ;

						case DEVIO_RID_INIT_INTERFACE_CHANNEL: 
							// retour del'initialisation d'un canal (cf InterfaceChannel.c)
							DevIOServerEventEndInitialisationInterfaceChannel(pszSource,pReqData);
							break ;
						case DEVIO_RID_EQUIPMENT :					
							// commande de connection / déconnexion logique, start..stop..

							usErreur = DevIOServerEventValidatePassportEquipment(pszSource,pReqData);

							if(!usErreur)
							{
								DevIOServerEventEquipment(pszSource,pReqData);
								DevIOSetCnxToArchives2( pReqData, usRid, pszSource );
							}
							break;

						case DEVIO_RID_READ:					
							// le nombre de données étant connu, initialier les pointeurs pour
							// données des ARRAY et STRUCTURE.
							DevIOReqSetPointers2(pszSource, DEVIO_RID_READ, pReqData, ulTaille);	

							usErreur = DevIOServerEventValidatePassportData(pszSource,pReqData);

							if(!usErreur)
							{
								// commande de lecture (bloc ou non) en périodic. (cf readwritedata.c)
								DevIOServerEventReadWrite( pszSource, usRid, pReqData );
							}
							break ;
						case DEVIO_RID_WRITE:	
							if(!bReadOnly)
							{
								// on ne peut que traiter les lectures..
								// le nombre de données étant connu, initialier les pointeurs pour
								// données des ARRAY et STRUCTURE.
								DevIOReqSetPointers2(pszSource, DEVIO_RID_WRITE, pReqData, ulTaille);	

								usErreur = DevIOServerEventValidatePassportData(pszSource,pReqData);

								if(!usErreur)
								{
									// commande d'écriture (bloc ou non) en périodic (cf readwritedata.c)
									DevIOServerEventReadWrite( pszSource, usRid, pReqData );
								}
							}
							break;
						case DEVIO_RID_READ_DAYTIME:			
							// commande de lecture horodatatge en périodic (cf time.c)
							usErreur = DevIOServerEventValidatePassportDayTime(pszSource,pReqData);

							if(!usErreur)
							{
								DevIOServerEventReadWriteDateTime(pszSource,pReqData);
							}
							break;
						case DEVIO_RID_WRITE_DAYTIME:			
							if(!bReadOnly)
							{
								// commande d'écriture horodatatge en périodic
								usErreur = DevIOServerEventValidatePassportDayTime(pszSource,pReqData);

								if(!usErreur)
								{
									DevIOServerEventReadWriteDateTime(pszSource,pReqData);
								}
							}
							break ;
						case DEVIO_RID_FILE:		
							// un bloc peut être associé au fichier
							// le nombre de données étant connu, initialier les pointeurs pour
							// données des ARRAY et STRUCTURE.
							DevIOReqSetPointers2(pszSource, DEVIO_RID_FILE, pReqData, ulTaille);	
							// commande de lecture fichier en périodic
							usErreur = DevIOServerEventValidatePassportFile(pszSource,pReqData);

							if(!usErreur)
							{
								DevIOServerEventReadWriteFile(pszSource,pReqData,usRid);
							}
							break ;
						case DEVIO_RID_HISTORICAL:	
						case DEVIO_RID_TASK_HISTORICAL:
							// un bloc peut être associé au fichier
							// le nombre de données étant connu, initialier les pointeurs pour
							// données des ARRAY et STRUCTURE.
							usErreur = DevIOServerEventUnsolicitedHistoricalsIdentify(pszSource,pReqData);					

							if(!usErreur)
							{
								DevIOReqSetPointers2(pszSource, DEVIO_RID_HISTORICAL, pReqData, ulTaille);	

								usErreur = DevIOServerEventValidatePassportHistorical(pszSource,pReqData);

								if(!usErreur)
								{
									// commande de lecture d'historique
									DevIOServerEventReadWriteHistorical(pszSource,usRid,pReqData);
								}
							}
							break;

						case DEVIO_RID_HISTORICAL_RECORD:
							{
								// les requêtes sont traitées en différées, dans le thread dédié
								// à l'enregistrement des historiques..
								// on envoie la requête vers ce thread..
								BOOL bUnsollicited = FALSE;
								psReqHistoRecord = (PDEVIO_SRV_HISTORICAL_RECORD)pReqData;

								if (psReqHistoRecord->sHistoricalRequest.hHandle == DEVIO_NO_HANDLE)
									bUnsollicited = TRUE;

								usErreur = DevIOServerEventUnsolicitedHistoricalsRecordsIdentify(pszSource,psReqHistoRecord);					

								if(!usErreur)
								{
									usErreur = DevIOServerEventValidatePassportHistoricalRecord(pszSource,psReqHistoRecord);

									if(!usErreur)
									{
										// si nécessaire, construction d'une requête de fin de dépilement de valeurs de données d'historiques recues spontanément
										PDEVIO_SRV_HISTORICAL_RECORD psReqHRRD = 0;

										DevIOReqSetPointers2(pszSource, DEVIO_RID_HISTORICAL_RECORD, pReqData, ulTaille);	

										if (bUnsollicited)
											psReqHRRD = DevIOBuildRequestHistoricalRecordsRD(pszSource, psReqHistoRecord);

										DevIOEnqueueHistoricalRecord(pszSource,psReqHistoRecord, ulTaille);

										// Pas de libération de requête ici
 										pReqData = 0;

										// si nécessaire, mise en file d'attente de la requete de fin de dépilement de valeurs de données d'historiques recues spontanément
										DevIOEnqueueHistoricalRecordsRD(psReqHRRD, ulTaille);
									}
								}
							}
							break;

						case DEVIO_RID_IOCTRL:		
							DevIOReqSetPointers2(pszSource, DEVIO_RID_IOCTRL, pReqData, ulTaille);	
							
							usErreur = DevIOServerEventValidatePassportIOCtrl(pszSource,pReqData);

							if(!usErreur)
							{
								DevIOServerEventIOCtrl(pszSource,pReqData);
							}
							break;						

						case DEVIO_RID_CONNECTION:
							// Les équipements peuvent être en réseau derrière un unique modem. dans ce cas
							// dès CONNECTION d'un équipement, tout les équipements de même adresse d'appel
							// se trouvent connectés (ou déconnectés). 
							// on recoit une requête DEVIO_SRV_CNX
							
							usErreur = DevIOServerEventValidatePassportCnx(pszSource,pReqData);

							if(!usErreur)
							{
								DevIOServerEventCnx( pszSource, pReqData, DEVIO_RID_CONNECTION, TRUE );
								DevIOSetCnxToArchives2( pReqData, usRid, pszSource );
							}
							break ;

						case DEVIO_RID_UNSOLLICITED_CONNECTION:
						case DEVIO_RID_INCOMING_FAIL_IDENT:
							bChannelConnected = FALSE;
							iCallback = 0;
							bEqFound = FALSE;
							bIdentByCall = FALSE;
							usErreur = DevIOServerEventUnsollicitedConnectionDisconnexion( pszSource, pReqData, &bChannelConnected, &iCallback, usRid, &bEqFound, &bIdentByCall );

							if ( !usErreur && iCallback == 0 && ( !bChannelConnected || sDevIOInitialisation.bCnxChannel ) )
							{
								DevIOServerEventCnx( pszSource, pReqData, DEVIO_RID_UNSOLLICITED_CONNECTION, bChannelConnected );
							}
							else if ( !usErreur && iCallback != 0 )
							{
								DevIOServerEventCnxCallback( pszSource, pReqData, iCallback == 1 );
							}

							//notification de la connexion meme si DEVIO_NOT_FOUND
							DevIOSetCnxToArchives2( pReqData, usRid, pszSource );

							if (usErreur && !bChannelConnected && !bEqFound && !bIdentByCall)
							{
								//on n'a pas trouvé l'equipement, on raccroche le canal
								DevIODisConnectChannelWithoutEq(pReqData);								
							}
							break ;

						case DEVIO_RID_DISCONNECTION :
							// Les équipements peuvent être en réseau derrière un unique modem. dans ce cas
							// dès CONNECTION d'un équipement, tout les équipements de même adresse d'appel
							// se trouvent connectés (ou déconnectés). 
							usErreur = DevIOServerEventValidatePassportCnx(pszSource,pReqData);

							if(!usErreur)
							{
								DevIOServerEventDcnx(pszSource,pReqData,DEVIO_RID_DISCONNECTION);
								DevIOSetCnxToArchives2( pReqData, usRid, pszSource );
							}
							break ;

						case DEVIO_RID_UNSOLLICITED_DISCONNECTION :
							bChannelConnected = FALSE;
							iCallback = 0;
							bEqFound = FALSE;
							bIdentByCall = FALSE;
							usErreur = DevIOServerEventUnsollicitedConnectionDisconnexion( pszSource, pReqData, &bChannelConnected, &iCallback, usRid, &bEqFound, &bIdentByCall );

							if ( !usErreur && ( !bChannelConnected || sDevIOInitialisation.bCnxChannel ) )
							{
								DevIOServerEventDcnx( pszSource, pReqData, DEVIO_RID_UNSOLLICITED_DISCONNECTION );
							}
							//notification de la deconnexion meme si DEVIO_NOT_FOUND
							DevIOSetCnxToArchives2( pReqData, usRid, pszSource );
							break ;
							
						case DEVIO_RID_UNSOLLICITED_READ:	
							// le nombre de données étant connu, initialier les pointeurs pour
							// données des ARRAY et STRUCTURE.
							DevIOReqSetPointers2(pszSource, DEVIO_RID_UNSOLLICITED_READ, pReqData, ulTaille);	
							
							// commande de réception de données spontanées : 
							// elles sont connues par adresses :le message à été créer par l'interface
							// on identifie les données
							usErreur = DevIOServerEventUnsollicitedDataIdentify(pszSource,pReqData);

							if(!usErreur)
							{
								// on les met à jour comme des données sollicitées après identification.
								DevIOServerEventReadWrite( pszSource, usRid, pReqData );
							}
							break ;
						case DEVIO_RID_UNSOLLICITED_WRITE:	
							if(!bReadOnly)
							{
								// commande de demande d'émission de données spontanées : 
								// elles sont connues par adresses :le message à été créer par l'interface
								// on identifie les données qui peuvent être un bloc, ou une donnée unitaire
								// et on transmet le bloc ou la donnée...

								// on les met à jour comme des données sollicitées après identification.
								DevIOServerUnsollicitedWrite(pszSource,pReqData);
							}
							break ;
						case DEVIO_RID_UNSOLLICITED_FILE:		
							// un bloc peut être associé au fichier
							// le nombre de données étant connu, initialier les pointeurs pour
							// données des ARRAY et STRUCTURE.
							DevIOReqSetPointers2(pszSource, DEVIO_RID_UNSOLLICITED_FILE, pReqData, ulTaille);	

							// commande de réception de fichiers spontanés 
							// elles sont connues par adresses :le message à été créer par l'interface
							usErreur = DevIOServerEventUnsollicitedFileIdentify(pszSource,pReqData);			
							if(!usErreur)
							{
								// on les met à jour comme des données sollicitées après identification.					
								DevIOServerEventReadWriteFile(pszSource,pReqData,usRid);
							}
							break;	
						case DEVIO_RID_UNSOLLICITED_DAYTIME:		
							// commande de réception de fichiers spontanés 
							// elles sont connues par adresses :le message à été créer par l'interface
							usErreur = DevIOServerEventUnsollicitedDayTimeIdentify(pszSource,pReqData);			

							if(usErreur)
							{
								// on les met à jour comme des données sollicitées après identification.					
								DevIOServerEventReadWriteDateTime(pszSource,pReqData);
							}
							break ;
						case DEVIO_RID_UNSOLLICITED_HISTORICAL:	
							// commande de réception d'historiques spontanés 
							// elles sont connues par adresses :le message à été créer par l'interface
							usErreur = DevIOServerEventUnsolicitedHistoricalsIdentify(pszSource,pReqData);					

							if(!usErreur)
							{
								// on les met à jour comme des données sollicitées après identification.					
								DevIOServerEventHistoricals(pszSource,pReqData);
							}
							break ;

						case DEVIO_RID_STATUS:					
							DevIOServerEventStatus(pszSource,pReqData);
							DevIOSetCnxToArchives2( pReqData, usRid, pszSource );
							break;
						
						case DEVIO_RID_SUSPEND:					
							// arrêt temporaire de l'interface liaison ou protocole
							DevIOServerEventSuspend(pszSource,pReqData);					
							break ;
						case DEVIO_RID_RESUME:					
							// Réactivation de l'interface liaison ou protocole
							// en état initial automate..				
							DevIOServerEventResume(pszSource,pReqData);					
							break ;
						case DEVIO_RID_INCOMING_CALL_DESTINATION:		
							// ne rien faire
							break;

						case DEVIO_RID_DISCOVERY :
							usErreur = DevIOServerEventValidatePassportDiscovery(pszSource,pReqData);

							if(!usErreur)
							{
								// réponse à la demande d'autodécouverte.
								DevIOServerEventDiscovery(pszSource,pReqData);					
							}
							break;

						case DEVIO_RID_DISCOVERY_RECORD:
							// transfert de données en cours d'auto découverte.
							DevIOServerEventDiscoveryRecord(pszSource,pReqData);					
							break;

						case DEVIO_RID_RD_STOP:
							// reception d'un ordre d'arret issu du module de redondance
							// verif si c'est bien la base chargee qui doit s'arreter
							if (DevioRedundancyCheckStopRequest (pszSource, pReqData))
							{
								// arret du serveur DevIO
								// report dans le thread appelant le STOP
								//exit (0);
							}
							break;

						case DEVIO_RID_INCOMING_CONNECTION_ERROR:
							DevIOWriteCnxErrorToArchives( pszSource, pReqData );
							break;
						case DEVIO_RID_INCOMING_IOCTRL:
							DevIOServeurEventIncomingIoCtrl( pszSource, pReqData );
							break;

						case DEVIO_RID_EVENT:
							DevIOReqSetPointers2(pszSource, DEVIO_RID_EVENT, pReqData, ulTaille);
							DevIOServerEventEvent(pszSource, pReqData);
							break;

						default :
							// requêtes non attendues : 
							// on signle l'erreur par un événement system ??
							break ;
					}

					// redondance
					if (!usErreur)
					{
						DevioRedundancyRouteEvent (pszSource, usRid, pReqData, usPriorite);
					}

					// libération de la requête
					if ( pReqData )
						MemFree( pReqData );

					DevIoDBUnLockEvent();
				}

				DevIOLogMsg("DevIOThreadFctReceptionServeur","Source=<%s> Rid=%s Hdl=%08lX => end (%lu in %ld ms)", pszSource, DevIORid2Text(usRid), hHandleRequest, ulRidNumber, (long)(1000L * (clock() - start) / CLOCKS_PER_SEC));
			} // erreur pointeur requête ...
			else
			{
				// un événement SYSTEM ?
			}
		}
		
		// effectuer les routages d'informations, si nécessaire
		DevIOSendOutputLink();
	}

	// un thread en moins..
	sDevIOClient.usNumberOfThreads -= 1 ;

	return 0;
}

DEVIO_API USHORT DevIOWaitEvent(PUSHORT pusNbFamilly, PUSHORT *pausFamilly)
{
USHORT usErreur = DEVIO_NO_DATA ;
USHORT usCmp;

	if((pusNbFamilly != NULL) && (!sDevIOClient.bStop) )
	{
		// pas de famille pas défaut.
		*pusNbFamilly = 0  ;

		// se placer en attente de sémaphore, débloquer sur alimentation en événements
		// par le thread DevIOThreadFctEventClient

		// tant qu'il n'y a pas d'événements.
		do{
//			DevIOLogMsg("DevIOWaitEvent","Wait event...");
			// se placer en attente d'événements
			DWORD res = WaitForSingleObject(hDevioSemEvent,INFINITE);
			usErreur = (res == WAIT_OBJECT_0 ? DEVIO_OK : DEVIO_NO_OK);

			// on vérifie si DEVIO n'est pas en cours d'arrêt (DevIOStop() )
			if(!sDevIOClient.bStop)
			{
				if(!usErreur)
				{
					// le sémaphore a été libéré par un événement 
					// se placer en attente du sémaphore
					usErreur = DosSemRequest(hDevioSemEventAcces,SEM_INDEFINITE_WAIT);

					if(!usErreur && !sDevIOClient.bStop)
					{
						// regarder toutes les familles pour lesquelles il y a des événéments
						for(usCmp =  0 ; usCmp <  DEVIO_MAX_EVEN_FAMILY ; usCmp++)
						{
							// y a t-il une liste d'évnements pour cette famillle
							if(sDevIOClientList.sInformations[sDevIOClient.hHandle].psEventBuffer[usCmp])
							{
//								DevIOLogMsg("DevIOWaitEvent","Familly %u...",usCmp);
								// ok indique cette famille
								sDevIOClientList.sInformations[sDevIOClient.hHandle].ausFamilly[*pusNbFamilly] 
												= usCmp ;
								// une famille de plus avec des événements
								*pusNbFamilly += 1 ;
							}
						}

						if(*pusNbFamilly)
						{
							// il y a des familles avec des heureux événements :
							//on pointe sur le tableau des numéros de familles..
							if(pausFamilly)
							{
								*pausFamilly = sDevIOClientList.sInformations[sDevIOClient.hHandle].ausFamilly ;
								usErreur = DEVIO_OK;				
							}
							else
							{
								usErreur = DEVIO_BAD_PARAMETERS;				
							}
						}

					// on revalide
					DosSemClear(hDevioSemEventAcces);	
					}
				}
			}
			else
			{
				usErreur = DEVIO_WAIT_INIT;
			}

		}while((*pusNbFamilly == 0) && !sDevIOClient.bStop );
	}
	else
	{
		usErreur = DEVIO_BAD_PARAMETERS ;
	}

	if(sDevIOClient.bStop)
		usErreur = DEVIO_WAIT_INIT;
	
//	DevIOLogMsg("DevIOWaitEvent","Stop...");

return(usErreur);
}

DEVIO_API USHORT DevIOGetEvent(USHORT usFamilly,PUSHORT pusNumberOfEvent,
												_PDEVIO_EVENT *ppsEventList[],
												PVOID         *ppsEventBuffer)
{
USHORT usErreur = DEVIO_BAD_PARAMETERS ;
PDEVIO_EVENT_BUFFER psEventBuffer ;

	// prendre le sémpahore d'accès
	//@@
	// se placer en attente de l'autorisation d'accès
	usErreur = DosSemRequest(hDevioSemEventAcces,SEM_INDEFINITE_WAIT);
	
	if(!usErreur && (!sDevIOClient.bStop))
	{
		//ED le 25032006 : PB pointeur NULL... ici

		*ppsEventBuffer = psEventBuffer = sDevIOClientList.sInformations[sDevIOClient.hHandle].psEventBuffer[usFamilly] ;

		if(psEventBuffer)
		{
			// si les paramètres sont OK
			if(pusNumberOfEvent)
			{
				*pusNumberOfEvent =	psEventBuffer->usNumberEvent;

				// le nombre d'événements de la famille
//				DevIOLogMsg("DevIOGetEvent","Get Familly %u = %u...",usFamilly,*pusNumberOfEvent);

				// attention on donne les événements à l'applications et on libère la file pour
				// le serveur interne pour cohérence d'une image à un instant T
				*ppsEventList = psEventBuffer->pEventList ; 
			
				// il n'y a plus d'éléments en attente pour le serveur pour cette famille.
				psEventBuffer->usNumberEvent    = 0 ;
				psEventBuffer->usMaxNumberEvent = 0 ;

				// la file sera libére par le DevIOFreeEvent ;
				sDevIOClientList.sInformations[sDevIOClient.hHandle].psEventBuffer[usFamilly] = NULL ;
				usErreur = DEVIO_OK ;
			}

			// !! le sémaphore d'accès est rendu lors du FREE!! attention la mise en pile des 
			// événements par le serveur est bloquée durant ce temps.
		}
		else
		{
//			DevIOLogMsg("DevIOGetEvent","psEventBuffer NULL !! ");
		}
	}
	else
	{
		usErreur = DEVIO_SYSTEM_ERROR ;
	}

	if(sDevIOClient.bStop)
	{
//		DevIOLogMsg("DevIOGetEvent","DEVIO_WAIT_INIT !! ");
		usErreur = DEVIO_WAIT_INIT;
	}

return(usErreur);
}

DEVIO_API USHORT DevIOFreeEvent(USHORT usNumberOfEvent,_PDEVIO_EVENT psEventList[], 
								PVOID psEventBuffer)
{ 
USHORT usErreur = DEVIO_OK ;
USHORT usCmp;
	
	if(psEventBuffer)
	{
//		DevIOLogMsg("DevIOFreeEvent","Free %u event %p",usNumberOfEvent,psEventBuffer);

		// libération de la rêquête alloué par le thread de réception des événements
		//  (cf ci dessus).DevIOThreadFctEventClient
		for(usCmp = 0 ; usCmp  < usNumberOfEvent ; usCmp++)
		{
			// on libère les données messages et tableaux ????
			// on libère les événements empilés
			MemFree(psEventList[usCmp]);
		}

		// on libère la file de pointeur d'événements
		MemFree(psEventBuffer);

		// rendre le sémpahore d'accès, pris lors du GET..
		//@@
	}
	else
	{
//		DevIOLogMsg("DevIOFreeEvent","psEventBuffer NULL %u events !! ",usNumberOfEvent);
	}

	DosSemClear(hDevioSemEventAcces);

return(usErreur);
}

DEVIO_API VOID DevIOStartEvent(USHORT usFamillyNumber)
{
CHAR   pszSemEvent[MAX_PATH];
USHORT usErreur ;

	if(!hDevioSemEvent)
	{
		sprintf(pszSemEvent,"%s%02u%x",DEVIO_HSEM_EVENT,sDevIOClient.hHandle,
								(_DEVIO_CLIENT_HANDLE)DevIOGetCurrentPID());
		// il faut créer le sémaphore de contrôle des événement pour ce client.
		hDevioSemEvent = CreateEvent(0,0,0,pszSemEvent); 
	
		if(hDevioSemEvent)
		{
			sprintf(pszSemEvent,"%s%x",DEVIO_HSEM_EVENT,(_DEVIO_CLIENT_HANDLE)DevIOGetCurrentPID());
			// il faut créer le sémaphore de contrôle des événement pour ce client.
			usErreur = DosCreateSem(CSEM_PUBLIC,&hDevioSemEventAcces,pszSemEvent); 

			if(!usErreur)
			{
				// libérer le sémâphore global 
				DosSemClear(hDevioSemEventAcces);
			}
			else
			{
				usErreur = DEVIO_SYSTEM_ERROR ;
			}
		}
		else
		{
			usErreur = DEVIO_SYSTEM_ERROR ;
		}
	}
	else
	{
		usErreur = DEVIO_OK ;
	}

	//valider la prise ne compte des événement pour le thread réception Event du serveur
	if((usFamillyNumber != DEVIO_NO_EVENT) && (!usErreur))
	{
//		DevIOLogMsg("DevIOStartEvent","%u",usFamillyNumber);
		// sauf pour JAMAIS
		sDevIOClientList.sInformations[sDevIOClient.hHandle].abEventFamilly[usFamillyNumber] = TRUE ;
	}
}

DEVIO_API VOID DevIOStopEvent(USHORT usFamillyNumber)
{
//	DevIOLogMsg("DevIOStopEvent","");
	//inhiber la prise ne compte des événement pour le thread réception Event du serveur
	sDevIOClientList.sInformations[sDevIOClient.hHandle].abEventFamilly[usFamillyNumber] = FALSE ;
}


VOID DevIOEventEnd(VOID )
{
//	DevIOLogMsg("DevIOEventEnd","");
	// on claque le client car DEVIO s'arrêt => sortie du WAIT EVENT
	SetEvent(hDevioSemEvent);
}
