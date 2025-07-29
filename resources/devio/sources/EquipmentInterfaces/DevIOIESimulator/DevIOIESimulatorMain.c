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
/** FILE NAME: DEVIOIESimulatorMain.c					V1.O				 **/	
/**																		     **/
/**   COMMENTS:															     **/
/**																		     **/
/**   Interface d'échange de simulation, venant en remplacement de n'importe
/**   quelle interface d'échange donnée. Utilisabledans tout type de 
/**   configuration réelle établie. Nécessite de lancer l'application réelle
/**   avec sa base DEVIO réelle, et  sur la même machine ou une autre machine
/**   DeviO avec la même base lancée avec l'OPTION SIMUL...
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

#include "DevIO.h"
#include "DevIOKit.h"

#include "DevIOIESimulator.h"

DEVIO_SIMULATOR_GLOBAL_INFOS sSimulator ;		// context global de fonctionnement

// Version de l'IE Simulator
PSZ pszSimultorVersion = "Technilog - SIMULATOR V1.00";


USHORT DevIOExtractParameterInt(PSZ pszAllParameters,PSZ pszParameterLookfor,
								INT iDefaut,PINT piParameter)
{
PSZ pszParameterInt ;
CHAR  pszAllParametersSave[MAX_PATH];
USHORT usErreur = DEVIO_NOT_FOUND;

	// pa rdéafut une valeur
	*piParameter = iDefaut;

	strcpy(pszAllParametersSave,pszAllParameters);

	// rechercher la clé associé au paramètre, de type -XXXX
	if(pszParameterInt = strstr(pszAllParametersSave , pszParameterLookfor) )
	{
		// se placer derrière la chaine (-XXXX)
		pszParameterInt = pszParameterInt + strlen(pszParameterLookfor) + 1 ;

		// extraire la valeur INT
		*piParameter = atoi(pszParameterInt);
		usErreur = DEVIO_OK;
	}

return(usErreur);
}

USHORT DevIOSimulatorSetStateAllData(USHORT usRid, PDEVIO_SRV_HEADER psSrvHeader, 
									 USHORT usState)
{
USHORT usCmp = 0;
USHORT usErreur = DEVIO_OK;
struct _timeb sTimePtr ;
PDEVIO_SRV_READWRITE pWriteReadData ;
PDEVIO_SRV_FILE pSrvFile;

	switch(usRid)
		{
		case DEVIO_RID_READ:
		case DEVIO_RID_WRITE:
			
			pWriteReadData = (PDEVIO_SRV_READWRITE)psSrvHeader ;

			for(usCmp = 0 ; usCmp < pWriteReadData->usNumberOfData ; usCmp++)
			{
				// datation.
				_ftime( &sTimePtr );
				pWriteReadData->sObject[usCmp].sTime.ulTimeT = sTimePtr.time ;
				pWriteReadData->sObject[usCmp].sTime.usMs = sTimePtr.millitm;
				pWriteReadData->sObject[usCmp].usState = usState ;

			}
			break;
		case DEVIO_RID_FILE:
			pSrvFile = (PDEVIO_SRV_FILE)psSrvHeader ;

			// etats des variales associées.
			for(usCmp = 0 ; usCmp < pSrvFile->usNumberOfData ; usCmp++)
			{
				// datation.
				_ftime( &sTimePtr );
				pSrvFile->sObject[usCmp].sTime.ulTimeT = sTimePtr.time ;
				pSrvFile->sObject[usCmp].sTime.usMs = sTimePtr.millitm;
				pSrvFile->sObject[usCmp].usState = usState ;
			}
			break;
		}

return (usErreur);
}

USHORT	DevIOSetup(USHORT usRid, PDEVIO_SRV_INIT_INTERFACE_EQ psSetup)
{
USHORT usErreur = DEVIO_OK;
DWORD  dwThreadID;	// ID du thread .
HANDLE hThread;


	sSimulator.bScreen = psSetup->sEquipmentInterface.bScreen ; // debug ecran ?

	// initialisation des statuts en retour
	memset(&psSetup->sHeader.sStatus,DEVIO_OK,sizeof(psSetup->sHeader.sStatus));

	if(strstr(psSetup->sEquipmentInterface.aucArguments,DEVIO_SIMULATOR_AUTOEVOL) )
		// demande d'évolution automatique : FLIp / FLOP sur les BOOL et incrémentation
		// des autres types d'I/O
		sSimulator.bAutoEvolution = TRUE;

	// mémoriser le chemin pour les descriptions
	DevIOSetDataBasePath(psSetup->pszDataBase);

	// démarrer le THREAD d'écoute des recéptions canaux 	
	hThread = CreateThread((LPSECURITY_ATTRIBUTES)NULL,
							0, 
							(LPTHREAD_START_ROUTINE)DevIOSimulatorHandlerEventChannel,
							NULL,	// paramètres du thread
							0,	
							&dwThreadID);

	if(!hThread)
	{
		psSetup->sHeader.sStatus.usEquipmentInterface = usErreur = DEVIO_SYSTEM_ERROR ;
	}
	else
	{
		psSetup->sHeader.sStatus.usEquipmentInterface = usErreur = DEVIO_OK ;
	}

return(usErreur);
}

USHORT DevIOReqCnxDcnx(USHORT usRid, USHORT usLength, USHORT usPriority,
					   PDEVIO_SRV_IOCTRL_EQUIPMENT psReqEquipment)
{
USHORT usErreur ;

	// transmettre la demande de connexion / déconnexion à la couche inféreure
	//
	switch(psReqEquipment->sIoCtrl.usClass)
	{
	case DEVIO_CNX:
		usErreur = DevIOSimulatorConnection(psReqEquipment);
		break;
	case DEVIO_DISCNX:
		usErreur = DevIOSimulatorDisconnection(psReqEquipment);
		break;
	}

return(usErreur);
}

USHORT DevIOReadWriteDateTime(USHORT usRid,PDEVIO_SRV_TIME pReadWriteTime)
{
USHORT usErreur = DEVIO_OK ;

	// simuler l'horloge équipement avec la lecture du PC
	time(&pReadWriteTime->sDayTime.sTime.ulTimeT);
	//  MilliSecondes.
	pReadWriteTime->sDayTime.sTime.usMs = 0 ;
	// datation de la lecture de l'horloge équipement : seconde depuis le 1/1/1980
	time(&pReadWriteTime->sTime.ulTimeT);

	// initialisation des statuts en retour

return(usErreur);
}

USHORT DevIOReadData(USHORT usRid, USHORT usLength, USHORT usPriority,
					 PDEVIO_SRV_READ pReadData)
{
USHORT usErreur = DEVIO_OK;

	// appeler le service en demande de lecture 
	usErreur = DevIOSimulatorReadData( usRid, usLength,usPriority,pReadData) ;

	// initialisation des statuts en retour

return(usErreur);
}

USHORT DevIOWriteData(USHORT usRid, USHORT usLength, USHORT usPriority,
					  PDEVIO_SRV_WRITE pWriteData)
{
USHORT usErreur = DEVIO_OK;

	usErreur = DevIOSimulatorWriteData( usRid, usLength,usPriority,pWriteData) ;

	// initialisation des statuts en retour

return(usErreur);
}

USHORT DevIOCtrlFile(USHORT usRid,USHORT usLength, USHORT usPriority,
						  PDEVIO_SRV_FILE pReqFile)
{
USHORT usErreur = DEVIO_OK;

	DevIOSimulatorFile(usRid, usLength, usPriority, pReqFile) ;

	// initialisation des statuts en retour

return(usErreur);
}

USHORT DevIOIOControl(USHORT usRid,PDEVIO_SRV_IOCTRL pReqIoCtrl)
{
USHORT usErreur=DEVIO_OK;

	// initialisation des statuts en retour
	pReqIoCtrl->sHeader.sStatus.usEquipment = DEVIO_OK; 
	pReqIoCtrl->usState = DEVIO_OK ;
	pReqIoCtrl->sHeader.sStatus.usBoard = DEVIO_OK;
	pReqIoCtrl->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;

return(usErreur);
}

USHORT DevIOReadWriteHistoricalData(USHORT usRid,PDEVIO_SRV_HISTORICAL pReqHisto)
{
USHORT usErreur = DEVIO_OK;

	usErreur = DevIOSimulatorHistoricalData(usRid,pReqHisto);

	// initialisation des statuts en retour
	pReqHisto->sHeader.sStatus.usBoard = DEVIO_OK;
	pReqHisto->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
	
	// simuler l'horloge équipement avec la lecture du PC
	time(&pReqHisto->sTime.ulTimeT);
	//  MilliSecondes.
	pReqHisto->sTime.usMs = 0 ;

	pReqHisto->usState = DEVIO_OK ;
	pReqHisto->sHeader.sStatus.usEquipment = DEVIO_OK; 
	
return(usErreur);
}

//
// point d'entrée du terrible SIMULATOR !!!.... (j'en ai froid dans le dos...)
//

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

	while(usCmp < Argc)
	{
		if(stricmp(Argv[usCmp],"-SERVER")==0)
		{
			// les interfaces reçoivent en argument le nom du serveur
			// Ce nom doit être mémorisé.
			strcpy(sSimulator.aucServerName,Argv[usCmp+1]);
			usCmp += 1 ;
		}

		if(stricmp(Argv[usCmp],"-NAME")==0)
		{
			// les interfaces reçoivent en argument leur nom (spécifié dans la DB
			// en configuration par l'utilisateur).
			// Ce nom doit être mémorisé.
			strcpy(sSimulator.aucInternalName,Argv[usCmp+1]);

			// il faut s'enregistre dans DEVIO.
			usError = DevIOOpen(sSimulator.aucInternalName,sSimulator.aucServerName);

			usCmp += 1 ;
		}

		if(stricmp(Argv[usCmp],"-HANDLE")==0)
		{
			// les interfaces reçoivent en argument leur handle, pour information
			// Mémorisation facultative
			sSimulator.hIEHandle = atoi(Argv[usCmp+1]);
			usCmp += 1 ;
		}

		if(stricmp(Argv[usCmp],"-NUMBER")==0)
		{
			// les interfaces reçoivent en argument leur indexe dans le type 
			// DEVIO_EQUIPMENT_INTERFACE. Pour information: mémorisation facultative
			usCmp += 1 ;
		}

	usCmp += 1 ;	
	}

		//  version 
	DevIOScreenMsg(DEVIO_SCR_RED,"(c) TECHNILOG 1999-2004 SIMULATOR %s",pszSimultorVersion);
 	DevIOScreenMsg(DEVIO_SCR_RED,"\n <%s> - H(%lu) Server DevIO Connection %s \n",
							sSimulator.aucInternalName,
							sSimulator.hIEHandle,DevIOStatus2Text(usError));
	if(!usError)
	{
		do{
			// on est déclaré dans le système DEVIO
			// on se place à l'écoute de demandes issues du serveur
			usError = DevIOReqWait(sSimulator.aucInternalName,
									pszSource,&usRid,&usLength,&usPriority,&ulId,
									DEVIO_REQUEST_WAIT);
			if(usError == DEVIO_OK)
			{
				// on alloue la taille
				pRequest = DevIOMemAlloc((ULONG)usLength);

				if(pRequest)
				{
					// une requête reçue: on la lit
					usError = DevIOReqReceiveId(sSimulator.aucInternalName,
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
							DevIOReqSend(sSimulator.aucServerName,usRid,pRequest,
											usLength,usPriority);
							// dump de la réponse
							DevIOScreenReq(DEVIO_RESPONSE, usRid,pRequest);
							// à partir de la, on tient compte de la demande de trace ou non

							//DevIOScreenSet(sSimulator.bScreen); // à l'init on force l'affichage
							// on libère le service puisqu'il est acquitté
							DevIOMemFree(pRequest);
							break;
						case DEVIO_RID_EQUIPMENT:	// commande de connexion logique équipement
							DevIOReqCnxDcnx(usRid,usLength,usPriority,pRequest);
							// On émet le compte rendu en retournant la requête complète							
							// les connexion et déconnexions sont "synchrones"
							// dump de la réponse
							DevIOScreenReq(DEVIO_RESPONSE, usRid,pRequest);

							DevIOReqSend(sSimulator.aucServerName,usRid,pRequest,
											usLength,usPriority);
							// on libère le service puisqu'il est acquitté
							DevIOMemFree(pRequest);
							break;
						case DEVIO_RID_READ :
							// les lectures sont asynchrones, la réponse viendra plus tard
							DevIOReadData(usRid,usLength,usPriority,pRequest);
							// dump de la réponse
							DevIOScreenReq(DEVIO_RESPONSE, usRid,pRequest);

							DevIOReqSend(sSimulator.aucServerName,usRid,pRequest,
											usLength,usPriority);
							// on libère le service puisqu'il est acquitté
							DevIOMemFree(pRequest);
							break ;
						case DEVIO_RID_WRITE :
							// les écritures sont asynchrones, la réponse viendra plus tard
							DevIOWriteData(usRid,usLength,usPriority,pRequest);
							// dump de la réponse
							DevIOScreenReq(DEVIO_RESPONSE, usRid,pRequest);

							DevIOReqSend(sSimulator.aucServerName,usRid,pRequest,
											usLength,usPriority);
							// on libère le service puisqu'il est acquitté
							DevIOMemFree(pRequest);
							break ;
						case DEVIO_RID_READ_DAYTIME:		
						case DEVIO_RID_WRITE_DAYTIME:		
							DevIOReadWriteDateTime(usRid,pRequest);
							// On émet le compte rendu en retournant la requête complète							

							// dump de la réponse
							DevIOScreenReq(DEVIO_RESPONSE, usRid,pRequest);

							DevIOReqSend(sSimulator.aucServerName,usRid,pRequest,
											usLength,usPriority);
							// on libère le service puisqu'il est acquitté
							DevIOMemFree(pRequest);

							break ;
						case DEVIO_RID_FILE:			
							DevIOCtrlFile(usRid,usLength,usPriority,pRequest);
							break ;
						case DEVIO_RID_HISTORICAL:		
							DevIOReadWriteHistoricalData(usRid,pRequest);
							// On émet le compte rendu en retournant la requête complète
							// dump de la réponse
							DevIOScreenReq(DEVIO_RESPONSE, usRid,pRequest);

							DevIOReqSend(sSimulator.aucServerName,usRid,pRequest,
											usLength,usPriority);
							// on libère le service puisqu'il est acquitté
							DevIOMemFree(pRequest);

							break ;

						case DEVIO_RID_IOCTRL :
							DevIOIOControl(usRid,pRequest);						
							// dump de la réponse
							DevIOScreenReq(DEVIO_RESPONSE, usRid,pRequest);

							DevIOReqSend(sSimulator.aucServerName,usRid,pRequest,
											usLength,usPriority);
							// on libère le service puisqu'il est acquitté
							DevIOMemFree(pRequest);
							break ;
						
						case DEVIO_RID_STOP :
							// arret de l'interface
							usError = DEVIO_WAIT_INIT; 
							// dump de la réponse
							DevIOScreenReq(DEVIO_RESPONSE, usRid,pRequest);

							DevIOReqSend(sSimulator.aucServerName,usRid,pRequest,
											usLength,usPriority);
							// on libère le service puisqu'il est acquitté
							DevIOMemFree(pRequest);
							// le temps de lire à l'écran !!
							Sleep(2000);
							break;

						default :
							// la demande est inconnue : on signale l'erreur dans le statut
							break;
						}
					}
				}
			}
		}while((usError == DEVIO_OK) || (usError == DEVIO_NO_DATA));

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
