/******************************************************************************/
//
// NOM DU FICHIER: status.c
//								
//   COMMENTAIRES:				
//
//   Fichier de mise à jour des status
//	
//
//   COMPILATION :	
//					
//   LIBRAIRIE   :	
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette -    E.DECKE			06/06/2003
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

USHORT DevIOServerEventStatus(UCHAR aucName[],PDEVIO_SRV_STATUS psReqStatus)
{
_DEVIO_ID sDevIOId;
USHORT usErreur;
	// retrouver le Handle dans le dico
	usErreur = DevIOGetIdentity(NULL,
								psReqStatus->sObjectId.hObjectHandle,&sDevIOId);


	if(!usErreur && sDevIOId.usObjectType == psReqStatus->sObjectId.usObjectType)
	{
		switch(psReqStatus->sObjectId.usObjectType)
		{
		case DEVIO_BOARD :

			DevIODbSetBoardStatut(sDevIOId.aucName,
										sDevIOId.ulObjectNumber,
										psReqStatus->sStatus.usBoard);

			break;
		case DEVIO_CHANNEL_INTERFACE :
			DevIODbSetChannelInterfaceStatut(sDevIOId.aucName,
										sDevIOId.ulObjectNumber,
										psReqStatus->sStatus.usBoard);
			break;
		case DEVIO_CHANNEL :
			DevIODbSetChannelStatut(sDevIOId.aucName,
									sDevIOId.ulObjectNumber,
									psReqStatus->sStatus.usChannel, psReqStatus->aucEquipmentCallAddress);

			break;
		case DEVIO_EQUIPMENT_INTERFACE :
			DevIODbSetInterfaceEqStatut(sDevIOId.aucName,
							sDevIOId.ulObjectNumber,
							psReqStatus->sStatus.usEquipmentInterface);

			break;
		case DEVIO_EQUIPMENT :
			DevIODbSetEquipementStatut(sDevIOId.aucName,
							sDevIOId.ulObjectNumber,
							psReqStatus->sStatus.usEquipment);
			// Faire suivre un ventuel ETAT sur toutes les entités liées à l'équipement
			if(psReqStatus->bHeritage == TRUE)
			{
				DevIODbEquipmentHeritage(sDevIOId.aucName,sDevIOId.ulObjectNumber,psReqStatus->usHeritageState);
			}
			break;
		}
	}
	else
	{
		DevIOLogMsg( "DevIOServerEventStatus", "Error <%s> or type discrepancy <%s> vs <%s>",
			DevIOStatus2Text( usErreur ),
			DevIOObjectType2Text( sDevIOId.usObjectType ),
			DevIOObjectType2Text( psReqStatus->sObjectId.usObjectType ) );
	}

return usErreur;
}

