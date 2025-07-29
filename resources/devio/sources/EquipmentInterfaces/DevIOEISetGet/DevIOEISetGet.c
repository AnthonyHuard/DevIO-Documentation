/******************************************************************************/
//
// NOM DU FICHIER: DevIOEISetGet.C			
//								
//   COMMENTAIRES:				
//
//   Fichier C de l'interface permettant la prise en compte de donneés non sollicitées
//   issues de l'application "commandes en ligne" DevIOSet.exe
//	
//   DevIOSet.exe et cette interface communique par service MBX APIRIC.
//
//   COMPILATION :	
//					
//   LIBRAIRIE   :	
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette -    E.DECKE			29/03/2003
//	Produit déposé APP
//
/******************************************************************************/
#define _DEVIO_API_

#define INCL_BASE

#include <windows.h>	       // déclarations OS2

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>

#include <sys\types.h>
#include <sys\stat.h>

#include "DevIO.h"
#include "DevIOKit.h"

#include "servren.h"
#include "serv.h"

// struture d'informations globales
typedef struct _sDevIoContext{
	BOOL bStop;
	UCHAR aucInternalName[DEVIO_NAME_LAYER+1];	// nom symbolique de l'exécutable
	UCHAR aucServerName[DEVIO_NAME_LAYER+1];	// nom symbolique du serveur.
	UCHAR  aucMbxRecv[2*LENMNEMO];				// boite de réception des données non sollicitées
	_DEVIO_OBJECT_HANDLE	hHandle;			// handle du canal dans la base.
	USHORT usInterfaceNumber;					// indexe dans la base
}DEVIO_CONTEXT,PDEVIO_CONTEXT;

DEVIO_CONTEXT sDevIoContext;						// context de la simulation.

VOID DevIOThreadFctEvent(VOID)
{
CHAR   pszSource[LENMNEMO+1];
USHORT usRid,usTaille,usPriorite ;
ULONG  ulId;
USHORT usErreur ;
PVOID  pReqData ;
PDEVIO_SRV_READ psReadData;

	// tant que la fonction Stop n'a pas été appelée par le client
	while(!sDevIoContext.bStop)
	{
		// se placer en attente blocantes des requêtes evenements générées par les fonctions
		// serveur suite à la mises à jour de données (cf DBSet).
		// ou des événements non sollicités issus des protocoles ou liaison
		usErreur = MbxPeekInfo(sDevIoContext.aucMbxRecv,
							pszSource,&usRid,&usTaille,&usPriorite,&ulId,
							MBX_WAIT);
		if(!usErreur)
		{
			// on alloue la requête : elle sera libérer par la fonction de lecture des
			// événement par le client..DevIOGetEvent

			pReqData = MemAlloc(usTaille);

			if(pReqData)
			{
				// Prendre la requête qui a été crée complétement par DevIOSet.exe et faire
				// suivre au serveur.
				usErreur = MbxGetId(sDevIoContext.aucMbxRecv,
								pszSource,&usRid,pReqData,&usTaille,&usPriorite,ulId);
					
				if(!usErreur)
				{

				switch(usRid)
					{	
					case DEVIO_RID_UNSOLLICITED_READ :
						psReadData = (PDEVIO_SRV_READ)pReqData ;
						printf("\n Reception de données non sollicitees !!");
						printf("Equipement <%s>",psReadData->aucEquipmentAddress);
						printf("Bloc       <%s>",psReadData->aucBlocAddress);
						printf("Entree     <%s>",psReadData->sObject[0].aucAddress);
						// détection de changement de  valeur ou états suite à demande
						usErreur = DevIOReqSend(sDevIoContext.aucServerName,
												usRid,pReqData,usTaille,usPriorite);
						break ;

					case DEVIO_RID_UNSOLLICITED_FILE :
						// changement d'état ou de caractéristiques d'un fichier.
						// détection de changement de  caractéristiques
						// ou états suite à demande application
						break;

					default :
						// requêtes non attendues : on signle l'erreur par un événement serveur.
						break ;
					}
				}

			MemFree(pReqData);			
			}
		}
	}
}

USHORT	DevIOInterfaceEquipmentInitialisation(PDEVIO_SRV_INIT_INTERFACE_EQ pInit)
{
USHORT usErreur = DEVIO_OK;
DWORD	dwDevIOThreadEvenementID;	// ID du thread d'événements.
HANDLE  hDevIOThreadEvenements;		// Handle du thread d'événements..

	printf("\n\n DevIOSetGet Initialisation <%s>",sDevIoContext.aucInternalName);	
	printf("\n Data Base :  <%s> ",pInit->pszDataBase);
	
	// mémoriser le chemin pour les descriptions
	DevIOSetDataBasePath(pInit->pszDataBase);

	printf("\n Board     :  <%s> ",pInit->sBoard.sHeader.aucName);
	printf("\n			 :  <%s> ",pInit->sBoard.aucParameters);				
	printf("\n			 :  <%s> ",pInit->sBoard.aucAddress);	
	printf("\n			 :  <%s> ",DevIOBoardType2Text(pInit->sBoard.usType));	
	printf("\n Interface :  <%s> - H(%lu) - N(%u) ",
							pInit->sEquipmentInterface.sHeader.aucName,
							pInit->sEquipmentInterface.sHeader.hHandle,
							pInit->usInterfaceNumber);
	printf("\n           :  <%s> ",pInit->sEquipmentInterface.aucDirFile);
	printf("\n			 :  <%u> ",pInit->sEquipmentInterface.usNbMaxServices);
	printf("\n			 :  <%s> ",pInit->sEquipmentInterface.aucSlaves);
	printf("\n			 :  <%lu> ",pInit->sEquipmentInterface.ulTimeOut);
	printf("\n			 :  <%u> ",pInit->sEquipmentInterface.usMaxRetry);
	printf("\n			 :  <%u> ",pInit->sEquipmentInterface.bScreen);

	// initialisation des statuts en retour
	pInit->sHeader.sStatus.usBoard = DEVIO_OK;


	// on crée la boite au lettre de réception des commandes en lignes :
	// cette dernière est de même nom que l'interface et commence par X

	sprintf(sDevIoContext.aucMbxRecv,"X%s",sDevIoContext.aucInternalName);

	// limité en taille : le programme DevIoSet.exe fait cela aussi !!
	sDevIoContext.aucMbxRecv[LENMNEMO] = 0 ;

	usErreur = MbxCreate(sDevIoContext.aucMbxRecv,MBX_PRIO);

	if(!usErreur)
	{
		// on lance le thread d'écoute des commandes en lignes
		hDevIOThreadEvenements = CreateThread((LPSECURITY_ATTRIBUTES)NULL,
						0, 
						(LPTHREAD_START_ROUTINE)DevIOThreadFctEvent,
						NULL,				// paramètres du thread
						0,	
						&dwDevIOThreadEvenementID);

		if(hDevIOThreadEvenements)
		{
			usErreur = DEVIO_OK ;
		}
		else
		{
			usErreur = DEVIO_SYSTEM_ERROR ;
		}
	}
	else
	{
		usErreur = DEVIO_ERROR_OPEN ;
	}

	printf("\n Initialisation <%s>",DevIOStatus2Text(usErreur));

	pInit->sHeader.sStatus.usEquipmentInterface = usErreur ;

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
	while(usCmp < Argc)
	{
		if (_stricmp (Argv[usCmp], "-SERVER") == 0)
		{
			// les interfaces reçoivent en argument le nom du serveur auquel elles
			// doivent se connecter après obtension de leur nom d'interface -NAME xxx
			// plsuieurs serveurs peuvent être présents sur une même machine et possèdent
			// tous un nom différent
			strcpy (sDevIoContext.aucServerName, Argv[usCmp + 1]);

			usCmp += 1;
		}

		if(_stricmp(Argv[usCmp],"-NAME")==0)
		{
			// les interfaces reçoivent en argument leur nom (spécifié dans la DB
			// en configuration par l'utilisateur).
			// Ce nom doit être mémorisé.
			strcpy(sDevIoContext.aucInternalName,Argv[usCmp+1]);

			// il faut s'enregistre dans DEVIO.
			usError = DevIOOpen(sDevIoContext.aucInternalName,sDevIoContext.aucServerName);

			usCmp += 1 ;
		}

		if(_stricmp(Argv[usCmp],"-HANDLE")==0)
		{
			// les interfaces reçoivent en argument leur handle, pour information
			// Mémorisation facultative
			sDevIoContext.hHandle = atoi(Argv[usCmp+1]);
			usCmp += 1 ;
		}

		if(_stricmp(Argv[usCmp],"-NUMBER")==0)
		{
			// les interfaces reçoivent en argument leur indexe dans le type 
			// DEVIO_EQUIPMENT_INTERFACE. Pour information: mémorisation facultative
			sDevIoContext.usInterfaceNumber = atoi(Argv[usCmp+1]);
			usCmp += 1 ;
		}
	usCmp += 1 ;	
	}

 	printf("\n Interface de prise en compte des commandes en lignes");
	printf("\n DevIOSetGet V1.00 <%s> - H(%lu) - N(%u) DevIOOpen %s \n",
						sDevIoContext.aucInternalName,
						sDevIoContext.hHandle,sDevIoContext.usInterfaceNumber,
						DevIOStatus2Text(usError));

	if(!usError)
	{

		do{
			// on est déclaré dans le système DEVIO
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
						case DEVIO_RID_INIT_INTERFACE_EQUIPMENT :
							// initialisation de l'interface equipement
							DevIOInterfaceEquipmentInitialisation(pRequest);
							break;
						case DEVIO_RID_EQUIPMENT:	// commande d'initialisation...
							//de connexion logique équipement
							break;
						case DEVIO_RID_READ :
							break ;
						case DEVIO_RID_WRITE :
							break ;
						case DEVIO_RID_READ_DAYTIME:		
						case DEVIO_RID_WRITE_DAYTIME:		
							break ;
						case DEVIO_RID_FILE:			
							break ;
						case DEVIO_RID_HISTORICAL:		
							break ;

						case DEVIO_RID_IOCTRL :
							break ;
						
						case DEVIO_RID_STOP :
							// arret de DevIO
							sDevIoContext.bStop = TRUE;
							printf("\n Bye Bye ...!");
							Sleep(1000);
							usError = DEVIO_NO_OK; 
							break;

						default :
							printf("\n Service DEVIO inconnu !!");
							break;
						}

						// On émet le compte rendu en retournant la requête complète
						DevIOReqSend(sDevIoContext.aucServerName,
									  usRid,pRequest,usLength,usPriority);


					}
					
					DevIOMemFree(pRequest);
				}
			}

		}while((usError == DEVIO_OK) || (usError == DEVIO_NO_DATA));


		// on se désenregistre de DEVIO.
		DevIOClose();
	}
}

