/******************************************************************************/
//
// NOM DU FICHIER: Task.C			
//								
//   COMMENTAIRES:				
//
//   Fichier des Taches
//
//	 Introduit en V5.6 avec l'apparition des TASK. Restreint à ces entités.
//	
//
//   COMPILATION :	
//					
//   LIBRAIRIE   :	
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette -    B.GRECO			09/01/2004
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
#include "servren.h"
#include "serv.h"

#include "DevIO.h"
#include "DevIoKit.h"
#include "DevIODBManagement.h"

#include "DevIO_srv.h"

#include "DevIOlangage.h"

#include "DevIOOPCServer.h"
#include "DevIODDEServer.h"

#define DEVIO_PREFIXE_FILE_TASK "tsk"

#define DEVIO_TERMINATE_PROCESS	1

#define SYSTEMTIMETOFILETIME_OFFSET_SECOND	10000000
#define PUNCTUAL_TASK_OFFSET_NUMBER			5

_DEVIO_TRIGGER_READ	sDevIOTriggerRead; // tables des triggers associés aux objets à lire
_DEVIO_TRIGGER_CONNECTION sDevIOTriggerConnection; // table des trigger de connexions automatiques d'equipements

extern VOID DevIOReInitEquipmentCallConnectTask(DEVIO_OBJECT_NUMBER usEquipmentNumber, USHORT usStatus);
extern VOID DevIOReInitEquipmentCallConnectTask2(DEVIO_OBJECT_NUMBER usEquipmentNumber, USHORT usStatus, BOOL bLock);

typedef struct _sDevioLinkCtx{
	_DEVIO_OBJECT_HANDLE	hInhibatedHdle;
	ULONG					ulSearchID;
}_DEVIO_LINK_CTX,*_PDEVIO_LINK_CTX;


// Delai pour Thread Task (init à 1000 ms)
ULONG	ulDelayThreadTask = 1000;
USHORT	usTimeMode = DEVIO_GM_TIME;

// @@ BG 28 04
_DEVIO_TASKLINK sDevIOTaskLink;

extern HANDLE G_hMutexConnectionTask;


VOID DevIOPutEquipmentCallConnectTaskCycle (DEVIO_OBJECT_NUMBER usEquipmentNumber, BOOL bCallConnectTask, USHORT usMaxRetry, ULONG ulInterval)
{
	// pour relance des que possible dans la fonction cyclique
	psDevioEquipmentConnectionTask[usEquipmentNumber].ulInterval = bCallConnectTask ? ulInterval : 0;
	psDevioEquipmentConnectionTask[usEquipmentNumber].ulConfiguredInterval = ulInterval;

	DevIOLogMsg ("DevIOPutEquipmentCallConnectTaskCycle", "Equipment: %s Retries: %u Interval: %lu",
				sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usEquipmentNumber].sHeader.aucName,
				psDevioEquipmentConnectionTask[usEquipmentNumber].usMaxRetry,
				psDevioEquipmentConnectionTask[usEquipmentNumber].ulInterval);

	psDevioEquipmentConnectionTask[usEquipmentNumber].ulCount = 0;
	psDevioEquipmentConnectionTask[usEquipmentNumber].usMaxRetry = usMaxRetry;
	psDevioEquipmentConnectionTask[usEquipmentNumber].usAttempt = bCallConnectTask ? 1 : 0;
	psDevioEquipmentConnectionTask[usEquipmentNumber].bCallConnectTask = bCallConnectTask;
	psDevioEquipmentConnectionTask[usEquipmentNumber].bTaskActive = TRUE;
}

USHORT DevIOTestPlage (_PDEVIO_DAY_TIME_VALUE psDayTimeStart, 
						_PDEVIO_DAY_TIME_VALUE psDayTimeStop,
						UCHAR ucTimeZone,
						ULONG ulControlTask )
{
	SYSTEMTIME		strTimeNow , strTimeStop , strTimeStart;
	FILETIME		strFileTimeNow, strFileTimeStop, strFileTimeStart;
	ULONGLONG		ulTimeNow,ulTimeStop, ulTimeStart;
	USHORT			usReturn = DEVIO_STOP;
	BOOL			bNumDayInWeekFilled = FALSE;

	// Get Mode Time
	//if(usTimeMode == DEVIO_LOCAL_TIME)
	if (ucTimeZone == DEVIO_LOCAL_TIME)
	{
		GetLocalTime(&strTimeNow);
	}
	else
	{
		GetSystemTime(&strTimeNow);
	}

	// get time now at second
	SystemTimeToFileTime(&strTimeNow,&strFileTimeNow);
	ulTimeNow = strFileTimeNow.dwHighDateTime;
	ulTimeNow= ulTimeNow <<32;
	ulTimeNow= ulTimeNow +strFileTimeNow.dwLowDateTime;

	// if Day of Week is filled
	if((psDayTimeStart->usNumDayInWeek >= 0) && (psDayTimeStart->usNumDayInWeek < 7))
	{
		bNumDayInWeekFilled = TRUE;
	}

	// Testing DEVIO_UNSIGNIFIANT_S for Year, Month, Day, Hour, Minute, Second
	// for psDayTimeStop
	if(psDayTimeStop->usYear == DEVIO_UNSIGNIFIANT_S) 
	{
		strTimeStop.wYear = strTimeNow.wYear;
	}
	else
	{
		strTimeStop.wYear = psDayTimeStop->usYear;
	}

	if((psDayTimeStop->usMonth == DEVIO_UNSIGNIFIANT_S) ||
		(psDayTimeStop->usMonth < 1 ) || (psDayTimeStop->usMonth > 12))
	{
		strTimeStop.wMonth= strTimeNow.wMonth ;
	}
	else
	{
		strTimeStop.wMonth = psDayTimeStop->usMonth;
	}

	if((psDayTimeStop->usDay == DEVIO_UNSIGNIFIANT_S) ||
		(psDayTimeStop->usDay < 1) || (psDayTimeStop->usDay > 31))
	{
		strTimeStop.wDay = strTimeNow.wDay ;
	}
	else
	{
		strTimeStop.wDay  = psDayTimeStop->usDay;
	}

	if((psDayTimeStop->usHour == DEVIO_UNSIGNIFIANT_S) ||
		(psDayTimeStop->usHour > 23))
	{
		strTimeStop.wHour  = strTimeNow.wHour ;
	}
	else
	{
		strTimeStop.wHour   = psDayTimeStop->usHour;
	}

	if((psDayTimeStop->usMinute == DEVIO_UNSIGNIFIANT_S) ||
		(psDayTimeStop->usMinute > 59))
	{
		strTimeStop.wMinute  = strTimeNow.wMinute ;
	}
	else
	{
		strTimeStop.wMinute  = psDayTimeStop->usMinute;
	}

	if((psDayTimeStop->usSecond == DEVIO_UNSIGNIFIANT_S) ||
		(psDayTimeStop->usSecond > 59))
	{
		strTimeStop.wSecond  = strTimeNow.wSecond ;
	}
	else
	{
		strTimeStop.wSecond  = psDayTimeStop->usSecond;
	}

	if(psDayTimeStop->usNumDayInWeek == DEVIO_UNSIGNIFIANT_S)
	{
		strTimeStop.wDayOfWeek  = strTimeNow.wDayOfWeek ;
	}
	else
	{
		strTimeStop.wDayOfWeek = psDayTimeStop->usNumDayInWeek;
	}

	//CT 06062007: il faut mettre les ms actuelles quelque soit la valeur de l'heure de fin
	// pour 1 declenchement ponctuel (pas de plages horaires
	//strTimeStop.wMilliseconds = 0;
	strTimeStop.wMilliseconds = strTimeNow.wMilliseconds;

	// Testing DEVIO_UNSIGNIFIANT_S for Year, Month, Day, Hour, Minute, Second
	// for psDayTimeStart
	if(psDayTimeStart->usYear == DEVIO_UNSIGNIFIANT_S)
	{
		strTimeStart.wYear = strTimeNow.wYear;
	}
	else
	{
		strTimeStart.wYear = psDayTimeStart->usYear;
	}

	if((psDayTimeStart->usMonth == DEVIO_UNSIGNIFIANT_S) ||
		(psDayTimeStart->usMonth < 1 ) || (psDayTimeStart->usMonth > 12))
	{
		strTimeStart.wMonth= strTimeNow.wMonth ;
	}
	else
	{
		strTimeStart.wMonth = psDayTimeStart->usMonth;
	}

	if((psDayTimeStart->usDay == DEVIO_UNSIGNIFIANT_S) ||
		(psDayTimeStart->usDay < 1) || (psDayTimeStart->usDay > 31))
	{
		strTimeStart.wDay = strTimeNow.wDay ;
	}
	else
	{
		strTimeStart.wDay  = psDayTimeStart->usDay;
	}

	if((psDayTimeStart->usHour == DEVIO_UNSIGNIFIANT_S) ||
		(psDayTimeStart->usHour > 23))
	{
		strTimeStart.wHour  = strTimeNow.wHour ;
	}
	else
	{
		strTimeStart.wHour   = psDayTimeStart->usHour;
	}

	if((psDayTimeStart->usMinute == DEVIO_UNSIGNIFIANT_S) ||
		(psDayTimeStart->usMinute > 59))
	{
		strTimeStart.wMinute  = strTimeNow.wMinute ;
	}
	else
	{
		strTimeStart.wMinute  = psDayTimeStart->usMinute;
	}

	if((psDayTimeStart->usSecond == DEVIO_UNSIGNIFIANT_S) ||
		(psDayTimeStart->usSecond > 59))
	{
		strTimeStart.wSecond  = strTimeNow.wSecond ;
	}
	else
	{
		strTimeStart.wSecond  = psDayTimeStart->usSecond;
	}

	if(psDayTimeStart->usNumDayInWeek == DEVIO_UNSIGNIFIANT_S)
	{
		strTimeStart.wDayOfWeek  = strTimeNow.wDayOfWeek ;
	}
	else
	{
		strTimeStart.wDayOfWeek = psDayTimeStart->usNumDayInWeek;
	}

	//CT 190607: reporte aussi les ms pour le test du declenchement ponctuel
	//strTimeStart.wMilliseconds = 0;
	strTimeStart.wMilliseconds = strTimeNow.wMilliseconds;

	// get time Start at second
	SystemTimeToFileTime(&strTimeStart,&strFileTimeStart);
	ulTimeStart = strFileTimeStart.dwHighDateTime;
	ulTimeStart = ulTimeStart <<32;
	ulTimeStart = ulTimeStart +strFileTimeStart.dwLowDateTime;

	// get time Stop at second
	SystemTimeToFileTime(&strTimeStop,&strFileTimeStop);
	ulTimeStop = strFileTimeStop.dwHighDateTime;
	ulTimeStop = ulTimeStop <<32;
	ulTimeStop = ulTimeStop +strFileTimeStop.dwLowDateTime;

	// declenchement ponctuel
	if (ulTimeStart == ulTimeStop)
	{
		ulTimeStop = ulTimeStop + (PUNCTUAL_TASK_OFFSET_NUMBER * SYSTEMTIMETOFILETIME_OFFSET_SECOND);
	}

	if(ulTimeNow >= ulTimeStart) 
	{
		if (ulTimeNow <= ulTimeStop)
		{
			if(bNumDayInWeekFilled)
			{
				if(psDayTimeStart->usNumDayInWeek == strTimeNow.wDayOfWeek)
				{
					usReturn = DEVIO_START;
				}
			}
			else
			{
				usReturn = DEVIO_START;
			}
		}
	}

	return(usReturn);
}

USHORT DevIOProcessFunctionTriggerRead(_DEVIO_OBJECT_HANDLE hHandleRead)
{
USHORT usErreur;
_DEVIO_PASSPORT		 sPassport;
_DEVIO_OBJECT_HANDLE hHandleObjectInGroup;
_DEVIO_VALUE sValue;
_DEVIO_DAY_TIME_VALUE sDayTimeValue;
ULONG ulCmp;

		usErreur = DevIOGetPassport("",hHandleRead,&sPassport);

		switch(sPassport.sId.usObjectType)
		{
		case DEVIO_BLOC:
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
		case DEVIO_DATA_ARRAY:
		case DEVIO_DATA_STRUCTURE:
		case DEVIO_DATA_STRING:
			DevIORead2("",hHandleRead, DEVIO_INTERNAL,&sValue,NULL,NULL,NULL,NULL);
			break;
		case DEVIO_DATA_DAY_TIME:
			DevIOReadDayTime2("",hHandleRead, DEVIO_INTERNAL,&sDayTimeValue,NULL,NULL,NULL,NULL);
			break;
		case DEVIO_DATA_HISTORICAL:
			usErreur = DevIOHistorical2("", hHandleRead,DEVIO_INTERNAL,NULL, NULL,NULL,NULL,NULL);
			break;
		case DEVIO_DATA_FILE:
				DevIOFile2("",hHandleRead, DEVIO_INTERNAL,NULL, NULL,NULL,NULL,NULL );
			break;
		case DEVIO_GROUP:
			for(ulCmp = 0 ; ulCmp < sDevIOGroupLink.ulNumber ; ulCmp++)
			{
				// si le groupe de la table de liaison (GroupLink)
				// correspond a celui a lire
				if(sPassport.sId.ulObjectNumber ==
					sDevIOGroupLink.psGroupLink[ulCmp].usGroupNumber )
				{
					usErreur = DevIONumType2Handle(
								sDevIOGroupLink.psGroupLink[ulCmp].usObjectType ,
								sDevIOGroupLink.psGroupLink[ulCmp].ulObjectNumber ,
								&hHandleObjectInGroup);

					if(!usErreur)
					{
						DevIOProcessFunctionTriggerRead(hHandleObjectInGroup);
					}
				}
			}
			break;
		default:
			// impossible, car non supporté en config
			break;
		}

return(usErreur);
}


VOID DevIOProcessTriggerRead(_PDEVIO_PASSPORT psPassport)
{
USHORT usErreur = DEVIO_OK;
ULONG ulCmp;
_DEVIO_OBJECT_HANDLE hHandleRead;

	// on traite les liens entre la tâche et les objets associés (I/O, historiques, fichiers, datation..)
	for(ulCmp = 0 ; ulCmp < sDevIOTriggerRead.ulNumber ; ulCmp++)
	{
	// on regarde si l'entité est dans la table, comme déclencheur d'inhibition
	// il peut y avoir plusieurs enregistrement pour une même entité source...
	if((sDevIOTriggerRead.psLink[ulCmp].ulOriginObjectNumber == 
			psPassport->sId.ulObjectNumber ) &&
		(sDevIOTriggerRead.psLink[ulCmp].usOriginObjectType == 
			psPassport->sId.usObjectType ))
		{
			// obtenir le handle de la donnée à inhiber
			usErreur = DevIONumType2Handle(
						sDevIOTriggerRead.psLink[ulCmp].usDestinationObjectType,
						sDevIOTriggerRead.psLink[ulCmp].ulDestinationObjectNumber,
						&hHandleRead);

			if(!usErreur)
			{
				// traitement des lecture (data, histo, fichier, groupe..
				DevIOProcessFunctionTriggerRead(hHandleRead);
			}
		}
	}
}


VOID DevIOProcessTriggerConnection(_PDEVIO_PASSPORT psPassport)
{
USHORT					usErreur = DEVIO_OK;
ULONG					ulCmp;
_DEVIO_OBJECT_HANDLE	hHandleEquipment;
_DEVIO_STATUS			sStatus;
_DEVIO_STATE			usObjectState;
_DEVIO_TIME				sTime;
_DEVIO_ID				sDevIOId;
CHAR					acConnectionName[DEVIO_LEN_OBJECT_LONG_NAME+1];
_DEVIO_PASSPORT			sPassport;

	// on traite les liens entre la tâche et les objets associés (I/O, historiques, fichiers, datation..)
	for(ulCmp = 0 ; ulCmp < sDevIOTriggerConnection.ulNumber ; ulCmp++)
	{
		// on regarde si l'entité est dans la table, comme déclencheur de connection
		// il peut y avoir plusieurs enregistrement pour une même entité source...
		if ((sDevIOTriggerConnection.psLink[ulCmp].sObjectLink.ulOriginObjectNumber == psPassport->sId.ulObjectNumber) &&
			(sDevIOTriggerConnection.psLink[ulCmp].sObjectLink.usOriginObjectType == psPassport->sId.usObjectType))
		{
			DEVIO_OBJECT_NUMBER usEquipmentNumber = sDevIOTriggerConnection.psLink[ulCmp].sObjectLink.ulDestinationObjectNumber;

			// si l'équipement existe encore
			if (sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usEquipmentNumber].sHeader.aucName[0] != '\0' &&
				strcmp(sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usEquipmentNumber].aucAddress, "??") != 0)
			{
				DevIOLogMsg ("DevIOProcessTriggerConnection", "Task %s, equipment %s status %s",
							psPassport->sId.aucName,
							sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usEquipmentNumber].sHeader.aucName,
							DevIOStatus2Text(psDevioEquipmentConnectionTask[usEquipmentNumber].usStatut));
				
				// si l'equipement n'est pas deja connecte
				if (psDevioEquipmentConnectionTask[usEquipmentNumber].usStatut != DEVIO_EQUIPMENT_CONNECTION)
				{
					BOOL bConnected = FALSE;

					// si l'equipement n'est pas en cours de connection
					if ((psDevioEquipmentConnectionTask[usEquipmentNumber].usStatut != DEVIO_BUSY) &&
						(psDevioEquipmentConnectionTask[usEquipmentNumber].usStatut != DEVIO_PROCEEDING) &&
						(psDevioEquipmentConnectionTask[usEquipmentNumber].usStatut != DEVIO_TEMPORIZE))
					{
						// obtenir le handle de l'equipement a connecter
						usErreur = DevIONumType2Handle (DEVIO_EQUIPMENT,
														usEquipmentNumber,
														&hHandleEquipment);

						if(!usErreur)
						{
							// verif si l'IE est OK
							usErreur = DevIOGetPassport ("", hHandleEquipment, &sPassport);

							if(!usErreur)
							{
								if (sDevIODb[DEVIO_EQUIPMENT_INTERFACE].sMem.psEquipmentInterface[sPassport.ulNumEquipmentInterface].sHeader.usStatus == DEVIO_OK)
								{
									// demande de connection
									usErreur = DevIOConnect2 (DEVIO_NO_NAME,
															 hHandleEquipment,
															 DEVIO_ASYNCHRONE, 
															 0, 0, 0,
															 &sStatus,
															 &usObjectState,
															 &sTime,
															 &sDevIOId,
															 acConnectionName);

									if (!usErreur)
									{
										bConnected = TRUE;
									}
								}
							}
						}
					}

					// Si pas de connexion en cours
					if ( !psDevioEquipmentConnectionTask[usEquipmentNumber].bCallConnectTask )
					{
						// positionnement des parametres de la tache pour fonction cyclique
						DevIOPutEquipmentCallConnectTaskCycle (
								usEquipmentNumber,
								bConnected,
								sDevIOTriggerConnection.psLink[ulCmp].usMaxRetry,
								sDevIOTriggerConnection.psLink[ulCmp].ulInterval);
					}
				}
			}
			else if (sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usEquipmentNumber].sHeader.aucName[0] == '\0')
			{
				DevIOLogMsg ("DevIOProcessTriggerConnection", "Task %s, equipment not existing anymore at index %u",
							psPassport->sId.aucName, usEquipmentNumber);
			}
		}
	}
}

VOID DevIOProcessTriggerConnectionStop(_PDEVIO_PASSPORT psPassport)
{
USHORT					usErreur = DEVIO_OK;
ULONG					ulCmp;

	// on traite les liens entre la tâche et les objets associés (I/O, historiques, fichiers, datation..)
	for(ulCmp = 0 ; ulCmp < sDevIOTriggerConnection.ulNumber ; ulCmp++)
	{
		// on regarde si l'entité est dans la table, comme déclencheur de connection
		// il peut y avoir plusieurs enregistrement pour une même entité source...
		if ((sDevIOTriggerConnection.psLink[ulCmp].sObjectLink.ulOriginObjectNumber == psPassport->sId.ulObjectNumber) &&
			(sDevIOTriggerConnection.psLink[ulCmp].sObjectLink.usOriginObjectType == psPassport->sId.usObjectType))
		{
			// suppression d'une eventuelle tache
			DevIOReInitEquipmentCallConnectTask (sDevIOTriggerConnection.psLink[ulCmp].sObjectLink.ulDestinationObjectNumber,DEVIO_TIMEOUT_SESSION);
		}
	}
}



// Thread de gestion des taches
DWORD WINAPI DevIOThreadTask(LPVOID unused)
{
USHORT	usCmpTask;
_DEVIO_PASSPORT sPassport ;
USHORT usErreur, usRetour;
_PDEVIO_TASK psTask;
_DEVIO_VALUE sValue;
_DEVIO_TIME  sTime;
_DEVIO_STATE usState;

	while(sDevIODb[DEVIO_TASK].ulNumber)
	{
		Sleep(ulDelayThreadTask);

		// pour toutes les task
		for(usCmpTask = 0 ; usCmpTask < sDevIODb[DEVIO_TASK].ulNumber ; usCmpTask++)
		{
			psTask = &sDevIODb[DEVIO_TASK].sMem.psTask[usCmpTask];

			// on recupere les infos utiles
			// identité (Handle, type, num...
			usErreur = DevIOGetPassport(NULL,
										psTask->sHeader.hHandle,
										&sPassport);

			if(usErreur != DEVIO_NOT_FOUND)
			{
				// si la tache existe encore
				if (psTask->sHeader.hHandle != DEVIO_NO_HANDLE)
				{
					// si pas Inhibe
					if(DevIOStatePassportInibit(sPassport) != DEVIO_INHIBITION)
					{
						usRetour = DevIOTestPlage(&psTask->sDayTimeStart,&psTask->sDayTimeStop, psTask->ucTimeZone, psTask->ulControl);

						// si on est dans la plage sDayTimeStart et sDayTimeStop et tache STOP
						if ( usRetour == DEVIO_START && ( psTask->ulControl & DEVIO_TASK_CTRL_START ) == 0 )
						{
							// On démarre la tâche
							psTask->ulControl |= DEVIO_TASK_CTRL_START ;
							DevIODbSetTaskStatut(psTask->sHeader.aucName,usCmpTask,DEVIO_TASK_START);

							// Pour les taches d'inhibition
							if( psTask->usType == DEVIO_TASK_INHIBITION )
							{
								// Inhiber toutes les vars associees à cette tache
								sValue.b = TRUE;
								usState = DEVIO_OK;
								DevIOGetTime(&sTime);

								DevIOSetTriggerInhibition(&sPassport,
													sPassport.sId.aucName,
													sPassport.sId.hObjectHandle,
													sPassport.sId.usObjectType,
													sValue,
													usState,
													sTime,
													DEVIO_TASK_INHIBITION_ON,
													DEVIO_TASK_INHIBITION_OFF);
							}

							//CT 250407 pour les taches de connexion
							else if(psTask->usType == DEVIO_TASK_CONNECTION)
							{
								if (G_hMutexConnectionTask)
								{
									DevIOLogMsg ("DevIOThreadTask", "Connection tasks mutex: wait");
									if (WaitForSingleObject (G_hMutexConnectionTask, INFINITE) != WAIT_FAILED)
									{
										DevIOLogMsg ("DevIOThreadTask", "Connection tasks mutex: taken");
										// traitement des connexions auto liees a la tache
										DevIOProcessTriggerConnection (&sPassport);
										// rendre Mutex
										DevIOLogMsg ("DevIODbLoad", "Connection tasks mutex: release");
										ReleaseMutex (G_hMutexConnectionTask);

									}
									else
									{
										usErreur = DEVIO_SYSTEM_ERROR;
									}
								}
							}
						}
						// si deja lance et plage active
						else if ( usRetour == DEVIO_START && ( psTask->ulControl & DEVIO_TASK_CTRL_START ) )
						{
							DevIODbSetTaskStatut(psTask->sHeader.aucName,usCmpTask,DEVIO_TASK_RUN);
						}
						// on est en dehors la plage sDayTimeStart et sDayTimeStop et tache START
						else if ( usRetour == DEVIO_STOP && ( psTask->ulControl & DEVIO_TASK_CTRL_START ) )
						{
							// On arrete la tâche
							psTask->ulControl &= ~DEVIO_TASK_CTRL_START;
							DevIODbSetTaskStatut(psTask->sHeader.aucName,usCmpTask,DEVIO_TASK_STOP);

							// Pour les taches d'inhibition
							if( psTask->usType == DEVIO_TASK_INHIBITION )
							{
								// Desinhiber toutes les vars associees a cette tache
								sValue.b = FALSE;
								usState = DEVIO_OK;
								DevIOGetTime(&sTime);

								DevIOSetTriggerInhibition(&sPassport,
													sPassport.sId.aucName,
													sPassport.sId.hObjectHandle,
													sPassport.sId.usObjectType,
													sValue,
													usState,
													sTime,
													DEVIO_TASK_INHIBITION_ON,
													DEVIO_TASK_INHIBITION_OFF);
							}
							else if(psTask->usType == DEVIO_TASK_READ)
							{
								// lecture d'un ensemble d'objets associés à la tâche de lecture
								DevIOProcessTriggerRead(&sPassport);
							}
							// CF 13/11/07 Pour les taches de connexion
							else if( psTask->usType == DEVIO_TASK_CONNECTION )
							{
								if (G_hMutexConnectionTask)
								{
									DevIOLogMsg ("DevIOThreadTask", "Connection tasks mutex: wait");
									if (WaitForSingleObject (G_hMutexConnectionTask, INFINITE) != WAIT_FAILED)
									{
										DevIOLogMsg ("DevIOThreadTask", "Connection tasks mutex: taken");
										// traitement des connexions auto liees a la tache
										DevIOProcessTriggerConnectionStop (&sPassport);
										// rendre Mutex
										DevIOLogMsg ("DevIOThreadTask", "Connection tasks mutex: release");
										ReleaseMutex (G_hMutexConnectionTask);
									}
									else
									{
										usErreur = DEVIO_SYSTEM_ERROR;
									}
								}
							}

							
							// si One Shot
							if(psTask->ulControl & DEVIO_TASK_CTRL_APERIODIC)
							{
								// Suppression de la tache
								usErreur = DevIoDBSuppressTask(sPassport, TRUE);
							}
						}
					}
				}
			}
		}
	}

	return 0;
}

USHORT DevIOUpDateTaskFile()
{
   	USHORT   usError = DEVIO_OK;
   	UCHAR    aucNameFile[MAX_PATH+1] ;
   	ULONG    ulTailleFile;

	if(_stricmp(sDevIODb[DEVIO_TASK].aucName,DEVIO_DB_NO_NAME)!=0)
	{
		// on ouvre le fichier
		sprintf(aucNameFile,"%s\\%s", sDevIOInitialisation.pszDataBase,
							sDevIODb[DEVIO_TASK].aucName);

   		ulTailleFile = (ULONG)(sDevIODb[DEVIO_TASK].ulNumber) *
						(ULONG)(sDevIODb[DEVIO_TASK].usSizeofStruct) ;

		usError = DevIOUnLoadFile(aucNameFile, DEVIO_TASK,
								(PCHAR)(sDevIODb[DEVIO_TASK].sMem.pVoid),
								ulTailleFile,
								0,TRUE);
	}
	return(usError);
}


USHORT	DevIOSelectTask(_DEVIO_PASSPORT sPassport, _PDEVIO_DB_TASK psDBTask)
{
USHORT usErreur = DEVIO_OK;
_PDEVIO_TASK	psTask;						// mémoire image des taches plannifiées 

	// structure en mémoire
	psTask = &sDevIODb[DEVIO_TASK].sMem.psTask[sPassport.sId.ulObjectNumber] ;

	// initialiser la structure "limitée" en champs pour l'appli
	// clients : OPC, DDE..
	psDBTask->sHeader.ulClients  = psTask->sHeader.ulClients  ;
	// famille pour les événements
	psDBTask->sHeader.usEvenFamilly = psTask->sHeader.usEvenFamilly ; 
	// statut par défaut
	psDBTask->sHeader.usStatus = psTask->sHeader.usStatus  ;

	strcpy(psDBTask->aucArguments , psTask->aucArguments);
	strcpy(psDBTask->aucDirFile , psTask->aucDirFile);
	psDBTask->sDayTimeStart = psTask->sDayTimeStart ;
	psDBTask->sDayTimeStop = psTask->sDayTimeStop ;
	psDBTask->ulControl = psTask->ulControl ;
	psDBTask->usType = psTask->usType   ;

return usErreur;
}


USHORT	DevIOUpDateTask(_DEVIO_PASSPORT sPassport, _PDEVIO_DB_TASK psDBTask)
{
USHORT usErreur = DEVIO_OK;
_PDEVIO_TASK	psTask;						// mémoire image des taches plannifiées 
DWORD	dwDevIOThreadID;	// ID du thread 
HANDLE  hDevIOThread;		// Handle du thread


	psTask = &sDevIODb[DEVIO_TASK].sMem.psTask[sPassport.sId.ulObjectNumber] ;
	
	// header commun au entité
	strcpy(psTask->sHeader.aucName,sPassport.sId.aucName);
	psTask->sHeader.hHandle = sPassport.sId.hObjectHandle ;
	
	// pas d'extension, calback, routage : peuvent être initialisés avec les fonctions
	// de mise à jour associées...
	psTask->sHeader.pExtension = NULL ;
	psTask->sHeader.psFctCallBack = NULL ;
	psTask->sHeader.psOutputLink = NULL;
	// datation de création
	DevIOGetTime(&psTask->sHeader.sTime);
	
	// clients : OPC, DDE..
	psTask->sHeader.ulClients = psDBTask->sHeader.ulClients ;
	// famille pour les événements
	psTask->sHeader.usEvenFamilly = psDBTask->sHeader.usEvenFamilly ; 
	// statut par défaut
	psTask->sHeader.usStatus = psDBTask->sHeader.usStatus ;

	strcpy(psTask->aucArguments,psDBTask->aucArguments );
	strcpy(psTask->aucDirFile,psDBTask->aucDirFile );
	psTask->sDayTimeStart = psDBTask->sDayTimeStart;
	psTask->sDayTimeStop = psDBTask->sDayTimeStop;
	psTask->ulControl = psDBTask->ulControl ;
	psTask->usType = psDBTask->usType ;

	usErreur = DevIOUpDateTaskFile();

	// CT 090807: la maj du dico est faite a la fin de la fonction appelante
	//usErreur = DevIOUpDateDicoFile();

	// si premiere Task
	if(sDevIODb[DEVIO_TASK].ulNumber == 1)
	{
		// Lancement du thread de gestion des taches
		hDevIOThread = DevIOCreateThread( (LPSECURITY_ATTRIBUTES) NULL,
							0, 
							DevIOThreadTask,
							NULL,				// paramètres du thread
							0,	
							&dwDevIOThreadID);
		DevIOLogMsg( "DevIOUpDateTask", "DevIOCreateThread %u : %s", dwDevIOThreadID, "DevIOThreadTask" );

		if(hDevIOThread)
		{

		}
		else
		{
			usErreur = DEVIO_SYSTEM_ERROR;
		}
	}


return(usErreur);
}

USHORT DevIOUpDateInhibitionFile()
{
CHAR	aucNameFile[MAX_PATH];
USHORT usErreur = DEVIO_OK;
ULONG	ulTailleFile;

	// on ouvre le fichier des inhibitions
	sprintf(aucNameFile,"%s\\%s", sDevIOInitialisation.pszDataBase
								,DEVIO_DB_FILE_INHIBITION);

   	ulTailleFile = (ULONG)(sDevIOInhibition.ulNumber) *
					(ULONG)sizeof(_DEVIO_OBJECT_LINK) ;

	usErreur  = DevIOUnLoadFile(aucNameFile, 0,
							(PCHAR)(sDevIOInhibition.psInhibition),
							ulTailleFile,
							0,TRUE);
	return (usErreur);
}


USHORT	DevIoDBSuppressTask(_DEVIO_PASSPORT sPassport, BOOL bForced)		
{
USHORT usErreur = DEVIO_BAD_CONFIG ;
_PDEVIO_TASK	psTask;						// mémoire image des taches plannifiées 
ULONG ulCmp;

	psTask = &sDevIODb[DEVIO_TASK].sMem.psTask[sPassport.sId.ulObjectNumber] ;

	if(psTask->usType == DEVIO_TASK_INHIBITION)
	{
		// 
		for(ulCmp = 0 ; ulCmp < sDevIOInhibition.ulNumber ; ulCmp++)
		{
			// on regarde si l'entité est dans la table, comme déclencheur d'inhibition
			// il peut y avoir plusieurs enregistrement pour une même entité source...
			if((sDevIOInhibition.psInhibition[ulCmp].ulOriginObjectNumber == 
					sPassport.sId.ulObjectNumber ) &&
				(sDevIOInhibition.psInhibition[ulCmp].usOriginObjectType == 
					sPassport.sId.usObjectType ))
			{
				if( bForced )
					// c'est la tâche : on élimine le lien d'inhibition
					sDevIOInhibition.psInhibition[ulCmp].ulOriginObjectNumber = DEVIO_UNSIGNIFIANT;
				else
					return DEVIO_ILLEGAL;
			}
		}
		// sauvegarder la table des inhibitions
		usErreur = DevIOUpDateInhibitionFile();
	}
	// Supprimer le handle dans le dico 
	// cad mettre à vide le nom 
	psDevIODico[psTask->sHeader.hHandle].aucName[0] = 0;

	// maj du fichier DICO
	// CT 090807: la maj du dico est faite a la fin de la fonction appelante
	//usErreur = DevIOUpDateDicoFile();

	psTask->sHeader.hHandle = DEVIO_NO_HANDLE;	
	// maj du fichier Task
	usErreur = DevIOUpDateTaskFile();

return(usErreur);
}

BOOL DevIOIsInhibitionLink(PSZ pszObjectName1,_DEVIO_OBJECT_HANDLE hObjectHandle1,
						PSZ pszObjectName2, _DEVIO_OBJECT_HANDLE hObjectHandle2)
{
ULONG ulCmp;
BOOL  bFind = FALSE;
_DEVIO_ID sDevIOId1,sDevIOId2;
USHORT usErreur;
BOOL bNoInhibant = FALSE; 

	if((pszObjectName1 == NULL) && (hObjectHandle1 == DEVIO_NO_HANDLE))
	{
		// on recherche si l'object 2 est en lien avec au moins une entité
		bNoInhibant = TRUE ;
		usErreur = DEVIO_OK;
	}
	else
	{
		usErreur = DevIOGetIdentity(pszObjectName1,hObjectHandle1,&sDevIOId1);
	}

	if(!usErreur)
	{
		usErreur = DevIOGetIdentity(pszObjectName2,hObjectHandle2,&sDevIOId2);

		if(!usErreur)
		{
			for(ulCmp = 0 ; ulCmp < sDevIOInhibition.ulNumber ; ulCmp++)
			{
				// on regarde si l'entité est dans la table, comme déclencheur d'inhibition
				// il peut y avoir plusieurs enregistrement pour une même entité source...
				if((bNoInhibant) ||
					(sDevIOInhibition.psInhibition[ulCmp].ulOriginObjectNumber == 
						sDevIOId1.ulObjectNumber ) &&
					(sDevIOInhibition.psInhibition[ulCmp].usOriginObjectType == 
						 sDevIOId1.usObjectType))
				{
					// c'est la tâche 
					if((sDevIOInhibition.psInhibition[ulCmp].ulDestinationObjectNumber == 
							sDevIOId2.ulObjectNumber ) &&
						(sDevIOInhibition.psInhibition[ulCmp].usDestinationObjectType == 
							sDevIOId2.usObjectType))
					{
						bFind = TRUE ;
						break;
					}
				}
			}
		}
	}

return(bFind);
}

PVOID DevIOFindFirstInhibitionLink(_DEVIO_OBJECT_HANDLE hInhibitedObject,
									_PDEVIO_OBJECT_HANDLE phInhibitingObject)
{
_PDEVIO_LINK_CTX	psLinkCtx;
_DEVIO_ID			sDevIOId;
ULONG ulCmp;
USHORT usErreur;

	psLinkCtx = NULL;

	usErreur = DevIOGetIdentity(DEVIO_NO_NAME,hInhibitedObject,&sDevIOId);
	if(!usErreur)
	{
		for(ulCmp = 0 ; ulCmp < sDevIOInhibition.ulNumber ; ulCmp++)
		{
			// On regarde si l'info est inhibée par une autre entitée
			if((sDevIOInhibition.psInhibition[ulCmp].ulDestinationObjectNumber == 
					sDevIOId.ulObjectNumber ) &&
				(sDevIOInhibition.psInhibition[ulCmp].usDestinationObjectType == 
					 sDevIOId.usObjectType))
			{
				// Allocation du contexte de recherche
				psLinkCtx = MemAlloc( sizeof( _DEVIO_LINK_CTX ) );

				// Sauvegarde du contexte
				psLinkCtx->hInhibatedHdle = hInhibitedObject;
				psLinkCtx->ulSearchID = ulCmp;

				// Récupération du handle de l'info
				DevIONumType2Handle( sDevIOInhibition.psInhibition[ulCmp].usOriginObjectType,
										sDevIOInhibition.psInhibition[ulCmp].ulOriginObjectNumber,
										phInhibitingObject);

				break;
			}
		}
	}

return(psLinkCtx);
}

USHORT DevIOFindNextInhibitionLink(PVOID pvLinkContext,
									_PDEVIO_OBJECT_HANDLE phInhibitingObject)
{
_PDEVIO_LINK_CTX	psLinkCtx;
_DEVIO_ID			sDevIOId;
ULONG ulCmp;
USHORT usErreur;

	if( pvLinkContext )
	{
		psLinkCtx = (_PDEVIO_LINK_CTX)pvLinkContext;

		usErreur = DevIOGetIdentity(DEVIO_NO_NAME,psLinkCtx->hInhibatedHdle,&sDevIOId);
		if(!usErreur)
		{
			usErreur = DEVIO_NOT_FOUND;
			for(ulCmp = ((psLinkCtx->ulSearchID)+1) ; ulCmp < sDevIOInhibition.ulNumber ; ulCmp++)
			{
				// On regarde si l'info est inhibée par une autre entitée
				if((sDevIOInhibition.psInhibition[ulCmp].ulDestinationObjectNumber == 
						sDevIOId.ulObjectNumber ) &&
					(sDevIOInhibition.psInhibition[ulCmp].usDestinationObjectType == 
						 sDevIOId.usObjectType))
				{
					// Sauvegarde du contexte
					psLinkCtx->ulSearchID = ulCmp;

					// Récupération du handle de l'info
					DevIONumType2Handle( sDevIOInhibition.psInhibition[ulCmp].usOriginObjectType,
											sDevIOInhibition.psInhibition[ulCmp].ulOriginObjectNumber,
											phInhibitingObject);

					usErreur = DEVIO_OK;
					break;
				}
			}
		}
	}
	else
		usErreur = DEVIO_SYSTEM_ERROR;

return(usErreur);
}

USHORT DevIOFindCloseInhibitionLink(PVOID pvLinkContext)
{
_PDEVIO_LINK_CTX	psLinkCtx;
USHORT				usErreur=DEVIO_OK;

	if( pvLinkContext )
	{
		psLinkCtx = (_PDEVIO_LINK_CTX)pvLinkContext;
		MemFree( psLinkCtx );
	}
	else
		usErreur = DEVIO_SYSTEM_ERROR;

return usErreur;
}

// @@ BG 28 04
USHORT DevIOTaskStop(DEVIO_OBJECT_NUMBER usIDTask)
{
USHORT usErreur = DEVIO_OK;
_PDEVIO_TASK	psTask;						// mémoire image des taches 

	// recherche les param de la tache par rapport au numero dans le type
	psTask = &sDevIODb[DEVIO_TASK].sMem.psTask[usIDTask];

	// si la tache est en status START
	if (psTask->ulControl & DEVIO_TASK_CTRL_START)
	{
		// suivant le type de tache Prog ou Script
		switch(psTask->usType)
		{
		case DEVIO_TASK_WINDOWS_PROGRAM:
			// on termine le process
			TerminateProcess (
				psTask->hWntHandle ,
				DEVIO_TERMINATE_PROCESS);
			// on note que la tache est termine
			psTask->ulControl = psTask->ulControl ^ DEVIO_TASK_CTRL_START;
			break;
		case DEVIO_TASK_SCRIPT:
			// @@ BG 28 04 à faire
			break;
		default:
			// aucun type concerne
			break;
		}

	}
	else
	{
		// deja stop
		usErreur = DEVIO_TASK_STOP;
	}
return(usErreur);
}

DWORD WINAPI DevIOThreadTaskWaitStopAsynchrone(_PDEVIO_TASK psTask)
{
DWORD dwCode;
USHORT usErreur;
_DEVIO_ID sDevIOIdTask;

	// on attend la fin du process
	WaitForSingleObject(psTask->hWntHandle, INFINITE);

	if(GetExitCodeProcess( psTask->hWntHandle, &dwCode ) == 0 )
	{
		// Erreur sur la fin du process
		// @@ BG 28 04 voir erreur
		usErreur = DEVIO_NO_OK;
	}
	else
	{
		// on note que la tache est stop
		psTask->ulControl = psTask->ulControl ^ DEVIO_TASK_CTRL_START;
		
		usErreur = DevIOGetIdentity(NULL,psTask->sHeader.hHandle,&sDevIOIdTask);

		if(!usErreur)
		{
			// mise à jour du statut
			DevIODbSetTaskStatut(psTask->sHeader.aucName,sDevIOIdTask.ulObjectNumber,
									DEVIO_TASK_STOP);
		}
	}

	return 0;
}


// @@ BG 28 04
USHORT DevIOTaskStart(DEVIO_OBJECT_NUMBER usIDTask)
{
USHORT usErreur = DEVIO_OK;
_PDEVIO_TASK	psTask;						// mémoire image des taches 
PROCESS_INFORMATION sProcessInfo;
STARTUPINFO			sStartupInfo;
BOOL	bRetour;
DWORD dwCode = 0;
DWORD	dwThreadID;	// ID du thread .
HANDLE  hThread;	// Handle du thread 
CHAR pszCommandLine[MAX_PATH+1];

	// recherche les param de la tache par rapport au numero dans le type
	psTask = &sDevIODb[DEVIO_TASK].sMem.psTask[usIDTask];


	// si la tache est en status STOP
	if ((psTask->ulControl & DEVIO_TASK_CTRL_START)== 0)
	{
		// suivant le type de tache Prog ou Script
		switch(psTask->usType)
		{
		case DEVIO_TASK_WINDOWS_PROGRAM:
			// on lance le process
			ZeroMemory(&sProcessInfo, sizeof(PROCESS_INFORMATION));
			ZeroMemory(&sStartupInfo, sizeof(STARTUPINFO));

			sStartupInfo.cb = sizeof(STARTUPINFO);

			DevIODbSetTaskStatut(psTask->sHeader.aucName,usIDTask,DEVIO_TASK_START);
			
			//Modif CF 11/02/05 lancement des taches avec prise en compte des nouveaux champs argument et chemin d'exécution
/*			bRetour = CreateProcess(NULL,psTask->aucDirFile,NULL,NULL,FALSE,
									CREATE_NEW_CONSOLE, 
									NULL, NULL, &sStartupInfo, &sProcessInfo);
*/
			// ED : le 12/6/2005 : il faut oter les blans...
			if(strlen(psTask->aucArguments) && (strcmp(psTask->aucArguments," ") == 0))
				sprintf(pszCommandLine,"%s",psTask->aucDirFile);
			else
				sprintf(pszCommandLine,"%s %s",psTask->aucDirFile,psTask->aucArguments);

			if(strcmp(psTask->aucWorkingPath," ") == 0)
				strcpy(psTask->aucWorkingPath,".");
			

			bRetour = CreateProcess(NULL,pszCommandLine,NULL,NULL,FALSE,
									CREATE_NEW_CONSOLE, 
									NULL, psTask->aucWorkingPath, &sStartupInfo, &sProcessInfo);

			if(bRetour)
			{
				// Synchrone
				if(psTask->bSynchrone) 
				{
    				// on note que la tache est start
					psTask->ulControl = psTask->ulControl | DEVIO_TASK_CTRL_START ;

					DevIODbSetTaskStatut(psTask->sHeader.aucName,usIDTask,DEVIO_TASK_RUN);

					// on attend la fin du process
					WaitForSingleObject(sProcessInfo.hProcess, INFINITE);

					if(GetExitCodeProcess( sProcessInfo.hProcess, &dwCode ) == 0 )
					{
						// Erreur sur la fin du process
						// @@ BG 28 04 voir erreur
						usErreur = DEVIO_NO_OK;
					}
					else
					{
						// on note que la tache est stop
						psTask->ulControl = psTask->ulControl ^ DEVIO_TASK_CTRL_START;
						DevIODbSetTaskStatut(psTask->sHeader.aucName,usIDTask,DEVIO_TASK_STOP);
					}
				}
				else
				{
					// sauvegarde du handle tache prog
					psTask->hWntHandle = sProcessInfo.hProcess;

					// on note que la tache est start
					psTask->ulControl = psTask->ulControl | DEVIO_TASK_CTRL_START ;
					DevIODbSetTaskStatut(psTask->sHeader.aucName,usIDTask,DEVIO_TASK_RUN);

					// lancer un thread (psTask)	: dans le thread sur arrêt de la tache
					hThread = DevIOCreateThread((LPSECURITY_ATTRIBUTES)NULL,
											0, 
											DevIOThreadTaskWaitStopAsynchrone,
											psTask, // paramètres du thread
											0,&dwThreadID);
					DevIOLogMsg( "DevIOTaskStart", "DevIOCreateThread %u : %s", dwThreadID, "DevIOThreadTaskWaitStopAsynchrone" );
					
				}
			}
			else
			{
				// @@ BG 28 04 voir erreur
				usErreur = DEVIO_SYSTEM_ERROR;
				DevIODbSetTaskStatut(psTask->sHeader.aucName,usIDTask,DEVIO_TASK_STOP);
				DevIODbSetTaskStatut(psTask->sHeader.aucName,usIDTask,DEVIO_SYSTEM_ERROR);
			}

			break;
		case DEVIO_TASK_SCRIPT:
			// @@ BG 28 04 à faire
			usErreur = DEVIO_NOT_SUPPORTED;
			DevIODbSetTaskStatut(psTask->sHeader.aucName,usIDTask,DEVIO_NOT_SUPPORTED);
			break;
		// Ajout CF 23/11/07 pour éviter le BAD_CONFIG à l'init !!
		case DEVIO_TASK_INHIBITION:		
		case DEVIO_TASK_READ:			
		case DEVIO_TASK_CONNECTION:		

			DevIODbSetTaskStatut(psTask->sHeader.aucName,usIDTask,DEVIO_PROCEEDING);
			break;
		
		
		default:
			// aucun type concerne
			usErreur = DEVIO_BAD_CONFIG;
			DevIODbSetTaskStatut(psTask->sHeader.aucName,usIDTask,DEVIO_BAD_CONFIG);
			break;
		}

	}
	else
	{
		// deja start
		usErreur = DEVIO_TASK_START;
	}
return(usErreur);
}

// @@ BG 28 04
USHORT DevIOSetTriggerTask(_PDEVIO_PASSPORT psPassport,
					 PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
					enum e_DEVIO_IOType usDevioObjectType,_DEVIO_VALUE sValue,
					_DEVIO_STATE usObjectState,
					_DEVIO_TIME  sTime, USHORT usTypeSuspend,USHORT usTypeResume)
{
USHORT usErreur = DEVIO_OK;
ULONG ulCmp;

	// pour tout les liens entre TRIGGER et TACHES
	for(ulCmp = 0 ; ulCmp < sDevIOTaskLink.ulNumber ; ulCmp++)
	{
		// on regarde si l'entité est dans la table, comme déclencheur d'inhibition
		// il peut y avoir plusieurs enregistrement pour une même entité source...
		if((sDevIOTaskLink.psTaskLink[ulCmp].ulOriginObjectNumber == 
				psPassport->sId.ulObjectNumber ) &&
			(sDevIOTaskLink.psTaskLink[ulCmp].usOriginObjectType == 
				psPassport->sId.usObjectType )
				&& (sDevIOTaskLink.psTaskLink[ulCmp].usDestinationObjectType == DEVIO_TASK) )
		{
			if(sValue.b)
			{
				// démarrage de la tâche
				usErreur = DevIOTaskStart(sDevIOTaskLink.psTaskLink[ulCmp].ulDestinationObjectNumber);
			}
			else
			{
				// arrêt de la tâche
				DevIOTaskStop(sDevIOTaskLink.psTaskLink[ulCmp].ulDestinationObjectNumber);
			}
		}
	}

return(usErreur);
}

VOID DevIOProcessConnectionTasks(ULONG ulCycleValue)
{
_DEVIO_ID				sDevIOId;
CHAR					acConnectionName[DEVIO_LEN_OBJECT_LONG_NAME+1];
_DEVIO_OBJECT_HANDLE	hHandleEquipment;
_DEVIO_STATUS			sStatus;
_DEVIO_STATE			usObjectState;
DEVIO_OBJECT_NUMBER		usCmp;
USHORT					usErreur;
_DEVIO_PASSPORT			sPassport;
_DEVIO_TIME				sTime;

	//DevIOLogMsg ("DevIOThreadFctCyclique", "Connection tasks mutex: taken");
	for (usCmp = 0; usCmp < sDevIODb[DEVIO_EQUIPMENT].ulNumber ; usCmp++)
	{
		_DEVIO_EQUIPMENT_CONNECTION_TASK sDevioEquipmentConnectionTask;

		sDevioEquipmentConnectionTask.bTaskActive = FALSE;

		// IMPORTANT: Pas de lock pendant DevIOConnect !!!!!
		//
		// CT 250407: traitement des taches de connexion planifiees
		if (G_hMutexConnectionTask)
		{
			//DevIOLogMsg ("DevIOThreadFctCyclique", "Connection tasks mutex: wait");
			if (WaitForSingleObject (G_hMutexConnectionTask, INFINITE) != WAIT_FAILED) 
			{
				sDevioEquipmentConnectionTask = psDevioEquipmentConnectionTask[usCmp];

				// rendre Mutex
				//DevIOLogMsg ("DevIOThreadFctCyclique", "Connection tasks mutex: release");
				ReleaseMutex (G_hMutexConnectionTask);
			}
			else
			{
				usErreur = DEVIO_SYSTEM_ERROR;
				break;
			}
		}

		// si une tache en cours 
		if (sDevioEquipmentConnectionTask.bTaskActive) 
		{
			// memo du nouveau temps
			sDevioEquipmentConnectionTask.ulCount += ulCycleValue;

			// s'il n'y a pas une demande de connexion en cours
			if (sDevioEquipmentConnectionTask.bCallConnectTask == FALSE)
			{
				// si l'equipement n'est pas deja connecte
				if (sDevioEquipmentConnectionTask.usStatut != DEVIO_EQUIPMENT_CONNECTION)
				{
					// si l'equipement n'est pas en cours de connection
					if ((sDevioEquipmentConnectionTask.usStatut != DEVIO_BUSY) &&
						(sDevioEquipmentConnectionTask.usStatut != DEVIO_PROCEEDING) &&
						(sDevioEquipmentConnectionTask.usStatut != DEVIO_TEMPORIZE))
					{
						// si maximum infini ou non encore atteint
						// cas = 1 se produit lors de l'appel dans les taches sans possibilite
						// d'appeler la fonction de connection pour les tentatives uniques
						if ((sDevioEquipmentConnectionTask.usMaxRetry == 0) ||
							(sDevioEquipmentConnectionTask.usMaxRetry == 1) ||
							(sDevioEquipmentConnectionTask.usAttempt < sDevioEquipmentConnectionTask.usMaxRetry))
						{
							// si intervalle atteint ou depasse
							if (sDevioEquipmentConnectionTask.ulCount >= sDevioEquipmentConnectionTask.ulInterval)
							{
								// obtenir le handle de l'equipement a connecter
								usErreur = DevIONumType2Handle (DEVIO_EQUIPMENT, usCmp, &hHandleEquipment);

								if(!usErreur)
								{
									// verif si l'IE est OK
									usErreur = DevIOGetPassport ("", hHandleEquipment, &sPassport);

									if(!usErreur)
									{
										if (sDevIODb[DEVIO_EQUIPMENT_INTERFACE].sMem.psEquipmentInterface[sPassport.ulNumEquipmentInterface].sHeader.usStatus == DEVIO_OK)
										{
											DevIOLogMsg( "DevIOProcessConnectionTasks", "Start connect <%s>", sPassport.psEquipment->sHeader.aucName );

											// demande de connection
											usErreur = DevIOConnect2(DEVIO_NO_NAME,
																	 hHandleEquipment,
																	 DEVIO_ASYNCHRONE, 
																	 0, 0, 0,
																	 &sStatus,
																	 &usObjectState,
																	 &sTime,
																	 &sDevIOId,
																	 acConnectionName);

											DevIOLogMsg( "DevIOProcessConnectionTasks", "Stop connect : %s", DevIOStatus2Text(usErreur) );

											if (!usErreur)
											{
												if (WaitForSingleObject (G_hMutexConnectionTask, INFINITE) != WAIT_FAILED) 
												{
													psDevioEquipmentConnectionTask[usCmp].usAttempt += 1;
													sDevioEquipmentConnectionTask.ulCount = psDevioEquipmentConnectionTask[usCmp].ulCount = 0;
													psDevioEquipmentConnectionTask[usCmp].bCallConnectTask = TRUE;
													psDevioEquipmentConnectionTask[usCmp].ulInterval = 
																	psDevioEquipmentConnectionTask[usCmp].ulConfiguredInterval;

													ReleaseMutex (G_hMutexConnectionTask);
												}
												else
												{
													usErreur = DEVIO_SYSTEM_ERROR;
													break;
												}
											}
										}
									}
								}
							}
						}
						else
						{
							// reinitialisation
							DevIOReInitEquipmentCallConnectTask2(usCmp, DEVIO_MAX_ECHANGES, TRUE);
						}
					}
					else
					{
						// rien a faire: attente de voir
						// la reinitialisation aura bien lieu si l'equipement reussit a se connecte
					}
				}
				else
				{
					// reinitialisation
					DevIOReInitEquipmentCallConnectTask2(usCmp, DEVIO_OK, TRUE);
				}
			}
			if (WaitForSingleObject (G_hMutexConnectionTask, INFINITE) != WAIT_FAILED) 
			{
				psDevioEquipmentConnectionTask[usCmp].ulCount = sDevioEquipmentConnectionTask.ulCount;
				ReleaseMutex (G_hMutexConnectionTask);
			}
			else
			{
				usErreur = DEVIO_SYSTEM_ERROR;
				break;
			}
		}
	}
}