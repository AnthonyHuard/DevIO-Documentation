/******************************************************************************/
//
// NOM DU FICHIER: Unsollicited.c
//								
//   COMMENTAIRES:				
//
//   Fichier des fonctions d'identificatin des données non sollicitées : elles
//  sont connues par adresses et il faut retrouver les PASSPORTS...
//	
//
//   COMPILATION :	
//					
//   LIBRAIRIE   :	
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette -    E.DECKE			03/02/2002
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

extern _PDEVIO_CHANNEL_CNX psDevIoChannelCnx;

USHORT	DevIOServerUnsollicitedWrite(UCHAR aucName[],PDEVIO_SRV_WRITE psReqUnsollicitedWrite)
{
USHORT usErreur = DEVIO_NOT_FOUND ;
DEVIO_OBJECT_NUMBER usCmpDataDB;
USHORT usTypeObject;
_PDEVIO_OBJECT_GLOBAL_HEADER_IO   psHeaderGlobalIo;
_PDEVIO_BLOC psBloc;
DEVIO_OBJECT_NUMBER usNumEquipement;
_PDEVIO_DATA psData; // pointeur sur les structures mémoires d'E/S
_DEVIO_PASSPORT	sPassport;
CHAR   szEquipmentInterfaceName[LENMNEMO+1];

	// demande-t-on un bloc ou une donnée unitaire ?

	// c'est une donnée unitaire dont le type est reneigné dans l'objet[0]
	if(_stricmp(psReqUnsollicitedWrite->aucBlocAddress,"") !=0  )
	{
		// une adresse Bloc..
		usTypeObject = DEVIO_BLOC ;
	}
	else
	{
		// c'est une donnée unitaire dont le type est reneigné dans l'objet[]
		usTypeObject = psReqUnsollicitedWrite->sObject[0] .usType ;
	}

	//	On connait l'adresse équipement et l'adresse de la donnée dans l'équipement,
	// et le type de donnée...
	switch(usTypeObject)
	{
	case DEVIO_DATA_BOOL :		// données unitaire
	case DEVIO_DATA_BYTE :		//	...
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
	case DEVIO_DATA_ARRAY :		// tableaux
	case DEVIO_DATA_STRING :		// chaine
	case DEVIO_DATA_STRUCTURE : // structure
		// pour chaque entité dans le type
		for(usCmpDataDB = 0; usCmpDataDB < sDevIODb[usTypeObject].ulNumber; usCmpDataDB++)
		{
			psData = &(sDevIODb[usTypeObject].sMem.psData[usCmpDataDB]);

			usNumEquipement = psData->sHeaderIO.ulEquipmentNumber;

			if(_stricmp(
				sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usNumEquipement].aucAddress,
				psReqUnsollicitedWrite->aucEquipmentAddress) == 0 )
			{
				// la donnée de la DB est dans l'équipement qui émet ces données...
				if(_stricmp(psData->sHeaderIO.aucAddress,
					psReqUnsollicitedWrite->sObject[0].aucAddress ) == 0 )
				{
					// c'est la même adresse..
					if (	( !sDevIOInitialisation.bSimulation &&
								( psData->sHeaderIO.usIOType == DEVIO_INPUT_OUTPUT || psData->sHeaderIO.usIOType == psReqUnsollicitedWrite->sObject[0].usTypeIO )
							) ||
							( sDevIOInitialisation.bSimulation &&
								(
									( psData->sHeaderIO.usIOType == DEVIO_INPUT && psReqUnsollicitedWrite->sObject[0].usTypeIO == DEVIO_OUTPUT ) || 
									( psData->sHeaderIO.usIOType == DEVIO_OUTPUT && psReqUnsollicitedWrite->sObject[0].usTypeIO == DEVIO_INPUT ) ||
									( psData->sHeaderIO.usIOType == DEVIO_INPUT_OUTPUT && psReqUnsollicitedWrite->sObject[0].usTypeIO == DEVIO_INPUT_OUTPUT )
								)
						) )
					{
						// C'est le même type
						// Il faut que ce soit la bonne interface équipement
						usErreur = DevIOGetPassport("",psData->sHeader.hHandle, &sPassport) ;

						// F.D 22/03/2006 : ATTENTION, il faut tenir compte de la concaténation
						// du nom du serveur au nom de l'IE (nom de la boite au lettre de l'IE)
						sprintf(szEquipmentInterfaceName,"%s%s",
								  pszDevIONameServeur,sPassport.psEquipmentInterface->sHeader.aucName);
						if (   !usErreur 
							&& (_stricmp(szEquipmentInterfaceName, aucName)==0) )
						{
		
							// c'est notre donnée : on l'émet vers l'interface...
							usErreur = DevIOWrite2("",
											psData->sHeader.hHandle,
											DEVIO_IE_REQUEST,NULL,NULL,NULL,NULL,NULL);
							
							// Comme on a trouvé, on sort de la boucle
							break;
						}
					}
				}
			}
		}
		break ;

	case DEVIO_BLOC :			// bloc de données
		{
			USHORT i;
			for( i = 0; i < sDevIODb[DEVIO_BLOC].ulNumber; i++ )
			{
				psBloc = &sDevIODb[DEVIO_BLOC].sMem.psBloc[i];

			if (psBloc->sHeaderIO.ulEquipmentNumber != DEVIO_UNSIGNIFIANT)
			{
				psHeaderGlobalIo = (_PDEVIO_OBJECT_GLOBAL_HEADER_IO)psBloc;

				usNumEquipement = psHeaderGlobalIo->sHeaderIO.ulEquipmentNumber;

				if(_stricmp(
					sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usNumEquipement].aucAddress,
					psReqUnsollicitedWrite->aucEquipmentAddress) == 0 )
				{
					// le bloc de la DB est dans l'équipement qui émet ces données...
					if(_stricmp(psHeaderGlobalIo->sHeaderIO.aucAddress,
													psReqUnsollicitedWrite->aucBlocAddress) == 0 )
					{
						// c'est la même adresse bloc..
						if(((!sDevIOInitialisation.bSimulation) && (psHeaderGlobalIo->sHeaderIO.usIOType == psReqUnsollicitedWrite->usBlocTypeIO) )
							||
							( (sDevIOInitialisation.bSimulation) && (
							( (psHeaderGlobalIo->sHeaderIO.usIOType == DEVIO_INPUT ) && (psReqUnsollicitedWrite->usBlocTypeIO == DEVIO_OUTPUT)) || 
							( (psHeaderGlobalIo->sHeaderIO.usIOType == DEVIO_OUTPUT ) && (psReqUnsollicitedWrite->usBlocTypeIO == DEVIO_INPUT)) ||
							(  (psHeaderGlobalIo->sHeaderIO.usIOType == DEVIO_INPUT_OUTPUT ) && (psReqUnsollicitedWrite->usBlocTypeIO == DEVIO_INPUT_OUTPUT))
							)))
						{
							// c'est le meme type d'I/O

							// F.D 03/02/2003
							// Il faut que ce soit la bonne interface équipement
							usErreur = DevIOGetPassport("",psHeaderGlobalIo->sHeader.hHandle, &sPassport) ;
							// F.D 22/03/2006 : ATTENTION, il faut tenir compte de la concaténation
							// du nom du serveur au nom de l'IE (nom de la boite au lettre de l'IE)
							sprintf(szEquipmentInterfaceName,"%s%s",
									  pszDevIONameServeur,sPassport.psEquipmentInterface->sHeader.aucName);
							if (   !usErreur 
								&& (_stricmp(szEquipmentInterfaceName, aucName)==0) )

							{
								// c'est notre bloc : on l'émet vers l'interface...
								usErreur = DevIOWrite2("",
												psHeaderGlobalIo->sHeader.hHandle,
												DEVIO_IE_REQUEST,NULL,NULL,NULL,NULL,NULL);

								// on sort du for car on a trouvé le bloc !!!	
							break ;
							}
							else
							{
								usErreur = DEVIO_NOT_FOUND;
							}

						}
					}
				}
			}
		}
		}
		break;

	default :
		break ;
	}

return(usErreur);
}

struct UnsolDataIdentifyIndex_UserData {
	PSZ pszSimpleName;
	PDEVIO_SRV_READ psReqRead;
};

BOOL UnsolDataIdentifyIndex_NoData_ScanCallback(DEVIO_OBJECT_NUMBER usEqNumber, _DEVIO_OBJECT_HANDLE hHandle, PVOID userdata)
{
struct UnsolDataIdentifyIndex_UserData* pUserData = (struct UnsolDataIdentifyIndex_UserData*)userdata;
_PDEVIO_EQUIPMENT_INTERFACE psEi;
_PDEVIO_EQUIPMENT psEq = &(sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usEqNumber]);

	if (psEq->ulEquipmentInterfaceNumber >= sDevIODb[DEVIO_EQUIPMENT_INTERFACE].ulNumber)
		return FALSE;

	psEi = &(sDevIODb[DEVIO_EQUIPMENT_INTERFACE].sMem.psEquipmentInterface[psEq->ulEquipmentInterfaceNumber]);

	if (stricmp(psEi->sHeader.aucName, pUserData->pszSimpleName) == 0)
	{
		DevIOGetPassport( "", hHandle, &pUserData->psReqRead->sHeader.sPassport );
		return TRUE;
	}

	return FALSE;
}

USHORT	DevIOServerEventUnsolDataIdentifyIndex_NoData(UCHAR aucName[],
												 PDEVIO_SRV_READ psReqRead)
{
USHORT usErreur;
struct UnsolDataIdentifyIndex_UserData userdata;
unsigned int devioServerNameLen = strlen(pszDevIONameServeur);

	userdata.psReqRead = psReqRead;
	userdata.pszSimpleName = &aucName[devioServerNameLen];
	usErreur = DevIOIndexScanEquipmentsByAddress(psReqRead->aucEquipmentAddress, &UnsolDataIdentifyIndex_NoData_ScanCallback, &userdata);

	return usErreur;
}

BOOL UnsolDataIdentifyIndex_NoBloc_ScanCallback(USHORT usEqNumber, _DEVIO_OBJECT_HANDLE hHandle, PVOID userdata)
{
struct UnsolDataIdentifyIndex_UserData* pUserData = (struct UnsolDataIdentifyIndex_UserData*)userdata;
_PDEVIO_EQUIPMENT_INTERFACE psEi;
_PDEVIO_EQUIPMENT psEq = &(sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usEqNumber]);

	if (psEq->ulEquipmentInterfaceNumber >= sDevIODb[DEVIO_EQUIPMENT_INTERFACE].ulNumber)
		return FALSE;

	psEi = &(sDevIODb[DEVIO_EQUIPMENT_INTERFACE].sMem.psEquipmentInterface[psEq->ulEquipmentInterfaceNumber]);


	return FALSE;
}

USHORT	DevIOServerEventUnsolDataIdentifyIndex_NoBloc(UCHAR aucName[],
												 PDEVIO_SRV_READ psReqRead)
{
USHORT usErreur;
DEVIO_OBJECT_NUMBER usCmp, usEquipmentNumber;
unsigned int devioServerNameLen = strlen(pszDevIONameServeur);
_PDEVIO_EQUIPMENT psEquipment;
_PDEVIO_DATA psData;
BOOL bPassportSet = FALSE;

	usErreur = DevIOIndexFindEquipmentByAddress(psReqRead->aucEquipmentAddress, &usEquipmentNumber);
	if (usErreur == DEVIO_NOT_FOUND)
		return usErreur;

	psEquipment = &(sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usEquipmentNumber]);

	for (usCmp = 0; usCmp < psReqRead->usNumberOfData; ++usCmp)
	{
		USHORT usObjectType, usTypeObject = psReqRead->sObject[usCmp].usType;
		DEVIO_OBJECT_NUMBER usObjectNumber;
		BOOL bPassportOk = FALSE;

		//	On connait l'adresse équipement et l'adresse de la donnée dans l'équipement,
		// et le type de donnée...
		switch(usTypeObject)
		{
		case DEVIO_OBJECTS_LOGICAL:
		case DEVIO_OBJECTS_ARRAY:
		case DEVIO_OBJECTS_INTEGER:
		case DEVIO_OBJECTS_REAL:
			usTypeObject = DEVIO_UNSIGNIFIANT_S;
			// pas de break;

		case DEVIO_DATA_BOOL :		// données unitaire
		case DEVIO_DATA_BYTE :		//	...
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
		case DEVIO_DATA_ARRAY :		// tableaux
		case DEVIO_DATA_STRING :		// chaine
		case DEVIO_DATA_STRUCTURE : // structure
			if (psReqRead->sObject[usCmp].hHandle == DEVIO_NO_HANDLE)
			{
				usErreur = DevIOIndexFindDataByAddress(usEquipmentNumber, psReqRead->sObject[usCmp].aucAddress, &usObjectType, &usObjectNumber);
				if (usErreur == DEVIO_NOT_FOUND || (usTypeObject != DEVIO_UNSIGNIFIANT && usTypeObject != usObjectType))
					continue;
				usErreur = DEVIO_OK;
				psData = &(sDevIODb[usObjectType].sMem.psData[usObjectNumber]);
				if ( psData->sHeaderIO.usIOType != DEVIO_INPUT_OUTPUT && psData->sHeaderIO.usIOType != psReqRead->sObject[usCmp].usTypeIO )
					continue;

				psReqRead->sObject[usCmp].hHandle = psData->sHeader.hHandle;
			}
			if (bPassportSet == FALSE)
			{
				usErreur = DevIOGetPassport(DEVIO_NO_NAME, psReqRead->sObject[usCmp].hHandle, &psReqRead->sHeader.sPassport) ;
				bPassportSet = TRUE;
				bPassportOk = TRUE;
			}
			if (usTypeObject == DEVIO_UNSIGNIFIANT)
			{
				_DEVIO_ID sDevIOId;
				_PDEVIO_ID psDevIOId = &sDevIOId;
				if (bPassportOk)
					psDevIOId = &psReqRead->sHeader.sPassport.sId;
				else
					DevIOGetIdentity(DEVIO_NO_NAME, psReqRead->sObject[usCmp].hHandle, &sDevIOId);

				if (DevIODataTypeConvert( psDevIOId, psReqRead->sObject[usCmp].usType, &psReqRead->sObject[usCmp].sValue ) != DEVIO_OK)
					psReqRead->sObject[usCmp].usState = DEVIO_NO_BD_REFRESH;
			}
			break;
		}
	}

	return usErreur;
}

BOOL DevIOServerEventUnsolDataIdentifyIndex_ScanData(USHORT usObjectType, DEVIO_OBJECT_NUMBER usObjectNumber, DEVIO_OBJECT_NUMBER usBlocNumber, DEVIO_OBJECT_NUMBER usEquipmentNumber, _DEVIO_OBJECT_HANDLE hHandle, PVOID userdata)
{
PDEVIO_SRV_READ psReqRead = (PDEVIO_SRV_READ)userdata;
_PDEVIO_DATA psData = &(sDevIODb[usObjectType].sMem.psData[usObjectNumber]);
USHORT usCmp;

	for (usCmp = 0; usCmp < psReqRead->usNumberOfData; ++usCmp)
	{
		if (psReqRead->sObject[usCmp].hHandle != psData->sHeader.hHandle &&
			stricmp(psReqRead->sObject[usCmp].aucAddress, psData->sHeaderIO.aucAddress) == 0)
		{
			psReqRead->sObject[usCmp].hHandle = psData->sHeader.hHandle;
			break;
		}
	}
	return FALSE;
}

USHORT	DevIOServerEventUnsolDataIdentifyIndex(UCHAR aucName[],
												 PDEVIO_SRV_READ psReqRead)
{
USHORT usErreur;
DEVIO_OBJECT_NUMBER usEquipmentNumber, usBlocNumber;
_PDEVIO_BLOC psBloc;

	usErreur = DevIOIndexFindEquipmentByAddress(psReqRead->aucEquipmentAddress, &usEquipmentNumber);
	if (usErreur == DEVIO_NOT_FOUND)
		return usErreur;

	if (psReqRead->hBlocHandle == 0 || psReqRead->hBlocHandle == DEVIO_NO_HANDLE)
	{
		usErreur = DevIOIndexFindBlocByAddress(usEquipmentNumber, psReqRead->aucBlocAddress, &usBlocNumber);
		if (usErreur == DEVIO_NOT_FOUND)
			return usErreur;
	}
	else
	{
		usBlocNumber = psDevIODico[psReqRead->hBlocHandle].ulObjectNumber;
	}

	psBloc = &sDevIODb[DEVIO_BLOC].sMem.psBloc[usBlocNumber];
	if (psBloc->sHeaderIO.usIOType == DEVIO_INPUT_OUTPUT || psBloc->sHeaderIO.usIOType == psReqRead->usBlocTypeIO)
	{
		DevIOGetPassport(DEVIO_NO_NAME, psBloc->sHeader.hHandle, &psReqRead->sHeader.sPassport);

		DevIOIndexScanDataInBloc(usEquipmentNumber, usBlocNumber, DEVIO_UNSIGNIFIANT_S, &DevIOServerEventUnsolDataIdentifyIndex_ScanData, psReqRead);
	}

	return DEVIO_OK;
}

/*********************************************************************/
//
//   FONCTION: DevIOServerEventUnsollicitedDataIdentify	
//
//   COMMENTAIRES: 
//
//   PARAMETRES:
//
//   CODE DE RETOUR:
//
//*********************************************************************/
USHORT	DevIOServerEventUnsollicitedDataIdentify(UCHAR aucName[],
												 PDEVIO_SRV_READ psReqRead)
{
USHORT usErreur = DEVIO_NOT_FOUND ;
USHORT usCmpDataReceive;
DEVIO_OBJECT_NUMBER ulNumEquipement;
_PDEVIO_DATA psData; // pointeur sur les structures mémoires d'E/S
_DEVIO_PASSPORT	sPassport;
CHAR   szEquipmentInterfaceName[LENMNEMO+1];
BOOL bFound = FALSE, bFoundEq;

	// Dans tous les cas de figure, une requête non sollicitée n'est pas
	// de type SYNCHRONE (car sinon on cherche un sémaphore par la suite et on tombe
	// en erreur
	psReqRead->sHeader.usAcces = DEVIO_ASYNCHRONE ;

	// y-a-t-il des données : si 0 : on met à jour uniquement les statuts eq, canal, interface..
	if(psReqRead->usNumberOfData == 0)
	{
		DEVIO_OBJECT_NUMBER usCmpEqDB;

		if (sDevIOInitialisation.bUseIndexes)
			return DevIOServerEventUnsolDataIdentifyIndex_NoData( aucName, psReqRead );

		// pas de données. Il faut uniquement traiter les status de communication
		for(usCmpEqDB = 0; usCmpEqDB < sDevIODb[DEVIO_EQUIPMENT].ulNumber; usCmpEqDB++)
		{
			_PDEVIO_EQUIPMENT psEq = &sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usCmpEqDB];
			bFoundEq = FALSE;
			if (psReqRead->hEquipmentHandle != DEVIO_NO_HANDLE && psReqRead->hEquipmentHandle != 0 /* au cas où */)
				bFoundEq = psReqRead->hEquipmentHandle == psEq->sHeader.hHandle;
			else
				bFoundEq = stricmp(psEq->aucAddress, psReqRead->aucEquipmentAddress) == 0;

			if (bFoundEq != FALSE)
			{
				// Il faut que ce soit la bonne interface équipement
				usErreur = DevIOGetPassport(DEVIO_NO_NAME, psEq->sHeader.hHandle, &sPassport);

				sprintf(szEquipmentInterfaceName, "%s%s",
					pszDevIONameServeur, sPassport.psEquipmentInterface->sHeader.aucName);
				if (!usErreur && stricmp(szEquipmentInterfaceName, aucName) == 0)
				{
					// ok l'équipement est identifié
					// On renseigne le passport de l'équipement.
					memcpy(&psReqRead->sHeader.sPassport, &sPassport, sizeof(sPassport));
				}
				else
				{
					usErreur = DEVIO_NOT_FOUND;
				}
			}
		}

		return usErreur;
	}

	// Init de tous les handles
	for(usCmpDataReceive = 0; usCmpDataReceive < psReqRead->usNumberOfData; usCmpDataReceive++)
	{
		if (psReqRead->sObject[usCmpDataReceive].hHandle == 0)
			psReqRead->sObject[usCmpDataReceive].hHandle = DEVIO_NO_HANDLE;
	}

	if(psReqRead->aucBlocAddress[0] == '\0')
	{
		USHORT usTypeObject, usCmp;
		BOOL bPassportSet = FALSE;

		if (sDevIOInitialisation.bUseIndexes)
			return DevIOServerEventUnsolDataIdentifyIndex_NoBloc( aucName, psReqRead );

		for (usCmp = 0; usCmp < psReqRead->usNumberOfData; ++usCmp)
		{
			usTypeObject = psReqRead->sObject[usCmp].usType ;

			//	On connait l'adresse équipement et l'adresse de la donnée dans l'équipement,
			// et le type de donnée...
			switch(usTypeObject)
			{
			case DEVIO_DATA_BOOL :		// données unitaire
			case DEVIO_DATA_BYTE :		//	...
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
			case DEVIO_DATA_ARRAY :		// tableaux
			case DEVIO_DATA_STRING :		// chaine
			case DEVIO_DATA_STRUCTURE : // structure

				if (psReqRead->sObject[usCmp].hHandle == DEVIO_NO_HANDLE)
				{
					DEVIO_OBJECT_NUMBER usCmpDataDB;

					// donnée unitaire dans le bloc ou 
					// directement unitaire dans le message si usNumberData = 1 ;
					// pour chaque entité dans le type
					for(usCmpDataDB = 0; usCmpDataDB < sDevIODb[usTypeObject].ulNumber; usCmpDataDB++)
					{
						_PDEVIO_EQUIPMENT psEq;
						psData = &(sDevIODb[usTypeObject].sMem.psData[usCmpDataDB]);

						ulNumEquipement = psData->sHeaderIO.ulEquipmentNumber;

						psEq = &sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[ulNumEquipement];
						bFoundEq = FALSE;
						if (psReqRead->hEquipmentHandle != DEVIO_NO_HANDLE && psReqRead->hEquipmentHandle != 0 /* au cas où */)
							bFoundEq = psReqRead->hEquipmentHandle == psEq->sHeader.hHandle;
						else
							bFoundEq = stricmp(psEq->aucAddress, psReqRead->aucEquipmentAddress) == 0;

						if(bFoundEq != FALSE)
						{
							// la donnée de la DB est dans l'équipement qui émet ces données...
							if (stricmp(psData->sHeaderIO.aucAddress, psReqRead->sObject[usCmp].aucAddress) == 0)
							{
								// c'est la même adresse..
								if (psData->sHeaderIO.usIOType == DEVIO_INPUT_OUTPUT || psData->sHeaderIO.usIOType == psReqRead->sObject[usCmp].usTypeIO)
								{
									// C'est le bon type IO

									// F.D 03/02/2003
									// Il faut que ce soit la bonne interface équipement
									usErreur = DevIOGetPassport("",psData->sHeader.hHandle, &sPassport) ;
									// F.D 22/03/2006 : ATTENTION, il faut tenir compte de la concaténation
									// du nom du serveur au nom de l'IE (nom de la boite au lettre de l'IE)
									sprintf(szEquipmentInterfaceName, "%s%s", pszDevIONameServeur, sPassport.psEquipmentInterface->sHeader.aucName);

									if (   !usErreur
										&& (_stricmp(szEquipmentInterfaceName, aucName)==0) )
									{
										// On renseigne le passport
										memcpy(&psReqRead->sHeader.sPassport, &sPassport, sizeof(sPassport));

										// CF 02/07/07 on renseigne le handle
										psReqRead->sObject[usCmp].hHandle = psData->sHeader.hHandle;

										// Comme on a trouvé, on sort de la boucle
										break;
									}
								}
							}
						}
					}
				}
				else if (bPassportSet == FALSE)
				{
					usErreur = DevIOGetPassport("",psReqRead->sObject[usCmp].hHandle, &sPassport);
					if (usErreur == DEVIO_OK)
					{
						if (_stricmp(sPassport.psEquipment->aucAddress, psReqRead->aucEquipmentAddress) == 0 &&
							_stricmp(sPassport.sMem.psData->sHeaderIO.aucAddress, psReqRead->sObject[usCmp].aucAddress) == 0)
						{
							memcpy(&psReqRead->sHeader.sPassport, &sPassport, sizeof(sPassport));
							bPassportSet = TRUE;
						}
						else
						{
							usErreur = DEVIO_NOT_FOUND;
						}
					}
				}
				break ;

			case DEVIO_OBJECTS_LOGICAL:
			case DEVIO_OBJECTS_ARRAY:
			case DEVIO_OBJECTS_INTEGER:
			case DEVIO_OBJECTS_REAL:
				//donnée unitaire dont le protocole ignore le type!!!
				bFound = FALSE;
				for(usTypeObject = DEVIO_DATA_BOOL;usTypeObject <= DEVIO_DATA_STRING && !bFound; usTypeObject++)
				{
					DEVIO_OBJECT_NUMBER usCmpDataDB;

					for(usCmpDataDB = 0; usCmpDataDB < sDevIODb[usTypeObject].ulNumber; usCmpDataDB++)
					{
						_PDEVIO_EQUIPMENT psEq;
						psData = &(sDevIODb[usTypeObject].sMem.psData[usCmpDataDB]);

						ulNumEquipement = psData->sHeaderIO.ulEquipmentNumber;

						psEq = &sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[ulNumEquipement];
						bFoundEq = FALSE;
						if (psReqRead->hEquipmentHandle != DEVIO_NO_HANDLE && psReqRead->hEquipmentHandle != 0 /* au cas où */)
							bFoundEq = psReqRead->hEquipmentHandle == psEq->sHeader.hHandle;
						else
							bFoundEq = stricmp(psEq->aucAddress, psReqRead->aucEquipmentAddress) == 0;

						if (bFoundEq != FALSE)
						{
							// la donnée de la DB est dans l'équipement qui émet ces données...
							if(_stricmp(psData->sHeaderIO.aucAddress,
								psReqRead->sObject[usCmp].aucAddress ) == 0 )
							{
								// c'est la même adresse..
								if ( psData->sHeaderIO.usIOType == DEVIO_INPUT_OUTPUT || psData->sHeaderIO.usIOType == psReqRead->sObject[usCmp].usTypeIO )
								{
									// C'est le même type

									// F.D 03/02/2003
									// Il faut que ce soit la bonne interface équipement
									usErreur = DevIOGetPassport("",psData->sHeader.hHandle, &sPassport) ;
									// F.D 22/03/2006 : ATTENTION, il faut tenir compte de la concaténation
									// du nom du serveur au nom de l'IE (nom de la boite au lettre de l'IE)
									sprintf(szEquipmentInterfaceName,"%s%s",
											  pszDevIONameServeur,sPassport.psEquipmentInterface->sHeader.aucName);
									if (   !usErreur 
										&& _stricmp(szEquipmentInterfaceName, aucName)==0 )
									{
										// On renseigne le passport
										memcpy(&psReqRead->sHeader.sPassport, &sPassport, sizeof(sPassport));

										// CF 02/07/07 on renseigne le handle
										psReqRead->sObject[usCmp].hHandle = psData->sHeader.hHandle;

										if (DevIODataTypeConvert( &sPassport.sId, psReqRead->sObject[usCmp].usType, &psReqRead->sObject[usCmp].sValue ) != DEVIO_OK)
											psReqRead->sObject[usCmp].usState = DEVIO_NO_BD_REFRESH;

										// Comme on a trouvé, on sort de la boucle
										bFound = TRUE; // Pour sortir de la seconde boucle
										break;
									}
								}
							}
						}
					}
				}
				break ;
			}
		}

		return usErreur;
	}

	if (sDevIOInitialisation.bUseIndexes)
		return DevIOServerEventUnsolDataIdentifyIndex( aucName, psReqRead );

	// bloc de données
	if (psReqRead->hBlocHandle == 0 || psReqRead->hBlocHandle == DEVIO_NO_HANDLE)
	{
		DEVIO_OBJECT_NUMBER i;
		for( i = 0; i < sDevIODb[DEVIO_BLOC].ulNumber; i++ )
		{
			_PDEVIO_EQUIPMENT psEq;
			_PDEVIO_BLOC psBloc = &sDevIODb[DEVIO_BLOC].sMem.psBloc[i];

			ulNumEquipement = psBloc->sHeaderIO.ulEquipmentNumber;

			psEq = ulNumEquipement != DEVIO_UNSIGNIFIANT ? &sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[ulNumEquipement] : 0;
			bFoundEq = FALSE;
			if (psEq == 0)
				bFoundEq = FALSE;
			else if (psReqRead->hEquipmentHandle != DEVIO_NO_HANDLE && psReqRead->hEquipmentHandle != 0 /* au cas où */)
				bFoundEq = psReqRead->hEquipmentHandle == psEq->sHeader.hHandle;
			else
				bFoundEq = stricmp(psEq->aucAddress, psReqRead->aucEquipmentAddress) == 0;

			if (bFoundEq != FALSE)
			{
				// le bloc de la DB est dans l'équipement qui émet ces données...
				if(_stricmp(psBloc->sHeaderIO.aucAddress, psReqRead->aucBlocAddress) == 0 )
				{
					// c'est la même adresse bloc..
					if(psBloc->sHeaderIO.usIOType == DEVIO_INPUT_OUTPUT || psBloc->sHeaderIO.usIOType == psReqRead->usBlocTypeIO)
					{
						// c'est le meme type d'I/O

						// F.D 03/02/2003
						// Il faut que ce soit la bonne interface équipement
						usErreur = DevIOGetPassport("",psBloc->sHeader.hHandle, &sPassport) ;
						// F.D 22/03/2006 : ATTENTION, il faut tenir compte de la concaténation
						// du nom du serveur au nom de l'IE (nom de la boite au lettre de l'IE)
						sprintf(szEquipmentInterfaceName,"%s%s",
								  pszDevIONameServeur,sPassport.psEquipmentInterface->sHeader.aucName);
						if (   !usErreur 
								&& (_stricmp(szEquipmentInterfaceName, aucName)==0) )

						{
							USHORT usCmpDataBloc;

							// On renseigne le passport
							memcpy(&psReqRead->sHeader.sPassport, &sPassport, sizeof(sPassport));
							
							// trouver les handle pour chaque données du bloc.
							// en non sollicite, tous les elements du bloc ne sont peut etre pas configures !!!
							for(usCmpDataBloc = 0 ; usCmpDataBloc < 
								psReqRead->sHeader.sPassport.psBloc->usNumberOfObjects ;
								usCmpDataBloc++)
							{
								// Vérification de l'existance de la variable
									if(psReqRead->sHeader.sPassport.psBloc->psIdElt[usCmpDataBloc].ulObjectNumber!=DEVIO_UNSIGNIFIANT)
								{
									for(usCmpDataReceive = 0 ; 
										usCmpDataReceive < psReqRead->usNumberOfData ;
										usCmpDataReceive++)
									{
											if(_stricmp(
												psReqRead->sHeader.sPassport.psBloc->psIdElt[usCmpDataBloc].sMem.psHeaderGlobalIO->sHeaderIO.aucAddress,
													psReqRead->sObject[usCmpDataReceive].aucAddress) == 0 )
										{
											// c'est une donnée du bloc. Initialiser son Handle
											psReqRead->sObject[usCmpDataReceive].hHandle =
													psReqRead->sHeader.sPassport.psBloc->psIdElt[usCmpDataBloc].sMem.psHeader->hHandle ;
											// on sort du for pour passer à la donnée suivante du bloc
											break;
										}
									}
								}
							}
							// on sort du for car on a trouvé le bloc !!!
							// CT 01082008: a quoi sert ce break ???
							break ;
						}
						else
						{
							usErreur = DEVIO_NOT_FOUND;
						}

					}
				}
			}
		}
	}
	else
	{
		usErreur = DevIOGetPassport("", psReqRead->hBlocHandle, &sPassport);
		if (usErreur == DEVIO_OK)
		{
			_PDEVIO_EQUIPMENT psEq = sPassport.psEquipment;
			bFoundEq = FALSE;
			if (psEq == 0)
				bFoundEq = FALSE;
			else if (psReqRead->hEquipmentHandle != DEVIO_NO_HANDLE && psReqRead->hEquipmentHandle != 0 /* au cas où */)
				bFoundEq = psReqRead->hEquipmentHandle == psEq->sHeader.hHandle;
			else
				bFoundEq = stricmp(psEq->aucAddress, psReqRead->aucEquipmentAddress) == 0;

			if (bFoundEq != FALSE && stricmp(sPassport.sMem.psBloc->sHeaderIO.aucAddress, psReqRead->aucBlocAddress) == 0)
			{
				memcpy(&psReqRead->sHeader.sPassport, &sPassport, sizeof(sPassport));

				for(usCmpDataReceive = 0 ; 
					usCmpDataReceive < psReqRead->usNumberOfData ;
					usCmpDataReceive++)
				{
					if (psReqRead->sObject[usCmpDataReceive].hHandle == 0 || psReqRead->sObject[usCmpDataReceive].hHandle == DEVIO_NO_HANDLE)
					{
						usErreur = DEVIO_NOT_FOUND;
						break;
					}
				}
			}
			else
			{
				usErreur = DEVIO_NOT_FOUND;
			}
		}
	}

return(usErreur);
}


USHORT	DevIOServerEventUnsollicitedDayTimeIdentify(UCHAR aucName[],
														PDEVIO_SRV_TIME psReqTime)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED ;
_PDEVIO_DAY_TIME_DATA psDayTime ;
DEVIO_OBJECT_NUMBER usCmpDataDB, usNumEquipement;
_DEVIO_PASSPORT	sPassport;
CHAR   szEquipmentInterfaceName[LENMNEMO+1];

	// pour chaque entité dans le type
	for(usCmpDataDB = 0; usCmpDataDB < sDevIODb[DEVIO_DATA_DAY_TIME].ulNumber; usCmpDataDB++)
	{
		psDayTime = &(sDevIODb[DEVIO_DATA_DAY_TIME].sMem.psDayTime[usCmpDataDB]);

		usNumEquipement = psDayTime->sHeaderIO.ulEquipmentNumber;

		if(_stricmp(
			sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usNumEquipement].aucAddress,
				psReqTime->aucEquipmentAddress) == 0 )
		{
			// la donnée de la DB est dans l'équipement qui émet ces données...
			// est la même adresses (multi adresses pour les horloges équipement
			if( (_stricmp(psDayTime->sHeaderIO.aucAddress,psReqTime->aucAddress) == 0 ) &&
				(_stricmp(psDayTime->aucDayAddress,psReqTime->aucDayAddress)  == 0 ) &&   
				(_stricmp(psDayTime->aucMonthAddress,psReqTime->aucMonthAddress) == 0 ) &&
				(_stricmp(psDayTime->aucYearAddress,psReqTime->aucYearAddress) == 0 ) &&
				(_stricmp(psDayTime->aucHourAddress,psReqTime->aucHourAddress) == 0 ) &&
				(_stricmp(psDayTime->aucMinuteAddress,psReqTime->aucMinuteAddress) == 0 ) &&
				(_stricmp(psDayTime->aucSecondAddress,psReqTime->aucSecondAddress) == 0 ) &&
				(_stricmp(psDayTime->aucNumDayInWeek,psReqTime->aucNumDayInWeek) == 0 ) &&
				(_stricmp(psDayTime->aucNumWeekAddress,psReqTime->aucNumWeekAddress) ==0 ))

			{
				// c'est la même adresse..
				if(psDayTime->sHeaderIO.usIOType == psReqTime->usTypeIO)
				{
					// c'est le même type

					// F.D 03/02/2003
					// Il faut que ce soit la bonne interface équipement
					usErreur = DevIOGetPassport("",psDayTime->sHeader.hHandle, &sPassport) ;
					// F.D 22/03/2006 : ATTENTION, il faut tenir compte de la concaténation
					// du nom du serveur au nom de l'IE (nom de la boite au lettre de l'IE)
					sprintf(szEquipmentInterfaceName,"%s%s",
							  pszDevIONameServeur,sPassport.psEquipmentInterface->sHeader.aucName);
					if (   !usErreur 
						&& (_stricmp(szEquipmentInterfaceName, aucName)==0) )
					{
						// On renseigne le passport
						// On renseigne le passport
						memcpy(&psReqTime->sHeader.sPassport, &sPassport, sizeof(sPassport));

						// renseigne le handle
						psReqTime->hHandle = sPassport.sId.hObjectHandle;

						// Comme on a trouvé, on sort de la boucle
						break;
					}
				}
			}
		}
	}

return(usErreur);
}



USHORT	DevIOServerEventUnsolHistoIdentifyIndex(UCHAR aucName[],
														PDEVIO_SRV_HISTORICAL psReqHistoricals)
{
USHORT usErreur;
DEVIO_OBJECT_NUMBER usEquipmentNumber, usHistoNumber;
_PDEVIO_HISTORICAL_DATA psHistorical;

	usErreur = DevIOIndexFindEquipmentByAddress(psReqHistoricals->aucEquipmentAddress, &usEquipmentNumber);
	if (usErreur == DEVIO_NOT_FOUND)
		return usErreur;

	if (psReqHistoricals->hHandle == 0 || psReqHistoricals->hHandle == DEVIO_NO_HANDLE)
	{
		usErreur = DevIOIndexFindHistoricalByAddress(usEquipmentNumber, psReqHistoricals->sHistorical.aucDirFileEquipment, &usHistoNumber);
		if (usErreur == DEVIO_NOT_FOUND)
			return usErreur;
	}
	else
	{
		usHistoNumber = psDevIODico[psReqHistoricals->hHandle].ulObjectNumber;
	}

	psHistorical = &(sDevIODb[DEVIO_DATA_HISTORICAL].sMem.psHistorical[usHistoNumber]);
	DevIOGetPassport(DEVIO_NO_NAME, psHistorical->sHeader.hHandle, &psReqHistoricals->sHeader.sPassport);

	strcpy(psReqHistoricals->sHistorical.aucDirFileSource, psHistorical->sHistoAttributs.aucDirFileSource);

	return DEVIO_OK;
}

USHORT	DevIOServerEventUnsolicitedHistoricalsIdentify(UCHAR aucName[],
														PDEVIO_SRV_HISTORICAL psReqHistoricals)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED ;
_PDEVIO_HISTORICAL_DATA psHisto ;
DEVIO_OBJECT_NUMBER usCmpDataDB, ulNumEquipement;
_DEVIO_PASSPORT	sPassport;
CHAR   szEquipmentInterfaceName[LENMNEMO+1];
BOOL bFoundEq;

	if(psReqHistoricals->hHandle == DEVIO_NO_HANDLE)
	{
		if (sDevIOInitialisation.bUseIndexes)
			return DevIOServerEventUnsolHistoIdentifyIndex( aucName, psReqHistoricals );

		// pour chaque entité dans le type
		for(usCmpDataDB = 0; usCmpDataDB < sDevIODb[DEVIO_DATA_HISTORICAL].ulNumber; usCmpDataDB++)
		{
			_PDEVIO_EQUIPMENT psEq;
			psHisto = &(sDevIODb[DEVIO_DATA_HISTORICAL].sMem.psHistorical[usCmpDataDB]);

			ulNumEquipement = psHisto->sHeaderIO.ulEquipmentNumber;

			psEq = &sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[ulNumEquipement];
			bFoundEq = FALSE;
			if (psReqHistoricals->hEquipmentHandle != DEVIO_NO_HANDLE && psReqHistoricals->hEquipmentHandle != 0 /* au cas où */)
				bFoundEq = psReqHistoricals->hEquipmentHandle == psEq->sHeader.hHandle;
			else
				bFoundEq = stricmp(psEq->aucAddress, psReqHistoricals->aucEquipmentAddress) == 0;

			if (bFoundEq != FALSE)
			{
				// la donnée de la DB est dans l'équipement qui émet ces données...
				// est la même adresses (multi adresses pour les horloges équipement
				
				//psReqHistoricals->sHistorical.aucDirFileSource n'est pas renseigné en non sollicité
				/*if( (_stricmp(psHisto->sHistoAttributs.aucDirFileSource,
							 psReqHistoricals->sHistorical.aucDirFileSource) == 0 ) &&*/
				if( _stricmp(psHisto->sHistoAttributs.aucDirFileEquipment,
							 psReqHistoricals->sHistorical.aucDirFileEquipment)  == 0 )

				{
					// c'est la même adresse..

					// Il faut que ce soit la bonne interface équipement
					usErreur = DevIOGetPassport(DEVIO_NO_NAME,psHisto->sHeader.hHandle, &sPassport) ;
					// du nom du serveur au nom de l'IE (nom de la boite au lettre de l'IE)
					sprintf(szEquipmentInterfaceName,"%s%s",
						pszDevIONameServeur,sPassport.psEquipmentInterface->sHeader.aucName);
					if (!usErreur && (stricmp(szEquipmentInterfaceName, aucName)==0) )
					{
						// On renseigne le passport
						// On renseigne le passport
						memcpy(&psReqHistoricals->sHeader.sPassport, &sPassport, sizeof(sPassport));
						// DDM2266 sur un historique non sollicité, handle utilisé par
						// la redondance!
						psReqHistoricals->hHandle = sPassport.sId.hObjectHandle;

						//pour la prise en compte du répertoire dans la base sinon celui par défaut est utilisé
						strcpy(psReqHistoricals->sHistorical.aucDirFileSource, psHisto->sHistoAttributs.aucDirFileSource);

						// Comme on a trouvé, on sort de la boucle
						break;
					}
				}
			}
		}
	}
	else
	{
		usErreur = DEVIO_OK; // créé par le serveur..donc sollicité
	}

return(usErreur);
}

USHORT	DevIOServerEventUnsolHistoRecIdentifyIndex(UCHAR aucName[],
														PDEVIO_SRV_HISTORICAL_RECORD psReqHistoricalsRecords)
{
USHORT usErreur = DEVIO_OK;

	if (psReqHistoricalsRecords->sHistoricalRequest.hHandle == DEVIO_NO_HANDLE)
	{
	DEVIO_OBJECT_NUMBER usEquipmentNumber, usHistoNumber;
	_PDEVIO_HISTORICAL_DATA psHistorical;

		usErreur = DevIOIndexFindEquipmentByAddress(psReqHistoricalsRecords->sHistoricalRequest.aucEquipmentAddress, &usEquipmentNumber);
		if (usErreur == DEVIO_NOT_FOUND)
			return usErreur;

		usErreur = DevIOIndexFindHistoricalByAddress(usEquipmentNumber, psReqHistoricalsRecords->sHistoricalRequest.sHistorical.aucDirFileEquipment, &usHistoNumber);
		if (usErreur == DEVIO_NOT_FOUND)
			return usErreur;

		psHistorical = &(sDevIODb[DEVIO_DATA_HISTORICAL].sMem.psHistorical[usHistoNumber]);

		usErreur = DevIOGetPassport(DEVIO_NO_NAME, psHistorical->sHeader.hHandle, &psReqHistoricalsRecords->sHeader.sPassport);
		psReqHistoricalsRecords->sHistoricalRequest.sHeader.sPassport = psReqHistoricalsRecords->sHeader.sPassport;
		psReqHistoricalsRecords->sHistoricalRequest.hHandle = psHistorical->sHeader.hHandle;
		psReqHistoricalsRecords->sHistoricalRequest.hEquipmentHandle = sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usEquipmentNumber].sHeader.hHandle;
		strcpy(psReqHistoricalsRecords->sHistoricalRequest.sHistorical.aucDirFileSource, psHistorical->sHistoAttributs.aucDirFileSource);
	}
	else if ( psReqHistoricalsRecords->sHistoricalRequest.hHandle != psReqHistoricalsRecords->sHeader.sPassport.sId.hObjectHandle )
	{
		usErreur = DevIOGetPassport( DEVIO_NO_NAME, psReqHistoricalsRecords->sHistoricalRequest.hHandle, &psReqHistoricalsRecords->sHeader.sPassport ) ;
	}
	else
	{
		usErreur = DEVIO_OK; // créé par le serveur..donc sollicité
	}

	return usErreur;
}

USHORT	DevIOServerEventUnsolicitedHistoricalsRecordsIdentify(UCHAR aucName[],
														PDEVIO_SRV_HISTORICAL_RECORD psReqHistoricalsRecords)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED ;
_PDEVIO_HISTORICAL_DATA psHisto ;
DEVIO_OBJECT_NUMBER usCmpDataDB, ulNumEquipement;
_DEVIO_PASSPORT	sPassport;
CHAR   szEquipmentInterfaceName[LENMNEMO+1];
BOOL bFoundEq;

	if (sDevIOInitialisation.bUseIndexes)
		return DevIOServerEventUnsolHistoRecIdentifyIndex( aucName, psReqHistoricalsRecords );

	if(psReqHistoricalsRecords->sHistoricalRequest.hHandle == DEVIO_NO_HANDLE)
	{
		// pour chaque entité dans le type
		for(usCmpDataDB = 0; usCmpDataDB < sDevIODb[DEVIO_DATA_HISTORICAL].ulNumber; usCmpDataDB++)
		{
			_PDEVIO_EQUIPMENT psEq;
			psHisto = &(sDevIODb[DEVIO_DATA_HISTORICAL].sMem.psHistorical[usCmpDataDB]);

			ulNumEquipement = psHisto->sHeaderIO.ulEquipmentNumber;

			psEq = &sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[ulNumEquipement];
			bFoundEq = FALSE;
			if (psReqHistoricalsRecords->sHistoricalRequest.hEquipmentHandle != DEVIO_NO_HANDLE && psReqHistoricalsRecords->sHistoricalRequest.hEquipmentHandle != 0 /* au cas où */)
				bFoundEq = psReqHistoricalsRecords->sHistoricalRequest.hEquipmentHandle == psEq->sHeader.hHandle;
			else
				bFoundEq = stricmp(psEq->aucAddress, psReqHistoricalsRecords->sHistoricalRequest.aucEquipmentAddress) == 0;

			if (bFoundEq != FALSE)
			{
				// la donnée de la DB est dans l'équipement qui émet ces données...
				// est la même adresses (multi adresses pour les horloges équipement

				/*if( (_stricmp(psHisto->sHistoAttributs.aucDirFileSource,
							 psReqHistoricalsRecords->sHistoricalRequest.sHistorical.aucDirFileSource) == 0 ) &&*/
				if( _stricmp(psHisto->sHistoAttributs.aucDirFileEquipment,
							 psReqHistoricalsRecords->sHistoricalRequest.sHistorical.aucDirFileEquipment)  == 0 )

				{
					// c'est la même adresse..

					// Il faut que ce soit la bonne interface équipement
					usErreur = DevIOGetPassport(DEVIO_NO_NAME,psHisto->sHeader.hHandle, &sPassport) ;
					// du nom du serveur au nom de l'IE (nom de la boite au lettre de l'IE)
					sprintf(szEquipmentInterfaceName,"%s%s",
						pszDevIONameServeur,sPassport.psEquipmentInterface->sHeader.aucName);
					if (!usErreur && (stricmp(szEquipmentInterfaceName, aucName)==0) )
					{
						// On renseigne le passport
						// On renseigne le passport
						memcpy(&psReqHistoricalsRecords->sHeader.sPassport, &sPassport, sizeof(sPassport));
						memcpy(&psReqHistoricalsRecords->sHistoricalRequest.sHeader.sPassport, &sPassport, sizeof(sPassport));
						psReqHistoricalsRecords->sHistoricalRequest.hHandle = sPassport.sId.hObjectHandle;
						psReqHistoricalsRecords->sHistoricalRequest.hEquipmentHandle = sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[ulNumEquipement].sHeader.hHandle;

						//Pour la prise en compte du répertoire dans la base
						strcpy(psReqHistoricalsRecords->sHistoricalRequest.sHistorical.aucDirFileSource, psHisto->sHistoAttributs.aucDirFileSource);

						// Comme on a trouvé, on sort de la boucle
						break;
					}
				}
			}
		}
	}
	else if ( psReqHistoricalsRecords->sHistoricalRequest.hHandle != psReqHistoricalsRecords->sHeader.sPassport.sId.hObjectHandle )
	{
		usErreur = DevIOGetPassport( "", psReqHistoricalsRecords->sHistoricalRequest.hHandle, &sPassport ) ;
		if ( !usErreur )
			psReqHistoricalsRecords->sHeader.sPassport = sPassport;
	}
	else
	{
		usErreur = DEVIO_OK; // créé par le serveur..donc sollicité
	}

return(usErreur);
}

USHORT	DevIOServerEventUnsollicitedFileIdentify(UCHAR aucName[],
														PDEVIO_SRV_FILE psReqFile)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED ;
_PDEVIO_FILE_DATA psFile ;
DEVIO_OBJECT_NUMBER usCmpDataDB, usNumEquipement;
_DEVIO_PASSPORT	sPassport;
CHAR   szEquipmentInterfaceName[LENMNEMO+1];

	// pour chaque entité dans le type
	for(usCmpDataDB = 0; usCmpDataDB < sDevIODb[DEVIO_DATA_FILE].ulNumber; usCmpDataDB++)
	{
		psFile = &(sDevIODb[DEVIO_DATA_FILE].sMem.psFile[usCmpDataDB]);

		usNumEquipement = psFile->sHeaderIO.ulEquipmentNumber;

		if(_stricmp(
			sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usNumEquipement].aucAddress,
				psReqFile->aucEquipmentAddress) == 0 )
		{
			// la donnée de la DB est dans l'équipement qui émet ces données...
			// est la même adresses (multi adresses pour les horloges équipement
			if( (_stricmp(psFile->sFileAttributs.aucDirFileSource,
						 psReqFile->sFile.aucDirFileSource) == 0 ) &&
				( _stricmp(psFile->sFileAttributs.aucDirFileEquipment,
						 psReqFile->sFile.aucDirFileEquipment)  == 0 ) ) 

			{
				// c'est la même adresse..
				if(psFile->sHeaderIO.usIOType == psReqFile->usTypeIO)
				{
					// c'est le même type

					// F.D 03/02/2003
					// Il faut que ce soit la bonne interface équipement
					usErreur = DevIOGetPassport("",psFile->sHeader.hHandle, &sPassport) ;
					// F.D 22/03/2006 : ATTENTION, il faut tenir compte de la concaténation
					// du nom du serveur au nom de l'IE (nom de la boite au lettre de l'IE)
					sprintf(szEquipmentInterfaceName,"%s%s",
							  pszDevIONameServeur,sPassport.psEquipmentInterface->sHeader.aucName);
					if (   !usErreur 
						&& (_stricmp(szEquipmentInterfaceName, aucName)==0) )
					{
						// On renseigne le passport
						// On renseigne le passport
						memcpy(&psReqFile->sHeader.sPassport, &sPassport, sizeof(sPassport));

						// renseigne le handle
						psReqFile->hHandle = sPassport.sId.hObjectHandle;

						// Comme on a trouvé, on sort de la boucle
						break;
					}
				}
			}
		}
	}

return(usErreur);
}

USHORT DevIOServeurEventIncomingIoCtrl( PSZ pszSource, PDEVIO_SRV_INCOMING_IOCTRL psSrvIncomingIoctrl)
{
	USHORT usErreur = DEVIO_NOT_FOUND;
	DEVIO_OBJECT_NUMBER usCmpEq;
	_PDEVIO_EQUIPMENT psEq;
	CHAR   pszObjectName[DEVIO_LEN_OBJECT_LONG_NAME+1];
	_DEVIO_VALUE sValue;

	if((psSrvIncomingIoctrl->hEquipmentHandle )&&(psSrvIncomingIoctrl->hEquipmentHandle != DEVIO_NO_HANDLE))
	{
		// On renseigne le passport
		usErreur = DevIOGetPassport("",psSrvIncomingIoctrl->hEquipmentHandle,
											&psSrvIncomingIoctrl->sHeader.sPassport) ;
		if(usErreur != DEVIO_NOT_FOUND)
		{
			if(psSrvIncomingIoctrl->sHeader.sPassport.sId.usObjectType == DEVIO_EQUIPMENT)
			{
				strcpy(psSrvIncomingIoctrl->aucEquipmentName,psSrvIncomingIoctrl->sHeader.sPassport.psEquipment->sHeader.aucName);		
				usErreur = DEVIO_OK ;
			}
			else
				usErreur = DEVIO_NOT_FOUND;
		}

	}
	else if(psSrvIncomingIoctrl->aucEquipmentAddress[0] != '\0')
	{
		for(usCmpEq=0; usCmpEq < sDevIODb[DEVIO_EQUIPMENT].ulNumber && usErreur == DEVIO_NOT_FOUND; usCmpEq++)
		{
			psEq = &(sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usCmpEq]);
			if ( _stricmp( psEq->aucAddress, psSrvIncomingIoctrl->aucEquipmentAddress ) == 0 )		
			{
				// On renseigne le passport
				DevIOGetPassport("",psEq->sHeader.hHandle,
											&psSrvIncomingIoctrl->sHeader.sPassport) ;
			
				strcpy(psSrvIncomingIoctrl->aucEquipmentName,psEq->sHeader.aucName);
				psSrvIncomingIoctrl->hEquipmentHandle = psEq->sHeader.hHandle ;
				usErreur = DEVIO_OK ;

			}
		}
	}
	if(!usErreur)
	{
		sprintf( pszObjectName, "%s%c%s", psSrvIncomingIoctrl->aucEquipmentName, DEVIO_LONG_NAME_SEPARATION_CHAR, DEVIO_ENTITY_IOCTRL );
		sValue.us = psSrvIncomingIoctrl->usIoCtrl;

		usErreur = DevIOWrite2( pszObjectName, DEVIO_NO_HANDLE, DEVIO_MEMORY, &sValue, NULL, NULL, NULL, NULL );
		if(usErreur)
			DevIOLogMsg( "DevIOServeurEventIncomingIoCtrl", "Error write data IOCTRL=%d",psSrvIncomingIoctrl->usIoCtrl);
	}
	return(usErreur);
}

VOID cleanEndSpace(PSZ pszIn,PSZ pszOut,int OutSize)
{
	int lg;
	memset(pszOut, '\0', OutSize);
	
	strncpy(pszOut,pszIn,OutSize-1);
	lg = strlen(pszOut);
	while((lg > 0)&&(pszOut[lg-1] == ' '))
	{
		pszOut[lg-1] = '\0';
		lg = strlen(pszOut);
	}
}

struct ScanEquipmentUserData {
	PSZ pszSimpleName;
	PDEVIO_SRV_CNX psReqCnxDcnx;
	USHORT usInterfaceType;
	DEVIO_OBJECT_NUMBER ulCmpChannel;
};

BOOL UnsollicitedCnxDcnxEqByAddress_ScanCallback(DEVIO_OBJECT_NUMBER usEqNumber, _DEVIO_OBJECT_HANDLE hHandle, PVOID userdata)
{
	struct ScanEquipmentUserData* pUserData = (struct ScanEquipmentUserData*)userdata;
	_PDEVIO_EQUIPMENT psEq = &(sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usEqNumber]);
	BOOL found = FALSE;

	if ( ( pUserData->usInterfaceType != DEVIO_EQUIPMENT_INTERFACE ||
			stricmp(pUserData->pszSimpleName,
					sDevIODb[DEVIO_EQUIPMENT_INTERFACE].sMem.psEquipmentInterface[psEq->ulEquipmentInterfaceNumber].sHeader.aucName ) == 0 ) )
	{
		// On renseigne le passport
		DevIOGetPassport("", psEq->sHeader.hHandle, &pUserData->psReqCnxDcnx->sHeader.sPassport) ;
	
		strcpy(pUserData->psReqCnxDcnx->aucEquipmentAddress,psEq->aucAddress);
		strcpy(pUserData->psReqCnxDcnx->aucEquipmentName,psEq->sHeader.aucName);
		strcpy( pUserData->psReqCnxDcnx->aucEquipmentInterfaceName, sDevIODb[DEVIO_EQUIPMENT_INTERFACE].sMem.psEquipmentInterface[psEq->ulEquipmentInterfaceNumber].sHeader.aucName );
		pUserData->psReqCnxDcnx->hEquipmentHandle = psEq->sHeader.hHandle ;

		if ( pUserData->ulCmpChannel == DEVIO_UNSIGNIFIANT )
		{
			// Comme on a trouvé, on sort de la boucle
			found = TRUE;
		}
		else
		{
			// CF CT 14/06/07 on remet la ligne car le usNumChannel est écrasé par DevIOGetPassport
			pUserData->psReqCnxDcnx->sHeader.sPassport.ulNumChannel = pUserData->ulCmpChannel;

			if(pUserData->psReqCnxDcnx->aucEquipmentCallAddress[0] != '\0' && strcmp( pUserData->psReqCnxDcnx->aucEquipmentCallAddress, "null" ) != 0)
			{
				USHORT usOffset;

				for(usOffset = 0 ; usOffset < DEVIO_MAX_CHANNEL_EQ ; usOffset++)
				{
					if(psEq->ausChannelNumber[usOffset] == pUserData->ulCmpChannel &&
						stricmp(pUserData->psReqCnxDcnx->aucEquipmentCallAddress, psEq->aucCallAddress[usOffset]) == 0)
					{
						// Comme on a trouvé, on sort de la boucle
						found = TRUE;
						break;
					}
				}
			}
			else
			{
				USHORT usOffset;

				for(usOffset = 0 ; usOffset < DEVIO_MAX_CHANNEL_EQ ; usOffset++)
				{
					if((psEq->ausChannelNumber[usOffset] == pUserData->ulCmpChannel)) 
					{
						strcpy(pUserData->psReqCnxDcnx->aucEquipmentCallAddress,
										psEq->aucCallAddress[usOffset]);
						break;
					}
				}

				// Comme on a trouvé, on sort de la boucle
				found = TRUE;
			}
		}
	}

	return found;
}

BOOL UnsollicitedCnxDcnxEqByCallAddress_ScanCallback(DEVIO_OBJECT_NUMBER usEqNumber, USHORT usChannelIndex, _DEVIO_OBJECT_HANDLE hHandle, PVOID userdata)
{
	struct ScanEquipmentUserData* pUserData = (struct ScanEquipmentUserData*)userdata;
	_PDEVIO_EQUIPMENT psEq = &(sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usEqNumber]);
	BOOL found = FALSE;

	if( pUserData->usInterfaceType != DEVIO_EQUIPMENT_INTERFACE ||
		stricmp( pUserData->pszSimpleName, 
				sDevIODb[DEVIO_EQUIPMENT_INTERFACE].sMem.psEquipmentInterface[
						psEq->ulEquipmentInterfaceNumber].sHeader.aucName ) == 0 )
	{
		DevIOGetPassport("", psEq->sHeader.hHandle, &pUserData->psReqCnxDcnx->sHeader.sPassport);

		if ( pUserData->ulCmpChannel != DEVIO_UNSIGNIFIANT )
		{
			pUserData->psReqCnxDcnx->sHeader.sPassport.ulNumChannel = pUserData->ulCmpChannel;
		}

		strcpy(pUserData->psReqCnxDcnx->aucEquipmentName,psEq->sHeader.aucName);
		strcpy( pUserData->psReqCnxDcnx->aucEquipmentInterfaceName, sDevIODb[DEVIO_EQUIPMENT_INTERFACE].sMem.psEquipmentInterface[psEq->ulEquipmentInterfaceNumber].sHeader.aucName );
		pUserData->psReqCnxDcnx->hEquipmentHandle = psEq->sHeader.hHandle;
		pUserData->psReqCnxDcnx->sHeader.sPassport.psEquipment->usEquipmentChannelOffset = usChannelIndex;

		found = TRUE;
	}

	return found;
}

USHORT DevIOServerEventUnsolCnxDcnxByIndex(UCHAR aucName[], USHORT usInterfaceType, DEVIO_OBJECT_NUMBER ulCmpChannel,
														  PDEVIO_SRV_CNX psReqCnxDcnx,
														  PBOOL pbChannelConnected,
														  PINT piCallback, USHORT usRid, PBOOL pbEqFound, PBOOL pbIdentByCall )
{
USHORT usErreur = DEVIO_NOT_FOUND;
unsigned int devioServerNameLen = strlen(pszDevIONameServeur);
struct ScanEquipmentUserData userdata;

	userdata.psReqCnxDcnx = psReqCnxDcnx;
	userdata.pszSimpleName = &aucName[devioServerNameLen];
	userdata.ulCmpChannel = ulCmpChannel;
	userdata.usInterfaceType = usInterfaceType;

	if (psReqCnxDcnx->aucEquipmentAddress[0] != '\0')
	{
		usErreur = DevIOIndexScanEquipmentsByAddress(psReqCnxDcnx->aucEquipmentAddress, &UnsollicitedCnxDcnxEqByAddress_ScanCallback, &userdata);
		if (usErreur == DEVIO_NOT_FOUND)
		{
			CHAR    achCleanEquipmentAddress[DEVIO_LEN_ADDRESS_EQUIPMENT+1];
			cleanEndSpace(psReqCnxDcnx->aucEquipmentAddress, achCleanEquipmentAddress, DEVIO_LEN_ADDRESS_EQUIPMENT+1);

			usErreur = DevIOIndexScanEquipmentsByAddress(achCleanEquipmentAddress, &UnsollicitedCnxDcnxEqByAddress_ScanCallback, &userdata);
		}

		if (usErreur == DEVIO_OK)
			*pbEqFound = TRUE;
	}
	else if (psReqCnxDcnx->aucEquipmentCallAddress[0] != '\0' && strcmp( psReqCnxDcnx->aucEquipmentCallAddress, "null" ) != 0)
	{
		*pbIdentByCall = TRUE;
		usErreur = DevIOIndexScanEquipmentsByCallAddress(psReqCnxDcnx->aucEquipmentCallAddress, &UnsollicitedCnxDcnxEqByCallAddress_ScanCallback, &userdata);

		if (usErreur == DEVIO_OK)
			*pbEqFound = TRUE;
	}
	else
	{
		// cas d'une déconnexion non sollicitée du canal, sans adresse équipement précisée : le serveur déconnecte tous
		// les équipements connecés pour l'IE..
		if (usRid != DEVIO_RID_UNSOLLICITED_CONNECTION && usRid != DEVIO_RID_INCOMING_FAIL_IDENT)
			usErreur = DEVIO_OK ;
		psReqCnxDcnx->sHeader.sPassport.ulNumEquipment = DEVIO_UNSIGNIFIANT; 
	}

	*piCallback = psReqCnxDcnx->iCallback;

	return usErreur;
}

USHORT DevIOServerEventUnsollicitedConnectionDisconnexion(UCHAR aucName[],
														  PDEVIO_SRV_CNX psReqCnxDcnx,
														  PBOOL pbChannelConnected,
														  PINT piCallback, USHORT usRid, PBOOL pbEqFound, PBOOL pbIdentByCall )
{
USHORT usErreur = DEVIO_NOT_FOUND;
USHORT usOffset;
DEVIO_OBJECT_NUMBER ulCmpChannel, usCmpEq;
_PDEVIO_EQUIPMENT psEq;
_PDEVIO_CHANNEL psChannel ;
PSZ		pszSimpleName;
PSZ		pszChannelName;
_DEVIO_ID sInterfaceId;
unsigned int devioServerNameLen = strlen(pszDevIONameServeur);

	// on enlève le nom du server
	pszSimpleName = &aucName[devioServerNameLen];

	// est-ce une IE ou une IC qui envoie la DCNX ?
	usErreur = DevIOGetIdentity( pszSimpleName, DEVIO_NO_HANDLE, &sInterfaceId );
	if(usErreur != DEVIO_OK)
		return usErreur;

	*pbChannelConnected = FALSE;
	if(sInterfaceId.usObjectType == DEVIO_CHANNEL)
	{
		*pbChannelConnected = TRUE;
		// connexion ou déconnexion non sollicitée
		pszChannelName = psReqCnxDcnx->sChannel.sHeader.aucName;

		for(ulCmpChannel=0; ulCmpChannel < sDevIODb[DEVIO_CHANNEL].ulNumber; ulCmpChannel++)
		{
			psChannel = &(sDevIODb[DEVIO_CHANNEL].sMem.psChannel[ulCmpChannel]);

			if(_stricmp(psChannel->sHeader.aucName,pszChannelName) == 0 )
			{
				// on a notre canal
				psReqCnxDcnx->sChannel = *psChannel;
				psReqCnxDcnx->sChannelInterface = 
					sDevIODb[DEVIO_CHANNEL_INTERFACE].sMem.psChannelInterface[psChannel->usChannelInterfaceNumber];
					psReqCnxDcnx->sHeader.sPassport.ulNumChannel = ulCmpChannel;
				break ;
			}
		}
	}
	else if( psReqCnxDcnx->sChannelInterface.sHeader.aucName[0] )
	{
		_DEVIO_PASSPORT sPassportInterfaceCanal;
		usErreur = DevIOGetPassport(&psReqCnxDcnx->sChannelInterface.sHeader.aucName[devioServerNameLen],
									DEVIO_NO_HANDLE, &sPassportInterfaceCanal);

		for(ulCmpChannel=0; ulCmpChannel < sDevIODb[DEVIO_CHANNEL].ulNumber; ulCmpChannel++)
		{
			psChannel = &(sDevIODb[DEVIO_CHANNEL].sMem.psChannel[ulCmpChannel]);

			if( _stricmp(psChannel->aucAddress, psReqCnxDcnx->sChannel.aucAddress) == 0 &&
				_stricmp(psChannel->sHeader.aucName, &psReqCnxDcnx->sChannelInterface.sHeader.aucName[devioServerNameLen]) == 0 &&
				psChannel->usChannelInterfaceNumber == sPassportInterfaceCanal.ulNumChannelInterface)
			{
				// on a notre cannal
				psReqCnxDcnx->sChannel = *psChannel;
				psReqCnxDcnx->sChannelInterface = *(sPassportInterfaceCanal.psChannelInterface);
						psReqCnxDcnx->sHeader.sPassport.ulNumChannel = ulCmpChannel;
				break ;
			}
		}
	}
	else
	{
		//non renseigne: reception du Canal Null
		ulCmpChannel = DEVIO_UNSIGNIFIANT;
		psReqCnxDcnx->sChannel = sDevIODb[DEVIO_CHANNEL].sMem.psChannel[ID_NULL_ENTITY];
		psReqCnxDcnx->sChannelInterface = sDevIODb[DEVIO_CHANNEL_INTERFACE].sMem.psChannelInterface[ID_NULL_ENTITY];
	}

	if (sDevIOInitialisation.bUseIndexes)
		return DevIOServerEventUnsolCnxDcnxByIndex(aucName, sInterfaceId.usObjectType, ulCmpChannel, 
										psReqCnxDcnx, pbChannelConnected, piCallback, usRid, pbEqFound, pbIdentByCall);

	usErreur = DEVIO_NOT_FOUND;

	// dans le cas d'une déconnexion "canal", il peut ne pas y avoir d'adresse équipement spécifiée...
	if (psReqCnxDcnx->aucEquipmentAddress[0] != '\0')
	{
		CHAR    achCleanEquipmentAddress[DEVIO_LEN_ADDRESS_EQUIPMENT+1];
		cleanEndSpace(psReqCnxDcnx->aucEquipmentAddress,achCleanEquipmentAddress,DEVIO_LEN_ADDRESS_EQUIPMENT+1);

			for(usCmpEq=0; usCmpEq < sDevIODb[DEVIO_EQUIPMENT].ulNumber && usErreur == DEVIO_NOT_FOUND; usCmpEq++)
		{
			psEq = &(sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usCmpEq]);
				if ( (_stricmp( psEq->aucAddress, psReqCnxDcnx->aucEquipmentAddress ) == 0 || _stricmp( psEq->aucAddress, achCleanEquipmentAddress ) == 0) &&
				( sInterfaceId.usObjectType != DEVIO_EQUIPMENT_INTERFACE ||
						_stricmp(pszSimpleName,
								sDevIODb[DEVIO_EQUIPMENT_INTERFACE].sMem.psEquipmentInterface[psEq->ulEquipmentInterfaceNumber].sHeader.aucName ) == 0 ) )
			{
				// On renseigne le passport
				DevIOGetPassport("",psEq->sHeader.hHandle,
											&psReqCnxDcnx->sHeader.sPassport) ;
			
				strcpy(psReqCnxDcnx->aucEquipmentAddress,psEq->aucAddress);
				strcpy(psReqCnxDcnx->aucEquipmentName,psEq->sHeader.aucName);
					strcpy( psReqCnxDcnx->aucEquipmentInterfaceName, sDevIODb[DEVIO_EQUIPMENT_INTERFACE].sMem.psEquipmentInterface[psEq->ulEquipmentInterfaceNumber].sHeader.aucName );
				psReqCnxDcnx->hEquipmentHandle = psEq->sHeader.hHandle ;
				*pbEqFound = TRUE;

				if (ulCmpChannel == DEVIO_UNSIGNIFIANT && (psReqCnxDcnx->aucEquipmentCallAddress[0] == '\0' || strcmp(psReqCnxDcnx->aucEquipmentCallAddress, "null") == 0))
				{
					// Comme on a trouvé, on sort de la boucle
					usErreur = DEVIO_OK;
					break;
				}
				else if ( ulCmpChannel == DEVIO_UNSIGNIFIANT )
				{
					// il y a une call @
					for (usOffset = 0; usOffset < DEVIO_MAX_CHANNEL_EQ; usOffset++)
					{
						if ((psEq->ausChannelNumber[usOffset] == 0 || psEq->ausChannelNumber[usOffset] == DEVIO_UNSIGNIFIANT) &&
							stricmp(psReqCnxDcnx->aucEquipmentCallAddress, psEq->aucCallAddress[usOffset]) == 0)
						{
							// Comme on a trouvé, on sort de la boucle
							usErreur = DEVIO_OK;
							break;
						}
					}
					if (usErreur == DEVIO_OK)
						break;
				}
				else
				{
					// CF CT 14/06/07 on remet la ligne car le usNumChannel est écrasé par DevIOGetPassport
						psReqCnxDcnx->sHeader.sPassport.ulNumChannel = ulCmpChannel;

					if(psReqCnxDcnx->aucEquipmentCallAddress[0] != '\0' && strcmp( psReqCnxDcnx->aucEquipmentCallAddress, "null" ) != 0)
					{
						for(usOffset = 0 ; usOffset < DEVIO_MAX_CHANNEL_EQ ; usOffset++)
						{
							if(psEq->ausChannelNumber[usOffset] == ulCmpChannel &&
									_stricmp(psReqCnxDcnx->aucEquipmentCallAddress, psEq->aucCallAddress[usOffset]) == 0)
							{
								// Comme on a trouvé, on sort de la boucle
								usErreur = DEVIO_OK ;
								break;
							}
						}
					}
					else
					{
						for(usOffset = 0 ; usOffset < DEVIO_MAX_CHANNEL_EQ ; usOffset++)
						{
							if((psEq->ausChannelNumber[usOffset] == ulCmpChannel)) 
							{
								strcpy(psReqCnxDcnx->aucEquipmentCallAddress,
												psEq->aucCallAddress[usOffset]);
								break;
							}
						}

						// Comme on a trouvé, on sort de la boucle
						usErreur = DEVIO_OK ;
						break;
					}
				}
			}
		}
	}
	else if (psReqCnxDcnx->aucEquipmentCallAddress[0] != '\0' && strcmp( psReqCnxDcnx->aucEquipmentCallAddress, "null" ) != 0)
	{
		*pbIdentByCall = TRUE;
			for(usCmpEq=0; usCmpEq < sDevIODb[DEVIO_EQUIPMENT].ulNumber && usErreur == DEVIO_NOT_FOUND; usCmpEq++)
		{
			psEq = &(sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usCmpEq]);
			if( sInterfaceId.usObjectType != DEVIO_EQUIPMENT_INTERFACE ||
					_stricmp( pszSimpleName, 
						sDevIODb[DEVIO_EQUIPMENT_INTERFACE].sMem.psEquipmentInterface[
									psEq->ulEquipmentInterfaceNumber].sHeader.aucName ) == 0 )
			{
				for(usOffset = 0 ; usOffset < DEVIO_MAX_CHANNEL_EQ ; usOffset++)
				{
					if (psEq->ausChannelNumber[usOffset] == DEVIO_UNSIGNIFIANT)
						break;

						if( _stricmp( psEq->aucCallAddress[usOffset], psReqCnxDcnx->aucEquipmentCallAddress ) == 0 )
					{
						// On renseigne le passport
						DevIOGetPassport("",psEq->sHeader.hHandle,
													&psReqCnxDcnx->sHeader.sPassport) ;

						if ( ulCmpChannel != DEVIO_UNSIGNIFIANT )
						{
							// CF CT 14/06/07 on remet la ligne car le usNumChannel est écrasé par DevIOGetPassport
								psReqCnxDcnx->sHeader.sPassport.ulNumChannel = ulCmpChannel;
						}

						strcpy(psReqCnxDcnx->aucEquipmentName,psEq->sHeader.aucName);
							strcpy( psReqCnxDcnx->aucEquipmentInterfaceName, sDevIODb[DEVIO_EQUIPMENT_INTERFACE].sMem.psEquipmentInterface[psEq->ulEquipmentInterfaceNumber].sHeader.aucName );
						psReqCnxDcnx->hEquipmentHandle = psEq->sHeader.hHandle;
						psReqCnxDcnx->sHeader.sPassport.psEquipment->usEquipmentChannelOffset = usOffset;

						// Comme on a trouvé, on sort des boucles
						usErreur = DEVIO_OK ;
						break;
					}
				}
			}
		}
	}
	else
	{
		// cas d'une déconnexion non sollicitée du canal, sans adresse équipement précisée : le serveur déconnecte tous
		// les équipements connecés pour l'IE..
		if (usRid != DEVIO_RID_UNSOLLICITED_CONNECTION && usRid != DEVIO_RID_INCOMING_FAIL_IDENT)
			usErreur = DEVIO_OK ;
// ! ce n'est pas juste pour les déconnexion
//JR pb connexion entrante sans identification EQ 
			psReqCnxDcnx->sHeader.sPassport.ulNumEquipment = DEVIO_UNSIGNIFIANT; 
// pour la fonction DevIOServerEventCnx! 


	}

	*piCallback = psReqCnxDcnx->iCallback;

	return usErreur;
}


BOOL DevioServerEventValidatePassportLog (PSZ pszFunction, _PDEVIO_PASSPORT psPassportName, _PDEVIO_PASSPORT psPassportHandle)
{
BOOL bError = FALSE;

	if (psPassportName->psBloc != psPassportHandle->psBloc)
	{
		DevIOLogMsg("DevioServerEventValidatePassportLog","%s != %s", pszFunction, "psBloc");
		bError = TRUE;
	}
	if (psPassportName->psBoard != psPassportHandle->psBoard)
	{
		DevIOLogMsg("DevioServerEventValidatePassportLog","%s != %s", pszFunction, "psBoard");
		bError = TRUE;
	}
	if (psPassportName->psChannel != psPassportHandle->psChannel)
	{
		DevIOLogMsg("DevioServerEventValidatePassportLog","%s != %s", pszFunction, "psChannel");
		bError = TRUE;
	}
	if (psPassportName->psChannelInterface != psPassportHandle->psChannelInterface)
	{
		DevIOLogMsg("DevioServerEventValidatePassportLog","%s != %s", pszFunction, "psChannelInterface");
		bError = TRUE;
	}
	if (psPassportName->psEquipment != psPassportHandle->psEquipment)
	{
		DevIOLogMsg("DevioServerEventValidatePassportLog","%s != %s", pszFunction, "psEquipment");
		bError = TRUE;
	}
	if (psPassportName->psEquipmentInterface != psPassportHandle->psEquipmentInterface)
	{
		DevIOLogMsg("DevioServerEventValidatePassportLog","%s != %s", pszFunction, "psEquipmentInterface");
		bError = TRUE;
	}
	if (psPassportName->ulNumBloc != psPassportHandle->ulNumBloc)
	{
		DevIOLogMsg("DevioServerEventValidatePassportLog","%s != %s", pszFunction, "usNumBloc");
		bError = TRUE;
	}
	if (psPassportName->ulNumBoard != psPassportHandle->ulNumBoard)
	{
		DevIOLogMsg("DevioServerEventValidatePassportLog","%s != %s", pszFunction, "usNumBoard");
		bError = TRUE;
	}
	if (psPassportName->ulNumChannel != psPassportHandle->ulNumChannel)
	{
		DevIOLogMsg("DevioServerEventValidatePassportLog","%s != %s", pszFunction, "usNumChannel");
		bError = TRUE;
	}
	if (psPassportName->ulNumChannelInterface != psPassportHandle->ulNumChannelInterface)
	{
		DevIOLogMsg("DevioServerEventValidatePassportLog","%s != %s", pszFunction, "usNumChannelInterface");
		bError = TRUE;
	}
	if (psPassportName->ulNumEquipment != psPassportHandle->ulNumEquipment)
	{
		DevIOLogMsg("DevioServerEventValidatePassportLog","%s != %s", pszFunction, "usNumEquipment");
		bError = TRUE;
	}
	if (psPassportName->ulNumEquipmentInterface != psPassportHandle->ulNumEquipmentInterface)
	{
		DevIOLogMsg("DevioServerEventValidatePassportLog","%s != %s", pszFunction, "usNumEquipmentInterface");
		bError = TRUE;
	}
	if (psPassportName->sMem.pVoid != psPassportHandle->sMem.pVoid)
	{
		DevIOLogMsg("DevioServerEventValidatePassportLog","%s != %s", pszFunction, "sMem");
		bError = TRUE;
	}
	if (psPassportName->sId.hObjectHandle != psPassportHandle->sId.hObjectHandle)
	{
		DevIOLogMsg("DevioServerEventValidatePassportLog","%s != %s", pszFunction, "hObjectHandle");
		bError = TRUE;
	}
	if (psPassportName->sId.usObjectType != psPassportHandle->sId.usObjectType)
	{
		DevIOLogMsg("DevioServerEventValidatePassportLog","%s != %s", pszFunction, "usObjectType");
		bError = TRUE;
	}
	if (psPassportName->sId.ulObjectNumber != psPassportHandle->sId.ulObjectNumber)
	{
		DevIOLogMsg("DevioServerEventValidatePassportLog","%s != %s", pszFunction, "usObjectNumber");
		bError = TRUE;
	}
	if (strcmp (psPassportName->sId.aucName, psPassportHandle->sId.aucName))
	{
		DevIOLogMsg("DevioServerEventValidatePassportLog","%s != %s", pszFunction, "aucName");
		bError = TRUE;
	}

	if (bError)
	{
		DevIOLogMsg("DevioServerEventValidatePassportLog","Name %s -> Handle %lu Type %u NumType %u",
					psPassportName->sId.aucName,
					psPassportName->sId.hObjectHandle,
					psPassportName->sId.usObjectType,
					psPassportName->sId.ulObjectNumber);
		DevIOLogMsg("DevioServerEventValidatePassportLog","Handle %u -> Name %s Type %lu NumType %u",
					psPassportHandle->sId.hObjectHandle,
					psPassportHandle->sId.aucName,
					psPassportHandle->sId.usObjectType,
					psPassportHandle->sId.ulObjectNumber);
	}

return (bError);
}


USHORT	DevIOServerEventValidatePassportEquipment(UCHAR aucName[],
											 PDEVIO_SRV_IOCTRL_EQUIPMENT psReqEquipment)
{
USHORT usErreur = DEVIO_OK ;
DEVIO_OBJECT_NUMBER usCmp;
_DEVIO_PASSPORT sPassportDebug;
USHORT			usErrorDebug;

	DevIOLogMsg ("DevIOServerEventValidatePassportEquipment", "Version %u -> %u",sDevIOInitialisation.usDBVersion,psReqEquipment->sHeader.sPassport.usDBVersion);

	// ED 10/11/2007
	// On considère à ce stade que la base va être modifiée => on modifie la référence de version des tables mémoires
	// qui est valide depuis le lancement du serveur .les Passports d'entités sont créés dans le contexte d'une version
	// donnée, car les pointeurs des passports pointent sur des tables qui vont pouvoir être réalouées durant 
	// l'auto découverte.
	if(sDevIOInitialisation.usDBVersion != psReqEquipment->sHeader.sPassport.usDBVersion) 
	{
		// les pointeurs du passport sont donc faux, car il y a réallocation de tables
		// pour plus de securite, travaille par nom
		usErrorDebug = DevIOGetPassport(psReqEquipment->sHeader.sPassport.sId.aucName,
										DEVIO_NO_HANDLE,
										&sPassportDebug);

		if (usErrorDebug)
		{
			DevIOLogMsg ("DevIOServerEventValidatePassportEquipment","DevIOGetPassport by Name Error");
		}

		usErreur = DevIOGetPassport(DEVIO_NO_NAME,psReqEquipment->sHeader.sPassport.sId.hObjectHandle,
							&(psReqEquipment->sHeader.sPassport));

		if (usErreur)
		{
			DevIOLogMsg ("DevIOServerEventValidatePassportEquipment","DevIOGetPassport by Handle Error");
		}

		if ((!usErrorDebug) && (!usErreur))
		{
			DevioServerEventValidatePassportLog ("DevIOServerEventValidatePassportEquipment", &sPassportDebug, &(psReqEquipment->sHeader.sPassport));
		}
	}

	// pour chaque canal, le passport des équipements connectés est mémorisés dans un tableau. On en profite pour les recaler
	// car ils vont être manipulés suite à la réception de cette requête.
	for(usCmp = 0 ; usCmp < sDevIODb[DEVIO_CHANNEL].ulNumber ; usCmp++)
	{
		if(psDevIoChannelCnx[usCmp].usNumberOfEquipementsConnected)
		{
			DevIOGetPassport(DEVIO_NO_NAME,psDevIoChannelCnx[usCmp].sPassportEquipmentFirstCnx.sId.hObjectHandle,
											&(psDevIoChannelCnx[usCmp].sPassportEquipmentFirstCnx));
		}
	}

return(usErreur);
}


USHORT	DevIOServerEventValidatePassportData(UCHAR aucName[],
											 PDEVIO_SRV_READWRITE psReqReadWrite)
{
USHORT usErreur = DEVIO_OK ;
_DEVIO_PASSPORT sPassportDebug;
USHORT			usErrorDebug;

	// ED 10/11/2007
	// On considère à ce stade que la base va être modifiée => on modifie la référence de version des tables mémoires
	// qui est valide depuis le lancement du serveur .les Passports d'entités sont créés dans le contexte d'une version
	// donnée, car les pointeurs des passports pointent sur des tables qui vont pouvoir être réalouées durant 
	// l'auto découverte.
	if(sDevIOInitialisation.usDBVersion != psReqReadWrite->sHeader.sPassport.usDBVersion) 
	{
		DevIOLogMsg ("DevIOServerEventValidatePassportData", "Version %u -> %u",sDevIOInitialisation.usDBVersion, psReqReadWrite->sHeader.sPassport.usDBVersion);

		// les pointeurs du passport sont donc faux, car il y a réallocation de tables
		// pour plus de securite, travaille par nom
		usErrorDebug = DevIOGetPassport(psReqReadWrite->sHeader.sPassport.sId.aucName,
										DEVIO_NO_HANDLE,
										&sPassportDebug);

		if (usErrorDebug)
		{
			DevIOLogMsg ("DevIOServerEventValidatePassportData","DevIOGetPassport by Name Error");
		}

		usErreur = DevIOGetPassport(DEVIO_NO_NAME,psReqReadWrite->sHeader.sPassport.sId.hObjectHandle,
							&(psReqReadWrite->sHeader.sPassport));

		if (usErreur)
		{
			DevIOLogMsg ("DevIOServerEventValidatePassportData","DevIOGetPassport by Handle Error");
		}

		if ((!usErrorDebug) && (!usErreur))
		{
			DevioServerEventValidatePassportLog ("DevIOServerEventValidatePassportData", &sPassportDebug, &(psReqReadWrite->sHeader.sPassport));
		}
	}

return(usErreur);
}

USHORT	DevIOServerEventValidatePassportDayTime(UCHAR aucName[], PDEVIO_SRV_TIME psReqTime)
{
USHORT usErreur = DEVIO_OK ;
_DEVIO_PASSPORT sPassportDebug;
USHORT			usErrorDebug;

	// ED 10/11/2007
	// On considère à ce stade que la base va être modifiée => on modifie la référence de version des tables mémoires
	// qui est valide depuis le lancement du serveur .les Passports d'entités sont créés dans le contexte d'une version
	// donnée, car les pointeurs des passports pointent sur des tables qui vont pouvoir être réalouées durant 
	// l'auto découverte.
	if(sDevIOInitialisation.usDBVersion != psReqTime->sHeader.sPassport.usDBVersion) 
	{
		// les pointeurs du passport sont donc faux, car il y a réallocation de tables
		// pour plus de securite, travaille par nom
		usErrorDebug = DevIOGetPassport(psReqTime->sHeader.sPassport.sId.aucName,
										DEVIO_NO_HANDLE,
										&sPassportDebug);

		if (usErrorDebug)
		{
			DevIOLogMsg ("DevIOServerEventValidatePassportDayTime","DevIOGetPassport by Name Error");
		}

		usErreur = DevIOGetPassport(DEVIO_NO_NAME,psReqTime->sHeader.sPassport.sId.hObjectHandle,
												&(psReqTime->sHeader.sPassport));

		if (usErreur)
		{
			DevIOLogMsg ("DevIOServerEventValidatePassportDayTime","DevIOGetPassport by Handle Error");
		}

		if ((!usErrorDebug) && (!usErreur))
		{
			DevioServerEventValidatePassportLog ("DevIOServerEventValidatePassportData", &sPassportDebug, &(psReqTime->sHeader.sPassport));
		}
	}

return(usErreur);
}

USHORT	DevIOServerEventValidatePassportFile(UCHAR aucName[], PDEVIO_SRV_FILE psReqFile)
{
USHORT usErreur = DEVIO_OK ;
_DEVIO_PASSPORT sPassportDebug;
USHORT			usErrorDebug;

	DevIOLogMsg ("DevIOServerEventValidatePassportFile", "Version %u -> %u",sDevIOInitialisation.usDBVersion,psReqFile->sHeader.sPassport.usDBVersion);
	// ED 10/11/2007
	// On considère à ce stade que la base va être modifiée => on modifie la référence de version des tables mémoires
	// qui est valide depuis le lancement du serveur .les Passports d'entités sont créés dans le contexte d'une version
	// donnée, car les pointeurs des passports pointent sur des tables qui vont pouvoir être réalouées durant 
	// l'auto découverte.
	if(sDevIOInitialisation.usDBVersion != psReqFile->sHeader.sPassport.usDBVersion) 
	{
		// les pointeurs du passport sont donc faux, car il y a réallocation de tables
		// pour plus de securite, travaille par nom
		usErrorDebug = DevIOGetPassport(psReqFile->sHeader.sPassport.sId.aucName,
										DEVIO_NO_HANDLE,
										&sPassportDebug);

		if (usErrorDebug)
		{
			DevIOLogMsg ("DevIOServerEventValidatePassportFile","DevIOGetPassport by Name Error");
		}

		usErreur = DevIOGetPassport(DEVIO_NO_NAME,psReqFile->sHeader.sPassport.sId.hObjectHandle,
												&(psReqFile->sHeader.sPassport));

		if (usErreur)
		{
			DevIOLogMsg ("DevIOServerEventValidatePassportFile","DevIOGetPassport by Handle Error");
		}

		if ((!usErrorDebug) && (!usErreur))
		{
			DevioServerEventValidatePassportLog ("DevIOServerEventValidatePassportData", &sPassportDebug, &(psReqFile->sHeader.sPassport));
		}
	}

return(usErreur);
}

USHORT	DevIOServerEventValidatePassportHistorical(UCHAR aucName[], PDEVIO_SRV_HISTORICAL psReqHisto)
{
USHORT usErreur = DEVIO_OK ;
_DEVIO_PASSPORT sPassportDebug;
USHORT			usErrorDebug;

	DevIOLogMsg ("DevIOServerEventValidatePassportHistorical", "Version %u -> %u",sDevIOInitialisation.usDBVersion,psReqHisto->sHeader.sPassport.usDBVersion);

	// ED 10/11/2007
	// On considère à ce stade que la base va être modifiée => on modifie la référence de version des tables mémoires
	// qui est valide depuis le lancement du serveur .les Passports d'entités sont créés dans le contexte d'une version
	// donnée, car les pointeurs des passports pointent sur des tables qui vont pouvoir être réalouées durant 
	// l'auto découverte.
	if(sDevIOInitialisation.usDBVersion != psReqHisto->sHeader.sPassport.usDBVersion) 
	{
		// les pointeurs du passport sont donc faux, car il y a réallocation de tables
		// pour plus de securite, travaille par nom
		usErrorDebug = DevIOGetPassport(psReqHisto->sHeader.sPassport.sId.aucName,
										DEVIO_NO_HANDLE,
										&sPassportDebug);

		if (usErrorDebug)
		{
			DevIOLogMsg ("DevIOServerEventValidatePassportHistorical","DevIOGetPassport by Name Error");
		}

		usErreur = DevIOGetPassport(DEVIO_NO_NAME,psReqHisto->sHeader.sPassport.sId.hObjectHandle,
												&(psReqHisto->sHeader.sPassport));

		if (usErreur)
		{
			DevIOLogMsg ("DevIOServerEventValidatePassportHistorical","DevIOGetPassport by Handle Error");
		}

		if ((!usErrorDebug) && (!usErreur))
		{
			DevioServerEventValidatePassportLog ("DevIOServerEventValidatePassportData", &sPassportDebug, &(psReqHisto->sHeader.sPassport));
		}
	}

return(usErreur);
}

USHORT	DevIOServerEventValidatePassportIOCtrl(UCHAR aucName[], PDEVIO_SRV_IOCTRL psReqIOCtrl)
{
USHORT usErreur = DEVIO_OK ;
_DEVIO_PASSPORT sPassportDebug;
USHORT			usErrorDebug;

	DevIOLogMsg ("DevIOServerEventValidatePassportIOCtrl", "Version %u -> %u",sDevIOInitialisation.usDBVersion,psReqIOCtrl->sHeader.sPassport.usDBVersion);

	// ED 10/11/2007
	// On considère à ce stade que la base va être modifiée => on modifie la référence de version des tables mémoires
	// qui est valide depuis le lancement du serveur .les Passports d'entités sont créés dans le contexte d'une version
	// donnée, car les pointeurs des passports pointent sur des tables qui vont pouvoir être réalouées durant 
	// l'auto découverte.
	if(sDevIOInitialisation.usDBVersion != psReqIOCtrl->sHeader.sPassport.usDBVersion) 
	{
		// les pointeurs du passport sont donc faux, car il y a réallocation de tables
		// pour plus de securite, travaille par nom
		usErrorDebug = DevIOGetPassport(psReqIOCtrl->sHeader.sPassport.sId.aucName,
										DEVIO_NO_HANDLE,
										&sPassportDebug);

		if (usErrorDebug)
		{
			DevIOLogMsg ("DevIOServerEventValidatePassportIOCtrl", "DevIOGetPassport by Name Error");
		}

		usErreur = DevIOGetPassport(DEVIO_NO_NAME,psReqIOCtrl->sHeader.sPassport.sId.hObjectHandle,
												&(psReqIOCtrl->sHeader.sPassport));

		if (usErreur)
		{
			DevIOLogMsg ("DevIOServerEventValidatePassportIOCtrl", "DevIOGetPassport by Handle Error");
		}

		if ((!usErrorDebug) && (!usErreur))
		{
			DevioServerEventValidatePassportLog ("DevIOServerEventValidatePassportData", &sPassportDebug, &(psReqIOCtrl->sHeader.sPassport));
		}
	}

return(usErreur);
}

USHORT	DevIOServerEventValidatePassportCnx(UCHAR aucName[],PDEVIO_SRV_CNX psReqCnxDcnx)
{
USHORT usErreur = DEVIO_OK ;
_DEVIO_PASSPORT sPassportDebug;
USHORT			usErrorDebug;
DEVIO_OBJECT_NUMBER usCmp;

	DevIOLogMsg ("DevIOServerEventValidatePassportCnx", "Version %u -> %u",sDevIOInitialisation.usDBVersion,psReqCnxDcnx->sHeader.sPassport.usDBVersion);

	// ED 10/11/2007
	// On considère à ce stade que la base va être modifiée => on modifie la référence de version des tables mémoires
	// qui est valide depuis le lancement du serveur .les Passports d'entités sont créés dans le contexte d'une version
	// donnée, car les pointeurs des passports pointent sur des tables qui vont pouvoir être réalouées durant 
	// l'auto découverte.
	if(sDevIOInitialisation.usDBVersion != psReqCnxDcnx->sHeader.sPassport.usDBVersion) 
	{
		// les pointeurs du passport sont donc faux, car il y a réallocation de tables
		// pour plus de securite, travaille par nom
		usErrorDebug = DevIOGetPassport(psReqCnxDcnx->sHeader.sPassport.sId.aucName,
										DEVIO_NO_HANDLE,
										&sPassportDebug);

		if (usErrorDebug)
		{
			DevIOLogMsg ("DevIOServerEventValidatePassportCnx", "DevIOGetPassport by Name Error");
		}

		usErreur = DevIOGetPassport(DEVIO_NO_NAME,psReqCnxDcnx->sHeader.sPassport.sId.hObjectHandle,
												&(psReqCnxDcnx->sHeader.sPassport));

		if (usErreur)
		{
			DevIOLogMsg ("DevIOServerEventValidatePassportCnx", "DevIOGetPassport by Handle Error");
		}

		if ((!usErrorDebug) && (!usErreur))
		{
			DevioServerEventValidatePassportLog ("DevIOServerEventValidatePassportData", &sPassportDebug, &(psReqCnxDcnx->sHeader.sPassport));
		}
	}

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


return(usErreur);
}

USHORT	DevIOServerEventValidatePassportDiscovery(UCHAR aucName[],PDEVIO_SRV_EQUIPMENT_DISCOVERY	psReqEquipmentDiscovery)
{
USHORT usErreur = DEVIO_OK ;
_DEVIO_PASSPORT sPassportDebug;
USHORT			usErrorDebug;

	DevIOLogMsg ("DevIOServerEventValidatePassportDiscovery", "Version %u -> %u",sDevIOInitialisation.usDBVersion,psReqEquipmentDiscovery->sHeader.sPassport.usDBVersion);

	// ED 10/11/2007
	// On considère à ce stade que la base va être modifiée => on modifie la référence de version des tables mémoires
	// qui est valide depuis le lancement du serveur .les Passports d'entités sont créés dans le contexte d'une version
	// donnée, car les pointeurs des passports pointent sur des tables qui vont pouvoir être réalouées durant 
	// l'auto découverte.
	if(sDevIOInitialisation.usDBVersion != psReqEquipmentDiscovery->sHeader.sPassport.usDBVersion) 
	{
		// les pointeurs du passport sont donc faux, car il y a réallocation de tables
		// pour plus de securite, travaille par nom
		usErrorDebug = DevIOGetPassport(psReqEquipmentDiscovery->sHeader.sPassport.sId.aucName,
										DEVIO_NO_HANDLE,
										&sPassportDebug);

		if (usErrorDebug)
		{
			DevIOLogMsg ("DevIOServerEventValidatePassportCnx", "DevIOGetPassport by Name Error");
		}

		usErreur = DevIOGetPassport(DEVIO_NO_NAME,psReqEquipmentDiscovery->sHeader.sPassport.sId.hObjectHandle,
												&(psReqEquipmentDiscovery->sHeader.sPassport));

		if (usErreur)
		{
			DevIOLogMsg ("DevIOServerEventValidatePassportDiscovery", "DevIOGetPassport by Handle Error");
		}

		if ((!usErrorDebug) && (!usErreur))
		{
			DevioServerEventValidatePassportLog ("DevIOServerEventValidatePassportDiscovery", &sPassportDebug, &(psReqEquipmentDiscovery->sHeader.sPassport));
		}
	}

return(usErreur);
}

USHORT	DevIOServerEventValidatePassportHistoricalRecord(UCHAR aucName[],PDEVIO_SRV_HISTORICAL_RECORD psReqHistoRecord)
{
USHORT usErreur = DEVIO_OK ;
_DEVIO_PASSPORT sPassportDebug;
USHORT			usErrorDebug;

	DevIOLogMsg ("DevIOServerEventValidatePassportHistoricalRecord", "Version %u -> %u",sDevIOInitialisation.usDBVersion,psReqHistoRecord->sHeader.sPassport.usDBVersion);

	// ED 10/11/2007
	// On considère à ce stade que la base va être modifiée => on modifie la référence de version des tables mémoires
	// qui est valide depuis le lancement du serveur .les Passports d'entités sont créés dans le contexte d'une version
	// donnée, car les pointeurs des passports pointent sur des tables qui vont pouvoir être réalouées durant 
	// l'auto découverte.
	if(sDevIOInitialisation.usDBVersion != psReqHistoRecord->sHeader.sPassport.usDBVersion) 
	{
		// les pointeurs du passport sont donc faux, car il y a réallocation de tables
		// pour plus de securite, travaille par nom
		usErrorDebug = DevIOGetPassport(psReqHistoRecord->sHeader.sPassport.sId.aucName,
										DEVIO_NO_HANDLE,
										&sPassportDebug);

		if (usErrorDebug)
		{
			DevIOLogMsg ("DevIOServerEventValidatePassportHistoricalRecord", "DevIOGetPassport by Name Error");
		}

		usErreur = DevIOGetPassport(DEVIO_NO_NAME,psReqHistoRecord->sHeader.sPassport.sId.hObjectHandle,
												&(psReqHistoRecord->sHeader.sPassport));

		if (usErreur)
		{
			DevIOLogMsg ("DevIOServerEventValidatePassportHistoricalRecord", "DevIOGetPassport by Handle Error");
		}

		if ((!usErrorDebug) && (!usErreur))
		{
			DevioServerEventValidatePassportLog ("DevIOServerEventValidatePassportData", &sPassportDebug, &(psReqHistoRecord->sHeader.sPassport));
		}
	}

return(usErreur);
}

USHORT DevIOServerEventEvent( PSZ pszSource, PDEVIO_SRV_EVENT pReqEvent )
{
USHORT usErreur = DEVIO_OK;
_DEVIO_PASSPORT sPassport;
USHORT  usCmp2 = DEVIO_UNSIGNIFIANT_S;
DEVIO_OBJECT_NUMBER usCmp = 0;
_PDEVIO_EQUIPMENT psEquipment = 0;

	for(usCmp = 0; usCmp < sDevIODb[DEVIO_EQUIPMENT].ulNumber; usCmp++)
	{
		psEquipment = &(sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usCmp]);

		if ( pReqEvent->aucEquipmentAddress[0] != 0 )
		{
			 if (_stricmp(psEquipment->aucAddress, pReqEvent->aucEquipmentAddress) == 0)
			 {
				 if ( pReqEvent->aucEquipmentCallAddress[0] != 0 )
				 {
					for (usCmp2 = 0; usCmp2 < DEVIO_MAX_CHANNEL_EQ; ++usCmp2)
					{
						if (psEquipment->ausChannelNumber[usCmp2] != 0 && psEquipment->ausChannelNumber[usCmp2] != DEVIO_UNSIGNIFIANT)
							break;
						if (strcmp( psEquipment->aucCallAddress[usCmp2], pReqEvent->aucEquipmentCallAddress ) == 0)
							break;
					}
					if (usCmp2 < DEVIO_MAX_CHANNEL_EQ && psEquipment->ausChannelNumber[usCmp2] != 0 && psEquipment->ausChannelNumber[usCmp2] != DEVIO_UNSIGNIFIANT)
						break;
				 }
				 else
				 {
					 break;
				 }
			 }
		}
		else if ( pReqEvent->aucEquipmentCallAddress[0] != 0 )
		{
			for (usCmp2 = 0; usCmp2 < DEVIO_MAX_CHANNEL_EQ; ++usCmp2)
			{
				if (psEquipment->ausChannelNumber[usCmp2] != 0 && psEquipment->ausChannelNumber[usCmp2] != DEVIO_UNSIGNIFIANT)
					break;
				if (strcmp( psEquipment->aucCallAddress[usCmp2], pReqEvent->aucEquipmentCallAddress ) == 0)
					break;
			}
			if (usCmp2 < DEVIO_MAX_CHANNEL_EQ && psEquipment->ausChannelNumber[usCmp2] != 0 && psEquipment->ausChannelNumber[usCmp2] != DEVIO_UNSIGNIFIANT)
				break;
		}
	}

	if (usCmp >= sDevIODb[DEVIO_EQUIPMENT].ulNumber)
		return DEVIO_NOT_FOUND;

	usErreur = DevIOGetPassport(DEVIO_NO_NAME,
										psEquipment->sHeader.hHandle,
										&sPassport);

	if (usErreur)
		return usErreur;

	return DevIOSendEventServerOPC(sPassport.sId.aucName,
									&sPassport,
									DEVIO_EQUIPMENT,
									pReqEvent->sTime,
									pReqEvent->usState,
									pReqEvent->usNbData,
									pReqEvent->sData);
}
