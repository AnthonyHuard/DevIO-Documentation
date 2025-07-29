/******************************************************************************/
//
// NOM DU FICHIER: DECONNECTION.c
//								
//   COMMENTAIRES:				
//
//   Fichier des fonctions de CONNECTION / déCONNECTION avec les éuipements; recherche
//   des voies de communication en fonction des critères "paramètres de liaison" 
// indiqué en configuration.
//
//   COMPILATION :	
//					
//   LIBRAIRIE   :	
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette -    E.DECKE			2/10/2006
//	Produit déposé APP
//
/******************************************************************************/
#define _DEVIO_API_

#define INCL_BASE

#include <windows.h>	    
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

#ifdef _DEVIO_V6_

				
extern USHORT DevIOReleaseEquipmentCallConnectTask(DEVIO_OBJECT_NUMBER usEquipmentNumber);
extern USHORT DevioGetNumberOfConnectedEquipmentsOn(DEVIO_OBJECT_NUMBER usNumCanal);
extern USHORT DevioGetNumberOfConnectEquipmentsWithSameCallAdd(_PDEVIO_EQUIPMENT psEquipment);

VOID DevIORemoveAllEvents(PVOID *ppPeriodicAcces, DEVIO_OBJECT_NUMBER usNumEq, BOOL bLock);
USHORT	DevIOResetPeriodicPendingAllIE(USHORT usNumEquipmentInterface);
USHORT	DevIOResetPeriodicPendingAllEq(USHORT usNumEquipment);

USHORT DevIODisConnectEquipment(USHORT usRid,
								_PDEVIO_PASSPORT psPassport,enum e_DEVIO_Access usAcces,
							  _PDEVIO_STATUS psStatut, _PDEVIO_STATE pusObjectState,
							  PSZ pszConnectionName);
USHORT DevIODisConnectChannel(_PDEVIO_PASSPORT psPassportEquipment, DEVIO_OBJECT_NUMBER usNumChannel,
										  USHORT usAcces, BOOL bCallback, PUCHAR pucCallAddress);

USHORT DevIOEquipmentAutoConnection(USHORT usAutoCnx,_PDEVIO_EQUIPMENT psEquipment);

extern VOID DevIODbSetCnxInfoEq(UCHAR auchEquipmentName[], PSZ pszStateCnxName, BOOL bValue);
extern VOID DevIODbSetIoCnxChannel( UCHAR auchEquipmentName[], USHORT usValue );
extern VOID DevIODbSetEqChannelStatut(UCHAR auchName[], DEVIO_OBJECT_NUMBER usNumEq,USHORT usStatut);

USHORT DevIOIndexRequest(PDEVIO_SRV_HEADER psRequest, USHORT usRid, LPCSTR pchName);

VOID DevIOSetSrvEquipment(PDEVIO_SRV_EQUIPMENT psSrvEquipment, _PDEVIO_EQUIPMENT psEquipment, PSZ pszCallAddress, BOOL bCallback);

USHORT	DevIOServerEventDcnx(PSZ pszSource,PDEVIO_SRV_CNX psCnx, USHORT usRid)
{
USHORT usErreur = DEVIO_OK  ;
DEVIO_OBJECT_NUMBER usCmp;
USHORT usChannelType;
_DEVIO_PASSPORT sEquipmentPassport;
_DEVIO_PASSPORT sChannelPassport;

	// c'est le canal qui se déconnecte : déconnection entrante ou sur demande
	//
	usErreur =  DevIOGetPassport(psCnx->sHeader.aucChannelInterface,
									psCnx->sChannel.sHeader.hHandle	,
									&sChannelPassport);

	DevIOLogMsg("DevIOServerEventDcnx","Channel %s ",sChannelPassport.sId.aucName);

	usChannelType = sChannelPassport.psChannelInterface->usType;
	if (sChannelPassport.sId.ulObjectNumber == ID_NULL_ENTITY)
		usChannelType = DEVIO_LNK_NO_INTERFACE;

	if(psCnx->sHeader.sStatus.iFreeCodification != 666)
		DevIODbSetChannelStatut(psCnx->sHeader.aucChannelInterface,
							sChannelPassport.sId.ulObjectNumber,
							psCnx->sHeader.sStatus.usChannel, psCnx->aucEquipmentCallAddress );

	if (psCnx->iCallback != 1)
	{
		DevIODbSetCnxInfoEq(psCnx->aucEquipmentName,
			DEVIO_CNX_STATE, FALSE);
		DevIODbSetCnxInfoEq(psCnx->aucEquipmentName,
			DEVIO_CNX_STATE_OUT, FALSE);
		DevIODbSetCnxInfoEq(psCnx->aucEquipmentName,
			DEVIO_CNX_STATE_IN, FALSE);
	}

	// S'il reste des équipements connectés, c'est que l'on n'a pas fait toutes les déconnexions 
	// => déconnexion non sollicitée par exemple...
	//
	// Tous les équipements connectés sur ce canal ne sont pas déconnectés au sens du protocole.
	
	// On signale qu'il n'y aura plus d'équipements sur ce canal. : dans l'event dcnxEquipement, on ne transmettra
	// pas la déconnexion physique... puisque le canal vient de déconnecter..
//ED???	psDevIoChannelCnx[sChannelPassport.sId.ulObjectNumber].usNumberOfEquipementsConnected = 0 ;

	switch(usChannelType)
	{
		case DEVIO_LNK_DIRECT		:
		case DEVIO_LNK_LS:			
		case DEVIO_LNK_ISDN:
		case DEVIO_LNK_RTC:
			for(usCmp = 0 ; usCmp < sDevIODb[DEVIO_EQUIPMENT].ulNumber ; usCmp++)
			{
				_PDEVIO_EQUIPMENT psEq = &sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usCmp];
				if (psEq->sHeader.aucName[0] == '\0')
					continue;

				if(psEq->usChannelNumberInUse == sChannelPassport.sId.ulObjectNumber)
				{
					if(psCnx->sHeader.sStatus.iFreeCodification != 666 ||
						strcmp(psEq->aucAddress,psCnx->aucEquipmentAddress) == 0  )
					{
						if(psCnx->sHeader.sStatus.iFreeCodification == 666)
						{
							DevIODbSetEqChannelStatut("",usCmp,psCnx->sHeader.sStatus.usChannel);
						}
						// ED le 16/1/2008 : pour avoir les noms dans les logs
						DevIOGetPassport(DEVIO_NO_NAME,
									psEq->sHeader.hHandle,
									&sEquipmentPassport);	


						if(psEq->usStateConnection == DEVIO_EQUIPMENT_CONNECTION)
						{

							DevIOLogMsg("DevIOServerEventDcnx","DevIODisConnectEquipment %s ",sEquipmentPassport.sId.aucName);

							// on déconnecte du protocole..
							DevIODisConnectEquipment(usRid,
										&sEquipmentPassport,DEVIO_ASYNCHRONE, NULL,NULL,NULL);
						}
						else if(psEq->usStateConnection == DEVIO_EQUIPMENT_DISCONNECTION)
						{
							DevIOLogMsg("DevIOServerEventDcnx","DevIODbSetEquipementStatut Eq %s en DEVIO_EQUIPMENT_DISCONNECTION",sEquipmentPassport.sId.aucName);

							// l'équipement a déja été déconnecté au sens du protocole, mais il est toujours connecté physiquement sur ce canal
							// l'équipement est déconecté physiquement
							DevIODbSetEquipementStatut("",usCmp,DEVIO_DISCONNECTION);
							DevIODbSetIoCnxChannel( psEq->sHeader.aucName, DEVIO_UNSIGNIFIANT_S );
						}
						else if (psEq->usStateConnection == DEVIO_CONNECTION)
						{
							DevIODbSetEquipementStatut("", usCmp, DEVIO_DISCONNECTION);
							DevIODbSetIoCnxChannel(psEq->sHeader.aucName, DEVIO_UNSIGNIFIANT_S);
						}
						else
						{
							DevIOLogMsg("DevIOServerEventDcnx","Eq %s en statut autre (%s)...RAS",sEquipmentPassport.sId.aucName,DevIOStatus2Text(psEq->usStateConnection));

							// probablement le cas d'ETHERNET : la connexion (serveur) n'a jamais eu lieu et on déconnecte
							// l'équipement..
							DevIODbSetEquipementStatut("",usCmp,DEVIO_DISCONNECTION);
							DevIODbSetIoCnxChannel( psEq->sHeader.aucName, DEVIO_UNSIGNIFIANT_S );
						}

						DevIOReleaseEquipmentCallConnectTask(usCmp);
					}
				}
			}
			break;
		case DEVIO_LNK_ETHERNET:
			for(usCmp = 0 ; usCmp < sDevIODb[DEVIO_EQUIPMENT].ulNumber ; usCmp++)
			{
				_PDEVIO_EQUIPMENT psEq = &sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usCmp];
				if (psEq->sHeader.aucName[0] == '\0')
					continue;

				if ((psEq->usChannelNumberInUse != DEVIO_UNSIGNIFIANT && psEq->usEquipmentChannelOffset != DEVIO_UNSIGNIFIANT_S) ||
					psCnx->hEquipmentHandle == psEq->sHeader.hHandle)
				{
					if (psEq->usChannelNumberInUse == sChannelPassport.sId.ulObjectNumber &&
						strcmp(psEq->aucCallAddress[psEq->usEquipmentChannelOffset], psCnx->aucEquipmentCallAddress) == 0)
					{
						if (psCnx->sHeader.sStatus.iFreeCodification != 666 ||
							strcmp(psEq->aucAddress, psCnx->aucEquipmentAddress) == 0)
						{
							if (psCnx->sHeader.sStatus.iFreeCodification == 666)
							{
								DevIODbSetEqChannelStatut("", usCmp, psCnx->sHeader.sStatus.usChannel);
							}
							if (psEq->usStateConnection == DEVIO_EQUIPMENT_DISCONNECTION)
							{
								// l'équipement a déja été déconnecté au sens du protocole, mais il est toujours connecté physiquement sur ce canal
								// l'équipement est déconecté physiquement
								DevIODbSetEquipementStatut("", usCmp, DEVIO_DISCONNECTION);
								DevIODbSetIoCnxChannel(psEq->sHeader.aucName, DEVIO_UNSIGNIFIANT_S);
							}
							else if (psEq->usStateConnection == DEVIO_CONNECTION)
							{
								DevIODbSetEquipementStatut("", usCmp, DEVIO_DISCONNECTION);
								DevIODbSetIoCnxChannel(psEq->sHeader.aucName, DEVIO_UNSIGNIFIANT_S);
							}
							else if (psEq->usStateConnection != DEVIO_DISCONNECTION)
							{
								DevIOGetPassport(DEVIO_NO_NAME,
									psEq->sHeader.hHandle,
									&sEquipmentPassport);

								// on déconnecte du protocole..
								DevIODisConnectEquipment(usRid,
									&sEquipmentPassport, DEVIO_ASYNCHRONE, NULL, NULL, NULL);
							}
							//else 
							//{
							//	// probablement le cas d'ETHERNET : la connexion (serveur) n'a jamais eu lieu et on déconnecte
							//	// l'équipement..
							//	DevIODbSetEquipementStatut("",usCmp,DEVIO_DISCONNECTION);
								//	DevIODbSetIoCnxChannel( psEq->sHeader.aucName, DEVIO_UNSIGNIFIANT_S );
							//}
							DevIOReleaseEquipmentCallConnectTask(usCmp);
						}
					}
				}
			}
			break;

		case DEVIO_LNK_NO_INTERFACE:
			if( psCnx->sHeader.sPassport.sId.usObjectType == DEVIO_EQUIPMENT )
			{
				usCmp = psCnx->sHeader.sPassport.sId.ulObjectNumber;

				DevIOGetPassport( DEVIO_NO_NAME, sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usCmp].sHeader.hHandle, &sEquipmentPassport );	

				if( sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usCmp].usStateConnection == DEVIO_EQUIPMENT_CONNECTION )
				{

					DevIOLogMsg( "DevIOServerEventDcnx", "DevIODisConnectEquipment %s", sEquipmentPassport.sId.aucName );

					// on déconnecte du protocole..
					DevIODisConnectEquipment( usRid, &sEquipmentPassport, DEVIO_ASYNCHRONE, NULL, NULL, NULL );
				}
				else if( sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usCmp].usStateConnection == DEVIO_EQUIPMENT_DISCONNECTION )
				{
					DevIOLogMsg( "DevIOServerEventDcnx", "DevIODbSetEquipementStatut Eq %s en DEVIO_EQUIPMENT_DISCONNECTION", sEquipmentPassport.sId.aucName );

					// l'équipement a déja été déconnecté au sens du protocole, mais il est toujours connecté physiquement sur ce canal
					// l'équipement est déconecté physiquement
					DevIODbSetEquipementStatut( "", usCmp, DEVIO_DISCONNECTION );
					DevIODbSetIoCnxChannel( sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usCmp].sHeader.aucName, DEVIO_UNSIGNIFIANT_S );
				}
				else 
				{
					DevIOLogMsg( "DevIOServerEventDcnx","Eq %s en statut autre (%s)...RAS",
								 sEquipmentPassport.sId.aucName,
								 DevIOStatus2Text( sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usCmp].usStateConnection ));

					// probablement le cas d'ETHERNET : la connexion (serveur) n'a jamais eu lieu et on déconnecte l'équipement..
					DevIODbSetEquipementStatut( "", usCmp, DEVIO_DISCONNECTION );
					DevIODbSetIoCnxChannel( sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usCmp].sHeader.aucName, DEVIO_UNSIGNIFIANT_S );
				}

				DevIOReleaseEquipmentCallConnectTask( usCmp );
			}

			break;
	}

	if ( psCnx->iCallback == 1 )
	{
		_DEVIO_STATUS usStatus;
		_DEVIO_STATE usObjectState;
		_DEVIO_ID sDevIOId;
		_DEVIO_TIME sTime;

		DevIOLogMsg( "DevIOServerEventDcnx","Calling back %s", psCnx->aucEquipmentName );
		DevIOConnect3(	psCnx->aucEquipmentName, DEVIO_NO_HANDLE,
						DEVIO_ASYNCHRONE,
						0, 0, 0,
						&usStatus, &usObjectState,
						&sTime, &sDevIOId, NULL, TRUE, psCnx->sChannel.sHeader.aucName, psCnx->aucEquipmentCallAddress, psCnx->ulContext );
	}

return(usErreur);
}

USHORT DevIOServerEventEquipmentDisconnection(UCHAR aucName[],
								 PDEVIO_SRV_IOCTRL_EQUIPMENT psReqIOCtrlEquipment, BOOL bUnsollicited)
{
USHORT usErreur = DEVIO_OK ;
_DEVIO_PASSPORT sPassportEquipment;
_PDEVIO_CHANNEL_INTERFACE pChannelInterface;
_PDEVIO_CHANNEL pChannel ;
DEVIO_OBJECT_NUMBER ulNumChannel;
USHORT usNetworkedEq;

	// récupérer les infos sur l'équipement : un seul équipement dans les requêtes de CNX/DCNX..
	//
	usErreur = DevIOGetPassport(DEVIO_NO_NAME,psReqIOCtrlEquipment->sEquipment[0].hHandle,&sPassportEquipment);

	if ( usErreur != DEVIO_OK || sPassportEquipment.psEquipment == 0 )
	{
		DevIOLogMsg("DevIOServerEventEquipmentDisconnection", "DevIOGetPassport( %ul ) returned %s",psReqIOCtrlEquipment->sEquipment[0].hHandle,DevIOStatus2Text(usErreur));
		return usErreur;
	}

	// mémoriser car RAZ dans SetEquipementStatus.
	ulNumChannel = sPassportEquipment.psEquipment->usChannelNumberInUse;

	if(ulNumChannel != DEVIO_UNSIGNIFIANT)
	{
		DevIOLogMsg("DevIOServerEventEquipmentDisconnection",
			"Equip = <%s> InUse %s usNumberOfEquipementsConnected=%u (?=%u)",sPassportEquipment.sId.aucName,
				sDevIODb[DEVIO_CHANNEL].sMem.psChannel[ulNumChannel].sHeader.aucName,
				psDevIoChannelCnx[ulNumChannel].usNumberOfEquipementsConnected,
				DevioGetNumberOfConnectedEquipmentsOn(ulNumChannel));
	}
	else
	{
		DevIOLogMsg("DevIOServerEventEquipmentDisconnection", "Equip = <%s> InUse UNSIGNIFIANT",sPassportEquipment.sId.aucName);
	}

	if(psReqIOCtrlEquipment->sEquipment[0].sStatus.usEquipment == DEVIO_EQUIPMENT_CONNECTION)
	{
		DevIOLogMsg("DevIOServerEventEquipmentDisconnection", "Equipment disconnection refused by Equip = <%s>",sPassportEquipment.sId.aucName);
		DevIODbSetEquipementStatut("",sPassportEquipment.ulNumEquipment,DEVIO_EQUIPMENT_CONNECTION);
		return DEVIO_EQUIPMENT_CONNECTION;
	}


	// pour synchro déterministe: RAZ des IOCTRL
	DevIODbSetIoCtrlEquipment(sPassportEquipment.psEquipment->sHeader.aucName, DEVIO_OK);

	if (bUnsollicited)
	{
		// Mise à jour des entrées équipements reflétant l'état de connexion
		DevIODbSetCnxInfoEq(sPassportEquipment.psEquipment->sHeader.aucName,
							DEVIO_CNX_STATE_OUT,FALSE);
		DevIODbSetCnxInfoEq(sPassportEquipment.psEquipment->sHeader.aucName,
							DEVIO_CNX_STATE_IN,FALSE);
		DevIODbSetCnxInfoEq(sPassportEquipment.psEquipment->sHeader.aucName,
							DEVIO_CNX_STATE,FALSE);
		DevIODbSetCnxInfoEq(sPassportEquipment.psEquipment->sHeader.aucName,
							DEVIO_CNX_COMMAND,FALSE);
	}

	DevIORemoveAllEvents(&sPassportEquipment.psEquipmentInterface->pPeriodicAcces,
							sPassportEquipment.ulNumEquipment,
							psReqIOCtrlEquipment->sHeader.usAcces != DEVIO_SYNCHRONE);
	DevIOResetPeriodicPendingAllEq(sPassportEquipment.ulNumEquipment);

	DevIODbSetEquipementStatut("",sPassportEquipment.ulNumEquipment,DEVIO_EQUIPMENT_DISCONNECTION);
	DevIODbSetIoCnxChannel( sPassportEquipment.psEquipment->sHeader.aucName, DEVIO_UNSIGNIFIANT_S );

	if(ulNumChannel != DEVIO_UNSIGNIFIANT)
	{
		pChannel = &(sDevIODb[DEVIO_CHANNEL].sMem.psChannel[ulNumChannel]);
		pChannelInterface =
			&(sDevIODb[DEVIO_CHANNEL_INTERFACE].sMem.psChannelInterface[pChannel->usChannelInterfaceNumber]);

		// l'équipement était attaché à un canal 
		
		// Si la déconnexion est "non sollicitée", l'ensemble des équipements n'est pas déconnecté 
		// par l'application mais suite au traitement de l'event "canal dcnx"
		// 
		if(psDevIoChannelCnx[ulNumChannel].usNumberOfEquipementsConnected > 0)
			psDevIoChannelCnx[ulNumChannel].usNumberOfEquipementsConnected -= 1 ;

		if (psDevIoChannelCnx[ulNumChannel].usNumberOfEquipementsConnected
				|| pChannelInterface->usType == DEVIO_LNK_NO_INTERFACE
				|| pChannelInterface->usType == DEVIO_LNK_ETHERNET)
		{
			DevIOLogMsg("DevIOServerEventEquipmentDisconnection2","Equip = <%s> release %s => usNumberOfEquipementsConnected=%u (?=%u)",
				sPassportEquipment.sId.aucName,
				sDevIODb[DEVIO_CHANNEL].sMem.psChannel[ulNumChannel].sHeader.aucName,
				psDevIoChannelCnx[ulNumChannel].usNumberOfEquipementsConnected,
				DevioGetNumberOfConnectedEquipmentsOn(ulNumChannel));


			// deux cas de figure : les IC "multi-connexions destinataires" (exemple TCP-IP ETHERNET) 
			// et les IC mono-connexion-destinataires (RSxxx, RAS, TAPI).
			switch(pChannelInterface->usType )
			{
				case DEVIO_LNK_DIRECT		:
				case DEVIO_LNK_LS:
				case DEVIO_LNK_ISDN:
				case DEVIO_LNK_RTC:
					// interfaces mono connexion..
 					if((psDevIoChannelCnx[ulNumChannel].usNumberOfEquipementsConnected == 0) ||
						(DevioGetNumberOfConnectedEquipmentsOn(ulNumChannel) == 0))
					{
						DevIOLogMsg("DevIOServerEventEquipmentDisconnection3","Equip = <%s> last connected (usNumberOfEquipementsConnected =%u) => Disconnect Channel",
									sDevIODb[DEVIO_CHANNEL].sMem.psChannel[ulNumChannel].sHeader.aucName,
									psDevIoChannelCnx[ulNumChannel].usNumberOfEquipementsConnected);

						psDevIoChannelCnx[ulNumChannel].usNumberOfEquipementsConnected = 0;


						// plus d'équipements connectés au sens de l'IE, sur ce canal...
						// => on déconnecte le canal.. : on lui redonne le passport de l'équipement à l'origine
						// de la "connexion physique" (Première connexion équipement sur le canal)
						DevIOGetPassport(DEVIO_NO_NAME,psDevIoChannelCnx[ulNumChannel].sPassportEquipmentFirstCnx.sId.hObjectHandle,
													&(psDevIoChannelCnx[ulNumChannel].sPassportEquipmentFirstCnx));
						if(psDevIoChannelCnx[ulNumChannel].sPassportEquipmentFirstCnx.psEquipment)
						{
							DevIODisConnectChannel(&psDevIoChannelCnx[ulNumChannel].sPassportEquipmentFirstCnx,
									ulNumChannel, DEVIO_ASYNCHRONE, FALSE, psReqIOCtrlEquipment->sEquipment[0].aucEquipmentCallAddress);
						}
						// 2) le passport de l'équipement courant..
						else
						{
							DevIODisConnectChannel(&sPassportEquipment, ulNumChannel, DEVIO_ASYNCHRONE, FALSE, psReqIOCtrlEquipment->sEquipment[0].aucEquipmentCallAddress);
						}
					}
					else if (!bUnsollicited)
					{
						// Mise à jour des entrées équipements reflétant l'état de connexion
						DevIODbSetCnxInfoEq(sPassportEquipment.psEquipment->sHeader.aucName,
											DEVIO_CNX_STATE_OUT,FALSE);
						DevIODbSetCnxInfoEq(sPassportEquipment.psEquipment->sHeader.aucName,
											DEVIO_CNX_STATE_IN,FALSE);
						DevIODbSetCnxInfoEq(sPassportEquipment.psEquipment->sHeader.aucName,
											DEVIO_CNX_STATE,FALSE);
						DevIODbSetCnxInfoEq(sPassportEquipment.psEquipment->sHeader.aucName,
											DEVIO_CNX_COMMAND,FALSE);
					}
					break;
				case DEVIO_LNK_NO_INTERFACE:
				case DEVIO_LNK_ETHERNET:

					if (sPassportEquipment.psEquipment->ausChannelNumber[0] == DEVIO_UNSIGNIFIANT
						|| (sPassportEquipment.psEquipment->ausChannelNumber[0] == 0
							&& sPassportEquipment.psEquipment->aucCallAddress[0][0] == '\0'))
					{
						// Pas de canal déclaré, 
						DevIODbSetEquipementStatut("", sPassportEquipment.sId.ulObjectNumber, DEVIO_DISCONNECTION);
						DevIODbSetIoCnxChannel(sPassportEquipment.psEquipment->sHeader.aucName, DEVIO_UNSIGNIFIANT_S);

						// Mise à jour des entrées équipements reflétant l'état de connexion
						DevIODbSetCnxInfoEq(sPassportEquipment.psEquipment->sHeader.aucName,
											DEVIO_CNX_STATE_OUT,FALSE);
						DevIODbSetCnxInfoEq(sPassportEquipment.psEquipment->sHeader.aucName,
											DEVIO_CNX_STATE_IN,FALSE);
						DevIODbSetCnxInfoEq(sPassportEquipment.psEquipment->sHeader.aucName,
											DEVIO_CNX_STATE,FALSE);
						DevIODbSetCnxInfoEq(sPassportEquipment.psEquipment->sHeader.aucName,
											DEVIO_CNX_COMMAND,FALSE);
						break;
					}

					// interface multi-connexion : on déconnecte les équipements un à un..
					usNetworkedEq = DevioGetNumberOfConnectEquipmentsWithSameCallAdd(sPassportEquipment.psEquipment);
					DevIOLogMsg("DevIOServerEventEquipmentDisconnection4","Equip = <%s> release %s => Networked connected Equipment number = %u)",
									sPassportEquipment.sId.aucName,
									sDevIODb[DEVIO_CHANNEL].sMem.psChannel[ulNumChannel].sHeader.aucName,
									usNetworkedEq);
					if(usNetworkedEq == 0) // sauf si il y a encore des équipements connectés avec cette Call Address
					{
						DevIOLogMsg("DevIOServerEventEquipmentDisconnection5","Equip = <%s> release %s  =>Networked connected Equipment number = %u => Disconnect Channel)",
									sPassportEquipment.sId.aucName,
									sDevIODb[DEVIO_CHANNEL].sMem.psChannel[ulNumChannel].sHeader.aucName,
									usNetworkedEq);
						DevIODisConnectChannel(&sPassportEquipment,
									ulNumChannel, DEVIO_ASYNCHRONE, FALSE, psReqIOCtrlEquipment->sEquipment[0].aucEquipmentCallAddress);
					}
					else if (!bUnsollicited)
					{
						// Mise à jour des entrées équipements reflétant l'état de connexion
						DevIODbSetCnxInfoEq(sPassportEquipment.psEquipment->sHeader.aucName,
											DEVIO_CNX_STATE_OUT,FALSE);
						DevIODbSetCnxInfoEq(sPassportEquipment.psEquipment->sHeader.aucName,
											DEVIO_CNX_STATE_IN,FALSE);
						DevIODbSetCnxInfoEq(sPassportEquipment.psEquipment->sHeader.aucName,
											DEVIO_CNX_STATE,FALSE);
						DevIODbSetCnxInfoEq(sPassportEquipment.psEquipment->sHeader.aucName,
											DEVIO_CNX_COMMAND,FALSE);

						DevIODbSetEquipementStatut("", sPassportEquipment.ulNumEquipment, DEVIO_DISCONNECTION);
					}
					break;
			}

			// Fast forward pour éviter les problèmes de reconnexion trop rapide
			if (bUnsollicited)
				DevIODbSetEquipementStatut("",sPassportEquipment.ulNumEquipment,DEVIO_DISCONNECTION);
		}
		else
		{
			if (!bUnsollicited)
			{
				// Mise à jour des entrées équipements reflétant l'état de connexion
				DevIODbSetCnxInfoEq(sPassportEquipment.psEquipment->sHeader.aucName,
					DEVIO_CNX_STATE_OUT, FALSE);
				DevIODbSetCnxInfoEq(sPassportEquipment.psEquipment->sHeader.aucName,
					DEVIO_CNX_STATE_IN, FALSE);
				DevIODbSetCnxInfoEq(sPassportEquipment.psEquipment->sHeader.aucName,
					DEVIO_CNX_STATE, FALSE);
				DevIODbSetCnxInfoEq(sPassportEquipment.psEquipment->sHeader.aucName,
					DEVIO_CNX_COMMAND, FALSE);
			}

			DevIODbSetEquipementStatut("",sPassportEquipment.ulNumEquipment,DEVIO_DISCONNECTION);
		}
	}
	else
	{
		if (!bUnsollicited)
		{
			// Mise à jour des entrées équipements reflétant l'état de connexion
			DevIODbSetCnxInfoEq(sPassportEquipment.psEquipment->sHeader.aucName,
								DEVIO_CNX_STATE_OUT,FALSE);
			DevIODbSetCnxInfoEq(sPassportEquipment.psEquipment->sHeader.aucName,
								DEVIO_CNX_STATE_IN,FALSE);
			DevIODbSetCnxInfoEq(sPassportEquipment.psEquipment->sHeader.aucName,
								DEVIO_CNX_STATE,FALSE);
			DevIODbSetCnxInfoEq(sPassportEquipment.psEquipment->sHeader.aucName,
								DEVIO_CNX_COMMAND,FALSE);
		}

		DevIODbSetEquipementStatut("",sPassportEquipment.ulNumEquipment,DEVIO_DISCONNECTION);
	}

	if(psReqIOCtrlEquipment->sHeader.usAcces == DEVIO_SYNCHRONE)
	{
		// terminé.. on libère le client qui est en attente sur sémaphore
		// créer un sémaphore pour attente blocante du retour synchrone.
		DevIOEndSynchronous(psReqIOCtrlEquipment->sHeader.hClientHandle);
	}

return(usErreur);
}

USHORT DevIODisConnectChannelWithoutEq(PDEVIO_SRV_CNX psReqCnxDcnx)
{
USHORT	usErreur = DEVIO_OK ;
_PDEVIO_CHANNEL pChannel ;
CHAR  achApiricName[LENMNEMO+1];
DEVIO_OBJECT_NUMBER usNumChannel;

	usNumChannel = psReqCnxDcnx->sHeader.sPassport.ulNumChannel;

	if(usNumChannel != DEVIO_UNSIGNIFIANT)
	{
		pChannel = &(	sDevIODb[DEVIO_CHANNEL].sMem.psChannel[usNumChannel]);

		sprintf(achApiricName,"%s%s",pszDevIONameServeur,pChannel->sHeader.aucName);
		// envoyer la demande..
		DevIOLogMsg( "DevIODisConnectChannelWithoutEq","[Channel= '%s']",
						achApiricName);

		DevIOIndexRequest(&psReqCnxDcnx->sHeader, DEVIO_RID_DISCONNECTION, achApiricName);
						
		usErreur  = MbxSendL(achApiricName,
						//pChannel->sHeader.aucName,
						DEVIO_RID_DISCONNECTION,
							psReqCnxDcnx,sizeof(DEVIO_SRV_CNX), DEVIO_PRIORITY_HIGHT);
		if(usErreur)
		{
			//  on n'a pas trouvé le sémaphore d'accès synchrone.
			DevIODbSetChannelStatut("", usNumChannel,DEVIO_SYSTEM_ERROR, psReqCnxDcnx->aucEquipmentCallAddress );
			usErreur = DEVIO_SYSTEM_ERROR ;
		}
	}
	
return(usErreur);
}

USHORT DevIODisConnectChannel(_PDEVIO_PASSPORT psPassportEquipment, DEVIO_OBJECT_NUMBER usNumChannel,
										  USHORT usAcces, BOOL bCallback, PUCHAR pucCallAddress)
{
USHORT	usErreur = DEVIO_OK ;
_PDEVIO_CHANNEL_PARAMETERS pChannelParameters ;
_PDEVIO_CHANNEL pChannel ;
_PDEVIO_CHANNEL_INTERFACE pChannelInterface;
DEVIO_SRV_CNX	sCnx;
CHAR  achApiricName[LENMNEMO+1];

	if(usNumChannel != DEVIO_UNSIGNIFIANT)
	{
		memset(&sCnx,0,sizeof(sCnx));

		pChannel = &(	sDevIODb[DEVIO_CHANNEL].sMem.psChannel[usNumChannel]);


		pChannelInterface =
			&(sDevIODb[DEVIO_CHANNEL_INTERFACE].sMem.psChannelInterface[pChannel->usChannelInterfaceNumber]);
		// reprendre les paramètres de canal par défaut..
		pChannelParameters =
			&(sDevIODb[DEVIO_CHANNEL_PARAMETERS].sMem.psChannelParameters[pChannel->usChannelParametersNumber]);

		// information sur le canal sélectionné
		sCnx.sChannelParameters = *pChannelParameters ;
		sCnx.sChannelInterface = *pChannelInterface ;
		sCnx.sChannel = *pChannel ;

		sCnx.usRetryNumber = 0;
 		sCnx.sChannelParameters.ulTimeOutSession = 0L;
		sCnx.sChannelParameters.ulInactivityDetectionDelay = 0L;
		sCnx.iCallback = bCallback ? 1 : 0;
		sCnx.ulContext = DEVIO_UNSIGNIFIANT;

		if ( psPassportEquipment != 0 && psPassportEquipment->psEquipment != 0 )
		{
			// Le nom de l'équipement:
			strcpy(sCnx.aucEquipmentName,psPassportEquipment->psEquipment->sHeader.aucName);

			DevIOLogMsg("DevIODisConnectChannel","Send disconnect request to %s for %s" ,pChannel->sHeader.aucName,sCnx.aucEquipmentName);

			// Les parametres de l'équipement:
			strcpy(sCnx.aucEquipmentParameters,psPassportEquipment->psEquipment->aucParameters);
			// L'adresse 
			strcpy(sCnx.aucEquipmentAddress,psPassportEquipment->psEquipment->aucAddress);
			strcpy(sCnx.aucEquipmentUser, psPassportEquipment->psEquipment->aucUser);
			strcpy(sCnx.aucEquipmentPassword, psPassportEquipment->psEquipment->aucPassword);

			// L'adresse d'appel : numéro de téléphone ou autre... :
			if ( psPassportEquipment->psEquipment->usEquipmentChannelOffset != DEVIO_UNSIGNIFIANT_S &&
					psPassportEquipment->psEquipment->aucCallAddress[psPassportEquipment->psEquipment->usEquipmentChannelOffset][0] != 0)
				strcpy(sCnx.aucEquipmentCallAddress, psPassportEquipment->psEquipment->aucCallAddress[psPassportEquipment->psEquipment->usEquipmentChannelOffset]);
			else if ( pucCallAddress != 0 && pucCallAddress[0] != 0)
				strcpy(sCnx.aucEquipmentCallAddress, pucCallAddress);

			// Id dynamique associé à la question pour association avec la réponse.
			sCnx.sHeader.usClientRid = DevIOGetRid();
			
			// nom du canal
			strcpy(sCnx.sHeader.aucChannelInterface,pChannel->sHeader.aucName);
			// passport de l'équipement
			sCnx.sHeader.sPassport = *psPassportEquipment ;
			// type d'accès synchrone ou asynchrone.
			sCnx.sHeader.usAcces = usAcces ;
			
			sCnx.sHeader.hClientHandle =  (_DEVIO_CLIENT_HANDLE)DevIOGetCurrentPID();

			sprintf(achApiricName,"%s%s",pszDevIONameServeur,pChannel->sHeader.aucName);

			DevIOIndexRequest(&sCnx.sHeader, DEVIO_RID_DISCONNECTION, achApiricName);

			// envoyer la demande..
			usErreur  = MbxSendL(achApiricName,
								//pChannel->sHeader.aucName,
								DEVIO_RID_DISCONNECTION,
									&sCnx,sizeof(sCnx), DEVIO_PRIORITY_HIGHT);

			if(usErreur)
			{
				// connecté mais pas trouvé e canal en tant que BAL
				DevIODbSetEquipementStatut("",psPassportEquipment->ulNumEquipment,DEVIO_DISCONNECTION);
				DevIODbSetIoCnxChannel( psPassportEquipment->psEquipment->sHeader.aucName, DEVIO_UNSIGNIFIANT_S );
				//  on n'a pas trouvé le sémaphore d'accès synchrone.
				DevIODbSetChannelStatut("", usNumChannel,DEVIO_SYSTEM_ERROR, sCnx.aucEquipmentCallAddress );

				usErreur = DEVIO_SYSTEM_ERROR ;
			}
		}
		else if ( psPassportEquipment == 0 )
		{
			DevIOLogMsg("DevIODisConnectChannel","ERROR : psPassportEquipment is NULL");
			usErreur = DEVIO_SYSTEM_ERROR;
		}
		else
		{
			DevIOLogMsg("DevIODisConnectChannel","ERROR : psPassportEquipment->psEquipment is NULL");
			usErreur = DEVIO_SYSTEM_ERROR;
		}
	}
	else
	{
		// connecté mais pas de canal 
		DevIODbSetEquipementStatut("",psPassportEquipment->ulNumEquipment,DEVIO_DISCONNECTION);
		DevIODbSetIoCnxChannel( psPassportEquipment->psEquipment->sHeader.aucName, DEVIO_UNSIGNIFIANT_S );
	}

return(usErreur);
}

USHORT DevIODisConnectEquipment(USHORT usRid,_PDEVIO_PASSPORT psPassport,enum e_DEVIO_Access usAcces,
							  _PDEVIO_STATUS psStatut, _PDEVIO_STATE pusObjectState,
							  PSZ pszConnectionName)
{
USHORT usErreur =DEVIO_OK;
DEVIO_SRV_IOCTRL_EQUIPMENT sSrvEquipment;
DEVIO_OBJECT_NUMBER usChannelInterfaceNumber;
UCHAR  achApiricName[LENMNEMO+1];
DEVIO_OBJECT_NUMBER usNumChannel;
HANDLE hDevioSrvSynchrone ; // pour synchronisation avec la réception d'événements.
_PDEVIO_CHANNEL_INTERFACE pChannelInterface;
_PDEVIO_CHANNEL pChannel;	

	DevIOLogMsg("DevIODisConnectEquipment","Disconnect Eq %s (usStateConnection=%s)",
		psPassport->psEquipment->sHeader.aucName,DevIOStatus2Text(psPassport->psEquipment->usStateConnection));

	// on déconnecte un équipement...
	if(psPassport->psEquipmentInterface && 
		(psPassport->psEquipment->usStateConnection == DEVIO_EQUIPMENT_CONNECTION) )
	{
		// On bloque ainsi les périodes
		psPassport->psEquipment->usStateConnection = DEVIO_BUSY;

		// equipement non interne : première étape : on déconecte au niveau de l'interface
		// équipement.
		memset(&sSrvEquipment,0,sizeof(sSrvEquipment));

		// Id dynamique associé à la question pour association avec la réponse.
		//
		sSrvEquipment.sHeader.usClientRid = DevIOGetRid();

		if(psPassport->psEquipment->usChannelNumberInUse != DEVIO_UNSIGNIFIANT)
		{
			usNumChannel = psPassport->psEquipment->usChannelNumberInUse;

			// numéro de l'interface canal associée à la connexion
			usChannelInterfaceNumber = 
				sDevIODb[DEVIO_CHANNEL].sMem.psChannel[usNumChannel].usChannelInterfaceNumber;

			// nom du canal et de l'interface canal
			sprintf(sSrvEquipment.sHeader.aucChannelInterface,"%s%s",
					pszDevIONameServeur,
					sDevIODb[DEVIO_CHANNEL].sMem.psChannel[usNumChannel].sHeader.aucName);
			strcpy(sSrvEquipment.sHeader.aucChannelAddress,
				sDevIODb[DEVIO_CHANNEL].sMem.psChannel[usNumChannel].aucAddress);
		}

		// passport de l'équipement
		sSrvEquipment.sHeader.sPassport = *psPassport ;
		// type d'accès asynchrone.
		sSrvEquipment.sHeader.usAcces = usAcces ;

		sSrvEquipment.sIoCtrl.usClass = DEVIO_DISCNX ;	
			
		switch(usRid)
		{
		case DEVIO_RID_DISCONNECTION:
			sSrvEquipment.sIoCtrl.usFunction = DEVIO_DISCNX;
			break;
		case DEVIO_RID_UNSOLLICITED_DISCONNECTION:
			sSrvEquipment.sIoCtrl.usFunction = DEVIO_DCNX_UNSOLLICITED;
			break;
		}

				
		sSrvEquipment.usNumberOfEquipment = 1 ; // un équipement
		// les statuts seront retournés par l'interface.
		strcpy(sSrvEquipment.sEquipment[0].aucUser, psPassport->psEquipment->aucUser);
		strcpy(sSrvEquipment.sEquipment[0].aucPassword, psPassport->psEquipment->aucPassword);

		if(psPassport->psEquipment->usEquipmentChannelOffset != DEVIO_UNSIGNIFIANT_S)
		{
			DevIOSetSrvEquipment(&sSrvEquipment.sEquipment[0], psPassport->psEquipment, psPassport->psEquipment->aucCallAddress[psPassport->psEquipment->usEquipmentChannelOffset], FALSE);
		}
		else if (psPassport->psEquipment->usEquipmentChannelOffset == DEVIO_UNSIGNIFIANT_S &&
				psPassport->psEquipment->ausChannelNumber[0] == 0 &&
				psPassport->psEquipment->aucCallAddress[0][0] != '\0')

		{
			DevIOSetSrvEquipment(&sSrvEquipment.sEquipment[0], psPassport->psEquipment, psPassport->psEquipment->aucCallAddress[0], FALSE);
		}
		else
		{
			DevIOSetSrvEquipment(&sSrvEquipment.sEquipment[0], psPassport->psEquipment, "", FALSE);
		}

		sSrvEquipment.sHeader.hClientHandle =  (_DEVIO_CLIENT_HANDLE)DevIOGetCurrentPID();

		if(usAcces == DEVIO_SYNCHRONE)
		{
			// initialiser le HANDLE du mutex d'attente synchrone . ce dernier sera
			// positionné par le thread d'attente (EVENT) function 
			// positionner le Mutex
			// créer un sémaphore pour attente blocante du retour synchrone.
			usErreur = DevIOSetSynchronous(&hDevioSrvSynchrone, sSrvEquipment.sHeader.hClientHandle);
			if(usErreur)
			{
				usErreur = DEVIO_SYSTEM_ERROR ;
			}
		}		

		// pour permettre un même nom sur une même machine (multiserveur)
		sprintf(achApiricName,"%s%s",pszDevIONameServeur,
					psPassport->psEquipmentInterface->sHeader.aucName);

		DevIOIndexRequest(&sSrvEquipment.sHeader, DEVIO_RID_EQUIPMENT, achApiricName);

		DevIOLogMsg("DevIODisConnectEquipment","Disconnect IE %s for Eq %s",achApiricName,psPassport->psEquipment->sHeader.aucName);


		// emettre la demande vers l'interface
		usErreur  = MbxSendL(achApiricName, 
							// sPassport.psEquipmentInterface->sHeader.aucName,
									DEVIO_RID_EQUIPMENT,
									&sSrvEquipment,sizeof(sSrvEquipment), 
									DEVIO_PRIORITY_MIDLE_HIGHT);

		// Si l'on est en synchrone...l'attente se fait ici... (le déblocage sera effectif après :
		// - déconnection équipement (si d'autres équipements sont sur le canal)
		// - déconnection du canal (si c'était le dernier équipement connecté sur le canal)
		//
		if(usAcces == DEVIO_SYNCHRONE)
		{
			// se placer en attente du retour mutex
			// !!!!! normalement on pourra utiliser ulTimeAttenteReponse pour
			// rendre non blocantes les applications en cas de problèmes...
			usErreur = DevIOWaitSynchronous(hDevioSrvSynchrone, SEM_INDEFINITE_WAIT);
		}
	}
	else if(psPassport->psEquipment->usStateConnection == DEVIO_BUSY)
	{
		DevIOLogMsg("DevIODisConnectEquipment 3", "DevIODisConnectChannel for Eq %s BUSY", psPassport->psEquipment->sHeader.aucName);
		usErreur = DEVIO_BUSY;

		if (usRid == DEVIO_RID_UNSOLLICITED_DISCONNECTION)
		{
			// Perte du canal pendant la connexion
			//  Problème : on a perdu la requête originale
			DEVIO_SRV_CNX sCnx;
			_PDEVIO_CHANNEL pChannel;
			PCHAR pchCallAddress;

			memset(&sCnx, 0 ,sizeof(sCnx));
			sCnx.sHeader.sPassport.ulNumChannel = psPassport->psEquipment->usChannelNumberInUse;

			pChannel = &(sDevIODb[DEVIO_CHANNEL].sMem.psChannel[sCnx.sHeader.sPassport.ulNumChannel]);
			strcpy(sCnx.sHeader.aucChannelInterface, pChannel->sHeader.aucName);
			sCnx.sHeader.sStatus.usChannel = DEVIO_TASK_STOP;
			sCnx.sHeader.sPassport.ulNumEquipment = psPassport->ulNumEquipment;
			sCnx.sHeader.sPassport.psEquipment = psPassport->psEquipment;
			sCnx.sHeader.usAcces = DEVIO_ASYNCHRONE;

			sCnx.sChannel.sHeader.hHandle = pChannel->sHeader.hHandle;

			if (psPassport->psEquipment->usEquipmentChannelOffset < DEVIO_MAX_CHANNEL_EQ)
			{
				pchCallAddress = &psPassport->psEquipment->aucCallAddress[psPassport->psEquipment->usEquipmentChannelOffset][0];
				strcpy( sCnx.aucEquipmentCallAddress, pchCallAddress );
			}
			else
				strcpy( sCnx.aucEquipmentCallAddress, "" );
			sCnx.usRetryNumber = 0;
			sCnx.usNbAvailable = 1;

			DevIOServerEventCnx( "", &sCnx, DEVIO_RID_CONNECTION, FALSE );
		}
	}
	else if( psPassport->psEquipment->usChannelNumberInUse != DEVIO_UNSIGNIFIANT &&
			( psDevIoChannelCnx[psPassport->psEquipment->usChannelNumberInUse].usNumberOfEquipementsConnected == 0 ||
				DevioGetNumberOfConnectedEquipmentsOn(psPassport->psEquipment->usChannelNumberInUse) == 0 ) )
	{
		DevIOLogMsg("DevIODisConnectEquipment 1","DevIODisConnectChannel for Eq %s (%u ?= 0)",psPassport->psEquipment->sHeader.aucName,
			psDevIoChannelCnx[psPassport->psEquipment->usChannelNumberInUse].usNumberOfEquipementsConnected);
		
		psDevIoChannelCnx[psPassport->psEquipment->usChannelNumberInUse].usNumberOfEquipementsConnected = 0;

		pChannel = &(sDevIODb[DEVIO_CHANNEL].sMem.psChannel[psPassport->psEquipment->usChannelNumberInUse]);
		pChannelInterface = &(sDevIODb[DEVIO_CHANNEL_INTERFACE].sMem.psChannelInterface[pChannel->usChannelInterfaceNumber]);
		// l'équipement n'est pas connecté au sens du protocole et plus d'équipements connectés
		// au sens de l'IE, sur ce canal...
		// => on déconnecte le canal.. : on lui redonne :
		
		// 1) le passport de l'équipement à l'origine
		// de la "connexion physique" (Première connexion équipement sur le canal)
		// si cet équipement avait été connecté (Attention à ETHERNET ou l'équipement SERVEUR peut-être 
		// en état PROCESS sans être connecté...
		DevIOGetPassport(DEVIO_NO_NAME,psDevIoChannelCnx[psPassport->psEquipment->usChannelNumberInUse].sPassportEquipmentFirstCnx.sId.hObjectHandle,
				&(psDevIoChannelCnx[psPassport->psEquipment->usChannelNumberInUse].sPassportEquipmentFirstCnx));
		if((pChannelInterface->usType != DEVIO_LNK_ETHERNET)&&(psDevIoChannelCnx[psPassport->psEquipment->usChannelNumberInUse].sPassportEquipmentFirstCnx.psEquipment))
		{
			DevIODisConnectChannel(&psDevIoChannelCnx[psPassport->psEquipment->usChannelNumberInUse].sPassportEquipmentFirstCnx,
					psPassport->psEquipment->usChannelNumberInUse, DEVIO_ASYNCHRONE, FALSE, NULL);
		}
		// 2) le passport de l'équipement courant..
		else
		{
			DevIODisConnectChannel(psPassport, psPassport->psEquipment->usChannelNumberInUse, DEVIO_ASYNCHRONE, FALSE, NULL);
		}
	}
	else
	{
		DevIOLogMsg("DevIODisConnectEquipment 2","DevIODbSetEquipementStatut Eq %s,DEVIO_EQUIPMENT_DISCONNECTION  usChannelNumberInUse=%u",
							psPassport->psEquipment->sHeader.aucName,psPassport->psEquipment->usChannelNumberInUse);

		// pas de protocole ou équipement déconnecté au sens du protocole.. : déconnexion de l'IE implicite
		DevIODbSetEquipementStatut("",psPassport->ulNumEquipment,DEVIO_EQUIPMENT_DISCONNECTION);
		DevIODbSetIoCnxChannel( psPassport->psEquipment->sHeader.aucName, DEVIO_UNSIGNIFIANT_S );

		if(psPassport->psEquipment->usChannelNumberInUse == DEVIO_UNSIGNIFIANT)
		{
			// pas d'interface canal => déconnexion physqiue implicite.
			DevIODbSetEquipementStatut2("",psPassport->ulNumEquipment,DEVIO_DISCONNECTION,TRUE);
		}
	}


	if(psStatut)
	{
		// Statut de la carte
		psStatut->usBoard = psPassport->psBoard->sHeader.usStatus;

		if(psPassport->psChannel)
		{
			// Statut du canal
			psStatut->usChannel = psPassport->psChannel->sHeader.usStatus ;
		}
		// Statut de l'interface de l'équipement
		if(psPassport->psEquipmentInterface)
			psStatut->usEquipmentInterface = 
						psPassport->psEquipmentInterface->sHeader.usStatus ;

		psStatut->usEquipment = psPassport->psEquipment->sHeader.usStatus ;
	}

	if(pusObjectState)
		*pusObjectState = psPassport->psEquipment->sHeader.usStatus ;

return(usErreur);
}

DEVIO_API USHORT DevIODisconnect2(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
								enum e_DEVIO_Access usAcces,
								  _PDEVIO_STATUS psStatus,_PDEVIO_STATE pusObjectState,
								  _PDEVIO_TIME psTime,_PDEVIO_ID psDevIOId,PSZ pszConnectionName)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED ;
_DEVIO_PASSPORT sPassport ;

	// par défaut : les statuts sont insignifints
	DevIOUnsignifiant(psStatus,NULL,NULL);

	// on demande la CONNECTION d'un équipement.
	if(!sDevIOClient.bStop)
	{
		// récupérer tous les adress DB liées à cette donnée et son
		// identité (Handle, type, num...
		usErreur = DevIOGetPassport(pszName,hDevIOHandle,&sPassport) ;

		if(usErreur != DEVIO_NOT_FOUND)
		{
			if(psDevIOId)
			{
				// retourner les informations
				*psDevIOId = sPassport.sId ;  
			}
		
			switch(sPassport.sId.usObjectType)
			{
			case DEVIO_EQUIPMENT:
				// on demande la déconnection d'un équipement.
				// l'équipement est-il rattaché à une interface équipement (il peut être interne..)
				if(sPassport.ulNumEquipmentInterface != DEVIO_UNSIGNIFIANT)
				{

					DevIOLogMsg("DevIODisconnect2","Disconnect %s ",sPassport.sId.aucName);

					usErreur = DevIODisConnectEquipment(DEVIO_RID_DISCONNECTION,&sPassport,usAcces,
										psStatus,pusObjectState,pszConnectionName);		
				}
				else
				{
					// on déconnecte en interne
					strcpy(pszConnectionName,DEVIO_INTERNAL_OBJECT_NAME);
					// indiquer  la connection.
					// d'abord physique
					DevIODbSetEquipementStatut("",sPassport.ulNumEquipment,DEVIO_EQUIPMENT_DISCONNECTION);
					DevIODbSetIoCnxChannel( sPassport.psEquipment->sHeader.aucName, DEVIO_UNSIGNIFIANT_S );
					// puis protocole
					DevIODbSetEquipementStatut("",sPassport.ulNumEquipment,DEVIO_DISCONNECTION);
					// on met à jour le status, l'heure...pour retour de la fonction
					DevIOSetStatusInternalEquipment(DEVIO_DISCONNECTION,psStatus ,pusObjectState,psTime);
				}

				break ;
			default :
				// type d'object incorrect.
				usErreur = DEVIO_BAD_PARAMETERS ;
				break;
			}

		}
		else
		{
			if(pusObjectState)
				*pusObjectState = usErreur ;
		}
	}
return(usErreur);
}


VOID DevIODisconnectAllEqForIC(DEVIO_OBJECT_NUMBER usInterfaceChannelNumber)
{
DEVIO_OBJECT_NUMBER usCmp;
_PDEVIO_EQUIPMENT psEquipment;
_DEVIO_PASSPORT sEquipmentPassport;	

	// on raccroche tous les équipements connectés à une IC qui vient de "tomber"
	for(usCmp = 0 ; usCmp < sDevIODb[DEVIO_EQUIPMENT].ulNumber ; usCmp++)
	{
		psEquipment = &sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usCmp];

		// obtenir le passport de l'équipement
		DevIOGetPassport(DEVIO_NO_NAME,	psEquipment->sHeader.hHandle,&sEquipmentPassport);	

		if(psEquipment->usChannelNumberInUse == usInterfaceChannelNumber)
		{
			// l'équipement était connecté sur ce canal...
			// Il faut le raccrocher au sens du protocole...
			// on déconnecte du protocole..
			DevIODisConnectEquipment(DEVIO_RID_UNSOLLICITED_DISCONNECTION,
									&sEquipmentPassport,DEVIO_ASYNCHRONE, NULL,NULL,NULL);
		}
	}
}


VOID DevIODisconnectAllEqForIE(DEVIO_OBJECT_NUMBER usInterfaceEquipmentNumber)
{
DEVIO_OBJECT_NUMBER usCmp;
_PDEVIO_EQUIPMENT psEquipment;
_DEVIO_PASSPORT sPassport;
_PDEVIO_CHANNEL_INTERFACE pChannelInterface;
_PDEVIO_CHANNEL pChannel;	

	// on raccroche tous les équipements pilotés par une IE car l'IE vient de "tomber"
	for(usCmp = 0 ; usCmp < sDevIODb[DEVIO_EQUIPMENT].ulNumber ; usCmp++)
	{
		psEquipment = &sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usCmp];

		if(psEquipment->ulEquipmentInterfaceNumber == usInterfaceEquipmentNumber)
		{
			// obtenir le passport de l'équipement
			DevIOGetPassport(DEVIO_NO_NAME,	psEquipment->sHeader.hHandle,&sPassport);	

			if(psEquipment->usChannelNumberInUse != DEVIO_UNSIGNIFIANT)
			{

				pChannel = &(sDevIODb[DEVIO_CHANNEL].sMem.psChannel[psEquipment->usChannelNumberInUse]);
				pChannelInterface = &(sDevIODb[DEVIO_CHANNEL_INTERFACE].sMem.psChannelInterface[pChannel->usChannelInterfaceNumber]);

				DevIOGetPassport(DEVIO_NO_NAME,psDevIoChannelCnx[psEquipment->usChannelNumberInUse].sPassportEquipmentFirstCnx.sId.hObjectHandle,
									&(psDevIoChannelCnx[psEquipment->usChannelNumberInUse].sPassportEquipmentFirstCnx));
				if((pChannelInterface->usType != DEVIO_LNK_ETHERNET) && (psDevIoChannelCnx[psEquipment->usChannelNumberInUse].sPassportEquipmentFirstCnx.psEquipment))
				{
					DevIODisConnectChannel(&psDevIoChannelCnx[psEquipment->usChannelNumberInUse].sPassportEquipmentFirstCnx,
											psEquipment->usChannelNumberInUse, DEVIO_ASYNCHRONE, FALSE, NULL);
				}
				// 2) le passport de l'équipement courant..
				else
				{
					DevIODisConnectChannel(&sPassport, psEquipment->usChannelNumberInUse, DEVIO_ASYNCHRONE, FALSE, NULL);
				}

				// indiquer  la déconnection.
				// d'abord physique
				DevIODbSetEquipementStatut("",sPassport.ulNumEquipment,DEVIO_EQUIPMENT_DISCONNECTION);
				DevIODbSetIoCnxChannel( sPassport.psEquipment->sHeader.aucName, DEVIO_UNSIGNIFIANT_S );
			}

			if(psEquipment->usChannelNumberInUse != DEVIO_UNSIGNIFIANT ||
				psEquipment->ausChannelNumber[0] == 0)
			{
				DevIODbSetCnxInfoEq(sPassport.psEquipment->sHeader.aucName,
						DEVIO_CNX_STATE_OUT,FALSE);
				DevIODbSetCnxInfoEq(sPassport.psEquipment->sHeader.aucName,
						DEVIO_CNX_STATE_IN,FALSE);
				DevIODbSetCnxInfoEq(sPassport.psEquipment->sHeader.aucName,
						DEVIO_CNX_STATE,FALSE);
				DevIODbSetCnxInfoEq(sPassport.psEquipment->sHeader.aucName,
									DEVIO_CNX_COMMAND,FALSE);

				DevIORemoveAllEvents(&sPassport.psEquipmentInterface->pPeriodicAcces,
									sPassport.ulNumEquipment,
									TRUE);

				// puis protocole
				DevIODbSetEquipementStatut("",sPassport.ulNumEquipment,DEVIO_DISCONNECTION);
				DevIODbSetEqChannelStatut("",sPassport.ulNumEquipment,DEVIO_DISCONNECTION);
			}
		}
	}

	DevIOResetPeriodicPendingAllIE(usInterfaceEquipmentNumber);
}

VOID DevIODisconnectAllEq(VOID)
{
DEVIO_OBJECT_NUMBER usCmp;
_PDEVIO_EQUIPMENT psEquipment;
_DEVIO_STATUS	sStatus;
_DEVIO_STATE	usObjectState;
_DEVIO_TIME		sTime;
_DEVIO_ID		sDevIOId;
CHAR			achConnectionName[DEVIO_LEN_OBJECT_NAME+1];
	
	// on raccroche tous les équipements
	for(usCmp = 0 ; usCmp < sDevIODb[DEVIO_EQUIPMENT].ulNumber ; usCmp++)
	{
		psEquipment = &sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usCmp];

		DevIODisconnect2(psEquipment->sHeader.aucName,psEquipment->sHeader.hHandle,
									DEVIO_ASYNCHRONE,&sStatus,&usObjectState,
									&sTime,&sDevIOId,achConnectionName);		
	}
}

DEVIO_API USHORT DevIODisconnect(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
								enum e_DEVIO_Access usAcces,
								  _PDEVIO_STATUS psStatus,_PDEVIO_STATE pusObjectState,
								  _PDEVIO_TIME psTime,_PDEVIO_ID psDevIOId,PSZ pszConnectionName)
{
USHORT usErreur;
DEVIO_OBJECT_NUMBER usCmp;

	usErreur = DevIoDBLock("DevIODisconnect");

	if(!usErreur)
	{
		// ED le 24/4/2009 Par sécurité, la base ayant pu évoluer...on recale le tableau des connexion en court..
		// pour chaque canal, le passport des équipements connectés est mémorisés dans un tableau. On en profite pour les recaler
		// car ils vont être manipulés lors des connexions déconnections à venir
		for(usCmp = 0 ; usCmp < sDevIODb[DEVIO_CHANNEL].ulNumber ; usCmp++)
		{
			if(psDevIoChannelCnx[usCmp].usNumberOfEquipementsConnected)
			{
				DevIOGetPassport(DEVIO_NO_NAME,psDevIoChannelCnx[usCmp].sPassportEquipmentFirstCnx.sId.hObjectHandle,
												&(psDevIoChannelCnx[usCmp].sPassportEquipmentFirstCnx));
			}
		}


		usErreur = DevIODisconnect2( pszName,	hDevIOHandle,
								 usAcces, psStatus, pusObjectState, psTime, psDevIOId, pszConnectionName);
	
		DevIoDBUnLock("DevIODisconnect");
	}

return(usErreur);
}

#endif

