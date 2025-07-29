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
/** FILE NAME: DEVIOIESimulatorCnxDcnx.c					V1.O			 **/	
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

#include "DevIO.h"
#include "DevIOKit.h"

#include "servren.h"
#include "serv.h"
#include "os2like.h"	// include propre au fonction système pour portage

#include "DevIOIESimulator.h"


DEVIO_SIMULATOR_CONTEXT_CHANNEL	sChannelContext[DEVIO_SIMULATOR_MAX_CHANNEL]; // context de communication par Canal

// retourne l'adresse d'une structure de contexte de communication d'un canal en fonction
// de son nom d'interface et de sons adresse
PDEVIO_SIMULATOR_CONTEXT_CHANNEL DevIOSimulatorGetContextChannel(PSZ pszChannelInterfaceName,PSZ pszChannelAddress)
{
PDEVIO_SIMULATOR_CONTEXT_CHANNEL psContextChannel= NULL ;
USHORT usCmpCanal;

	for(usCmpCanal = 0 ; usCmpCanal < DEVIO_SIMULATOR_MAX_CHANNEL ; usCmpCanal++)
	{
		if((stricmp(sChannelContext[usCmpCanal].aucChannelInterface,
					   pszChannelInterfaceName) == 0 ) &&
				(stricmp(sChannelContext[usCmpCanal].aucChannelAddress,
					   pszChannelAddress) == 0 ) )
			{
				psContextChannel = &sChannelContext[usCmpCanal];
				break;
			}
	}

return(psContextChannel);
}


USHORT DevIOSimulatorStartEquipementOnChannel(PDEVIO_SRV_IOCTRL_EQUIPMENT psRequest)
{
USHORT usErreur = DEVIO_OK ;
USHORT usCmpCanal;
USHORT usIndiceLibre  = DEVIO_SIMULATOR_MAX_CHANNEL;
USHORT  usCmp;
UCHAR   aucSemDevIOSimulator[MAX_PATH+1];

	// un équipement connecté sur un canal : on le mémorise
	
	for(usCmp = 0 ; usCmp < psRequest->usNumberOfEquipment ; usCmp++)
	{
		memset(&psRequest->sEquipment[usCmp].sStatus,0,sizeof(psRequest->sEquipment[usCmp].sStatus) ) ;

		// il faut retrouver le canal dans la structure de contexte
		for(usCmpCanal = 0 ; usCmpCanal < DEVIO_SIMULATOR_MAX_CHANNEL ; usCmpCanal++)
		{
			if((stricmp(sChannelContext[usCmpCanal].aucChannelInterface,
					   psRequest->sHeader.aucChannelInterface) == 0 ) &&
				(stricmp(sChannelContext[usCmpCanal].aucChannelAddress,
					   psRequest->sHeader.aucChannelAddress) == 0 ) )
			{
				break;
			}
			else if((stricmp(sChannelContext[usCmpCanal].aucChannelInterface,"") == 0 ) &&
					(stricmp(sChannelContext[usCmpCanal].aucChannelAddress,  "") == 0 ) && 
					(usIndiceLibre == DEVIO_SIMULATOR_MAX_CHANNEL) )

			{
				// une place de libre dans le contexte : on l'utilisera si le canal n'a pas
				// encore était déclaré
				usIndiceLibre = usCmpCanal ;
			}
		}

		if(usCmpCanal == DEVIO_SIMULATOR_MAX_CHANNEL)
		{
			// le canal n'a pas été encore utilisé.
			// on utilise si existante une place libre
			if(usIndiceLibre != DEVIO_SIMULATOR_MAX_CHANNEL)
			{
				usCmpCanal = usIndiceLibre;		
			}
			else
			{
				// plus de place
				usErreur = DEVIO_TOO_SMALL ;
			}
		}

		if(usCmpCanal != DEVIO_SIMULATOR_MAX_CHANNEL)
		{
			// on enregistre le canalinterface pour le dialogue
			strcpy(sChannelContext[usCmpCanal].aucChannelInterface,
								psRequest->sHeader.aucChannelInterface);

			// canal pour le dialogue pour le dialogue
			strcpy(sChannelContext[usCmpCanal].aucChannelAddress,
				psRequest->sHeader.aucChannelAddress);

			if(!sChannelContext[usCmpCanal].hSemSynchroSendReceive)
			{
				// premire utilisation du canal = ressources

				// sémaphore entre thread reception, fonction send et handler timer
				sprintf(aucSemDevIOSimulator,"_%s%02u",SEM_SIMULATOR,usCmpCanal);

				usErreur = DosCreateSem(CSEM_PRIVATE,
								&sChannelContext[usCmpCanal].hSemSynchroSendReceive,
								aucSemDevIOSimulator); 

				if(!usErreur)
				{
					DosSemClear(sChannelContext[usCmpCanal].hSemSynchroSendReceive);	

					// créer un TIMER utile au controle de flux de la réception des trames
					usErreur = DevIOTimerAlloc(DevIOSimulatorHandlerTimerFluxRecept, // fonction appelée sur expiration
								&sChannelContext[usCmpCanal].usIdxTimerFluxRecept, // numéro de timer alloué
								SIMULATOR_RESOLUTION_TIMER,
								&sChannelContext[usCmpCanal]); // context rappelé lors de l'appel à DevIOSimulatorHandlerTimer
				}
			}
		}
		else
		{
			// adresse invalide
			usErreur = DEVIO_BAD_CONFIG ;
		}
	
		// mettre à jour le status
		psRequest->sEquipment[usCmp].sStatus.iFreeCodification = (INT)usErreur;

		if(!usErreur)
		{
			psRequest->sEquipment[usCmp].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION ;
		}
		else
		{
			psRequest->sEquipment[usCmp].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION ;
		}
	}

return(usErreur);
}


USHORT DevIOSimulatorConnection(PDEVIO_SRV_IOCTRL_EQUIPMENT psReqEquipment)
{
USHORT usErreur = DEVIO_OK ;
USHORT usCmp;

	for(usCmp = 0 ; usCmp < psReqEquipment->usNumberOfEquipment ; usCmp++)
	{
		DevIOScreenMsg(DEVIO_SCR_BLUE,"Connect equipement <%s>",psReqEquipment->sEquipment[usCmp].aucAddress);
		psReqEquipment->sEquipment[usCmp].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;

		DevIOSimulatorStartEquipementOnChannel(psReqEquipment);
	}

	psReqEquipment->sHeader.sStatus.usBoard = DEVIO_OK ;
	psReqEquipment->sHeader.sStatus.usEquipmentInterface = DEVIO_OK ;

return(usErreur);
}

USHORT DevIOSimulatorDisconnection(PDEVIO_SRV_IOCTRL_EQUIPMENT psReqEquipment)
{
USHORT usErreur = DEVIO_OK ;

USHORT usCmp;

	for(usCmp = 0 ; usCmp < psReqEquipment->usNumberOfEquipment ; usCmp++)
	{
		DevIOScreenMsg(DEVIO_SCR_BLUE,"Disconnect equipement <%s>",psReqEquipment->sEquipment[usCmp].aucAddress);
	}

	psReqEquipment->sHeader.sStatus.usBoard = DEVIO_OK ;
	psReqEquipment->sHeader.sStatus.usEquipmentInterface = DEVIO_OK ;

return(usErreur);
}

