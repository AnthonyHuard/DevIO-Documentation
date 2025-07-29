/******************************************************************************/
//
// NOM DU FICHIER: DevIOSimulCI.C			
//								
//   COMMENTAIRES:				
//
//	Gestion des CONNECTIONs / déCONNECTIONs de type Remote Acces Services WINDOWS
//  Les numéros d'appel au sens DevIO sont les noms des systèmes définis dans la
//  liste des entrées (entrylist) RAS. Les USER et PASSWORD sont jusqu'en version 6
//  défini dans les paramètres de l'équipement.
//
//   COMPILATION :	
//					
//   LIBRAIRIE   :	
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette -    E.DECKE			26/01/2003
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

#include "DevIOCreateThread.h"
#include "DevIO.h"
#include "DevIOKit.h"
//#include "DevIO_srv.h"


// struture d'informations globales
typedef struct _sDevIoContext{
	UCHAR aucInternalName[DEVIO_NAME_LAYER+1];	// nom symbolique de l'exécutable
	UCHAR aucServerName[DEVIO_NAME_LAYER+1];	// nom symbolique du serveur.
	_DEVIO_OBJECT_HANDLE	hHandle;			// handle du canal dans la base.
	USHORT usChannelNumber;						// indexe du canal dans la base
	USHORT usSimulNbConnect;					// nombre de CONNECTION simultanées suportées.
	USHORT usSimulWaitConnect   ;				// temps d'attente de CONNECTION effective
	USHORT usSimulTopCycleError ;				// erreur CNX tout les N appels
	USHORT usCourantNbConnect;					// nombre de CONNECTION simultanées suportées.
	USHORT usCourantCycleError ;				// erreur CNX tout les N appels
	HANDLE HandleCanal;							// pour simulation d'un HANDLE dynamique de canal
}DEVIO_CONTEXT,PDEVIO_CONTEXT;

DEVIO_CONTEXT sDevIoContext;						// context de la simulation.



USHORT	DevIOSimulChannelInitialisation(PDEVIO_SRV_INIT_INTERFACE_CHANNEL pChannelInit)
{
USHORT usErreur = DEVIO_OK;

	printf("\n\n Initialisation <%s>",sDevIoContext.aucInternalName);	
	printf("\n Data Base :  <%s> ",pChannelInit->pszDataBase);
	printf("\n Board     :  <%s> ",pChannelInit->sBoard.sHeader.aucName);
	printf("\n			 :  <%s> ",pChannelInit->sBoard.aucParameters);				
	printf("\n			 :  <%s> ",pChannelInit->sBoard.aucAddress);	
	printf("\n			 :  <%s> ",DevIOBoardType2Text(pChannelInit->sBoard.usType));	
	printf("\n Channel     :  <%s> - H(%lu) - N(%u) ",pChannelInit->sChannel.sHeader.aucName,
								pChannelInit->sChannel.sHeader.hHandle,pChannelInit->usChannelNumber);
	printf("\n           :  <%s> ",pChannelInit->sChannel.aucArguments);
	printf("\n           :  <%s> ",pChannelInit->sChannel.aucParameters);
	printf("\n           :  <%s> ",pChannelInit->sChannel.aucAddress);
	printf("\n           :  <%s> ",pChannelInit->sChannel.aucCallAddress);
	printf("\n           :  <%u> ",pChannelInit->sChannel.bScreen);
	printf("\n Interface :  <%s> - H(%lu) - N(%u) ",pChannelInit->sChannelInterface.sHeader.aucName,
								pChannelInit->sChannelInterface.sHeader.hHandle,
								pChannelInit->usInterfaceNumber);
	printf("\n           :	<%s> ",pChannelInit->sChannelInterface.aucDirFile);
	printf("\n           :  <%s> ",pChannelInit->sChannelInterface.aucArguments);
	printf("\n           :  <%s> ",DevIOLinkType2Text(pChannelInit->sChannelInterface.usType));
	printf("\n Parameters:  <%s> - H(%lu) ",pChannelInit->sChannelParameters.sHeader.aucName,
								pChannelInit->sChannelParameters.sHeader.hHandle);
	printf("\n           :  <%s> ",pChannelInit->sChannelParameters.aucParameters);
	printf("\n           :  <%lu> ",pChannelInit->sChannelParameters.ulSpeed);
	printf("\n           :  <%u> ",pChannelInit->sChannelParameters.usParity);		
	printf("\n           :  <%u> ",pChannelInit->sChannelParameters.usStopBits);
	printf("\n           :  <%u> ",pChannelInit->sChannelParameters.usData);
	printf("\n           :  <%lu> ",pChannelInit->sChannelParameters.ulInactivityDetectionDelay);
	printf("\n           :  <%lu> ",pChannelInit->sChannelParameters.ulTimeOutSession);

	// initialisation des statuts en retour
	pChannelInit->sHeader.sStatus.usBoard = DEVIO_OK;
	pChannelInit->sHeader.sStatus.usChannelInterface = DEVIO_OK;
	pChannelInit->sHeader.sStatus.usChannel = DEVIO_OK;

	printf("\n Retour		:Initialisation OK");


return(usErreur);
}


USHORT	DevIOSimulChannelConnection(PDEVIO_SRV_CNX pCnx)
{
USHORT usErreur = DEVIO_OK;
USHORT usIdCnx ; // IdInterne de connexion

	printf("\n\n Connection <%s>:",sDevIoContext.aucInternalName);
	printf("\n Parameters:  <%s> ",pCnx->sChannelParameters.aucParameters);
	printf("\n           :  <%lu> ",pCnx->sChannelParameters.ulSpeed);
	printf("\n           :  <%u> ",pCnx->sChannelParameters.usParity);		
	printf("\n           :  <%u> ",pCnx->sChannelParameters.usStopBits);
	printf("\n           :  <%u> ",pCnx->sChannelParameters.usData);
	printf("\n           :  <%lu> ",pCnx->sChannelParameters.ulInactivityDetectionDelay);
	printf("\n           :  <%lu> ",pCnx->sChannelParameters.ulTimeOutSession);
	printf("\n Call      :  <%s> ",pCnx->aucEquipmentName);
	printf("\n		     :  <%s> ",pCnx->aucEquipmentAddress);
	printf("\n		     :  <%s> ",pCnx->aucEquipmentParameters);
	printf("\n		     :  <%s> ",pCnx->aucEquipmentCallAddress);
	printf("\n Retry     :  <%u> ",pCnx->usRetryNumber);

	if(DevIOCnxAlloc(pCnx,&usIdCnx))
	{
		// on peut traiter cette CONNECTION
		if(sDevIoContext.usSimulWaitConnect)
		{
			printf("\n Wait... <%u> s",sDevIoContext.usSimulWaitConnect);
			Sleep((ULONG)sDevIoContext.usSimulWaitConnect * 1000L);
		}

		if((sDevIoContext.usSimulTopCycleError) && 
			(((++sDevIoContext.usCourantCycleError) % sDevIoContext.usSimulTopCycleError) == 0 ))
		{
			// on simul une erreur de CONNECTION
			pCnx->sHeader.sStatus.usChannel = DevioCISimulError();
			DevIOCnxFree(NULL,usIdCnx);
		}
		else
		{
			// on simule un HANDLE INTERNE d'un canal : normalement, un HANDLE
			// de port COM, au RAS ou autre
			// mettre le pCnx pour que ce HANDLE soit communiqué au serveur et par suite
			// aux interfaces équipement
			DevIOCnxSuccess(pCnx,usIdCnx,(PVOID)(++((ULONG)sDevIoContext.HandleCanal))) ; // indiquer le succes de CONNECTION.

			pCnx->sHeader.sStatus.usChannel = DEVIO_CONNECTION;
			// on lance la surveillance du temps de session et d'activité.

			printf("\n Id de connexion %u ; Handle de canal %lu",usIdCnx, (unsigned long)sDevIoContext.HandleCanal);
		}
	}
	else
	{
		pCnx->sHeader.sStatus.usChannel = DEVIO_NOT_AVAILABLE;
	}

	printf("\n Status     :  <%s> ",DevIOStatus2Text(pCnx->sHeader.sStatus.usChannel));


return(usErreur);
}

USHORT	DevIOSimulChannelDisconnection(USHORT usRid, PDEVIO_SRV_DCNX pDcnx)
{
USHORT usErreur = DEVIO_OK;

	switch(usRid)
	{
		case DEVIO_RID_DISCONNECTION :
			printf("\n\n Deconnection de <%s> sur demande ",pDcnx->aucEquipmentName);

			pDcnx->sHeader.sStatus.usChannel = DEVIO_DISCONNECTION;
			break;
		case DEVIO_RID_UNSOLLICITED_DISCONNECTION :
			printf("\n\n Deconnection de <%s> sur erreur <%s> ",
										pDcnx->aucEquipmentName,
										DevIOStatus2Text(pDcnx->sHeader.sStatus.usChannel));
			break;
	}

	// libérer le contexte de cette connexion
	// pas d'ID connexion car on ne l'a pas mémorisé à la connexion
	DevIOCnxFree(pDcnx,DEVIO_UNSIGNIFIANT);

return(usErreur);
}


VOID DevIOSimulSend(USHORT usRid, PDEVIO_SRV_SEND pSend)
{
ULONG ulCmp;

	// on demande d'émettre des données sur un canl géré par l'interface
	printf("\n\n Emission <%s>:",sDevIoContext.aucInternalName);	
	//printf("\n Canal	  <%s>:",pSend->sHeader.aucChannelAddress);
	printf("\n Nombre d'octets à emettre <%lu>:",pSend->ulNumberOfByte);	
	printf("\n Octets à emettre :");	

	for(ulCmp = 0 ; ulCmp < pSend->ulNumberOfByte ; ulCmp++)
	{
		printf("[%c=%02x] ",pSend->abyFrame[ulCmp],pSend->abyFrame[ulCmp]);
	}
	
	printf("\n");

	// indiquer de l'activité. Pas d'ID de connexion car on ne l'a pas mémorisé à la connexion
	DevIOChannelActivitySuccess(pSend->aucChannelAddress,DEVIO_UNSIGNIFIANT);

	// on simule que le nombre demandé a été émis.
	pSend->ulNumberOfByteSend = pSend->ulNumberOfByte ;

	// on simule une emission en succès
	pSend->sStatus.usChannel = DEVIO_OK ;
}

VOID main(INT Argc,CHAR *Argv[] )
{
	__try
	{
		USHORT usCmp =0 ;
		USHORT usError = DEVIO_BAD_PARAMETERS;		// par défaut : simul pas d'arguments
		UCHAR  pszSource[DEVIO_NAME_LAYER+1];	// émetteur de la requête
		USHORT usRid;							// identifiant de la requête.
		USHORT usLength;						// longueur de la requête
		USHORT usPriority;						// priorité de la requête
		ULONG  ulId	;							// Identifiant unique de la requete.	
		PVOID  pRequest;						// pointeur sur les requêtes reçues.
		
		// pour la simulation
		sDevIoContext.usSimulNbConnect=1;    // par défaut, une CONNECTION à la fois (en RAS le module en supporte plusieurs!!)
		sDevIoContext.usSimulWaitConnect   = 0 ;  // par défaut pas de temps d'attente pour la CONNECTION (ex RS232)
											// un modem peut prendre plusieurs secondes.
		sDevIoContext.usSimulTopCycleError = 0;   // par défaut, pas d'erreur

		// l'interface est lancée par le serveur DevIO, après le DevIOStart du premier
		// client (qui est généralement le serveur OPC/DDE).
		while(usCmp < Argc)
		{
			if(_stricmp(Argv[usCmp],"-SERVER")==0)
			{
				// les interfaces canaux reçoivent en argument leur nom (spécifié dans la DB
				// en configuration par l'utilisateur).
				// Ce nom doit être mémorisé.
				strcpy(sDevIoContext.aucServerName,Argv[usCmp+1]);

			}


			if(_stricmp(Argv[usCmp],"-NAME")==0)
			{
				// les interfaces canaux reçoivent en argument leur nom (spécifié dans la DB
				// en configuration par l'utilisateur).
				// Ce nom doit être mémorisé.
				strcpy(sDevIoContext.aucInternalName,Argv[usCmp+1]);

				// il faut s'enregistre dans DEVIO.
				usError = DevIOOpen(sDevIoContext.aucInternalName,sDevIoContext.aucServerName);

				usCmp += 1 ;
			}

			if(_stricmp(Argv[usCmp],"-HANDLE")==0)
			{
				// les canaux reçoivent en argument leur handle, pour information
				// Mémorisation facultative
				sDevIoContext.hHandle=atoi(Argv[usCmp+1]);
				usCmp += 1 ;
			}

			if(_stricmp(Argv[usCmp],"-NUMBER")==0)
			{
				// les canaux reçoivent en argument leur indexe dans le type 
				// DEVIO_CHANNEL. Pour information: mémorisation facultative
				sDevIoContext.usChannelNumber=atoi(Argv[usCmp+1]);
				usCmp += 1 ;
			}

			if(_stricmp(Argv[usCmp],"-CNX_NB")==0)
			{
				// les canaux reçoivent en argument leur indexe dans le type 
				// DEVIO_CHANNEL. Pour information: mémorisation facultative
				sDevIoContext.usSimulNbConnect=atoi(Argv[usCmp+1]);
				usCmp += 1 ;
			}

			if(_stricmp(Argv[usCmp],"-CNX_WAIT")==0)
			{
				// les canaux reçoivent en argument leur indexe dans le type 
				// DEVIO_CHANNEL. Pour information: mémorisation facultative
				sDevIoContext.usSimulWaitConnect=atoi(Argv[usCmp+1]);
				usCmp += 1 ;
			}

			if(_stricmp(Argv[usCmp],"-CNX_ERROR")==0)
			{
				// les canaux reçoivent en argument leur indexe dans le type 
				// DEVIO_CHANNEL. Pour information: mémorisation facultative
				sDevIoContext.usSimulTopCycleError=atoi(Argv[usCmp+1]);
				usCmp += 1 ;
			}

		usCmp += 1 ;	
		}

 		printf("\n Interface Channel <%s> - H(%lu) - N(%u) DevIOOpen %s",
					sDevIoContext.aucInternalName,sDevIoContext.hHandle,sDevIoContext.usChannelNumber,
					DevIOStatus2Text(usError));

		if(!usError)
		{
			usError = DevIOCnxAllocContext(sDevIoContext.usSimulNbConnect);

			do{
				// on est déclarer dans le systeme DEVIO
				// on se place à l'écoute de demandes issues du serveur
				usError = DevIOReqWait(sDevIoContext.aucInternalName,
										pszSource,&usRid,&usLength,&usPriority,&ulId,
										DEVIO_REQUEST_WAIT);
				if(usError == DEVIO_OK)
				{
					// on alloue la taille
					pRequest = DevIOMemAlloc((ULONG)usLength);

					if(pRequest)
					{
						// une requête reçue: on la lit
						usError = DevIOReqReceiveId(sDevIoContext.aucInternalName,
															pszSource,&usRid,pRequest,
															&usLength,&usPriority,ulId);
					
						if(!usError)
						{
							// on traite la demande.
							switch(usRid)
							{
							case DEVIO_RID_INIT_INTERFACE_CHANNEL :
								// initialisation du canal
								DevIOSimulChannelInitialisation(pRequest);
								// On émet le compte rendu en retournant la requête complète
								DevIOReqSend(sDevIoContext.aucServerName,
													usRid,pRequest,usLength,usPriority);

								break;
							case DEVIO_RID_CONNECTION :
								// conexion du canal
								DevIOSimulChannelConnection(pRequest);
								// On émet le compte rendu en retournant la requête complète
								DevIOReqSend(sDevIoContext.aucServerName,
													usRid,pRequest,usLength,usPriority);

								break;
							
							case DEVIO_RID_DISCONNECTION :
								// déCONNECTION du canal
								DevIOSimulChannelDisconnection(DEVIO_RID_DISCONNECTION,pRequest);
								// On émet le compte rendu en retournant la requête complète
								DevIOReqSend(sDevIoContext.aucServerName,
													usRid,pRequest,usLength,usPriority);
								break ;

							case DEVIO_RID_UNSOLLICITED_DISCONNECTION :
								// demande déCONNECTION interne suite à une expiration
								// des TIMER de surveillance de session ou activité
								// il faut déconnecter la ligne
								DevIOSimulChannelDisconnection(DEVIO_RID_UNSOLLICITED_DISCONNECTION,
																pRequest);							
								// et faire suivre au serveur
								DevIOReqSend(sDevIoContext.aucServerName,
													usRid,pRequest,usLength,usPriority);
								break;

							case DEVIO_RID_SEND_WITH_NO_ACK :
								// demande d'émission de données
								DevIOSimulSend(usRid,pRequest);
								break;

							case DEVIO_RID_SEND_WITH_ACK :
								// demande d'émission de données
								DevIOSimulSend(usRid,pRequest);
								// avec acquittement
								DevIOReqSend(pszSource,	usRid,pRequest,usLength,usPriority);
								break;

							case DEVIO_RID_IOCTRL :
								// pour le futur
								break ;

							case DEVIO_RID_STOP :
								// arret de DevIO
								// On émet le compte rendu en retournant la requête complète
								printf("\n Arret dans 5 secondes..");
								Sleep(5000);

								DevIOReqSend(sDevIoContext.aucServerName,
													usRid,pRequest,usLength,usPriority);

								break;

							default :
								// la demande est inconnue : on signale l'erreur dans le statut

								break;
							}

						}
						
						DevIOMemFree(pRequest);
					}
				}

			}while((usError == DEVIO_OK) || (usError == DEVIO_NO_DATA));

			// libération des contexte de CONNECTION;


			DevIOCnxFreeContext();

			// on se désenregistre de DEVIO.
			DevIOClose();

		}
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}
}
