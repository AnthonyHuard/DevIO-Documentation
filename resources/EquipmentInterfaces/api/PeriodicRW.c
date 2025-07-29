/******************************************************************************/
//
// NOM DU FICHIER: PeriodicRW
//								
//   COMMENTAIRES:				
//
// Fichier des fonctions déclanchées cycliquement par le SREVEUR DEVIO
//  - cyces périodiques de scrutation
//
//   COMPILATION :	
//					
//   LIBRAIRIE   :	
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette -    E.DECKE			28/01/2002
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

#define DEVIO_CYCLE_RESOLUTION	10
#define DEVIO_MAX_CYCLES		100 // pour allocation par paquets de la tables des cycles.

struct s_DevIOCyclesElements {
		ULONG	ulLastTime;
		USHORT	usAcces;		// read or write or event
		USHORT	usNext;			// pour liste triée par ulLastTime
		BOOL	bIsPlanning;
		BOOL	bIsPending;
		_PDEVIO_OBJECT_GLOBAL_HEADER_IO pDevIOGlobalHeader;
		_DEVIO_OBJECT_HANDLE			hHandle;
};
typedef struct s_DevIOCycles _DEVIO_CYCLES, *_PDEVIO_CYCLES ;
typedef struct s_DevIOCyclesElements _DEVIO_CYCLES_ELEMENTS, *_PDEVIO_CYCLES_ELEMENTS ;

struct s_DevIOCycles{
	USHORT	usMaxElements;			
	USHORT	usNumberOfElements;
	USHORT	usNumberOfEvents;
	USHORT	usLastRW;
	_DEVIO_CYCLES_ELEMENTS sElement[1];
};


USHORT	DevIORemovePeriodicRW(PVOID *ppPeriodicAcces, _PDEVIO_OBJECT_GLOBAL_HEADER_IO psHeaderGlobalIO, USHORT usDevIOAccess);
USHORT DevIOSetEquipmentPlanningRequest(HANDLE hDiscoveryDLL,HANDLE hHandleRequest,
										 _DEVIO_OBJECT_HANDLE hDevIOEquipmentHandle,
										 PDEVIO_PLANNING_EXTENSION *ppsPlanningExtention);
HANDLE DevIODiscoveryImportUpdateDllFind(PSZ pszName);

VOID DevIOFreeCycles(VOID)
{
DEVIO_OBJECT_NUMBER usCmpInterface;
_PDEVIO_CYCLES psDevIOCycles ;			// tables des cycles..

	for(usCmpInterface = 0 ; usCmpInterface < sDevIODb[DEVIO_EQUIPMENT_INTERFACE].ulNumber ;
					usCmpInterface++)
	{
		// on prend sa file de scrutation
		psDevIOCycles =
		sDevIODb[DEVIO_EQUIPMENT_INTERFACE].sMem.psEquipmentInterface[usCmpInterface].pPeriodicAcces;

		// arrêt et libération des cycles
		if(psDevIOCycles)
		{
			// prendre le sémphore des cycles
				

			// libérer..
			MemFree(psDevIOCycles);
			// plus de file pour le l'interface
			sDevIODb[DEVIO_EQUIPMENT_INTERFACE].sMem.psEquipmentInterface[usCmpInterface].pPeriodicAcces 
														= NULL ;
			// libérer le sémaphore des cycles
			
		}
	}
} 


USHORT DevIORequestPeriodic(_PDEVIO_CYCLES_ELEMENTS pDataCycle, ULONG ulNewLastTime, ULONG ulCurrentTime, PUSHORT pusMaxServices, PUSHORT pusCurrentServices)
{
USHORT usErreur = DEVIO_BAD_PARAMETERS;
_DEVIO_VALUE sValue;
_DEVIO_DAY_TIME_VALUE sValueDayTime;
_DEVIO_PASSPORT sPassport;
USHORT usAcces = DEVIO_PERIODIC;

	// récupérer le passport pour chque objet.
	usErreur = DevIOGetPassport(NULL,pDataCycle->pDevIOGlobalHeader->sHeader.hHandle,
									&sPassport);	
	if(!usErreur)
	{
		DevIOLogMsg("DevIORequestPeriodic", "<%s>: <%s> period:%lu last:%lu new:%lu current:%lu elapsed:%lu - max:%u cur:%u", sPassport.sId.aucName, DevIOObjectType2Text( sPassport.sId.usObjectType ), pDataCycle->pDevIOGlobalHeader->sHeaderIO.ulPeriodicity, pDataCycle->ulLastTime, ulNewLastTime, ulCurrentTime, ulCurrentTime - pDataCycle->ulLastTime, *pusMaxServices, *pusCurrentServices );

		switch(pDataCycle->usAcces)
		{
		case DEVIO_EVENT :
			usAcces = DEVIO_EVENT;
		case DEVIO_READ :
			pDataCycle->bIsPending = TRUE;

			switch(sPassport.sId.usObjectType)
			{
			case DEVIO_DATA_BOOL :
			case DEVIO_DATA_BYTE :
			case DEVIO_DATA_UCHAR :
			case DEVIO_DATA_CHAR :
			case DEVIO_DATA_USHORT : 
			case DEVIO_DATA_SHORT :       
			case DEVIO_DATA_UINT :
			case DEVIO_DATA_INT :
			case DEVIO_DATA_ULONG :
			case DEVIO_DATA_LONG :
			case DEVIO_DATA_FLOAT :
			case DEVIO_DATA_DOUBLE :	
			case DEVIO_BLOC :
					// c'est une donnée non de type tableau ou structure
					usErreur = DevIORead2("",pDataCycle->pDevIOGlobalHeader->sHeader.hHandle,
										usAcces,&sValue,NULL,NULL,NULL,NULL);
				break;
			case DEVIO_DATA_ARRAY :
			case DEVIO_DATA_STRING :
			case DEVIO_DATA_STRUCTURE :
					// c'est une donnée  type tableau ou structure : il faut allouer pour le
					// retour...
					//ED 05122005 sValue = sPassport.sMem.psData->sValue ;
					sValue = sPassport.sMem.psData->sElectricalValue ;

					usErreur = DevIORead2("",pDataCycle->pDevIOGlobalHeader->sHeader.hHandle,
										usAcces,&sValue,NULL,NULL,NULL,NULL);
				break;
			case DEVIO_DATA_DAY_TIME :
					//c'est une donnée d'horodatage équipement
					usErreur = DevIOReadDayTime2("",pDataCycle->pDevIOGlobalHeader->sHeader.hHandle,
								usAcces,&sValueDayTime,NULL,NULL,NULL,NULL);
				break ;
			case DEVIO_DATA_FILE:
					// c'est un fichier
					if (pDataCycle->bIsPlanning)
					{
						_DEVIO_PASSPORT sEquipmentPassport;
						PDEVIO_PLANNING_EXTENSION psPlanningExtension = 0;

						usErreur = DevIOGetPassport(sPassport.psEquipment->sHeader.aucName, DEVIO_NO_HANDLE, &sEquipmentPassport);
						if (!usErreur /* && DevIOGetLockGenericExtension(DEVIO_NO_NAME, sEquipmentPassport.sId.hObjectHandle,
							DEVIO_UNSIGNIFIANT_S, DEVIO_REFERENCE_EXTENSION_PLANNING, &psPlanningExtension) != DEVIO_OK */ )
						{
							static HANDLE hDiscoveryDLL = INVALID_HANDLE_VALUE;
							PTELYO_XML_PLANNING_REQUEST psPlanning = 0;

							if (hDiscoveryDLL == INVALID_HANDLE_VALUE)
							{
								hDiscoveryDLL = DevIODiscoveryImportUpdateDllFind(DEVIO_TIMEZONE_DLL_NAME);
							}

							psPlanning = (PTELYO_XML_PLANNING_REQUEST)MemAlloc(sizeof(TELYO_XML_PLANNING_REQUEST) );
							memset(psPlanning,0,sizeof(TELYO_XML_PLANNING_REQUEST));
							sprintf(psPlanning->achRepFileTimeZoneDll, "%s\\Timezone\\%s.xml", sDevIOInitialisation.pszDataBase, sPassport.psEquipment->sHeader.aucName);
							strcpy(psPlanning->achEquipmentName, sPassport.psEquipment->sHeader.aucName);
							strcpy(psPlanning->achDevIOFileLongName, sPassport.sId.aucName);
							psPlanning->sFileAttributs = sPassport.sMem.psFile->sFileAttributs;
							psPlanning->sFileAttributs.usIoCtrl = DEVIO_UNLOAD;
							strcpy(psPlanning->sFileAttributs.aucDirFileSource, psPlanning->achRepFileTimeZoneDll);
							psPlanning->bConnect = FALSE;

							usErreur = DevIOSetEquipmentPlanningRequest(hDiscoveryDLL,
																		psPlanning,
																		sEquipmentPassport.sId.hObjectHandle,
																		&psPlanningExtension);
 
							if (!usErreur)
							{
								// l'équipement est-connecté... : envoyer la demande de planning
								// l'interface IE.
								usErreur = DevIOSendInterfaceEquipmentPlanningRequest(&sEquipmentPassport, psPlanningExtension);
							}
							else
								MemFree(psPlanning);
						}
					}
					else
						usErreur = DevIOFile2("",pDataCycle->pDevIOGlobalHeader->sHeader.hHandle,
									usAcces,NULL,NULL,NULL,NULL,NULL);
				break;
			case DEVIO_DATA_HISTORICAL:
					// c'est un fichier
					usErreur = DevIOHistorical2("", pDataCycle->pDevIOGlobalHeader->sHeader.hHandle,
											usAcces,NULL, NULL,NULL,NULL,NULL);
				break;

			default:
				usErreur = DEVIO_BAD_PARAMETERS ;
				break;
			}
			if (usErreur != DEVIO_OK)
				pDataCycle->bIsPending = FALSE;
			break;


		default:
			usErreur = DEVIO_BAD_PARAMETERS ;
			break;
		}
	}

	pDataCycle->ulLastTime = ulNewLastTime;

return(usErreur);
}


USHORT	DevIOTraitePeriodiqueRWDataIE(DEVIO_OBJECT_NUMBER usCmpInterface, ULONG ulCurrentTickCount)
{
USHORT usErreur = DEVIO_OK;
USHORT usNextCycle ;
USHORT usCmpCycle;
_PDEVIO_CYCLES psDevIOCycles = NULL;			// tables des cycles..
_PDEVIO_EQUIPMENT_INTERFACE	psEquipmentInterface;
ULONG ulMaxElapsedTime,ulElapsedTime;

	psEquipmentInterface = 
		&sDevIODb[DEVIO_EQUIPMENT_INTERFACE].sMem.psEquipmentInterface[usCmpInterface];

	psDevIOCycles =	psEquipmentInterface->pPeriodicAcces;

	while (psEquipmentInterface->usNbCurrentServices < psEquipmentInterface->usNbMaxServices)
	{
		BOOL fEventFound = FALSE;
		ulMaxElapsedTime = 0 ;

		// Y a t-il des periodicité pour cet équipement ?
		// il y a des cycles en écriture ou lecture. 
		for (usCmpCycle = 0; usCmpCycle < psDevIOCycles->usNumberOfElements; usCmpCycle++)
		{
			_PDEVIO_CYCLES_ELEMENTS pDataCycle = &psDevIOCycles->sElement[usCmpCycle];
			_PDEVIO_OBJECT_GLOBAL_HEADER_IO pDevIOGlobalHeader = pDataCycle->pDevIOGlobalHeader;
			DEVIO_OBJECT_NUMBER usCmpEq = pDevIOGlobalHeader ? pDevIOGlobalHeader->sHeaderIO.ulEquipmentNumber : DEVIO_UNSIGNIFIANT;

			if (pDataCycle->bIsPending)
				continue;

			if (pDevIOGlobalHeader == 0)
				continue;

			if ( sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usCmpEq].usStateConnection != DEVIO_EQUIPMENT_CONNECTION ||
				( psDevIOCycles->usNumberOfEvents == 0 && (sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usCmpEq].sHeader.ulClients & DEVIO_ACTIVE_PERIODE) == 0 ) )
				continue;

			if ( (sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usCmpEq].sHeader.ulClients & DEVIO_ACTIVE_PERIODE) == 0 && pDataCycle->usAcces != DEVIO_EVENT )
				continue;

			if (pDataCycle->usAcces == DEVIO_EVENT)
			{
				if (!fEventFound || pDataCycle->ulLastTime < ulMaxElapsedTime)
				{
					fEventFound = TRUE;
					usNextCycle = usCmpCycle;
					ulMaxElapsedTime = pDataCycle->ulLastTime;
				}
			}
			else if (!fEventFound)
			{
				ulElapsedTime = ulCurrentTickCount - pDataCycle->ulLastTime;

				// le maximum de services toléré pour l'interface n'est pas atteint;
				if (ulElapsedTime >= pDevIOGlobalHeader->sHeaderIO.ulPeriodicity)
				{
					BOOL valid = TRUE;
					if (psDevIODico[pDevIOGlobalHeader->sHeader.hHandle].usObjectType == DEVIO_BLOC)
					{
						_PDEVIO_BLOC pBloc = (_PDEVIO_BLOC)pDevIOGlobalHeader;

						// la variable doit être rafraichie
						if (pBloc->usNumberOfObjects == 0)
							valid = FALSE;
					}
					
					if (valid && ulElapsedTime > ulMaxElapsedTime)
					{
						usNextCycle = usCmpCycle;
						ulMaxElapsedTime = ulElapsedTime;
					}
				}
			}
		}

		// on a le max si du cycle à satisfaire
		if (ulMaxElapsedTime)
		{
			_PDEVIO_CYCLES_ELEMENTS pDataCycle = &psDevIOCycles->sElement[usNextCycle];
			ULONG ulNewLastTime;
			PUSHORT pusMaxServices = &psEquipmentInterface->usNbMaxServices,
					pusCurrentServices = &psEquipmentInterface->usNbCurrentServices;

			// l'équipement est connecté au sens du protocole, on peut y aller..
			// on repart de cet instant
			// On essaye de compenser la dérive des demandes
			if ( 5 * ulMaxElapsedTime < 6 * pDataCycle->pDevIOGlobalHeader->sHeaderIO.ulPeriodicity )
				// 20% d'erreur (6 / 5 = 1.20 = 20% de plus) - On évite les flottants si possible
			{
				ulNewLastTime = pDataCycle->ulLastTime + pDataCycle->pDevIOGlobalHeader->sHeaderIO.ulPeriodicity;
			}
			else
			{
				// Trop de dérive
				ulNewLastTime = ulCurrentTickCount;
			}

			// on émet la demande à l'interface
			DevIORequestPeriodic( pDataCycle, ulNewLastTime, ulCurrentTickCount, pusMaxServices, pusCurrentServices );

			if (pDataCycle->usAcces == DEVIO_EVENT)
			{
				DevIORemovePeriodicRW(&psEquipmentInterface->pPeriodicAcces, pDataCycle->pDevIOGlobalHeader, pDataCycle->usAcces);
				psDevIOCycles =	psEquipmentInterface->pPeriodicAcces;
			}
		}
		else
			break;
	}

return(usErreur);
}

USHORT	DevIOTraitePeriodiqueRWData(ULONG ulCurrentTickCount, BOOL  bDBChange)
{
USHORT usErreur = DEVIO_OK;
USHORT usNextCycle ;
DEVIO_OBJECT_NUMBER usCmpEq;
USHORT usCmpCycle;
DEVIO_OBJECT_NUMBER usCmpInterface;
_PDEVIO_CYCLES psDevIOCycles = NULL;			// tables des cycles..
_PDEVIO_EQUIPMENT_INTERFACE	psEquipmentInterface;
ULONG ulMaxElapsedTime,ulElapsedTime;
_DEVIO_PASSPORT sPassportCycle;

	for(usCmpInterface = 0 ; usCmpInterface < sDevIODb[DEVIO_EQUIPMENT_INTERFACE].ulNumber ;
					usCmpInterface++)
	{
		psEquipmentInterface = 
			&sDevIODb[DEVIO_EQUIPMENT_INTERFACE].sMem.psEquipmentInterface[usCmpInterface];

		// l'interface n'est pas suspendue ou arrétée 
		// on prend sa file de scrutation
		psDevIOCycles =	psEquipmentInterface->pPeriodicAcces;

		if(psDevIOCycles == 0)
			continue;

		if(bDBChange)	
		{
			for(usCmpCycle = 0 ;usCmpCycle < psDevIOCycles->usNumberOfElements ; usCmpCycle++)
			{
				// la base de données a évoluée depuis l'enregistrement des cycles => recaler les pointeurs
				usErreur = DevIOGetPassport(DEVIO_NO_NAME,
											psDevIOCycles->sElement[usCmpCycle].hHandle, &sPassportCycle);	

				if(!usErreur)
				{
					psDevIOCycles->sElement[usCmpCycle].pDevIOGlobalHeader = sPassportCycle.sMem.psHeaderGlobalIO;
				}
				else
				{
					// l'élément à disparu durant la reconfiguration...
					psDevIOCycles->sElement[usCmpCycle].pDevIOGlobalHeader = NULL ;
				}
			}
		}

		if( (psEquipmentInterface->sHeader.ulClients & DEVIO_SUSPEND) != 0 || psEquipmentInterface->sHeader.usStatus != DEVIO_OK )
			continue;

		if (sDevIOInitialisation.bControlFluxInterfaceEquipment)
		{
			usErreur = DevIOTraitePeriodiqueRWDataIE(usCmpInterface, ulCurrentTickCount);
			continue;
		}

		for(usCmpEq = 0; usCmpEq < sDevIODb[DEVIO_EQUIPMENT].ulNumber; usCmpEq++)
		{
			BOOL fEventFound = FALSE;
			ulMaxElapsedTime = 0 ;

			// l'équipement est-il géré par cette interface ?
			if (sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usCmpEq].ulEquipmentInterfaceNumber != usCmpInterface)
				continue;

			if ( sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usCmpEq].usStateConnection != DEVIO_EQUIPMENT_CONNECTION ||
				( psDevIOCycles->usNumberOfEvents == 0 && (sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usCmpEq].sHeader.ulClients & DEVIO_ACTIVE_PERIODE) == 0 ) )
				continue;

			if (sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usCmpEq].usNbCurrentServices >= sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usCmpEq].usNbMaxServices)
				continue;

			// Y a t-il des periodicité pour cet équipement ?
			// il y a des cycles en écriture ou lecture. 
			for (usCmpCycle = 0; usCmpCycle < psDevIOCycles->usNumberOfElements; usCmpCycle++)
			{
				_PDEVIO_CYCLES_ELEMENTS pDataCycle = &psDevIOCycles->sElement[usCmpCycle];
				_PDEVIO_OBJECT_GLOBAL_HEADER_IO pDevIOGlobalHeader = pDataCycle->pDevIOGlobalHeader;

				if (pDataCycle->bIsPending)
					continue;

				if (pDevIOGlobalHeader == 0)
					continue;

				if ( (sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usCmpEq].sHeader.ulClients & DEVIO_ACTIVE_PERIODE) == 0 && pDataCycle->usAcces != DEVIO_EVENT )
					continue;

				// est-ce pour cet équipement
				if (pDevIOGlobalHeader && pDevIOGlobalHeader->sHeaderIO.ulEquipmentNumber != usCmpEq)
					continue;

				if (pDataCycle->usAcces == DEVIO_EVENT)
				{
					if (!fEventFound || pDataCycle->ulLastTime < ulMaxElapsedTime)
					{
						fEventFound = TRUE;
						usNextCycle = usCmpCycle;
						ulMaxElapsedTime = pDataCycle->ulLastTime;
					}
				}
				else if (!fEventFound)
				{
					ulElapsedTime = ulCurrentTickCount - pDataCycle->ulLastTime;

					// le maximum de services toléré pour l'interface n'est pas atteint;
					if (ulElapsedTime >= pDevIOGlobalHeader->sHeaderIO.ulPeriodicity)
					{
						BOOL valid = TRUE;
						if (psDevIODico[pDevIOGlobalHeader->sHeader.hHandle].usObjectType == DEVIO_BLOC)
						{
							_PDEVIO_BLOC pBloc = (_PDEVIO_BLOC)pDevIOGlobalHeader;

							// la variable doit être rafraichie
							if (pBloc->usNumberOfObjects == 0)
								valid = FALSE;
						}
						
						if (valid && ulElapsedTime > ulMaxElapsedTime)
						{
							usNextCycle = usCmpCycle;
							ulMaxElapsedTime = ulElapsedTime;
						}
					}
				}
			}

			// on a le max si du cycle à satisfaire
			if (ulMaxElapsedTime)
			{
				_PDEVIO_CYCLES_ELEMENTS pDataCycle = &psDevIOCycles->sElement[usNextCycle];
				ULONG ulNewLastTime;
				PUSHORT pusMaxServices = &psEquipmentInterface->usNbMaxServices,
						pusCurrentServices = &psEquipmentInterface->usNbCurrentServices;

				if (!sDevIOInitialisation.bControlFluxInterfaceEquipment)
				{
					pusMaxServices = &sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usCmpEq].usNbMaxServices;
					pusCurrentServices = &sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usCmpEq].usNbCurrentServices;
				}

				// l'équipement est connecté au sens du protocole, on peut y aller..
				// on repart de cet instant
				// On essaye de compenser la dérive des demandes
				if ( 5 * ulMaxElapsedTime < 6 * pDataCycle->pDevIOGlobalHeader->sHeaderIO.ulPeriodicity )
					// 20% d'erreur (6 / 5 = 1.20 = 20% de plus) - On évite les flottants si possible
				{
					ulNewLastTime = pDataCycle->ulLastTime + pDataCycle->pDevIOGlobalHeader->sHeaderIO.ulPeriodicity;
				}
				else
				{
					// Trop de dérive
					ulNewLastTime = ulCurrentTickCount;
				}

				// on émet la demande à l'interface
				DevIORequestPeriodic( pDataCycle, ulNewLastTime, ulCurrentTickCount, pusMaxServices, pusCurrentServices );
				if (*pusMaxServices > *pusCurrentServices)
				{
					usCmpEq -= 1; // Pour rebalayer le même équipement
				}

				if (pDataCycle->usAcces == DEVIO_EVENT)
				{
					DevIORemovePeriodicRW(&psEquipmentInterface->pPeriodicAcces, pDataCycle->pDevIOGlobalHeader, pDataCycle->usAcces);
					psDevIOCycles =	psEquipmentInterface->pPeriodicAcces;
				}
			}
		}
	}

return(usErreur);
}


// ED 09022003 pour diminuer charge CPU
ULONG	ulCurrentTickCount;
VOID DevIOFctPeriodicRW(BOOL bDBChange)
{
	if(sDevIOInitialisation.bEndInitialisation)
	{
		// prendre le nombre de millisecondes écoulée (on ne fait pas confiance
		// au Sleep qui n'est pas préci !!!!
		ulCurrentTickCount = GetTickCount();

		// déclencher les cycles sur les interfaces équipements initialisées.
		DevIOTraitePeriodiqueRWData(ulCurrentTickCount,bDBChange);
	}
}

_PDEVIO_CYCLES DevIOGetListCycles(PVOID *ppPeriodicAcces)
{
_PDEVIO_CYCLES psDevIOCycles ; // tables des cycles..

	// On vérifie si on a déja ouvert la table des cycles pour ce protocole
	psDevIOCycles = *ppPeriodicAcces;
	
	if(psDevIOCycles)
	{
		// on vérifie si le nombre de cycles déclarés n'est pas égal à la taille de la table
		if(psDevIOCycles->usNumberOfElements == psDevIOCycles->usMaxElements)
		{
			// on réalloue, en réalité avec un élément deplus que DEVIO_MAX_CYCLE...
			psDevIOCycles = MemRealloc(psDevIOCycles,sizeof(_DEVIO_CYCLES) + 
									(sizeof(_DEVIO_CYCLES_ELEMENTS) *
										(DEVIO_MAX_CYCLES + psDevIOCycles->usMaxElements) ) );

			if(psDevIOCycles)
			{
				//DevIOLogMsg("DevIOGetListCycles", "MemRealloc - %p => %p new size %u", *ppPeriodicAcces, psDevIOCycles, psDevIOCycles->usMaxElements);
				// on a jouter DEVIO_MAX_ELEMENTS possibles
				psDevIOCycles->usMaxElements += DEVIO_MAX_CYCLES ;
				*ppPeriodicAcces = psDevIOCycles;
			}
		}
	}
	else
	{
		// première déclaration, on alloue avec un nombre maximum de DEVIO_MAX_CYCLES
		psDevIOCycles = MemAlloc(sizeof(_DEVIO_CYCLES) + 
										(sizeof(_DEVIO_CYCLES_ELEMENTS) * DEVIO_MAX_CYCLES ) );
		// pas de cycles déclarés
		if(psDevIOCycles)
		{
			psDevIOCycles->usLastRW = 0;
			psDevIOCycles->usNumberOfElements = 0;
			psDevIOCycles->usMaxElements = DEVIO_MAX_CYCLES;
			*ppPeriodicAcces = psDevIOCycles;
		}
	}

	return psDevIOCycles;
}


USHORT	DevIOAddPeriodicRW(PVOID *ppPeriodicAcces, _PDEVIO_OBJECT_GLOBAL_HEADER_IO psHeaderGlobalIO, _DEVIO_OBJECT_HANDLE hObjectHandle,
							 USHORT usDevIOAccess, ULONG ulPeriodicity, USHORT usObjectType)
{
USHORT usErreur = DEVIO_OK;	 // par défaut : non trouvée
_PDEVIO_CYCLES psDevIOCycles ;			// tables des cycles..
USHORT usCmp = 0 ;
BOOL bFind = FALSE;

	// obtenir la liste des cycles.
	psDevIOCycles = DevIOGetListCycles(ppPeriodicAcces);

	if(psDevIOCycles)
	{
		// on regrde si la donnée n'a pas déja été enregistrée, pour le même type d'accès
		// on a la liste.. on parcourt pour
		for(usCmp = 0 ; usCmp< psDevIOCycles->usNumberOfElements ; usCmp++)
		{
			if (psDevIOCycles->sElement[usCmp].pDevIOGlobalHeader == psHeaderGlobalIO &&
				psDevIOCycles->sElement[usCmp].usAcces == usDevIOAccess)
			{
				// ok on a trouvé
				// on sort de la boucle infernale : usCmp pointe sur la donnée
				bFind = TRUE ;
				break;
			}
		}

		// on enregistre la donnée en cycle : usCmp pointe sur l'emplacement à mettre à jour
		// Si non trouvé, usCmp = psDevIOCycles->usNumberOfElements  en sortie de boucle
		// précédente

		// Temps écoulé depuis le dernier cycle
		if (usDevIOAccess == DEVIO_EVENT)
			psDevIOCycles->sElement[usCmp].ulLastTime = GetTickCount();
		else
			psDevIOCycles->sElement[usCmp].ulLastTime = 0L;
		// acces en Rou W
		psDevIOCycles->sElement[usCmp].usAcces = usDevIOAccess ;
		// identifiant de la structure de la données en cycle
		// les données sont des E/S ou des blocs ou des Fichiers.
		psDevIOCycles->sElement[usCmp].pDevIOGlobalHeader = psHeaderGlobalIO ;
		// mémoriser le Handle, qui lui ne changera pas lors d'une reconfiguration à chaud..
		psDevIOCycles->sElement[usCmp].hHandle = hObjectHandle;

		if (usObjectType == DEVIO_DATA_FILE && _stricmp(psHeaderGlobalIO->sHeaderIO.aucAddress, "planning") == 0)
			psDevIOCycles->sElement[usCmp].bIsPlanning = TRUE;
		else
			psDevIOCycles->sElement[usCmp].bIsPlanning = FALSE;

		psDevIOCycles->sElement[usCmp].bIsPending = FALSE;

		if(!bFind)
		{
			//un élément à scruter en plus
			psDevIOCycles->usNumberOfElements += 1;

			if (usDevIOAccess == DEVIO_EVENT)
				psDevIOCycles->usNumberOfEvents += 1;
		}

		if(ulPeriodicity != 0L)
		{
			// on modifie la périodicité configurée
			psHeaderGlobalIO->sHeaderIO.ulPeriodicity = ulPeriodicity ;
		}

		usErreur = DEVIO_OK ;
	}
	else
	{
		// Pb d'allocation
		usErreur = DEVIO_SYSTEM_ERROR ;
	}

return usErreur;
}

USHORT	DevIORemovePeriodicRW(PVOID *ppPeriodicAcces, _PDEVIO_OBJECT_GLOBAL_HEADER_IO psHeaderGlobalIO, USHORT usDevIOAccess)
{
USHORT usErreur = DEVIO_NOT_FOUND ;		// par défaut : non supporté dans cette version
_PDEVIO_CYCLES psDevIOCycles ;			// tables des cycles..
USHORT usCmp;

	// obtenir la liste des cycles.
	psDevIOCycles = *ppPeriodicAcces;

	if(psDevIOCycles)
	{
		// on a la liste.. on parcourt pour
		for(usCmp = 0 ; usCmp< psDevIOCycles->usNumberOfElements ; usCmp++)
		{
			if (psDevIOCycles->sElement[usCmp].pDevIOGlobalHeader == psHeaderGlobalIO &&
				psDevIOCycles->sElement[usCmp].usAcces == usDevIOAccess)
			{
				// ok on a trouvé
				psDevIOCycles->usNumberOfElements -= 1 ;
				if (usCmp != psDevIOCycles->usNumberOfElements)
					memmove( &psDevIOCycles->sElement[usCmp], &psDevIOCycles->sElement[usCmp+1], (psDevIOCycles->usNumberOfElements - usCmp) * sizeof(_DEVIO_CYCLES_ELEMENTS) );

				if (usDevIOAccess == DEVIO_EVENT)
					psDevIOCycles->usNumberOfEvents -= 1;

				usErreur = DEVIO_OK ;
				break;
			}
		}

		// on vient de défaire des éléments de la liste : le LAST devient peut-être supérieur au nouveau
		// nombre d'éléments. Une solution simple : recommencer au début de la liste pour les
		// scrutations
	
		if (psDevIOCycles->usLastRW > usCmp)
			psDevIOCycles->usLastRW = 0;
	}

return usErreur;
}

VOID DevIORemoveAllEvents(PVOID *ppPeriodicAcces, DEVIO_OBJECT_NUMBER usNumEq, BOOL bLock)
{
USHORT usErreur;
_PDEVIO_CYCLES psDevIOCycles ;			// tables des cycles..
INT iCmp;

	usErreur = bLock ? DevIoDBLock("DevIORemoveAllEvents") : DEVIO_OK;
	if (!usErreur)
	{
		psDevIOCycles = *ppPeriodicAcces;

		if(psDevIOCycles)
		{
			for(iCmp = psDevIOCycles->usNumberOfElements - 1; iCmp >= 0 && psDevIOCycles->usNumberOfEvents != 0; --iCmp)
			{
				_PDEVIO_CYCLES_ELEMENTS pDataCycle = &psDevIOCycles->sElement[iCmp];
				_PDEVIO_OBJECT_GLOBAL_HEADER_IO pDevIOGlobalHeader = pDataCycle->pDevIOGlobalHeader;

				if ( pDataCycle->usAcces != DEVIO_EVENT )
					continue;

				// est-ce pour cet équipement
				if (!pDevIOGlobalHeader || pDevIOGlobalHeader->sHeaderIO.ulEquipmentNumber != usNumEq)
					continue;

				psDevIOCycles->usNumberOfElements -= 1 ;
				if (iCmp != psDevIOCycles->usNumberOfElements)
					psDevIOCycles->sElement[iCmp] = psDevIOCycles->sElement[psDevIOCycles->usNumberOfElements];

				psDevIOCycles->usNumberOfEvents -= 1;
			}
		}

		if (bLock)
			DevIoDBUnLock("DevIORemoveAllEvents");
	}
}

USHORT	DevIOStartPeriodicRW(_PDEVIO_PASSPORT psPassport,
							 USHORT usDevIOAccess,ULONG ulPeriodicity)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED ; // par défaut : non supporté dans cette version
BOOL   bAccepte = FALSE ;
_DEVIO_PASSPORT sPassportBloc ;	// passsport du bloc à mettre en scrutation 
_PDEVIO_PASSPORT psPassportCycle ; // pasport de la donnée ou du bloc à mettre en scrutation.

	// on vérifie si l'accès est en phase avec le type d'I/O
	if((((psPassport->sMem.psHeaderGlobalIO->sHeaderIO.usIOType == DEVIO_INPUT) ||
		(psPassport->sMem.psHeaderGlobalIO->sHeaderIO.usIOType == DEVIO_INPUT_OUTPUT)) &&
		usDevIOAccess == DEVIO_READ)
		||
		(((psPassport->sMem.psHeaderGlobalIO->sHeaderIO.usIOType == DEVIO_OUTPUT) ||
		(psPassport->sMem.psHeaderGlobalIO->sHeaderIO.usIOType == DEVIO_INPUT_OUTPUT)) &&
		usDevIOAccess == DEVIO_WRITE)
		|| sDevIOInitialisation.bSimulation)
		{
		// variable d'entrée en lecture OK
		// variable de sortie en écriture Ok
		bAccepte = TRUE ;
		}

	// ici, on ne se soucie pas de l'état de connection de l'équipement. Cela permet
	// de préprogrammer des cycle sur des équipements non connectés (en configuration par exemple
	/// et de les déclencher dès que l'équipement est connecté

	if(bAccepte)
	{
		// compatibilite de la demande en R ou W avec le typeIo

		switch(psPassport->sId.usObjectType)
		{
		case DEVIO_DATA_FILE :
		case DEVIO_DATA_HISTORICAL:
			// on cycle le fichier..
			psPassportCycle = psPassport ;
			usErreur = DEVIO_OK;
			break;
		default: 
			{
				// donnée de type entrées / sorties
				// on vérifie si la donnée est en bloc
				if(psPassport->sMem.psHeaderGlobalIO->sHeaderIO.ulBlocNumber != DEVIO_UNSIGNIFIANT)
				{
					// donnée en bloc, c'est donc le bloc qui est délaré en scrutation.
					// on réupère les information sur le bloc

					usErreur = DevIOGetPassport("",psPassport->psBloc->sHeader.hHandle,
																	&sPassportBloc) ;

					if(!usErreur && (psPassport->sId.usObjectType != DEVIO_BLOC))
					{
						// en réalité c'est le bloc qu'on scrute, donc la périodicité sera la plus petite entre
						// celle du bloc et de la variable
						psPassportCycle = &sPassportBloc ;
						// la péride sera la période la plus petite ..si celle du bloc n'est pas nulle
						if(sPassportBloc.sMem.psHeaderGlobalIO->sHeaderIO.ulPeriodicity)
						{
								ulPeriodicity = min(ulPeriodicity,
										sPassportBloc.sMem.psHeaderGlobalIO->sHeaderIO.ulPeriodicity);			
						}

					}
					else
					{
						// c'est le bloc qui est déclenché : ca période est modifiée
						psPassportCycle = &sPassportBloc ;
					}
				}
				else
				{
					// donnée unitaire, c'est elle seule qu'on scrute
					psPassportCycle = psPassport ;
					usErreur = DEVIO_OK;
				}
			}
		}
		if(!usErreur)
		{
			// la donnée peut-être est déja en scrutation cyclique WRITE, mais pas pour un READ 
			// elle peut l'être en lecture + écriture..
			// l adonnée peutêtre déja en read ou write et sera modifiée avecla nouvelle période
			usErreur = DevIOAddPeriodicRW(&psPassportCycle->psEquipmentInterface->pPeriodicAcces, psPassportCycle->sMem.psHeaderGlobalIO, psPassportCycle->sId.hObjectHandle, usDevIOAccess, ulPeriodicity, psPassport->sId.usObjectType);

			if(usDevIOAccess == DEVIO_READ)
			{
				// on mémorise.	
				psPassportCycle->sMem.psHeader->ulClients |= DEVIO_PERIODIC_READ;
			}
		}
	}

return(usErreur);
}


USHORT	DevIOStopPeriodicRW(_PDEVIO_PASSPORT psPassport,
							 USHORT usDevIOAccess,ULONG ulPeriodicity)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED ; // par défaut : non supporté dans cette version
_DEVIO_PASSPORT sPassportBloc ;	// passsport du bloc à mettre en scrutation 
_PDEVIO_PASSPORT psPassportCycle ; // pasport de la donnée ou du bloc à mettre en scrutation.

	// on vérifie si la donnée est en bloc
	if(psPassport->sMem.psHeaderGlobalIO->sHeaderIO.ulBlocNumber != DEVIO_UNSIGNIFIANT)
	{
		// donnée en bloc, c'est donc le bloc qui est délaré en scrutation.
		// on réupère les information sur le bloc

		usErreur = DevIOGetPassport("",psPassport->psBloc->sHeader.hHandle,
														&sPassportBloc) ;

		if(!usErreur)
		{
			// en réalité c'est le bloc qu'on scrute
			psPassportCycle = &sPassportBloc ;
		}
	}
	else
	{
		// ED le 16/4/2008 : cas de la modif à chaud d'un équipempent en communication qui plante le Serveur et conduit à une base
		// instable: les données pointent sur des blocs qui n'existent plus...
		usErreur = DEVIO_OK;
		// donnée unitaire, c'est elle seule qu'on scrute
		psPassportCycle = psPassport ;
	}


	// ED le 16/4/2008 : cas de la modif à chaud d'un équipempent en communication qui plante le Serveur et conduit à une base
	// instable: les données pointent sur des blocs qui n'existent plus...
	// => tester l'erreur car la donnée peut être dans un bloc qui n'existe plus (en réalité l'erreur est en amont, mais tant qu'à faire
	// autant tester les erreurs "impossibles"...
	if(!usErreur)
	{
		if((psPassportCycle->sMem.psHeaderGlobalIO->sHeader.ulClients & DEVIO_PERIODIC_READ) &&
			usDevIOAccess == DEVIO_READ)
		{
			// la donnée est en scrutation  READ 
			usErreur = DevIORemovePeriodicRW(&psPassportCycle->psEquipmentInterface->pPeriodicAcces, psPassportCycle->sMem.psHeaderGlobalIO, usDevIOAccess);

			// on mémorise.	
			psPassportCycle->sMem.psHeader->ulClients &= ~DEVIO_PERIODIC_READ ;
		}
		else
		{
			// pas en cycle...ou cycle pas danx le même type d'accès R ou W.
			usErreur = DEVIO_NOT_FOUND ;
		}
	}

return(usErreur);
}

USHORT	DevIOResetPeriodicPendingAllEq(USHORT usNumEquipment)
{
USHORT usNumEquipmentInterface;
_PDEVIO_CYCLES psDevIOCycles;
USHORT usCmp;

	if (usNumEquipment >= sDevIODb[DEVIO_EQUIPMENT].ulNumber)
		return DEVIO_TOO_SMALL;

	usNumEquipmentInterface = sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usNumEquipment].ulEquipmentInterfaceNumber;
	psDevIOCycles = sDevIODb[DEVIO_EQUIPMENT_INTERFACE].sMem.psEquipmentInterface[usNumEquipmentInterface].pPeriodicAcces;

	if(psDevIOCycles)
	{
		for (usCmp = 0; usCmp < psDevIOCycles->usNumberOfElements; ++usCmp)
		{
			_PDEVIO_CYCLES_ELEMENTS pDataCycle = &psDevIOCycles->sElement[usCmp];
			_PDEVIO_OBJECT_GLOBAL_HEADER_IO pDevIOGlobalHeader = pDataCycle->pDevIOGlobalHeader;

			if (pDevIOGlobalHeader && pDevIOGlobalHeader->sHeaderIO.ulEquipmentNumber != usNumEquipment)
				continue;

			pDataCycle->bIsPending = FALSE;
		}
	}

	return DEVIO_OK;
}

USHORT	DevIOResetPeriodicPendingAllIE(USHORT usNumEquipmentInterface)
{
_PDEVIO_CYCLES psDevIOCycles;
USHORT usCmp;

	if (usNumEquipmentInterface >= sDevIODb[DEVIO_EQUIPMENT_INTERFACE].ulNumber)
		return DEVIO_TOO_SMALL;

	psDevIOCycles = sDevIODb[DEVIO_EQUIPMENT_INTERFACE].sMem.psEquipmentInterface[usNumEquipmentInterface].pPeriodicAcces;

	if(psDevIOCycles)
	{
		for (usCmp = 0; usCmp < psDevIOCycles->usNumberOfElements; ++usCmp)
		{
			_PDEVIO_CYCLES_ELEMENTS pDataCycle = &psDevIOCycles->sElement[usCmp];

			pDataCycle->bIsPending = FALSE;
		}
	}

	return DEVIO_OK;
}

USHORT	DevIOResetPeriodicPending(_PDEVIO_PASSPORT psPassport)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED ; // par défaut : non supporté dans cette version
_DEVIO_PASSPORT sPassportBloc ;	// passsport du bloc à mettre en scrutation 
_PDEVIO_PASSPORT psPassportCycle ; // pasport de la donnée ou du bloc à mettre en scrutation.

	// on vérifie si la donnée est en bloc
	if(psPassport->sMem.psHeaderGlobalIO->sHeaderIO.ulBlocNumber != DEVIO_UNSIGNIFIANT)
	{
		// donnée en bloc, c'est donc le bloc qui est délaré en scrutation.
		// on réupère les information sur le bloc

		usErreur = DevIOGetPassport("",psPassport->psBloc->sHeader.hHandle,
														&sPassportBloc) ;

		if(!usErreur)
		{
			// en réalité c'est le bloc qu'on scrute
			psPassportCycle = &sPassportBloc ;
		}
	}
	else
	{
		// ED le 16/4/2008 : cas de la modif à chaud d'un équipempent en communication qui plante le Serveur et conduit à une base
		// instable: les données pointent sur des blocs qui n'existent plus...
		usErreur = DEVIO_OK;
		// donnée unitaire, c'est elle seule qu'on scrute
		psPassportCycle = psPassport ;
	}


	// ED le 16/4/2008 : cas de la modif à chaud d'un équipempent en communication qui plante le Serveur et conduit à une base
	// instable: les données pointent sur des blocs qui n'existent plus...
	// => tester l'erreur car la donnée peut être dans un bloc qui n'existe plus (en réalité l'erreur est en amont, mais tant qu'à faire
	// autant tester les erreurs "impossibles"...
	if(!usErreur)
	{
	_PDEVIO_CYCLES psDevIOCycles = psPassportCycle->psEquipmentInterface->pPeriodicAcces;			// tables des cycles..
	USHORT usCmp;

		usErreur = DEVIO_NOT_FOUND ;		// par défaut : non supporté dans cette version

		if(psDevIOCycles)
		{
			// on a la liste.. on parcourt pour
			for(usCmp = 0 ; usCmp< psDevIOCycles->usNumberOfElements ; usCmp++)
			{
				if (psDevIOCycles->sElement[usCmp].pDevIOGlobalHeader == psPassportCycle->sMem.psHeaderGlobalIO)
				{
					psDevIOCycles->sElement[usCmp].bIsPending = FALSE;

					usErreur = DEVIO_OK ;
					break;
				}
			}
		}
	}

return(usErreur);
}

DEVIO_API USHORT DevIORWPeriodic(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
							  USHORT usDevIOAccessRW,enum e_DEVIO_IOCTRL usDevIOStartStop,
							  ULONG ulPeriodicity,
							  _PDEVIO_ID psDevIOId)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED ; // par défaut : non supporté dans cette version
_DEVIO_PASSPORT sPassport ;

	if(!sDevIOClient.bStop)
	{
		// récupérer tous les adress DB liées à cette données et son
		// identité (Handle, type, num...
		usErreur = DevIOGetPassport(pszName,hDevIOHandle,&sPassport) ;

		if(usErreur != DEVIO_NOT_FOUND)
		{
			if(psDevIOId)
			{
				// retourner les informations
				*psDevIOId = sPassport.sId ;
			}

			// la donnée est-elle attachée à un équipement ?
			if(sPassport.psEquipmentInterface)
			{
				if(sPassport.sId.usObjectType != DEVIO_EQUIPMENT_INTERFACE &&
				   sPassport.sId.usObjectType != DEVIO_EQUIPMENT && 
				   sPassport.sId.usObjectType != DEVIO_DATA_PHYSICAL && 
				   sPassport.sId.usObjectType != DEVIO_DATA_LOGICAL && 
				   sPassport.sId.usObjectType != DEVIO_DATA_ALARM && 
				   sPassport.sId.usObjectType != DEVIO_DATA_COUNTER && 
				   sPassport.sId.usObjectType != DEVIO_DATA_CHRONOMETER &&
				   sPassport.sId.usObjectType != DEVIO_DATA_HISTORICALS_RECORDS)
				{
					switch(usDevIOAccessRW)
					{
					case 	DEVIO_READ:
						// on déclenche ou arrête une scrutation cyclique en Lecture ou écriture
						switch(usDevIOStartStop)
						{
						case DEVIO_START:
							// on démarre la scrutation
							usErreur = DevIOStartPeriodicRW(&sPassport,usDevIOAccessRW,ulPeriodicity);
							break ;
						case DEVIO_STOP:
							// on arrête la scrutation
							usErreur = DevIOStopPeriodicRW(&sPassport,usDevIOAccessRW,ulPeriodicity);
							break ;
						default :
							// donnée inconnue.. comme le soldat a part que lui est devenu
							// célèbre
							usErreur = DEVIO_BAD_PARAMETERS ;
							break ;

						}
						break;
				
					default :
						// donnée inconnue.. comme le soldat a part que lui est devenu
						// célèbre
						usErreur = DEVIO_BAD_PARAMETERS ;
						break;

					}
				}
				else
				{
					usErreur = DEVIO_NOT_SUPPORTED;
				}
			}
			else
			{
				// Donnée interne pas de périodicié..
				usErreur = DEVIO_OK ;
			}
		}
		else
		{
			DevIOIdUnsignifiant(psDevIOId);
		}
	}
	else
	{
		usErreur = DEVIO_WAIT_INIT ;
	}

return(usErreur);
}

DEVIO_API USHORT DevIOReadPeriodic(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
								   enum e_DEVIO_IOCTRL usStartStop,
									ULONG ulPeriodicity, _PDEVIO_ID psDevIOId)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED ; // par défaut : non supporté dans cette version

	usErreur = DevIoDBLock("DevIOReadPeriodic");

	if(!usErreur)
	{
		usErreur = DevIORWPeriodic(pszName,hDevIOHandle,DEVIO_READ,usStartStop,
								ulPeriodicity,psDevIOId);

		DevIoDBUnLock("DevIOReadPeriodic");
	}

return(usErreur);
}

USHORT DevIOReadPeriodic2(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
								   enum e_DEVIO_IOCTRL usStartStop,
									ULONG ulPeriodicity, _PDEVIO_ID psDevIOId)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED ; // par défaut : non supporté dans cette version

	usErreur = DevIORWPeriodic(pszName,hDevIOHandle,DEVIO_READ,usStartStop,
								ulPeriodicity,psDevIOId);

return(usErreur);
}


USHORT DevIOActivePeriodic2(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
											_PDEVIO_ID psDevIOId)
{
USHORT usErreur = DEVIO_OK;
_DEVIO_PASSPORT sPassport ;
	

	usErreur = DevIOGetPassport(pszName,hDevIOHandle,&sPassport) ;

	if(usErreur != DEVIO_NOT_FOUND)
	{
		// ED le 16/10/2007 : POur activation-descativation globale des cycles 
		// de lecture-ecriture des IO sur l'équipement
		sPassport.psEquipment->sHeader.ulClients |= DEVIO_ACTIVE_PERIODE;

		if(psDevIOId)
			*psDevIOId = sPassport.sId;
	}

return(usErreur);
}

DEVIO_API USHORT DevIOActivePeriodic(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
											_PDEVIO_ID psDevIOId)
{
USHORT usErreur = DEVIO_OK;

	usErreur = DevIoDBLock("DevIOActivePeriodic");

	if(!usErreur)
	{
		usErreur = DevIOActivePeriodic2(pszName,hDevIOHandle,psDevIOId);
		
		DevIoDBUnLock("DevIOActivePeriodic");
	}

return(usErreur);
}

USHORT DevIODesactivePeriodic2(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
											_PDEVIO_ID psDevIOId)
{
USHORT usErreur = DEVIO_OK;
_DEVIO_PASSPORT sPassport ;

	usErreur = DevIOGetPassport(pszName,hDevIOHandle,&sPassport) ;

	if(usErreur != DEVIO_NOT_FOUND)
	{
		// ED le 16/10/2007 : POur activation-descativation globale des cycles 
		// de lecture-ecriture des IO sur l'équipement
		sPassport.psEquipment->sHeader.ulClients &= ~DEVIO_ACTIVE_PERIODE;

		if(psDevIOId)
			*psDevIOId = sPassport.sId;
	}
	
return(usErreur);
}

DEVIO_API USHORT DevIODesactivePeriodic(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
											_PDEVIO_ID psDevIOId)
{
USHORT usErreur = DEVIO_OK;

	usErreur = DevIoDBLock("DevIODesactivePeriodic");

	if(!usErreur)
	{
		usErreur = DevIODesactivePeriodic2(pszName,hDevIOHandle,psDevIOId);

		DevIoDBUnLock("DevIODesactivePeriodic");
	}
return(usErreur);
}
