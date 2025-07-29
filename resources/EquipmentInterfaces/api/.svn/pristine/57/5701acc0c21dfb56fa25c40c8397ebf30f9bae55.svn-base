/***E0***********************************************************************
*																			*
*	TECHNILOG																*
*																			*
****E1***********************************************************************
*																			*
*	Nom du Module					: API									*
*	Nom du fichier					: DBCompil.c							*
*	Numero de version				: 1.00									*
*	Date de derniere modification	: 06/08/2007							*
*																			*
****E2***********************************************************************
*																			*
*	Description :															*
*																			*
*	Fichier des fonctions de compilation dynamique de la DB					*
*																			*
*																			*
****E3***********************************************************************
* | Date         | Ver.Rev | Auteur | Origine                             |	*
* |--------------|---------|--------|-------------------------------------|	*
* | 06/08/2007   |   0.00  |  CT    | Creation                            |	*
* |              |         |        |                                     |	*
****E4***********************************************************************
*																			*
*	Liste des fonctions du fichier :										*
*																			*
*																			*
*																			*
*																			*
*****E5*********************************************************************/



/****************************************************************************
	Liste des includes
****************************************************************************/

#define _DEVIO_API_

// includes Windows
#include <windows.h>	// windows
#include <stdlib.h>		// utilitaires
#include <stdio.h>		// entrees/sorties
#include <string.h>		// chaines
#include <io.h>			// entrees/sorties
#include <time.h>		// date/heure

#include <sys\types.h>
#include <sys\stat.h>

// includes des produits
#include "servren.h"	// APIRIC liens fonctions apiric
#include "serv.h"		// APIRIC services

#include "DevIO.h"		// DEVIO
#include "DevIoKit.h"
#include "DevIODBManagement.h"
#include "DevIO_srv.h"
#include "DevIOOPCServer.h"
#include "DevIOlangage.h"
#include "indexes.h"

extern VOID DevIOInitPointerDataBloc( DEVIO_OBJECT_NUMBER ulBlocNumber );
extern USHORT DevIOInitDefaultEqInterfaceUnit( USHORT usTypeInitialisation, DEVIO_OBJECT_NUMBER usCmp, PDEVIO_OBJECT_NUMBER pusReal, BOOL bLoad );
extern USHORT DevIOInitDefaultEqUnit( USHORT usTypeInitialisation, DEVIO_OBJECT_NUMBER usCmp, PDEVIO_OBJECT_NUMBER pusReal, BOOL bLoad );
extern USHORT DevIOInitDefaultBlocUnit( USHORT usTypeInitialisation, DEVIO_OBJECT_NUMBER usCmp, PDEVIO_OBJECT_NUMBER pusReal, BOOL bLoad );
extern USHORT DevIOInitDefaultESUnit( USHORT usTypeInitialisation, DEVIO_OBJECT_NUMBER usCmp, USHORT usTypeObject, PDEVIO_OBJECT_NUMBER pusReal, BOOL bLoad );
extern USHORT DevIOInitDefaultHistoricalUnit( USHORT usTypeInitialisation, DEVIO_OBJECT_NUMBER usCmp, PDEVIO_OBJECT_NUMBER pusReal, BOOL bLoad );
extern USHORT DevIOInitDefaultFileUnit( USHORT usTypeInitialisation, DEVIO_OBJECT_NUMBER usCmp, PDEVIO_OBJECT_NUMBER pusReal, BOOL bLoad );
extern USHORT DevIOInitDefaultDayTimeUnit( USHORT usTypeInitialisation, DEVIO_OBJECT_NUMBER usCmp, PDEVIO_OBJECT_NUMBER pusReal, BOOL bLoad );
extern USHORT DevIOInitDefaultLogicalUnit( USHORT usTypeInitialisation, DEVIO_OBJECT_NUMBER usCmp, PDEVIO_OBJECT_NUMBER pusReal, BOOL bLoad );
extern USHORT DevIOInitDefaultPhysicalUnit( USHORT usTypeInitialisation, DEVIO_OBJECT_NUMBER usCmp, PDEVIO_OBJECT_NUMBER pusReal, BOOL bLoad );
extern USHORT DevIOInitDefaultAlarmUnit( USHORT usTypeInitialisation, DEVIO_OBJECT_NUMBER usCmp, PDEVIO_OBJECT_NUMBER pusReal, BOOL bLoad );
extern USHORT DevioRedundancyRouteConfiguration (_DEVIO_PASSPORT sPassport, PVOID pvMemStruct);
extern USHORT DevioRedundancyRouteAlarmInstance(  USHORT usRid, ULONG Id );
extern VOID DevIOSendInitIncomingCall( DEVIO_OBJECT_NUMBER usNumChannel, DEVIO_OBJECT_NUMBER usNumEqInterface );
extern VOID DevIOWatchDogRefresh();

// table interne pour l'historisation des cnx/dcnx des equipements
extern _PDEVIO_CNX_HISTO psCnxHisto;

extern _DEVIO_ALARM_INSTANCE sDevioAlarmInstance;

#define DEVIO_DECREMENT_VOLUMES(ot)								\
	do {														\
		sDevIOInfoServeur.aulVolumes[DEVIO_MAX_OBJECTS] -= 1;	\
		sDevIOInfoServeur.aulVolumes[ot] -= 1;					\
		DevIOSetVolumesServerOPC(ot);							\
	} while (0)


/***F0***********************************************************************
*																			*
*	Nom Module/Sous Module : API											*
*	Nom Fonction           : DevIODBFlagPeriodicRWClient					*
*																			*
*****************************************************************************
*																			*
*	Description :															*
*																			*
*		Positionnement du client en lecture/ecriture periodique				*
*																			*
*																			*
*	Valeurs de retour :														*
*																			*
*																			*
*																			*
*																			*
*	Parametres d'appel :													*
*																			*
*																			*
*																			*
*																			*
****F1***********************************************************************
*																			*
*	Pseudo code de la fonction :											*
*																			*
*																			*
*																			*
*																			*
****F2**********************************************************************/
VOID DevIODBFlagPeriodicRWClient (PULONG64 pulClients, _PDEVIO_OBJECT_HEADER_IO psHeaderIO)
{
	// pour les entites unitaires et les BLOC (ED ? le 31/12/2007 ??)
	//if ((psHeaderIO->ulBlocNumber == DEVIO_UNSIGNIFIANT) && (psHeaderIO->ulPeriodicity > 0))
	if (psHeaderIO->ulPeriodicity > 0)
	{
		switch (psHeaderIO->usIOType)
		{
		case DEVIO_INPUT:
		case DEVIO_INPUT_OUTPUT:
			*pulClients |= DEVIO_PERIODIC_READ;


		default:
			break;
		}
	}
}


/***F0***********************************************************************
*																			*
*	Nom Module/Sous Module : API											*
*	Nom Fonction           : DevIODBCreateAutoEntityEquipment				*
*																			*
*****************************************************************************
*																			*
*	Description :															*
*																			*
*																			*
*																			*
*																			*
*	Valeurs de retour :														*
*																			*
*																			*
*																			*
*																			*
*	Parametres d'appel :													*
*																			*
*																			*
*																			*
*																			*
****F1***********************************************************************
*																			*
*	Pseudo code de la fonction :											*
*																			*
*																			*
*																			*
*																			*
****F2**********************************************************************/
USHORT DevIODBCreateAutoEntityEquipment (PSZ pszEntity, DEVIO_OBJECT_NUMBER usEquipmentID, PSZ pszName,USHORT usDefaultValue)
{
USHORT			usError = DEVIO_OK;
USHORT			usObjectType;
_PDEVIO_DATA	psDataAuto;
_DEVIO_ID		sDevIOId;

	psDataAuto = MemAlloc (sizeof(_DEVIO_DATA));

	if (psDataAuto)
	{
		memset (psDataAuto, 0, sizeof(_DEVIO_DATA));

		// valeurs par défaut et communes
		psDataAuto->sHeaderIO.ulEquipmentNumber = usEquipmentID;
		psDataAuto->sHeaderIO.ulBlocNumber = DEVIO_UNSIGNIFIANT;
		psDataAuto->sHeaderIO.ulPeriodicity = 0;
		psDataAuto->sHeader.usEvenFamilly = DEVIO_INTERNAL_EVENT;
		psDataAuto->sHeader.usStatus = DEVIO_OK;
		psDataAuto->sHeader.ulClients = psDataAuto->sHeader.ulClients | DEVIO_DEFAULT_START;
		// OPC
		psDataAuto->sHeader.ulClients = psDataAuto->sHeader.ulClients | DEVIO_OPC;
		// adresse
		strcpy (psDataAuto->sHeaderIO.aucAddress, &pszEntity[1]);

		// selon la donnee
		if ((strcmp (pszEntity, DEVIO_CNX_COMMAND)) == 0)
		{
			usObjectType = DEVIO_DATA_BOOL;
			psDataAuto->sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
			// valeurs par défaut
			psDataAuto->sDefaultValue.b = FALSE;
			psDataAuto->sPhysicalValue.b = FALSE;
			psDataAuto->sElectricalValue.b = FALSE;
			psDataAuto->sDelta.b = FALSE;
			// nom
			strcpy (psDataAuto->sHeader.aucName, pszEntity);
		}
		else if(((strcmp (pszEntity, DEVIO_CNX_STATE_IN)) == 0) ||
				((strcmp (pszEntity, DEVIO_CNX_STATE_OUT)) == 0) ||
				((strcmp (pszEntity, DEVIO_CNX_STATE)) == 0))
		{
			usObjectType = DEVIO_DATA_BOOL;
			psDataAuto->sHeaderIO.usIOType = DEVIO_INPUT;
			// valeurs par défaut
			psDataAuto->sDefaultValue.b = FALSE;
			psDataAuto->sPhysicalValue.b = FALSE;
			psDataAuto->sElectricalValue.b = FALSE;
			psDataAuto->sDelta.b = FALSE;
			// nom
			strcpy (psDataAuto->sHeader.aucName, pszEntity);
		}
		else if(strcmp (pszEntity, DEVIO_POLLING_COMMAND) == 0 )
		{
			usObjectType = DEVIO_DATA_BOOL;
			psDataAuto->sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
			// valeurs par défaut
			psDataAuto->sDefaultValue.b = usDefaultValue;
			psDataAuto->sPhysicalValue.b = usDefaultValue;
			psDataAuto->sElectricalValue.b = usDefaultValue;
			psDataAuto->sDelta.b = FALSE;
			// nom
			strcpy (psDataAuto->sHeader.aucName, pszEntity);
		}
		else if(strcmp (pszEntity, DEVIO_EQPT_IOCTRL_STATE) == 0)
				 
		{
			usObjectType = DEVIO_DATA_USHORT;
			psDataAuto->sHeaderIO.usIOType = DEVIO_INPUT;
			// valeurs par défaut
			psDataAuto->sDefaultValue.us = 0;
			psDataAuto->sPhysicalValue.us = 0;
			psDataAuto->sElectricalValue.us = 0;
			psDataAuto->sDelta.us = 0;
			// nom
			strcpy (psDataAuto->sHeader.aucName, pszEntity);
		}
		else if(strcmp (pszEntity, DEVIO_ENTITY_IOCTRL_STATE_H) == 0)
				 
		{
			usObjectType = DEVIO_DATA_USHORT;
			psDataAuto->sHeaderIO.usIOType = DEVIO_INPUT;
			// valeurs par défaut
			psDataAuto->sDefaultValue.us = 0;
			psDataAuto->sPhysicalValue.us = 0;
			psDataAuto->sElectricalValue.us = 0;
			psDataAuto->sDelta.us = 0;
			// nom
			strcpy (psDataAuto->sHeader.aucName, pszEntity);
		}
		else if (strcmp (pszEntity, DEVIO_CNX_CHANNEL) == 0)
		{
			usObjectType = DEVIO_DATA_USHORT;
			psDataAuto->sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
			// valeurs par défaut
			psDataAuto->sDefaultValue.us = DEVIO_UNSIGNIFIANT_S;
			psDataAuto->sPhysicalValue.us = DEVIO_UNSIGNIFIANT_S;
			psDataAuto->sElectricalValue.us = DEVIO_UNSIGNIFIANT_S;
			psDataAuto->sDelta.us = 0;
			// nom
			strcpy (psDataAuto->sHeader.aucName, pszEntity);
		}
		else if ((strcmp (pszEntity, DEVIO_ENTITY_IOCTRL)) == 0)
		{
			usObjectType = DEVIO_DATA_USHORT;
			psDataAuto->sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
			// valeurs par défaut
			psDataAuto->sDefaultValue.us = 0;
			psDataAuto->sPhysicalValue.us = 0;
			psDataAuto->sElectricalValue.us = 0;
			psDataAuto->sDelta.us = 0;

			if( strlen( pszName ))
			{
				// entite liee a 1 histo ou fichier
				if (strlen (pszName) <= (DEVIO_LEN_OBJECT_NAME - strlen(pszEntity) - strlen(DEVIO_ENTITY_INTERNAL_PREFIXE)))
				{
					// nom
					strcpy (psDataAuto->sHeader.aucName, DEVIO_ENTITY_INTERNAL_PREFIXE);
					strcat (psDataAuto->sHeader.aucName, pszName);
					strcat (psDataAuto->sHeader.aucName, pszEntity);
				}
				else
					usError = DEVIO_TOO_SMALL;
			}
			else
			{
				// entite liee a l'eqpt
				strcpy (psDataAuto->sHeader.aucName, pszEntity);
			}
		}
		else if(((strcmp (pszEntity, DEVIO_LOCAL_PATH)) == 0) ||
				((strcmp (pszEntity, DEVIO_REMOTE_PATH)) == 0))
		{
			// nom compose ici
			if (strlen (pszName) <= (DEVIO_LEN_OBJECT_NAME - strlen(pszEntity) - strlen(DEVIO_ENTITY_INTERNAL_PREFIXE)))
			{
				usObjectType = DEVIO_DATA_ARRAY;
				psDataAuto->sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
				// valeurs par défaut
				psDataAuto->sDefaultValue.d = 0;
				psDataAuto->sDefaultValue.sBuffer.pvData = NULL;
				psDataAuto->sDefaultValue.sBuffer.usObjectType = DEVIO_DATA_UCHAR;
				psDataAuto->sDefaultValue.sBuffer.usLength = (MAX_PATH + 1) * sizeof(UCHAR);
				psDataAuto->sDefaultValue.sBuffer.usLengthMax = (MAX_PATH + 1) * sizeof(UCHAR);
				psDataAuto->sDelta = psDataAuto->sDefaultValue;
				psDataAuto->sElectricalValue = psDataAuto->sDefaultValue;
				psDataAuto->sPhysicalValue = psDataAuto->sDefaultValue;
				// nom
				strcpy (psDataAuto->sHeader.aucName, DEVIO_ENTITY_INTERNAL_PREFIXE);
				strcat (psDataAuto->sHeader.aucName, pszName);
				strcat (psDataAuto->sHeader.aucName, pszEntity);
			}
			else
			{
				usError = DEVIO_TOO_SMALL;
			}
		}
		else if(((strcmp (pszEntity, DEVIO_EQPT_BEGIN_DATE)) == 0) ||
				((strcmp (pszEntity, DEVIO_EQPT_END_DATE)) == 0))
		{
			usObjectType = DEVIO_DATA_ULONG;
			psDataAuto->sHeaderIO.usIOType = DEVIO_OUTPUT;
			// valeurs par défaut
			psDataAuto->sDefaultValue.ul = 0;
			psDataAuto->sPhysicalValue.ul = 0;
			psDataAuto->sElectricalValue.ul = 0;
			psDataAuto->sDelta.ul = 0;
			// nom
			strcpy (psDataAuto->sHeader.aucName, pszEntity);
		}
		else if(((strcmp (pszEntity, DEVIO_HISTO_BEGIN_DATE)) == 0) ||
				((strcmp (pszEntity, DEVIO_HISTO_END_DATE)) == 0))
		{
			// nom compose ici
			if (strlen (pszName) <= (DEVIO_LEN_OBJECT_NAME - strlen(pszEntity) - strlen(DEVIO_ENTITY_INTERNAL_PREFIXE)))
			{
				usObjectType = DEVIO_DATA_ULONG;
				psDataAuto->sHeaderIO.usIOType = DEVIO_OUTPUT;
				// valeurs par défaut
				psDataAuto->sDefaultValue.ul = 0;
				psDataAuto->sPhysicalValue.ul = 0;
				psDataAuto->sElectricalValue.ul = 0;
				psDataAuto->sDelta.ul = 0;
				// nom
				strcpy (psDataAuto->sHeader.aucName, DEVIO_ENTITY_INTERNAL_PREFIXE);
				strcat (psDataAuto->sHeader.aucName, pszName);
				strcat (psDataAuto->sHeader.aucName, pszEntity);
			}
			else
			{
				usError = DEVIO_TOO_SMALL;
			}
		}
		else if( strcmp(pszEntity, DEVIO_EQPT_CHANNEL_NAME) == 0 )
		{
			
			usObjectType = DEVIO_DATA_ARRAY;
			psDataAuto->sHeaderIO.usIOType = DEVIO_INPUT;
			// valeurs par défaut
			psDataAuto->sDefaultValue.sBuffer.pvData = NULL;
			psDataAuto->sDefaultValue.sBuffer.usObjectType = DEVIO_DATA_UCHAR;
			psDataAuto->sDefaultValue.sBuffer.usLength = 0;
			psDataAuto->sDefaultValue.sBuffer.usLengthMax = (MAX_PATH + 1) * sizeof(UCHAR);
			psDataAuto->sElectricalValue = psDataAuto->sDefaultValue;
			psDataAuto->sPhysicalValue = psDataAuto->sDefaultValue;

			strcpy (psDataAuto->sHeader.aucName, pszEntity);
		
		}	
		else if(strcmp(pszEntity, DEVIO_EQPT_CHANNEL_STATE) == 0)	
		{
			usObjectType = DEVIO_DATA_USHORT;
			psDataAuto->sHeaderIO.usIOType = DEVIO_INPUT;
			// valeurs par défaut deconnecté?
			psDataAuto->sDefaultValue.us = usDefaultValue;
			psDataAuto->sPhysicalValue.us = psDataAuto->sDefaultValue.us;
			psDataAuto->sElectricalValue.us = psDataAuto->sDefaultValue.us;
			psDataAuto->sDelta.us = 0;
			// nom
			strcpy (psDataAuto->sHeader.aucName, pszEntity);
		}
		else
		{
			usError = DEVIO_BAD_CONFIG;
		}

		if (!usError)
		{
			_DEVIO_VALUE sValue;
			_DEVIO_PASSPORT sPassportInfo;
			_DEVIO_TIME sTime;
			USHORT usState = DEVIO_OK;

			memset(&sValue, 0, sizeof sValue);

			// positionnement client selon renseignements pour les donnees unitaires periodiques
			// fait par le DevIODBUpdateData
			//DevIODBFlagPeriodicRWClient (&psDataAuto->sHeader.ulClients, psDataAuto->sHeaderIO);

			// creation de la donnee
			DevIoDBCreate (psDataAuto->sHeader.aucName, usObjectType, psDataAuto, &sDevIOId);

			// DevIoDbCreate initialise les variables en mode COLD
			// Les valeurs par défaut ne sont donc pas prises en compte à la création. Il faut les initialiser après
			//  c'est à dire maintenant ...
			if(strcmp (pszEntity, DEVIO_POLLING_COMMAND) == 0 && usDefaultValue != 0)
			{
				sValue.b = usDefaultValue;

				DevIOGetPassport( "", sDevIOId.hObjectHandle, &sPassportInfo );
				DevIOGetTime(&sTime);
				DevIODbSetIo( &sPassportInfo, sValue, &usState, sTime );
			}
			else if (strcmp (pszEntity, DEVIO_CNX_CHANNEL) == 0)
			{
				sValue.us = usDefaultValue;

				DevIOGetPassport( "", sDevIOId.hObjectHandle, &sPassportInfo );
				DevIOGetTime(&sTime);
				DevIODbSetIo( &sPassportInfo, sValue, &usState, sTime );
			}
			else if(strcmp(pszEntity, DEVIO_EQPT_CHANNEL_STATE) == 0)	
			{
				sValue.us = usDefaultValue;

				DevIOGetPassport( "", sDevIOId.hObjectHandle, &sPassportInfo );
				DevIOGetTime(&sTime);
				DevIODbSetIo( &sPassportInfo, sValue, &usState, sTime );
			}
		}

		MemFree (psDataAuto);
	}
	else
	{
		usError = DEVIO_SYSTEM_ERROR;
	}

return (usError);
}


/***F0***********************************************************************
*																			*
*	Nom Module/Sous Module : API											*
*	Nom Fonction           : DevIODBUpdateBinFile							*
*																			*
*****************************************************************************
*																			*
*	Description :															*
*																			*
*		Mise à jour d'un fichier binaire par descente de la mémoire			*
*																			*
*																			*
*	Valeurs de retour :														*
*																			*
*																			*
*																			*
*																			*
*	Parametres d'appel :													*
*																			*
*																			*
*																			*
*																			*
****F1***********************************************************************
*																			*
*	Pseudo code de la fonction :											*
*																			*
*																			*
*																			*
*																			*
****F2**********************************************************************/
USHORT DevIODBUpdateBinFile (_DEVIO_PASSPORT sPassport, PVOID pvMemStruct)
{
USHORT	usError = DEVIO_OK;
CHAR	achFileName[MAX_PATH + 1] ;
ULONG	ulPartFileSize;

	if (!sDevIODb[sPassport.sId.usObjectType].bFileMapped)
	{
		if (_stricmp(sDevIODb[sPassport.sId.usObjectType].aucName, DEVIO_DB_NO_NAME) != 0)
		{
		// on ouvre le fichier
			sprintf(achFileName, "%s\\%s", sDevIOInitialisation.pszDataBase,
										sDevIODb[sPassport.sId.usObjectType].aucName);

		ulPartFileSize = 	(ULONG)(sDevIODb[sPassport.sId.usObjectType].usSizeofStruct);
			usError = DevIOUnLoadFile(achFileName,
				sPassport.sId.usObjectType,
									(PCHAR)pvMemStruct,
									ulPartFileSize,
				sPassport.sId.ulObjectNumber * sDevIODb[sPassport.sId.usObjectType].usSizeofStruct, FALSE);
	}
	}

	DevioRedundancyRouteConfiguration (sPassport, pvMemStruct);

return (usError);
}


/***F0***********************************************************************
*																			*
*	Nom Module/Sous Module : API											*
*	Nom Fonction           : DevIODBUpdate<>, DevIODBDelete<>				*
*																			*
*****************************************************************************
*																			*
*	Description :															*
*																			*
*		Mise à jour de la mémoire par copie de structure					*
*																			*
*																			*
*	Valeurs de retour :														*
*																			*
*																			*
*																			*
*																			*
*	Parametres d'appel :													*
*																			*
*																			*
*																			*
*																			*
****F1***********************************************************************
*																			*
*	Pseudo code de la fonction :											*
*																			*
*																			*
*																			*
*																			*
****F2**********************************************************************/


/****************************************************************************
	CARTES
****************************************************************************/
USHORT DevIODBUpdateBoard (_DEVIO_PASSPORT sPassport, _PDEVIO_BOARD psDBStruct)
{
USHORT					usError = DEVIO_OK;
_PDEVIO_BOARD			psMemStruct;


	psMemStruct = &sDevIODb[DEVIO_BOARD].sMem.psBoard[sPassport.sId.ulObjectNumber];

	// copie de la structure
	memcpy (psMemStruct, psDBStruct, sizeof(_DEVIO_BOARD));

	// header commun au entité
	//strcpy (psMemStruct->sHeader.aucName, sPassport.sId.aucName);
	psMemStruct->sHeader.hHandle = sPassport.sId.hObjectHandle;
	
	// pas d'extension, calback, routage: peuvent être initialisés avec les fonctions de màj associées...
	psMemStruct->sHeader.pExtension = NULL ;
	psMemStruct->sHeader.psFctCallBack = NULL ;
	psMemStruct->sHeader.psOutputLink = NULL;

	// A partir de la, entite viable dans la base
	psDevIODico[sPassport.sId.hObjectHandle].usInternalState = DEVIO_START;

	// mise à jour du fichier binaire
	// si provient de Devio Exploit, pas de pb
	//usError = DevIODBUpdateBinFile (sPassport.sId.usObjectType);
	usError = DevIODBUpdateBinFile (sPassport, psMemStruct);

	// mise à jour de la DB de DevioStudio
	// si provient de Devio Exploit, verif preallables


return (usError);
}

USHORT DevIODBDeleteBoard (_DEVIO_PASSPORT sPassport)		
{
USHORT					usError = DEVIO_BAD_CONFIG ;
_PDEVIO_BOARD			psMemStruct;


	// l'entite null ne peut pas etre supprimee
	if (sPassport.sId.ulObjectNumber != ID_NULL_ENTITY)
	{
		psMemStruct = &sDevIODb[DEVIO_BOARD].sMem.psBoard[sPassport.sId.ulObjectNumber] ;

		// suppression des abonnements OPC
		if (psMemStruct->sHeader.ulClients & DEVIO_OPC)
			DevIOUnRegisterServerOPC( psMemStruct->sHeader.aucName, &sPassport.sId );

		// Supprimer le handle dans le dico, cad mettre à vide le nom 
		psDevIODico[psMemStruct->sHeader.hHandle].aucName[0] = 0;
		DevIODicoMapRemove(sPassport.sId.aucName);

		DEVIO_DECREMENT_VOLUMES(DEVIO_BOARD);

		// effacement de la structure
		//psMemStruct->sHeader.hHandle = DEVIO_UNSIGNIFIANT_L;
		memset (psMemStruct, 0, sizeof(_DEVIO_BOARD));	

		// CT: LAFONCTION N'EST PAS COMPLETE
		// mise à jour du fichier binaire
		// si provient de Devio Exploit, pas de pb
		//usError = DevIODBUpdateBinFile (sPassport.sId.usObjectType);
		usError = DevIODBUpdateBinFile (sPassport, psMemStruct);

		// mise à jour de la DB de DevioStudio
		// si provient de Devio Exploit, verif preallables
	}
	else
	{
		usError = DEVIO_BAD_PARAMETERS;
	}


return (usError);
}



/****************************************************************************
	BLOCS
****************************************************************************/
USHORT DevIODBUpdateBlock( _DEVIO_PASSPORT sPassport, _PDEVIO_BLOC psDBStruct, USHORT usTypeInitialisation )
{
USHORT usError = DEVIO_OK;
_PDEVIO_BLOC pBloc;
DEVIO_OBJECT_NUMBER usReal = 0;
BOOL bBlockTemp = FALSE;

	pBloc = &sDevIODb[DEVIO_BLOC].sMem.psBloc[sPassport.sId.ulObjectNumber];

	// réception des éléments dans le tableau !
	// il se peut qu'il y ait déjà de la mémoire allouée si update direct
	if (pBloc->usNumberOfObjects && pBloc->psIdElt)
	{
		MemFree(pBloc->psIdElt);
		pBloc->usNumberOfObjects = 0;
		pBloc->psIdElt = NULL;
	}

	// copie de la structure
	memcpy(pBloc, psDBStruct, sizeof(_DEVIO_BLOC));

	// récupération des éléments du tableau
	if (psDBStruct->usNumberOfObjects == 1 && psDBStruct->asIdElt[0].usObjectType == DEVIO_UNSIGNIFIANT_S && psDBStruct->asIdElt[0].ulObjectNumber == DEVIO_UNSIGNIFIANT)
	{
		// en AC on recoit 2 fois l'update: pour récupérer les identifiants, puis avec tous les éléments
		// pour le 1er appel, on a besoin de rien
		pBloc->usNumberOfObjects = 0;
		pBloc->psIdElt = NULL;
		bBlockTemp = TRUE;
	}
	else if (pBloc->usNumberOfObjects)
	{
		pBloc->psIdElt = MemAlloc(pBloc->usNumberOfObjects * sizeof(_DEVIO_ELT_BLOC));
		memcpy(pBloc->psIdElt, &psDBStruct->asIdElt, pBloc->usNumberOfObjects * sizeof(_DEVIO_ELT_BLOC));
	}

	// complements de la structure
	pBloc->sHeader.hHandle = sPassport.sId.hObjectHandle;
	pBloc->sHeader.pExtension = NULL;
	pBloc->sHeader.psFctCallBack = NULL;
	pBloc->sHeader.psOutputLink = NULL;

	if (!bBlockTemp)
	{
		// positionnement client selon renseignements pour les donnees unitaires periodiques
		DevIODBFlagPeriodicRWClient(&psDBStruct->sHeader.ulClients, &psDBStruct->sHeaderIO);

	// rechainage des blocs
		DevIOInitPointerDataBloc(sPassport.sId.ulObjectNumber);
	}

	// A partir de la, entite viable dans la base
	psDevIODico[sPassport.sId.hObjectHandle].usInternalState = DEVIO_START;

	if (!bBlockTemp)
	{
	// init de la creation
		DevIOInitDefaultBlocUnit(DEVIO_START_COLD, sPassport.sId.ulObjectNumber, &usReal, FALSE);

		// mise à jour fichier binaire
		usError = DevIODBUpdateBinFile(sPassport, pBloc);
	}
	else
	{
		DevIOIndexBloc(sPassport.sId.ulObjectNumber, pBloc);
	}

return (usError);
}

// suppression de l'attachement d'une entite a un bloc
USHORT DevIODBEntityBlockDetach( _DEVIO_PASSPORT sEntityPassport )
{
USHORT usError = DEVIO_OK;
PVOID pvMemStruct;

	switch (sEntityPassport.sId.usObjectType)
	{
	case DEVIO_DATA_FILE:
		pvMemStruct = (_PDEVIO_FILE_DATA)&sDevIODb[sEntityPassport.sId.usObjectType].sMem.psFile[sEntityPassport.sId.ulObjectNumber];
		((_PDEVIO_FILE_DATA)pvMemStruct)->sHeaderIO.ulBlocNumber = DEVIO_UNSIGNIFIANT;
		break;

	case DEVIO_DATA_DAY_TIME:
		pvMemStruct = (_PDEVIO_DAY_TIME_DATA)&sDevIODb[sEntityPassport.sId.usObjectType].sMem.psDayTime[sEntityPassport.sId.ulObjectNumber];
		((_PDEVIO_DAY_TIME_DATA)pvMemStruct)->sHeaderIO.ulBlocNumber = DEVIO_UNSIGNIFIANT;
		break;

	default:
		// donnee
		pvMemStruct = (_PDEVIO_DATA)&sDevIODb[sEntityPassport.sId.usObjectType].sMem.psData[sEntityPassport.sId.ulObjectNumber];
		((_PDEVIO_DATA)pvMemStruct)->sHeaderIO.ulBlocNumber = DEVIO_UNSIGNIFIANT;
		break;
	}

	DevIOLogMsg ("DevIODBEntityBlockDetach", "Detach of entity %u type %u bloc %u",
				sEntityPassport.sId.ulObjectNumber,
				sEntityPassport.sId.usObjectType,
				sEntityPassport.ulNumBloc);

	// mise a jour du fichier binaire
	usError = DevIODBUpdateBinFile (sEntityPassport, pvMemStruct);

return (usError);
}

USHORT DevIODBDeleteBlock( _DEVIO_PASSPORT sPassport, BOOL bForced )		
{
USHORT usError = DEVIO_BAD_CONFIG;
_PDEVIO_BLOC pBloc;
DEVIO_OBJECT_NUMBER usElement;
_DEVIO_PASSPORT sEntityPassport;
CHAR pszObjectName[DEVIO_LEN_OBJECT_LONG_NAME + 1];
_DEVIO_OBJECT_HANDLE hHandle;
USHORT usEquipmentNumber = sPassport.psBloc->sHeaderIO.ulEquipmentNumber;

	pBloc = &sDevIODb[DEVIO_BLOC].sMem.psBloc[sPassport.sId.ulObjectNumber];

	// ED 05/01/2008
	DevIOStopPeriodicRW(&sPassport, DEVIO_READ, 0L);
	DevIOStopPeriodicRW(&sPassport, DEVIO_WRITE, 0L);

	// suppression des entitees du bloc
	if (bForced)
	{
		for (usElement = 0; usElement < pBloc->usNumberOfObjects; usElement++)
		{
			// lors de la suppression d'un equipement complet, ne passera pas dans ce IF
			if (!DevIONumType2Handle(pBloc->psIdElt[usElement].usObjectType, pBloc->psIdElt[usElement].ulObjectNumber, &hHandle))
			{
				pszObjectName[0] = '\0';

				if (DevIOGetPassport(pszObjectName, hHandle, &sEntityPassport) != DEVIO_NOT_FOUND)
				{
					// pas de suppression! on detache juste l'entite du bloc
					DevIODBEntityBlockDetach(sEntityPassport);
				}
			}
		}
	}

	// suppression des abonnements OPC
	if (pBloc->sHeader.ulClients & DEVIO_OPC)
		DevIOUnRegisterServerOPC(pBloc->sHeader.aucName, &sPassport.sId);

	// Supprimer le handle dans le dico, cad mettre à vide le nom 
	psDevIODico[sPassport.sId.hObjectHandle].aucName[0] = 0;
	DevIODicoMapRemove(sPassport.sId.aucName);

	DevIOIndexDeleteBloc(sPassport.sId.ulObjectNumber, usEquipmentNumber);

	DEVIO_DECREMENT_VOLUMES(DEVIO_BLOC);

	// désallocation mémoire des éléments
	if (pBloc->usNumberOfObjects)
		if (pBloc->psIdElt)
			MemFree(pBloc->psIdElt);

	// effacement structure
	memset(pBloc, 0, sizeof(_DEVIO_BLOC));

	// mise à jour fichier binaire
	usError = DevIODBUpdateBinFile(sPassport, pBloc);

return (usError);
}

USHORT DevIODBDeleteBlockElement(DEVIO_OBJECT_NUMBER usBlockNumber, USHORT usObjectType, DEVIO_OBJECT_NUMBER usObjectNumber )
{
USHORT usError = DEVIO_OK;
_PDEVIO_BLOC pBloc;
DEVIO_OBJECT_NUMBER usIndex;

	if( usBlockNumber != DEVIO_UNSIGNIFIANT )
	{
		//recherche du bloc
		pBloc = &sDevIODb[DEVIO_BLOC].sMem.psBloc[usBlockNumber];

		// recherche de l'element
		for( usIndex = 0; usIndex < pBloc->usNumberOfObjects; usIndex++ )
		{
			if(( pBloc->psIdElt[usIndex].usObjectType == usObjectType )
			&& ( pBloc->psIdElt[usIndex].ulObjectNumber == usObjectNumber ))
			{
				// supprime le pointeur lie a l'entite
				pBloc->psIdElt[usIndex].sMem.pVoid = NULL;

				// supprime l'element sans modifier le nombre d'element
				pBloc->psIdElt[usIndex].usObjectType = DEVIO_UNSIGNIFIANT_S;
				pBloc->psIdElt[usIndex].ulObjectNumber = DEVIO_UNSIGNIFIANT;

				// element mis a jour: sortie
				break;
			}
		}
	}

return( usError );
}

USHORT DevIOUnloadPseudoCode(PSZ pszEquipmentName,
						   PSZ pszVarName, PCHAR pcEquationBin, PSZ pszExtension)
{
USHORT usErreur= DEVIO_OK;
FILE *hFile;
CHAR pszRepFile[MAX_PATH];

	// ouverture du fichier pseudo code
	if(strlen(pszEquipmentName))
	{
		// ED23112005 Variables équipements : nom fichier = <equipement>!<variable>.<extension>
		sprintf(pszRepFile,"%s\\%s\\%s!%s%s",sDevIOInitialisation.pszDataBase,DEVIO_PATH_PSEUDO,
											pszEquipmentName,pszVarName,pszExtension);
	}
	else
	{
		// ED23112005 Variables non liées aux équipements <variable>.<extension>
		sprintf(pszRepFile,"%s\\%s\\%s%s",sDevIOInitialisation.pszDataBase,DEVIO_PATH_PSEUDO,
											pszVarName,pszExtension);
	}

	if (pcEquationBin != NULL)
	{
		if((hFile = fopen(pszRepFile,"w+t")) != 0)
		{
			fprintf(hFile,"%s\n",pcEquationBin);
			fclose(hFile);
		}
	}
	else
	{
		unlink(pszRepFile);
	}

return(usErreur);
}


USHORT DevioDeletePseudoCode( PSZ pszEquipment, PSZ pszVarName, PSZ pszExtension)
{
USHORT usErreur = DEVIO_OK;
CHAR achFile[MAX_PATH];

	// ED23112005 Variables équipements : nom fichier = <equipement>!<variable>.<extension>
	if( strlen( pszEquipment ))
		sprintf( achFile, "%s\\%s\\%s!%s%s", sDevIOInitialisation.pszDataBase, DEVIO_PATH_PSEUDO, pszEquipment, pszVarName, pszExtension );
	// ED23112005 Variables non liées aux équipements <variable>.<extension>
	else
		sprintf( achFile, "%s\\%s\\%s%s", sDevIOInitialisation.pszDataBase, DEVIO_PATH_PSEUDO, pszVarName, pszExtension );

	// on ne teste pas le retour du delete (le fichier n'existe pas si pas d'equation)
	if( !DeleteFile( achFile ))
		DevIOLogMsg( "DevioDeletePseudoCode", "Error delete pseudo code %s", achFile );

return( usErreur );
}

/****************************************************************************
	DONNEES
****************************************************************************/
USHORT DevIODBUpdateData (_DEVIO_PASSPORT sPassport, _PDEVIO_DATA psDBStruct, USHORT usTypeInitialisation)
{
USHORT					usError = DEVIO_OK;
_PDEVIO_DATA			psMemStruct;
DEVIO_OBJECT_NUMBER usReal = 0;

	psMemStruct = &sDevIODb[sPassport.sId.usObjectType].sMem.psData[sPassport.sId.ulObjectNumber];

	// copie de la structure
	memcpy (psMemStruct, psDBStruct, sizeof(_DEVIO_DATA));

	// header commun au entité
	//strcpy (psMemStruct->sHeader.aucName, sPassport.sId.aucName);
	psMemStruct->sHeader.hHandle = sPassport.sId.hObjectHandle;

	// pas d'extension, calback, routage: peuvent être initialisés avec les fonctions de màj associées...
	psMemStruct->sHeader.pExtension = NULL ;
	psMemStruct->sHeader.psFctCallBack = NULL ;
	psMemStruct->sHeader.psOutputLink = NULL;

	switch(psMemStruct->sHeaderIO.usIOType)
	{
		case DEVIO_INPUT:
			DevIOUnloadPseudoCode(sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[psMemStruct->sHeaderIO.ulEquipmentNumber].sHeader.aucName,
									psMemStruct->sHeader.aucName,psDBStruct->pcEquationBinElec2Phys, ".psd");
		break;
		
		case DEVIO_OUTPUT:
			DevIOUnloadPseudoCode(sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[psMemStruct->sHeaderIO.ulEquipmentNumber].sHeader.aucName,
								psMemStruct->sHeader.aucName,psDBStruct->pcEquationBinPhys2Elec, ".psd");
		break;

		case DEVIO_INPUT_OUTPUT:
			DevIOUnloadPseudoCode(sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[psMemStruct->sHeaderIO.ulEquipmentNumber].sHeader.aucName,
									psMemStruct->sHeader.aucName,psDBStruct->pcEquationBinElec2Phys, "_1.psd");
			DevIOUnloadPseudoCode(sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[psMemStruct->sHeaderIO.ulEquipmentNumber].sHeader.aucName,
									psMemStruct->sHeader.aucName,psDBStruct->pcEquationBinPhys2Elec, "_2.psd");
			break;
	}

	// positionnement client selon renseignements pour les donnees unitaires periodiques
	DevIODBFlagPeriodicRWClient (&psMemStruct->sHeader.ulClients, &psDBStruct->sHeaderIO);

	// A partir de la, entite viable dans la base
	psDevIODico[sPassport.sId.hObjectHandle].usInternalState = DEVIO_START;

	// init de la creation
	DevIOInitDefaultESUnit(usTypeInitialisation, sPassport.sId.ulObjectNumber, sPassport.sId.usObjectType, &usReal, FALSE );

	switch(sPassport.sId.usObjectType)
	{
	case DEVIO_DATA_ARRAY:
	case DEVIO_DATA_STRUCTURE:
	case DEVIO_DATA_STRING:
		// ED le 14/12/2007 : provisoire en attendant de réalouer la zone des mémoire ARRAY (cf InitArray)
		sPassport.sMem.psData->sPhysicalValue.sBuffer.pvData = sPassport.sMem.psData->sElectricalValue.sBuffer.pvData
							= MemAlloc(sPassport.sMem.psData->sPhysicalValue.sBuffer.usLengthMax) ;
		break;
	}

	// mise à jour du fichier binaire
	// si provient de Devio Exploit, pas de pb
	//usError = DevIODBUpdateBinFile (sPassport.sId.usObjectType);
	usError = DevIODBUpdateBinFile (sPassport, psMemStruct);

	// mise à jour de la DB de DevioStudio
	// si provient de Devio Exploit, verif preallables


return (usError);
}

VOID DevIODBDeleteOutputLink(USHORT usObjectType, DEVIO_OBJECT_NUMBER usObjectNumber)
{
USHORT usOutType, usInType, usNumLink;
DEVIO_OBJECT_NUMBER usInNum, usOutNum;
_PDEVIO_OBJECT_HEADER psHeaderIn, psHeaderOut;
ULONG ulCmp;
BOOL bModified = FALSE;

	for(ulCmp = 0 ; ulCmp < sDevIOOutpLink.ulNumber ; ulCmp++)
	{
		usInType = sDevIOOutpLink.psOutpLinks[ulCmp].usOriginObjectType;
		usInNum  = sDevIOOutpLink.psOutpLinks[ulCmp].ulOriginObjectNumber;
		
		usOutType = sDevIOOutpLink.psOutpLinks[ulCmp].usDestinationObjectType;
		usOutNum  = sDevIOOutpLink.psOutpLinks[ulCmp].ulDestinationObjectNumber;

		if (usInType == usObjectType && usInNum == usObjectNumber)
		{
			sDevIOOutpLink.ulNumber -= 1;
			if (ulCmp != sDevIOOutpLink.ulNumber)
			{
				sDevIOOutpLink.psOutpLinks[ulCmp] = sDevIOOutpLink.psOutpLinks[sDevIOOutpLink.ulNumber];
				ulCmp -= 1;
			}
			bModified = TRUE;
		}
		else if (usOutType == usObjectType && usOutNum == usObjectNumber)
		{
			sDevIOOutpLink.ulNumber -= 1;
			if (ulCmp != sDevIOOutpLink.ulNumber)
			{
				sDevIOOutpLink.psOutpLinks[ulCmp] = sDevIOOutpLink.psOutpLinks[sDevIOOutpLink.ulNumber];
				ulCmp -= 1;
			}
			bModified = TRUE;

			switch(usInType)
			{
			case DEVIO_DATA_LOGICAL :
				psHeaderIn = &(sDevIODb[usInType].sMem.psLogical[usInNum].sHeader);
				break;
			case DEVIO_DATA_ALARM :
				psHeaderIn = &(sDevIODb[usInType].sMem.psAlarm[usInNum].sLogical.sHeader);
				break;
			case DEVIO_DATA_PHYSICAL:
				psHeaderIn = &(sDevIODb[usInType].sMem.psPhysical[usInNum].sHeader);
				break;
			default:
				psHeaderIn = &(sDevIODb[usInType].sMem.psData[usInNum].sHeader);
				break;
			}

			if (psHeaderIn->psOutputLink)
			{
				psHeaderOut = 	&(sDevIODb[usOutType].sMem.psData[usOutNum].sHeader);

				usNumLink = psHeaderIn->psOutputLink->usNumberOfOutput;

				for (usNumLink = 0; usNumLink < psHeaderIn->psOutputLink->usNumberOfOutput; ++usNumLink)
				{
					if (psHeaderIn->psOutputLink->asOutputLink[usNumLink].hHandleOutput == psHeaderOut->hHandle)
					{
						psHeaderIn->psOutputLink->usNumberOfOutput -= 1;
						if (usNumLink != psHeaderIn->psOutputLink->usNumberOfOutput)
						{
							psHeaderIn->psOutputLink->asOutputLink[usNumLink] = psHeaderIn->psOutputLink->asOutputLink[psHeaderIn->psOutputLink->usNumberOfOutput];
							usNumLink -= 1;
						}
					}
				}
			}
		}
	}

	if (bModified)
	{
		UCHAR aucFileName[MAX_PATH + 1];

		sprintf( aucFileName, "%s\\%s", sDevIOInitialisation.pszDataBase,
										DEVIO_DB_FILE_OUTPUTLINK);

		DevIOUnLoadFile(aucFileName, 0,
						(PCHAR)sDevIOOutpLink.psOutpLinks,
						sDevIOOutpLink.ulNumber * sizeof( _DEVIO_OBJECT_LINK),
						0,
						TRUE);
	}
}

USHORT DevIODBDeleteData (_DEVIO_PASSPORT sPassport)		
{
USHORT					usError = DEVIO_BAD_CONFIG ;
_PDEVIO_DATA			psMemStruct;

	psMemStruct = &sDevIODb[sPassport.sId.usObjectType].sMem.psData[sPassport.sId.ulObjectNumber];

	DevIOStopPeriodicRW(&sPassport,DEVIO_READ,0L);

	DevIODBDeleteOutputLink(sPassport.sId.usObjectType, sPassport.sId.ulObjectNumber);

	// si l'entite appartient a un bloc: mettre a jour le bloc
	DevIODBDeleteBlockElement (psMemStruct->sHeaderIO.ulBlocNumber, sPassport.sId.usObjectType, sPassport.sId.ulObjectNumber);

	// suppression des abonnements OPC
	if (psMemStruct->sHeader.ulClients & DEVIO_OPC)
		DevIOUnRegisterServerOPC( psMemStruct->sHeader.aucName, &sPassport.sId );

	// Supprimer le handle dans le dico, cad mettre à vide le nom 
	psDevIODico[psMemStruct->sHeader.hHandle].aucName[0] = 0;
	DevIODicoMapRemove(sPassport.sId.aucName);

	DevIOIndexDeleteData(sPassport.sId.usObjectType, sPassport.sId.ulObjectNumber, psMemStruct->sHeaderIO.ulBlocNumber, psMemStruct->sHeaderIO.ulEquipmentNumber);

	DEVIO_DECREMENT_VOLUMES(sPassport.sId.usObjectType);

	// suppression eventuelle du pseudo code selon le type IO
	switch( psMemStruct->sHeaderIO.usIOType )
	{
	case DEVIO_INPUT:
		if( psMemStruct->pcEquationBinElec2Phys )
		{
			DevioDeletePseudoCode(	sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[psMemStruct->sHeaderIO.ulEquipmentNumber].sHeader.aucName,
									psMemStruct->sHeader.aucName, ".psd" );
			MemFree(psMemStruct->pcEquationBinElec2Phys);
			psMemStruct->pcEquationBinElec2Phys = 0;
		}
		break;

	case DEVIO_OUTPUT:
		if( psMemStruct->pcEquationBinPhys2Elec )
		{
			DevioDeletePseudoCode(	sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[psMemStruct->sHeaderIO.ulEquipmentNumber].sHeader.aucName,
									psMemStruct->sHeader.aucName, ".psd" );
			MemFree(psMemStruct->pcEquationBinPhys2Elec);
			psMemStruct->pcEquationBinPhys2Elec = 0;
		}
		break;

	case DEVIO_INPUT_OUTPUT:
		if( psMemStruct->pcEquationBinElec2Phys )
		{
			DevioDeletePseudoCode(	sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[psMemStruct->sHeaderIO.ulEquipmentNumber].sHeader.aucName,
									psMemStruct->sHeader.aucName, "_1.psd" );
			MemFree(psMemStruct->pcEquationBinElec2Phys);
			psMemStruct->pcEquationBinElec2Phys = 0;
		}
				
		if( psMemStruct->pcEquationBinPhys2Elec )
		{
			DevioDeletePseudoCode(	sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[psMemStruct->sHeaderIO.ulEquipmentNumber].sHeader.aucName,
									psMemStruct->sHeader.aucName, "_2.psd" );
			MemFree(psMemStruct->pcEquationBinPhys2Elec);
			psMemStruct->pcEquationBinPhys2Elec = 0;
		}
		break;
	}

	if ( psMemStruct->sHeader.psOutputLink != 0 )
		MemFree( psMemStruct->sHeader.psOutputLink );

	// effacement de la structure
	//psMemStruct->sHeader.hHandle = DEVIO_UNSIGNIFIANT_L;
	memset (psMemStruct, 0, sizeof(_DEVIO_DATA));	
	
	// mise à jour du fichier binaire
	// si provient de Devio Exploit, pas de pb
	//usError = DevIODBUpdateBinFile (sPassport.sId.usObjectType);
	usError = DevIODBUpdateBinFile(sPassport, psMemStruct);

	// mise à jour de la DB de DevioStudio
	// si provient de Devio Exploit, verif preallables


return (usError);
}


USHORT DevIODbAllocHistoLink(ULONG ulNumber, PCHAR pszDataBase)
{
	UCHAR	aucNameFile[MAX_PATH + 1];
	BOOL	bRemap = FALSE;

	sprintf(aucNameFile, "%s\\%s", pszDataBase ? pszDataBase : sDevIOInitialisation.pszDataBase, DEVIO_DB_FILE_HISTOLINK);


	if (ulNumber == 0)
	{
		if (sDevioHistoLink.psHistoLink != 0)
			UnmapViewOfFile(sDevioHistoLink.psHistoLink);
		if (sDevioHistoLink.hFileMapping != 0)
			CloseHandle(sDevioHistoLink.hFileMapping);
		if (sDevioHistoLink.hMappedFile != 0)
			CloseHandle(sDevioHistoLink.hMappedFile);

		sDevioHistoLink.hMappedFile = CreateFile(aucNameFile, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ, 0, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);

		if (sDevioHistoLink.hMappedFile == INVALID_HANDLE_VALUE)
			return DEVIO_ERROR_LOAD;

		sDevioHistoLink.ulCapacity = GetFileSize(sDevioHistoLink.hMappedFile, 0) / sizeof(_DEVIO_OBJECTHISTO_LINK);
		bRemap = TRUE;
	}
	else if (sDevioHistoLink.ulCapacity == 0)
	{
		if (sDevioHistoLink.psHistoLink != 0)
			UnmapViewOfFile(sDevioHistoLink.psHistoLink);
		if (sDevioHistoLink.hFileMapping != 0)
			CloseHandle(sDevioHistoLink.hFileMapping);
		if (sDevioHistoLink.hMappedFile != 0)
			CloseHandle(sDevioHistoLink.hMappedFile);

		sDevioHistoLink.hMappedFile = CreateFile(aucNameFile, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
		if (sDevioHistoLink.hMappedFile == INVALID_HANDLE_VALUE)
			return DEVIO_SYSTEM_ERROR;

		sDevioHistoLink.ulCapacity += 500;
		SetFilePointer(sDevioHistoLink.hMappedFile, sizeof(_DEVIO_OBJECTHISTO_LINK) * sDevioHistoLink.ulCapacity, 0, FILE_BEGIN);
		SetEndOfFile(sDevioHistoLink.hMappedFile);
		bRemap = TRUE;
	}
	else if (sDevioHistoLink.ulNumber >= sDevioHistoLink.ulCapacity)
	{
		UnmapViewOfFile(sDevioHistoLink.psHistoLink);
		CloseHandle(sDevioHistoLink.hFileMapping);
		sDevioHistoLink.ulCapacity += 500;

		SetFilePointer(sDevioHistoLink.hMappedFile, sizeof(_DEVIO_OBJECTHISTO_LINK) * sDevioHistoLink.ulCapacity, 0, FILE_BEGIN);
		SetEndOfFile(sDevioHistoLink.hMappedFile);
		bRemap = TRUE;
	}

	if (bRemap)
	{
		sDevioHistoLink.hFileMapping = CreateFileMapping(sDevioHistoLink.hMappedFile, NULL, PAGE_READWRITE, 0, sDevioHistoLink.ulCapacity * sizeof(_DEVIO_OBJECTHISTO_LINK), NULL);

		if (sDevioHistoLink.hFileMapping == 0)
			return DEVIO_ERROR_LOAD;

		SIZE_T ulSizeMapped = sDevioHistoLink.ulCapacity * sizeof(_DEVIO_OBJECTHISTO_LINK);

		sDevioHistoLink.psHistoLink = MapViewOfFile(sDevioHistoLink.hFileMapping, FILE_MAP_ALL_ACCESS, 0, 0, 0);
		if (sDevioHistoLink.psHistoLink == 0)
			return DEVIO_ERROR_LOAD;

		if (sDevioHistoLink.ulNumber == 0)
		{
			sDevioHistoLink.ulNumber = sDevioHistoLink.ulCapacity;
			while (sDevioHistoLink.ulNumber > 0)
			{
				_PDEVIO_OBJECTHISTO_LINK p = &sDevioHistoLink.psHistoLink[sDevioHistoLink.ulNumber - 1];
				if (p->usDataType != 0)
					break;
				sDevioHistoLink.ulNumber -= 1;
			}
		}
	}

	return DEVIO_OK;
}


/****************************************************************************
	LIENS HISTORIQUES
****************************************************************************/
USHORT DevIODBUpdateHistoricalLink (_DEVIO_PASSPORT sPassport, _PDEVIO_OBJECTHISTO_LINK psDBStruct)
{
USHORT						usError = DEVIO_OK;
_PDEVIO_OBJECTHISTO_LINK	psMemStruct;
UCHAR						aucFileName[MAX_PATH + 1] ;
ULONG						ulPosition;
_DEVIO_PASSPORT				sLinkHistoricalPassport;

	// ajout d'un enregistrement (pas de trous)
	// (re)alloc memoire
	usError = DevIODbAllocHistoLink(sDevioHistoLink.ulNumber + 1, 0);

	if (!usError && sDevioHistoLink.psHistoLink)
	{
		_DEVIO_PASSPORT	sDataPassport;
		_DEVIO_OBJECT_HANDLE hHandleData;
		usError = DevIONumType2Handle ( psDBStruct->usDataType,
										psDBStruct->usDataNumber,
										&hHandleData);

		if (!usError)
		{
			if (DevIOGetPassport(NULL, hHandleData, &sDataPassport) == DEVIO_OK)
			{
				if ((sDataPassport.sMem.psHeader->ulClients & DEVIO_HAS_HISTORICAL) == 0)
				{
					sDataPassport.sMem.psHeader->ulClients |= DEVIO_HAS_HISTORICAL;
				
					if ((sDataPassport.sMem.psHeader->ulClients & DEVIO_OPC) != 0)
					{
						// mettre à jour la donnée dans le server OPC
						DevIOSetDataServerOPC(sDataPassport.sId.aucName,
							&sDataPassport,
							sDataPassport.sId.usObjectType,
							sDataPassport.sMem.psData->sPhysicalValue,
							sDataPassport.sMem.psData->sHeader.usStatus,
							sDataPassport.sMem.psData->sHeader.sTime, HISTO_RECORD_TYPE_MAX, FALSE);
					}
				}
			}	
		}

		psMemStruct = &sDevioHistoLink.psHistoLink[sDevioHistoLink.ulNumber];

		// copie de la structure
		psDBStruct->ulHistoNumber = sPassport.sId.ulObjectNumber;
		memcpy (psMemStruct, psDBStruct, sizeof(_DEVIO_OBJECTHISTO_LINK));

		DevIOIndexHistoricalLink(psMemStruct);

		// mise à jour du fichier binaire
		// si provient de Devio Exploit, pas de pb
		sprintf (aucFileName, "%s\\%s", sDevIOInitialisation.pszDataBase,
										DEVIO_DB_FILE_HISTOLINK);

   		ulPosition = (ULONG)(sDevioHistoLink.ulNumber) * (ULONG)(sizeof(_DEVIO_OBJECTHISTO_LINK));

//		usError = DevIOUnLoadFile (aucFileName, (PCHAR)psMemStruct, sizeof(_DEVIO_OBJECTHISTO_LINK), ulPosition,FALSE);

		// redondance (particularite pour les link histo)
		sLinkHistoricalPassport.sId.usObjectType = DEVIO_LINK_HISTORICAL;
		sLinkHistoricalPassport.sId.hObjectHandle = sDevioHistoLink.ulNumber;
		DevioRedundancyRouteConfiguration (sLinkHistoricalPassport, psMemStruct);

		// 1 lien en plus
		sDevioHistoLink.ulNumber += 1;

		// mise à jour de la DB de DevioStudio
		// si provient de Devio Exploit, verif preallables
	}
	else
	{
		usError = DEVIO_SYSTEM_ERROR;
	}

return (usError);
}

USHORT DevIODBDeleteHistoricalLinkUnit (_PDEVIO_OBJECTHISTO_LINK psDelLink, DEVIO_OBJECT_NUMBER usHistoNumber ,ULONG ulIndex)
{
USHORT						usError = DEVIO_OK;
_PDEVIO_OBJECTHISTO_LINK	psLastLink;
_DEVIO_PASSPORT				sLinkHistoricalPassport;

	DevIOIndexDeleteHistoricalLink(psDelLink);

	// un lien en moins
	sDevioHistoLink.ulNumber--;

	// recup du dernier lien
	psLastLink = &sDevioHistoLink.psHistoLink[sDevioHistoLink.ulNumber];

	// recopie le dernier lien a la place de celui supprime pour combler le trou
	// seulement si on ne traite pas deja le dernier lien
	if (psLastLink != psDelLink)
	{
		// si ce lien doit doit aussi etre enleve, il le sera lors du prochain appel
		memcpy (psDelLink, psLastLink, sizeof(_DEVIO_OBJECTHISTO_LINK));

		// redondance (particularite pour les link histo)
		// on ne transmet pas la redondance si ce lien doit etre enleve
		// on transmettra un lien virtuel pour enlever tous les liens superflus
		if (psDelLink->ulHistoNumber != usHistoNumber)
		{
			// ce lien sera conserve
			sLinkHistoricalPassport.sId.usObjectType = DEVIO_LINK_HISTORICAL;
			sLinkHistoricalPassport.sId.hObjectHandle = ulIndex;
			DevioRedundancyRouteConfiguration (sLinkHistoricalPassport, psDelLink);
		}
	}

	memset(psLastLink, 0, sizeof(_DEVIO_OBJECTHISTO_LINK)); // Marquer comme supprimé

	return (usError);
}

USHORT DevIODBDeleteHistoricalLink (_DEVIO_PASSPORT sPassport)		
{
USHORT						usError = DEVIO_OK ;
_PDEVIO_OBJECTHISTO_LINK	psMemStruct;
ULONG						ulIndex = 0;
UCHAR						aucFileName[MAX_PATH + 1] ;
_DEVIO_PASSPORT				sLinkHistoricalPassport;
_DEVIO_OBJECTHISTO_LINK		sVirtualLinkHisto;

	// CT 07032008: il faut qu'il y ait au moins des liens pour executer le code suivant
	// (des historiques peuvent exister sans liens dedans)
	if (sDevioHistoLink.ulNumber)
	{
		while (ulIndex < sDevioHistoLink.ulNumber)
		{
			psMemStruct = &sDevioHistoLink.psHistoLink[ulIndex];

			if (psMemStruct->ulHistoNumber == sPassport.sId.ulObjectNumber)
			{
				// pas d'incrementation du ulIndex ici car
				// le dernier lien va ecraser celui a supprimer (si c'est pas le dernier)
				DevIODBDeleteHistoricalLinkUnit (psMemStruct, sPassport.sId.ulObjectNumber, ulIndex);
			}
			else
			{
				// lien suivant
				ulIndex++;
			}
		}

		// realloc memoire (inferieure ou egale, voire nulle)
		//psMemStruct = sDevioHistoLink.psHistoLink;

		// mise à jour du fichier binaire
		// si provient de Devio Exploit, pas de pb
		sprintf (aucFileName, "%s\\%s", sDevIOInitialisation.pszDataBase,
										DEVIO_DB_FILE_HISTOLINK);

		if (sDevioHistoLink.ulNumber)
		{
			// redondance (particularite pour les link histo)
			// apres suppression de liens, on a fait en sorte qu'il n'y ait pas de trous
			// les messages redondance de bouchage de trous ont ete transmis par la fonction DevIODBDeleteHistoricalLinkUnit
			// il reste a indiquer que la fin du fichier sur le secours est obsolete
			sLinkHistoricalPassport.sId.usObjectType = DEVIO_LINK_HISTORICAL;
			sLinkHistoricalPassport.sId.hObjectHandle = sDevioHistoLink.ulNumber;
			sVirtualLinkHisto.usDataType = DEVIO_UNSIGNIFIANT_S;
			sVirtualLinkHisto.usDataNumber = DEVIO_UNSIGNIFIANT;
			sVirtualLinkHisto.ulHistoNumber = DEVIO_UNSIGNIFIANT;
			DevioRedundancyRouteConfiguration (sLinkHistoricalPassport, &sVirtualLinkHisto);
		}
		else
		{
			// redondance (particularite pour les link histo)
			// apres suppression de liens, on a fait en sorte qu'il n'y ait pas de trous
			// les messages redondance de bouchage de trous ont ete transmis par la fonction DevIODBDeleteHistoricalLinkUnit
			// il reste a indiquer que la fin du fichier sur le secours est obsolete
			sLinkHistoricalPassport.sId.usObjectType = DEVIO_LINK_HISTORICAL;
			//sLinkHistoricalPassport.sId.hObjectHandle = sDevioHistoLink.ulNumber;
			// indication de la suppression du fichier pour le secours
			sLinkHistoricalPassport.sId.hObjectHandle = DEVIO_UNSIGNIFIANT;
			sVirtualLinkHisto.usDataType = DEVIO_UNSIGNIFIANT_S;
			sVirtualLinkHisto.usDataNumber = DEVIO_UNSIGNIFIANT;
			sVirtualLinkHisto.ulHistoNumber = DEVIO_UNSIGNIFIANT;
			DevioRedundancyRouteConfiguration (sLinkHistoricalPassport, &sVirtualLinkHisto);
		}


		// mise à jour de la DB de DevioStudio
		// si provient de Devio Exploit, verif preallables

	}

return (usError);
}


/****************************************************************************
	HISTORIQUES
****************************************************************************/
USHORT DevIODBUpdateHistorical (_DEVIO_PASSPORT sPassport, _PDEVIO_HISTORICAL_DATA psDBStruct, USHORT usTypeInitialisation)
{
USHORT					usError = DEVIO_OK;
_PDEVIO_HISTORICAL_DATA	psMemStruct;
DEVIO_OBJECT_NUMBER usReal = 0;

	psMemStruct = &sDevIODb[DEVIO_DATA_HISTORICAL].sMem.psHistorical[sPassport.sId.ulObjectNumber];

	// copie de la structure
	memcpy (psMemStruct, psDBStruct, sizeof(_DEVIO_HISTORICAL_DATA));

	// header commun au entité
	//strcpy (psMemStruct->sHeader.aucName, sPassport.sId.aucName);
	psMemStruct->sHeader.hHandle = sPassport.sId.hObjectHandle;
	
	// pas d'extension, calback, routage: peuvent être initialisés avec les fonctions de màj associées...
	psMemStruct->sHeader.pExtension = NULL ;
	psMemStruct->sHeader.psFctCallBack = NULL ;
	psMemStruct->sHeader.psOutputLink = NULL;

	// positionnement client selon renseignements pour les donnees unitaires periodiques
	psDBStruct->sHeaderIO.usIOType = DEVIO_INPUT; // par securite
	DevIODBFlagPeriodicRWClient (&psMemStruct->sHeader.ulClients, &psDBStruct->sHeaderIO);

	// A partir de la, entite viable dans la base
	psDevIODico[sPassport.sId.hObjectHandle].usInternalState = DEVIO_START;

	// init de la creation
	DevIOInitDefaultHistoricalUnit(usTypeInitialisation, sPassport.sId.ulObjectNumber, &usReal, FALSE );

	// creation des donnees de commande de l'historique
	if (!sDevIOInitialisation.bNoAutoCreateVar)
	{
		// ELYO: cette ligne doublone l'entite au niveau de l'equipement pour l'instant
		// au lieu de creer une entite supplementaire pour l'historique
		// a remettre lorsque le choix des entites automatique sera possible
		//DevIODBCreateAutoEntityEquipment (DEVIO_ENTITY_IOCTRL, psMemStruct->sHeaderIO.usEquipmentNumber, psMemStruct->sHeader.aucName);
		// non creation des variables suivantes pour l'instant
		//DevIODBCreateAutoEntityEquipment (DEVIO_LOCAL_PATH, psMemStruct->sHeaderIO.usEquipmentNumber, psMemStruct->sHeader.aucName);
		//DevIODBCreateAutoEntityEquipment (DEVIO_HISTO_BEGIN_DATE, psMemStruct->sHeaderIO.usEquipmentNumber, psMemStruct->sHeader.aucName);
		//DevIODBCreateAutoEntityEquipment (DEVIO_HISTO_END_DATE, psMemStruct->sHeaderIO.usEquipmentNumber, psMemStruct->sHeader.aucName);
	}

	// mise à jour du fichier binaire
	// si provient de Devio Exploit, pas de pb
	//usError = DevIODBUpdateBinFile (sPassport.sId.usObjectType);
	usError = DevIODBUpdateBinFile (sPassport, psMemStruct);

	// mise à jour de la DB de DevioStudio
	// si provient de Devio Exploit, verif preallables


return (usError);
}

USHORT DevIODBDeleteHistorical (_DEVIO_PASSPORT sPassport)		
{
USHORT					usError = DEVIO_BAD_CONFIG ;
_PDEVIO_HISTORICAL_DATA	psMemStruct;

	DevIOStopPeriodicRW(&sPassport,DEVIO_READ,0L);

	// suppression de tous les liens de l'historique
	DevIODBDeleteHistoricalLink (sPassport);

	psMemStruct = &sDevIODb[DEVIO_DATA_HISTORICAL].sMem.psHistorical[sPassport.sId.ulObjectNumber] ;

	// suppression des abonnements OPC
	if (psMemStruct->sHeader.ulClients & DEVIO_OPC)
		DevIOUnRegisterServerOPC( psMemStruct->sHeader.aucName, &sPassport.sId );

	// Supprimer le handle dans le dico, cad mettre à vide le nom 
	psDevIODico[psMemStruct->sHeader.hHandle].aucName[0] = 0;
	DevIODicoMapRemove(sPassport.sId.aucName);

	DevIOIndexDeleteHistorical(sPassport.sId.ulObjectNumber, psMemStruct->sHeaderIO.ulEquipmentNumber);

	DEVIO_DECREMENT_VOLUMES(DEVIO_DATA_HISTORICAL);

	// effacement de la structure
	//psMemStruct->sHeader.hHandle = DEVIO_UNSIGNIFIANT_L;
	memset (psMemStruct, 0, sizeof(_DEVIO_HISTORICAL_DATA));	
	
	// mise à jour du fichier binaire
	// si provient de Devio Exploit, pas de pb
	//usError = DevIODBUpdateBinFile (sPassport.sId.usObjectType);
	usError = DevIODBUpdateBinFile (sPassport, psMemStruct);

	// mise à jour de la DB de DevioStudio
	// si provient de Devio Exploit, verif preallables


return (usError);
}


/****************************************************************************
	FICHIERS
****************************************************************************/
USHORT DevIODBUpdateFile (_DEVIO_PASSPORT sPassport, _PDEVIO_FILE_DATA psDBStruct, USHORT usTypeInitialisation)
{
USHORT					usError = DEVIO_OK;
_PDEVIO_FILE_DATA		psMemStruct;
DEVIO_OBJECT_NUMBER usReal = 0;

	psMemStruct = &sDevIODb[DEVIO_DATA_FILE].sMem.psFile[sPassport.sId.ulObjectNumber];

	// copie de la structure
	memcpy (psMemStruct, psDBStruct, sizeof(_DEVIO_FILE_DATA));

	// header commun au entité
	//strcpy (psMemStruct->sHeader.aucName, sPassport.sId.aucName);
	psMemStruct->sHeader.hHandle = sPassport.sId.hObjectHandle;
	
	// pas d'extension, calback, routage: peuvent être initialisés avec les fonctions de màj associées...
	psMemStruct->sHeader.pExtension = NULL ;
	psMemStruct->sHeader.psFctCallBack = NULL ;
	psMemStruct->sHeader.psOutputLink = NULL;

	// positionnement client selon renseignements pour les donnees unitaires periodiques
	DevIODBFlagPeriodicRWClient (&psMemStruct->sHeader.ulClients, &psDBStruct->sHeaderIO);

	// A partir de la, entite viable dans la base
	psDevIODico[sPassport.sId.hObjectHandle].usInternalState = DEVIO_START;

	// init de la creation
	DevIOInitDefaultFileUnit(usTypeInitialisation, sPassport.sId.ulObjectNumber, &usReal, FALSE );

	// creation des donnees de commande du fichier
	if (!sDevIOInitialisation.bNoAutoCreateVar)
	{
		// ELYO: cette ligne doublone l'entite au niveau de l'equipement pour l'instant
		// au lieu de creer une entite supplementaire pour le fichier
		// a remettre lorsque le choix des entites automatique sera possible
		//DevIODBCreateAutoEntityEquipment (DEVIO_ENTITY_IOCTRL, psMemStruct->sHeaderIO.usEquipmentNumber, psMemStruct->sHeader.aucName);
		// non creation des variables suivantes pour l'instant
		//DevIODBCreateAutoEntityEquipment (DEVIO_LOCAL_PATH, psMemStruct->sHeaderIO.usEquipmentNumber, psMemStruct->sHeader.aucName);
		//DevIODBCreateAutoEntityEquipment (DEVIO_REMOTE_PATH, psMemStruct->sHeaderIO.usEquipmentNumber, psMemStruct->sHeader.aucName);
	}

	// mise à jour du fichier binaire
	// si provient de Devio Exploit, pas de pb
	//usError = DevIODBUpdateBinFile (sPassport.sId.usObjectType);
	usError = DevIODBUpdateBinFile (sPassport, psMemStruct);

	// mise à jour de la DB de DevioStudio
	// si provient de Devio Exploit, verif preallables


return (usError);
}

USHORT DevIODBDeleteFile (_DEVIO_PASSPORT sPassport)		
{
USHORT					usError = DEVIO_BAD_CONFIG ;
_PDEVIO_FILE_DATA		psMemStruct;


	psMemStruct = &sDevIODb[DEVIO_DATA_FILE].sMem.psFile[sPassport.sId.ulObjectNumber] ;

	DevIOStopPeriodicRW(&sPassport,DEVIO_READ,0L);

	// si l'entite appartient a un bloc: mettre a jour le bloc
	DevIODBDeleteBlockElement (psMemStruct->sHeaderIO.ulBlocNumber, sPassport.sId.usObjectType, sPassport.sId.ulObjectNumber);

	// suppression des abonnements OPC
	if (psMemStruct->sHeader.ulClients & DEVIO_OPC)
		DevIOUnRegisterServerOPC( psMemStruct->sHeader.aucName, &sPassport.sId );

	// Supprimer le handle dans le dico, cad mettre à vide le nom 
	psDevIODico[psMemStruct->sHeader.hHandle].aucName[0] = 0;
	DevIODicoMapRemove(sPassport.sId.aucName);

	DevIOIndexDeleteData(DEVIO_DATA_FILE, sPassport.sId.ulObjectNumber, psMemStruct->sHeaderIO.ulBlocNumber, psMemStruct->sHeaderIO.ulEquipmentNumber);

	DEVIO_DECREMENT_VOLUMES(DEVIO_DATA_FILE);

	// effacement de la structure
	//psMemStruct->sHeader.hHandle = DEVIO_UNSIGNIFIANT_L;
	memset (psMemStruct, 0, sizeof(_DEVIO_FILE_DATA));	
	
	// mise à jour du fichier binaire
	// si provient de Devio Exploit, pas de pb
	//usError = DevIODBUpdateBinFile (sPassport.sId.usObjectType);
	usError = DevIODBUpdateBinFile (sPassport, psMemStruct);

	// mise à jour de la DB de DevioStudio
	// si provient de Devio Exploit, verif preallables


return (usError);
}


/****************************************************************************
	DATATION
****************************************************************************/
USHORT DevIODBUpdateDayTime (_DEVIO_PASSPORT sPassport, _PDEVIO_DAY_TIME_DATA psDBStruct, USHORT usTypeInitialisation)
{
USHORT					usError = DEVIO_OK;
_PDEVIO_DAY_TIME_DATA	psMemStruct;
DEVIO_OBJECT_NUMBER usReal = 0;

	psMemStruct = &sDevIODb[DEVIO_DATA_DAY_TIME].sMem.psDayTime[sPassport.sId.ulObjectNumber];

	// copie de la structure
	memcpy (psMemStruct, psDBStruct, sizeof(_DEVIO_DAY_TIME_DATA));

	// header commun au entité
	//strcpy (psMemStruct->sHeader.aucName, sPassport.sId.aucName);
	psMemStruct->sHeader.hHandle = sPassport.sId.hObjectHandle;
	
	// pas d'extension, calback, routage: peuvent être initialisés avec les fonctions de màj associées...
	psMemStruct->sHeader.pExtension = NULL ;
	psMemStruct->sHeader.psFctCallBack = NULL ;
	psMemStruct->sHeader.psOutputLink = NULL;

	// positionnement client selon renseignements pour les donnees unitaires periodiques
	DevIODBFlagPeriodicRWClient (&psMemStruct->sHeader.ulClients, &psDBStruct->sHeaderIO);

	// A partir de la, entite viable dans la base
	psDevIODico[sPassport.sId.hObjectHandle].usInternalState = DEVIO_START;

	// init de la creation
	DevIOInitDefaultDayTimeUnit(usTypeInitialisation, sPassport.sId.ulObjectNumber, &usReal, FALSE );

	// mise à jour du fichier binaire
	// si provient de Devio Exploit, pas de pb
	//usError = DevIODBUpdateBinFile (sPassport.sId.usObjectType);
	usError = DevIODBUpdateBinFile (sPassport, psMemStruct);

	// mise à jour de la DB de DevioStudio
	// si provient de Devio Exploit, verif preallables


return (usError);
}

USHORT DevIODBDeleteDayTime (_DEVIO_PASSPORT sPassport)		
{
USHORT					usError = DEVIO_BAD_CONFIG ;
_PDEVIO_DAY_TIME_DATA	psMemStruct;


	psMemStruct = &sDevIODb[DEVIO_DATA_DAY_TIME].sMem.psDayTime[sPassport.sId.ulObjectNumber] ;

	DevIOStopPeriodicRW(&sPassport,DEVIO_READ,0L);

	// si l'entite appartient a un bloc: mettre a jour le bloc
	DevIODBDeleteBlockElement (psMemStruct->sHeaderIO.ulBlocNumber, sPassport.sId.usObjectType, sPassport.sId.ulObjectNumber);

	// suppression des abonnements OPC
	if (psMemStruct->sHeader.ulClients & DEVIO_OPC)
		DevIOUnRegisterServerOPC( psMemStruct->sHeader.aucName, &sPassport.sId );

	// Supprimer le handle dans le dico, cad mettre à vide le nom 
	psDevIODico[psMemStruct->sHeader.hHandle].aucName[0] = 0;
	DevIODicoMapRemove(sPassport.sId.aucName);

	DevIOIndexDeleteData(DEVIO_DATA_DAY_TIME, sPassport.sId.ulObjectNumber, psMemStruct->sHeaderIO.ulBlocNumber, psMemStruct->sHeaderIO.ulEquipmentNumber);

	DEVIO_DECREMENT_VOLUMES(DEVIO_DATA_DAY_TIME);

	// effacement de la structure
	//psMemStruct->sHeader.hHandle = DEVIO_UNSIGNIFIANT_L;
	memset (psMemStruct, 0, sizeof(_DEVIO_DAY_TIME_DATA));	
	
	// mise à jour du fichier binaire
	// si provient de Devio Exploit, pas de pb
	//usError = DevIODBUpdateBinFile (sPassport.sId.usObjectType);
	usError = DevIODBUpdateBinFile (sPassport, psMemStruct);

	// mise à jour de la DB de DevioStudio
	// si provient de Devio Exploit, verif preallables


return (usError);
}

/****************************************************************************
	EQUATION LINK
****************************************************************************/
USHORT DevIODBUpdateEquationLink (_DEVIO_PASSPORT sDestiPassport, _DEVIO_PASSPORT sOriPassport)
{
	USHORT usError = DEVIO_OK;
	ULONG  ulInd;
	CHAR   achFileName[MAX_PATH + 1] ;

	sprintf(achFileName,"%s\\%s", 
		    sDevIOInitialisation.pszDataBase ,DEVIO_DB_FILE_EQLINK);

	// Ajout du lien s'il n'existe pas déjà
	for(ulInd=0; ulInd<sDevIOEquationLink.ulNumber; ulInd++)
	{
		if (sDevIOEquationLink.psEquationLink[ulInd].hDestinationObjectHandle 
			        == sDestiPassport.sId.hObjectHandle &&
			sDevIOEquationLink.psEquationLink[ulInd].hOriginObjectHandle
			        == sOriPassport.sId.hObjectHandle)
		{
			// Le lien existe déjà (par handle)
			break;
		}
	}

	
	if (ulInd == sDevIOEquationLink.ulNumber)
	{
		// Le lien est bien nouveau on cherche un "trou"
		for(ulInd=0; ulInd<sDevIOEquationLink.ulNumber; ulInd++)
		{
			if (sDevIOEquationLink.psEquationLink[ulInd].hDestinationObjectHandle 
						== DEVIO_NO_HANDLE ||
				sDevIOEquationLink.psEquationLink[ulInd].hOriginObjectHandle
						== DEVIO_NO_HANDLE)
				// C'est un "trou"
				break;
		}

		if (ulInd == sDevIOEquationLink.ulNumber)
		{
			// pas de trou : il faut réallouer
			sDevIOEquationLink.psEquationLink = MemRealloc(sDevIOEquationLink.psEquationLink,
														   sizeof(_DEVIO_OBJECT_LINK2)*(sDevIOEquationLink.ulNumber+1));
			if (sDevIOEquationLink.psEquationLink)
				sDevIOEquationLink.ulNumber++;
			else
				usError = DEVIO_SYSTEM_ERROR;
		}
	}

	if (!usError)
	{
		sDevIOEquationLink.psEquationLink[ulInd].hDestinationObjectHandle = sDestiPassport.sId.hObjectHandle;
		sDevIOEquationLink.psEquationLink[ulInd].ulDestinationObjectNumber = sDestiPassport.sId.ulObjectNumber;
		sDevIOEquationLink.psEquationLink[ulInd].usDestinationObjectType = sDestiPassport.sId.usObjectType;
		sDevIOEquationLink.psEquationLink[ulInd].hOriginObjectHandle = sOriPassport.sId.hObjectHandle;
		sDevIOEquationLink.psEquationLink[ulInd].ulOriginObjectNumber = sOriPassport.sId.ulObjectNumber;
		sDevIOEquationLink.psEquationLink[ulInd].usOriginObjectType = sOriPassport.sId.usObjectType;
   		
		usError = DevIOUnLoadFile ( achFileName, 0,
									(PCHAR)&sDevIOEquationLink.psEquationLink[ulInd],
									sizeof(_DEVIO_OBJECT_LINK2),
									ulInd * sizeof(_DEVIO_OBJECT_LINK2),FALSE);
	}

	return usError;
}

USHORT DevIODBDeleteEquationLink (_DEVIO_ID sId)
{
	USHORT usError = DEVIO_OK;
	ULONG  ulInd;
	CHAR   achFileName[MAX_PATH + 1] ;

	sprintf(achFileName,"%s\\%s", 
		    sDevIOInitialisation.pszDataBase ,DEVIO_DB_FILE_EQLINK);

	// Il faut supprimer tous les liens d'équations où l'entité est destinatrice
	// ou origine
	for(ulInd=0; ulInd<sDevIOEquationLink.ulNumber; ulInd++)
	{
		if (sDevIOEquationLink.psEquationLink[ulInd].hDestinationObjectHandle 
			        == sId.hObjectHandle ||
			sDevIOEquationLink.psEquationLink[ulInd].hOriginObjectHandle
			        == sId.hObjectHandle)
		{
			sDevIOEquationLink.psEquationLink[ulInd].hDestinationObjectHandle = DEVIO_NO_HANDLE;
			sDevIOEquationLink.psEquationLink[ulInd].ulDestinationObjectNumber = DEVIO_UNSIGNIFIANT;
			sDevIOEquationLink.psEquationLink[ulInd].hOriginObjectHandle = DEVIO_NO_HANDLE;
			sDevIOEquationLink.psEquationLink[ulInd].ulOriginObjectNumber = DEVIO_UNSIGNIFIANT;

			usError = DevIOUnLoadFile ( achFileName, 0,
										(PCHAR)&sDevIOEquationLink.psEquationLink[ulInd],
										sizeof(_DEVIO_OBJECT_LINK2),
										ulInd * sizeof(_DEVIO_OBJECT_LINK2),FALSE);
		}
	}

	return usError;
}


/****************************************************************************
	VARIABLES LOGIQUES
****************************************************************************/
USHORT DevIODBUpdateVarLogical(_PDEVIO_PASSPORT psPassport, _PDEVIO_LOGICAL_DATA psDBStruct, USHORT usTypeInitialisation)
{
USHORT					usError = DEVIO_OK;
_PDEVIO_LOGICAL_DATA	psMemStruct;
DEVIO_OBJECT_NUMBER usReal = 0;
PCHAR pContinuation = 0;
_DEVIO_OBJECT_HANDLE handle;
_DEVIO_PASSPORT sSourcePassport;

	psMemStruct = &sDevIODb[psPassport->sId.usObjectType].sMem.psLogical[psPassport->sId.ulObjectNumber];

	// copie de la structure
	*psMemStruct = *psDBStruct;

	// header commun au entité
	//strcpy (psMemStruct->sHeader.aucName, sPassport.sId.aucName);
	psMemStruct->sHeader.hHandle = psPassport->sId.hObjectHandle;

	// pas d'extension, calback, routage: peuvent être initialisés avec les fonctions de màj associées...
	psMemStruct->sHeader.pExtension = NULL ;
	psMemStruct->sHeader.psFctCallBack = NULL ;
	psMemStruct->sHeader.psOutputLink = NULL;

	DevIOUnloadPseudoCode(sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[psMemStruct->ulEquipmentNumber].sHeader.aucName,
							psMemStruct->sHeader.aucName, psDBStruct->pcEquationBin, ".psd");

	// A partir de la, entite viable dans la base
	psDevIODico[psPassport->sId.hObjectHandle].usInternalState = DEVIO_START;

	// init de la creation
	DevIOInitDefaultLogicalUnit(usTypeInitialisation, psPassport->sId.ulObjectNumber, &usReal, FALSE );

	// mise à jour du fichier binaire
	// si provient de Devio Exploit, pas de pb
	//usError = DevIODBUpdateBinFile (sPassport.sId.usObjectType);
	usError = DevIODBUpdateBinFile (*psPassport, psMemStruct);

	// Mise à jour de la table des liens d'équations
	while (!usError && ItpFindHandle(&handle, psDBStruct->pcEquationBin, &pContinuation))
	{
		usError = DevIOGetPassport(NULL, handle, &sSourcePassport);
		if (!usError)
			usError = DevIODBUpdateEquationLink(*psPassport, sSourcePassport);
		if (!usError)
			sSourcePassport.sMem.psHeader->ulClients |= DEVIO_LANGUAGE;
	}

	// mise à jour de la DB de DevioStudio
	// si provient de Devio Exploit, verif preallables


return (usError);
}

USHORT DevIODBDeleteVarLogical (_PDEVIO_PASSPORT psPassport)
{
USHORT					usError = DEVIO_BAD_CONFIG ;
_PDEVIO_LOGICAL_DATA	psMemStruct;

	psMemStruct = &sDevIODb[psPassport->sId.usObjectType].sMem.psLogical[psPassport->sId.ulObjectNumber];

	// suppression des abonnements OPC
	if (psMemStruct->sHeader.ulClients & DEVIO_OPC)
		DevIOUnRegisterServerOPC( psMemStruct->sHeader.aucName, &psPassport->sId );

	// Supprimer le handle dans le dico, cad mettre à vide le nom 
	psDevIODico[psMemStruct->sHeader.hHandle].aucName[0] = 0;
	DevIODicoMapRemove(psPassport->sId.aucName);

	DEVIO_DECREMENT_VOLUMES(psPassport->sId.usObjectType);

	// suppression eventuelle du pseudo code 
	if( psMemStruct->pcEquationBin )
	{
		DevioDeletePseudoCode(	sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[psMemStruct->ulEquipmentNumber].sHeader.aucName,
								psMemStruct->sHeader.aucName, ".psd" );
		MemFree(psMemStruct->pcEquationBin);
		psMemStruct->pcEquationBin = 0;
	}

	// effacement de la structure
	//psMemStruct->sHeader.hHandle = DEVIO_UNSIGNIFIANT_L;
	memset (psMemStruct, 0, sizeof(_DEVIO_LOGICAL_DATA));	

	// Suppression des liens d'équations
	DevIODBDeleteEquationLink(psPassport->sId);

	// mise à jour du fichier binaire
	// si provient de Devio Exploit, pas de pb
	//usError = DevIODBUpdateBinFile (psPassport->sId.usObjectType);
	usError = DevIODBUpdateBinFile (*psPassport, psMemStruct);

	// mise à jour de la DB de DevioStudio
	// si provient de Devio Exploit, verif preallables


return (usError);
}


/****************************************************************************
	VARIABLES LOGIQUES
****************************************************************************/
USHORT DevIODBUpdateVarPhysical(_PDEVIO_PASSPORT psPassport, _PDEVIO_PHYSICAL_DATA psDBStruct, USHORT usTypeInitialisation)
{
USHORT					usError = DEVIO_OK;
_PDEVIO_PHYSICAL_DATA	psMemStruct;
DEVIO_OBJECT_NUMBER usReal = 0;
PCHAR pContinuation = 0;
_DEVIO_OBJECT_HANDLE handle;
_DEVIO_PASSPORT sSourcePassport;

	psMemStruct = &sDevIODb[psPassport->sId.usObjectType].sMem.psPhysical[psPassport->sId.ulObjectNumber];

	// copie de la structure
	*psMemStruct = *psDBStruct;

	// header commun au entité
	//strcpy (psMemStruct->sHeader.aucName, sPassport.sId.aucName);
	psMemStruct->sHeader.hHandle = psPassport->sId.hObjectHandle;

	// pas d'extension, calback, routage: peuvent être initialisés avec les fonctions de màj associées...
	psMemStruct->sHeader.pExtension = NULL ;
	psMemStruct->sHeader.psFctCallBack = NULL ;
	psMemStruct->sHeader.psOutputLink = NULL;

	DevIOUnloadPseudoCode(sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[psMemStruct->ulEquipmentNumber].sHeader.aucName,
							psMemStruct->sHeader.aucName, psDBStruct->pcEquationBin, ".psd");

	// A partir de la, entite viable dans la base
	psDevIODico[psPassport->sId.hObjectHandle].usInternalState = DEVIO_START;

	// init de la creation
	DevIOInitDefaultPhysicalUnit( usTypeInitialisation, psPassport->sId.ulObjectNumber, &usReal, FALSE );

	// mise à jour du fichier binaire
	// si provient de Devio Exploit, pas de pb
	//usError = DevIODBUpdateBinFile (sPassport.sId.usObjectType);
	usError = DevIODBUpdateBinFile (*psPassport, psMemStruct);

	// Mise à jour de la table des liens d'équations
	while (!usError && ItpFindHandle(&handle, psDBStruct->pcEquationBin, &pContinuation))
	{
		usError = DevIOGetPassport(NULL, handle, &sSourcePassport);
		if (!usError)
			usError = DevIODBUpdateEquationLink(*psPassport, sSourcePassport);
		if (!usError)
			sSourcePassport.sMem.psHeader->ulClients |= DEVIO_LANGUAGE;
	}

	// mise à jour de la DB de DevioStudio
	// si provient de Devio Exploit, verif prealables


return (usError);
}

USHORT DevIODBDeleteVarPhysical (_PDEVIO_PASSPORT psPassport)
{
USHORT					usError = DEVIO_BAD_CONFIG ;
_PDEVIO_PHYSICAL_DATA	psMemStruct;

	psMemStruct = &sDevIODb[psPassport->sId.usObjectType].sMem.psPhysical[psPassport->sId.ulObjectNumber];

	// suppression des abonnements OPC
	if (psMemStruct->sHeader.ulClients & DEVIO_OPC)
		DevIOUnRegisterServerOPC( psMemStruct->sHeader.aucName, &psPassport->sId );

	// Supprimer le handle dans le dico, cad mettre à vide le nom 
	psDevIODico[psMemStruct->sHeader.hHandle].aucName[0] = 0;
	DevIODicoMapRemove(psPassport->sId.aucName);

	DEVIO_DECREMENT_VOLUMES(psPassport->sId.usObjectType);

	// suppression eventuelle du pseudo code 
	if( psMemStruct->pcEquationBin )
	{
		DevioDeletePseudoCode(	sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[psMemStruct->ulEquipmentNumber].sHeader.aucName,
								psMemStruct->sHeader.aucName, ".psd" );
		MemFree(psMemStruct->pcEquationBin);
		psMemStruct->pcEquationBin = 0;
	}

	// effacement de la structure
	//psMemStruct->sHeader.hHandle = DEVIO_UNSIGNIFIANT_L;
	memset (psMemStruct, 0, sizeof(_DEVIO_PHYSICAL_DATA));	

	// Suppression des liens d'équations
	DevIODBDeleteEquationLink(psPassport->sId);

	// mise à jour du fichier binaire
	// si provient de Devio Exploit, pas de pb
	//usError = DevIODBUpdateBinFile (psPassport->sId.usObjectType);
	usError = DevIODBUpdateBinFile (*psPassport, psMemStruct);

	// mise à jour de la DB de DevioStudio
	// si provient de Devio Exploit, verif preallables


return (usError);
}


/****************************************************************************
	VARIABLES ALARMES
****************************************************************************/
USHORT DevIOUpdateVarAlarmInstance( _DEVIO_PASSPORT sPassport )
{
USHORT usError = DEVIO_OK;
BOOL bReset = FALSE;
CHAR achFileName[MAX_PATH + 1];
ULONG ulIndex;

	if( sDevioAlarmInstance.psInstance )
	{	
		sprintf( achFileName, "%s\\%s", sDevIOInitialisation.pszDataBase, DEVIO_DB_FILE_DATA_ALARM_INSTANCE );

		if( sPassport.sId.ulObjectNumber < sDevIODb[DEVIO_DATA_ALARM].ulNumber )
		{
			// si dernier indice dans la table alarme (le nombre total a déjà été augmenté dans le cas de l'ajout !)
			// voir comment est l'instance à cet indice: allouée ou non, parametrée (instance multiple) ou libre (trou)
			if(( sPassport.sId.ulObjectNumber + 1 ) == sDevIODb[DEVIO_DATA_ALARM].ulNumber )
			{
				if( sDevIODb[DEVIO_DATA_ALARM].ulNumber <= sDevioAlarmInstance.ulNumber )
				{
					// l'instance à l'indice est allouée, mais peut on l'utiliser (trou) ?
					if( sDevioAlarmInstance.psInstance[sPassport.sId.ulObjectNumber].usNumAlarm == sPassport.sId.ulObjectNumber )
					{
						// dernière alarme reconfigurée
						// reset de l'instance
						bReset = TRUE;
					}
					else
					{
						// nouvelle alarme: où insérer l'instance 0 de l'alarme
						if( sDevioAlarmInstance.psInstance[sPassport.sId.ulObjectNumber].usNumInstance != 0 )
						{
							// présence d'instances multiples: faire un décallage en mémoire pour l'insertion
							for( ulIndex = sPassport.sId.ulObjectNumber + 1; ulIndex < sDevioAlarmInstance.ulNumber; ulIndex++ )
							{
								if( sDevioAlarmInstance.psInstance[ulIndex].usNumInstance == 0 )
									break; // trou trouvé
							}

							if( ulIndex >= sDevioAlarmInstance.ulNumber )
							{
								// pas de trou: ajout de memoire pour recopier l'instance
								//sDevioAlarmInstance.ulNumber++;
								sDevioAlarmInstance.psInstance = MemRealloc( sDevioAlarmInstance.psInstance,
																			 ( sDevioAlarmInstance.ulNumber + 1 ) * sizeof( _DEVIO_ALARM_DATA_INSTANCE ));

								memmove( &sDevioAlarmInstance.psInstance[sDevioAlarmInstance.ulNumber],
										&sDevioAlarmInstance.psInstance[sPassport.sId.ulObjectNumber],
										sizeof( _DEVIO_ALARM_DATA_INSTANCE ));

 								DevIOUnLoadFile( achFileName, 0,
												 (PCHAR)(&sDevioAlarmInstance.psInstance[sDevioAlarmInstance.ulNumber]),
												 sizeof( _DEVIO_ALARM_DATA_INSTANCE ),
												 sDevioAlarmInstance.ulNumber * sizeof( _DEVIO_ALARM_DATA_INSTANCE ),
												 FALSE );
								
								// routage RD
								DevioRedundancyRouteAlarmInstance( DEVIO_RID_RD_ENTITY, sDevioAlarmInstance.ulNumber );

								sDevioAlarmInstance.ulNumber++;
							}
							else
							{
								memmove( &sDevioAlarmInstance.psInstance[ulIndex],
										&sDevioAlarmInstance.psInstance[sPassport.sId.ulObjectNumber],
										sizeof( _DEVIO_ALARM_DATA_INSTANCE ));

 								DevIOUnLoadFile( achFileName, 0,
												 (PCHAR)(&sDevioAlarmInstance.psInstance[ulIndex]),
												 sizeof( _DEVIO_ALARM_DATA_INSTANCE ),
												 ulIndex * sizeof( _DEVIO_ALARM_DATA_INSTANCE ),
												 FALSE );

								// routage RD
								DevioRedundancyRouteAlarmInstance( DEVIO_RID_RD_ENTITY, ulIndex );
							}

							// reset de l'instance
							bReset = TRUE;

						}
						else
						{
							// présence d'un trou
							// reset de l'instance
							bReset = TRUE;
						}
					}
				}
				else
				{
					// cas de l'ajout d'une alarme en bout de table et il n'y a pas d'instances multiples parametrées
					sDevioAlarmInstance.ulNumber++;
					sDevioAlarmInstance.psInstance = MemRealloc( sDevioAlarmInstance.psInstance, sDevioAlarmInstance.ulNumber * sizeof( _DEVIO_ALARM_DATA_INSTANCE ));

					// reset de l'instance
					bReset = TRUE;
				}
			}
			else
			{
				// reset de l'instance
				bReset = TRUE;
			}
		}
	}
	else
	{
		if(( sDevioAlarmInstance.ulNumber == 0 ) && ( sPassport.sId.ulObjectNumber == 0 ))
		{
			// aucune alarme n'existait avant cette 1ere
			sDevioAlarmInstance.ulNumber++;
			sDevioAlarmInstance.psInstance = MemAlloc( sDevioAlarmInstance.ulNumber * sizeof( _DEVIO_ALARM_DATA_INSTANCE ));

			// reset de l'instance
			bReset = TRUE;
		}
		else
			usError = DEVIO_SYSTEM_ERROR;
	}
	
	if( bReset )
	{
		memset( &sDevioAlarmInstance.psInstance[sPassport.sId.ulObjectNumber], 0, sizeof( _DEVIO_ALARM_DATA_INSTANCE ));
		sDevioAlarmInstance.psInstance[sPassport.sId.ulObjectNumber].usNumAlarm = sPassport.sId.ulObjectNumber;

		// ecriture fichier binaire
 		DevIOUnLoadFile( achFileName, 0,
						 (PCHAR)(&sDevioAlarmInstance.psInstance[sPassport.sId.ulObjectNumber]),
						 sizeof( _DEVIO_ALARM_DATA_INSTANCE ),
						 sPassport.sId.ulObjectNumber * sizeof( _DEVIO_ALARM_DATA_INSTANCE ),
						 FALSE );

		// routage RD
		DevioRedundancyRouteAlarmInstance( DEVIO_RID_RD_ENTITY, sPassport.sId.ulObjectNumber );
	}

return( usError );
}

USHORT DevIODBDeleteVarAlarmInstance( _DEVIO_PASSPORT sPassport )		
{
USHORT usError = DEVIO_OK;
ULONG ulIndex;
CHAR achFileName[MAX_PATH + 1];

	if( sDevioAlarmInstance.ulNumber )
	{
		sprintf( achFileName, "%s\\%s", sDevIOInitialisation.pszDataBase, DEVIO_DB_FILE_DATA_ALARM_INSTANCE );

		// reset de l'instance 0
		memset( &sDevioAlarmInstance.psInstance[sPassport.sId.ulObjectNumber], 0, sizeof( _DEVIO_ALARM_DATA_INSTANCE ));
		sDevioAlarmInstance.psInstance[sPassport.sId.ulObjectNumber].usNumAlarm = sPassport.sId.ulObjectNumber;

		// ecriture fichier binaire
 		DevIOUnLoadFile( achFileName, 0,
						 (PCHAR)(&sDevioAlarmInstance.psInstance[sPassport.sId.ulObjectNumber]),
						 sizeof( _DEVIO_ALARM_DATA_INSTANCE ),
						 sPassport.sId.ulObjectNumber * sizeof( _DEVIO_ALARM_DATA_INSTANCE ),
						 FALSE );
		
		// routage RD
		DevioRedundancyRouteAlarmInstance( DEVIO_RID_RD_ENTITY, sPassport.sId.ulObjectNumber );

		// recherche et reset des instances multiples
		for( ulIndex = sDevIODb[DEVIO_DATA_ALARM].ulNumber; ulIndex < sDevioAlarmInstance.ulNumber; ulIndex++ )
		{
			if( sDevioAlarmInstance.psInstance[ulIndex].usNumAlarm == sPassport.sId.ulObjectNumber )
			{
				memset( &sDevioAlarmInstance.psInstance[ulIndex], 0, sizeof( _DEVIO_ALARM_DATA_INSTANCE ));

				// ecriture fichier binaire
 				DevIOUnLoadFile( achFileName, 0,
								 (PCHAR)(&sDevioAlarmInstance.psInstance[ulIndex]),
								 sizeof( _DEVIO_ALARM_DATA_INSTANCE ),
								 ulIndex * sizeof( _DEVIO_ALARM_DATA_INSTANCE ),
								 FALSE );

				// routage RD
				DevioRedundancyRouteAlarmInstance( DEVIO_RID_RD_ENTITY, ulIndex );
			}
		}

		// mise à jour de la DB de DevioStudio
		// si provient de Devio Exploit, verif preallables

	}

return( usError );
}

USHORT DevIODBUpdateVarAlarm( _DEVIO_PASSPORT sPassport, _PDEVIO_ALARM_DATA psDBStruct, USHORT usTypeInitialisation )
{
USHORT usError = DEVIO_OK;
_PDEVIO_ALARM_DATA psMemStruct;
DEVIO_OBJECT_NUMBER usReal = 0;
_DEVIO_PASSPORT sSourcePassport;

	psMemStruct = &sDevIODb[DEVIO_DATA_ALARM].sMem.psAlarm[sPassport.sId.ulObjectNumber];

	// copie de la structure
	memcpy( psMemStruct, psDBStruct, sizeof( _DEVIO_ALARM_DATA ));

	// header commun au entité
	psMemStruct->sLogical.sHeader.hHandle = sPassport.sId.hObjectHandle;

	// pas d'extension, calback, routage: peuvent être initialisés avec les fonctions de màj associées...
	psMemStruct->sLogical.sHeader.pExtension = NULL;
	psMemStruct->sLogical.sHeader.psFctCallBack = NULL ;
	psMemStruct->sLogical.sHeader.psOutputLink = NULL;

	DevIOUnloadPseudoCode( sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[psMemStruct->sLogical.ulEquipmentNumber].sHeader.aucName,
						   psMemStruct->sLogical.sHeader.aucName,
						   psDBStruct->sLogical.pcEquationBin,
						   ".psd" );

	// creer l'instance 0 de l'alarme correspondante
	DevIOUpdateVarAlarmInstance( sPassport );

	// A partir de la, entite viable dans la base
	psDevIODico[sPassport.sId.hObjectHandle].usInternalState = DEVIO_START;

	// init de la creation
	DevIOInitDefaultAlarmUnit(usTypeInitialisation, sPassport.sId.ulObjectNumber, &usReal, FALSE );

	// mise à jour du fichier binaire
	// si provient de Devio Exploit, pas de pb
	usError = DevIODBUpdateBinFile( sPassport, psMemStruct );

	// Mise à jour de la table des liens d'équations
	if (!usError)
		usError = DevIOGetPassport(NULL, psMemStruct->ulSourceHandle, &sSourcePassport);
	if (!usError)
		usError = DevIODBUpdateEquationLink(sPassport, sSourcePassport);
	if (!usError)
		sSourcePassport.sMem.psHeader->ulClients |= DEVIO_LANGUAGE;
	

	// mise à jour de la DB de DevioStudio
	// si provient de Devio Exploit, verif preallables


return( usError );
}


USHORT DevIODBDeleteVarAlarm( _DEVIO_PASSPORT sPassport )		
{
USHORT usError = DEVIO_BAD_CONFIG ;
_PDEVIO_ALARM_DATA psMemStruct;

	psMemStruct = &sDevIODb[DEVIO_DATA_ALARM].sMem.psAlarm[sPassport.sId.ulObjectNumber];

	// suppression des abonnements OPC
	if( psMemStruct->sLogical.sHeader.ulClients & DEVIO_OPC )
		DevIOUnRegisterServerOPC( psMemStruct->sLogical.sHeader.aucName, &sPassport.sId );

	// Supprimer le handle dans le dico, cad mettre à vide le nom 
	psDevIODico[psMemStruct->sLogical.sHeader.hHandle].aucName[0] = 0;
	DevIODicoMapRemove(sPassport.sId.aucName);

	DEVIO_DECREMENT_VOLUMES(DEVIO_DATA_ALARM);

	// suppression du pseudo code
	if( psMemStruct->sLogical.pcEquationBin )
	{
		DevioDeletePseudoCode( sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[psMemStruct->sLogical.ulEquipmentNumber].sHeader.aucName,
							   psMemStruct->sLogical.sHeader.aucName, ".psd" );
		MemFree(psMemStruct->sLogical.pcEquationBin);
		psMemStruct->sLogical.pcEquationBin = 0;
	}

	// effacement de la structure
	memset( psMemStruct, 0, sizeof( _DEVIO_ALARM_DATA ));	
	
	// effacement des instances
	DevIODBDeleteVarAlarmInstance( sPassport );

	// Suppression des liens d'équations
	DevIODBDeleteEquationLink(sPassport.sId);

	// mise à jour du fichier binaire
	// si provient de Devio Exploit, pas de pb
	usError = DevIODBUpdateBinFile( sPassport, psMemStruct );

	// mise à jour de la DB de DevioStudio
	// si provient de Devio Exploit, verif preallables


return( usError );
}


/****************************************************************************
	Object Link
****************************************************************************/
VOID ResetObjectLink(_PDEVIO_OBJECT_LINK pObjectLink)
{
	pObjectLink->ulDestinationObjectNumber = DEVIO_UNSIGNIFIANT;
	pObjectLink->usDestinationObjectType = DEVIO_UNSIGNIFIANT_S;
	pObjectLink->ulOriginObjectNumber = DEVIO_UNSIGNIFIANT;
	pObjectLink->usOriginObjectType = DEVIO_UNSIGNIFIANT_S;
}


/****************************************************************************
	CONNECTIONS
****************************************************************************/
USHORT DevIODBDeleteConnection(ULONG ulIndex)
{
USHORT usError = DEVIO_OK;
CHAR achFileName[MAX_PATH + 1] ;

	sprintf(achFileName,"%s\\%s", sDevIOInitialisation.pszDataBase, DEVIO_DB_FILE_TRIGGER_CONNECTION);

	memset(&sDevIOTriggerConnection.psLink[ulIndex], 0, sizeof(_DEVIO_LINK_CONNECTION));
	sDevIOTriggerConnection.psLink[ulIndex].ulInterval = 0;
	sDevIOTriggerConnection.psLink[ulIndex].usMaxRetry = 0;
	ResetObjectLink(&sDevIOTriggerConnection.psLink[ulIndex].sObjectLink);

	usError = DevIOUnLoadFile(achFileName, 0,
		(PCHAR)&sDevIOTriggerConnection.psLink[ulIndex],
		sizeof(_DEVIO_LINK_CONNECTION),
		ulIndex * sizeof(_DEVIO_LINK_CONNECTION),
		FALSE);

return usError;
}

USHORT DevIODBFindEquipmentConnection(DEVIO_OBJECT_NUMBER usEquipmentID, PULONG pulIndex)
{
	for (; *pulIndex < sDevIOTriggerConnection.ulNumber; *pulIndex++)
	{
		if (sDevIOTriggerConnection.psLink[*pulIndex].sObjectLink.ulDestinationObjectNumber == usEquipmentID)
		{
			return DEVIO_OK;
		}
	}
	return DEVIO_NOT_FOUND;
}

USHORT DevIODBCopyConnections(DEVIO_OBJECT_NUMBER usSource, DEVIO_OBJECT_NUMBER usDestination)
{
USHORT usError = DEVIO_OK;
ULONG ulIndex1, ulFreeIndex = DEVIO_UNSIGNIFIANT;
_PDEVIO_LINK_CONNECTION	psMemStruct;
UCHAR aucFileName[MAX_PATH + 1] ;
ULONG ulPosition;
BOOL bFound;



	for (ulIndex1 = 0; DevIODBFindEquipmentConnection(usSource, &ulIndex1) == DEVIO_OK; ulIndex1 += 1)
	{
		ULONG ulIndex2;
		_PDEVIO_LINK_CONNECTION psLink = &sDevIOTriggerConnection.psLink[ulIndex1];
		_DEVIO_LINK_CONNECTION sNewLink = *psLink;

		sNewLink.sObjectLink.ulDestinationObjectNumber = usDestination;

		if (sNewLink.sObjectLink.usOriginObjectType != DEVIO_TASK ||
			sNewLink.sObjectLink.usDestinationObjectType != DEVIO_EQUIPMENT ||
			sDevIODb[DEVIO_TASK].ulNumber <= sNewLink.sObjectLink.ulOriginObjectNumber ||
			sDevIODb[DEVIO_EQUIPMENT].ulNumber <= sNewLink.sObjectLink.ulDestinationObjectNumber ||
			sDevIODb[DEVIO_TASK].sMem.psTask[sNewLink.sObjectLink.ulOriginObjectNumber].usType != DEVIO_TASK_CONNECTION ||
			sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[sNewLink.sObjectLink.ulDestinationObjectNumber].sHeader.aucName[0] == '\0')
		{
			continue;
		}

		bFound = FALSE;
		ulFreeIndex = DEVIO_UNSIGNIFIANT;
		for (ulIndex2 = 0; ulIndex2 < sDevIOTriggerConnection.ulNumber; ulIndex2++)
		{
			_PDEVIO_LINK_CONNECTION psLink2 = &sDevIOTriggerConnection.psLink[ulIndex2];
			if (psLink2->sObjectLink.ulDestinationObjectNumber == sNewLink.sObjectLink.ulDestinationObjectNumber &&
				psLink2->sObjectLink.ulOriginObjectNumber == sNewLink.sObjectLink.ulOriginObjectNumber &&
				psLink2->sObjectLink.usDestinationObjectType == sNewLink.sObjectLink.usDestinationObjectType &&
				psLink2->sObjectLink.usOriginObjectType == sNewLink.sObjectLink.usOriginObjectType)
			{
				bFound = TRUE;
				break;
			}
			else if (ulFreeIndex == DEVIO_UNSIGNIFIANT && psLink2->sObjectLink.ulDestinationObjectNumber == DEVIO_UNSIGNIFIANT)
				ulFreeIndex = ulIndex2;
		}

		if (bFound == TRUE)
			continue;

		if (ulFreeIndex == DEVIO_UNSIGNIFIANT && sDevIOTriggerConnection.ulNumber >= sDevIOTriggerConnection.ulCapacity)
		{
			if (sDevIOTriggerConnection.ulCapacity != 0)
			{
				sDevIOTriggerConnection.ulCapacity += 500;
				sDevIOTriggerConnection.psLink = MemRealloc(sDevIOTriggerConnection.psLink, sDevIOTriggerConnection.ulCapacity * sizeof(_DEVIO_LINK_CONNECTION));
			}
			else
			{
				sDevIOTriggerConnection.ulCapacity = 500;
				sDevIOTriggerConnection.psLink = MemAlloc(sDevIOTriggerConnection.ulCapacity * sizeof(_DEVIO_LINK_CONNECTION));
			}
		}

		if (sDevIOTriggerConnection.psLink)
		{
			ULONG ulNewIndex = ulFreeIndex;
			if (ulNewIndex == DEVIO_UNSIGNIFIANT)
			{
				ulNewIndex = sDevIOTriggerConnection.ulNumber;
				// 1 lien en plus
				sDevIOTriggerConnection.ulNumber += 1;
			}

			psMemStruct = &sDevIOTriggerConnection.psLink[ulNewIndex];

			// copie de la structure
			*psMemStruct = sNewLink;

			// mise à jour du fichier binaire
			// si provient de Devio Exploit, pas de pb
			sprintf (aucFileName, "%s\\%s", sDevIOInitialisation.pszDataBase,
											DEVIO_DB_FILE_TRIGGER_CONNECTION);

   			ulPosition = ulNewIndex * sizeof(_DEVIO_LINK_CONNECTION);

			usError = DevIOUnLoadFile(aucFileName, 0, (PCHAR)psMemStruct, sizeof(_DEVIO_LINK_CONNECTION), ulPosition, FALSE);

			// redondance ???
		//	sLinkHistoricalPassport.sId.usObjectType = DEVIO_LINK_HISTORICAL;
		//	sLinkHistoricalPassport.sId.hObjectHandle = ulNewIndex;
		//	DevioRedundancyRouteConfiguration (sLinkHistoricalPassport, psMemStruct);

		}
		else
		{
			usError = DEVIO_SYSTEM_ERROR;
		}
	}

	return usError;
}

VOID DevIODBDeleteEquipmentConnections(DEVIO_OBJECT_NUMBER usEquipmentID)
{
ULONG ulIndex;

	for (ulIndex = 0; ulIndex < sDevIOTriggerConnection.ulNumber; ulIndex++)
	{
		if (sDevIOTriggerConnection.psLink[ulIndex].sObjectLink.ulDestinationObjectNumber == usEquipmentID)
		{
			DevIODBDeleteConnection(ulIndex);
		}
	}
}


/****************************************************************************
	INHIBITIONS
****************************************************************************/
USHORT DevIODBDeleteInhibition(ULONG ulIndex)
{
USHORT usError = DEVIO_OK;
CHAR achFileName[MAX_PATH + 1] ;

	sprintf(achFileName,"%s\\%s", sDevIOInitialisation.pszDataBase, DEVIO_DB_FILE_INHIBITION);

	ResetObjectLink(&sDevIOInhibition.psInhibition[ulIndex]);

	usError = DevIOUnLoadFile(achFileName, 0,
		(PCHAR)&sDevIOTriggerConnection.psLink[ulIndex],
		sizeof(_DEVIO_OBJECT_LINK),
		ulIndex * sizeof(_DEVIO_OBJECT_LINK),
		FALSE);

return usError;
}

VOID DevIODBDeleteInhibitionDestination(DEVIO_OBJECT_NUMBER usID)
{
ULONG ulIndex;

	for (ulIndex = 0; ulIndex < sDevIOInhibition.ulNumber; ulIndex++)
	{
		if (sDevIOInhibition.psInhibition[ulIndex].ulDestinationObjectNumber == usID)
		{
			DevIODBDeleteInhibition(ulIndex);
		}
	}
}


/****************************************************************************
	EQUIPEMENTS
****************************************************************************/
USHORT DevIODBUpdateEquipment (_DEVIO_PASSPORT sPassport, _PDEVIO_EQUIPMENT psDBStruct)
{
USHORT					usError = DEVIO_OK;
_PDEVIO_EQUIPMENT		psMemStruct;
DEVIO_OBJECT_NUMBER usReal = 0, usCmp;
_PDEVIO_EQUIPMENT_INTERFACE psEquipmentInterface;
BOOL bWDRefresh = FALSE;

	DevIOLogMsg ("DevIODBUpdateEquipment", "Compil Equipment Update Id %u", sPassport.sId.ulObjectNumber);
	
	psMemStruct = &sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[sPassport.sId.ulObjectNumber];

	// si l'equipement est connecte, le deconnecter
	if (psMemStruct->usStateConnection == DEVIO_EQUIPMENT_CONNECTION)
	{
		_DEVIO_STATUS sStatus;
		_DEVIO_TIME sTime;
		CHAR acConnectionName[DEVIO_LEN_OBJECT_LONG_NAME+1]; // nom du cannal utilisé pour la connexion
		_DEVIO_ID sDevIOId;
		USHORT usObjectState;

		memset (acConnectionName, 0, DEVIO_LEN_OBJECT_LONG_NAME + 1);

		DevIODisconnect2 (psMemStruct->sHeader.aucName,
						  psMemStruct->sHeader.hHandle,
						  DEVIO_SYNCHRONE,
						  &sStatus,
						  &usObjectState,
						  &sTime,
						  &sDevIOId,
						  acConnectionName);
	}

	// copie de la structure
	memcpy (psMemStruct, psDBStruct, sizeof(_DEVIO_EQUIPMENT));

	// header commun au entité
	//strcpy (psMemStruct->sHeader.aucName, sPassport.sId.aucName);
	psMemStruct->sHeader.hHandle = sPassport.sId.hObjectHandle;
	
	// pas d'extension, calback, routage: peuvent être initialisés avec les fonctions de màj associées...
	psMemStruct->sHeader.pExtension = NULL ;
	psMemStruct->sHeader.psFctCallBack = NULL ;
	psMemStruct->sHeader.psOutputLink = NULL;

	// A partir de la, entite viable dans la base
	psDevIODico[sPassport.sId.hObjectHandle].usInternalState = DEVIO_START;

	// init de la creation
	DevIOInitDefaultEqUnit( DEVIO_START_COLD, sPassport.sId.ulObjectNumber, &usReal, FALSE );
	
	// mise à jour du fichier binaire
	// si provient de Devio Exploit, pas de pb
	//usError = DevIODBUpdateBinFile (sPassport.sId.usObjectType);
	usError = DevIODBUpdateBinFile (sPassport, psMemStruct);

	// si l'IE n'a pas ete lancee lors de sa creation
	// ou parceque elle n'avait pas d'equiements
//	if (sDevIOInitialisation.bLoadAll == FALSE)
//	{
		// on tente de lancer l'IE (pas de pb si deja lancee)
//		usError = DevIOEqInterfaceInitialisation (psMemStruct->usEquipmentInterfaceNumber);
//	}

	// mise à jour de la DB de DevioStudio
	// si provient de Devio Exploit, verif preallables

	psEquipmentInterface = 
		&sDevIODb[DEVIO_EQUIPMENT_INTERFACE].sMem.psEquipmentInterface[sPassport.psEquipment->ulEquipmentInterfaceNumber];

	// creation des donnees automatiques propres a DEVIO
	if (!sDevIOInitialisation.bNoAutoCreateVar)
	{
		BOOL bNoPolling = FALSE;
		DevIODBCreateAutoEntityEquipment (DEVIO_CNX_STATE, sPassport.sId.ulObjectNumber, sPassport.sId.aucName,0);

		bNoPolling = sDevIOInitialisation.bPollingInhibe;
		if (!bNoPolling)
		{
			PCHAR p = strstr( psEquipmentInterface->aucArguments, "-NOP" );
			if (p != 0 && (p[4] == '\0' || p[4] == ' '))
				bNoPolling = TRUE;
		}

		if( (!psEquipmentInterface) || 
			(!strstr(psEquipmentInterface->aucArguments,"-CNXONLY"))	)
		{
			DevIODBCreateAutoEntityEquipment (DEVIO_CNX_COMMAND, sPassport.sId.ulObjectNumber, sPassport.sId.aucName,0);
			DevIODBCreateAutoEntityEquipment (DEVIO_CNX_STATE_IN, sPassport.sId.ulObjectNumber, sPassport.sId.aucName,0);
			DevIODBCreateAutoEntityEquipment (DEVIO_CNX_STATE_OUT, sPassport.sId.ulObjectNumber, sPassport.sId.aucName,0);
			DevIODBCreateAutoEntityEquipment (DEVIO_CNX_CHANNEL, sPassport.sId.ulObjectNumber, sPassport.sId.aucName,0);
			DevIODBCreateAutoEntityEquipment (DEVIO_POLLING_COMMAND, sPassport.sId.ulObjectNumber, sPassport.sId.aucName, (USHORT)!bNoPolling);
			DevIODBCreateAutoEntityEquipment (DEVIO_EQPT_IOCTRL_COMMAND, sPassport.sId.ulObjectNumber, "",0);
			DevIODBCreateAutoEntityEquipment (DEVIO_EQPT_IOCTRL_STATE, sPassport.sId.ulObjectNumber, sPassport.sId.aucName,0);
			if (sDevIOInitialisation.bOPCStoreForward)
				DevIODBCreateAutoEntityEquipment (DEVIO_ENTITY_IOCTRL_STATE_H, sPassport.sId.ulObjectNumber, sPassport.sId.aucName,0);

			if(sPassport.psEquipment->ausChannelNumber[0] == DEVIO_UNSIGNIFIANT)
				DevIODBCreateAutoEntityEquipment (DEVIO_EQPT_CHANNEL_STATE, sPassport.sId.ulObjectNumber, sPassport.sId.aucName,DEVIO_UNSIGNIFIANT_S);
			else
				DevIODBCreateAutoEntityEquipment (DEVIO_EQPT_CHANNEL_STATE, sPassport.sId.ulObjectNumber, sPassport.sId.aucName,DEVIO_DISCONNECTION);
			DevIODBCreateAutoEntityEquipment (DEVIO_EQPT_CHANNEL_NAME, sPassport.sId.ulObjectNumber, sPassport.sId.aucName,0);
		}
		// non creation des variables suivantes pour l'instant
		//DevIODBCreateAutoEntityEquipment (DEVIO_EQPT_BEGIN_DATE, sPassport.sId.ulObjectNumber, sPassport.sId.aucName);
		//DevIODBCreateAutoEntityEquipment (DEVIO_EQPT_END_DATE, sPassport.sId.ulObjectNumber, sPassport.sId.aucName);
	}

	// Vérifier que l'interface tourne
	if (psEquipmentInterface->hWntHandle == 0)
	{
		DevIOEqInterfaceInitialisation(sPassport.psEquipment->ulEquipmentInterfaceNumber);

		bWDRefresh = TRUE;
	}

	// Vérifier que les canaux tournent
	for (usCmp = 0; usCmp < DEVIO_MAX_CHANNEL_EQ; ++usCmp)
	{
		_PDEVIO_CHANNEL psChannel;
		if (psMemStruct->ausChannelNumber[usCmp] == 0 || psMemStruct->ausChannelNumber[usCmp] == DEVIO_UNSIGNIFIANT)
			break;

		psChannel = &sDevIODb[DEVIO_CHANNEL].sMem.psChannel[psMemStruct->ausChannelNumber[usCmp]];

		if (psChannel->hWntHandle == 0)
		{
			DevIOChannelInterfaceInitialisation (psMemStruct->ausChannelNumber[usCmp]);
			DevIOSendInitIncomingCall( psMemStruct->ausChannelNumber[usCmp], DEVIO_UNSIGNIFIANT );
			bWDRefresh = TRUE;
		}
	}

	if (bWDRefresh)
		DevIOWatchDogRefresh();

return (usError);
}

USHORT DevIODBDeleteEquipment (_DEVIO_PASSPORT sPassport)		
{
USHORT					usError = DEVIO_BAD_CONFIG ;
_PDEVIO_EQUIPMENT		psMemStruct;
DEVIO_OBJECT_NUMBER		usIndex;
USHORT					usObjectType;
_DEVIO_PASSPORT			sEntityPassport;
_PDEVIO_BLOC			pBloc;

	DevIOLogMsg ("DevIODBDeleteEquipment", "Compil Equipment Delete Id %u", sPassport.sId.ulObjectNumber);

	psMemStruct = &sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[sPassport.sId.ulObjectNumber];

	// suppression de toutes les sous entites de l'equipement
	// suppression des sous entites des blocs, avant les bloc,
	// pour eviter la mise a jour de ces entites, alors qu'elles vont etre supprimees

	for (usObjectType = DEVIO_DATA_BOOL; usObjectType <= DEVIO_DATA_STRING; usObjectType++)
	{
		for (usIndex = 0; usIndex < sDevIODb[usObjectType].ulNumber; usIndex++)
		{
			if (sDevIODb[usObjectType].sMem.psData[usIndex].sHeaderIO.ulEquipmentNumber == sPassport.sId.ulObjectNumber)
			{
				// controle de coherence
				if(( psDevIODico[sDevIODb[usObjectType].sMem.psData[usIndex].sHeader.hHandle].usObjectType == usObjectType )
				&& ( psDevIODico[sDevIODb[usObjectType].sMem.psData[usIndex].sHeader.hHandle].ulObjectNumber == usIndex ))
				{
					if (DevIOGetPassport (sDevIODb[usObjectType].sMem.psData[usIndex].sHeader.aucName, 
										  sDevIODb[usObjectType].sMem.psData[usIndex].sHeader.hHandle,
										  &sEntityPassport)
						!= DEVIO_NOT_FOUND)
					{
						DevIODBDeleteData (sEntityPassport);
					}
				}
			}
		}
	}
	
	// fichiers
	for (usIndex = 0; usIndex < sDevIODb[DEVIO_DATA_FILE].ulNumber; usIndex++)
	{
		if (sDevIODb[DEVIO_DATA_FILE].sMem.psFile[usIndex].sHeaderIO.ulEquipmentNumber == sPassport.sId.ulObjectNumber)
		{
			// controle de coherence
			if(( psDevIODico[sDevIODb[DEVIO_DATA_FILE].sMem.psFile[usIndex].sHeader.hHandle].usObjectType == DEVIO_DATA_FILE )
			&& ( psDevIODico[sDevIODb[DEVIO_DATA_FILE].sMem.psFile[usIndex].sHeader.hHandle].ulObjectNumber == usIndex ))
			{
				if (DevIOGetPassport (sDevIODb[DEVIO_DATA_FILE].sMem.psFile[usIndex].sHeader.aucName, 
									  sDevIODb[DEVIO_DATA_FILE].sMem.psFile[usIndex].sHeader.hHandle,
									  &sEntityPassport)
					!= DEVIO_NOT_FOUND)
				{
					DevIODBDeleteFile (sEntityPassport);
				}
			}
		}
	}

	// datations
	for (usIndex = 0; usIndex < sDevIODb[DEVIO_DATA_DAY_TIME].ulNumber; usIndex++)
	{
		if (sDevIODb[DEVIO_DATA_DAY_TIME].sMem.psDayTime[usIndex].sHeaderIO.ulEquipmentNumber == sPassport.sId.ulObjectNumber)
		{
			// controle de coherence
			if(( psDevIODico[sDevIODb[DEVIO_DATA_DAY_TIME].sMem.psDayTime[usIndex].sHeader.hHandle].usObjectType == DEVIO_DATA_DAY_TIME )
			&& ( psDevIODico[sDevIODb[DEVIO_DATA_DAY_TIME].sMem.psDayTime[usIndex].sHeader.hHandle].ulObjectNumber == usIndex ))
			{
				if (DevIOGetPassport (sDevIODb[DEVIO_DATA_DAY_TIME].sMem.psDayTime[usIndex].sHeader.aucName, 
									  sDevIODb[DEVIO_DATA_DAY_TIME].sMem.psDayTime[usIndex].sHeader.hHandle,
									  &sEntityPassport)
					!= DEVIO_NOT_FOUND)
				{
					DevIODBDeleteDayTime (sEntityPassport);
				}
			}
		}
	}

	// historiques
	for (usIndex = 0; usIndex < sDevIODb[DEVIO_DATA_HISTORICAL].ulNumber; usIndex++)
	{
		if (sDevIODb[DEVIO_DATA_HISTORICAL].sMem.psHistorical[usIndex].sHeaderIO.ulEquipmentNumber == sPassport.sId.ulObjectNumber)
		{
			// controle de coherence
			if(( psDevIODico[sDevIODb[DEVIO_DATA_HISTORICAL].sMem.psHistorical[usIndex].sHeader.hHandle].usObjectType == DEVIO_DATA_HISTORICAL )
			&& ( psDevIODico[sDevIODb[DEVIO_DATA_HISTORICAL].sMem.psHistorical[usIndex].sHeader.hHandle].ulObjectNumber == usIndex ))
			{
				if (DevIOGetPassport (sDevIODb[DEVIO_DATA_HISTORICAL].sMem.psHistorical[usIndex].sHeader.aucName, 
									  sDevIODb[DEVIO_DATA_HISTORICAL].sMem.psHistorical[usIndex].sHeader.hHandle,
									  &sEntityPassport)
					!= DEVIO_NOT_FOUND)
				{
					DevIODBDeleteHistorical (sEntityPassport);
				}
			}
		}
	}

	// blocs
	for( usIndex = 0; usIndex < sDevIODb[DEVIO_BLOC].ulNumber; usIndex++ )
	{
		pBloc = &sDevIODb[DEVIO_BLOC].sMem.psBloc[usIndex];
		if( pBloc->sHeaderIO.ulEquipmentNumber == sPassport.sId.ulObjectNumber )
		{
			// controle de coherence
			if(( psDevIODico[pBloc->sHeader.hHandle].usObjectType == DEVIO_BLOC )
			&& ( psDevIODico[pBloc->sHeader.hHandle].ulObjectNumber == usIndex ))
			{
				if( DevIOGetPassport (pBloc->sHeader.aucName, pBloc->sHeader.hHandle, &sEntityPassport ) != DEVIO_NOT_FOUND )
				{
					DevIODBDeleteBlock( sEntityPassport, TRUE );
				}
			}
		}
	}

	// variables logiques
	for( usIndex = 0; usIndex < sDevIODb[DEVIO_DATA_LOGICAL].ulNumber; usIndex++ )
	{
		if( sDevIODb[DEVIO_DATA_LOGICAL].sMem.psLogical[usIndex].ulEquipmentNumber == sPassport.sId.ulObjectNumber )
		{
			// controle de coherence
			if(( psDevIODico[sDevIODb[DEVIO_DATA_LOGICAL].sMem.psLogical[usIndex].sHeader.hHandle].usObjectType == DEVIO_DATA_LOGICAL )
			&& ( psDevIODico[sDevIODb[DEVIO_DATA_LOGICAL].sMem.psLogical[usIndex].sHeader.hHandle].ulObjectNumber == usIndex ))
			{
				if( DevIOGetPassport( sDevIODb[DEVIO_DATA_LOGICAL].sMem.psLogical[usIndex].sHeader.aucName, 
									  sDevIODb[DEVIO_DATA_LOGICAL].sMem.psLogical[usIndex].sHeader.hHandle,
									  &sEntityPassport )
					!= DEVIO_NOT_FOUND )
				{
					DevIODBDeleteVarLogical( &sEntityPassport );
				}
			}
		}
	}

	// variables physiques
	for( usIndex = 0; usIndex < sDevIODb[DEVIO_DATA_PHYSICAL].ulNumber; usIndex++ )
	{
		if( sDevIODb[DEVIO_DATA_PHYSICAL].sMem.psPhysical[usIndex].ulEquipmentNumber == sPassport.sId.ulObjectNumber )
		{
			// controle de coherence
			if(( psDevIODico[sDevIODb[DEVIO_DATA_PHYSICAL].sMem.psPhysical[usIndex].sHeader.hHandle].usObjectType == DEVIO_DATA_PHYSICAL )
			&& ( psDevIODico[sDevIODb[DEVIO_DATA_PHYSICAL].sMem.psPhysical[usIndex].sHeader.hHandle].ulObjectNumber == usIndex ))
			{
				if( DevIOGetPassport( sDevIODb[DEVIO_DATA_PHYSICAL].sMem.psPhysical[usIndex].sHeader.aucName, 
									  sDevIODb[DEVIO_DATA_PHYSICAL].sMem.psPhysical[usIndex].sHeader.hHandle,
									  &sEntityPassport )
					!= DEVIO_NOT_FOUND )
				{
					DevIODBDeleteVarPhysical( &sEntityPassport );
				}
			}
		}
	}

	// variables alarmes
	for( usIndex = 0; usIndex < sDevIODb[DEVIO_DATA_ALARM].ulNumber; usIndex++ )
	{
		if( sDevIODb[DEVIO_DATA_ALARM].sMem.psAlarm[usIndex].sLogical.ulEquipmentNumber == sPassport.sId.ulObjectNumber )
		{
			// controle de coherence
			if(( psDevIODico[sDevIODb[DEVIO_DATA_ALARM].sMem.psAlarm[usIndex].sLogical.sHeader.hHandle].usObjectType == DEVIO_DATA_ALARM )
			&& ( psDevIODico[sDevIODb[DEVIO_DATA_ALARM].sMem.psAlarm[usIndex].sLogical.sHeader.hHandle].ulObjectNumber == usIndex ))
			{
				if( DevIOGetPassport( sDevIODb[DEVIO_DATA_ALARM].sMem.psAlarm[usIndex].sLogical.sHeader.aucName, 
									  sDevIODb[DEVIO_DATA_ALARM].sMem.psAlarm[usIndex].sLogical.sHeader.hHandle,
									  &sEntityPassport )
					!= DEVIO_NOT_FOUND )
				{
					DevIODBDeleteVarAlarm( sEntityPassport );
				}
			}
		}
	}

	// tables de liens
	DevIODBDeleteEquipmentConnections(sPassport.sId.ulObjectNumber);
	DevIODBDeleteInhibitionDestination(sPassport.sId.ulObjectNumber);

	// suppression des abonnements OPC
	if (psMemStruct->sHeader.ulClients & DEVIO_OPC)
		DevIOUnRegisterServerOPC( psMemStruct->sHeader.aucName, &sPassport.sId );

	// Supprimer le handle dans le dico, cad mettre à vide le nom 
	psDevIODico[psMemStruct->sHeader.hHandle].aucName[0] = 0;
	DevIODicoMapRemove(sPassport.sId.aucName);

	DevIOIndexDeleteEquipment(sPassport.sId.ulObjectNumber);

	DEVIO_DECREMENT_VOLUMES(DEVIO_EQUIPMENT);

	// effacement de la structure
	//psMemStruct->sHeader.hHandle = DEVIO_UNSIGNIFIANT_L;
	memset (psMemStruct, 0, sizeof(_DEVIO_EQUIPMENT));	
	
	// mise à jour du fichier binaire
	// si provient de Devio Exploit, pas de pb
	usError = DevIODBUpdateBinFile (sPassport, psMemStruct);

	// mise à jour de la DB de DevioStudio
	// si provient de Devio Exploit, verif preallables


return (usError);
}


/****************************************************************************
	INTERFACES D'ECHANGES
****************************************************************************/
USHORT DevIODBUpdateIE(_DEVIO_PASSPORT sPassport, _PDEVIO_EQUIPMENT_INTERFACE psDBStruct)
{
USHORT							usError = DEVIO_OK;
_PDEVIO_EQUIPMENT_INTERFACE		psMemStruct;
DEVIO_OBJECT_NUMBER usReal = 0;

	psMemStruct = &sDevIODb[DEVIO_EQUIPMENT_INTERFACE].sMem.psEquipmentInterface[sPassport.sId.ulObjectNumber];

	if (psMemStruct->hWntHandle != 0)
	{
		sDevIOInitialisation.bWatchDogProcessPaused = TRUE;
		DevIOEqInterfaceStop(sPassport.sId.ulObjectNumber);
		Sleep(500);
	}

	// copie de la structure
	memcpy (psMemStruct, psDBStruct, sizeof(_DEVIO_EQUIPMENT_INTERFACE));

	// header commun au entité
	//strcpy (psMemStruct->sHeader.aucName, sPassport.sId.aucName);
	psMemStruct->sHeader.hHandle = sPassport.sId.hObjectHandle;
	
	// pas d'extension, calback, routage: peuvent être initialisés avec les fonctions de màj associées...
	psMemStruct->sHeader.pExtension = NULL ;
	psMemStruct->sHeader.psFctCallBack = NULL ;
	psMemStruct->sHeader.psOutputLink = NULL;

	// A partir de la, entite viable dans la base
	psDevIODico[sPassport.sId.hObjectHandle].usInternalState = DEVIO_START;

	// init de la creation
	DevIOInitDefaultEqInterfaceUnit( DEVIO_START_COLD, sPassport.sId.ulObjectNumber, &usReal, FALSE );
	
	// mise à jour du fichier binaire
	// si provient de Devio Exploit, pas de pb
	//usError = DevIODBUpdateBinFile (sPassport.sId.usObjectType);
	usError = DevIODBUpdateBinFile (sPassport, psMemStruct);

	sDevIOInitialisation.bWatchDogProcessPaused = FALSE;
	DevIOEqInterfaceInitialisation(sPassport.sId.ulObjectNumber);

	DevIOWatchDogRefresh();

	// mise à jour de la DB de DevioStudio
	// si provient de Devio Exploit, verif preallables

return (usError);
}

USHORT DevIODBDeleteIE (_DEVIO_PASSPORT sPassport)		
{
USHORT					usError = DEVIO_BAD_CONFIG ;
_PDEVIO_EQUIPMENT_INTERFACE		psMemStruct;
DEVIO_OBJECT_NUMBER		usIndex;
_DEVIO_PASSPORT			sEntityPassport;

	// l'entite null ne peut pas etre supprimee
	if (sPassport.sId.ulObjectNumber != ID_NULL_ENTITY)
	{
		psMemStruct = &sDevIODb[DEVIO_EQUIPMENT_INTERFACE].sMem.psEquipmentInterface[sPassport.sId.ulObjectNumber];

		// suppression de touts les equipements
		if (sDevIODb[DEVIO_EQUIPMENT].ulNumber > 0)
		{
			for (usIndex = 0; usIndex < sDevIODb[DEVIO_EQUIPMENT].ulNumber; usIndex++)
			{
				if (sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usIndex].ulEquipmentInterfaceNumber == sPassport.sId.ulObjectNumber)
				{
					// controle de coherence
					if(( psDevIODico[sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usIndex].sHeader.hHandle].usObjectType == DEVIO_EQUIPMENT )
					&& ( psDevIODico[sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usIndex].sHeader.hHandle].ulObjectNumber == usIndex ))
					{
						if (DevIOGetPassport (sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usIndex].sHeader.aucName, 
											  sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usIndex].sHeader.hHandle,
											  &sEntityPassport)
							!= DEVIO_NOT_FOUND)
						{
							DevIODBDeleteEquipment (sEntityPassport);
						}
					}
				}
			}
		}

		// arret de l'IE
		DevIOEqInterfaceStop (sPassport.sId.ulObjectNumber);

		// suppression des abonnements OPC
		if (psMemStruct->sHeader.ulClients & DEVIO_OPC)
			DevIOUnRegisterServerOPC( psMemStruct->sHeader.aucName, &sPassport.sId );

		// Supprimer le handle dans le dico, cad mettre à vide le nom 
		psDevIODico[psMemStruct->sHeader.hHandle].aucName[0] = 0;
		DevIODicoMapRemove(sPassport.sId.aucName);

		DEVIO_DECREMENT_VOLUMES(DEVIO_EQUIPMENT_INTERFACE);

		// effacement de la structure
		//psMemStruct->sHeader.hHandle = DEVIO_UNSIGNIFIANT_L;
		memset (psMemStruct, 0, sizeof(_DEVIO_EQUIPMENT_INTERFACE));	
		
		// mise à jour du fichier binaire
		// si provient de Devio Exploit, pas de pb
		//usError = DevIODBUpdateBinFile (sPassport.sId.usObjectType);
		usError = DevIODBUpdateBinFile (sPassport, psMemStruct);


		// mise à jour de la DB de DevioStudio
		// si provient de Devio Exploit, verif preallables
	}
	else
	{
		usError = DEVIO_BAD_PARAMETERS;
	}

return (usError);
}


/****************************************************************************
	CANAUX
****************************************************************************/
USHORT DevIODBUpdateChannel(_DEVIO_PASSPORT sPassport, _PDEVIO_CHANNEL psDBStruct)
{
USHORT				usError = DEVIO_OK;
_PDEVIO_CHANNEL		psMemStruct;

	psMemStruct = &sDevIODb[DEVIO_CHANNEL].sMem.psChannel[sPassport.sId.ulObjectNumber];

	if (psMemStruct->hWntHandle != 0)
	{
		sDevIOInitialisation.bWatchDogProcessPaused = TRUE;
		DevIOCanalInterfaceStop(sPassport.sId.ulObjectNumber);
		Sleep(500);
	}

	// copie de la structure
	memcpy (psMemStruct, psDBStruct, sizeof(_DEVIO_CHANNEL));

	// header commun au entité
	//strcpy (psMemStruct->sHeader.aucName, sPassport.sId.aucName);
	psMemStruct->sHeader.hHandle = sPassport.sId.hObjectHandle;
	
	// pas d'extension, calback, routage: peuvent être initialisés avec les fonctions de màj associées...
	psMemStruct->sHeader.pExtension = NULL ;
	psMemStruct->sHeader.psFctCallBack = NULL ;
	psMemStruct->sHeader.psOutputLink = NULL;

	// A partir de la, entite viable dans la base
	psDevIODico[sPassport.sId.hObjectHandle].usInternalState = DEVIO_START;

	// mise à jour du fichier binaire
	// si provient de Devio Exploit, pas de pb
	//usError = DevIODBUpdateBinFile (sPassport.sId.usObjectType);
	usError = DevIODBUpdateBinFile (sPassport, psMemStruct);

	// lancement de l'IC associee 
	sDevIOInitialisation.bWatchDogProcessPaused = FALSE;
	DevIOChannelInterfaceInitialisation (sPassport.sId.ulObjectNumber);

	DevIOSendInitIncomingCall( sPassport.sId.ulObjectNumber, DEVIO_UNSIGNIFIANT );

	DevIOWatchDogRefresh();

	// redimentionne la table d'historisation des cnx/dcnx
	psCnxHisto = MemRealloc( psCnxHisto, sDevIODb[DEVIO_CHANNEL].ulNumber * sizeof( _DEVIO_CNX_HISTO ));
	psDevIoChannelCnx = MemRealloc(psDevIoChannelCnx, sDevIODb[DEVIO_CHANNEL].ulNumber * sizeof( _DEVIO_CHANNEL_CNX ));

	// mise à jour de la DB de DevioStudio
	// si provient de Devio Exploit, verif preallables

return (usError);
}

USHORT DevIODBDeleteChannel (_DEVIO_PASSPORT sPassport)		
{
USHORT				usError = DEVIO_BAD_CONFIG ;
_PDEVIO_CHANNEL		psMemStruct;
DEVIO_OBJECT_NUMBER	usIndex;
UCHAR				ucChannel;

	// l'entite null ne peut pas etre supprimee
	if (sPassport.sId.ulObjectNumber != ID_NULL_ENTITY)
	{
		// le canal ne doit pas etre utilise
		if (sDevIODb[DEVIO_EQUIPMENT].ulNumber > 0)
		{
			for (usIndex = 0; usIndex < sDevIODb[DEVIO_EQUIPMENT].ulNumber && usError != DEVIO_BAD_PARAMETERS; usIndex++)
			{
				for (ucChannel = 0; ucChannel < DEVIO_MAX_CHANNEL_EQ; ucChannel++)
				{
					if (sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usIndex].ausChannelNumber[ucChannel] == sPassport.sId.ulObjectNumber)
					{
						usError = DEVIO_BAD_PARAMETERS;
						// sortie
						break;
					}
				}
			}
		}

		if (usError != DEVIO_BAD_PARAMETERS)
		{
			psMemStruct = &sDevIODb[DEVIO_CHANNEL].sMem.psChannel[sPassport.sId.ulObjectNumber];

			// arret de l'IC
			DevIOCanalInterfaceStop (sPassport.sId.ulObjectNumber);

			// suppression des abonnements OPC
			if (psMemStruct->sHeader.ulClients & DEVIO_OPC)
				DevIOUnRegisterServerOPC( psMemStruct->sHeader.aucName, &sPassport.sId );

			// Supprimer le handle dans le dico, cad mettre à vide le nom 
			psDevIODico[psMemStruct->sHeader.hHandle].aucName[0] = 0;
			DevIODicoMapRemove(sPassport.sId.aucName);

			DEVIO_DECREMENT_VOLUMES(DEVIO_CHANNEL);

			// effacement de la structure
			//psMemStruct->sHeader.hHandle = DEVIO_UNSIGNIFIANT_L;
			memset (psMemStruct, 0, sizeof(_DEVIO_CHANNEL));	
			
			// mise à jour du fichier binaire
			// si provient de Devio Exploit, pas de pb
			//usError = DevIODBUpdateBinFile (sPassport.sId.usObjectType);
			usError = DevIODBUpdateBinFile (sPassport, psMemStruct);

			// pas de redimention de la table d'historisation des cnx/dcnx car le nombre ne diminue pas en suppression

			// mise à jour de la DB de DevioStudio
			// si provient de Devio Exploit, verif preallables
		}
	}
	else
	{
		usError = DEVIO_BAD_PARAMETERS;
	}

return (usError);
}


/****************************************************************************
	PARAMETRES CANAUX
****************************************************************************/
USHORT DevIODBUpdateChannelParameters (_DEVIO_PASSPORT sPassport, _PDEVIO_CHANNEL_PARAMETERS psDBStruct)
{
USHORT							usError = DEVIO_OK;
_PDEVIO_CHANNEL_PARAMETERS		psMemStruct;

	psMemStruct = &sDevIODb[DEVIO_CHANNEL_PARAMETERS].sMem.psChannelParameters[sPassport.sId.ulObjectNumber];

	// copie de la structure
	memcpy (psMemStruct, psDBStruct, sizeof(_DEVIO_CHANNEL_PARAMETERS));

	// header commun au entité
	//strcpy (psMemStruct->sHeader.aucName, sPassport.sId.aucName);
	psMemStruct->sHeader.hHandle = sPassport.sId.hObjectHandle;
	
	// pas d'extension, calback, routage: peuvent être initialisés avec les fonctions de màj associées...
	psMemStruct->sHeader.pExtension = NULL ;
	psMemStruct->sHeader.psFctCallBack = NULL ;
	psMemStruct->sHeader.psOutputLink = NULL;

	// A partir de la, entite viable dans la base
	psDevIODico[sPassport.sId.hObjectHandle].usInternalState = DEVIO_START;

	// mise à jour du fichier binaire
	// si provient de Devio Exploit, pas de pb
	//usError = DevIODBUpdateBinFile (sPassport.sId.usObjectType);
	usError = DevIODBUpdateBinFile (sPassport, psMemStruct);

	// mise à jour de la DB de DevioStudio
	// si provient de Devio Exploit, verif preallables

return (usError);
}

USHORT DevIODBDeleteChannelParameters (_DEVIO_PASSPORT sPassport)		
{
USHORT							usError = DEVIO_BAD_CONFIG ;
_PDEVIO_CHANNEL_PARAMETERS		psMemStruct;
DEVIO_OBJECT_NUMBER				usIndex;
UCHAR							ucChannel;

	// l'entite null ne peut pas etre supprimee
	if (sPassport.sId.ulObjectNumber != ID_NULL_ENTITY)
	{
		// les parametres ne doivent pas etre utilises
		if (sDevIODb[DEVIO_CHANNEL].ulNumber > 0)
		{
			for (usIndex = 0; usIndex < sDevIODb[DEVIO_CHANNEL].ulNumber && usError != DEVIO_BAD_PARAMETERS; usIndex++)
			{
				if (sDevIODb[DEVIO_CHANNEL].sMem.psChannel[usIndex].usChannelParametersNumber == sPassport.sId.ulObjectNumber)
				{
					usError = DEVIO_BAD_PARAMETERS;
				}
			}
		}

		if (sDevIODb[DEVIO_EQUIPMENT].ulNumber > 0)
		{
			for (usIndex = 0; usIndex < sDevIODb[DEVIO_EQUIPMENT].ulNumber && usError != DEVIO_BAD_PARAMETERS; usIndex++)
			{
				for (ucChannel = 0; ucChannel < DEVIO_MAX_CHANNEL_EQ; ucChannel++)
				{
					if (sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usIndex].ausChannelParametersNumber[ucChannel] == sPassport.sId.ulObjectNumber)
					{
						usError = DEVIO_BAD_PARAMETERS;
						// sortie
						break;
					}
				}
			}
		}

		if (usError != DEVIO_BAD_PARAMETERS)
		{
			psMemStruct = &sDevIODb[DEVIO_CHANNEL_PARAMETERS].sMem.psChannelParameters[sPassport.sId.ulObjectNumber];

			// Supprimer le handle dans le dico, cad mettre à vide le nom 
			psDevIODico[psMemStruct->sHeader.hHandle].aucName[0] = 0;
			DevIODicoMapRemove(sPassport.sId.aucName);

			DEVIO_DECREMENT_VOLUMES(DEVIO_CHANNEL_PARAMETERS);

			// effacement de la structure
			//psMemStruct->sHeader.hHandle = DEVIO_UNSIGNIFIANT_L;
			memset (psMemStruct, 0, sizeof(_DEVIO_CHANNEL_PARAMETERS));	

			// mise à jour du fichier binaire
			// si provient de Devio Exploit, pas de pb
			//usError = DevIODBUpdateBinFile (sPassport.sId.usObjectType);
			usError = DevIODBUpdateBinFile (sPassport, psMemStruct);

			// mise à jour de la DB de DevioStudio
			// si provient de Devio Exploit, verif preallables
		}
	}
	else
	{
		usError = DEVIO_BAD_PARAMETERS;
	}

return (usError);
}


/****************************************************************************
	INTERFACE CANAL
****************************************************************************/
USHORT DevIODBUpdateIC (_DEVIO_PASSPORT sPassport, _PDEVIO_CHANNEL_INTERFACE psDBStruct)
{
USHORT							usError = DEVIO_OK;
_PDEVIO_CHANNEL_INTERFACE		psMemStruct;

	psMemStruct = &sDevIODb[DEVIO_CHANNEL_INTERFACE].sMem.psChannelInterface[sPassport.sId.ulObjectNumber];

	// copie de la structure
	memcpy (psMemStruct, psDBStruct, sizeof(_DEVIO_CHANNEL_INTERFACE));

	// header commun au entité
	//strcpy (psMemStruct->sHeader.aucName, sPassport.sId.aucName);
	psMemStruct->sHeader.hHandle = sPassport.sId.hObjectHandle;

	// pas d'extension, calback, routage: peuvent être initialisés avec les fonctions de màj associées...
	psMemStruct->sHeader.pExtension = NULL ;
	psMemStruct->sHeader.psFctCallBack = NULL ;
	psMemStruct->sHeader.psOutputLink = NULL;

	// A partir de la, entite viable dans la base
	psDevIODico[sPassport.sId.hObjectHandle].usInternalState = DEVIO_START;

	// mise à jour du fichier binaire
	// si provient de Devio Exploit, pas de pb
	//usError = DevIODBUpdateBinFile (sPassport.sId.usObjectType);
	usError = DevIODBUpdateBinFile (sPassport, psMemStruct);

	// mise à jour de la DB de DevioStudio
	// si provient de Devio Exploit, verif preallables

return (usError);
}

USHORT DevIODBDeleteIC (_DEVIO_PASSPORT sPassport)		
{
USHORT					usError = DEVIO_BAD_CONFIG ;
_PDEVIO_CHANNEL_INTERFACE		psMemStruct;
DEVIO_OBJECT_NUMBER		usIndex;
_DEVIO_PASSPORT			sEntityPassport;

	// l'entite null ne peut pas etre supprimee
	if (sPassport.sId.ulObjectNumber != ID_NULL_ENTITY)
	{
		psMemStruct = &sDevIODb[DEVIO_CHANNEL_INTERFACE].sMem.psChannelInterface[sPassport.sId.ulObjectNumber];

		// suppression de tous les canaux
		if (sDevIODb[DEVIO_CHANNEL_INTERFACE].ulNumber > 0)
		{
			for (usIndex = 0; usIndex < sDevIODb[DEVIO_CHANNEL].ulNumber && usError != DEVIO_BAD_PARAMETERS; usIndex++)
			{
				if (sDevIODb[DEVIO_CHANNEL].sMem.psChannel[usIndex].usChannelInterfaceNumber == sPassport.sId.ulObjectNumber)
				{
					// controle de coherence
					if(( psDevIODico[sDevIODb[DEVIO_CHANNEL].sMem.psChannel[usIndex].sHeader.hHandle].usObjectType == DEVIO_CHANNEL )
					&& ( psDevIODico[sDevIODb[DEVIO_CHANNEL].sMem.psChannel[usIndex].sHeader.hHandle].ulObjectNumber == usIndex ))
					{
						if (DevIOGetPassport (sDevIODb[DEVIO_CHANNEL].sMem.psChannel[usIndex].sHeader.aucName, 
											  sDevIODb[DEVIO_CHANNEL].sMem.psChannel[usIndex].sHeader.hHandle,
											  &sEntityPassport)
							!= DEVIO_NOT_FOUND)
						{
							usError = DevIODBDeleteChannel (sEntityPassport);
						}
					}
				}
			}
		}

		if( usError != DEVIO_BAD_PARAMETERS )
		{
			// suppression des abonnements OPC
			if (psMemStruct->sHeader.ulClients & DEVIO_OPC)
				DevIOUnRegisterServerOPC( psMemStruct->sHeader.aucName, &sPassport.sId );

			// Supprimer le handle dans le dico, cad mettre à vide le nom 
			psDevIODico[psMemStruct->sHeader.hHandle].aucName[0] = 0;
			DevIODicoMapRemove(sPassport.sId.aucName);

			DEVIO_DECREMENT_VOLUMES(DEVIO_CHANNEL_INTERFACE);

			// effacement de la structure
			//psMemStruct->sHeader.hHandle = DEVIO_UNSIGNIFIANT_L;
			memset (psMemStruct, 0, sizeof(_DEVIO_CHANNEL_INTERFACE));

			// mise à jour du fichier binaire
			// si provient de Devio Exploit, pas de pb
			//usError = DevIODBUpdateBinFile (sPassport.sId.usObjectType);
			usError = DevIODBUpdateBinFile (sPassport, psMemStruct);

			// mise à jour de la DB de DevioStudio
			// si provient de Devio Exploit, verif preallables
		}
	}
	else
	{
		usError = DEVIO_BAD_PARAMETERS;
	}

return (usError);
}
