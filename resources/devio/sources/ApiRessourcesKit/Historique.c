/***E0***********************************************************************
 *																			*
 *  TECHNILOG                                                               *
 *																			*
 ****E1**********************************************************************
 *																			*
 *	 Nom du fichier 			   : HISTORIQUE.C 							*
 *	 Numero de version			   : 0.00									*
 *	 Date de derniere modification : 08/06/2005								*
 *																			*
 ****E2**********************************************************************
 *																			*
 *	 Description :	Gestion des timers sous Windows                   *
 *																			*
 *																			*
 ****E5**********************************************************************

/****************************************************************************
 *							 Liste des Includes 							*
 ****************************************************************************/
#define _DEVIO_KIT_

#include <Windows.h>

#include <stdio.h>
#include <string.h>

#include "DevIO.h"
#include "DevIOKit.h"
#include "DevIOKitinternal.h"

/****************************************************************************
 *							 Liste des Declarations globales				*
 ****************************************************************************/

/****************************************************************************
 *							 Code des fonctions 							*
 ****************************************************************************/

/***F0***********************************************************************
 *                                                                          *
 *	 Nom Module/Sous Module : DEVIOKIT                                      *
 *   Nom Fonction           : DevIOStartHistoricalRecord					*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Cette fonction demarre la remontee des historiques		*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *    DEVIO_OK		          : Tout s'est bien passé.                      *
 *                              sinon erreur                                *
 *                                                                          *
 *   Parametres d'appel :                                                   *
 *    psHistoricalRequest   : pointeur sur struct histo                     *
 *    phHistoricalHandle: pointeur handle			                        *
 *                                                                          *
 ****F1**********************************************************************
 *                                                                          *
 *   Pseudo code de la fonction :                                           *
 *                                                                          *
 *                                                                          *
 ****F2**********************************************************************/
DEVIO_KIT USHORT DevIOStartHistoricalRecord(PDEVIO_SRV_HISTORICAL psHistoricalRequest, 
											PHANDLE phHistoricalHandle)
    {
    USHORT  usErreur = DEVIO_OK;
	PDEVIO_SRV_HISTORICAL_RECORD psHistoricalTmp;
	DEVIO_SRV_HISTORICAL sHistoricalStart;
	USHORT usLengthMax = 0 ;
	DEVIO_OBJECT_NUMBER usCmp;

	// ED le 9/11/2006 : traiter les valeur de type ARRAY dans les records histo...
	// => on calcule la taille max de stockage des data associables au ARRAY qui doit être allouée
	// = Max(uslenthmax) * DEVIO_MAX_HISTO_RECORD ;
	for(usCmp = 0 ; usCmp < psHistoricalRequest->usNumberOfData ; usCmp++)
	{
		if ((psHistoricalRequest->sObject[usCmp].usType == DEVIO_DATA_STRING ||
			psHistoricalRequest->sObject[usCmp].usType == DEVIO_DATA_ARRAY ||
			psHistoricalRequest->sObject[usCmp].usType == DEVIO_DATA_STRUCTURE) &&
				usLengthMax < psHistoricalRequest->sObject[usCmp].sValue.sBuffer.usLengthMax)
		{
			usLengthMax = psHistoricalRequest->sObject[usCmp].sValue.sBuffer.usLengthMax;
		}
	}

	// ED le 9/11/2006 : allocation du handle = requête + zone des ARRAY
	*phHistoricalHandle = (HANDLE)DevIOMemAlloc(sizeof(DEVIO_SRV_HISTORICAL_RECORD) + 
												(usLengthMax * (DEVIO_MAX_HISTO_RECORD+1)) );

	psHistoricalTmp = (PDEVIO_SRV_HISTORICAL_RECORD)(*phHistoricalHandle);

	memcpy(&psHistoricalTmp->sHeader, &psHistoricalRequest->sHeader, sizeof psHistoricalTmp->sHeader);

	// offset d'écriture des data ARRAY :
	psHistoricalTmp->usOffsetDataArray = 0 ;

	// affecte le pointeur du req histo
	memcpy(&psHistoricalTmp->sHistoricalRequest, psHistoricalRequest,
			sizeof(DEVIO_SRV_HISTORICAL));
	// init du compteur d'enreg à zero
	psHistoricalTmp->usNumberOfRecords = 0;

	// créer un START Histo
	memcpy(&sHistoricalStart, psHistoricalRequest,sizeof(DEVIO_SRV_HISTORICAL));

	// Pour être sur de ne pas décompter les périodes si Histos Peridodiques
	sHistoricalStart.sHeader.usAcces = DEVIO_ASYNCHRONE ;

	sHistoricalStart.usNumberOfData = 0 ; // on ne remonte pas de données

	sHistoricalStart.usState = DEVIO_TASK_START ;
	DevIOGetTime(&sHistoricalStart.sTime);
	DevIOGetTime(&sHistoricalStart.sHeader.sTimeResponse);

	// envoyer au serveur le START Histo
	// ED le 06/01/2008 : pour faciliter la gestion des compteurs API des IOCTRL équipements
	//	DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_HISTORICAL,&sHistoricalStart);
	DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_TASK_HISTORICAL,&sHistoricalStart);

	usErreur = DevIOReqSendL(pszDevIONameServeurKit,
								DEVIO_RID_TASK_HISTORICAL,
								//						ED le 06/01/2008 : DEVIO_RID_HISTORICAL,
								&sHistoricalStart ,
								sizeof(DEVIO_SRV_HISTORICAL),
								DEVIO_PRIORITY_MIDLE_LOW );
    return usErreur;
    }                   

/***F0***********************************************************************
 *                                                                          *
 *	 Nom Module/Sous Module : DEVIOKIT                                      *
 *   Nom Fonction           : DevIOSetHistoricalRecord						*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Cette fonction renseigne le buffer historiques			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *    DEVIO_OK		          : Tout s'est bien passé.                      *
 *                              sinon erreur                                *
 *                                                                          *
 *   Parametres d'appel :                                                   *
 *    hHistoricalHandle: handle												*
 *    psHistoricalRequest   : pointeur sur struct histo                     *
 *                                                                          *
 ****F1**********************************************************************
 *                                                                          *
 *   Pseudo code de la fonction :                                           *
 *                                                                          *
 *                                                                          *
 ****F2**********************************************************************/
DEVIO_KIT USHORT DevIOSetHistoricalRecord(HANDLE hHistoricalHandle,
											_DEVIO_HISTO_RECORD sRecord)
    {
    USHORT  usErreur = DEVIO_OK;
	PDEVIO_SRV_HISTORICAL_RECORD psHistoricalTmp;
	DEVIO_SRV_HISTORICAL sHistoricalRun;
	USHORT usIndiceArray = 0 ;
	PBYTE pbyDataArray;

	psHistoricalTmp = (PDEVIO_SRV_HISTORICAL_RECORD)hHistoricalHandle;

	// créer un RUN Histo
	memcpy(&sHistoricalRun, &psHistoricalTmp->sHistoricalRequest,sizeof(DEVIO_SRV_HISTORICAL));

	// Pour être sur de ne pas décompter les périodes si Histos Peridodiques
	sHistoricalRun.sHeader.usAcces = DEVIO_ASYNCHRONE ;

	// Pour être sur de ne pas décompter les périodes si Histos Peridodiques	sHistoricalRun.sHeader.usAcces = DEVIO_ASYNCHRONE ;
	sHistoricalRun.usNumberOfData = 0 ; // on ne remonte pas de données

	// affecte l'enreg
	memcpy(&psHistoricalTmp->sRecord[psHistoricalTmp->usNumberOfRecords], 
								&sRecord,	sizeof(_DEVIO_HISTO_RECORD));

	// ED : le 9/11/2006 traiter les valeurs de type tableaux
	if((sRecord.usObjectType == DEVIO_DATA_ARRAY) || 
		(sRecord.usObjectType == DEVIO_DATA_STRING) ||
		(sRecord.usObjectType == DEVIO_DATA_STRUCTURE) )
	{
		// il faut copier les data de l'ARRAY...
		// début de zone réservé pour les data ARRAY, en fin de requête
		pbyDataArray = (PBYTE)(psHistoricalTmp + 1);
		
		// copier derrière les data existantes
		memcpy(&pbyDataArray[psHistoricalTmp->usOffsetDataArray],
				sRecord.sValue.sBuffer.pvData,
				sRecord.sValue.sBuffer.usLength);

		// pour debug et visu, car les pointeurs sont recalés par le server
		psHistoricalTmp->sRecord[psHistoricalTmp->usNumberOfRecords].sValue.sBuffer.pvData =
			&pbyDataArray[psHistoricalTmp->usOffsetDataArray] ;

		// augmenter la taille des data array écrite...
		psHistoricalTmp->usOffsetDataArray += sRecord.sValue.sBuffer.usLength;
	}

	// si buffer pas plein
	if(psHistoricalTmp->usNumberOfRecords < DEVIO_MAX_HISTO_RECORD )
	{
		psHistoricalTmp->usNumberOfRecords++;
	}
	else
	{
		// @@ BG on incremente pour le dernier
		psHistoricalTmp->usNumberOfRecords++;

		sHistoricalRun.usState = DEVIO_TASK_RUN ;
		DevIOGetTime(&sHistoricalRun.sTime);
		DevIOGetTime(&sHistoricalRun.sHeader.sTimeResponse);

		// envoyer les au serveur le RUN Histo
		
		// ED le 06/01/2008 : pour faciliter la gestion des compteurs API des IOCTRL équipements
		// DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_HISTORICAL,&sHistoricalRun);
		DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_TASK_HISTORICAL,&sHistoricalRun);

		usErreur = DevIOReqSendL(pszDevIONameServeurKit,
									DEVIO_RID_TASK_HISTORICAL,
									//								// ED le 06/01/2008 : DEVIO_RID_HISTORICAL,
									&sHistoricalRun ,
									sizeof(DEVIO_SRV_HISTORICAL),
									DEVIO_PRIORITY_MIDLE_LOW );


		DevIOGetTime(&psHistoricalTmp->sHeader.sTimeResponse);

		// envoyer les au serveur le RUN Histo
		DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_HISTORICAL_RECORD, psHistoricalTmp);
	
		// envoyer les enreg au serveur
		usErreur = DevIOReqSendL(pszDevIONameServeurKit,
								DEVIO_RID_HISTORICAL_RECORD,
								psHistoricalTmp ,
								// requête et data ARRAY écrite
								sizeof(DEVIO_SRV_HISTORICAL_RECORD) 
									+ psHistoricalTmp->usOffsetDataArray,
								DEVIO_PRIORITY_MIDLE_LOW );

		// on remet le compteur à zero pour le prochain
		psHistoricalTmp->usNumberOfRecords = 0;
		// offset d'écriture des data ARRAY :
		psHistoricalTmp->usOffsetDataArray = 0 ;
	}

    return usErreur;
    }                   

/***F0***********************************************************************
 *                                                                          *
 *	 Nom Module/Sous Module : DEVIOKIT                                      *
 *   Nom Fonction           : DevIOStopHistoricalRecord						*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  : Cette fonction stop la remontee des historiques			*
 *                                                                          *
 *   Valeurs de retour :                                                    *
 *                                                                          *
 *    DEVIO_OK		          : Tout s'est bien passé.                      *
 *                              sinon erreur                                *
 *                                                                          *
 *   Parametres d'appel :                                                   *
 *    hHistoricalHandle: handle												*
 *    usStatus : Etat de la reception histo				                    *
 *                                                                          *
 ****F1**********************************************************************
 *                                                                          *
 *   Pseudo code de la fonction :                                           *
 *                                                                          *
 *                                                                          *
 ****F2**********************************************************************/
DEVIO_KIT USHORT DevIOStopHistoricalRecord(HANDLE hHistoricalHandle,USHORT usStatus)
    {
    USHORT  usErreur = DEVIO_BAD_PARAMETERS;
	// si encore des enreg a envoyer
	PDEVIO_SRV_HISTORICAL_RECORD psHistoricalTmp;
	DEVIO_SRV_HISTORICAL sHistoricalStop;

	psHistoricalTmp = (PDEVIO_SRV_HISTORICAL_RECORD)hHistoricalHandle;


	// créer un STOP Histo
	memcpy(&sHistoricalStop, &psHistoricalTmp->sHistoricalRequest,sizeof(DEVIO_SRV_HISTORICAL));

	// Pour être sur de ne pas décompter les périodes si Histos Peridodiques
	sHistoricalStop.sHeader.usAcces = DEVIO_ASYNCHRONE ;

	sHistoricalStop.usNumberOfData = 0 ; // on ne remonte pas de données

	if(psHistoricalTmp->usNumberOfRecords >0)
	{
		sHistoricalStop.usState = DEVIO_TASK_RUN ;
		DevIOGetTime(&sHistoricalStop.sTime);

		DevIOGetTime(&sHistoricalStop.sHeader.sTimeResponse);

		// envoyer les au serveur le RUN Histo
		// ED le 06/01/2008 : pour faciliter la gestion des compteurs API des IOCTRL équipements
		// DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_HISTORICAL,&sHistoricalStop);
		DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_TASK_HISTORICAL,&sHistoricalStop);

		usErreur = DevIOReqSendL(pszDevIONameServeurKit,
									// ED le 06/01/2008 :  DEVIO_RID_HISTORICAL,
									DEVIO_RID_TASK_HISTORICAL,
									&sHistoricalStop ,
									sizeof(DEVIO_SRV_HISTORICAL),
									DEVIO_PRIORITY_MIDLE_LOW );

		DevIOGetTime(&psHistoricalTmp->sHeader.sTimeResponse);

		// envoyer les au serveur le RUN Histo
		DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_HISTORICAL_RECORD,psHistoricalTmp);

		// envoyer les enreg au serveur
		usErreur = DevIOReqSendL(pszDevIONameServeurKit,
								DEVIO_RID_HISTORICAL_RECORD,
								psHistoricalTmp ,
								sizeof(DEVIO_SRV_HISTORICAL_RECORD) 
									+ psHistoricalTmp->usOffsetDataArray,
								DEVIO_PRIORITY_MIDLE_LOW );

	}

	DevIOGetTime(&sHistoricalStop.sTime);

	sHistoricalStop.usState = DEVIO_TASK_STOP ;
	DevIOGetTime(&sHistoricalStop.sTime);
	DevIOGetTime(&sHistoricalStop.sHeader.sTimeResponse);

	// envoyer les au serveur le RUN Histo
	
	// ED le 06/01/2008 : pour faciliter la gestion des compteurs API des IOCTRL équipements
	// DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_HISTORICAL,&sHistoricalStop);
	DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_TASK_HISTORICAL,&sHistoricalStop);

	// envoyer les au serveur le STOP Histo
	usErreur = DevIOReqSendL(pszDevIONameServeurKit,
								DEVIO_RID_TASK_HISTORICAL,
								//			ED le 06/01/2008 :  DEVIO_RID_HISTORICAL,
								&sHistoricalStop ,
								sizeof(DEVIO_SRV_HISTORICAL),
								DEVIO_PRIORITY_MIDLE_LOW );

	// liberation de la mem
	DevIOMemFree((PCHAR)psHistoricalTmp);

    return usErreur;
    }                   

