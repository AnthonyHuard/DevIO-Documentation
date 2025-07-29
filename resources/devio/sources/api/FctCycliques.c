/******************************************************************************/
//
// NOM DU FICHIER: FctCyclique
//								
//   COMMENTAIRES:				
//
// Fichier des fonctions déclanchées cycliquement par le SREVEUR DEVIO
//	- Chronomètre
//  - RAZ totalisateurs..
//
//   COMPILATION :	
//					
//   LIBRAIRIE   :	
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette -    E.DECKE			22/01/2002
//	Produit déposé APP
//
/******************************************************************************/
#define _DEVIO_API_

#define INCL_BASE

#include <windows.h>	       // déclarations OS2
#include <psapi.h>
#include "nsecure.h"

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>
#ifdef _M_AMD64
#include <inttypes.h>
#endif

#include <sys\types.h>
#include <sys\stat.h>

#include "servren.h"
#include "serv.h"

#include "DevIO.h"
#include "DevIoKit.h"

#include "DevIO_srv.h"

#include "deviord.h"

// base de temps pour entretient des chronomètres.
#define DEVIO_CYCLE_RESOLUTION 100
ULONG ulDevIOChronoResolution = DEVIO_CYCLE_RESOLUTION ;
// Ajout Test version DEMO CF 01/02/05
extern BOOL	bVersionDemo;

// Fonction de test des franchissements horaire :seconde, minute, heure, jour, semaine,
// mois, année.
// Remise à zéro des totalisateurs associés à la tranche écoulée
struct tm sLastTime;

extern 	VOID DevIOFctPeriodicRW(BOOL  bDBChange);
extern  DOUBLE dAbsolue(DOUBLE fDouble);

extern HANDLE G_hMutexConnectionTask;

extern VOID DevIOReInitEquipmentCallConnectTask(DEVIO_OBJECT_NUMBER usEquipmentNumber, USHORT usStatus);

extern USHORT DevioRedundancyVersion (time_t ulTime);
extern USHORT DevioRedundancyMessageLife (time_t ulTime);
extern VOID DevioSetHistoPending(VOID);
extern VOID DevioSetDataUpdated(VOID);
extern VOID DevIOProcessConnectionTasks(ULONG ulCycleValue);

extern LONG lMutLogCnxInitializing;
extern BOOL bMutLogCnxInitialized;
extern CRITICAL_SECTION hmutLogCnx;
extern USHORT DevIOIndexPollRequests(ULONG ulTimeout);

USHORT usCmpMinutes=1;// on va faire une action toutes les X minutes, mais après X minutes de lancement minimum..

VOID DevIOChangeSeconde(_DEVIO_TIME sTime)
{
DEVIO_OBJECT_NUMBER usCmpData;

	// franchissement seconde

	// RAZ des chronos
	for(usCmpData = 0 ; 
		usCmpData < sDevIODb[DEVIO_DATA_CHRONOMETER].ulNumber ;
		usCmpData++)
	{
		if(sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[usCmpData].adValue[DEVIO_SECOND]
					!= 0.0)
		{
			// RAZ du totalisateur
			sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[usCmpData].adValue[DEVIO_SECOND]
					= 0.0 ;
		}
	}
	// RAZ des compteurs
	for(usCmpData = 0 ; 
		usCmpData < sDevIODb[DEVIO_DATA_COUNTER].ulNumber ;
		usCmpData++)
	{
		if(sDevIODb[DEVIO_DATA_COUNTER].sMem.psCounter[usCmpData].adValue[DEVIO_SECOND]
					!= 0.0)
		{
			// RAZ du totalisateur
			sDevIODb[DEVIO_DATA_COUNTER].sMem.psCounter[usCmpData].adValue[DEVIO_SECOND]
					= 0.0 ;
		}
	}

}


VOID DevIOChangeMinute(_DEVIO_TIME sTime)
{
_DEVIO_PASSPORT	sPassport;
_DEVIO_VALUE sValue;
DEVIO_OBJECT_NUMBER usCmpData;
USHORT usErreur;

	if((usCmpMinutes++ % 5) == 0)
	{
		// Toutes les 5 minutes : ordre de réinitialisation des taches TAPI pour tenter de récupérer les MODEMs PERDUS :
		// Toutes les applications Tapi doivent être simulténéments fermées pour récupérer les MODEM en OPEN_ERROR (et oui merci Bill)
		// ED : a valider en entrant, sortant, repos.... DevIOCanalInterfaceRestart("DEVIOICTAPIHAYES.exe");
	}


	// franchissement minute
	for(usCmpData = 0 ; 
		usCmpData < sDevIODb[DEVIO_DATA_CHRONOMETER].ulNumber ;
		usCmpData++)
	{
		if(sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[usCmpData].adValue[DEVIO_MINUTE]
					!= 0.0)
		{
			// le chrono tourne ou a tourné
			sValue =  sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[usCmpData].sValue;
			// récupérer tous les adress DB liées à cette données et son
			// identité (Handle, type, num...
			usErreur = DevIOGetPassport("",
						sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[usCmpData].sHeader.hHandle,
						&sPassport) ;

			if(!usErreur)
			{
				// Si les totalisateurs doivent être remontés
				if(!sDevIOInitialisation.bNoRefreshTotByMinute)
				{
					// Provoquer un changement de valeur : pdValue
					// sValue non utilisée
					DevIOEventAndClients(&sPassport,sValue,NULL,DEVIO_OK,sTime,
						sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[usCmpData].adValue[DEVIO_COURANT], HISTO_RECORD_TYPE_MEASURE_STATE_ALARM, FALSE
						);
				}

				// RAZ du totalisateur
				sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[usCmpData].adValue[DEVIO_MINUTE]
					= 0.0 ;

				// le chrono est à zéro
				sValue =  sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[usCmpData].sValue;
				// Si les totalisateurs doivent être remontés
				if(!sDevIOInitialisation.bNoRefreshTotByMinute)
				{
					// Provoquer un changement de valeur : pdValue
					// sValue non utilisée
					DevIOEventAndClients(&sPassport,sValue,NULL,DEVIO_OK,sTime,
						sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[usCmpData].adValue[DEVIO_COURANT], HISTO_RECORD_TYPE_MEASURE_STATE_ALARM, FALSE
						);
				}
			}
		}
	}

	for(usCmpData = 0 ; 
		usCmpData < sDevIODb[DEVIO_DATA_COUNTER].ulNumber ;
		usCmpData++)
	{
		if(sDevIODb[DEVIO_DATA_COUNTER].sMem.psCounter[usCmpData].adValue[DEVIO_MINUTE]
					!= 0.0)
		{
			// le compteur s'est incrémenté 
			sValue =  sDevIODb[DEVIO_DATA_COUNTER].sMem.psCounter[usCmpData].sValue;
			// récupérer tous les adress DB liées à cette données et son
			// identité (Handle, type, num...
			usErreur = DevIOGetPassport("",
						sDevIODb[DEVIO_DATA_COUNTER].sMem.psCounter[usCmpData].sHeader.hHandle,
						&sPassport) ;

			if(!usErreur)
			{
				// Si les totalisateurs doivent être remontés
				if(!sDevIOInitialisation.bNoRefreshTotByMinute)
				{
					// Provoquer un changement de valeur : pdValue
					// sValue non utilisée
					DevIOEventAndClients(&sPassport,sValue,NULL,DEVIO_OK,sTime,
						sDevIODb[DEVIO_DATA_COUNTER].sMem.psCounter[usCmpData].adValue[DEVIO_COURANT], HISTO_RECORD_TYPE_MEASURE_STATE_ALARM, FALSE
						);
				}

				// RAZ du totalisateur
				sDevIODb[DEVIO_DATA_COUNTER].sMem.psCounter[usCmpData].adValue[DEVIO_MINUTE]
					= 0.0 ;

				// le compteur est à zéro
				sValue =  sDevIODb[DEVIO_DATA_COUNTER].sMem.psCounter[usCmpData].sValue;

				// Si les totalisateurs doivent être remontés
				if(!sDevIOInitialisation.bNoRefreshTotByMinute)
				{
					// Provoquer un changement de valeur : pdValue
					// sValue non utilisée
					DevIOEventAndClients(&sPassport,sValue,NULL,DEVIO_OK,sTime,
						sDevIODb[DEVIO_DATA_COUNTER].sMem.psCounter[usCmpData].adValue[DEVIO_COURANT], HISTO_RECORD_TYPE_MEASURE_STATE_ALARM, FALSE
						);
				}
			}
		}
	}

}

VOID DevIOChangeHeure(_DEVIO_TIME sTime)
{
_DEVIO_PASSPORT	sPassport;
_DEVIO_VALUE sValue;
DEVIO_OBJECT_NUMBER usCmpData;
USHORT usErreur;

	// franchissement heure
	for(usCmpData = 0 ; 
		usCmpData < sDevIODb[DEVIO_DATA_CHRONOMETER].ulNumber ;
		usCmpData++)
	{
		if(sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[usCmpData].adValue[DEVIO_HOUR]
					!= 0.0)
		{
			// le chrono tourne ou a tourné
			sValue =  sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[usCmpData].sValue;
			// récupérer tous les adress DB liées à cette données et son
			// identité (Handle, type, num...
			usErreur = DevIOGetPassport("",
						sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[usCmpData].sHeader.hHandle,
						&sPassport) ;

			if(!usErreur)
			{
				// Si les totalisateurs doivent être remontés
				if(!sDevIOInitialisation.bNoRefreshTotByMinute)
				{
					// Provoquer un changement de valeur : pdValue
					// sValue non utilisée
					DevIOEventAndClients(&sPassport,sValue,NULL,DEVIO_OK,sTime,
						sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[usCmpData].adValue[DEVIO_COURANT], HISTO_RECORD_TYPE_MEASURE_STATE_ALARM, FALSE
						);
				}

				// RAZ du totalisateur
				sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[usCmpData].adValue[DEVIO_HOUR]
					= 0.0 ;

				// le chrono est à zéro
				sValue =  sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[usCmpData].sValue;
				// Si les totalisateurs doivent être remontés
				if(!sDevIOInitialisation.bNoRefreshTotByMinute)
				{
					// Provoquer un changement de valeur : pdValue
					// sValue non utilisée
					DevIOEventAndClients(&sPassport,sValue,NULL,DEVIO_OK,sTime,
						sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[usCmpData].adValue[DEVIO_COURANT], HISTO_RECORD_TYPE_MEASURE_STATE_ALARM, FALSE
						);
				}

			}
		}
	}

	for(usCmpData = 0 ; 
		usCmpData < sDevIODb[DEVIO_DATA_COUNTER].ulNumber ;
		usCmpData++)
	{
		if(sDevIODb[DEVIO_DATA_COUNTER].sMem.psCounter[usCmpData].adValue[DEVIO_HOUR]
					!= 0.0)
		{
			// le compteur s'est incrémenté 
			sValue =  sDevIODb[DEVIO_DATA_COUNTER].sMem.psCounter[usCmpData].sValue ;
			// récupérer tous les adress DB liées à cette données et son
			// identité (Handle, type, num...
			usErreur = DevIOGetPassport("",
						sDevIODb[DEVIO_DATA_COUNTER].sMem.psCounter[usCmpData].sHeader.hHandle,
						&sPassport) ;

			if(!usErreur)
			{
				// Si les totalisateurs doivent être remontés
				if(!sDevIOInitialisation.bNoRefreshTotByMinute)
				{
					// Provoquer un changement de valeur : pdValue
					// sValue non utilisée
					DevIOEventAndClients(&sPassport,sValue,NULL,DEVIO_OK,sTime,
						sDevIODb[DEVIO_DATA_COUNTER].sMem.psCounter[usCmpData].adValue[DEVIO_COURANT], HISTO_RECORD_TYPE_MEASURE_STATE_ALARM, FALSE
						);
				}

				// RAZ du totalisateur
				sDevIODb[DEVIO_DATA_COUNTER].sMem.psCounter[usCmpData].adValue[DEVIO_HOUR]
					= 0.0 ;
				
				// le compteur est à zéro
				sValue =  sDevIODb[DEVIO_DATA_COUNTER].sMem.psCounter[usCmpData].sValue;

				// Si les totalisateurs doivent être remontés
				if(!sDevIOInitialisation.bNoRefreshTotByMinute)
				{
					// Provoquer un changement de valeur : pdValue
					// sValue non utilisée
					DevIOEventAndClients(&sPassport,sValue,NULL,DEVIO_OK,sTime,
						sDevIODb[DEVIO_DATA_COUNTER].sMem.psCounter[usCmpData].adValue[DEVIO_COURANT], HISTO_RECORD_TYPE_MEASURE_STATE_ALARM, FALSE
						);
				}


			}
		}
	}


	if (bMutLogCnxInitialized == FALSE)
	{
		// Mutex (spinlock) pour proteger la creation du mutex
		while (InterlockedCompareExchange(&lMutLogCnxInitializing, 1, 0) != 0)
			Sleep(0);
		// Retester après la sortie de la boucle
		if (bMutLogCnxInitialized == FALSE)
		{
			InitializeCriticalSection( &hmutLogCnx );
			bMutLogCnxInitialized = TRUE;
			lMutLogCnxInitializing = 0;
		}
	}
	EnterCriticalSection( &hmutLogCnx );
	// fichier horaire des connexions
	if (sDevIOInitialisation.hFileLogCnx)
	{
		fclose (sDevIOInitialisation.hFileLogCnx);
		sDevIOInitialisation.hFileLogCnx = NULL;
	}
	LeaveCriticalSection( &hmutLogCnx );
}

VOID DevIOChangeJour(_DEVIO_TIME sTime)
{
_DEVIO_PASSPORT	sPassport;
_DEVIO_VALUE sValue;
DEVIO_OBJECT_NUMBER usCmpData;
USHORT usErreur;

	// franchissement jour
	for(usCmpData = 0 ; 
		usCmpData < sDevIODb[DEVIO_DATA_CHRONOMETER].ulNumber ;
		usCmpData++)
	{
		if(sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[usCmpData].adValue[DEVIO_DAY]
					!= 0.0)
		{
			// le chrono tourne ou a tourné
			sValue =  sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[usCmpData].sValue;
			// récupérer tous les adress DB liées à cette données et son
			// identité (Handle, type, num...
			usErreur = DevIOGetPassport("",
						sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[usCmpData].sHeader.hHandle,
						&sPassport) ;

			if(!usErreur)
			{
				// Si les totalisateurs doivent être remontés
				if(!sDevIOInitialisation.bNoRefreshTotByMinute)
				{
					// Provoquer un changement de valeur : pdValue
					// sValue non utilisée
					DevIOEventAndClients(&sPassport,sValue,NULL,DEVIO_OK,sTime,
						sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[usCmpData].adValue[DEVIO_COURANT], HISTO_RECORD_TYPE_MEASURE_STATE_ALARM, FALSE
						);
				}

				// RAZ du totalisateur
				sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[usCmpData].adValue[DEVIO_DAY]
					= 0.0 ;

				// le chrono est à zéro
				sValue =  sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[usCmpData].sValue;
				// Si les totalisateurs doivent être remontés
				if(!sDevIOInitialisation.bNoRefreshTotByMinute)
				{
					// Provoquer un changement de valeur : pdValue
					// sValue non utilisée
					DevIOEventAndClients(&sPassport,sValue,NULL,DEVIO_OK,sTime,
						sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[usCmpData].adValue[DEVIO_COURANT], HISTO_RECORD_TYPE_MEASURE_STATE_ALARM, FALSE
						);
				}

			}
		}
	}

	for(usCmpData = 0 ; 
		usCmpData < sDevIODb[DEVIO_DATA_COUNTER].ulNumber ;
		usCmpData++)
	{
		if(sDevIODb[DEVIO_DATA_COUNTER].sMem.psCounter[usCmpData].adValue[DEVIO_DAY]
					!= 0.0)
		{
			// le compteur s'est incrémenté 
			sValue =  sDevIODb[DEVIO_DATA_COUNTER].sMem.psCounter[usCmpData].sValue ;
			// récupérer tous les adress DB liées à cette données et son
			// identité (Handle, type, num...
			usErreur = DevIOGetPassport("",
						sDevIODb[DEVIO_DATA_COUNTER].sMem.psCounter[usCmpData].sHeader.hHandle,
						&sPassport) ;

			if(!usErreur)
			{
				// Si les totalisateurs doivent être remontés
				if(!sDevIOInitialisation.bNoRefreshTotByMinute)
				{
					// Provoquer un changement de valeur : pdValue
					// sValue non utilisée
					DevIOEventAndClients(&sPassport,sValue,NULL,DEVIO_OK,sTime,
						sDevIODb[DEVIO_DATA_COUNTER].sMem.psCounter[usCmpData].adValue[DEVIO_COURANT], HISTO_RECORD_TYPE_MEASURE_STATE_ALARM, FALSE
						);
				}

				// RAZ du totalisateur
				sDevIODb[DEVIO_DATA_COUNTER].sMem.psCounter[usCmpData].adValue[DEVIO_DAY]
					= 0.0 ;
				
				// le compteur est à zéro
				sValue =  sDevIODb[DEVIO_DATA_COUNTER].sMem.psCounter[usCmpData].sValue;

				// Si les totalisateurs doivent être remontés
				if(!sDevIOInitialisation.bNoRefreshTotByMinute)
				{
					// Provoquer un changement de valeur : pdValue
					// sValue non utilisée
					DevIOEventAndClients(&sPassport,sValue,NULL,DEVIO_OK,sTime,
						sDevIODb[DEVIO_DATA_COUNTER].sMem.psCounter[usCmpData].adValue[DEVIO_COURANT], HISTO_RECORD_TYPE_MEASURE_STATE_ALARM, FALSE
						);
				}


			}
		}
	}
}

VOID DevIOChangeSemaine(_DEVIO_TIME sTime)
{
_DEVIO_PASSPORT	sPassport;
_DEVIO_VALUE sValue;
DEVIO_OBJECT_NUMBER usCmpData;
USHORT usErreur;

	// franchissement Semaine
	for(usCmpData = 0 ; 
		usCmpData < sDevIODb[DEVIO_DATA_CHRONOMETER].ulNumber ;
		usCmpData++)
	{
		if(sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[usCmpData].adValue[DEVIO_WEEK]
					!= 0.0)
		{
			// le chrono tourne ou a tourné
			sValue =  sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[usCmpData].sValue;
			// récupérer tous les adress DB liées à cette données et son
			// identité (Handle, type, num...
			usErreur = DevIOGetPassport("",
						sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[usCmpData].sHeader.hHandle,
						&sPassport) ;

			if(!usErreur)
			{
				// Si les totalisateurs doivent être remontés
				if(!sDevIOInitialisation.bNoRefreshTotByMinute)
				{
					// Provoquer un changement de valeur : pdValue
					// sValue non utilisée
					DevIOEventAndClients(&sPassport,sValue,NULL,DEVIO_OK,sTime,
						sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[usCmpData].adValue[DEVIO_COURANT], HISTO_RECORD_TYPE_MEASURE_STATE_ALARM, FALSE
						);
				}

				// RAZ du totalisateur
				sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[usCmpData].adValue[DEVIO_WEEK]
					= 0.0 ;

				// le chrono est à zéro
				sValue =  sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[usCmpData].sValue;
				// Si les totalisateurs doivent être remontés
				if(!sDevIOInitialisation.bNoRefreshTotByMinute)
				{
					// Provoquer un changement de valeur : pdValue
					// sValue non utilisée
					DevIOEventAndClients(&sPassport,sValue,NULL,DEVIO_OK,sTime,
						sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[usCmpData].adValue[DEVIO_COURANT], HISTO_RECORD_TYPE_MEASURE_STATE_ALARM, FALSE
						);
				}

			}
		}
	}

	for(usCmpData = 0 ; 
		usCmpData < sDevIODb[DEVIO_DATA_COUNTER].ulNumber ;
		usCmpData++)
	{
		if(sDevIODb[DEVIO_DATA_COUNTER].sMem.psCounter[usCmpData].adValue[DEVIO_WEEK]
					!= 0.0)
		{
			// le compteur s'est incrémenté 
			sValue =  sDevIODb[DEVIO_DATA_COUNTER].sMem.psCounter[usCmpData].sValue ;
			// récupérer tous les adress DB liées à cette données et son
			// identité (Handle, type, num...
			usErreur = DevIOGetPassport("",
						sDevIODb[DEVIO_DATA_COUNTER].sMem.psCounter[usCmpData].sHeader.hHandle,
						&sPassport) ;

			if(!usErreur)
			{
				// Si les totalisateurs doivent être remontés
				if(!sDevIOInitialisation.bNoRefreshTotByMinute)
				{
					// Provoquer un changement de valeur : pdValue
					// sValue non utilisée
					DevIOEventAndClients(&sPassport,sValue,NULL,DEVIO_OK,sTime,
						sDevIODb[DEVIO_DATA_COUNTER].sMem.psCounter[usCmpData].adValue[DEVIO_COURANT], HISTO_RECORD_TYPE_MEASURE_STATE_ALARM, FALSE
						);
				}

				// RAZ du totalisateur
				sDevIODb[DEVIO_DATA_COUNTER].sMem.psCounter[usCmpData].adValue[DEVIO_WEEK]
					= 0.0 ;
				
				// le compteur est à zéro
				sValue =  sDevIODb[DEVIO_DATA_COUNTER].sMem.psCounter[usCmpData].sValue;

				// Si les totalisateurs doivent être remontés
				if(!sDevIOInitialisation.bNoRefreshTotByMinute)
				{
					// Provoquer un changement de valeur : pdValue
					// sValue non utilisée
					DevIOEventAndClients(&sPassport,sValue,NULL,DEVIO_OK,sTime,
						sDevIODb[DEVIO_DATA_COUNTER].sMem.psCounter[usCmpData].adValue[DEVIO_COURANT], HISTO_RECORD_TYPE_MEASURE_STATE_ALARM, FALSE
						);
				}


			}
		}
	}

}

VOID DevIOChangeMois(_DEVIO_TIME sTime)
{
_DEVIO_PASSPORT	sPassport;
_DEVIO_VALUE sValue;
DEVIO_OBJECT_NUMBER usCmpData;
USHORT usErreur;

	// franchissement mois
	for(usCmpData = 0 ; 
		usCmpData < sDevIODb[DEVIO_DATA_CHRONOMETER].ulNumber ;
		usCmpData++)
	{
		if(sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[usCmpData].adValue[DEVIO_MONTH]
					!= 0.0)
		{
			// le chrono tourne ou a tourné
			sValue =  sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[usCmpData].sValue;
			// récupérer tous les adress DB liées à cette données et son
			// identité (Handle, type, num...
			usErreur = DevIOGetPassport("",
						sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[usCmpData].sHeader.hHandle,
						&sPassport) ;

			if(!usErreur)
			{
				// Si les totalisateurs doivent être remontés
				if(!sDevIOInitialisation.bNoRefreshTotByMinute)
				{
					// Provoquer un changement de valeur : pdValue
					// sValue non utilisée
					DevIOEventAndClients(&sPassport,sValue,NULL,DEVIO_OK,sTime,
						sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[usCmpData].adValue[DEVIO_COURANT], HISTO_RECORD_TYPE_MEASURE_STATE_ALARM, FALSE
						);
				}

				// RAZ du totalisateur
				sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[usCmpData].adValue[DEVIO_MONTH]
					= 0.0 ;

				// le chrono est à zéro
				sValue =  sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[usCmpData].sValue;
				// Si les totalisateurs doivent être remontés
				if(!sDevIOInitialisation.bNoRefreshTotByMinute)
				{
					// Provoquer un changement de valeur : pdValue
					// sValue non utilisée
					DevIOEventAndClients(&sPassport,sValue,NULL,DEVIO_OK,sTime,
						sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[usCmpData].adValue[DEVIO_COURANT], HISTO_RECORD_TYPE_MEASURE_STATE_ALARM, FALSE
						);
				}

			}
		}
	}

	for(usCmpData = 0 ; 
		usCmpData < sDevIODb[DEVIO_DATA_COUNTER].ulNumber ;
		usCmpData++)
	{
		if(sDevIODb[DEVIO_DATA_COUNTER].sMem.psCounter[usCmpData].adValue[DEVIO_MONTH]
					!= 0.0)
		{
			// le compteur s'est incrémenté 
			sValue =  sDevIODb[DEVIO_DATA_COUNTER].sMem.psCounter[usCmpData].sValue ;
			// récupérer tous les adress DB liées à cette données et son
			// identité (Handle, type, num...
			usErreur = DevIOGetPassport("",
						sDevIODb[DEVIO_DATA_COUNTER].sMem.psCounter[usCmpData].sHeader.hHandle,
						&sPassport) ;

			if(!usErreur)
			{
				// Si les totalisateurs doivent être remontés
				if(!sDevIOInitialisation.bNoRefreshTotByMinute)
				{
					// Provoquer un changement de valeur : pdValue
					// sValue non utilisée
					DevIOEventAndClients(&sPassport,sValue,NULL,DEVIO_OK,sTime,
						sDevIODb[DEVIO_DATA_COUNTER].sMem.psCounter[usCmpData].adValue[DEVIO_COURANT], HISTO_RECORD_TYPE_MEASURE_STATE_ALARM, FALSE
						);
				}

				// RAZ du totalisateur
				sDevIODb[DEVIO_DATA_COUNTER].sMem.psCounter[usCmpData].adValue[DEVIO_MONTH]
					= 0.0 ;
				
				// le compteur est à zéro
				sValue =  sDevIODb[DEVIO_DATA_COUNTER].sMem.psCounter[usCmpData].sValue;

				// Si les totalisateurs doivent être remontés
				if(!sDevIOInitialisation.bNoRefreshTotByMinute)
				{
					// Provoquer un changement de valeur : pdValue
					// sValue non utilisée
					DevIOEventAndClients(&sPassport,sValue,NULL,DEVIO_OK,sTime,
						sDevIODb[DEVIO_DATA_COUNTER].sMem.psCounter[usCmpData].adValue[DEVIO_COURANT], HISTO_RECORD_TYPE_MEASURE_STATE_ALARM, FALSE
						);
				}


			}
		}
	}

}

VOID DevIOChangeAnnee(_DEVIO_TIME sTime)
{
_DEVIO_PASSPORT	sPassport;
_DEVIO_VALUE sValue;
DEVIO_OBJECT_NUMBER usCmpData;
USHORT usErreur;

	// franchissement année
	for(usCmpData = 0 ; 
		usCmpData < sDevIODb[DEVIO_DATA_CHRONOMETER].ulNumber ;
		usCmpData++)
	{
		if(sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[usCmpData].adValue[DEVIO_YEAR]
					!= 0.0)
		{
			// le chrono tourne ou a tourné
			sValue =  sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[usCmpData].sValue;
			// récupérer tous les adress DB liées à cette données et son
			// identité (Handle, type, num...
			usErreur = DevIOGetPassport("",
						sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[usCmpData].sHeader.hHandle,
						&sPassport) ;

			if(!usErreur)
			{
				// Si les totalisateurs doivent être remontés
				if(!sDevIOInitialisation.bNoRefreshTotByMinute)
				{
					// Provoquer un changement de valeur : pdValue
					// sValue non utilisée
					DevIOEventAndClients(&sPassport,sValue,NULL,DEVIO_OK,sTime,
						sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[usCmpData].adValue[DEVIO_COURANT], HISTO_RECORD_TYPE_MEASURE_STATE_ALARM, FALSE
						);
				}

				// RAZ du totalisateur
				sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[usCmpData].adValue[DEVIO_YEAR]
					= 0.0 ;

				// le chrono est à zéro
				sValue =  sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[usCmpData].sValue;
				// Si les totalisateurs doivent être remontés
				if(!sDevIOInitialisation.bNoRefreshTotByMinute)
				{
					// Provoquer un changement de valeur : pdValue
					// sValue non utilisée
					DevIOEventAndClients(&sPassport,sValue,NULL,DEVIO_OK,sTime,
						sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[usCmpData].adValue[DEVIO_COURANT], HISTO_RECORD_TYPE_MEASURE_STATE_ALARM, FALSE
						);
				}

			}
		}
	}

	for(usCmpData = 0 ; 
		usCmpData < sDevIODb[DEVIO_DATA_COUNTER].ulNumber ;
		usCmpData++)
	{
		if(sDevIODb[DEVIO_DATA_COUNTER].sMem.psCounter[usCmpData].adValue[DEVIO_YEAR]
					!= 0.0)
		{
			// le compteur s'est incrémenté 
			sValue =  sDevIODb[DEVIO_DATA_COUNTER].sMem.psCounter[usCmpData].sValue ;
			// récupérer tous les adress DB liées à cette données et son
			// identité (Handle, type, num...
			usErreur = DevIOGetPassport("",
						sDevIODb[DEVIO_DATA_COUNTER].sMem.psCounter[usCmpData].sHeader.hHandle,
						&sPassport) ;

			if(!usErreur)
			{
				// Si les totalisateurs doivent être remontés
				if(!sDevIOInitialisation.bNoRefreshTotByMinute)
				{
					// Provoquer un changement de valeur : pdValue
					// sValue non utilisée
					DevIOEventAndClients(&sPassport,sValue,NULL,DEVIO_OK,sTime,
						sDevIODb[DEVIO_DATA_COUNTER].sMem.psCounter[usCmpData].adValue[DEVIO_COURANT], HISTO_RECORD_TYPE_MEASURE_STATE_ALARM, FALSE
						);
				}

				// RAZ du totalisateur
				sDevIODb[DEVIO_DATA_COUNTER].sMem.psCounter[usCmpData].adValue[DEVIO_YEAR]
					= 0.0 ;
				
				// le compteur est à zéro
				sValue =  sDevIODb[DEVIO_DATA_COUNTER].sMem.psCounter[usCmpData].sValue;

				// Si les totalisateurs doivent être remontés
				if(!sDevIOInitialisation.bNoRefreshTotByMinute)
				{
					// Provoquer un changement de valeur : pdValue
					// sValue non utilisée
					DevIOEventAndClients(&sPassport,sValue,NULL,DEVIO_OK,sTime,
						sDevIODb[DEVIO_DATA_COUNTER].sMem.psCounter[usCmpData].adValue[DEVIO_COURANT], HISTO_RECORD_TYPE_MEASURE_STATE_ALARM, FALSE
						);
				}


			}
		}
	}

}

VOID DevIOTraiteFranchissementHoraire(VOID)
{
time_t ulHoro;
struct tm*  pstTime;
_DEVIO_TIME sTime;
_DEVIO_STATE usStateIO;
_DEVIO_TIME sTimeIO;
_DEVIO_VALUE sValueIO;

    // Lire la date et l'heure.
	time(&ulHoro);
    pstTime = localtime(&ulHoro);

    if(pstTime)
    {
		// datation de la variable
		DevIOGetTime(&sTime);

        if(pstTime->tm_sec != sLastTime.tm_sec)      /* seconds after the minute - [0,59] */
		{
			DevIOChangeSeconde(sTime);

			if(sDevIOInitialisation.bItpAllEquBySecond)
			{
				usStateIO  = DEVIO_OK;
				
				sTimeIO.ulTimeT = 0;  //  0 secondes : non utilisé
				sValueIO.d = 0.0 ; // non utilisé à ce stade.
				sTimeIO.usMs = 0 ; // 0 milliseconde
				DevIOInterpreteAllEquations(NULL, usStateIO,sTimeIO,sValueIO);
			}
		}

        if(pstTime->tm_min != sLastTime.tm_min)      /* minutes after the hour - [0,59] */
		{
			DevIOChangeMinute(sTime);

			// toute les minutes, on recalcule toutes les variables.
			// ATTENTION : les paramètres ne sont pas utilisés actuellement : ils sont donc non
			// pertinents.
			if(!sDevIOInitialisation.bNoItpAllEquByMinute && !sDevIOInitialisation.bItpAllEquBySecond)
			{
				usStateIO  = DEVIO_OK;
				
				sTimeIO.ulTimeT = 0;  //  0 secondes : non utilisé
				sValueIO.d = 0.0 ; // non utilisé à ce stade.
				sTimeIO.usMs = 0 ; // 0 milliseconde
				DevIOInterpreteAllEquations(NULL, usStateIO,sTimeIO,sValueIO);
			}

		}
        if(pstTime->tm_hour != sLastTime.tm_hour)    /* hours since midnight - [0,23] */
		{
			DevIOChangeHeure(sTime);
		}

        if(pstTime->tm_mday != sLastTime.tm_mday)    /* day of the month - [1,31] */
		{
			DevIOChangeJour(sTime);
		}

        if((pstTime->tm_wday != sLastTime.tm_wday) &&
			(pstTime->tm_wday == 1) ) // ATTENTION 0 = DIMANCHE							/* days since Sunday - [0,6] */
		{
			DevIOChangeSemaine(sTime);
		}

        if(pstTime->tm_mon != sLastTime.tm_mon)      /* months since January - [0,11] */
		{
			DevIOChangeMois(sTime);
		}

        if(pstTime->tm_year != sLastTime.tm_year)    /* years since 1900 */
		{
			DevIOChangeAnnee(sTime);
		}

		// mémorisation po/* daylight savings time flag */ur prochain tour;
		sLastTime = *pstTime ;	
	}
}

// Fonction Thread cyclique
// Incrémentation des chronomètres
//
DWORD WINAPI DevIOThreadFctCyclique(LPVOID unused)
{
ULONG					ulLastTickCount;
ULONG					ulCurrentTickCount;
ULONG					ulCycleValue ;
USHORT					usCmp;
DEVIO_OBJECT_NUMBER		usCmpChrono;
BOOL					bChangeChrono;
_DEVIO_PASSPORT			sPassport;
_DEVIO_VALUE			sValue;
_DEVIO_TIME				sTime;
USHORT					usErreur;
USHORT					usLastDBVersion=0;
BOOL					bDBChange;

	// prendre le nombre de millisecondes écoulée depuis le lancement de l'application
	ulLastTickCount = GetTickCount();

	usLastDBVersion = sDevIOInitialisation.usDBVersion; // au départ équivalent

	// DevIOLogMsg("DevIOThreadFctCyclique","Started...");												

	while(sDevIOInitialisation.usNbClients)
	{
		Sleep(ulDevIOChronoResolution);
		
		bDBChange= FALSE;// pour détection des reconfigurations à chaud

		usErreur = DevIoDBLock("DevIOThreadFctCyclique");

		if(!usErreur)
		{
			if(sDevIOInitialisation.usDBVersion != usLastDBVersion)
			{
				// la version de la base a évoluée... il faut recaler les éventuels PASSPORTS mémorisés pour certaines fonctions
				//	
				bDBChange= TRUE;

				usLastDBVersion = sDevIOInitialisation.usDBVersion ;
			}

			// prendre le nombre de millisecondes écoulée (on ne fait pa confiance
			// au Sleep qui n'est pas préci !!!!
			ulCurrentTickCount = GetTickCount();
			// temps écoulé en Ms depuis le  dernier cycle.
			ulCycleValue = ulCurrentTickCount - ulLastTickCount;

			// incrémenter les totalisateur de chronomètre en état RUN
			for(usCmpChrono = 0 ; usCmpChrono < sDevIODb[DEVIO_DATA_CHRONOMETER].ulNumber ;
																			usCmpChrono++)
			{
				// si le chronomètre n'est pas inhibé.
				if(!(sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psHeader->ulClients & DEVIO_SUSPEND))
				{
					if(sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[usCmpChrono].bRun)
					{
						// Chronomètre démarrer par sa formule de START
						for(usCmp = 0 ; usCmp < DEVIO_MAX_HOURS ; usCmp++)
						{
							// incrémenter les totalisateurs.
							sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[usCmpChrono].adValue[usCmp]
															+= ((DOUBLE)ulCycleValue) / 1000.0 ;
						}

						bChangeChrono=FALSE;
						// Pour chacun des totalisateurs du chrono
						for(usCmp = 0 ; usCmp < DEVIO_MAX_HOURS ; usCmp++)
						{
							// Si delta atteint
							if((sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[usCmpChrono].adDelta[usCmp] >= 0) &&
							   (dAbsolue(sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[usCmpChrono].adValue[usCmp] - 
										 sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[usCmpChrono].adReference[usCmp])
							    				 > sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[usCmpChrono].adDelta[usCmp]))
							{
								// Il y a changement et on mémorise la référence
								bChangeChrono = TRUE ;
								sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[usCmpChrono].adReference[usCmp] = 
												 sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[usCmpChrono].adValue[usCmp];
							}
						}

						// Si le chrono doit être remonté tout de suite 
						// (sur changement et non remontée cyclique toutes les minutes)
						if(sDevIOInitialisation.bNoRefreshTotByMinute && bChangeChrono)
						{
							sValue =  sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[usCmpChrono].sValue;
							usErreur = DevIOGetPassport("",
										sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[usCmpChrono].sHeader.hHandle,
										&sPassport) ;

							if(!usErreur)
							{
								// Provoquer un changement de valeur
								DevIOGetTime(&sTime);
								DevIOEventAndClients(&sPassport,sValue,NULL,DEVIO_OK,sTime,
									sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[usCmpChrono].adValue[DEVIO_COURANT], HISTO_RECORD_TYPE_MEASURE_STATE_ALARM, FALSE
									);
							}
						}
					}
				}
			}

			// sur franchissement seconde, minute, heure... faire une RAZ des compteurs
			// et chronomètres.
			DevIOTraiteFranchissementHoraire();
			
			//ED 09022003 pour diminuer charge CPU
			// lecture et écrituure cyclique..
			DevIOFctPeriodicRW(bDBChange);


			// Surveillance de l'activité des clients OPC, DDE, SNMP....
			
			// cycle en Ms
			sDevIOInitialisation.ulLastTimeClientWatchdog += ulCycleValue  ;

			if((sDevIOInitialisation.ulLastTimeClientWatchdog / 1000 ) >  
							sDevIOInitialisation.ulPeriodeClientWatchdog)
			{
				// la période est écoulée : les clients ont-ils incrémentés le WATCHDOG
				DevIOFctSurveillanceClients();

				sDevIOInitialisation.ulLastTimeClientWatchdog = 0L;
			}

			DevIOProcessConnectionTasks( ulCycleValue);
			
			// mémoriser pour calcul du temps éoulé au prochain cycle.
			ulLastTickCount = ulCurrentTickCount;

			DevIoDBUnLock("DevIOThreadFctCyclique");
		
			//DevioSetWatchdog();
		}
	}

	// un thread en moins..
	sDevIOClient.usNumberOfThreads -= 1 ;

	return 0;
}

typedef struct {
	HANDLE hProcess;
	BOOL bPrinted;
	PROCESS_MEMORY_COUNTERS previousPmc;
	LONGLONG lastCurrentTime;
	LONGLONG lastKernelTime;
	LONGLONG lastUserTime;
} PROCESS_CONTEXT, *PPROCESS_CONTEXT;

static PROCESS_CONTEXT serverContext = {0, {0}, 0, 0, 0 };
static int processorCount = -1;
VOID DevioPrintMemoryUsage2(PCHAR pHead, PCHAR pSep, HANDLE hProcess, PPROCESS_CONTEXT ctx, BOOL bForce)
{
	PROCESS_MEMORY_COUNTERS pmc;

	if (ctx->hProcess == 0)
		ctx->hProcess = hProcess;

	if (ctx->hProcess != hProcess)
		return;

	pmc.cb = sizeof pmc;
	if (GetProcessMemoryInfo(hProcess, &pmc, sizeof pmc))
	{
		if (bForce == TRUE ||
			(pmc.WorkingSetSize != ctx->previousPmc.WorkingSetSize ||
			pmc.PeakWorkingSetSize != ctx->previousPmc.PeakWorkingSetSize ||
			pmc.PagefileUsage != ctx->previousPmc.PagefileUsage ||
			pmc.PeakPagefileUsage != ctx->previousPmc.PeakPagefileUsage ))
		{
#if _M_AMD64
#define PRSIZE_T	"016"PRIXPTR
#else
#define PRSIZE_T	"08lX"
#endif

			DevIOLogMsg("DevioPrintMemoryUsage","%s%sPID: %5u - WorkingSetSize: 0x%"PRSIZE_T"%s - PeakWorkingSetSize: 0x%"PRSIZE_T"%s - PagefileUsage: 0x%"PRSIZE_T"%s - PeakPagefileUsage: 0x%"PRSIZE_T"%s",
					pHead,
					pSep,
					GetProcessId(hProcess),
					pmc.WorkingSetSize,
					pmc.WorkingSetSize != ctx->previousPmc.WorkingSetSize ? "*" : " ",
					pmc.PeakWorkingSetSize,
					pmc.PeakWorkingSetSize != ctx->previousPmc.PeakWorkingSetSize ? "*" : " ",
					pmc.PagefileUsage,
					pmc.PagefileUsage != ctx->previousPmc.PagefileUsage ? "*" : " ",
					pmc.PeakPagefileUsage,
					pmc.PeakPagefileUsage != ctx->previousPmc.PeakPagefileUsage ? "*" : " ");
			ctx->previousPmc = pmc;
		}
	}
}

VOID DevioGetCPUUsage(HANDLE hProcess, PPROCESS_CONTEXT ctx, double* ppcKernel, double* ppcUser)
{
	FILETIME currentTime, creationTime, exitTime, kernelTime, userTime;
	LONGLONG diffCurrent, diffKernel, diffUser;

	if (ctx->hProcess == 0)
		ctx->hProcess = hProcess;

	if (ctx->hProcess != hProcess)
		return;

	if (processorCount == -1)
	{
		SYSTEM_INFO systemInfo;
		GetSystemInfo(&systemInfo);
		processorCount = (int)systemInfo.dwNumberOfProcessors;
	}

	GetSystemTimeAsFileTime(&currentTime);
	GetProcessTimes(hProcess, &creationTime, &exitTime, &kernelTime, &userTime);

	if (ctx->lastCurrentTime == 0)
		ctx->lastCurrentTime = *(LONGLONG*)&creationTime;
	diffCurrent = (*(LONGLONG*)&currentTime - ctx->lastCurrentTime) * processorCount;
	diffKernel = *(LONGLONG*)&kernelTime - ctx->lastKernelTime;
	diffUser = *(LONGLONG*)&userTime - ctx->lastUserTime;

	*ppcKernel = 100.0 * diffKernel / diffCurrent;
	*ppcUser = 100.0 * diffUser / diffCurrent;

	ctx->lastCurrentTime = *(LONGLONG*)&currentTime;
	ctx->lastKernelTime = *(LONGLONG*)&kernelTime;
	ctx->lastUserTime = *(LONGLONG*)&userTime;
}

VOID DevioPrintCPUUsage2(PCHAR pHead, PCHAR pSep, HANDLE hProcess, PPROCESS_CONTEXT ctx)
{
	double pcKernel, pcUser;
	DevioGetCPUUsage(hProcess, ctx, &pcKernel, &pcUser);

	DevIOLogMsg("DevioPrintCPUUsage   ","%s%sPID: %5u - KernelTime: %6.2f%% - UserTime: %6.2f%% - TotalTime: %6.2f%%",
			pHead,
			pSep,
			GetProcessId(hProcess),
			pcKernel,
			pcUser,
			pcKernel + pcUser);
}

VOID DevioPrintMemoryUsage(PCHAR pHead)
{
	DevioPrintMemoryUsage2(pHead, "", GetCurrentProcess(), &serverContext, FALSE);
}

VOID DevioPrintCPUUsage(PCHAR pHead)
{
	DevioPrintCPUUsage2(pHead, "", GetCurrentProcess(), &serverContext);
}

static PPROCESS_CONTEXT processContexts = 0;
static int allocatedContexts = 0;
static int usedContexts = 0;
VOID DevioPrintOneProcessUsage(HANDLE hProcess, PPROCESS_CONTEXT ctx, PCHAR pchName)
{
USHORT usCmp2;

	for (usCmp2 = 0; usCmp2 < usedContexts; ++usCmp2)
	{
		if (ctx[usCmp2].hProcess == hProcess)
			break;
	}
	if (usCmp2 == usedContexts)
	{
		usedContexts += 1;
		memset(&ctx[usCmp2], 0, sizeof(PROCESS_CONTEXT));
		ctx[usCmp2].hProcess = hProcess;
	}
	DevioPrintMemoryUsage2(pchName, " - ", hProcess, &ctx[usCmp2], TRUE);
	DevioPrintCPUUsage2(pchName, " - " , hProcess, &ctx[usCmp2]);
	ctx[usCmp2].bPrinted = TRUE;
}

VOID DevioPrintAllProcessUsage()
{
_PDEVIO_EQUIPMENT_INTERFACE psEquipmentInterface;
_PDEVIO_CHANNEL	 pChannel ;
DEVIO_OBJECT_NUMBER usCmp, usCmp2, usNbIE = 0, usNbChannel = 0;

	DevIOLogMsg("DevioPrintAllProcessUsage", "%u IE, %u Channels configured", sDevIODb[DEVIO_EQUIPMENT_INTERFACE].ulNumber - 1, sDevIODb[DEVIO_CHANNEL].ulNumber - 1);

	if (usedContexts != sDevIODb[DEVIO_EQUIPMENT_INTERFACE].ulNumber + sDevIODb[DEVIO_CHANNEL].ulNumber)
	{
		if (allocatedContexts < sDevIODb[DEVIO_EQUIPMENT_INTERFACE].ulNumber + sDevIODb[DEVIO_CHANNEL].ulNumber)
		{
			allocatedContexts = 50 + sDevIODb[DEVIO_EQUIPMENT_INTERFACE].ulNumber + sDevIODb[DEVIO_CHANNEL].ulNumber;
			if (processContexts == 0)
				processContexts = (PPROCESS_CONTEXT)MemAlloc(sizeof(PROCESS_CONTEXT) * allocatedContexts);
			else
				processContexts = (PPROCESS_CONTEXT)MemRealloc(processContexts, sizeof(PROCESS_CONTEXT) * allocatedContexts);
		}
	}

	if (sDevIOInitialisation.bWDProcessRD == TRUE && sDevIOInitialisation.hWntHandleRedundancy != 0)
	{
		DevioPrintOneProcessUsage(sDevIOInitialisation.hWntHandleRedundancy, processContexts, "DevIORedundancy");
	}
	for(usCmp = 0 ; usCmp < sDevIODb[DEVIO_EQUIPMENT_INTERFACE].ulNumber ; usCmp++)
	{
		psEquipmentInterface = 
				&sDevIODb[DEVIO_EQUIPMENT_INTERFACE].sMem.psEquipmentInterface[usCmp];

		if(psEquipmentInterface->hWntHandle != 0)
		{
			usNbIE += 1;
			DevioPrintOneProcessUsage(psEquipmentInterface->hWntHandle, processContexts, psEquipmentInterface->sHeader.aucName);
		}
	}
	for(usCmp = 0 ; usCmp < sDevIODb[DEVIO_CHANNEL].ulNumber ; usCmp++)
	{
		pChannel = &(sDevIODb[DEVIO_CHANNEL].sMem.psChannel[usCmp]) ;

		if (pChannel->hWntHandle != 0)
		{
			usNbChannel += 1;
			DevioPrintOneProcessUsage(pChannel->hWntHandle, processContexts, pChannel->sHeader.aucName);
		}
	}
	usCmp2 = 0;
	while (usCmp2 < usedContexts)
	{
		if (processContexts[usCmp2].bPrinted == FALSE)
		{
			if (usCmp2 + 1 < usedContexts)
				memmove(&processContexts[usCmp2], &processContexts[usCmp2+1], sizeof(PROCESS_CONTEXT) * (usedContexts - usCmp2 - 1));
			usedContexts -= 1;
		}
		else
		{
			processContexts[usCmp2].bPrinted = FALSE;
			usCmp2 += 1;
		}
	}
	DevIOLogMsg("DevioPrintAllProcessUsage", "%u IE, %u Channels active", usNbIE, usNbChannel);
}

DWORD WINAPI DevIOThreadFctCyclique2(LPVOID unused)
{
ULONG					ulLastTickCount;
ULONG					ulCurrentTickCount;
ULONG					ulCycleValue ;
USHORT					usModulo = 1;
time_t					lTime;
time_t					ulMessageLife;
USHORT					usMemUsageCmp = 0;

time_t					ullTime = 0;
	// Pour s'assurer que le watchdog n'est pas retardé par un process consommateur de CPU
	SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_ABOVE_NORMAL);

	// prendre le nombre de millisecondes écoulée depuis le lancement de l'application
	ulLastTickCount = GetTickCount();

	DevIOLogMsg("DevIOThreadFctCyclique2","Started...");
	
	// init pour eviter le 1er message d'erreur de delai
	ulMessageLife = time( &ullTime );

	while(sDevIOInitialisation.usNbClients || !sDevIOInitialisation.bStopLifeMsgThread)
	{
		// ce thread n'a pas besoin d'être trop rapide (1s de delai est suffisant)
		Sleep( 1000 );

		// prendre le nombre de millisecondes écoulée (on ne fait pa confiance
		// au Sleep qui n'est pas préci !!!!
		ulCurrentTickCount = GetTickCount();
		// temps écoulé en Ms depuis le  dernier cycle.
		ulCycleValue = ulCurrentTickCount - ulLastTickCount;

		// ecriture d'1 fichier pour la version de la base en cours de fonctionnement
		// se baser sur la date heure de ce fichier pour les verifications
		// + envoie d'un message de vie
		lTime = time (&ullTime);
		ulMessageLife = lTime - ulMessageLife;

		if( ulMessageLife > DELAY_MESSAGE_LIFE_MSG )
			DevIOLogMsg("DevIOThreadFctCyclique2"," Big delay between message life sending: %lu seconds", ulMessageLife );

		DevioRedundancyVersion (lTime);
		DevioRedundancyMessageLife (lTime);

		ulMessageLife = lTime;

		// mémoriser pour calcul du temps éoulé au prochain cycle.
		ulLastTickCount = ulCurrentTickCount;

		DevioSetWatchdog();
		DevioSetHistoPending();
		DevioSetDataUpdated();
		++usMemUsageCmp;
		if (usMemUsageCmp >= 1)
		{
			DevioPrintMemoryUsage("");
			DevioPrintCPUUsage("");
			usMemUsageCmp = 0;
			if (sDevIOInitialisation.bProcessStatistics == TRUE)
			{
				DevioPrintAllProcessUsage();
			}
		}
		DevIOIndexPollRequests(sDevIOInitialisation.ulTimeOutInterface);
	}

	// un thread en moins..
	sDevIOClient.usNumberOfThreads -= 1 ;

	DevIOLogMsg("DevIOThreadFctCyclique2","Stopped...");												

	return 0;
}


// Fonction Thread 
// Evaluation du temps de demo restant
//
DWORD WINAPI DevIOThreadEvalDemo(_PDEVIO_CLIENT_HANDLE phDevIOClient)
{
USHORT				usErreur = DEVIO_OK;

	while(bVersionDemo)
	{
		Sleep(DEVIO_CYCLE_RESOLUTION);
		// Avons nous dépasser le temps de démo ?
		usErreur = SecureVerifState();
		switch (usErreur) 
			{
			case SECURE_STATE_DEMO :
				// On est toujours en démo, donc le temps n'est pas encore dépassé
				usErreur = DEVIO_OK;
				break;
			default :
				usErreur = DEVIO_NO_OK;
				break;
			}
		if (usErreur == DEVIO_NO_OK)
		{
		// FIN DU TEMPS DE DEMO

		// Il faut tout arrêter
		bVersionDemo = FALSE ; //??

		usErreur = DevIOStop(*phDevIOClient);  // handle du client créé

		}

	}

	// un thread en moins..
	sDevIOClient.usNumberOfThreads -= 1 ;
	Sleep(2000);
	exit(0);

}


DOUBLE GetDiskUsage(PSZ pszDisc)
{
DOUBLE diskUsage = -1;
BOOL  fResult;
ULARGE_INTEGER i64FreeBytesToCaller, i64TotalBytes, i64FreeBytes;

	fResult = GetDiskFreeSpaceEx(pszDisc,
		&i64FreeBytesToCaller,
		&i64TotalBytes,
		&i64FreeBytes);

	if (!fResult)
       return diskUsage;

	diskUsage = 100.0 - ((((double)i64FreeBytes.QuadPart) * 100.0) / (double)i64TotalBytes.QuadPart);

	return diskUsage;
}



// Fonction Thread 
// Evaluation de l'occupation de la place sur le disque de la Base de donné
//
DWORD WINAPI DevIOThreadDiskMonitoring(_PDEVIO_CLIENT_HANDLE phDevIOClient)
{
	USHORT	usErreur = DEVIO_OK;
	DOUBLE	DiskUsage;
	BOOL bStop=FALSE;

	while(!bStop)
	{
		Sleep(60000);
		DiskUsage = GetDiskUsage(sDevIOInitialisation.pszDataBase);

		if(DiskUsage > sDevIOInitialisation.usCriticalDisk)
		{
			DevIOLogMsg("DevIOThreadDiskMonitoring","Server stopped because disk usage = %.02f %% for \"%s\" ",DiskUsage,sDevIOInitialisation.pszDataBase);
			usErreur = DevIOStop2(*phDevIOClient, FALSE, TRUE); 
			bStop = TRUE;
		}
		else if(DiskUsage > sDevIOInitialisation.usWarningDisk)
		{
			DevIOLogMsg("DevIOThreadDiskMonitoring","Disk usage warning = %.02f %% for \"%s\" ",DiskUsage,sDevIOInitialisation.pszDataBase);
		}
		else if(DiskUsage < 0)
		{
			DevIOLogMsg("DevIOThreadDiskMonitoring","Error recovering disk usage for \"%s\" ",sDevIOInitialisation.pszDataBase);
		}
		else
		{
			DevIOLogMsg("DevIOThreadDiskMonitoring","Disk usage = %.02f %% for \"%s\" ",DiskUsage,sDevIOInitialisation.pszDataBase);
		}
		
	}
	// un thread en moins..
	sDevIOClient.usNumberOfThreads -= 1 ;
	DevIOLogMsg("DevIOThreadDiskMonitoring","Stopped...");
	Sleep(2000);
	exit(0);
}
