/******************************************************************************/
//
// NOM DU FICHIER: InterfaceCanal.C			
//								
//   COMMENTAIRES:				
//
//   Fichier des fonctions utiles à la création des interfaces canaux
//	//
//   COMPILATION :	
//					
//   LIBRAIRIE   :	
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette -    E.DECKE		04/02/2003
//
//	Produit déposé APP
//
/******************************************************************************/
#define _DEVIO_KIT_

#define INCL_BASE

#include <windows.h>	       // déclarations 
#include "nsecure.h"

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>

#include <sys\types.h>
#include <sys\stat.h>

#include "DevIO.h"
#include "DevIoKit.h"

//#include "DevIO_srv.h"

#include "DevIOKitInternal.h"
	

// Fonction d'émission sur un canal lié à une interface canal. Fonction appelée
// par les interface équipements

DEVIO_KIT USHORT DevIOLnkDisconnect(PSZ pszChannelInterface,
							  PSZ pszEquipmentCallAddress,
							  LONG lHandle)
{
USHORT usErreur ;
PDEVIO_SRV_CNX psReqCnx;

	// ouverture de l'interface gérant le canal;
	usErreur = DevIOOpen(pszChannelInterface,NULL);

	if(!usErreur)
	{
		psReqCnx = (PDEVIO_SRV_CNX)DevIOMemAlloc(sizeof(DEVIO_SRV_CNX));

		if(psReqCnx)
		{
			memset(psReqCnx, 0, sizeof(DEVIO_SRV_CNX));

			strcpy(psReqCnx->aucEquipmentCallAddress, pszEquipmentCallAddress);
			psReqCnx->ulContext = (ULONG)lHandle;

			// demande d'émission sur le canal, géré parl'interface PRIORITE HAUTE en générale
			usErreur = DevIOReqSend(pszChannelInterface,
									DEVIO_RID_DISCONNECTION,
									psReqCnx,(USHORT)(sizeof(DEVIO_SRV_CNX)),
									DEVIO_PRIORITY_MIDLE_LOW );

			DevIOMemFree((PCHAR)psReqCnx);
		}
	}

return(usErreur);
}

DEVIO_KIT USHORT DevIOLnkSend(PSZ pszChannelInterface,
							  PSZ pszChannelAddress,
							  PSZ pszEquipmentCallAddress,
							  USHORT usRidSend,
							  ULONG ulNumberOfBytes, BYTE abyFrame[],
							  ULONG ulControlFlag)
{
USHORT usErreur ;
ULONG ulSize;
PDEVIO_SRV_SEND psReqSend;

	// ouverture de l'interface gérant le canal;
	usErreur = DevIOOpen(pszChannelInterface,NULL);

	if(!usErreur)
	{
		// formatter un message de demande d'émission
		// au minimum le canal sur lequel on emet (l'interface peut gérer plusieurs canaux)
		// soit une longueur de sizeof(DEVIO_SRV_SEND) +  le nombre d'octet à émettre
		// -1 car il y a déjà un octet dans le header DEVIO_SRV_SEND

		ulSize = sizeof(DEVIO_SRV_SEND) + ulNumberOfBytes - 1;

		psReqSend = (PDEVIO_SRV_SEND)DevIOMemAlloc(ulSize);

		if(psReqSend)
		{
			// flag de controle
			psReqSend->ulControlFlag = ulControlFlag;
			// nombre d'octets à émettre
			psReqSend->ulNumberOfByte = ulNumberOfBytes ;
			// la requête contient les données à émettre
			memcpy(psReqSend->abyFrame,abyFrame,ulNumberOfBytes);
			// nombre réel émis, en retour si ACK demandé
			psReqSend->ulNumberOfByteSend = 0 ;
			
			// adresse du canal sur lequel l'interface canal doit émettre
			strcpy(psReqSend->aucChannelAddress,pszChannelAddress);

			// FD 20/09/2005 : Ajout du call adresse pour canal multi cnx
			if(pszEquipmentCallAddress)
			{
				strcpy(psReqSend->aucEquipmentCallAddress,pszEquipmentCallAddress);
			}
			else
			{
				strcpy(psReqSend->aucEquipmentCallAddress,"");
			}


			// demande d'émission sur le canal, géré parl'interface PRIORITE HAUTE en générale
			usErreur = DevIOReqSendL(pszChannelInterface,
									usRidSend,
									psReqSend,ulSize,
									DEVIO_PRIORITY_MIDLE_LOW );

			DevIOMemFree((PCHAR)psReqSend);
		}
	}

return(usErreur);
}

USHORT DevIOLnkSendTime(PSZ pszChannelInterface,
						PSZ pszChannelAddress,
						PSZ pszEquipmentCallAddress,
						USHORT usRidSend,
						ULONG ulNumberOfBytes, BYTE abyFrame[],
						ULONG ulControlFlag,
						double dMaxSendTime)
{
USHORT usErreur ;
ULONG ulSize;
PDEVIO_SRV_SEND_TIME psReqSend;

	// ouverture de l'interface gérant le canal;
	usErreur = DevIOOpen(pszChannelInterface,NULL);

	if(!usErreur)
	{
		// formatter un message de demande d'émission
		// au minimum le canal sur lequel on emet (l'interface peut gérer plusieurs canaux)
		// soit une longueur de sizeof(DEVIO_SRV_SEND_TIME) +  le nombre d'octet à émettre
		// -1 car il y a déjà un octet dans le header DEVIO_SRV_SEND_TIME

		ulSize = sizeof(DEVIO_SRV_SEND_TIME) + ulNumberOfBytes - 1;

		psReqSend = (PDEVIO_SRV_SEND_TIME)DevIOMemAlloc(ulSize);

		if(psReqSend)
		{
			// Heure du message
			psReqSend->dTime = dMaxSendTime;
			// flag de controle
			psReqSend->sSendReceive.ulControlFlag = ulControlFlag;
			// nombre d'octets à émettre
			psReqSend->sSendReceive.ulNumberOfByte = ulNumberOfBytes ;
			// la requête contient les données à émettre
			memcpy(psReqSend->sSendReceive.abyFrame,abyFrame,ulNumberOfBytes);
			// nombre réel émis, en retour si ACK demandé
			psReqSend->sSendReceive.ulNumberOfByteSend = 0 ;
			
			// adresse du canal sur lequel l'interface canal doit émettre
			strcpy(psReqSend->sSendReceive.aucChannelAddress,pszChannelAddress);

			// FD 20/09/2005 : Ajout du call adresse pour canal multi cnx
			if(pszEquipmentCallAddress)
			{
				strcpy(psReqSend->sSendReceive.aucEquipmentCallAddress,pszEquipmentCallAddress);
			}
			else
			{
				strcpy(psReqSend->sSendReceive.aucEquipmentCallAddress,"");
			}


			// demande d'émission sur le canal, géré parl'interface PRIORITE HAUTE en générale
			usErreur = DevIOReqSendL(pszChannelInterface,
									usRidSend,
									psReqSend,ulSize,
									DEVIO_PRIORITY_MIDLE_LOW );

			DevIOMemFree((PCHAR)psReqSend);
		}
	}

return(usErreur);
}

// Fonction d'émission sur un canal lié à une interface canal. Fonction appelée
// par les interface équipements

DEVIO_KIT USHORT DevIOLnkEvent(PSZ pszInterfaceEquipment,
							   PSZ pszChannelAddress,
							   PSZ pszEquipmentCallAddress,
							   ULONG ulNumberOfBytes, BYTE abyFrame[],
							   ULONG ulControlFlag,
							   _DEVIO_STATUS	sStatus)
{
USHORT usErreur ;
ULONG ulSize;
PDEVIO_SRV_SEND psReqEvent;
PSZ pszInterfaceEquipmentEvent;

	pszInterfaceEquipmentEvent = DevIOGetNameMbxEvent(pszInterfaceEquipment);

	// ouverture de l'interface gérant le canal;
	usErreur = DevIOOpen(pszInterfaceEquipmentEvent,NULL);

	if(!usErreur)
	{
		// formatter un message de demande d'émission
		// au minimum le canal sur lequel on emet (l'interface peut gérer plusieurs canaux)
		// soit une longueur de sizeof(DEVIO_SRV_SEND) +  le nombre d'octet à émettre
		// -1 car il y a déjà un octet dans le header DEVIO_SRV_SEND

		ulSize = sizeof(DEVIO_SRV_SEND) + ulNumberOfBytes - 1;

		psReqEvent = (PDEVIO_SRV_SEND)DevIOMemAlloc(ulSize);

		if(psReqEvent)
		{
			// statuts de communication
			psReqEvent->sStatus = sStatus;
			// flag de controle
			psReqEvent->ulControlFlag = ulControlFlag;
			// nombre d'octets à émettre
			psReqEvent->ulNumberOfByte = ulNumberOfBytes ;
			// la requête contient les données à émettre
			if (abyFrame != 0 && ulNumberOfBytes != 0)
				memcpy(psReqEvent->abyFrame, abyFrame, ulNumberOfBytes);
			// nombre réel émis, en retour si ACK demandé
			psReqEvent->ulNumberOfByteSend = 0 ;
			
			// adresse du canal sur lequel l'interface canal doit émettre
			strcpy(psReqEvent->aucChannelAddress, pszChannelAddress);

			// JR 12/01/2006 : Ajout du call adresse pour canal multi cnx
			if(pszEquipmentCallAddress)
			{
				strcpy(psReqEvent->aucEquipmentCallAddress,pszEquipmentCallAddress);
			}
			else
			{
				strcpy(psReqEvent->aucEquipmentCallAddress,"");
			}

			// demande d'émission sur le canal, géré parl'interface PRIORITE HAUTE en générale
			usErreur = DevIOReqSendL(pszInterfaceEquipmentEvent,
									DEVIO_RID_EVENT_CHANNEL,
									psReqEvent,ulSize,
									DEVIO_PRIORITY_MIDLE_LOW );

			DevIOMemFree((PCHAR)psReqEvent);
		}
	}

return(usErreur);
}

USHORT DevIOLnkEventTime(PSZ pszInterfaceEquipment,
						PSZ pszChannelAddress,
						PSZ pszEquipmentCallAddress,
						ULONG ulNumberOfBytes, BYTE abyFrame[],
						ULONG ulControlFlag,
						_DEVIO_STATUS sStatus,
						double dTime)
{
USHORT usErreur ;
ULONG ulSize;
PDEVIO_SRV_EVENT_TIME psReqEvent;
PSZ pszInterfaceEquipmentEvent;

	pszInterfaceEquipmentEvent = DevIOGetNameMbxEvent(pszInterfaceEquipment);

	// ouverture de l'interface gérant le canal;
	usErreur = DevIOOpen(pszInterfaceEquipmentEvent,NULL);

	if(!usErreur)
	{
		// formatter un message de demande d'émission
		// au minimum le canal sur lequel on emet (l'interface peut gérer plusieurs canaux)
		// soit une longueur de sizeof(DEVIO_SRV_SEND_TIME) +  le nombre d'octet à émettre
		// -1 car il y a déjà un octet dans le header DEVIO_SRV_SEND_TIME

		ulSize = sizeof(DEVIO_SRV_SEND_TIME) + ulNumberOfBytes - 1;

		psReqEvent = (PDEVIO_SRV_SEND_TIME)DevIOMemAlloc(ulSize);

		if(psReqEvent)
		{
			// Heure du message
			psReqEvent->dTime = dTime;
			// statuts de communication
			psReqEvent->sSendReceive.sStatus = sStatus;
			// flag de controle
			psReqEvent->sSendReceive.ulControlFlag = ulControlFlag;
			// nombre d'octets à émettre
			psReqEvent->sSendReceive.ulNumberOfByte = ulNumberOfBytes ;
			// la requête contient les données à émettre
			memcpy(psReqEvent->sSendReceive.abyFrame,abyFrame,ulNumberOfBytes);
			// nombre réel émis, en retour si ACK demandé
			psReqEvent->sSendReceive.ulNumberOfByteSend = 0 ;
			
			// adresse du canal sur lequel l'interface canal doit émettre
			strcpy(psReqEvent->sSendReceive.aucChannelAddress,pszChannelAddress);

			// JR 12/01/2006 : Ajout du call adresse pour canal multi cnx
			if(pszEquipmentCallAddress)
			{
				strcpy(psReqEvent->sSendReceive.aucEquipmentCallAddress,pszEquipmentCallAddress);
			}
			else
			{
				strcpy(psReqEvent->sSendReceive.aucEquipmentCallAddress,"");
			}

			// demande d'émission sur le canal, géré parl'interface PRIORITE HAUTE en générale
			usErreur = DevIOReqSendL(pszInterfaceEquipmentEvent,
									DEVIO_RID_EVENT_CHANNEL_TIME,
									psReqEvent,ulSize,
									DEVIO_PRIORITY_MIDLE_LOW );

			DevIOMemFree((PCHAR)psReqEvent);
		}
	}

return(usErreur);
}


DEVIO_KIT USHORT DevIOLnkAckSend(PSZ pszEquipmentInterface,	PVOID pRequest,USHORT usLength)
									
{
USHORT usErreur = DEVIO_NOT_SUPPORTED ;


	usErreur = DevIOReqSend(pszEquipmentInterface,
									DEVIO_RID_SEND_WITH_ACK,
									pRequest,usLength,
									DEVIO_PRIORITY_MIDLE_HIGHT );
	if(usErreur)
		// erreur APIRIC : on convertit en code DevIO
		usErreur = DevIOTranslateErreur(usErreur);

return(usErreur);
}

