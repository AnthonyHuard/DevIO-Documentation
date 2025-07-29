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
/** FILE NAME: DEVIOIESCXIMain.c					V1.O					 **/	
/**																		     **/
/**   COMMENTS:															     **/
/**																		     **/
/**   Interface d'échange SCXI. Cette interface permet le dialogue avec des  **/
/**	  modules SCXI de National Instruments.									 **/
/**																			 **/
/**		Serveur DevIO														 **/
/**		-------------------------------									     **/
/**		IE DevIO : DevIOIESCXI.exe + SCXI_DLL_C.dll							 **/
/**		-------------------------------										 **/
/**		IC DevIO : DevIOICNull.exe											 **/
/**																			 **/
/**																		     **/
/**   REFERENCES  :														     **/
/**																		     **/
/** (c) Technilog - Gif Sur Yvette -							2006		 **/
/**--------------------------------------------------------------------------**/																	
/**	Historicals Informations :												 **/
/**	17/03/2006	Création													 **/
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

#include "DevIO.h"
#include "DevIOKit.h"

#include "DevIOIESCXIGlobal.h"


SCXI_GLOBAL_INFOS G_sCtx ;		// context global de fonctionnement

// Version de l'IE Null
PSZ pszVersion = "Technilog - DevIOIESCXI V1.00";



USHORT	DevIOSetup(USHORT usRid, PDEVIO_SRV_INIT_INTERFACE_EQ psSetup)
{
	USHORT	usErreur = DEVIO_OK;
	DWORD	dwThreadID;


	G_sCtx.bScreen = psSetup->sEquipmentInterface.bScreen ; // debug ecran ?

	// initialisation des statuts en retour
	memset(&psSetup->sHeader.sStatus,DEVIO_OK,sizeof(psSetup->sHeader.sStatus));

	// mémoriser le chemin pour les descriptions
	strcpy(G_sCtx.aucDataBase,psSetup->pszDataBase);
	DevIOSetDataBasePath(psSetup->pszDataBase);

 	DevIOScreenMsg(DEVIO_SCR_BLUE,"\n Emplacement Base : <%s> \n",
							psSetup->pszDataBase
				  );


	// Mutex de protection sur les lectures/ecritures 
	if(DevIOMutexOpen(SCXI_PROTECTION_IO_MUTEX_NAME, TRUE, &G_sCtx.hMutexIO))
	{
		// Il n'existe pas, il faut le créer
		usErreur =  DevIOMutexCreate(SCXI_PROTECTION_IO_MUTEX_NAME, TRUE, &G_sCtx.hMutexIO);
	}

	if(!usErreur)
	{
		// Création des tables locales
		usErreur = DevIOSCXILoadDataBase();
 		DevIOScreenMsg(DEVIO_SCR_BLUE,"\n Chargement de la base ON\n");
	}

	if(!usErreur)
	{
		G_sCtx.hAutoReadThread = CreateThread((LPSECURITY_ATTRIBUTES)NULL,
											  0, 
											  (LPTHREAD_START_ROUTINE)DevIOSCXIReadThread,
											  NULL, // paramètres du thread
											  0,
											  &dwThreadID );


		if(G_sCtx.usNumDeviceDMM!=0)
		{
			// Il y a une carte multimètre (DMM) pour les RTD
			G_sCtx.hAutoReadThreadRTD = CreateThread((LPSECURITY_ATTRIBUTES)NULL,
												  0, 
												  (LPTHREAD_START_ROUTINE)DevIOSCXIReadThreadRTD,
												  NULL, // paramètres du thread
												  0,
												  &dwThreadID );
		}
	}
	else
	{
 		DevIOScreenMsg(DEVIO_SCR_RED,"\n Erreur au chargement de la base \n");
	}

	return(usErreur);
}


USHORT DevIOSCXIEquipment(USHORT usRid, USHORT usLength, USHORT usPriority, 
						  PDEVIO_SRV_IOCTRL_EQUIPMENT pReqEquipment)
{
	USHORT usErreur = DEVIO_OK ;
	USHORT usIndEq;

	switch(pReqEquipment->sIoCtrl.usClass)
	{
	case DEVIO_CNX :
		// Recherche de l'indice de l'équipement dans la base locale
		if(!DevIOSCXISearchEq(pReqEquipment->sEquipment[0].hHandle, &usIndEq))
		{
			if(G_sCtx.psEqList[usIndEq].usStatus = DEVIO_EQUIPMENT_DISCONNECTION)
			{
				// Un équipement de connecté en plus
				G_sCtx.usNbEqConnected++;
			}

			// On considère l'équipement comme connecté
			pReqEquipment->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
			G_sCtx.psEqList[usIndEq].usStatus = DEVIO_EQUIPMENT_CONNECTION;

			// On démarre les lectures automatiques
			if(G_sCtx.bAuto)
			{
				G_sCtx.psEqList[usIndEq].bCycle = TRUE;
			}
			
		}
		else
		{
			// On considère l'équipement comme déconnecté
			pReqEquipment->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;

 			DevIOScreenMsg(DEVIO_SCR_RED,"\n Equipement H<%ld> inconnu \n",
									pReqEquipment->sEquipment[0].hHandle
						  );
		}
		break;
	case DEVIO_DISCNX :
		// Recherche de l'indice de l'équipement dans la base locale
		if(!DevIOSCXISearchEq(pReqEquipment->sEquipment[0].hHandle, &usIndEq))
		{
			if(G_sCtx.psEqList[usIndEq].usStatus = DEVIO_EQUIPMENT_CONNECTION)
			{
				// Un équipement de connecté en moins
				G_sCtx.usNbEqConnected--;
			}

			// On arrête les lectures automatiques
			G_sCtx.psEqList[usIndEq].bCycle = FALSE;

			G_sCtx.psEqList[usIndEq].usStatus = DEVIO_EQUIPMENT_DISCONNECTION;

 			DevIOScreenMsg(DEVIO_SCR_RED,"\n Equipement H<%ld> inconnu \n",
									pReqEquipment->sEquipment[0].hHandle
						  );
		}
		// On considère toujours l'équipement comme déconnecté
		pReqEquipment->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		break;
	default:
		usErreur = DEVIO_NOT_SUPPORTED;
		break;
	}
	return(usErreur);
}




USHORT DevIOReadData(USHORT usRid, USHORT usLength, USHORT usPriority,
					 PDEVIO_SRV_READ pReadData)
{
	USHORT usErreur = DEVIO_OK;

	// appeler le service en demande de lecture 
	usErreur = DevIOSCXIReadData( usRid, usLength,usPriority,pReadData) ;

	// initialisation des statuts en retour

return(usErreur);
}

USHORT DevIOWriteData(USHORT usRid, USHORT usLength, USHORT usPriority,
					  PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur = DEVIO_OK;

	usErreur = DevIOSCXIWriteData( usRid, usLength,usPriority,pWriteData) ;

	return(usErreur);
}


VOID main(INT Argc,CHAR *Argv[] )
{
	USHORT usCmp =0 ;
	USHORT usError = DEVIO_BAD_PARAMETERS;		// par défaut : simul pas d'arguments
	UCHAR  pszSource[DEVIO_NAME_LAYER+1];	// émetteur de la requête
	USHORT usRid;							// identifiant de la requête.
	USHORT usLength;						// longueur de la requête
	USHORT usPriority;						// priorité de la requête
	ULONG  ulId	;							// Identifiant unique de la requete.	
	PVOID  pRequest;						// pointeur sur les requêtes reçues.




	// l'interface est lancée par le serveur DevIO, après le DevIOStart du premier
	// client (qui est généralement le serveur OPC/DDE).

	DevIOScreenSet(TRUE); // à l'init on force l'affichage mode DEBUG...

	//
	memset(&G_sCtx,0,sizeof(G_sCtx));

	// Par défaut, on est en mode automatique (scrutation cyclique des entrées)
	G_sCtx.bAuto = TRUE;

	// Par défaut, on attend 10 secondes avant de démarrer les cycles après une connexion
	G_sCtx.ulDelayStartCycle = 10000;

	// Par défaut, on considère qu'il n'y a pas de carte multimètre (DMM) réservé aux RTD
	G_sCtx.usNumDeviceDMM = 0;

	// Par défaut, les RTD sont en 4 fils (utile seulement si DMM)
	G_sCtx.usWireModeRTD = 4;

	// Par défaut, il y a un seule module RTD (utile seulement si DMM)
	G_sCtx.usNbModuleRTD = 1;

	// Par défaut, le châssis réservé aux RTD est le 2
	G_sCtx.usNumScRTD = 2;

	// Par défaut, la source trigger pour les RTD est à l'emplacement 2 (utile seulement si DMM)
	G_sCtx.usNumTriggerSourceRTD = 2;

	//Par défaut le numéro du premier module (le numéro le plus petit) pour les RTD est 1
	G_sCtx.usNumFirstModuleRTD = 1;

	while(usCmp < Argc)
	{
		if(stricmp(Argv[usCmp],"-SERVER")==0)
		{
			// les interfaces reçoivent en argument le nom du serveur
			// Ce nom doit être mémorisé.
			strcpy(G_sCtx.aucServerName,Argv[usCmp+1]);
			usCmp += 1 ;
		}

		if(stricmp(Argv[usCmp],"-NAME")==0)
		{
			// les interfaces reçoivent en argument leur nom (spécifié dans la DB
			// en configuration par l'utilisateur).
			// Ce nom doit être mémorisé.
			strcpy(G_sCtx.aucInternalName,Argv[usCmp+1]);

			// il faut s'enregistre dans DEVIO.
			usError = DevIOOpen(G_sCtx.aucInternalName,G_sCtx.aucServerName);

			usCmp += 1 ;
		}

		if(stricmp(Argv[usCmp],"-HANDLE")==0)
		{
			// les interfaces reçoivent en argument leur handle, pour information
			// Mémorisation facultative
			G_sCtx.hIEHandle = atoi(Argv[usCmp+1]);
			usCmp += 1 ;
		}

		if(stricmp(Argv[usCmp],"-NUMBER")==0)
		{
			// les interfaces reçoivent en argument leur indexe dans le type 
			// DEVIO_EQUIPMENT_INTERFACE. Pour information: mémorisation facultative
			G_sCtx.usID = atoi(Argv[usCmp+1]);
			usCmp += 1 ;
		}

		if(stricmp(Argv[usCmp],"-AUTO")==0)
		{
			// Mode AUTO : si oui, on scrute cycliquement les entrée
			if(atoi(Argv[usCmp+1]) == 0)
			{
				G_sCtx.bAuto = FALSE;
			}
			else
			{
				G_sCtx.bAuto = TRUE;
			}
			usCmp += 1 ;
		}

		if(stricmp(Argv[usCmp],"-DELAY")==0)
		{
			G_sCtx.ulDelayStartCycle = atoi(Argv[usCmp+1]);
			usCmp += 1 ;
		}

		if(stricmp(Argv[usCmp],"-DEV_DMM")==0)
		{
			// Numéro du device pour le multimètre (DMM) qui sert à la mesure des RTD
			G_sCtx.usNumDeviceDMM = atoi(Argv[usCmp+1]);
			usCmp += 1 ;
		}

		if(stricmp(Argv[usCmp],"-RTD_WIRE")==0)
		{
			// Nombre de fils pour les RTD (utile si DMM)
			G_sCtx.usWireModeRTD = atoi(Argv[usCmp+1]);
			usCmp += 1 ;
		}

		if(stricmp(Argv[usCmp],"-RTD_MODULES")==0)
		{
			// Nombre de module pour les RTD (utile si DMM)
			G_sCtx.usNbModuleRTD = atoi(Argv[usCmp+1]);
			usCmp += 1 ;
		}

		if(stricmp(Argv[usCmp],"-RTD_SC")==0)
		{
			// Numéro du châssis pour les RTD (utile si DMM)
			G_sCtx.usNumScRTD = atoi(Argv[usCmp+1]);
			usCmp += 1 ;
		}

		if(stricmp(Argv[usCmp],"-RTD_SOURCE_TRIGGER")==0)
		{
			// Numéro du module pour le trigger pour les RTD (utile si DMM)
			G_sCtx.usNumTriggerSourceRTD = atoi(Argv[usCmp+1]);
			usCmp += 1 ;
		}

		if(stricmp(Argv[usCmp],"-RTD_FIRST_MODULE")==0)
		{
			// Numéro du premier module les RTD (utile si DMM)
			G_sCtx.usNumFirstModuleRTD = atoi(Argv[usCmp+1]);
			usCmp += 1 ;
		}

		usCmp += 1 ;	
	}

		//  version 
	DevIOScreenMsg(DEVIO_SCR_RED,"(c) TECHNILOG 2006 IE SCXI %s",pszVersion);
 	DevIOScreenMsg(DEVIO_SCR_RED,"\n <%s> - H(%lu) ID(%d) Server DevIO Connection %s \n",
							G_sCtx.aucInternalName,
							G_sCtx.hIEHandle,
							G_sCtx.usID,
							DevIOStatus2Text(usError));

 	DevIOScreenMsg(DEVIO_SCR_RED,"\n Serveur DevIO : <%s> \n",
				G_sCtx.aucServerName);
	if(!usError)
	{
		do{
			// on est déclaré dans le système DEVIO
			// on se place à l'écoute de demandes issues du serveur
			usError = DevIOReqWait(G_sCtx.aucInternalName,
									pszSource,&usRid,&usLength,&usPriority,&ulId,
									DEVIO_REQUEST_WAIT);
			if(usError == DEVIO_OK)
			{
				// on alloue la taille
				pRequest = (PVOID)DevIOMemAlloc((ULONG)usLength);

				if(pRequest)
				{
					// une requête reçue: on la lit
					usError = DevIOReqReceiveId(G_sCtx.aucInternalName,
														pszSource,&usRid,pRequest,
														&usLength,&usPriority,ulId);
				
					if(!usError)
					{
						// dump de la demande du serveur
						DevIOScreenReq(DEVIO_REQUEST, usRid,pRequest);

						// on traite la demande.
						switch(usRid)
						{
						case DEVIO_RID_INIT_INTERFACE_EQUIPMENT :
							// initialisation de l'interface equipement
							DevIOSetup(usRid,pRequest);
							// l'initialisation est séquentielle : on émet le compte rendu
							DevIOReqSend(G_sCtx.aucServerName,usRid,pRequest,
											usLength,usPriority);
							// dump de la réponse
							DevIOScreenReq(DEVIO_RESPONSE, usRid,pRequest);
							// à partir de la, on tient compte de la demande de trace ou non

							//DevIOScreenSet(G_sCtx.bScreen); // à l'init on force l'affichage
							// on libère le service puisqu'il est acquitté
							DevIOMemFree(pRequest);
							break;
						case DEVIO_RID_EQUIPMENT:	 
							// Cnx ou Dcnx
							DevIOSCXIEquipment(usRid,usLength,usPriority,pRequest);

							// On émet le compte rendu en retournant la requête complète
							DevIOReqSend(G_sCtx.aucServerName,usRid,pRequest,
											usLength,usPriority);
							// dump de la réponse
							DevIOScreenReq(DEVIO_RESPONSE,usRid,pRequest);
							// on libère le service puisqu'il est acquitté
							DevIOMemFree(pRequest);
							break;
						case DEVIO_RID_READ :
							// les lectures sont synchrones, la réponse viendra plus tard
							DevIOReadData(usRid,usLength,usPriority,pRequest);
							// dump de la réponse
							DevIOScreenReq(DEVIO_RESPONSE, usRid,pRequest);

							DevIOReqSend(G_sCtx.aucServerName,usRid,pRequest,
											usLength,usPriority);
							// on libère le service puisqu'il est acquitté
							DevIOMemFree(pRequest);
							DevIOScreenMsg(DEVIO_SCR_RED,"(c) TECHNILOG 2006 IE SCXI %s",pszVersion);
							break ;
						case DEVIO_RID_WRITE :
							// les écritures sont asynchrones, la réponse viendra plus tard
							DevIOWriteData(usRid,usLength,usPriority,pRequest);
							// dump de la réponse
							DevIOScreenReq(DEVIO_RESPONSE, usRid,pRequest);

							DevIOReqSend(G_sCtx.aucServerName,usRid,pRequest,
											usLength,usPriority);
							// on libère le service puisqu'il est acquitté
							DevIOMemFree(pRequest);
							DevIOScreenMsg(DEVIO_SCR_RED,"(c) TECHNILOG 2006 IE SCXI %s",pszVersion);
							break ;
						case DEVIO_RID_STOP :
							// arret de l'interface
							usError = DEVIO_WAIT_INIT; 
							// dump de la réponse
							DevIOScreenReq(DEVIO_RESPONSE, usRid,pRequest);

							DevIOReqSend(G_sCtx.aucServerName,usRid,pRequest,
											usLength,usPriority);
							// on libère le service puisqu'il est acquitté
							DevIOMemFree(pRequest);
							break;

						default :
							// la demande est inconnue : on signale l'erreur dans le statut
							// on libère le service puisqu'il est acquitté
							DevIOMemFree(pRequest);
							break;
						}
					}
				}
			}
		}while((usError == DEVIO_OK) || (usError == DEVIO_NO_DATA));

		G_sCtx.bEnd = TRUE;

		Sleep(5000);

		// Suppression du mutex
		DevIOMutexClose(G_sCtx.hMutexIO);

		// on se désenregistre de DEVIO.
		DevIOClose();
	}
	else
	{
		// en erreur de lancement !!
		Sleep(5000);
		Beep(1000,1000);
	}
}
