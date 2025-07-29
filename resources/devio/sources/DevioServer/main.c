//****************************************************************************
//
// NOM DU FICHIER: main.c
//
//   COMMENTAIRES:
//
//	Serveur DEVIO.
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
// Technilog - Gif Sur Yvette -    E.DECKE			05/11/2002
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
#include <conio.h>

#include <sys\types.h>
#include <sys\stat.h>

#include "DevIOCreateThread.h"
#include "servren.h"
#include "serv.h"

#include "DevIO.h"
#include "DevIOKit.h"

// chemin de la base des fichier de Data BAse DevI/O (fichiers en .dvo)
CHAR pszRepBase[MAX_PATH];
CHAR pszRepBin[MAX_PATH];
CHAR pszRepArchive[MAX_PATH];
//JR argument suplémentaire de la registry
CHAR pszRegArg[MAX_PATH];
INT  iNbRegArg=0;

BOOL bArretClient;
BOOL bSuspendEvent;

DWORD WINAPI DevIOThreadFctEventClient(LPVOID unused)
{
USHORT usErreur;
USHORT usNbEventFamilly;
PUSHORT ausFamilly;
USHORT  usCmpFamilly,usCmpEvent,usNumberOfEvent;
_PDEVIO_EVENT *ppsEvent;
PVOID   pIdEvent;
ULONG	ulStartTickCount;
ULONG	ulStopTickCount;
//USHORT  usCmp;
	
	ulStartTickCount = GetTickCount();

	while(!bArretClient)
	{
	// pour ne plus afficher et perturber 'écran et les saisies...
	while(bSuspendEvent);
	
	// Attendre de manière blocante les déclenchements de familles d'événements
	usErreur = DevIOWaitEvent(&usNbEventFamilly,&ausFamilly);

	if(!usErreur)
		{
			for(usCmpFamilly = 0 ; usCmpFamilly < usNbEventFamilly ; usCmpFamilly++)
			{
				// des événements reçus les lire par familles
				usErreur = DevIOGetEvent(ausFamilly[usCmpFamilly],&usNumberOfEvent,&ppsEvent,
										 &pIdEvent);
				ulStopTickCount = GetTickCount();

				if(!usErreur)
				{
					printf("\n !! %u Event(s)",usNumberOfEvent);

					ulStartTickCount = ulStopTickCount ;

					for(usCmpEvent = 0 ; usCmpEvent < usNumberOfEvent ; usCmpEvent++)
					{

						if(ppsEvent[usCmpEvent])
						{
							printf("\n Familly %u",ppsEvent[usCmpEvent]->usEvenFamilly);
							printf("\n Name    %s ",ppsEvent[usCmpEvent]->sId.aucName);
							printf("Handle %lu",ppsEvent[usCmpEvent]->sId.hObjectHandle);
							printf("\n Seconds & Ms : %lu %u",ppsEvent[usCmpEvent]->sTime.ulTimeT,
											 		  ppsEvent[usCmpEvent]->sTime.usMs);
							printf("\n State          %s",
												DevIOState2Text(ppsEvent[usCmpEvent]->usState));
							switch(ppsEvent[usCmpEvent]->sId.usObjectType)
							{
								case DEVIO_SERVER:			// server it self
								case DEVIO_CHANNEL_INTERFACE:	// software who drive the channal
								case DEVIO_CHANNEL_PARAMETERS:	// communication parameters
								case DEVIO_BOARD:			// board for loading chanals and equipments interfaces 
								case DEVIO_CHANNEL:			// hardware : canal (COMx...)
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

									printf("\n Value          %s",
										DevIOValue2Text(ppsEvent[usCmpEvent]->sId.usObjectType,
													ppsEvent[usCmpEvent]->uValue.sData));
									break;
	/*
								case DEVIO_DATA_COUNTER:		// server internal counters datas = Function(I/O) 		
								case DEVIO_DATA_CHRONOMETER: // server internal chronometers datas = Function(I/O) 
									
									for(usCmp = 0 ; usCmp< DEVIO_MAX_HOURS ; usCmp++)
									{
										printf("\n %s=%f",
											DevIOHour2Text(usCmp),
											ppsEvent[usCmpEvent]->uValue.adTotalisation[usCmp]);
									}
									break;
	*/
								case DEVIO_DATA_DAY_TIME:	// equipment time and day
									printf("\n TimeT:   %lu",ppsEvent[usCmpEvent]->uValue.sDayTime.sTime.ulTimeT);	
									printf("\n Day:     %u",ppsEvent[usCmpEvent]->uValue.sDayTime.usDay);
									printf("\n Month:   %u",ppsEvent[usCmpEvent]->uValue.sDayTime.usMonth);
									printf("\n Year:    %u",ppsEvent[usCmpEvent]->uValue.sDayTime.usYear);
									printf("\n Hour:    %u",ppsEvent[usCmpEvent]->uValue.sDayTime.usHour);
									printf("\n Minute:  %u",ppsEvent[usCmpEvent]->uValue.sDayTime.usMinute);
									printf("\n Second:  %u",ppsEvent[usCmpEvent]->uValue.sDayTime.usSecond);
									printf("\n NumDayInWeek:  %u",ppsEvent[usCmpEvent]->uValue.sDayTime.usNumDayInWeek);
									printf("\n NumWeekInYear: %u",ppsEvent[usCmpEvent]->uValue.sDayTime.usNumWeekInYear);
									break;

								case DEVIO_DATA_HISTORICAL:	// equipments historicals datas
								case DEVIO_DATA_HISTORICALS_RECORDS:	
								case DEVIO_DATA_FILE:		// files echange with equipments
									 break;
							}
						}
						printf("\n-------------------------------------------------------------");
					}

					// libérer les événements..
					usErreur = DevIOFreeEvent(usNumberOfEvent,ppsEvent,pIdEvent);			
				}
			}
		}
	}	

	// pour syncjro "simple" avec le main()
	bArretClient = FALSE ;

	return 0;
}

BOOL WINAPI InitHandlerRoutine(DWORD dwCtrl)
{
   BOOL  bRc = FALSE;

   switch(dwCtrl)
   {
      case CTRL_C_EVENT:
         bRc = TRUE;
      break;

      case CTRL_BREAK_EVENT:
         bRc = TRUE;
      break;

      case CTRL_CLOSE_EVENT:
         bRc = TRUE;
      break;

      case CTRL_LOGOFF_EVENT:
         bRc = TRUE;
      break;

      case CTRL_SHUTDOWN_EVENT:
         bRc = TRUE;
      break;
   }

   return(bRc);
}
/*---------------------------------------------------|
| JR 14/09/2004 |                                    |
|----------------------------------------------------|   
|                                                    |
| description: recherche d'argument ds la registry   |
|                                                    |
|                                                    |
|                                                    |
|---------------------------------------------------*/
/*BOOL DevioSearchInRegistry(PSZ pszCle,PSZ pszResult)
{
	HKEY	hKeyHandle;
	DWORD   dwTaille;
	BOOL	bParam;	
	LONG    lRet;
	CHAR	szNomService[MAX_PATH];

	// recuperer les données dans la registry
	lRet = RegOpenKeyEx(HKEY_LOCAL_MACHINE,
					   "SOFTWARE\\TECHNILOG",
					   0,
					   KEY_QUERY_VALUE,
					   &hKeyHandle);

	if(lRet == ERROR_SUCCESS)
	{
		// Initialisation de la taille du buffer.
		dwTaille = sizeof(szNomService);

		// recup le chemin de base
		lRet = RegQueryValueEx(hKeyHandle,
							 pszCle,
							 NULL,
							 NULL,
							 szNomService,
							 &dwTaille);
		// si succes de recup 	
		if (lRet == ERROR_SUCCESS)
		{
			bParam = TRUE;
			strcpy (pszResult, szNomService);
		}
		else
		{
			bParam = FALSE;
		}
		// Fermer la clé.
		RegCloseKey(hKeyHandle);
	}
	else
	{
		bParam = FALSE;
	}
	return bParam;
}*/

BOOL DevioSearchInRegistryDevIOServer(PSZ pszServerName,PSZ pszCle,PSZ pszValue)
{
	HKEY	hKeyHandle;
	DWORD   dwTaille;
	BOOL	bParam=FALSE;	
	LONG    lRet;
	CHAR	szPath[MAX_PATH+1];
	CHAR	szData[MAX_PATH+1];

	// on recherche une clé derrière la clé DEVIO\"serveurX"
	sprintf(szPath,"SOFTWARE\\TECHNILOG\\DEVIOParameters\\%s",pszServerName);

	// recuperer les données dans la registry
	lRet = RegOpenKeyEx(HKEY_LOCAL_MACHINE,
					   szPath,
					   0,
					   KEY_QUERY_VALUE,
					   &hKeyHandle);

	if(lRet == ERROR_SUCCESS)
	{
		// Initialisation de la taille du buffer.
		dwTaille = sizeof(szData);

		// recup le chemin de base
		lRet = RegQueryValueEx(hKeyHandle,
							 pszCle,
							 NULL,
							 NULL,
							 szData,
							 &dwTaille);
		// si succes de recup 	
		if (lRet == ERROR_SUCCESS)
		{
			bParam = TRUE;
			strcpy (pszValue, szData);
		}
		else
		{
			bParam = FALSE;
		}
		// Fermer la clé.
		RegCloseKey(hKeyHandle);
	}
	else
	{
		bParam = FALSE;
	}
return bParam;
}

BOOL DevioSearchInRegistryDevIO(PSZ pszCle,PSZ pszValue)
{
BOOL bResult;
	
	// on recherche une clé derrière la clé DEVIO
	bResult = DevioSearchInRegistryDevIOServer("",pszCle,pszValue);

return(bResult);
}


BOOL DevioSetInRegistryDevIOServer(PSZ pszServerName, PSZ pszCle,PSZ pszValue)
{
BOOL bResult = FALSE;
LONG     lRetour;
HKEY     hHandleCle,hHandleCleData;
ULONG    ulDisposition;
USHORT   usRet = SECURE_NOT_OK;
CHAR     acPath[MAX_PATH+1];

	// ouverture de la sous clé dans la registry
	lRetour = RegOpenKeyEx ( SECURE_REG_CLE,
							 "SOFTWARE\\TECHNILOG\\",
							 0,
							 KEY_CREATE_SUB_KEY,
							 &hHandleCle);

	if (lRetour == ERROR_SUCCESS)
	{
		// Création d'une autre sous clé correspondant au server et à la clé
		// (si la sous clé existe déjà, ça revient à une simple ouverture)
		sprintf(acPath,"DEVIOparameters\\%s",pszServerName);

		lRetour = RegCreateKeyEx ( hHandleCle,
								   acPath,
								   0,
								   NULL,
								   REG_OPTION_NON_VOLATILE,
								   KEY_SET_VALUE | KEY_QUERY_VALUE,
								   NULL,
								   &hHandleCleData,
								   &ulDisposition);

		if (lRetour == ERROR_SUCCESS)
		{
			// la sous clé correspondant au produit est ouverte

			// on y met la clé (logicielle)
			lRetour = RegSetValueEx ( hHandleCleData,
									  pszCle,
								      0,
									  REG_SZ,
									  pszValue,
									  (DWORD)(strlen(pszValue)+1));
			if (lRetour == ERROR_SUCCESS)
			{
				bResult = TRUE ;
			}
	
			RegCloseKey (hHandleCleData);
		}

		RegCloseKey (hHandleCle);
	}

return(bResult);
}




VOID main(INT Argc,CHAR *Argv[] )
{
	__try
	{
		USHORT usErreur ;
		DWORD	dwDevIOThreadEvenementID;	// ID du thread d'événements.
		HANDLE  hDevIOThreadEvenements;		// Handle du thread d'événements..
		USHORT usInitialisationType;
		_DEVIO_CLIENT_HANDLE  hDevIOClient ; // handle du client créer
		_DEVIO_VERSION sDevIOVersion;
		USHORT usFamillyNumber;
		ULONG	ulStartTickCount;
		ULONG	ulStopTickCount;
		BOOL    bStop = FALSE;
		BOOL	bArgServerName = FALSE;
		PSZ		pszPath;
		USHORT  usCmp=0, usCmpArg=0;
		CHAR cTouche;
		DWORD			dwLevel,dwFlags;
		CHAR pszServerName[LENMNEMO+1];
		CHAR pszArguments[MAX_PATH+1];
		CHAR pszArgumentsTemp[MAX_PATH+1];
		INT   ArgcReg = 0;
		PCHAR ArgvReg[100];
		PSZ   pszString,pszString2;
		USHORT	usCmpReg=0;

		// inhiber les arrêts du module sur fermeture session.
		SetConsoleCtrlHandler((PFNSIGHANDLER)InitHandlerRoutine,TRUE);
		GetProcessShutdownParameters(&dwLevel,&dwFlags);
		SetProcessShutdownParameters(dwLevel,SHUTDOWN_NORETRY);

		// par défaut pour ne pas saisir.
		strcpy(pszRepBase,"\\devio\\data\\basesdetests\\simulation_1");
		usInitialisationType = DEVIO_START_HOT ; // HOT remplace COLD idem ServerWin
		
		// nom du serveur par défaut.
		strcpy(pszServerName,DEVIO_NAME_SERVEUR);



		usErreur = DevIOGetVersion(&sDevIOVersion);

		if(!usErreur)
		{
			printf("\n Id	: <%s>",sDevIOVersion.achId);
			printf("\n Name : <%s>",sDevIOVersion.achName);
			printf("\n Version  : <%u>",sDevIOVersion.usVersion);
			printf("\n Revision : <%u>",sDevIOVersion.usRevision);
		}

		
		// Lecture de la ligne de commande
		while(usCmp < Argc)
		{
			if(stricmp(Argv[usCmp],"-SERVER")==0)
			{
				if(strlen(Argv[usCmp+1]) < LENMNEMO)
				{
					strcpy(pszServerName,Argv[usCmp+1]);
				}
				else
				{
					printf("\n nom du serveur <%s> trop long !!");
				}
				bArgServerName=1;
				usCmp += 1 ;
			}

			if(stricmp(Argv[usCmp],"-BASE")==0)
			{
				strcpy(pszRepBase,Argv[usCmp+1]);
				// enregistrement base de registre
				DevioSetInRegistryDevIOServer(pszServerName,
												"PATH_BASE",pszRepBase);
				usCmp += 1 ;
			}
		
			/*if(stricmp(Argv[usCmp],"-BIN")==0)
			{
				strcpy(pszRepBin,Argv[usCmp+1]);
				// positioner pour DevIOb
				pszPath = DevIOSetGetBinPath(pszRepBin);
				usCmp += 1 ;
			}*/

			if(stricmp(Argv[usCmp],"-ARCHIVE")==0)
			{
				strcpy(pszRepArchive,Argv[usCmp+1]);
				pszPath = DevIOSetGetArchivePath(pszRepArchive);
				printf("\n Archive	: (%s)",pszRepArchive);
				usCmp += 1 ;
			}

			if(stricmp(Argv[usCmp],"-START_COLD")==0)	
			{
				usInitialisationType = DEVIO_START_COLD ;
			}

			if(stricmp(Argv[usCmp],"-START_HOT")==0)	
			{
				usInitialisationType = DEVIO_START_HOT ;
			}

			if(stricmp(Argv[usCmp],"-START_DEFAULT")==0)	
			{
				usInitialisationType = DEVIO_START_DEFAULT ;
			}

			if(stricmp(Argv[usCmp],"-START_CONFIGURATION")==0)	
			{
				usInitialisationType = DEVIO_START_CONFIGURATION ;
			}
		

			usCmp += 1 ;
		}
		
		
		// des arguments sont passés au serveur, en plus du nom du serveur : on les enregistre dans la registry
		// sous le nom spécifique du serveur ou sous le nom par défault DEVIO_SRV...
		if (Argc>=2) 
		{
			if(((bArgServerName == TRUE) && (Argc>3) ) || (bArgServerName == FALSE)) // pour ne pas ecraser les arguments
			{
		
				strcpy(pszArguments,Argv[1]);
				for(usCmpArg=2;usCmpArg < Argc;usCmpArg++)
				{
					sprintf(pszArgumentsTemp,"%s %s ",pszArguments,Argv[usCmpArg]);
					strcpy(pszArguments,pszArgumentsTemp);
				}

				DevioSetInRegistryDevIOServer(pszServerName,"ARGUMENTS",pszArguments);
			}
		}
		// Lecture dans la base de registres

		// trouver la base pour  ce serveur 
		DevioSearchInRegistryDevIOServer(pszServerName,"PATH_BASE",pszRepBase);
		
		// trouver les argument de ce serveur : par défaut sous TECHNILOG\DevioParameters\DEVIOSRV;
		if(DevioSearchInRegistryDevIOServer(pszServerName,"ARGUMENTS",pszRegArg));
		{
			
			//on reconstruit un tableau de chaine 
			//à la manière de ce qui est passé au argument du main.
			if(pszRegArg)
			{
				pszString2 = pszRegArg;
				do
				{
					pszString = strchr(pszString2,' ');
					if(pszString)
					{
						*pszString = 0;
					}
					ArgvReg[ArgcReg] = pszString2; //pour chaque élément on pointe sur une chaine  
					ArgcReg++;	//on incrémente le nombre d'argument
					if(pszString)
					 pszString2 = &pszString[1];			
				}while((pszString != NULL)&&(ArgcReg < 100));
				// CF 21/10/04 ajout traitement idem Argc et Argv
				
				while(usCmpReg < ArgcReg)
				{

					if(stricmp(ArgvReg[usCmp],"-ARCHIVE")==0)
					{
						strcpy(pszRepArchive,ArgvReg[usCmp+1]);
						pszPath = DevIOSetGetArchivePath(pszRepArchive);
						printf("\n Archive	: (%s)",pszRepArchive);
						usCmpReg += 1 ;
					}

					if(stricmp(ArgvReg[usCmpReg],"-START_COLD")==0)	
					{
						usInitialisationType = DEVIO_START_COLD ;
					}

					if(stricmp(ArgvReg[usCmpReg],"-START_HOT")==0)	
					{
						usInitialisationType = DEVIO_START_HOT ;
					}

					if(stricmp(ArgvReg[usCmpReg],"-START_DEFAULT")==0)	
					{
						usInitialisationType = DEVIO_START_DEFAULT ;
					}

					if(stricmp(ArgvReg[usCmpReg],"-START_CONFIGURATION")==0)	
					{
						usInitialisationType = DEVIO_START_CONFIGURATION ;
					}
				

					usCmpReg += 1 ;
				}

				DevIOArgument(ArgcReg,ArgvReg);
			}

		}


		// les binaires de devio sont communs à toutes les instances 
		//	de DevI/O sur une même machine
		// le chemin est enregistré au SETUP dans la registry
		// par défaut on utilise ce chemin qui peut être surpassé par les options de
		// lancement en argument -BIN "pathbin"
		if(DevioSearchInRegistryDevIO("PATH_BIN",pszRepBin))
		{
			if(pszRepBin)
				pszPath = DevIOSetGetBinPath(pszRepBin);
		}


		printf("\n\n Base : (%s)",pszRepBase);
		printf("\n Bin	: (%s)",pszRepBin);

		// modfication des arguments de lancements
		DevIOArgument(Argc,Argv);

		printf("\n\n Start...");
					
		ulStartTickCount = GetTickCount();

		for(usFamillyNumber = DEVIO_NO_EVENT ; usFamillyNumber <= DEVIO_ALWAY_EVENT ; usFamillyNumber++)
			{
			DevIOStartEvent(usFamillyNumber);
			}

		ulStopTickCount = GetTickCount();

		printf("... %lu ms",ulStopTickCount-ulStartTickCount);
					

		printf("\n Start thread event ");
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
			printf("\n Initialisation ");

			switch(usInitialisationType)
			{
			case DEVIO_START_HOT  :
				printf("START_HOT");
				break;
			case  DEVIO_START_COLD:
				printf("START_COLD");
				break;
			case DEVIO_START_DEFAULT :
				printf("START_DEFAULT");
				break;
			}

			printf("...");

			// Init du nom du serveur DevI/O
			printf("\n Serveur <%s>",DevIOSetGetServerName(pszServerName));

			DevIOSetIdentityLongName( TRUE );

			// lancement de DevIO ou connexion à Devio si un client est déja présent.
			ulStartTickCount = GetTickCount();
			usErreur = DevIOStart(pszRepBase,usInitialisationType,&hDevIOClient);				
			ulStopTickCount = GetTickCount();

			printf(" Retour %s en %lu ms",DevIOStatus2Text(usErreur),
												ulStopTickCount-ulStartTickCount);
		}
		else
		{
			printf("\n Erreur sur non lancement du thread d'écoute événements");
			bArretClient = TRUE ;
		}

		while(!bArretClient) 
		{
			cTouche = getch();

			if(cTouche == 27)
			{
				cTouche = getch();

				if((cTouche == 's') || ((cTouche == 'q')))
				{
					// ECHAPPE + s => arrêt
					bArretClient = TRUE;
				}
			}
		}
		
		// arrêt du client et de DevIO si dernier client
		// arret du thread d'événements
		printf("\n Stop DevI/O...");

		ulStartTickCount = GetTickCount();
		usErreur = DevIOStop(hDevIOClient);
		ulStopTickCount = GetTickCount();

		bStop = TRUE ; // pour tolérer l'aret du programme de test
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}
}
