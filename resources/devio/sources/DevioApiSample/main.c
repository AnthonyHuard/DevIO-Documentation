//****************************************************************************
//
// NOM DU FICHIER: main.c
//
//   COMMENTAIRES:
//
//	Fichier exemple d'utilisation de l'API de Devio.
//
//   COMPILATION :	
//
//   LIBRAIRIE   :	
//
//	DevIOApi.Lib (DevIOApi.dll) servnt.lib (servnt.dll) nsecure.lib 
//	(nsecure.dll)
//
//   REFERENCES  :
//
// Technilog - Gif Sur Yvette -    			27/11/2000
//	
//*****************************************************************************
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

// dans le fichier testcommunication.c
extern VOID TestCommunication(VOID);
// dans le fichier testconfiguration.c
extern VOID TestConfiguration(VOID);

extern VOID TestCreateDiscovery (PSZ achPathDicoverySimulation);
extern USHORT TestDeleteDiscovery (PSZ pszObjectName, _DEVIO_OBJECT_HANDLE hDevIOHandle);


// chemin de la base des fichier de Data BAse DevI/O (fichiers en .dvo)
CHAR pszRepBase[MAX_PATH];
CHAR pszRepBin[MAX_PATH];
CHAR pszRepArchive[MAX_PATH];


BOOL bArretClient;
BOOL bSuspendEvent;

ULONG ulCmpRead;
extern ULONG ulCmpWrite;

HANDLE	G_hMutexMsgEvt;

DWORD WINAPI DevIOThreadFctEventClient(LPVOID unused)
{
USHORT usErreur = DEVIO_OK;
USHORT usNbEventFamilly;
PUSHORT ausFamilly;
USHORT  usCmpFamilly,usCmpEvent,usNumberOfEvent;
_PDEVIO_EVENT *ppsEvent;
PVOID   pIdEvent;
ULONG	ulTotalNumberOfEvent;
ULONG	ulFirstStartTickCount;
ULONG	ulStartTickCount; 
ULONG	ulStopTickCount;
PCHAR   pcOctet;
USHORT  usCmp;

	ulStartTickCount = GetTickCount();
	ulFirstStartTickCount = ulStartTickCount;
	ulTotalNumberOfEvent = 0;

	while(usErreur != DEVIO_WAIT_INIT)
	{
	// pour ne plus afficher et perturber 'écran et les saisies...
	while(bSuspendEvent);
	
	// Attendre de manière blocante les déclenchements de familles d'événements
	usErreur = DevIOWaitEvent(&usNbEventFamilly,&ausFamilly);

	//@@ Prise du mutex de synchro
//	WaitForSingleObject( G_hMutexMsgEvt, INFINITE );

	if(!usErreur)
		{
			printf("\n\n -------- %u famille(s) d'événements activée(s)--------:\n",
																usNbEventFamilly);
			for(usCmpFamilly = 0 ; usCmpFamilly < usNbEventFamilly ; usCmpFamilly++)
			{
				printf("\n Famille %u,",ausFamilly[usCmpFamilly]);
				// des événements reçus les lire par familles
				usErreur = DevIOGetEvent(ausFamilly[usCmpFamilly],&usNumberOfEvent,&ppsEvent,
										 &pIdEvent);
				ulStopTickCount = GetTickCount();

				if(!usErreur)
				{
					ulTotalNumberOfEvent += usNumberOfEvent;
					printf(" %u Evenement(s) recu(s) après %lu ms depuis le lancement",ulTotalNumberOfEvent,
								ulStopTickCount-ulFirstStartTickCount);
					printf("\n %u Evenement(s) recu(s) après %lu ms",usNumberOfEvent,
								ulStopTickCount-ulStartTickCount);

					ulStartTickCount = ulStopTickCount ;

					for(usCmpEvent = 0 ; usCmpEvent < usNumberOfEvent ; usCmpEvent++)
					{
						printf("\n Nom de l'objet	<%s>",ppsEvent[usCmpEvent]->sId.aucName);
						printf("\n Type   :			<%u> : <%s> ",
								ppsEvent[usCmpEvent]->sId.usObjectType,
								DevIOObjectType2Text(ppsEvent[usCmpEvent]->sId.usObjectType));
						printf("\n Handle de l'objet %lu",ppsEvent[usCmpEvent]->sId.hObjectHandle);

						if(ppsEvent[usCmpEvent]->sId.hObjectHandle == 17193)
							ulCmpRead ++ ;

						printf("\nCmp W %lu R %lu",ulCmpWrite,ulCmpRead);

						printf("\n TimeT et Milli sec %lu %u",ppsEvent[usCmpEvent]->sTime.ulTimeT,
												  ppsEvent[usCmpEvent]->sTime.usMs);
						printf("\n Famille			 %u",ppsEvent[usCmpEvent]->usEvenFamilly);
						printf("\n Etat de l'objet   %s",
													DevIOState2Text(ppsEvent[usCmpEvent]->usState));
						
						switch(ppsEvent[usCmpEvent]->usEventType)
						{
							case DEVIO_EVENT_DATA:		// files echange with equipments
							{
								printf("\n Evenement DATA");
								switch(ppsEvent[usCmpEvent]->sId.usObjectType)
								{
									case DEVIO_SERVER:			// server it self
									case DEVIO_CHANNEL_INTERFACE:	// software who drive the channal
									case DEVIO_CHANNEL_PARAMETERS:	// communication parameters
									case DEVIO_BOARD:			// board for loading chanals and equipments interfaces 
									case DEVIO_CHANNEL:			// hardware : CHANNEL (COMx...)
									case DEVIO_EQUIPMENT_INTERFACE:	// sofware who drive echanges 
									case DEVIO_EQUIPMENT:		// hardware : PLC, I/O boad...
									case DEVIO_BLOC:				// blocs of I/O 
									case DEVIO_DATA_BOOL:		
									case DEVIO_DATA_BYTE:
									case DEVIO_DATA_UCHAR:
									case DEVIO_DATA_CHAR:
									case DEVIO_DATA_USHORT:
									case DEVIO_DATA_SHORT:       
									case DEVIO_DATA_UINT:
									case DEVIO_DATA_INT:
									case DEVIO_DATA_ULONG:
									case DEVIO_DATA_LONG:
									case DEVIO_DATA_FLOAT:
									case DEVIO_DATA_DOUBLE:	
									case DEVIO_DATA_PHYSICAL:	// server internal Physicals datas = Function(I/O) 		
									case DEVIO_DATA_LOGICAL:		// server internal logicals datas = Function(I/O) 		
									case DEVIO_DATA_ALARM:
									case DEVIO_DATA_COUNTER:		// server internal counters datas = Function(I/O) 		
									case DEVIO_DATA_CHRONOMETER: // server internal chronometers datas = Function(I/O) 
									case DEVIO_DATA_ARRAY:		// array of I/O with same type
									case DEVIO_DATA_STRUCTURE:	// structures
									case DEVIO_DATA_STRING:	// structures

										printf("\n Valeur %s",
											DevIOValue2Text(ppsEvent[usCmpEvent]->sId.usObjectType,
														ppsEvent[usCmpEvent]->uValue.sData));
										break;

									case DEVIO_DATA_DAY_TIME:	// equipment time and day
										printf("\n TimeT %lu",ppsEvent[usCmpEvent]->uValue.sDayTime.sTime.ulTimeT);	
										printf("\n Day : %u",ppsEvent[usCmpEvent]->uValue.sDayTime.usDay);
										printf("\n Month : %u",ppsEvent[usCmpEvent]->uValue.sDayTime.usMonth);
										printf("\n Year : %u",ppsEvent[usCmpEvent]->uValue.sDayTime.usYear);
										printf("\n Hour : %u",ppsEvent[usCmpEvent]->uValue.sDayTime.usHour);
										printf("\n Minute : %u",ppsEvent[usCmpEvent]->uValue.sDayTime.usMinute);
										printf("\n Second : %u",ppsEvent[usCmpEvent]->uValue.sDayTime.usSecond);
										printf("\n NumDayInWeek : %u",ppsEvent[usCmpEvent]->uValue.sDayTime.usNumDayInWeek);
										printf("\n NumWeekInYear : %u",ppsEvent[usCmpEvent]->uValue.sDayTime.usNumWeekInYear);
										break;
									}
								}
								break;

							case DEVIO_EVENT_HISTORICAL:	// equipments historicals datas
								printf("\n Evenement HISTORIQUE");
								break;

							case DEVIO_EVENT_FILE:		// files echange with equipments
								//
								printf("\n Evenement FICHIER");
								printf("\n Local      <%s>",ppsEvent[usCmpEvent]->uValue.sFile.aucDirFileSource);	
								printf("\n Equipement <%s>",ppsEvent[usCmpEvent]->uValue.sFile.aucDirFileEquipment);	
								printf("\n IO Ctrl    <%s>",
										DevIOIoCtrl2Text(ppsEvent[usCmpEvent]->uValue.sFile.usIoCtrl));	
								break;
							
							case DEVIO_EVENT_IOCTRL:
								printf("\n Evenement IOCTRL");
								printf("\n IO classe    <%hu>",ppsEvent[usCmpEvent]->uValue.sIoCtrl.usClass);
								printf("\n IO fonction  <%hu>",ppsEvent[usCmpEvent]->uValue.sIoCtrl.usFunction);
								printf("\n Donnée en entrée :\n");
								pcOctet = ppsEvent[usCmpEvent]->uValue.sIoCtrl.pvInput;
								for(usCmp = 0 ; 
									usCmp < ppsEvent[usCmpEvent]->uValue.sIoCtrl.usInputLength ;
									usCmp++)
									{
									printf("[%x]",pcOctet[usCmp]);
									}
								printf("\n Donnée en sortie :\n");								
								pcOctet = ppsEvent[usCmpEvent]->uValue.sIoCtrl.pvOutput;
								for(usCmp = 0 ; 
									usCmp < ppsEvent[usCmpEvent]->uValue.sIoCtrl.usOutputLength ;
									usCmp++)
									{
									printf("[%x]",pcOctet[usCmp]);
									}
								break;
							}

						printf("\n-----------------------------------------");
					}

					// libérer les événements..
					usErreur = DevIOFreeEvent(usNumberOfEvent,ppsEvent,pIdEvent);			
				}
			}

		printf("\n\n -------- fin des famille(s) d'événements activée(s)--------\n");
		}
	//@@ Relâche du mutex de synchro
//	ReleaseMutex( G_hMutexMsgEvt );
	}	

	// pour syncjro "simple" avec le main()
	bArretClient = FALSE ;

	return 0;
}


VOID main(INT Argc,CHAR *Argv[] )
{
	__try
	{
		USHORT usErreur ;
		USHORT usChoix;
		DWORD	dwDevIOThreadEvenementID;	// ID du thread d'événements.
		HANDLE  hDevIOThreadEvenements;		// Handle du thread d'événements..

		CHAR   pszObjectName[DEVIO_LEN_OBJECT_NAME+1];
		_DEVIO_OBJECT_HANDLE hDevIOHandle;

		USHORT usInitialisationType;
		_DEVIO_CLIENT_HANDLE  hDevIOClient ; // handle du client créer
		_DEVIO_VERSION sDevIOVersion;
		_DEVIO_ID sDevIOId;
		USHORT usFamillyNumber;
		ULONG	ulStartTickCount;
		ULONG	ulStopTickCount;
		BOOL    bStop = FALSE;
		PSZ		pszPath;
		USHORT  usCmp=0;
		CHAR	pszDiscoveryFile[MAX_PATH + 1];
		CHAR	pszFile[MAX_PATH + 1];

		// par défaut pour ne pas saisir.
		strcpy(pszRepBase,"\\devio\\data\\basesdetests\\simulation_1");

		while(usCmp < Argc)
		{
			if(_stricmp(Argv[usCmp],"-BASE")==0)
			{
				strcpy(pszRepBase,Argv[usCmp+1]);
				usCmp += 1 ;
			}
		
			if(_stricmp(Argv[usCmp],"-BIN")==0)
			{
				strcpy(pszRepBin,Argv[usCmp+1]);
				// positioner pour DevIOb
				pszPath = DevIOSetGetBinPath(pszRepBin);
				usCmp += 1 ;
			}

			if(_stricmp(Argv[usCmp],"-ARCHIVE")==0)
			{
				strcpy(pszRepArchive,Argv[usCmp+1]);
				pszPath = DevIOSetGetArchivePath(pszRepArchive);

				usCmp += 1 ;
			}

			if(_stricmp(Argv[usCmp],"-AUTOCONF")==0)
			{
				strcpy(pszDiscoveryFile,Argv[usCmp+1]);

				usCmp += 1 ;
			}

			usCmp += 1 ;
		}

		DevIOArgument(Argc,Argv);

		printf("\n Base : (%s)",pszRepBase);
		printf("\n Bin	: (%s)",pszRepBin);

		//	LabDevIOStart(pszRepBase,1,&hDevIOClient);				

		//@@ Création du mutex de synchro
		G_hMutexMsgEvt = CreateMutex(NULL, FALSE, "SEM_MSG_EVT");

		do{
			printf("\n\n\n Fonctions :");
			printf("\n -----------");
			printf("\n 0  : Affichage ou non des evenements");
			printf("\n 1  : Choix de la Base");
			printf("\n 2  : DevIOArguments");
			printf("\n 3  : DevIoStart");
			printf("\n 4  : DevIoStop");
			printf("\n 5  : DevIOGetVersion");
			printf("\n 6  : DevIOGetIdentity");		
			printf("\n 7  : DevIOSuspend");
			printf("\n 8  : DevIOResume");
			printf("\n 9  : DevIOStartEven");
			printf("\n 10 : DevIOStopEven");
			printf("\n 11 : DevIOSetGetServerName");  
			printf("\n 50 : Configuration temps reel");
			printf("\n 100 :   (Sous menu) Communication ->");
			printf("\n 1000:   (Sous menu) Configuration ->");
			printf("\n 9999:	Arret ");
			
			printf("\n\n Choix :");
			scanf("%hu",&usChoix);

			switch(usChoix)
			{
				case 9999 :
					if(!bStop)
					{
						printf("\n Arreter DEVIO avant de quitter !! \n");
					}
					// arret
					break;

				case 0 :				
					// pour voir la main à l'affichage
					bSuspendEvent = !bSuspendEvent ;
					break;
				case 1 :
					// Choix u rpertoire de la base de fichiers binaires
					printf("\n Préciser le répertoire de la base de fichiers binaires: ");
					scanf("%s",pszRepBase);
					break;

				case 2 :
					// modfication des arguments de lancements
					printf("\n Arguments : ");
					DevIOArgument(Argc,Argv);
					break;
				case 3 :
					printf("\n Démarrage par défaut de toute les prises en compte des familles d'événements");
					
					ulStartTickCount = GetTickCount();
					for(usFamillyNumber = DEVIO_NO_EVENT ; usFamillyNumber <= DEVIO_ALWAY_EVENT ; usFamillyNumber++)
					{
						DevIOStartEvent(usFamillyNumber);
					}
					ulStopTickCount = GetTickCount();

					printf("\n Retour en %lu ms",ulStopTickCount-ulStartTickCount);
					
					// démarrer le thread d'écoute événements pour le client.
					// Ecoute des événements protocoles et liaisons
					hDevIOThreadEvenements = DevIOCreateThread((LPSECURITY_ATTRIBUTES)NULL,
										0, 
										DevIOThreadFctEventClient,
										NULL,		// paramètres du thread
										0,	
										&dwDevIOThreadEvenementID);

					if(hDevIOThreadEvenements)
					{
						// initialisation du client et de DevIO si premier client.
						printf("\n Repertoire de la base : <%s>\n",pszRepBase);

						printf("\n Type d'initialisation : ");
						printf("\n       DEVIO_START_HOT				%u",DEVIO_START_HOT);
						printf("\n       DEVIO_START_COLD				%u",DEVIO_START_COLD);
						printf("\n       DEVIO_START_DEFAULT			%u",DEVIO_START_DEFAULT);
						printf("\n ? : ");
						scanf("%hu",&usInitialisationType);
						
						// lancement de DevIO ou connexion à Devio si un client est déja présent.
						ulStartTickCount = GetTickCount();
						usErreur = DevIOStart(pszRepBase,usInitialisationType,&hDevIOClient);				
						ulStopTickCount = GetTickCount();

						printf("\n Retour %s en %lu ms",DevIOStatus2Text(usErreur),
															ulStopTickCount-ulStartTickCount);
					}
					else
					{
						printf("\n Erreur sur non lancement du thread d'écoute événements");
					}
					break;
				case 4 :
					// arrêt du client et de DevIO si dernier client
					// arret du thread d'événements
					bArretClient = TRUE ;

					ulStartTickCount = GetTickCount();
					usErreur = DevIOStop(hDevIOClient);
					ulStopTickCount = GetTickCount();

					printf("\n Retour %s en %lu ms",DevIOStatus2Text(usErreur),
														ulStopTickCount-ulStartTickCount);

					bStop = TRUE ; // pour tolérer l'aret du programme de test
					break;
				case 5 :
					// Lire la version de DevIO
					usErreur = DevIOGetVersion(&sDevIOVersion);
					printf("\n Retour %s",DevIOStatus2Text(usErreur));

					printf("\n Id	: <%s>",sDevIOVersion.achId);
					printf("\n Name : <%s>",sDevIOVersion.achName);
					printf("\n Version  : <%u>",sDevIOVersion.usVersion);
					printf("\n Revision : <%u>",sDevIOVersion.usRevision);
					break;
				case 6 :
					// Obtenir la fiche didentité d'une entité en connaissant son non
					// ou sonhandle.
					printf("\n Handle de l'objet (0=inconnu) : ");
					scanf("%u",&hDevIOHandle);
					
					if(!hDevIOHandle)
					{
						hDevIOHandle = DEVIO_NO_HANDLE;
						printf("\n Nom de l'objet     : ");
						scanf("%s",pszObjectName);
					}
					
					ulStartTickCount = GetTickCount();
					usErreur = DevIOGetIdentity(pszObjectName,hDevIOHandle,&sDevIOId);
					ulStopTickCount = GetTickCount();
					
					printf("\n Retour %s en %lu ms",DevIOStatus2Text(usErreur),
															ulStopTickCount-ulStartTickCount);
				
					printf("\n Nom	  : <%s> ",sDevIOId.aucName);
					printf("\n Handle : <%lu> ",sDevIOId.hObjectHandle);
					printf("\n Numéro : <%u> ",sDevIOId.ulObjectNumber);
					printf("\n Type   : <%u> : <%s> ",sDevIOId.usObjectType,
												DevIOObjectType2Text(sDevIOId.usObjectType));
					

					break;
				case 7 :
					// "suspend" un object (inhibition ou pause de l'activité
					printf("\n Handle de l'objet (0=inconnu) : ");
					scanf("%u",&hDevIOHandle);
					
					if(!hDevIOHandle)
					{
						hDevIOHandle = DEVIO_NO_HANDLE;
						printf("\n Nom de l'objet     : ");
						scanf("%s",pszObjectName);
					}

					usErreur = DevIOSuspend(pszObjectName,hDevIOHandle,&sDevIOId);

					printf("\n Retour %s",DevIOStatus2Text(usErreur));

					break;
				case 8 :
					// "resume"  un object (dés-inhibition ou reprise de l'activité
					printf("\n Handle de l'objet (0=inconnu) : ");
					scanf("%u",&hDevIOHandle);
					
					if(!hDevIOHandle)
					{
						hDevIOHandle = DEVIO_NO_HANDLE;
						printf("\n Nom de l'objet     : ");
						scanf("%s",pszObjectName);
					}

					usErreur = DevIOResume(pszObjectName,hDevIOHandle,&sDevIOId);
					
					printf("\n Retour %s",DevIOStatus2Text(usErreur));

					break;
				case 9 :
					printf("\n Numero de la famille d'événement à pendre en compte : ");
					scanf("%hu",&usFamillyNumber);
					DevIOStartEvent(usFamillyNumber);
					break;
				case 10 :
					printf("\n Numero de la famille d'événement à ne pas pendre en compte : ");
					scanf("%hu",&usFamillyNumber);
					DevIOStopEvent(usFamillyNumber);
					break;
				case 11:
					printf("\n Nom du serveur : ");
					scanf("%s",pszObjectName);
					DevIOSetGetServerName(pszObjectName);
					break;
				case 50:
					do
					{
						printf("\n\n\n Fonctions d'autoconf:");
						printf("\n -------------------------------");
						printf("\n 0  : Autoconf depuis un fichier");
						printf("\n 1  : Suppression d'une entite par handle");
						printf("\n 50 : (menu) Principal ->");

						printf("\n\n Choix :");
						scanf("%hu",&usChoix);

						switch(usChoix)
						{
						case 0:
							//strcpy (pszDiscoveryFile, "D:\\TEMP\\-PSTN 0169187300.txt");

							printf("\n Nom du fichier (fichier actuel = %s, 0=Accepter  ): ", pszDiscoveryFile);
							scanf("%s",pszFile);

							if (pszFile)
							{
								if (strcmp (pszFile, "0") != 0)
								{
									strcpy (pszDiscoveryFile, pszFile);
								}
								if (pszDiscoveryFile)
								{
									TestCreateDiscovery (pszDiscoveryFile);
								}
							}

							break;

						case 1:
							printf("\n Handle de l'entité à supprimer (0=inconnu) : ");
							scanf("%u",&hDevIOHandle);

							if(!hDevIOHandle)
							{
								hDevIOHandle = DEVIO_NO_HANDLE;
								printf("\n Nom de l'objet     : ");
								scanf("%s",pszObjectName);
							}

							TestDeleteDiscovery (pszObjectName,hDevIOHandle);
							break;

						default:
							break;
						}
					}
					while (usChoix != 50);
					
					break;

				case  100:
					// test des fonctions de communication : connexion, déconnexion, lecture et
					// écriture object de tout type, cycles..
					TestCommunication();
					break;

				case  1000:
					// test des fonctions de configuration : modification d'attributs en ligne
					// chanement de base à chaud, ajout / supression d'objects.
					TestConfiguration();
					break;

			}

		}while((usChoix != 9999) || !bStop);
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}
}
