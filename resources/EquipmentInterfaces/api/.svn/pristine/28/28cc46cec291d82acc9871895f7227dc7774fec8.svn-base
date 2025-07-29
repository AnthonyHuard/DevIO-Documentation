/******************************************************************************/
//
// NOM DU FICHIER: watchdogprocess.c			
//								
//   COMMENTAIRES:				
//
//   Fichier des fonctions d'initialisation de DEVIO
//	
//
//   COMPILATION :	
//					
//   LIBRAIRIE   :	
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette -    E.DECKE			28/05/2004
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


extern VOID DevioRedundancyStopRequest ();
extern VOID DevIOSendInitIncomingCall( DEVIO_OBJECT_NUMBER usNumChannel, DEVIO_OBJECT_NUMBER usNumEqInterface );
extern USHORT DevIOIndexDeleteRequestsForQueue(LPCSTR pchName);
extern USHORT DevIOIndexPollRequestsPause();
extern USHORT DevIOIndexPollRequestsRestart();

VOID DevIOKillApiricProcess(PSZ pszMnemo)
{
USHORT usCmp;
USHORT usErreur,usIndice;
struct	s_ProcListDeclare *pProcList ;

	if(!(usErreur = ProcGetSeg(&pProcList) ))
	{
   		if(!(usErreur = ProcExiste(pszMnemo,&usIndice)))
		{
			// Le segment est a nous ??

			for(usCmp = 0 ; usCmp < MBX_MAX ; usCmp++)
    			{// On nettoie la liste des boites aux lettres:
    			if( 	(pProcList->Mbx[usCmp].NoProc == pProcList->Proc[usIndice].No)
    				&&	(strcmp(pProcList->Mbx[usCmp].Mnemo,"") != 0 ))
    				{
    				strcpy(pProcList->Mbx[usCmp].Mnemo,"") ;
    				pProcList->Mbx[usCmp].NoProc = 0 ;
    				pProcList->Mbx[usCmp].hQueue = 0 ;
    				pProcList->Mbx[usCmp].pMbx	 = NULLPTR ;
    				pProcList->NbreMbx			-= 1 ;
    				}
    			}
			strncpy(pProcList->Proc[usIndice].Mnemo,"",LENMNEMO);
			pProcList->Proc[usIndice].TypeRessource = 0 ;
			pProcList->Proc[usIndice].NoRessource	= 0 ;
			pProcList->Proc[usIndice].No			= 0 ;

			pProcList->Proc[usIndice].PidInfo.pid	= 0 ;
			pProcList->Proc[usIndice].PidInfo.tid	= 0 ;
			pProcList->Proc[usIndice].PidInfo.pidParent = 0 ;

			strncpy(pProcList->Proc[usIndice].Station,"",LENMNEMO);
			pProcList->NbreProc -= 1 ;
		}
	}
}



VOID DevIOCreateWatchDog(HANDLE hProcess)
{
	if(hProcess != NULL)
	{
		if(sDevIOInitialisation.pHandlesWatchDogProcess == NULL)
		{
			//  Pas de handles en surveillance : on alloue 
			sDevIOInitialisation.pHandlesWatchDogProcess = MemAlloc(sizeof(HANDLE))	;
		}
		else
		{
			// on realloue un en plus
			sDevIOInitialisation.pHandlesWatchDogProcess =
					MemRealloc(sDevIOInitialisation.pHandlesWatchDogProcess,
					(sDevIOInitialisation.usCmpWatchDogProcess + 1) * sizeof(HANDLE))	;
		}

		if(sDevIOInitialisation.pHandlesWatchDogProcess)
		{
			// un process en plus en surveillance
			sDevIOInitialisation.pHandlesWatchDogProcess[sDevIOInitialisation.usCmpWatchDogProcess] 
																		= hProcess;
			sDevIOInitialisation.usCmpWatchDogProcess += 1 ;
		}
		else
		{
			sDevIOInitialisation.usCmpWatchDogProcess =0 ;
		}
	}
}

VOID DevIOFreeWatchDog(VOID)
{
	// relache des HANDLE Sous surveillance
	sDevIOInitialisation.usCmpWatchDogProcess =0 ;
	//
	if(sDevIOInitialisation.pHandlesWatchDogProcess)
	{
		MemFree(sDevIOInitialisation.pHandlesWatchDogProcess);
		sDevIOInitialisation.pHandlesWatchDogProcess = NULL;
	}
}


VOID DevIoClearProcess(HANDLE hProcess)
{
_PDEVIO_EQUIPMENT_INTERFACE psEquipmentInterface;
_PDEVIO_CHANNEL	 pChannel ;
DEVIO_OBJECT_NUMBER usCmp ;
BOOL bFound = FALSE ;
UCHAR  achApiricName[LENMNEMO+1];

	for(usCmp = 0 ; usCmp < sDevIODb[DEVIO_EQUIPMENT_INTERFACE].ulNumber ; usCmp++)
	{
		// Surveiller toute les interfaces qui ont pu être charqées
		psEquipmentInterface = 
				&sDevIODb[DEVIO_EQUIPMENT_INTERFACE].sMem.psEquipmentInterface[usCmp];

		// le process a pu être créé ou non.. on démarre sa surveillance éventuelle...
		if(psEquipmentInterface->hWntHandle == hProcess)
		{
			DevIODisconnectAllEqForIE(usCmp);

			// C'est notre process. Il est arrété => handle à NULL et on signal son statut
			psEquipmentInterface->hWntHandle = NULL;

			// remise à zéro du nombre de services en cours de traitement...
			psEquipmentInterface->usNbCurrentServices = 0 ;

			//ED26032007 : pour permettre un même nom sur une même machine (multiserveur)
			sprintf(achApiricName,"%s%s",pszDevIONameServeur,psEquipmentInterface->sHeader.aucName);
			DevIOIndexDeleteRequestsForQueue(achApiricName);

			// fermeture boite aux lettres
			MbxClose(achApiricName);

			// suppression des références dans le segmen APIRIC..
			DevIOKillApiricProcess(achApiricName);

			DevIODbSetInterfaceEqStatut(psEquipmentInterface->sHeader.aucName,
									usCmp,DEVIO_TASK_STOP);
			bFound = TRUE;
			break;
		}
	}

	if(!bFound)
	{
		for(usCmp = 0 ; usCmp < sDevIODb[DEVIO_CHANNEL].ulNumber ; usCmp++)
		{
			// Surveiller toute les interfaces canaux qui ont pu être charqées
			pChannel = &(sDevIODb[DEVIO_CHANNEL].sMem.psChannel[usCmp]) ;
			// le process a pu être créé ou non.. on démarre sa surveillance éventuelle...
			if(pChannel->hWntHandle == hProcess)
			{
				DevIODisconnectAllEqForIC(usCmp);

				// C'est notre process. Il est arrété => handle à NULL et on signal son statut
				pChannel->hWntHandle = NULL;

				//ED26032007 : pour permettre un même nom sur une même machine (multiserveur)
				sprintf(achApiricName,"%s%s",pszDevIONameServeur,pChannel->sHeader.aucName);
				DevIOIndexDeleteRequestsForQueue(achApiricName);

				// fermeture boite aux lettres
				MbxClose(achApiricName);

				DevIOKillApiricProcess(achApiricName);

				DevIODbSetChannelStatut(pChannel->sHeader.aucName,
										usCmp,DEVIO_TASK_STOP, "" );

				break;
			}
		}
	}
}

VOID DevIoRestartProcess(HANDLE hProcess)
{
_PDEVIO_EQUIPMENT_INTERFACE psEquipmentInterface;
_PDEVIO_CHANNEL	 pChannel ;
DEVIO_OBJECT_NUMBER usCmp ;
BOOL bFound = FALSE ;
UCHAR  achApiricName[LENMNEMO+1];

	for(usCmp = 0 ; usCmp < sDevIODb[DEVIO_EQUIPMENT_INTERFACE].ulNumber ; usCmp++)
	{
		// Surveiller toute les interfaces qui ont pu être charqées
		psEquipmentInterface = 
				&sDevIODb[DEVIO_EQUIPMENT_INTERFACE].sMem.psEquipmentInterface[usCmp];

		// le process a pu être créé ou non.. on démarre sa surveillance éventuelle...
		if(psEquipmentInterface->hWntHandle == hProcess)
		{
			DevIODisconnectAllEqForIE(usCmp);

			// C'est notre process. Il est arrété => handle à NULL et on signal son statut
			psEquipmentInterface->hWntHandle = NULL;

			// remise à zéro du nombre de services en cours de traitement...
			psEquipmentInterface->usNbCurrentServices = 0;

			//ED26032007 : pour permettre un même nom sur une même machine (multiserveur)
			sprintf(achApiricName, "%s%s", pszDevIONameServeur, psEquipmentInterface->sHeader.aucName);
			DevIOIndexDeleteRequestsForQueue(achApiricName);

			// fermeture boite aux lettres
			MbxClose(achApiricName);

			// suppression des références dans le segmen APIRIC..
			DevIOKillApiricProcess(achApiricName);

			// initialisation des interfaces de dialogue éuipements
			DevIOEqInterfaceInitialisation(usCmp);

			DevIOSendInitIncomingCall( DEVIO_UNSIGNIFIANT, usCmp );

			bFound = TRUE;
			break;
		}
	}

	if(!bFound)
	{
		for(usCmp = 0 ; usCmp < sDevIODb[DEVIO_CHANNEL].ulNumber ; usCmp++)
		{
			// Surveiller toute les interfaces canaux qui ont pu être charqées
			pChannel = &(sDevIODb[DEVIO_CHANNEL].sMem.psChannel[usCmp]) ;
			// le process a pu être créé ou non.. on démarre sa surveillance éventuelle...
			if(pChannel->hWntHandle == hProcess)
			{
				DevIODisconnectAllEqForIC(usCmp);

				// C'est notre process. Il est arrété => handle à NULL et on signal son statut
				pChannel->hWntHandle = NULL;

				//ED26032007 : pour permettre un même nom sur une même machine (multiserveur)
				sprintf(achApiricName,"%s%s",pszDevIONameServeur,pChannel->sHeader.aucName);
				DevIOIndexDeleteRequestsForQueue(achApiricName);

				// fermeture boite aux lettres
				MbxClose(achApiricName);

				DevIOKillApiricProcess(achApiricName);

				// initialisation des ports
				DevIOChannelInterfaceInitialisation(usCmp); 

				DevIOSendInitIncomingCall( usCmp, DEVIO_UNSIGNIFIANT );

				break;
			}
		}
	}
}
time_t TimeFromSystemTime(SYSTEMTIME aTimeAndDate)
{
	struct tm tmTime;
	tmTime.tm_hour = aTimeAndDate.wHour;
	tmTime.tm_min  = aTimeAndDate.wMinute;
	tmTime.tm_sec  = aTimeAndDate.wSecond;
	tmTime.tm_year = aTimeAndDate.wYear - 1900;
	tmTime.tm_mday = aTimeAndDate.wDay;
	tmTime.tm_mon = aTimeAndDate.wMonth-1;
	tmTime.tm_isdst = -1;
	return mktime(&tmTime);
}

static HANDLE WatchDogRefreshEvent = 0;

VOID DevIOWatchDogRefresh()
{
	if (WatchDogRefreshEvent != 0)
		SetEvent(WatchDogRefreshEvent);
}

DWORD WINAPI DevIOThreadWatchDogProcess(LPVOID unused)
{
_PDEVIO_EQUIPMENT_INTERFACE psEquipmentInterface;
_PDEVIO_CHANNEL			 pChannel ;
USHORT usErreur = DEVIO_OK ;
DEVIO_OBJECT_NUMBER usCmp ;
ULONG ulTickCountStart;
time_t ulSecondCountRun;
DWORD dwIndiceHandleSignaled;
DWORD dwCode;

	WatchDogRefreshEvent = CreateEvent( 0, FALSE, FALSE, 0 );

	// des process ont pu être chargés au moins une fois en mémoire
	// la surveillance est-elle demandée ?
	while(sDevIOInitialisation.bWatchDogProcess)
	{
		DevIOFreeWatchDog();

		DevIOCreateWatchDog(WatchDogRefreshEvent);

		// surveillance de la redondance
		if (sDevIOInitialisation.bWDProcessRD == TRUE) 
		{
			// elle se trouve alors en 1ere position
			DevIOCreateWatchDog (sDevIOInitialisation.hWntHandleRedundancy);
			DevIOLogMsg ("DevIOThreadWatchDogProcess", "WD Adding redundancy module %u", sDevIOInitialisation.usCmpWatchDogProcess);
		}

		for(usCmp = 0 ; usCmp < sDevIODb[DEVIO_EQUIPMENT_INTERFACE].ulNumber ; usCmp++)
		{
			// Surveiller toute les interfaces qui ont pu être charqées
			psEquipmentInterface = 
					&sDevIODb[DEVIO_EQUIPMENT_INTERFACE].sMem.psEquipmentInterface[usCmp];

			// le process a pu être créé ou non.. on démarre sa surveillance éventuelle...
			if (psEquipmentInterface->hWntHandle)
			{
				DevIOCreateWatchDog(psEquipmentInterface->hWntHandle);
				DevIOLogMsg ("DevIOThreadWatchDogProcess", "WD Adding IE module %u", sDevIOInitialisation.usCmpWatchDogProcess);
			}
		}

		for(usCmp = 0 ; usCmp < sDevIODb[DEVIO_CHANNEL].ulNumber ; usCmp++)
		{
			// Surveiller toute les interfaces canaux qui ont pu être charqées
			pChannel = &(sDevIODb[DEVIO_CHANNEL].sMem.psChannel[usCmp]) ;
			// le process a pu être créé ou non.. on démarre sa surveillance éventuelle...
			if (pChannel->hWntHandle)
			{
				DevIOCreateWatchDog(pChannel->hWntHandle);
				DevIOLogMsg ("DevIOThreadWatchDogProcess", "WD Adding IC module %u", sDevIOInitialisation.usCmpWatchDogProcess);
			}
		}

		if(sDevIOInitialisation.usCmpWatchDogProcess)
		{
			ulTickCountStart = GetTickCount();

			DevIOLogMsg ("DevIOThreadWatchDogProcess", "Waiting for loss of module among %u", sDevIOInitialisation.usCmpWatchDogProcess);

			dwIndiceHandleSignaled = WaitForMultipleObjects(
						sDevIOInitialisation.usCmpWatchDogProcess,
						sDevIOInitialisation.pHandlesWatchDogProcess,  
						FALSE,INFINITE);

			if (dwIndiceHandleSignaled != WAIT_FAILED)
			{
				if (sDevIOInitialisation.bWatchDogProcess)
				{
					FILETIME CreationTime, ExitTime, KernelTime, UserTime;
					if (dwIndiceHandleSignaled == 0) // Refresh handle list
					{
						DevIOLogMsg ("DevIOThreadWatchDogProcess", "Refresh handle list");
						continue;
					}

					DevIOLogMsg ("DevIOThreadWatchDogProcess", "Loss of module Nr %lu", dwIndiceHandleSignaled);

					if (dwIndiceHandleSignaled < sDevIOInitialisation.usCmpWatchDogProcess)
					{
						HANDLE stoppedProcess = sDevIOInitialisation.pHandlesWatchDogProcess[dwIndiceHandleSignaled];
						BOOL bEnough = TRUE;

						// si le redondance est surveillee et si l'indice vaut 0,
						// c'est la redondance qui est tombee
						if ((sDevIOInitialisation.bWDProcessRD) && (dwIndiceHandleSignaled == 1)) // 0 is event handle
						{
							// provoquer un arret de DevIO (rapide car le secours se lance !!!)
							DevIOLogMsg ("DevIOThreadWatchDogProcess", "Loss of redundancy module");
							DevioRedundancyStopRequest ();
							break;
						}

						// un process vient de se terminer
						if (GetProcessTimes(stoppedProcess,
                                      &CreationTime,
                                      &ExitTime,
                                      &KernelTime,
                                      &UserTime))
						{
							time_t start,stop;
							SYSTEMTIME  sExitTime,sCreationTime;
							FileTimeToSystemTime(&ExitTime,&sExitTime);
							FileTimeToSystemTime(&CreationTime,&sCreationTime);
							DevIOLogMsg ("DevIOThreadWatchDogProcess", "Module Nr %lu Started at: %u/%u/%u %u:%u:%u(utc) Stopped  at: %u/%u/%u %u:%u:%u(utc)",
								dwIndiceHandleSignaled,
								sCreationTime.wDay,
								sCreationTime.wMonth,
								sCreationTime.wYear,
								sCreationTime.wHour,
								sCreationTime.wMinute,
								sCreationTime.wSecond,
								sExitTime.wDay,
								sExitTime.wMonth,
								sExitTime.wYear,
								sExitTime.wHour,
								sExitTime.wMinute,
								sExitTime.wSecond);

							start = TimeFromSystemTime(sCreationTime);
							stop = TimeFromSystemTime(sExitTime);
							ulSecondCountRun = (stop - start);
						}
						else
						{
							ulSecondCountRun = (GetTickCount() - ulTickCountStart)/1000 ;
						}

						// code d'erreur du process
						if (GetExitCodeProcess(stoppedProcess, &dwCode) == 0)
						{
							break;
						}
						else
						{
							DevIOLogMsg ("DevIOThreadWatchDogProcess", "Module exit code: %lu", dwCode);
						}

						CloseHandle(stoppedProcess);

						// CloseHandle(sProcessInfo.hThread); il faudrait relacher le THREAD principal !!
						// donc le mémoriser dans la structure....			

						if (!sDevIOInitialisation.bWatchDogProcessPaused)
						{
							if(sDevIOInitialisation.usRetryWatchDogProcess != 0 && 
									sDevIOInitialisation.usRetryWatchDogProcess != DEVIO_UNSIGNIFIANT_S)
							{
								sDevIOInitialisation.usRetryWatchDogProcess -= 1 ;
								DevIOLogMsg ("DevIOThreadWatchDogProcess", "Decrease number of retry: %u", sDevIOInitialisation.usRetryWatchDogProcess);
							}

							if(sDevIOInitialisation.ulDelayWatchDogProcess != 0 && 
								ulSecondCountRun < sDevIOInitialisation.ulDelayWatchDogProcess)
							{
								DevIOLogMsg ("DevIOThreadWatchDogProcess", "Delay(%lu s) between 2 restart is not reached : %lu s",sDevIOInitialisation.ulDelayWatchDogProcess, ulSecondCountRun);
								// plus de reprise car les arrêts sont trop rappochés...
								bEnough = FALSE  ;
							}

							DevIOIndexPollRequestsPause();

							if(sDevIOInitialisation.usRetryWatchDogProcess != 0 && bEnough)
							{
								DevIOLogMsg ("DevIOThreadWatchDogProcess", "Restart attempt of module Nr %lu", dwIndiceHandleSignaled);
								// une reprise possible on relance ce process
								DevIoRestartProcess(stoppedProcess);
								DevIOLogMsg ("DevIOThreadWatchDogProcess", "Module Nr %lu restarted", dwIndiceHandleSignaled);
							}
							else
							{
								DevIOLogMsg ("DevIOThreadWatchDogProcess", "Module Nr %lu not restarted", dwIndiceHandleSignaled);
								// plus de reprise possible : on ne surveille plus ce process
								// on continue de surveiller les autres mais sans reprises possibles
								DevIoClearProcess( stoppedProcess );
							}

							DevIOIndexPollRequestsRestart();
						}
						else
						{
							DevIOLogMsg ("DevIOThreadWatchDogProcess", "Module Nr %lu not restarted (watchdog paused)", dwIndiceHandleSignaled);
							DevIoClearProcess( stoppedProcess );
						}
					}
					else
					{
						DevIOLogMsg ("DevIOThreadWatchDogProcess", "WaitForMultipleObjects IndiceHandleSignaled error: %lu", dwIndiceHandleSignaled);
						DevIOLogMsg ("DevIOThreadWatchDogProcess", "Processes WatchDog is now unavailable");
						break;
					}
				}
			}
			else
			{
				dwCode = GetLastError();
				DevIOLogMsg ("DevIOThreadWatchDogProcess", "WaitForMultipleObjects error code: %lu", dwCode);
				DevIOLogMsg ("DevIOThreadWatchDogProcess", "Processes WatchDog is now unavailable");
				break;
			}
		}
		else
		{
			// pas d'interface démarrée !!! donc pas de surveillance
			sDevIOInitialisation.bWatchDogProcess = FALSE ;
		}
	}

	CloseHandle(WatchDogRefreshEvent);
	WatchDogRefreshEvent = 0;

	DevIOLogMsg ("DevIOThreadWatchDogProcess", "Process WatchDog thread out");

	return 0;
}

VOID DevIOFctSurveillanceClients(VOID)
{
	if( sDevIOInfoServeur.sValue.lClientWatchdog != DEVIO_CLIENT_WATCHDOG_VALUE_NO_WATCHDOG &&
		sDevIOInitialisation.lLastClientWatchdogValue == sDevIOInfoServeur.sValue.lClientWatchdog )
	{
		if(sDevIOInitialisation.isActionClientWatchdog == DEVIO_CLIENT_WATCHDOG_VALUE_EXIT)
		{
			DevIOLogMsg ("DevIOFctSurveillanceClients", "WatchDog Client timed out: disconnecting all equipements");
			// Le client se déconnecte => on raccroche tous les équipements;
			// déconnexion de tous les équipements.
			DevIODisconnectAllEq();
		}
		else if(sDevIOInitialisation.isActionClientWatchdog == DEVIO_CLIENT_WATCHDOG_VALUE_STOPDEVIO)
		{
			BOOL cleanStop = TRUE;
			DevIOLogMsg ("DevIOFctSurveillanceClients", "WatchDog Client timed out: stopping interfaces");
			DevIOStop2(0, !cleanStop, FALSE);
		}
		else if(sDevIOInitialisation.isActionClientWatchdog == DEVIO_CLIENT_WATCHDOG_VALUE_STOPEXITDEVIO)
		{
			BOOL cleanStop = TRUE;
			DevIOLogMsg ("DevIOFctSurveillanceClients", "WatchDog Client timed out: stopping interfaces and closing");
			DevIOStop2(0, !cleanStop, TRUE);
			exit(DEVIO_CLIENT_WATCHDOG_VALUE_STOPEXITDEVIO);
		}
	}

	// pour le cycle suivant
	sDevIOInitialisation.lLastClientWatchdogValue = sDevIOInfoServeur.sValue.lClientWatchdog;
}

VOID DevioSetWatchdog(VOID)
{
USHORT usErreur = DEVIO_OK ;
_DEVIO_VALUE sValue;
_DEVIO_TIME sTime;
UCHAR	aucGroupOPC[MAX_PATH+1];
UCHAR	aucNameChange[MAX_PATH+1];
_DEVIO_PASSPORT sPassport;



	sValue.l = sDevIOInfoServeur.sValue.lServerWatchdog++ ;
	// datation
	DevIOGetTime(&sTime);

	DevIOFindGroupServerOPC(DEVIO_SERVER_WATCHDOG,DEVIO_NO_HANDLE,DEVIO_DATA_LONG,
								aucGroupOPC,aucNameChange);

	// on transmet le reflet via OPC
	// Handle de la réponse
	sPassport.sId.usObjectType = DEVIO_SERVER;
	sPassport.sId.hObjectHandle = DEVIO_OPC_SERVER_WATCHDOG_HANDLE;
	// valeur de l'information réponse

	usErreur = DevIOSetDataServerOPC(DEVIO_SERVER_WATCHDOG,
							&sPassport,// il ne sera pas utilisé !!
							DEVIO_DATA_LONG,
							sValue ,
							DEVIO_OK,
							sTime, HISTO_RECORD_TYPE_MEASURE_STATE_ALARM, FALSE);
}
