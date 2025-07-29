/******************************************************************************/
//
// NOM DU FICHIER: DbManadge.C			
//								
//   COMMENTAIRES:				
//
//   Fichier des fonctions de création, modification, supression dynamique d'entités
//	 dans la base de données.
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
// (c) Technilog - Gif Sur Yvette -    E.DECKE			27/10/2003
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

#include "servren.h"
#include "serv.h"

#include "DevIO.h"
#include "DevIoKit.h"
#include "DevIODBManagement.h"

#include "DevIO_srv.h"

#include "DevIOlangage.h"

#include "DevIOOPCServer.h"
#include "DevIODDEServer.h"
#include "indexes.h"

#define DEVIO_PREFIXE_FILE_TASK "tsk"


extern VOID DevIOInitPointerDataBloc(DEVIO_OBJECT_NUMBER ulBlocNumber );

extern VOID DevIOReInitEquipmentCallConnectTask2(USHORT usEquipmentNumber, USHORT usStatus, BOOL bLock);

extern USHORT DevioRedundancyAutoConfiguration (VOID);
extern USHORT DevioGetNumberOfConnectedEquipmentsOn(DEVIO_OBJECT_NUMBER usNumCanal);


// mémoire d'acces temporaire de creation d'un bloc en auto conf
_PDEVIO_BLOC psMemTempCreateBlock; 

// memorisation du lock de la DB
#define LEN_USERDBLOCK	64
CHAR achUserDBLock[LEN_USERDBLOCK + 1];
DWORD dwThreadDBLock = 0;



USHORT DevIOUpDateDicoFile (_DEVIO_OBJECT_HANDLE hHandle)
{
CHAR	achFileName[MAX_PATH];
USHORT usErreur = DEVIO_OK;
ULONG	ulTailleFile;

	// on ouvre le fichier des inhibitions
	sprintf(achFileName,"%s\\%s", sDevIOInitialisation.pszDataBase
								,DEVIO_DB_FILE_DICTIONNARY);


	// optimisation
	if (hHandle == DEVIO_NO_HANDLE)
	{
   		ulTailleFile = (ULONG)(sDevIODico.ulNumberOfObjects) *
						(ULONG)sizeof(_DEVIO_RECORD_DICTIONNARY) ;

		usErreur  = DevIOUnLoadFile (achFileName, 0, (PCHAR)(psDevIODico), ulTailleFile, 0,TRUE);
	}
	else
	{
   		ulTailleFile = (ULONG)sizeof(_DEVIO_RECORD_DICTIONNARY) ;

		usErreur  = DevIOUnLoadFile (achFileName, 0,
									(PCHAR)(&psDevIODico[hHandle]),
									ulTailleFile,
									hHandle * ulTailleFile,FALSE);
	}

	return (usErreur);
}

#define DEVIO_REALLOC_GRANULARITY 500
USHORT	DevIoDBAlloc(enum e_DEVIO_Objects usTypeObject, _PDEVIO_OBJECT_HANDLE phDevIOHandle)
{
	USHORT usErreur = DEVIO_OK;

	// Ne pas authoriser la création d'équipements si le nombre d'entrées dans
	//  le dictionnaire est déjà supérieur à la limite du nombre d'entités.
	// Dans tous les cas, ne pas dépasser la limite de capacité du dictionnaire qui est de 10%
	//  supérieure à la limite du nombre d'entités
	//
	if (sDevIODico.ulNumberOfObjects < sDevIODico.ulCapacity &&
		(usTypeObject != DEVIO_EQUIPMENT || sDevIODico.ulNumberOfObjects < DEVIO_MAX_ENREG_DICO_LOAD))
	{
		if (sDevIODb[usTypeObject].ulNumber >= DEVIO_MAX_OBJECTS_BY_TYPE)
			return DEVIO_DB_FULL;

		if (sDevIODb[usTypeObject].bFileMapped)
		{
			UCHAR aucNameFile[MAX_PATH + 1];
			ULONG	ulOldCapacity = sDevIODb[usTypeObject].ulCapacity;
			SIZE_T usSizeofStruct = sDevIODb[usTypeObject].usSizeofStruct;
			BOOL bRemap = FALSE;

			sprintf(aucNameFile, "%s\\%s", sDevIOInitialisation.pszDataBase,
				sDevIODb[usTypeObject].aucName);

			if (ulOldCapacity > 0)
			{
				if (sDevIODb[usTypeObject].ulNumber >= ulOldCapacity)
				{
					UnmapViewOfFile(sDevIODb[usTypeObject].sMem.pVoid);
					CloseHandle(sDevIODb[usTypeObject].hFileMapping);

					sDevIODb[usTypeObject].ulCapacity += DEVIO_REALLOC_GRANULARITY;
					bRemap = TRUE;
			}
		}
		else
		{
				if (sDevIODb[usTypeObject].hMappedFile == 0 || sDevIODb[usTypeObject].hMappedFile == INVALID_HANDLE_VALUE)
				{
					sDevIODb[usTypeObject].hMappedFile = CreateFile(aucNameFile, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
					if (sDevIODb[usTypeObject].hMappedFile == INVALID_HANDLE_VALUE)
						return DEVIO_SYSTEM_ERROR;
				}

				sDevIODb[usTypeObject].ulCapacity = DEVIO_REALLOC_GRANULARITY;
				bRemap = TRUE;
			}

			if (bRemap)
			{
				SIZE_T fileSize = usSizeofStruct * sDevIODb[usTypeObject].ulCapacity;
				SetFilePointer(sDevIODb[usTypeObject].hMappedFile, (LONG)fileSize, 0, FILE_BEGIN);
				SetEndOfFile(sDevIODb[usTypeObject].hMappedFile);
				sDevIODb[usTypeObject].hFileMapping = CreateFileMapping(sDevIODb[usTypeObject].hMappedFile, NULL, PAGE_READWRITE, 0, (DWORD)fileSize, NULL);
				if (sDevIODb[usTypeObject].hFileMapping == INVALID_HANDLE_VALUE)
					return DEVIO_SYSTEM_ERROR;

				sDevIODb[usTypeObject].sMem.pVoid = MapViewOfFile(sDevIODb[usTypeObject].hFileMapping, FILE_MAP_ALL_ACCESS, 0, 0, 0);
				if (sDevIODb[usTypeObject].sMem.pVoid == 0)
					return DEVIO_SYSTEM_ERROR;

				memset(sDevIODb[usTypeObject].sMem.pChar + ulOldCapacity * usSizeofStruct, 0, DEVIO_REALLOC_GRANULARITY * usSizeofStruct);
			}
		}
		else if (sDevIODb[usTypeObject].ulNumber)
		{
			if (sDevIODb[usTypeObject].ulNumber >= sDevIODb[usTypeObject].ulCapacity)
			{
				sDevIODb[usTypeObject].ulCapacity += DEVIO_REALLOC_GRANULARITY;

				// on réalloue pour une structure suplémentaire
				sDevIODb[usTypeObject].sMem.pVoid = MemRealloc(sDevIODb[usTypeObject].sMem.pVoid,
					sDevIODb[usTypeObject].usSizeofStruct * sDevIODb[usTypeObject].ulCapacity);
			}
		}
		else
		{
			sDevIODb[usTypeObject].ulCapacity = DEVIO_REALLOC_GRANULARITY;
			// il n'y avait pas d'entités de ce type. Première allocation de la table mémoire
			sDevIODb[usTypeObject].sMem.pVoid = MemAlloc(sDevIODb[usTypeObject].usSizeofStruct * sDevIODb[usTypeObject].ulCapacity);
		}


		// rajout pour mettre a jour dans le cas des blocs
		if (sDevIODb[usTypeObject].sMem.pVoid)
		{
			// si pas trouve de place libre dans le Dico
			if (psDevIODico)
			{
				// handle = indice du nouvel enregistrement DICO
				*phDevIOHandle = sDevIODico.ulNumberOfObjects;

				// initialisation du dico
				psDevIODico[*phDevIOHandle].usObjectType   = usTypeObject;
				psDevIODico[*phDevIOHandle].ulObjectNumber = sDevIODb[usTypeObject].ulNumber;
				psDevIODico[*phDevIOHandle].hObjectHandle  = *phDevIOHandle;
				psDevIODico[*phDevIOHandle].usInternalState = DEVIO_INITIALISATION;

				// un élément en plus dans le dico
				sDevIODico.ulNumberOfObjects += 1;

				sDevIOInfoServeur.aulVolumes[0] = sDevIODico.ulNumberOfObjects;
				DevIOSetVolumesServerOPC(0);
		
				// on a un élément de plus dans le type
				sDevIODb[usTypeObject].ulNumber += 1;
			}
			else
				usErreur = DEVIO_SYSTEM_ERROR;
			}
		else
			usErreur = DEVIO_SYSTEM_ERROR;
		}
	else
		usErreur = DEVIO_DB_FULL;


	return(usErreur);
}


USHORT DevIODBInitFields (enum e_DEVIO_Objects usObjectType, DEVIO_OBJECT_NUMBER usNumType, PVOID psDBStruct)
{
USHORT usError = DEVIO_OK;

	switch (usObjectType)
	{
	case DEVIO_BOARD:
	case DEVIO_CHANNEL_INTERFACE:
	case DEVIO_CHANNEL_PARAMETERS:
	case DEVIO_EQUIPMENT:
	case DEVIO_BLOC:
		// rien a faire
		break;

	case DEVIO_CHANNEL:
		sDevIODb[DEVIO_CHANNEL].sMem.psChannel[usNumType].hWntHandle = 0;
		break;

	case DEVIO_EQUIPMENT_INTERFACE:
		sDevIODb[DEVIO_EQUIPMENT_INTERFACE].sMem.psEquipmentInterface[usNumType].hWntHandle = 0;
		break;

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
	case DEVIO_DATA_STRING:
	case DEVIO_DATA_ARRAY:
		sDevIODb[usObjectType].sMem.psData[usNumType].sHeaderIO.ulEquipmentNumber
			= ((_PDEVIO_DATA)psDBStruct)->sHeaderIO.ulEquipmentNumber;
		sDevIODb[usObjectType].sMem.psData[usNumType].sHeaderIO.ulBlocNumber = DEVIO_UNSIGNIFIANT;
		break;
	
	case DEVIO_DATA_STRUCTURE:
		// entite non supportee
		break;

	case DEVIO_DATA_DAY_TIME:
		sDevIODb[usObjectType].sMem.psDayTime[usNumType].sHeaderIO.ulEquipmentNumber
			= ((_PDEVIO_DAY_TIME_DATA)psDBStruct)->sHeaderIO.ulEquipmentNumber;
		sDevIODb[usObjectType].sMem.psDayTime[usNumType].sHeaderIO.ulBlocNumber = DEVIO_UNSIGNIFIANT;
		break;

	case DEVIO_DATA_HISTORICAL:
		sDevIODb[usObjectType].sMem.psHistorical[usNumType].sHeaderIO.ulEquipmentNumber
			= ((_PDEVIO_HISTORICAL_DATA)psDBStruct)->sHeaderIO.ulEquipmentNumber;
		sDevIODb[usObjectType].sMem.psHistorical[usNumType].sHeaderIO.ulBlocNumber = DEVIO_UNSIGNIFIANT;
		break;

	case DEVIO_LINK_HISTORICAL:
		// rien a faire
		break;

	case DEVIO_DATA_FILE:
		sDevIODb[usObjectType].sMem.psFile[usNumType].sHeaderIO.ulEquipmentNumber
			= ((_PDEVIO_FILE_DATA)psDBStruct)->sHeaderIO.ulEquipmentNumber;
		sDevIODb[usObjectType].sMem.psFile[usNumType].sHeaderIO.ulBlocNumber = DEVIO_UNSIGNIFIANT;
		break;

	case DEVIO_DATA_LOGICAL:
		sDevIODb[usObjectType].sMem.psLogical[usNumType].ulEquipmentNumber
			= ((_PDEVIO_LOGICAL_DATA)psDBStruct)->ulEquipmentNumber;
		break;

	case DEVIO_DATA_PHYSICAL:
		sDevIODb[usObjectType].sMem.psPhysical[usNumType].ulEquipmentNumber
			= ((_PDEVIO_PHYSICAL_DATA)psDBStruct)->ulEquipmentNumber;
		break;

	case DEVIO_DATA_COUNTER:
	case DEVIO_DATA_CHRONOMETER:
		break;

	case DEVIO_DATA_ALARM:
		sDevIODb[usObjectType].sMem.psAlarm[usNumType].sLogical.ulEquipmentNumber
			= ((_PDEVIO_ALARM_DATA)psDBStruct)->sLogical.ulEquipmentNumber;
		break;

	case DEVIO_TASK:
	case DEVIO_GROUP:
		break;

	case DEVIO_SCRIPT:
	case DEVIO_GROUP_CONTEXT:
	case DEVIO_CURVE_XY:
	case DEVIO_CURVE_XYZ:
		break;

	default:
		break;
	}

return (usError);
}


// déclaration d'une donnée dans le dico
USHORT DevIoDBRegister(PSZ pszName, enum e_DEVIO_Objects usObjectType, _PDEVIO_ID psDevIOId, PVOID psDBStruct)
{
USHORT usErreur = DEVIO_NOT_FOUND;
_DEVIO_OBJECT_HANDLE  hDevIOHandle = DEVIO_NO_HANDLE ;

	if (strlen(pszName) > DEVIO_LEN_OBJECT_NAME)
		return DEVIO_TOO_SMALL;

	if(psDevIODico)
	{
		if (sDevIOInitialisation.bUseIndexes)
		{
			hDevIOHandle = DevIODicoMapFindUnused((USHORT)usObjectType);
			if (hDevIOHandle != DEVIO_NO_HANDLE)
				usErreur = DEVIO_OK;
		}
		else
		{
			///on recherche par nom. Trouver le HANDLE
			// Intégrer ici une recherche par H-Coding
			for(hDevIOHandle = 0 ; hDevIOHandle < sDevIODico.ulNumberOfObjects ; hDevIOHandle++)
			{
				if( psDevIODico[hDevIOHandle].usObjectType == usObjectType &&
					psDevIODico[hDevIOHandle].aucName[0] == '\0' )
				{
					// on a trouvé une place libre qui correspond à une donnée de même type détruite 
					// => on connait sont indice libre dans la mémoire et on réutilise cette place
				// qui est la 1ère trouvée
					usErreur = DEVIO_OK;
					// on sort de la boucle
					break;
				}
			}
		}

		if(usErreur)
		{
			// on n'a pas trouvé de place libre => on alloue un nouvel enregistrement :
			usErreur = DevIoDBAlloc(usObjectType, &hDevIOHandle);
			if (usErreur == DEVIO_OK)
				strcpy(psDevIODico[hDevIOHandle].aucName, pszName);
		}
		else
		{
			// pour les fichiers mappés, suite à la réduction du ulNumber au dernier enregistrement réel lors du chargement de la base,
			// il se peut quand même que le trou soit référencé dans le dico => correction du ulNumber
			if ((sDevIODb[usObjectType].bFileMapped) && (sDevIODb[usObjectType].ulNumber == psDevIODico[hDevIOHandle].ulObjectNumber))
				if (sDevIODb[usObjectType].ulNumber < sDevIODb[usObjectType].ulCapacity)
					sDevIODb[usObjectType].ulNumber++;

			// on est en creation temps reel quand meme
			psDevIODico[hDevIOHandle].usInternalState = DEVIO_INITIALISATION;
		}

		if(!usErreur)
		{
			sDevIOInfoServeur.aulVolumes[DEVIO_MAX_OBJECTS] += 1;
			sDevIOInfoServeur.aulVolumes[usObjectType] += 1;

			// ok on a l'identité et on a alloué.
			// on enregistre le nom
			strcpy(psDevIODico[hDevIOHandle].aucName, pszName);

			// et on (re)initialise certains champs
			DevIODBInitFields (usObjectType, psDevIODico[hDevIOHandle].ulObjectNumber, psDBStruct);

			DevIOGetDicoIdentity(hDevIOHandle, psDevIOId);
		}
	}
	else
	{
		if(psDevIOId)
		{
			psDevIOId->hObjectHandle = DEVIO_NO_HANDLE;
			psDevIOId->ulObjectNumber = DEVIO_UNSIGNIFIANT;
			psDevIOId->usObjectType = DEVIO_UNSIGNIFIANT_S;
		}
	}


return(usErreur);
}


USHORT DEVIO_API DevIoDBSuppress(PSZ pszName,  // nom de l'entité (entrée)
							   _DEVIO_OBJECT_HANDLE	hDevIOHandle, //handle (entrée)
							   _PDEVIO_ID psDevIOId,	// retour : identité complète	
							   BOOL	bForced) // retrait forcé, on supprime l'entité et ses liens
{
USHORT usErreur = DEVIO_NOT_SUPPORTED ; // par défaut : non supporté dabs cette version
_DEVIO_PASSPORT sPassport ;
BOOL	bDicoUnit = FALSE;
USHORT	usType;
USHORT	usLevelExtendedName;					// travail en nom long
CHAR	pszEquipmentName[DEVIO_LEN_OBJECT_NAME + 1];
CHAR	pszLevel1Name[DEVIO_LEN_OBJECT_LONG_NAME + 1];
CHAR	pszLevel0Name[DEVIO_LEN_OBJECT_LONG_NAME + 1];
CHAR	pszLongNameId[DEVIO_LEN_OBJECT_LONG_NAME + 1];
DEVIO_OBJECT_NUMBER	ulEquipmentID = DEVIO_UNSIGNIFIANT;

	if(!sDevIOClient.bStop)
	{
		// récupérer tous les adress DB liées à cette données et son
		// identité (Handle, type, num...
		usErreur = DevIOGetPassport(pszName,hDevIOHandle,&sPassport) ;

		if(usErreur != DEVIO_NOT_FOUND)
		{
			// par defaut
			strcpy(pszLongNameId, sPassport.sId.aucName);
			// attention, s'il n'y avait pas de handle en entree, on est sur un lien avec ce type d'entite
			if (hDevIOHandle == DEVIO_NO_HANDLE)
			{
				switch (sPassport.sId.usObjectType)
				{
				case DEVIO_DATA_HISTORICAL:
					usType = DEVIO_LINK_HISTORICAL;
					break;

				default:
					usType = sPassport.sId.usObjectType;
					break;
				}
			}
			else
			{
				usType = sPassport.sId.usObjectType;
			}

			// ok on a trouvé... on supprime
			switch(usType)
			{
			case DEVIO_BOARD:
				usErreur = DevIODBDeleteBoard (sPassport);
				break;

			case DEVIO_CHANNEL_INTERFACE:
				usErreur = DevIODBDeleteIC (sPassport);
				break;

			case DEVIO_CHANNEL_PARAMETERS:
				usErreur = DevIODBDeleteChannelParameters (sPassport);
				break;

			case DEVIO_CHANNEL:
				usErreur = DevIODBDeleteChannel (sPassport);
				break;

			case DEVIO_EQUIPMENT_INTERFACE:
				usErreur = DevIODBDeleteIE (sPassport);
				break;

			case DEVIO_EQUIPMENT:
				usErreur = DevIODBDeleteEquipment (sPassport);
				break;

			case DEVIO_BLOC:
				ulEquipmentID = ((_PDEVIO_BLOC)sPassport.sMem.pVoid)->sHeaderIO.ulEquipmentNumber;
				usErreur = DevIODBDeleteBlock (sPassport, bForced);
				break;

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
			case DEVIO_DATA_STRING:
			case DEVIO_DATA_ARRAY:
				ulEquipmentID = ((_PDEVIO_DATA)sPassport.sMem.pVoid)->sHeaderIO.ulEquipmentNumber;
				usErreur = DevIODBDeleteData (sPassport);
				bDicoUnit = TRUE;
				break;
			
			case DEVIO_DATA_STRUCTURE:
				// entite non supportee !
				ulEquipmentID = ((_PDEVIO_DATA)sPassport.sMem.pVoid)->sHeaderIO.ulEquipmentNumber;
				bDicoUnit = TRUE;
				break;

			case DEVIO_DATA_DAY_TIME:
				ulEquipmentID = ((_PDEVIO_DAY_TIME_DATA)sPassport.sMem.pVoid)->sHeaderIO.ulEquipmentNumber;
				usErreur = DevIODBDeleteDayTime (sPassport);
				bDicoUnit = TRUE;
				break;

			case DEVIO_DATA_HISTORICAL:
				ulEquipmentID = ((_PDEVIO_HISTORICAL_DATA)sPassport.sMem.pVoid)->sHeaderIO.ulEquipmentNumber;
				usErreur = DevIODBDeleteHistorical (sPassport);
				bDicoUnit = TRUE;
				break;

			case DEVIO_LINK_HISTORICAL:
				usErreur = DevIODBDeleteHistoricalLink (sPassport);
				break;

			case DEVIO_DATA_FILE:
				ulEquipmentID = ((_PDEVIO_FILE_DATA)sPassport.sMem.pVoid)->sHeaderIO.ulEquipmentNumber;
				usErreur = DevIODBDeleteFile (sPassport);
				bDicoUnit = TRUE;
				break;

			case DEVIO_DATA_LOGICAL:
				ulEquipmentID = ((_PDEVIO_LOGICAL_DATA)sPassport.sMem.pVoid)->ulEquipmentNumber;
				usErreur = DevIODBDeleteVarLogical( &sPassport );
				break;

			case DEVIO_DATA_PHYSICAL:
				ulEquipmentID = ((_PDEVIO_PHYSICAL_DATA)sPassport.sMem.pVoid)->ulEquipmentNumber;
				usErreur = DevIODBDeleteVarPhysical( &sPassport );
				break;

			case DEVIO_DATA_COUNTER:
			case DEVIO_DATA_CHRONOMETER:
				// non realise pour l'instant
				bDicoUnit = TRUE;
				break;

			case DEVIO_DATA_ALARM:
				ulEquipmentID = ((_PDEVIO_ALARM_DATA)sPassport.sMem.pVoid)->sLogical.ulEquipmentNumber;
				usErreur = DevIODBDeleteVarAlarm( sPassport );
				bDicoUnit = TRUE;
				break;

			// traitements effectues pour la SNCF;
			case DEVIO_TASK:
				usErreur = DevIoDBSuppressTask(sPassport, bForced);
				break;
			case DEVIO_GROUP:
				usErreur = DevIoDBSuppressGroup(sPassport);
				break;

			case DEVIO_SCRIPT:
			case DEVIO_GROUP_CONTEXT:
			case DEVIO_CURVE_XY:
			case DEVIO_CURVE_XYZ:
				// non realise pour l'instant
				break;

			default:
				break;
			}

			if (!usErreur)
			{
				

				if (ulEquipmentID < sDevIODb[DEVIO_EQUIPMENT].ulNumber)
				{
					//strcpy (pszLevel0Name, pszLongNameId);

					// on recupere le nom court le cas echeant
					usLevelExtendedName = DevIOLongName2ShortName(pszLongNameId,
						pszEquipmentName,
						pszLevel1Name,
						pszLevel0Name);

					// si nom court: passer en nom long sous la forme "equipement.entite"
					// meme si une donnee appartient a un bloc
					memset(pszLongNameId, 0, DEVIO_LEN_OBJECT_LONG_NAME);
					strcpy(pszLongNameId, sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[ulEquipmentID].sHeader.aucName);
					pszLongNameId[strlen(pszLongNameId)] = DEVIO_LONG_NAME_SEPARATION_CHAR;
					strcat(pszLongNameId, pszLevel0Name);

				}

				// CT:12/05/08 attention en suppression, la mise a jour unitaire du dico
				// ne peut etre faite que pour les entites n'ayant pas de sous entites
				// pour les autres types les suppressions peuvent etre en cascades
				if (bDicoUnit)
				{
					usErreur = DevIOUpDateDicoFile (sPassport.sId.hObjectHandle);
				}
				else
				{
					usErreur = DevIOUpDateDicoFile (DEVIO_UNSIGNIFIANT);
				}

				// il faut que le fichier des descriptions suive les handles
				DevIOSetDescription (sPassport.sId.aucName, sPassport.sId.hObjectHandle, "");
			}

			if(psDevIOId)
			{
				// on l'a reconnu, il est démasqué...on retourne son identité.
				*psDevIOId = sPassport.sId ;
			}
		}
	}

return(usErreur);
}

// mise à jour d'une entité en mémoire
USHORT DEVIO_API DevIoDBSelect(PSZ pszName,  // nom de l'entité (entrée)
							   _DEVIO_OBJECT_HANDLE	hDevIOHandle, //handle (entrée)
							   PVOID		psDBStruct,		 // données de configuration
							   _PDEVIO_ID psDevIOId)		  // retour : identité complète	
{
USHORT usErreur = DEVIO_NOT_SUPPORTED ; // par défaut : non supporté dabs cette version
_DEVIO_PASSPORT sPassport ;

	if(!sDevIOClient.bStop)
	{
		// récupérer tous les adress DB liées à cette données et son
		// identité (Handle, type, num...
		usErreur = DevIOGetPassport(pszName,hDevIOHandle,&sPassport) ;

		if(usErreur != DEVIO_NOT_FOUND)
		{
			// ok on peut mettre à jour l'entité
			switch(sPassport.sId.usObjectType)
			{
			case  DEVIO_TASK :
				// Mise à jour d'une tâche planifiée
				// (script, porgramme windows, inhibition)
				DevIOSelectTask(sPassport,psDBStruct);
				break;
			default:
				break;
			}
	
			if(psDevIOId)
			{
				// on l'a reconnu, il est démasqué...on retourne son identité.
				*psDevIOId = sPassport.sId ;
			}
		}
	}

return(usErreur);
}

// mise à jour d'une entité en mémoire
USHORT DEVIO_API DevIoDBUpdate(PSZ pszName,  // nom de l'entité (entrée)
							   _DEVIO_OBJECT_HANDLE	hDevIOHandle, //handle (entrée)
							   PVOID		psDBStruct,		 // données de configuration
							   _PDEVIO_ID psDevIOId, USHORT usTypeInitialisation)		  // retour : identité complète	
{
USHORT usErreur = DEVIO_NOT_SUPPORTED ; // par défaut : non supporté dans cette version
_DEVIO_PASSPORT sPassport ;
USHORT	usType;
USHORT	usLevelExtendedName;					// travail en nom long
CHAR	pszEquipmentName[DEVIO_LEN_OBJECT_NAME + 1];
CHAR	pszLevel1Name[DEVIO_LEN_OBJECT_LONG_NAME + 1];
CHAR	pszLevel0Name[DEVIO_LEN_OBJECT_LONG_NAME + 1];
CHAR	pszLongNameId[DEVIO_LEN_OBJECT_LONG_NAME + 1];
DEVIO_OBJECT_NUMBER	ulEquipmentID = DEVIO_UNSIGNIFIANT;

	if(!sDevIOClient.bStop)
	{
		// récupérer toutes les adresses DB liées à cette donnée et son
		// identité (Handle, type, num...
		usErreur = DevIOGetPassport(pszName,hDevIOHandle,&sPassport) ;

		if(usErreur != DEVIO_NOT_FOUND)
		{
			// par defaut
			strcpy(pszLongNameId, sPassport.sId.aucName);
			// attention, s'il n'y avait pas de handle en entree, on est sur un lien avec ce type d'entite
			if (hDevIOHandle == DEVIO_NO_HANDLE)
			{
				switch (sPassport.sId.usObjectType)
				{
				case DEVIO_DATA_HISTORICAL:
					usType = DEVIO_LINK_HISTORICAL;
					break;

				default:
					usType = sPassport.sId.usObjectType;
					break;
				}
			}
			else
			{
				usType = sPassport.sId.usObjectType;
			}

			// ok on peut mettre à jour l'entité
			switch(usType)
			{
			case DEVIO_BOARD:
				usErreur = DevIODBUpdateBoard (sPassport, psDBStruct);
				break;

			case DEVIO_CHANNEL_INTERFACE:
				usErreur = DevIODBUpdateIC (sPassport, psDBStruct);
				break;

			case DEVIO_CHANNEL_PARAMETERS:
				usErreur = DevIODBUpdateChannelParameters (sPassport, psDBStruct);
				break;

			case DEVIO_CHANNEL:
				usErreur = DevIODBUpdateChannel (sPassport, psDBStruct);
				break;

			case DEVIO_EQUIPMENT_INTERFACE:
				usErreur = DevIODBUpdateIE (sPassport, psDBStruct);
				break;

			case DEVIO_EQUIPMENT:
				usErreur = DevIODBUpdateEquipment (sPassport, psDBStruct);
				break;

			case DEVIO_BLOC:
				usErreur = DevIODBUpdateBlock (sPassport, psDBStruct, usTypeInitialisation);
				ulEquipmentID = ((_PDEVIO_BLOC)psDBStruct)->sHeaderIO.ulEquipmentNumber;
				break;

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
			case DEVIO_DATA_STRING:
			case DEVIO_DATA_ARRAY:
				usErreur =  DevIODBUpdateData(sPassport, psDBStruct, usTypeInitialisation);
				ulEquipmentID = ((_PDEVIO_DATA)psDBStruct)->sHeaderIO.ulEquipmentNumber;
				break;
			
			case DEVIO_DATA_STRUCTURE:
				// entite non supportee !
				ulEquipmentID = ((_PDEVIO_DATA)psDBStruct)->sHeaderIO.ulEquipmentNumber;
				break;

			case DEVIO_DATA_DAY_TIME:
				usErreur = DevIODBUpdateDayTime (sPassport, psDBStruct, usTypeInitialisation);
				ulEquipmentID = ((_PDEVIO_DAY_TIME_DATA)psDBStruct)->sHeaderIO.ulEquipmentNumber;
				break;

			case DEVIO_DATA_HISTORICAL:
				usErreur = DevIODBUpdateHistorical (sPassport, psDBStruct, usTypeInitialisation);
				ulEquipmentID = ((_PDEVIO_HISTORICAL_DATA)psDBStruct)->sHeaderIO.ulEquipmentNumber;
				break;

			case DEVIO_LINK_HISTORICAL:
				usErreur = DevIODBUpdateHistoricalLink (sPassport, psDBStruct);
				break;

			case DEVIO_DATA_FILE:
				usErreur = DevIODBUpdateFile (sPassport, psDBStruct, usTypeInitialisation);
				ulEquipmentID = ((_PDEVIO_FILE_DATA)psDBStruct)->sHeaderIO.ulEquipmentNumber;
				break;

			case DEVIO_DATA_LOGICAL:
				usErreur = DevIODBUpdateVarLogical(&sPassport, psDBStruct, usTypeInitialisation);
				ulEquipmentID = ((_PDEVIO_LOGICAL_DATA)psDBStruct)->ulEquipmentNumber;
				break;

			case DEVIO_DATA_PHYSICAL:
				usErreur = DevIODBUpdateVarPhysical(&sPassport, psDBStruct, usTypeInitialisation);
				ulEquipmentID = ((_PDEVIO_PHYSICAL_DATA)psDBStruct)->ulEquipmentNumber;
				break;

			case DEVIO_DATA_COUNTER:
			case DEVIO_DATA_CHRONOMETER:
				// non realise pour l'instant
				break;

			case DEVIO_DATA_ALARM:
				DevIODBUpdateVarAlarm( sPassport, psDBStruct, usTypeInitialisation );
				ulEquipmentID = ((_PDEVIO_ALARM_DATA)psDBStruct)->sLogical.ulEquipmentNumber;
				break;

			// traitements effectues pour la SNCF; voir si modif possibles (struct lights ?)
			case  DEVIO_TASK :
				// Mise à jour d'une tâche planifiée (script, porgramme windows, inhibition)
				usErreur = DevIOUpDateTask(sPassport,psDBStruct);
				break;

			case  DEVIO_GROUP :
				// Mise à jour d'un groupe
				DevIOUpDateGroup(sPassport,psDBStruct);
				break;

			case DEVIO_SCRIPT:
			case DEVIO_GROUP_CONTEXT:
			case DEVIO_CURVE_XY:
			case DEVIO_CURVE_XYZ:
				// non realise pour l'instant
				break;

			default:
				break;
			}
			
			
			if (!usErreur)
			{
				if (ulEquipmentID < sDevIODb[DEVIO_EQUIPMENT].ulNumber)
				{
					//strcpy (pszLevel0Name, pszLongNameId);

					// on recupere le nom court le cas echeant
					usLevelExtendedName = DevIOLongName2ShortName(pszLongNameId,
						pszEquipmentName,
						pszLevel1Name,
						pszLevel0Name);

					// si nom court: passer en nom long sous la forme "equipement.entite"
					// meme si une donnee appartient a un bloc
					memset(pszLongNameId, 0, DEVIO_LEN_OBJECT_LONG_NAME);
					strcpy(pszLongNameId, sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[ulEquipmentID].sHeader.aucName);
					pszLongNameId[strlen(pszLongNameId)] = DEVIO_LONG_NAME_SEPARATION_CHAR;
					strcat(pszLongNameId, pszLevel0Name);

				}
				
				DevIODicoMapInsert(pszLongNameId, usType, sPassport.sId.hObjectHandle);


				if (sPassport.sId.usObjectType != DEVIO_LINK_HISTORICAL)
				{
					// l'entité existe => elle n'est plus en cours de création (testée par GetPassport)
					psDevIODico[sPassport.sId.hObjectHandle].usInternalState = DEVIO_START;
					usErreur = DevIOUpDateDicoFile (sPassport.sId.hObjectHandle);
					// il faut que le fichier des descriptions suive les handles (crees ou modifies)
					// bien que les descriptions ne soient pas transmises
					DevIOSetDescription (sPassport.sId.aucName, sPassport.sId.hObjectHandle, "");
				}
			}

			if(psDevIOId)
			{
				// on l'a reconnu, il est démasqué...on retourne son identité.
				*psDevIOId = sPassport.sId ;
			}
		}
	}

return(usErreur);
}

// création d'une entité en mémoire
USHORT DEVIO_API DevIoDBCreate(PSZ pszName, // nom de l'entité (entrée)
							   enum e_DEVIO_Objects usObjectType, // type d'entité (entrée)
							   PVOID		psDBStruct,		 // données de configuration
	  						   _PDEVIO_ID psDevIOId)		  // retour : identité complète	

{
USHORT usErreur = DEVIO_NOT_SUPPORTED ; // par défaut : non supporté dabs cette version
_DEVIO_PASSPORT sPassport ;
_DEVIO_ID sDevIOId;						// retour : identité complète	
_DEVIO_OBJECT_HANDLE hDevIOHandle;
USHORT	usLevelExtendedName;					// travail en nom long
CHAR	pszEquipmentName [DEVIO_LEN_OBJECT_NAME + 1];
CHAR	pszLevel1Name [DEVIO_LEN_OBJECT_LONG_NAME + 1];
CHAR	pszLevel0Name [DEVIO_LEN_OBJECT_LONG_NAME + 1];
CHAR	pszLongNameId [DEVIO_LEN_OBJECT_LONG_NAME + 1];
DEVIO_OBJECT_NUMBER	ulEquipmentID = DEVIO_UNSIGNIFIANT;
BOOL	bDirectLink = FALSE;

	if(!sDevIOClient.bStop)
	{
		// récupérer tous les adress DB liées à cette données et son
		// identité (Handle, type, num...
		
		hDevIOHandle = DEVIO_NO_HANDLE ;

		// ecarte les types d'entites non inclues dans le dico
		// et traites directement dans la fonction DevIoDBUpdate

		switch (usObjectType)
		{
		case DEVIO_LINK_HISTORICAL:
			// non concerne
			bDirectLink = TRUE;
			break;

		case DEVIO_BLOC:
			ulEquipmentID = ((_PDEVIO_BLOC)psDBStruct)->sHeaderIO.ulEquipmentNumber;

			// dans le cas des bloc, il faut qu'on dispose des informations concernant le bloc (header)
			// tout au long de la creation, en raison de l'allocation differee du bloc en memoire
			psMemTempCreateBlock = MemAlloc (sizeof(_DEVIO_BLOC));

			if (psMemTempCreateBlock)
			{
				memcpy (psMemTempCreateBlock, psDBStruct, sizeof(_DEVIO_BLOC));
			}
			break;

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
			ulEquipmentID = ((_PDEVIO_DATA)psDBStruct)->sHeaderIO.ulEquipmentNumber;
			break;

		case DEVIO_DATA_DAY_TIME:
			ulEquipmentID = ((_PDEVIO_DAY_TIME_DATA)psDBStruct)->sHeaderIO.ulEquipmentNumber;
			break;

		case DEVIO_DATA_HISTORICAL:
			ulEquipmentID = ((_PDEVIO_HISTORICAL_DATA)psDBStruct)->sHeaderIO.ulEquipmentNumber;
			break;

		case DEVIO_DATA_FILE:
			ulEquipmentID = ((_PDEVIO_FILE_DATA)psDBStruct)->sHeaderIO.ulEquipmentNumber;
			break;

		case DEVIO_DATA_LOGICAL:
			ulEquipmentID = ((_PDEVIO_LOGICAL_DATA)psDBStruct)->ulEquipmentNumber;
			break;

		case DEVIO_DATA_PHYSICAL:
			ulEquipmentID = ((_PDEVIO_PHYSICAL_DATA)psDBStruct)->ulEquipmentNumber;
			break;

		case DEVIO_DATA_ALARM:
			ulEquipmentID = ((_PDEVIO_ALARM_DATA)psDBStruct)->sLogical.ulEquipmentNumber;
			break;

		default:
			ulEquipmentID = DEVIO_UNSIGNIFIANT;
			break;
		}

		if (bDirectLink == FALSE)
		{
			// par defaut
			strcpy (pszLongNameId, pszName);

			// faire une recherche par nom long pour les sous entites d'un équipement
			if (ulEquipmentID < sDevIODb[DEVIO_EQUIPMENT].ulNumber)
			{
				//strcpy (pszLevel0Name, pszLongNameId);

				// on recupere le nom court le cas echeant
				usLevelExtendedName = DevIOLongName2ShortName (pszLongNameId,
																pszEquipmentName,
																pszLevel1Name,
																pszLevel0Name);

				// si nom court: passer en nom long sous la forme "equipement.entite"
				// meme si une donnee appartient a un bloc
				memset (pszLongNameId, 0, DEVIO_LEN_OBJECT_LONG_NAME);
				strcpy (pszLongNameId, sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[ulEquipmentID].sHeader.aucName);
				pszLongNameId[strlen(pszLongNameId)] = DEVIO_LONG_NAME_SEPARATION_CHAR;
				strcat (pszLongNameId, pszLevel0Name);

			}
			else
			{
				// entite qui n'appartient pas a un equipement
				strcpy (pszLevel0Name, pszName);
			}


			usErreur = DevIOGetPassport(pszLongNameId, hDevIOHandle, &sPassport);

			if(usErreur == DEVIO_NOT_FOUND)
			{
				usErreur = DevIoDBRegister(pszLevel0Name,usObjectType,&sDevIOId, psDBStruct);
				if(!usErreur)
				{
					// les zones mémoires sont crées ou réutilisées... 
					// on peut initialiser les données
					//
					usErreur = DevIoDBUpdate(pszLevel0Name, 			// nom de l'entité (entrée ou NULL)
											 sDevIOId.hObjectHandle,
											 psDBStruct,				 // données de configuration
											 psDevIOId,
											 DEVIO_START_COLD);	 // retour : identité complète	
					if(psDevIOId)
					{
						// retourner les informations
						*psDevIOId = sDevIOId ;  
					}
				}
			}
			else
			{
				// CT 090807: si entite trouvee, mettre a jour la DB !
				if (usErreur == DEVIO_OK)
				{
					usErreur = DevIoDBUpdate(pszLongNameId, 			// nom de l'entité (entrée ou NULL)
											sPassport.sId.hObjectHandle,
											psDBStruct,				 // données de configuration
											psDevIOId,
											DEVIO_START_HOT);	 // retour : identité complète	
				}

				// lentité existe déja
				// CT 090807: SNCF ??
				//usErreur = DEVIO_ALREADY ;

				if(psDevIOId)
				{
					// retourner les informations
					*psDevIOId = sPassport.sId ;  
				}
			}

			// suppression memoire temporaire du bloc
			if (usObjectType == DEVIO_BLOC)
			{
				MemFree (psMemTempCreateBlock);
			}
		}
		else
		{
			// s'agissant des liens, on passe directement a la mise a jour
			usErreur = DevIoDBUpdate(pszName, 			// nom de l'entité (entrée ou NULL)
									DEVIO_NO_HANDLE,
									psDBStruct,				 // données de configuration
									psDevIOId,
									DEVIO_START_COLD);	 // retour : identité complète	
		}

		DevIOSetVolumesServerOPC(usObjectType);
	}

return(usErreur);
}

DEVIO_API USHORT DevIoDBGetGeneralInfos(_PDEVIO_DB_INFOS psDevIOInfos)
{
USHORT usErreur = DEVIO_OK;
_PDEVIO_DATA psData; // pointeur sur les structures mémoires d'E/S array et string
DEVIO_OBJECT_NUMBER usCmp;
_PDEVIO_CHRONOMETERS_DATA psChronometer; // pointeur sur les structures mémoires  chronos
_PDEVIO_COUNTERS_DATA psCounters; // pointeur sur les structures mémoires compteurs

	psDevIOInfos->usMaxSizeArray = sizeof(DOUBLE);

	for(usCmp = 0 ; usCmp < sDevIODb[DEVIO_DATA_ARRAY].ulNumber ; usCmp++)
	{
		psData = &(sDevIODb[DEVIO_DATA_ARRAY].sMem.psData[usCmp]);

		psDevIOInfos->usMaxSizeArray = (USHORT)max(psDevIOInfos->usMaxSizeArray,
									  (INT)psData->sPhysicalValue.sBuffer.usLengthMax);
	}

	for(usCmp = 0 ; usCmp < sDevIODb[DEVIO_DATA_STRING].ulNumber ; usCmp++)
	{
		psData = &(sDevIODb[DEVIO_DATA_STRING].sMem.psData[usCmp]);

		psDevIOInfos->usMaxSizeArray = (USHORT)max(psDevIOInfos->usMaxSizeArray,
									  (INT)psData->sPhysicalValue.sBuffer.usLengthMax);
	}

	for(usCmp = 0 ; usCmp < sDevIODb[DEVIO_DATA_COUNTER].ulNumber ; usCmp++)
	{
		psCounters = &(sDevIODb[DEVIO_DATA_COUNTER].sMem.psCounter[usCmp]);

		psDevIOInfos->usMaxSizeArray = (USHORT)max(psDevIOInfos->usMaxSizeArray,
									  (INT)psCounters->sValue.sBuffer.usLengthMax);
	}

	for(usCmp = 0 ; usCmp < sDevIODb[DEVIO_DATA_CHRONOMETER].ulNumber ; usCmp++)
	{
		psChronometer = &(sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[usCmp]);

		psDevIOInfos->usMaxSizeArray = (USHORT)max(psDevIOInfos->usMaxSizeArray,
									  (INT)psChronometer->sValue.sBuffer.usLengthMax);
	}


return(usErreur);
}

DEVIO_API USHORT DevIoDBGetParentLink(enum e_DEVIO_Objects usObjectTypeLookFor, // type d'entité recherché
								_DEVIO_OBJECT_HANDLE hChildObjectHandle,
								_PDEVIO_OBJECT_HANDLE phParentObjectHandle)
{
USHORT usErreur = DEVIO_NOT_FOUND;
_DEVIO_PASSPORT sPassportObjectChild;

	// qui est cet enfant
	usErreur = DevIOGetPassport(NULL,hChildObjectHandle,&sPassportObjectChild);

	//if(strcmp(psPassport->sId.aucName,aucName) == 0 )
	if(!usErreur)
	{
		switch(usObjectTypeLookFor)
		{
			case DEVIO_SERVER:			// server it self
				break;
			case DEVIO_CHANNEL_INTERFACE:	// software who drive the channal
				if(sPassportObjectChild.psChannelInterface)
				{
					*phParentObjectHandle = sPassportObjectChild.psChannelInterface->sHeader.hHandle ;
					usErreur = DEVIO_OK ;
				}

				break;
			case DEVIO_BOARD:			// board for loading chanals and equipments interfaces 
				if(sPassportObjectChild.psBoard)
				{
					*phParentObjectHandle = sPassportObjectChild.psBoard->sHeader.hHandle ;
					usErreur = DEVIO_OK ;
				}
				break;
			case DEVIO_CHANNEL:			// hardware : canal (COMx...)
				if(sPassportObjectChild.psChannel)
				{
					*phParentObjectHandle = sPassportObjectChild.psChannel->sHeader.hHandle ;
					usErreur = DEVIO_OK ;
				}
				break;
			case DEVIO_EQUIPMENT_INTERFACE:	// sofware who drive echanges 
				if(sPassportObjectChild.psEquipmentInterface)
				{
					*phParentObjectHandle = sPassportObjectChild.psEquipmentInterface->sHeader.hHandle ;
					usErreur = DEVIO_OK ;
				}
				break;
			case DEVIO_EQUIPMENT:		// hardware : PLC, I/O boad...
				if(sPassportObjectChild.psEquipment)
				{
					*phParentObjectHandle = sPassportObjectChild.psEquipment->sHeader.hHandle ;
					usErreur = DEVIO_OK ;
				}
				break;
			case DEVIO_BLOC:				// blocs of I/O or file associate bloc
				if(sPassportObjectChild.psBloc)
				{
					*phParentObjectHandle = sPassportObjectChild.psBloc->sHeader.hHandle ;
					usErreur = DEVIO_OK ;
				}
				break;
			default:
				usErreur = DEVIO_NOT_FOUND ;
				break;
		}
	}

return(usErreur);
}

USHORT DevIoDBTryLock( PSZ pszUser, LONG lTimeOut )
{
USHORT usErreur;

	// Bloquer les accès  à la DB car elle va être réallouée et là.. aie aie aie, les pointeurs
	// changent, les fonctions plantent... bref la vie quotidienne !!
	// DevIOLogMsg("DevIoDBTryLock","lock for %s...",pszUser);

	usErreur = DosSemRequest( hDevIOAccesDB, lTimeOut );
	// DevIOLogMsg("DevIoDBTryLock","lock ok for %s",pszUser);

return(usErreur);
}

USHORT DevIoDBLock(PSZ pszUser)
{
USHORT usErreur;
LONG lTimeOut = 5000;

	// Bloquer les accès  à la DB car elle va être réallouée et là.. aie aie aie, les pointeurs
	// changent, les fonctions plantent... bref la vie quotidienne !!

	usErreur = DevIoDBTryLock( pszUser, lTimeOut );
	if( usErreur == ERROR_SEM_TIMEOUT )
	{
		DevIOLogMsg( "DevIoDBLock", "DevIoDBTryLock from <%s> timed out %ld ms (locker: <%s:%lu>) - Infinite wait now...", pszUser, lTimeOut, achUserDBLock, dwThreadDBLock );
		achUserDBLock[0] = '\0';
		dwThreadDBLock = 0;
		usErreur = DosSemRequest( hDevIOAccesDB, SEM_INDEFINITE_WAIT );
		if (!usErreur)
		{
			strncpy(achUserDBLock, pszUser, LEN_USERDBLOCK);
			dwThreadDBLock = GetCurrentThreadId();
		}
	}
	else
	{
		strncpy(achUserDBLock, pszUser, LEN_USERDBLOCK);
		dwThreadDBLock = GetCurrentThreadId();
	}

return(usErreur);
}

USHORT DevIoDBUnLock(PSZ pszUser)
{
USHORT usErreur;

	// Bon la DB "débloque".. heu est relachée... on vient certainement de faire une auto conf..

	if( achUserDBLock[0] == '\0' )
		DevIOLogMsg( "DevIoDBUnLock", "DB unlock for %s", pszUser);

	usErreur = DosSemClear(hDevIOAccesDB);


return(usErreur);
}

USHORT DevIoDBTryLockEvent(LONG lTimeOut)
{
USHORT usErreur;

	// Bloquer les accès  à la DB car elle va être réallouée et là.. aie aie aie, les pointeurs
	// changent, les fonctions plantent... bref la vie quotidienne !!
	// DevIOLogMsg("DevIoDBTryLockEvent","try lock event...");
	usErreur = DosSemRequest(hDevIOAccesDBEvent, lTimeOut);
	// DevIOLogMsg("DevIoDBTryLockEvent","lock event ok");

return(usErreur);
}

USHORT DevIoDBLockEvent(VOID)
{
USHORT usErreur;

	// Bloquer les accès  à la DB car elle va être réallouée et là.. aie aie aie, les pointeurs
	// changent, les fonctions plantent... bref la vie quotidienne !!
	// DevIOLogMsg("DevIoDBLockEvent","lock event...");
	usErreur = DosSemRequest(hDevIOAccesDBEvent,SEM_INDEFINITE_WAIT);
	// DevIOLogMsg("DevIoDBLockEvent","lock event ok");

return(usErreur);
}

USHORT DevIoDBUnLockEvent(VOID)
{
USHORT usErreur;

	// Bon la DB "débloque".. heu est relachée... on vient certainement de faire une auto conf..
	// DevIOLogMsg("DevIoDBUnLockEvent","unlock event");
	usErreur = DosSemClear(hDevIOAccesDBEvent);

return(usErreur);
}


DEVIO_API USHORT DevioDBSetServerVersionOPC (PUSHORT pusVersion)
{
USHORT	usError = DEVIO_OK;
_DEVIO_VALUE sValue;
_DEVIO_TIME sTime;
_DEVIO_PASSPORT sPassport;

	// quand la version vaut 0, c'est qu'elle vient de boucler
	// repositionnement directement a 2
	// a l'init, elle vaut 1 lorque la base est chargee
	// puis 2 si une extension de base a ete chargee
	// donc la valeur 1 ne peut plus etre reprise !
	if(*pusVersion == DBSTATUS_START) // version 0 non utilisée
		*pusVersion = DBSTATUS_EXTENDED_OK ;
	
	// positionnement pour les appels exterieurs
	sDevIOInitialisation.usDBVersion = *pusVersion;

	memset (&sPassport, 0, sizeof(sPassport));
	sPassport.sId.hObjectHandle = DEVIO_OPC_VERSION_DB;

	sValue.us = *pusVersion;
	
	DevIOGetTime(&sTime);

	usError = DevIOSetDataServerOPC(DEVIO_VERSION_DB,
									&sPassport,
									DEVIO_DATA_USHORT,
									sValue,
									DEVIO_OK,
									sTime, HISTO_RECORD_TYPE_MEASURE_STATE_ALARM, FALSE);


return (usError);
}


DEVIO_API USHORT DevIoDBRequest( PSZ pszCall )
{
USHORT usErreur;
BOOL lock_first = FALSE;
	
	do {
		if (lock_first)
		{
			if ( usErreur = DevIoDBLock( pszCall ) )
			{
				DevIOLogMsg( "DevIoDBRequest", "DevIoDBLock( %s ) error : %u", pszCall, usErreur );
				return usErreur;
			}

			if ( ( usErreur = DevIoDBTryLockEvent(0) ) == ERROR_SEM_TIMEOUT )
			{
				DevIOLogMsg( "DevIoDBRequest", "DevIoDBTryLockEvent failed : DevIoDBUnLock and retry" );
				DevIoDBUnLock( pszCall );
				lock_first = !lock_first;
			}
			else if ( !usErreur )
			{
				break;
			}
			else
			{
				DevIOLogMsg( "DevIoDBRequest", "DevIoDBTryLockEvent error : %u", usErreur );
				DevIoDBUnLock( pszCall );
				return usErreur;
			}
		}
		else
		{
			if ( ( usErreur = DevIoDBTryLockEvent(5000) ) == ERROR_SEM_TIMEOUT )
			{
				DevIOLogMsg( "DevIoDBRequest", "DevIoDBTryLockEvent timed out 5000 ms - Infinite DevIoDBLockEvent now..." );
				usErreur = DevIoDBLockEvent();
			}
			if (usErreur)
			{
				DevIOLogMsg( "DevIoDBRequest", "DevIoDB(Try)LockEvent error : %u", usErreur );
				return usErreur;
			}

			if ( ( usErreur = DevIoDBTryLock( pszCall, 0 )) == ERROR_SEM_TIMEOUT )
			{
				DevIOLogMsg( "DevIoDBRequest", "DevIoDBTryLock failed : DevIoDBUnLockEvent and retry" );
				DevIoDBUnLockEvent();
				lock_first = !lock_first;
			}
			else if ( !usErreur )
			{
				break;
			}
			else
			{
				DevIOLogMsg( "DevIoDBRequest", "DevIoDBTryLock( %s ) error : %u", pszCall, usErreur );
				DevIoDBUnLockEvent();
				return usErreur;
			}
		}
	} while (TRUE);


	// ED 10/11/2007
	// On considère à ce stade que la base va être modifiée => on modifie la référence de version des tables mémoires
	// qui est valide depuis le lancement du serveur .les Passports d'entités sont créés dans le contexte d'une version
	// donnée, car les pointeurs des passports pointent sur des tables qui vont pouvoir être réalouées durant 
	// l'auto découverte.
	sDevIOInitialisation.usDBVersion += 1 ;

	DevIOLogMsg("DevIoDBRequest","version %u",sDevIOInitialisation.usDBVersion);

	// indique qu'1 autoconf est en cours. De ce fait les m a j unitaires de la conf
	// ne sont pas prises en compte (redondance). elles ne le seront qu'a la fin
	sDevIOInitialisation.bAutoConfiguration = TRUE;

	// activite de DevIO
	sDevIOInitialisation.usDBVersionActiveLife++;

	// ecriture de la variable OPC
	usErreur = DevioDBSetServerVersionOPC (&sDevIOInitialisation.usDBVersion);

return(usErreur);
}


VOID WriteVersionACBin()
{
CHAR achFile[MAX_PATH + 1];
FILE *hFile;
time_t lTime;
CHAR achText[MAX_PATH + 1];

	sprintf(achFile, "%s\\%s", sDevIOInitialisation.pszDataBase, "VersionACBin.txt");
	hFile = fopen(achFile, "w+t");
	if (hFile)
	{
		time(&lTime);
		sprintf(achText, "%lld", lTime);
		fwrite(&achText, strlen(achText), 1, hFile);
		fclose(hFile);
		DevIOLogMsg("WriteVersionACBin", "Writing binary version %ld", lTime);
	}
	else
	{
		DevIOLogMsg("WriteVersionACBin" ,"ERROR writing binary version");
	}

}


DEVIO_API USHORT DevIoDBRelease( PSZ pszCall ,USHORT usDllError)
{
USHORT usErreur;
DEVIO_OBJECT_NUMBER usCmp;

	DevIOLogMsg("DevIoDBRelease","release start");

	// ED le 15/12/2007 on vient de modifier la base de données mémoire... les quelques pointeurs mémorisés en tant que lien inter tables sont devenus 
	// faux => on les recale

	DevIOInitPointerDataBloc( DEVIO_UNSIGNIFIANT );

	// pour chaque canal, le passport des équipements connectés est mémorisés dans un tableau. On en profite pour les recaler
	// car ils vont être manipulés lors des connexions déconnections à venir
	for(usCmp = 0 ; usCmp < sDevIODb[DEVIO_CHANNEL].ulNumber ; usCmp++)
	{
		if(psDevIoChannelCnx[usCmp].usNumberOfEquipementsConnected)
		{
			DevIOGetPassport(DEVIO_NO_NAME,psDevIoChannelCnx[usCmp].sPassportEquipmentFirstCnx.sId.hObjectHandle,
											&(psDevIoChannelCnx[usCmp].sPassportEquipmentFirstCnx));
		}
	}
	if(usDllError == DEVIO_OK) //la DLL n'a rien changé à la BASE de donnée (pour l'instant seulement UPDATE et DELETE) 
	{
		// avant de transmettrer éventuellement la nouvelle configuration, horodatage de la version binaire
		WriteVersionACBin();

		// transmission de la nouvelle conf au secours
		DevioRedundancyAutoConfiguration ();
	}
	// fin  de l'autoconfiguration
	sDevIOInitialisation.bAutoConfiguration = FALSE;

	// activite de DevIO
	sDevIOInitialisation.usDBVersionActiveLife++;

	DevIOLogMsg("DevIoDBRelease","DevIoDBUnLockEvent");
	usErreur = DevIoDBUnLockEvent();	// bloquer les accès base des applications ou modules internes vus comme tels..

	if(!usErreur)
	{
		usErreur = DevIoDBUnLock( pszCall );	// bloquer le thread EVENT
	}

	DevIOLogMsg("DevIoDBRelease","release end");


return(usErreur);
}

