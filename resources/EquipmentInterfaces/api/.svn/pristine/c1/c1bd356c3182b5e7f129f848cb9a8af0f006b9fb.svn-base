/******************************************************************************/
//
// NOM DU FICHIER: getlistname.c			
//								
//   COMMENTAIRES:				
//
//   Fichier des fonctions de lecture des noms dobjects, par type ou arborescences
//	
//
//   COMPILATION :	
//					
//   LIBRAIRIE   :	
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette -    E.DECKE			27/11/2001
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
#include "indexes.h"

#define DEVIO_MAX_ALLOC_LIST_NAME 128	// allocation par défaut

ULONG ulDevIOLenObjectName = DEVIO_LEN_OBJECT_NAME; // par défaut, nom court;

USHORT DevIOAddNameInList(PULONG pulMaxEnregInList,
						  ULONG ulNumberOfObject,PCHAR *pacListOfObjectName,PSZ pszObjectName)
{
USHORT usErreur = DEVIO_SYSTEM_ERROR;


	if(*pulMaxEnregInList == 0 )
	{
		// c'est le premier object : il faut allouer;
		// première déclaration, on alloue avec un nombre maximum de DEVIO_MAX_ALLOC_LIST_NAME
		*pacListOfObjectName = MemAlloc( (ulDevIOLenObjectName+1) * DEVIO_MAX_ALLOC_LIST_NAME);
		*pulMaxEnregInList = DEVIO_MAX_ALLOC_LIST_NAME;
		// pas de cycles déclarés
	}
	else if(*pulMaxEnregInList == ulNumberOfObject )
	{
		// on réalloue
		// on réalloue, en réalité avec un élément deplus que DEVIO_MAX_CYCLE...
		*pacListOfObjectName = MemRealloc(*pacListOfObjectName,
					(ulDevIOLenObjectName+1) * (DEVIO_MAX_ALLOC_LIST_NAME+ulNumberOfObject));
		*pulMaxEnregInList += DEVIO_MAX_ALLOC_LIST_NAME;
	}

	if(*pacListOfObjectName)
		{
		// on copie le nom dans la liste à deux dimensions;
		strcpy(&((*pacListOfObjectName)[ulNumberOfObject*(ulDevIOLenObjectName+1)]),
					pszObjectName);

		usErreur = DEVIO_OK ;
		}

return(usErreur);
}

USHORT	DevIOGetTaskList(USHORT usTypeTask,
						 PULONG pulNumberOfObject,PCHAR *pacListOfObjectName)
{
USHORT usErreur = DEVIO_NOT_FOUND;
_PDEVIO_TASK	psTask;						// mémoire image des taches plannifiées 
ULONG 	ulMaxEnregInList;
DEVIO_OBJECT_NUMBER usCmpTask;

	ulMaxEnregInList = 0L;

	for(usCmpTask = 0 ; usCmpTask < sDevIODb[DEVIO_TASK].ulNumber ; usCmpTask++)
	{
		psTask = &sDevIODb[DEVIO_TASK].sMem.psTask[usCmpTask] ;
		// on peut ne rechercher que les tâches d'un type donné.... ou toutes les 
		// tâche (DEVIO_MAX_TYPE_TASK)
		if((usTypeTask == DEVIO_MAX_TYPE_TASK) || (psTask->usType == usTypeTask) )
		{
			// donc c'est un nom a donner..	
			usErreur = DevIOAddNameInList(&ulMaxEnregInList,
								*pulNumberOfObject,
								pacListOfObjectName,
								psTask->sHeader.aucName);
			if(!usErreur)
			{
				*pulNumberOfObject+= 1 ;
			}
		}
	}

return(usErreur);
}

DEVIO_API USHORT DevIoGetObjectListEx(_DEVIO_DB_FILTER	sFilter,
							enum e_DEVIO_Objects usObjectType,
							enum e_DEVIO_IOType usIOType,
							PULONG pulNumberOfObject,
							PCHAR	*pacListOfObjectName)
{
USHORT usErreur = DEVIO_NOT_FOUND;
_DEVIO_PASSPORT sPassport;
ULONG   ulCmp;
ULONG 	ulMaxEnregInList;

	// pas de liste par défaut
	*pulNumberOfObject = 0L ;
	ulMaxEnregInList = 0L;

	usErreur = DevIoDBLock("DevIoGetObjectListEx");

	if(!usErreur)
	{
		if(usObjectType == DEVIO_TASK)
		{
			// recherche des tâches : inhibition, programmes, script..
			usErreur = DevIOGetTaskList((USHORT)usIOType,pulNumberOfObject,pacListOfObjectName);
		}
		else
		{
			// filtre sur les arborescences cartes, équipements...

			// pour toute les entités déclarées.
			for(ulCmp = 0 ; ulCmp < sDevIODico.ulNumberOfObjects ; ulCmp++)
			{
				// est-ce le type recherché ?
				// on demande tout les types
				if((usObjectType == DEVIO_MAX_OBJECTS) || 
					// on demande un type préci
					(psDevIODico[ulCmp].usObjectType == usObjectType) ||
					//on demande toutes les variables et entrée / sorties analogiques
					( (usObjectType == DEVIO_OBJECTS_ANALOG) && 
							((( psDevIODico[ulCmp].usObjectType  >= DEVIO_DATA_BYTE) && 
							 (psDevIODico[ulCmp].usObjectType  <= DEVIO_DATA_DOUBLE) ) ||
							(psDevIODico[ulCmp].usObjectType  == DEVIO_DATA_PHYSICAL ))) ||
					// on demande les données booléennes
					( (usObjectType == DEVIO_OBJECTS_LOGICAL) && 
							(( psDevIODico[ulCmp].usObjectType  == DEVIO_DATA_BOOL) || 
							( psDevIODico[ulCmp].usObjectType  == DEVIO_DATA_ALARM ) ||
							(psDevIODico[ulCmp].usObjectType  == DEVIO_DATA_LOGICAL ) ) ) ||
					// on demande les tablaux, string, totalisateurs...
					( (usObjectType == DEVIO_OBJECTS_ARRAY) && 
							(( psDevIODico[ulCmp].usObjectType  == DEVIO_DATA_ARRAY) ||
							( psDevIODico[ulCmp].usObjectType  == DEVIO_DATA_STRING) ||
							( psDevIODico[ulCmp].usObjectType  == DEVIO_DATA_STRUCTURE) || 
							( psDevIODico[ulCmp].usObjectType  == DEVIO_DATA_COUNTER) ||
							( psDevIODico[ulCmp].usObjectType  == DEVIO_DATA_CHRONOMETER))) ||
					//on demande toutes les variables et entrée / sorties entières
					( (usObjectType == DEVIO_OBJECTS_INTEGER) && 
							((( psDevIODico[ulCmp].usObjectType  >= DEVIO_DATA_BYTE) && 
							 (psDevIODico[ulCmp].usObjectType  <= DEVIO_DATA_LONG) ))) ||
					//on demande toutes les variables et entrée / sorties réelles
					( (usObjectType == DEVIO_OBJECTS_REAL) && 
							((( psDevIODico[ulCmp].usObjectType  >= DEVIO_DATA_FLOAT) && 
							 (psDevIODico[ulCmp].usObjectType  <= DEVIO_DATA_DOUBLE) ) ||
							(psDevIODico[ulCmp].usObjectType  == DEVIO_DATA_PHYSICAL )))
					)
				{
					// prendre le HANDLE de cet object et trouver son passport
					usErreur = DevIOGetPassport("",psDevIODico[ulCmp].hObjectHandle,&sPassport) ;

					if(!usErreur)
					{
						// vérifier l'appartenance
						// les paramètres canaux ne sont pas attaché à une carte...
						if((strcmp(sFilter.pszBoardName,"") == 0) || (sPassport.psBoard &&
									(_stricmp(sPassport.psBoard->sHeader.aucName,sFilter.pszBoardName)==0)))
						{
							// c'est dans la carte..Faudra -il- tenir compte des interfaces équipements
							// les canaux, interfaces canaux et paramètres cananaux ne sont pas attaché à une interface
							// équipement...
							if((strcmp(sFilter.pszInterfaceEquipmentName,"") == 0) ||
								(sPassport.psEquipmentInterface &&  
										(_stricmp(sPassport.psEquipmentInterface->sHeader.aucName,sFilter.pszInterfaceEquipmentName)==0)))
							{
								// c'est dans l'interface equipment
								if((strcmp(sFilter.pszEquipmentName,"") == 0) || (sPassport.psEquipment &&
											(_stricmp(sPassport.psEquipment->sHeader.aucName,sFilter.pszEquipmentName)==0)))
								{
									// c'est dans l'equipment
									// c'est dans l'interface equipment
									if((strcmp(sFilter.pszBlocName,"") == 0) || (sPassport.psBloc &&
											(_stricmp(sPassport.psBloc->sHeader.aucName,sFilter.pszBlocName)==0)))
									{	
										if((strcmp(sFilter.pszTaskName,"") == 0) ||
											DevIOIsInhibitionLink(sFilter.pszTaskName,DEVIO_NO_HANDLE,
															  NULL,psDevIODico[ulCmp].hObjectHandle))
										{	
											if(!sDevIOInitialisation.bSimulation)
											{
												if((usIOType == DEVIO_MAX_IOTYPE) ||
												// attention les tests suivants de type ne sont OK que pour des E/S
												(usIOType == sPassport.sMem.psHeaderGlobalIO->sHeaderIO.usIOType) ||
												((usIOType == DEVIO_INPUT) && (sPassport.sMem.psHeaderGlobalIO->sHeaderIO.usIOType == DEVIO_INPUT_OUTPUT)) || 
												((usIOType == DEVIO_OUTPUT) && (sPassport.sMem.psHeaderGlobalIO->sHeaderIO.usIOType == DEVIO_INPUT_OUTPUT))
													) 
												{																							
													// donc c'est un nom a donner..	
													usErreur = DevIOAddNameInList(&ulMaxEnregInList,
																		*pulNumberOfObject,
																		pacListOfObjectName,
																		sDevIOInitialisation.bLongName ? sPassport.sId.aucName : psDevIODico[ulCmp].aucName);
													if(!usErreur)
													{
														*pulNumberOfObject+= 1 ;
													}
												}
											}
											else
											{
												if((usIOType == DEVIO_MAX_IOTYPE) ||
												// attention les tests suivants de type ne sont OK que pour des E/S
													(usIOType != sPassport.sMem.psHeaderGlobalIO->sHeaderIO.usIOType) ) 
												{																							
													// donc c'est un nom a donner..	
													usErreur = DevIOAddNameInList(&ulMaxEnregInList,
																		*pulNumberOfObject,
																		pacListOfObjectName,
																		sDevIOInitialisation.bLongName ? sPassport.sId.aucName : psDevIODico[ulCmp].aucName);

													if(!usErreur)
													{
														*pulNumberOfObject+= 1 ;
													}
												}
											}
										}
									}
								}
							}
						}
					}
				}
			}
		}

		DevIoDBUnLock("DevIoGetObjectListEx");
	}

	if(*pulNumberOfObject)
		usErreur = DEVIO_OK;

return(usErreur);
}

DEVIO_API USHORT DevIoFreeObjectList(PCHAR acListOfObjectName)
{
USHORT usErreur;

	usErreur = MemFree(acListOfObjectName);

return(usErreur);	
}

DEVIO_API USHORT DevIoGetObjectList(	PSZ pszBoardName,
							PSZ pszInterfaceEquipmentName,
							PSZ pszEquipmentName,
							PSZ pszBlocName,
							enum e_DEVIO_Objects usObjectType,
							enum e_DEVIO_IOType usIOType,
							PULONG pulNumberOfObject,
							PCHAR	*pacListOfObjectName)
{
USHORT usErreur = DEVIO_NOT_FOUND;
_DEVIO_DB_FILTER	sFilter;


	if(pszBoardName != NULL)
		strcpy(sFilter.pszBoardName,pszBoardName);
	else
		strcpy(sFilter.pszBoardName,"");

	if(pszInterfaceEquipmentName != NULL)
		strcpy(sFilter.pszInterfaceEquipmentName,pszInterfaceEquipmentName);
	else
		strcpy(sFilter.pszInterfaceEquipmentName,"");

	if(pszEquipmentName != NULL)
		strcpy(sFilter.pszEquipmentName,pszEquipmentName);
	else
		strcpy(sFilter.pszEquipmentName,"");

	if(pszBlocName != NULL)
		strcpy(sFilter.pszBlocName,pszBlocName);
	else
		strcpy(sFilter.pszBlocName,"");

	strcpy(sFilter.pszTaskName,"");

	usErreur = DevIoGetObjectListEx(sFilter,
							usObjectType,
							usIOType,
							pulNumberOfObject,
							pacListOfObjectName);
	return usErreur;
}

static void ReallocateEqDataList(_PDEVIO_DB_EQ_DATA* ppsEquipmentData, PULONG pulAllocated, PULONG pulNumber)
{
	if (*ppsEquipmentData == 0)
	{
		*pulAllocated = DEVIO_MAX_ALLOC_LIST_NAME;
		*ppsEquipmentData = (_PDEVIO_DB_EQ_DATA)MemAlloc(*pulAllocated * sizeof(_DEVIO_DB_EQ_DATA));
		*pulNumber = 0;
	}
	else if (*pulNumber >= *pulAllocated)
	{
		*pulAllocated = *pulNumber + DEVIO_MAX_ALLOC_LIST_NAME;
		*ppsEquipmentData = (_PDEVIO_DB_EQ_DATA)MemRealloc(*ppsEquipmentData, *pulAllocated * sizeof(_DEVIO_DB_EQ_DATA));
	}
}

struct EnumerateEquipmentUserData {
	_PDEVIO_DB_EQ_DATA* ppsEquipmentData;
	PULONG pulNumber;
	ULONG ulAllocated;
};


BOOL DevIODBEnumerateEquipmentIndex_DataCb(USHORT usObjectType, DEVIO_OBJECT_NUMBER usObjectNumber, DEVIO_OBJECT_NUMBER usBlocNumber, DEVIO_OBJECT_NUMBER usEquipmentNumber, _DEVIO_OBJECT_HANDLE hHandle, PVOID userdata)
{
	struct EnumerateEquipmentUserData* pUserData = (struct EnumerateEquipmentUserData*)userdata;
	_PDEVIO_OBJECT_HEADER psHeader = (_PDEVIO_OBJECT_HEADER)&((PCHAR)sDevIODb[usObjectType].sMem.pVoid)[usObjectNumber * sDevIODb[usObjectType].usSizeofStruct];

	if (usObjectType == DEVIO_BLOC)
		psHeader = (_PDEVIO_OBJECT_HEADER)&sDevIODb[DEVIO_BLOC].sMem.psBloc[usObjectNumber].sHeader;

	ReallocateEqDataList(pUserData->ppsEquipmentData, &pUserData->ulAllocated, pUserData->pulNumber);
	(*pUserData->ppsEquipmentData)[*pUserData->pulNumber].usObjectType = usObjectType;
	(*pUserData->ppsEquipmentData)[*pUserData->pulNumber].ulObjectNumber = usObjectNumber;
	(*pUserData->ppsEquipmentData)[*pUserData->pulNumber].hHandle = hHandle;
	(*pUserData->ppsEquipmentData)[*pUserData->pulNumber].ulBlocNumber = usBlocNumber;
	strcpy((*pUserData->ppsEquipmentData)[*pUserData->pulNumber].achName, psHeader->aucName);
	(*pUserData->pulNumber) += 1;

	return FALSE;
}

BOOL DevIODBEnumerateEquipmentIndex_BlocCb(DEVIO_OBJECT_NUMBER usObjectNumber, DEVIO_OBJECT_NUMBER usEquipmentNumber, _DEVIO_OBJECT_HANDLE hHandle, PVOID userdata)
{
	return DevIODBEnumerateEquipmentIndex_DataCb(DEVIO_BLOC, usObjectNumber, DEVIO_UNSIGNIFIANT, usEquipmentNumber, hHandle, userdata);
}

BOOL DevIODBEnumerateEquipmentIndex_HistoCb(DEVIO_OBJECT_NUMBER usObjectNumber, DEVIO_OBJECT_NUMBER usEquipmentNumber, _DEVIO_OBJECT_HANDLE hHandle, PVOID userdata)
{
	return DevIODBEnumerateEquipmentIndex_DataCb(DEVIO_DATA_HISTORICAL, usObjectNumber, DEVIO_UNSIGNIFIANT, usEquipmentNumber, hHandle, userdata);
}

int compare_DEVIO_DB_EQ_DATA(const void* e1, const void* e2)
{
	_PDEVIO_DB_EQ_DATA elem1 = (_PDEVIO_DB_EQ_DATA)e1,
		elem2 = (_PDEVIO_DB_EQ_DATA)e2;
	return elem1->usObjectType < elem2->usObjectType ? -1 :
			elem1->usObjectType > elem2->usObjectType ? 1 :
			elem1->ulObjectNumber < elem2->ulObjectNumber ? -1 :
			elem1->ulObjectNumber > elem2->ulObjectNumber ? 1 : 0;
}

USHORT DevIODBEnumerateEquipmentIndex( DEVIO_OBJECT_NUMBER usEquipmentNumber, _PDEVIO_DB_EQ_DATA* ppsEquipmentData, PULONG pulNumber )
{
	struct EnumerateEquipmentUserData userdata;

	userdata.ppsEquipmentData = ppsEquipmentData;
	userdata.pulNumber = pulNumber;
	userdata.ulAllocated = 0;

	DevIOIndexScanBlocs(usEquipmentNumber, FALSE, DevIODBEnumerateEquipmentIndex_BlocCb, &userdata);
	DevIOIndexScanAllData(usEquipmentNumber, DEVIO_UNSIGNIFIANT_S, DevIODBEnumerateEquipmentIndex_DataCb, &userdata);
	DevIOIndexScanHistoricals(usEquipmentNumber, DevIODBEnumerateEquipmentIndex_HistoCb, &userdata);

	qsort(*userdata.ppsEquipmentData, *userdata.pulNumber, sizeof(_DEVIO_DB_EQ_DATA), compare_DEVIO_DB_EQ_DATA);
	
	return DEVIO_OK;
}

DEVIO_API USHORT DevIODBEnumerateEquipment( DEVIO_OBJECT_NUMBER usEquipmentNumber, _PDEVIO_DB_EQ_DATA* ppsEquipmentData, PULONG pulNumber )
{
USHORT usErreur = DEVIO_OK;
ULONG ulAllocated = 0;
DEVIO_OBJECT_NUMBER usIndex;
USHORT usObjectType;

	if (usEquipmentNumber == DEVIO_UNSIGNIFIANT)
		return DEVIO_OK;

	if (sDevIOInitialisation.bUseIndexes)
		DevIODBEnumerateEquipmentIndex( usEquipmentNumber, ppsEquipmentData, pulNumber );
	else
	{
		// blocs
	for( usIndex = 0; usIndex < sDevIODb[DEVIO_BLOC].ulNumber; usIndex++ )
		{
		_PDEVIO_BLOC pBloc = &sDevIODb[DEVIO_BLOC].sMem.psBloc[usIndex];
		if( pBloc->sHeaderIO.ulEquipmentNumber == usEquipmentNumber )
			{
				// controle de coherence
				if(( psDevIODico[pBloc->sHeader.hHandle].usObjectType == DEVIO_BLOC )
			&& ( psDevIODico[pBloc->sHeader.hHandle].ulObjectNumber == usIndex ))
				{
					ReallocateEqDataList(ppsEquipmentData, &ulAllocated, pulNumber);
					(*ppsEquipmentData)[*pulNumber].usObjectType = DEVIO_BLOC;
				(*ppsEquipmentData)[*pulNumber].ulObjectNumber = usIndex;
					(*ppsEquipmentData)[*pulNumber].hHandle = pBloc->sHeader.hHandle;
				(*ppsEquipmentData)[*pulNumber].ulBlocNumber = DEVIO_UNSIGNIFIANT;
					strcpy((*ppsEquipmentData)[*pulNumber].achName, pBloc->sHeader.aucName);
					(*pulNumber) += 1;
				}
			}
		}

		// Data
		for (usObjectType = DEVIO_DATA_BOOL; usObjectType <= DEVIO_DATA_STRING; usObjectType++)
		{
		for (usIndex = 0; usIndex < sDevIODb[usObjectType].ulNumber; usIndex++)
			{
			if (sDevIODb[usObjectType].sMem.psData[usIndex].sHeaderIO.ulEquipmentNumber == usEquipmentNumber)
				{
					// controle de coherence
					if(( psDevIODico[sDevIODb[usObjectType].sMem.psData[usIndex].sHeader.hHandle].usObjectType == usObjectType )
				&& ( psDevIODico[sDevIODb[usObjectType].sMem.psData[usIndex].sHeader.hHandle].ulObjectNumber == usIndex ))
					{
						ReallocateEqDataList(ppsEquipmentData, &ulAllocated, pulNumber);
						(*ppsEquipmentData)[*pulNumber].usObjectType = usObjectType;
					(*ppsEquipmentData)[*pulNumber].ulObjectNumber = usIndex;
						(*ppsEquipmentData)[*pulNumber].hHandle = sDevIODb[usObjectType].sMem.psData[usIndex].sHeader.hHandle;
					(*ppsEquipmentData)[*pulNumber].ulBlocNumber = sDevIODb[usObjectType].sMem.psData[usIndex].sHeaderIO.ulBlocNumber;
						strcpy((*ppsEquipmentData)[*pulNumber].achName, sDevIODb[usObjectType].sMem.psData[usIndex].sHeader.aucName);
						(*pulNumber) += 1;
					}
				}
			}
		}

		// datations
	for (usIndex = 0; usIndex < sDevIODb[DEVIO_DATA_DAY_TIME].ulNumber; usIndex++)
		{
		if (sDevIODb[DEVIO_DATA_DAY_TIME].sMem.psDayTime[usIndex].sHeaderIO.ulEquipmentNumber == usEquipmentNumber)
			{
				// controle de coherence
				if(( psDevIODico[sDevIODb[DEVIO_DATA_DAY_TIME].sMem.psDayTime[usIndex].sHeader.hHandle].usObjectType == DEVIO_DATA_DAY_TIME )
			&& ( psDevIODico[sDevIODb[DEVIO_DATA_DAY_TIME].sMem.psDayTime[usIndex].sHeader.hHandle].ulObjectNumber == usIndex ))
				{
					ReallocateEqDataList(ppsEquipmentData, &ulAllocated, pulNumber);
					(*ppsEquipmentData)[*pulNumber].usObjectType = DEVIO_DATA_DAY_TIME;
				(*ppsEquipmentData)[*pulNumber].ulObjectNumber = usIndex;
					(*ppsEquipmentData)[*pulNumber].hHandle = sDevIODb[DEVIO_DATA_DAY_TIME].sMem.psDayTime[usIndex].sHeader.hHandle;
				(*ppsEquipmentData)[*pulNumber].ulBlocNumber = sDevIODb[DEVIO_DATA_DAY_TIME].sMem.psDayTime[usIndex].sHeaderIO.ulBlocNumber;
					strcpy((*ppsEquipmentData)[*pulNumber].achName, sDevIODb[DEVIO_DATA_DAY_TIME].sMem.psDayTime[usIndex].sHeader.aucName);
					(*pulNumber) += 1;
				}
			}
		}

		// historiques
	for (usIndex = 0; usIndex < sDevIODb[DEVIO_DATA_HISTORICAL].ulNumber; usIndex++)
		{
		if (sDevIODb[DEVIO_DATA_HISTORICAL].sMem.psHistorical[usIndex].sHeaderIO.ulEquipmentNumber == usEquipmentNumber)
			{
				// controle de coherence
				if(( psDevIODico[sDevIODb[DEVIO_DATA_HISTORICAL].sMem.psHistorical[usIndex].sHeader.hHandle].usObjectType == DEVIO_DATA_HISTORICAL )
			&& ( psDevIODico[sDevIODb[DEVIO_DATA_HISTORICAL].sMem.psHistorical[usIndex].sHeader.hHandle].ulObjectNumber == usIndex ))
				{
					ReallocateEqDataList(ppsEquipmentData, &ulAllocated, pulNumber);
					(*ppsEquipmentData)[*pulNumber].usObjectType = DEVIO_DATA_HISTORICAL;
				(*ppsEquipmentData)[*pulNumber].ulObjectNumber = usIndex;
					(*ppsEquipmentData)[*pulNumber].hHandle = sDevIODb[DEVIO_DATA_HISTORICAL].sMem.psHistorical[usIndex].sHeader.hHandle;
				(*ppsEquipmentData)[*pulNumber].ulBlocNumber = DEVIO_UNSIGNIFIANT;
					strcpy((*ppsEquipmentData)[*pulNumber].achName, sDevIODb[DEVIO_DATA_HISTORICAL].sMem.psHistorical[usIndex].sHeader.aucName);
					(*pulNumber) += 1;
				}
			}
		}
		
		// fichiers
	for (usIndex = 0; usIndex < sDevIODb[DEVIO_DATA_FILE].ulNumber; usIndex++)
		{
		if (sDevIODb[DEVIO_DATA_FILE].sMem.psFile[usIndex].sHeaderIO.ulEquipmentNumber == usEquipmentNumber)
			{
				// controle de coherence
				if(( psDevIODico[sDevIODb[DEVIO_DATA_FILE].sMem.psFile[usIndex].sHeader.hHandle].usObjectType == DEVIO_DATA_FILE )
			&& ( psDevIODico[sDevIODb[DEVIO_DATA_FILE].sMem.psFile[usIndex].sHeader.hHandle].ulObjectNumber == usIndex ))
				{
					ReallocateEqDataList(ppsEquipmentData, &ulAllocated, pulNumber);
					(*ppsEquipmentData)[*pulNumber].usObjectType = DEVIO_DATA_FILE;
				(*ppsEquipmentData)[*pulNumber].ulObjectNumber = usIndex;
					(*ppsEquipmentData)[*pulNumber].hHandle = sDevIODb[DEVIO_DATA_FILE].sMem.psFile[usIndex].sHeader.hHandle;
				(*ppsEquipmentData)[*pulNumber].ulBlocNumber = sDevIODb[DEVIO_DATA_FILE].sMem.psFile[usIndex].sHeaderIO.ulBlocNumber;
					strcpy((*ppsEquipmentData)[*pulNumber].achName, sDevIODb[DEVIO_DATA_FILE].sMem.psFile[usIndex].sHeader.aucName);
					(*pulNumber) += 1;
				}
			}
		}
	}

	// variables physiques
	for( usIndex = 0; usIndex < sDevIODb[DEVIO_DATA_PHYSICAL].ulNumber; usIndex++ )
	{
		if( sDevIODb[DEVIO_DATA_PHYSICAL].sMem.psPhysical[usIndex].ulEquipmentNumber == usEquipmentNumber )
		{
			// controle de coherence
			if(( psDevIODico[sDevIODb[DEVIO_DATA_PHYSICAL].sMem.psPhysical[usIndex].sHeader.hHandle].usObjectType == DEVIO_DATA_PHYSICAL )
			&& ( psDevIODico[sDevIODb[DEVIO_DATA_PHYSICAL].sMem.psPhysical[usIndex].sHeader.hHandle].ulObjectNumber == usIndex ))
			{
				ReallocateEqDataList(ppsEquipmentData, &ulAllocated, pulNumber);
				(*ppsEquipmentData)[*pulNumber].usObjectType = DEVIO_DATA_PHYSICAL;
				(*ppsEquipmentData)[*pulNumber].ulObjectNumber = usIndex;
				(*ppsEquipmentData)[*pulNumber].hHandle = sDevIODb[DEVIO_DATA_PHYSICAL].sMem.psPhysical[usIndex].sHeader.hHandle;
				(*ppsEquipmentData)[*pulNumber].ulBlocNumber = DEVIO_UNSIGNIFIANT;
				strcpy((*ppsEquipmentData)[*pulNumber].achName, sDevIODb[DEVIO_DATA_PHYSICAL].sMem.psPhysical[usIndex].sHeader.aucName);
				(*pulNumber) += 1;
			}
		}
	}

	// variables logiques
	for( usIndex = 0; usIndex < sDevIODb[DEVIO_DATA_LOGICAL].ulNumber; usIndex++ )
	{
		if( sDevIODb[DEVIO_DATA_LOGICAL].sMem.psLogical[usIndex].ulEquipmentNumber == usEquipmentNumber )
		{
			// controle de coherence
			if(( psDevIODico[sDevIODb[DEVIO_DATA_LOGICAL].sMem.psLogical[usIndex].sHeader.hHandle].usObjectType == DEVIO_DATA_LOGICAL )
			&& ( psDevIODico[sDevIODb[DEVIO_DATA_LOGICAL].sMem.psLogical[usIndex].sHeader.hHandle].ulObjectNumber == usIndex ))
			{
				ReallocateEqDataList(ppsEquipmentData, &ulAllocated, pulNumber);
				(*ppsEquipmentData)[*pulNumber].usObjectType = DEVIO_DATA_LOGICAL;
				(*ppsEquipmentData)[*pulNumber].ulObjectNumber = usIndex;
				(*ppsEquipmentData)[*pulNumber].hHandle = sDevIODb[DEVIO_DATA_LOGICAL].sMem.psLogical[usIndex].sHeader.hHandle;
				(*ppsEquipmentData)[*pulNumber].ulBlocNumber = DEVIO_UNSIGNIFIANT;
				strcpy((*ppsEquipmentData)[*pulNumber].achName, sDevIODb[DEVIO_DATA_LOGICAL].sMem.psLogical[usIndex].sHeader.aucName);
				(*pulNumber) += 1;
			}
		}
	}

	// variables alarmes
	for( usIndex = 0; usIndex < sDevIODb[DEVIO_DATA_ALARM].ulNumber; usIndex++ )
	{
		if( sDevIODb[DEVIO_DATA_ALARM].sMem.psAlarm[usIndex].sLogical.ulEquipmentNumber == usEquipmentNumber )
		{
			// controle de coherence
			if(( psDevIODico[sDevIODb[DEVIO_DATA_ALARM].sMem.psAlarm[usIndex].sLogical.sHeader.hHandle].usObjectType == DEVIO_DATA_ALARM )
			&& ( psDevIODico[sDevIODb[DEVIO_DATA_ALARM].sMem.psAlarm[usIndex].sLogical.sHeader.hHandle].ulObjectNumber == usIndex ))
			{
				ReallocateEqDataList(ppsEquipmentData, &ulAllocated, pulNumber);
				(*ppsEquipmentData)[*pulNumber].usObjectType = DEVIO_DATA_ALARM;
				(*ppsEquipmentData)[*pulNumber].ulObjectNumber = usIndex;
				(*ppsEquipmentData)[*pulNumber].hHandle = sDevIODb[DEVIO_DATA_ALARM].sMem.psAlarm[usIndex].sLogical.sHeader.hHandle;
				(*ppsEquipmentData)[*pulNumber].ulBlocNumber = DEVIO_UNSIGNIFIANT;
				strcpy((*ppsEquipmentData)[*pulNumber].achName, sDevIODb[DEVIO_DATA_ALARM].sMem.psAlarm[usIndex].sLogical.sHeader.aucName);
				(*pulNumber) += 1;
			}
		}
	}

return usErreur;
}
