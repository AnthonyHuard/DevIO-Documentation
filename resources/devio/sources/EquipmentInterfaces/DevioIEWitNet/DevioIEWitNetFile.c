//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: (33) 1 69 18 73 00				              |
//                      Fax:   (33) 1 69 07 85 53					          |
//                                                                            |
//                     Copyright (C) TECHNILOG 2005							  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------
/******************************************************************************/
/**																		     **/
/** FILE NAME: DEVIOWitDivers.c								V1.0		     **/	
/**																		     **/
/**   COMMENTS:															     **/
/**																		     **/
/**  Fct pour l'autodécouverte des WIT.
/**																		     **/
/**																			 **/
/**		WINDOWS :		
/**																		     **/
/**   REFERENCES  :														     **/
/**																		     **/
/** (c) Technilog - Gif Sur Yvette -							2007		 **/
/**--------------------------------------------------------------------------**/																	
/**	Historicals Informations :												 **/
/******************************************************************************/

#include <windows.h>	      

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>
#include <conio.h>

#include <sys\types.h>
#include <sys\stat.h>

#include "DevIO.h"
#include "DevIOKit.h"
#include "DevIOIdParameters.h"
#include "DevIOKitXmlTimeZone.h"

#include "DevIOIEWitnet.h"

extern DEVIO_WIT_GLOBAL_INFOS sDevioIEWit;		  // context global de fonctionnement
extern PDEVIO_EQUIP_WIT       pCtxEquip;          //contexte par equipements

extern USHORT DevioWITGetRequestInQueue(PDEVIO_EQUIP_WIT pCtxEquip,PVOID * ppRequest,PUSHORT pusRid,PULONG pulLength,PUSHORT pusPriority);
extern INT  DevioWITReturnTypeOfNextRequestIn2Queue(PDEVIO_EQUIP_WIT pCtxEquip);
extern USHORT DevioWitChannelSend(	PSZ pszChannelInterface,
							PSZ pszChannelAddress,
							PSZ pszEquipmentCallAddress,
							PSZ pszEquipmentAddress,
							ULONG  ulTimeOut,
							USHORT usLenLPDUSend,
							PBYTE  pbyLPDUSend,
							BOOL   bSequence,
							BOOL   bIncoming);

// formate la commade (Générale)
extern USHORT DevioWITEncodeRequest(PVOID pRequest,USHORT usRid ,PSZ pszPDUSend,PUSHORT usLenPDUSend,PDEVIO_EQUIP_WIT pCtxEq);
// decode la reponse (Générale)
extern USHORT DevioWITDecodeRequest(PVOID pRequest,USHORT usRid,PSZ pszPDUReceive,USHORT usLenPDUReceive,PDEVIO_EQUIP_WIT pCtxEq);
extern VOID AckRequestWithState(PVOID pRequest,USHORT usRid,USHORT usError);
extern USHORT WITGetTypeRequest(PVOID pRequest,USHORT usRid, PUSHORT pusTypeEchange, PSZ pszCodeTrame);
extern USHORT WITCalculDateFin(USHORT usDayStart, USHORT usMonthStart,USHORT usNbJour, PUSHORT pusDayEnd, PUSHORT pusMonthEnd);
extern USHORT WITCalculNbJours(USHORT usDayStart, USHORT usMonthStart, USHORT usDayEnd, USHORT usMonthEnd, PUSHORT pusNbJour);
extern USHORT WITAnalyseQuartHeure(PSZ pszChaine, PWIT_TIME_PERIOD_RECORD psWitTimePeriod);
extern USHORT WITBuildDataAdresseRessDay (PSZ pszAddress,	 enum e_DevIOTimeZoneIdDay usNumJour);
extern USHORT WITSendServerPlanningForClip(PDEVIO_EQUIP_WIT pCtxEqt, PDEVIO_SRV_READ	psSrvRead);
extern USHORT WITSendServerPlanningForEasy(PDEVIO_EQUIP_WIT pCtxEqt, PDEVIO_SRV_READ	psSrvRead);
extern USHORT WitAffecteIndexLabel(PDEVIO_TIME_ZONE_PLANNING pPlanning, PWIT_INDEX_PERIOD_RECORD	pIndexPeriodRecord);


INT ActEmetProgHorPE(PVOID pvData)
{
INT iEvt = DEVIO_STATEMACHINE_OK;
PDEVIO_EQUIP_WIT pCtxEq = NULL;
USHORT usErreur, usCmp, usCmpData; 
PDEVIO_SRV_FILE		pReqEquipmentFile = NULL;
CHAR	achAdresse[DEVIO_LEN_ADDRESS+1];
USHORT usNbElt;
//USHORT usNbEltRestant ;
ULONG	ulLenRequest; 
BOOL bRequeteAfaire = FALSE;
BOOL bClip = FALSE, bEasy = FALSE;
PDEVIO_SRV_READ		psSrvRead = NULL;
PEXCEPTION_RECORD_REQUEST		psExceptionRequestTmp = NULL;
ULONG ulTailleInitData;
PUSHORT pusDataBuffer = NULL;
 

	pCtxEq = (PDEVIO_EQUIP_WIT)	pvData;

	pReqEquipmentFile = (PDEVIO_SRV_FILE) pCtxEq->pRequest;
	
	DevIOScreenMsg(DEVIO_SCR_GREEN,"\nActEmetProgHorPE(%s) ",pCtxEq->achNameStateMachine);

		
	// AFAIRE
	// ?? tester si on repart à zero dans l'autodécouverte des ressources
	// pCtxEq->usNumRessForDiscovery = pCtxEq->usNumRessStart;
	// ou si continue
	// idem pour trace
	// pCtxEq->usNumTraceForDiscovery = pCtxEq->usNumTraceStart;

	// test sur le type d'équipement
	switch(pCtxEq->usTypeEqt)
	{
		case CLIPN: 
		case CLIP:
			// c'est un CLIP 
			bClip = TRUE;
			if((pCtxEq->usNumListExceptForFile-1)<pCtxEq->usNumListExceptEnd)
			{
				bRequeteAfaire = TRUE;
			}
			break;

		case EASY: 
			// c'est un EASY
			bEasy = TRUE;
			if((pCtxEq->usNumRessForProg-1)<pCtxEq->usNumRessEndProg)
			{
//				usNbEltRestant = pCtxEq->usNumRessEndProg - pCtxEq->usNumRessForProg + 1;
//				usNbElt = (usNbEltRestant < pCtxEq->usNbRessInReqProg) ? usNbEltRestant :pCtxEq->usNbRessInReqProg ;
//				usNbElt++; // pour la classe
				usNbElt = 3;
				bRequeteAfaire = TRUE;
			}
			break;
	}


	
	if(bRequeteAfaire)
	{
		if (bClip)
		{
			usNbElt = MAX_EXCEPTION_CLIP*3 +1 ;
			// allocation complete de la requete
			// DEVIO_SRV_READ + n elt (donc n-1 car premier compris dans la structure DEVIO_SRV_READ)
			ulLenRequest = sizeof(DEVIO_SRV_READ) +  ((usNbElt - 1) * sizeof(DEVIO_SRV_OBJECT));

			psSrvRead = (PDEVIO_SRV_READ)DevIOMemAlloc(ulLenRequest) ;

			//if(psSrvRead)
			memset(&psSrvRead->sHeader,0,sizeof(psSrvRead->sHeader));

			// type lecture ASYNCHRONE
			psSrvRead->sHeader.usAcces	= DEVIO_ASYNCHRONE ;
			// RAZ des status
			memset(&psSrvRead->sHeader.sStatus,0,sizeof(_DEVIO_STATUS) ) ;

			//les HANDLE  sont inconnus puisque non sollicités,
			psSrvRead->hEquipmentHandle				= DEVIO_NO_HANDLE ;
			psSrvRead->hBlocHandle					= DEVIO_NO_HANDLE ;
			psSrvRead->sHeader.sPassport.ulNumBloc	= DEVIO_UNSIGNIFIANT;

			// type d'I/O
			psSrvRead->usBlocTypeIO = DEVIO_INPUT_OUTPUT ;

			// Nombre d'infos du bloc..
			psSrvRead->usNumberOfData = usNbElt;  

			// Infos de l'équipement
			// on recopie l'adresse issue de la demande
			strcpy(psSrvRead->aucEquipmentAddress,
					pReqEquipmentFile->aucEquipmentAddress);

			// on recopie le call adresse issu de la demande
			strcpy(psSrvRead->aucEquipmentCallAddress,
					pReqEquipmentFile->aucEquipmentCallAddress);

			// on recopie les parametres issus de la demande
			strcpy(psSrvRead->aucEquipmentParameters,
					pReqEquipmentFile->aucEquipmentParameters);

			// Bloc associé aux informations de la requete PE
			strcpy(psSrvRead->aucBlocAddress, WIT_ADR_PE);
			
			usCmpData = 0;

			// le type 
			psSrvRead->sObject[usCmpData].usType = DEVIO_DATA_USHORT;
			// le type IO
			psSrvRead->sObject[usCmpData].usTypeIO =  DEVIO_INPUT_OUTPUT;

			// on modifie les adresses
			//memset(psSrvRead->sObject[usCmp].sValue,0,sizeof(_DEVIO_VALUE));
			// N° liste
			memset(achAdresse,0,DEVIO_LEN_ADDRESS);
			sprintf(achAdresse,"%d", pCtxEq->usNumListExceptForFile);
			strcat(psSrvRead->sObject[usCmpData].aucAddress, achAdresse);
			psSrvRead->sObject[usCmpData].sValue.us = pCtxEq->usNumListExceptForFile;

			if(pCtxEq->usNumListExceptForFile==1)
			{
				psExceptionRequestTmp = pCtxEq->psException1Request;
			}
			else
			{
				psExceptionRequestTmp = pCtxEq->psException2Request;
			}

			for(usCmp = 1 ; usCmp <= MAX_EXCEPTION_CLIP ; usCmp++)
			{

				// on passe à l'objet suivant
				usCmpData++;
				// le type 
				psSrvRead->sObject[usCmpData].usType = DEVIO_DATA_USHORT;
				// le type IO
				psSrvRead->sObject[usCmpData].usTypeIO =  DEVIO_INPUT_OUTPUT;
				// on modifie les adresses
				//memset(psSrvRead->sObject[usCmp].sValue,0,sizeof(_DEVIO_VALUE));
				// Jour
				memset(achAdresse,0,DEVIO_LEN_ADDRESS);
				sprintf(achAdresse,"%s%d", WIT_ADR_PE_DATE_J, usCmp);
				strcat(psSrvRead->sObject[usCmpData].aucAddress, achAdresse);
				//Affectation 
				if(!pCtxEq->bReadProg) 
				{
					psSrvRead->sObject[usCmpData].sValue.us = psExceptionRequestTmp->sExceptionRecord[usCmp-1].usStartDateJour;	

				}

				// on passe à l'objet suivant
				usCmpData++;
				// le type 
				psSrvRead->sObject[usCmpData].usType = DEVIO_DATA_USHORT;
				// le type IO
				psSrvRead->sObject[usCmpData].usTypeIO =  DEVIO_INPUT_OUTPUT;
				// on modifie les adresses
				//memset(psSrvRead->sObject[usCmp].sValue,0,sizeof(_DEVIO_VALUE));
				// Mois
				memset(achAdresse,0,DEVIO_LEN_ADDRESS);
				sprintf(achAdresse,"%s%d", WIT_ADR_PE_DATE_M, usCmp);
				strcat(psSrvRead->sObject[usCmpData].aucAddress, achAdresse);
				//Affectation 
				if(!pCtxEq->bReadProg) 
				{
					psSrvRead->sObject[usCmpData].sValue.us = psExceptionRequestTmp->sExceptionRecord[usCmp-1].usStartDateMois;
				}
				// on passe à l'objet suivant
				usCmpData++;
				// le type 
				psSrvRead->sObject[usCmpData].usType = DEVIO_DATA_USHORT;
				// le type IO
				psSrvRead->sObject[usCmpData].usTypeIO =  DEVIO_INPUT_OUTPUT;
				// on modifie les adresses
				//memset(psSrvRead->sObject[usCmp].sValue,0,sizeof(_DEVIO_VALUE));
				// Nb Jour
				memset(achAdresse,0,DEVIO_LEN_ADDRESS);
				sprintf(achAdresse,"%s%d", WIT_ADR_PE_JOUR, usCmp);
				strcat(psSrvRead->sObject[usCmpData].aucAddress, achAdresse);
				//Affectation 
				if(!pCtxEq->bReadProg)
				{
					//calcule du nbre de jours
					WITCalculNbJours(psExceptionRequestTmp->sExceptionRecord[usCmp-1].usStartDateJour,
									 psExceptionRequestTmp->sExceptionRecord[usCmp-1].usStartDateMois,
									 psExceptionRequestTmp->sExceptionRecord[usCmp-1].usStopDateJour,
									 psExceptionRequestTmp->sExceptionRecord[usCmp-1].usStopDateMois,
									 &psSrvRead->sObject[usCmpData].sValue.us);
					 
				}
					
				
			}

			// on incremente le N° de liste exception
			pCtxEq->usNumListExceptForFile++;
		}
		else if (bEasy)
		{
			// allocation complete de la requete
			// DEVIO_SRV_READ + n elt (donc n-1 car premier compris dans la structure DEVIO_SRV_READ)
			ulLenRequest = sizeof(DEVIO_SRV_READ) +  ((usNbElt - 1) * sizeof(DEVIO_SRV_OBJECT)) + MAX_RESSOURCE_EASY * sizeof(USHORT); //AFAIRE 9999 peut être bcp !!

			psSrvRead = (PDEVIO_SRV_READ)DevIOMemAlloc(ulLenRequest) ;

			//if(psSrvRead)
			memset(&psSrvRead->sHeader,0,sizeof(psSrvRead->sHeader));

			// type lecture ASYNCHRONE
			psSrvRead->sHeader.usAcces	= DEVIO_ASYNCHRONE ;
			// RAZ des status
			memset(&psSrvRead->sHeader.sStatus,0,sizeof(_DEVIO_STATUS) ) ;

			//les HANDLE  sont inconnus puisque non sollicités,
			psSrvRead->hEquipmentHandle				= DEVIO_NO_HANDLE ;
			psSrvRead->hBlocHandle					= DEVIO_NO_HANDLE ;
			psSrvRead->sHeader.sPassport.ulNumBloc	= DEVIO_UNSIGNIFIANT;

			// type d'I/O
			psSrvRead->usBlocTypeIO = DEVIO_INPUT_OUTPUT ;

			// Nombre d'infos du bloc..
			psSrvRead->usNumberOfData = usNbElt;  

			// Infos de l'équipement
			// on recopie l'adresse issue de la demande
			strcpy(psSrvRead->aucEquipmentAddress,
					pReqEquipmentFile->aucEquipmentAddress);

			// on recopie le call adresse issu de la demande
			strcpy(psSrvRead->aucEquipmentCallAddress,
					pReqEquipmentFile->aucEquipmentCallAddress);

			// on recopie les parametres issus de la demande
			strcpy(psSrvRead->aucEquipmentParameters,
					pReqEquipmentFile->aucEquipmentParameters);

			// Bloc associé aux informations de la requete eRESSL
			strcpy(psSrvRead->aucBlocAddress, WIT_ADR_eRESSLALL);
			
			// objet Classe
			usCmpData = 0;

			// le type 
			psSrvRead->sObject[usCmpData].usType = DEVIO_DATA_USHORT;
			// le type IO
			psSrvRead->sObject[usCmpData].usTypeIO =  DEVIO_INPUT_OUTPUT;
			sprintf(psSrvRead->sObject[usCmpData].aucAddress,"%s", WIT_ADR_eRESSL_CLASSE_RESS);
			if (pCtxEq->usNumRessForProg == (MAX_RESSOURCE_EASY -1) )
			{
				// planning quotidien
				psSrvRead->sObject[usCmpData].sValue.us = 340; 
			}
			else if (pCtxEq->usNumRessForProg == MAX_RESSOURCE_EASY )
			{
				// planning hebdo
				psSrvRead->sObject[usCmpData].sValue.us = 341; 
			}

/*
			for(usCmp = 1 ; usCmp <= usNbElt ; usCmp++)
			{
				// le type 
				psSrvRead->sObject[usCmp].usType = DEVIO_DATA_USHORT;
				// le type IO
				psSrvRead->sObject[usCmp].usTypeIO =  DEVIO_INPUT;

				sprintf(psSrvRead->sObject[usCmp].aucAddress,"%d", pCtxEq->usNumRessForProg);
				pCtxEq->usNumRessForProg++;
			}
*/
			// objet suivant NB de ressource
			usCmpData++;
			// le type 
			psSrvRead->sObject[usCmpData].usType = DEVIO_DATA_USHORT;
			// le type IO
			psSrvRead->sObject[usCmpData].usTypeIO =  DEVIO_INPUT;
			//adresse
			sprintf(psSrvRead->sObject[usCmpData].aucAddress,"%s", WIT_ADR_eRESSL_NB_RESS);

			// objet suivant liste des ressources
			usCmpData++;
			// le type 
			psSrvRead->sObject[usCmpData].usType = DEVIO_DATA_ARRAY;
			// le type IO
			psSrvRead->sObject[usCmpData].usTypeIO =  DEVIO_INPUT;
			//adresse
			sprintf(psSrvRead->sObject[usCmpData].aucAddress,"%s", WIT_ADR_eRESSL_LISTE_RESS);

			ulTailleInitData = sizeof(DEVIO_SRV_READ) +  ((usNbElt - 1) * sizeof(DEVIO_SRV_OBJECT));
			
			pusDataBuffer = (PUSHORT)((PUCHAR)(psSrvRead) + ulTailleInitData) ;
			
			// init du pointeur de donnnee type tableau
			psSrvRead->sObject[usCmpData].sValue.sBuffer.pvData  = pusDataBuffer;

			// la taille max
			psSrvRead->sObject[usCmpData].sValue.sBuffer.usLengthMax = MAX_RESSOURCE_EASY;

			pCtxEq->usNumRessForProg++;
		}
		pCtxEq->pRequestForDiscoveryOrFile = psSrvRead;

		usErreur = DevioWITEncodeRequest(pCtxEq->pRequestForDiscoveryOrFile,
										pCtxEq->usRidForDiscoveryOrFile,
										pCtxEq->abyLPDUSend,
										&(pCtxEq->usLenLPDUSend),
										pCtxEq);

		if(!usErreur)
		{
			//ON place dans la file D'ENVOI

			pCtxEq->usCurrentRetry = 0;

			switch(pCtxEq->usRid)
			{
				case DEVIO_RID_FILE:
					usErreur = DevioWitChannelSend(pReqEquipmentFile->sHeader.aucChannelInterface,
								pReqEquipmentFile->sHeader.aucChannelAddress,
								pReqEquipmentFile->aucEquipmentCallAddress,
								pCtxEq->aucEquipmentAddress,
								pCtxEq->ulTimeOut, // AFAIRE ??
								pCtxEq->usLenLPDUSend,
								pCtxEq->abyLPDUSend,
								FALSE,
								pCtxEq->bIncoming);
					break;

			}
			if(usErreur)
			{
				if(sDevioIEWit.bScreen)
					DevIOScreenMsg(DEVIO_SCR_RED,
						   "\n PLANNING : ERROR [%s] fct DevioWitChannelSend return(%d,%s)",
							pCtxEq->achNameStateMachine,
							usErreur,
							DevIOStatus2Text(usErreur));
				AckRequestWithState(pCtxEq->pRequest,pCtxEq->usRid,usErreur);

				DevIOReqSendL(sDevioIEWit.aucServerName,pCtxEq->usRid,pCtxEq->pRequest,
												pCtxEq->ulLength,pCtxEq->usPriority);
				if(sDevioIEWit.bScreen)
					DevIOScreenReq(DEVIO_RESPONSE, pCtxEq->usRid,pCtxEq->pRequest);
				// on libère le service puisqu'il est acquitté
				DevIOMemFree(pCtxEq->pRequest);
				iEvt = EVT_FILE_NOT_OK;
				// on désalloue
				DevIOMemFree((PCHAR)psSrvRead);

			}
		}
		else
		{
			if(sDevioIEWit.bScreen)
				DevIOScreenMsg(DEVIO_SCR_RED,
						   "\n PLANNING : ERROR [%s] fct DevioWITEncodeRequest return(%d,%s)",
							pCtxEq->achNameStateMachine,
							usErreur,
							DevIOStatus2Text(usErreur));
			AckRequestWithState(pCtxEq->pRequest,pCtxEq->usRid,usErreur);

			DevIOReqSendL(sDevioIEWit.aucServerName,pCtxEq->usRid,pCtxEq->pRequest,
												pCtxEq->ulLength,pCtxEq->usPriority);
			if(sDevioIEWit.bScreen)
				DevIOScreenReq(DEVIO_RESPONSE, pCtxEq->usRid,pCtxEq->pRequest);
			// on libère le service puisqu'il est acquitté
			DevIOMemFree(pCtxEq->pRequest);
			iEvt = EVT_FILE_NOT_OK;
			
			// on désalloue
			DevIOMemFree((PCHAR)psSrvRead);
		}

	}
	else
	{
		// on a terminé avec la requete PE pour les listes d'exceptions 
		DevIOScreenMsg(DEVIO_SCR_BLACK,
			   "\n PLANNING : PE End for ActEmetProgHorPE");
		// on remet le N° de ressource à sa valeur de départ
		pCtxEq->usNumListExceptForFile = pCtxEq->usNumListExceptStart;
		// on y va pour la requete PB pour les programmes
		iEvt = EVT_FILE_PB;

	}

	

	
	return(iEvt);
}


INT	ActRepProgHorPE(PVOID pvData)
{
INT iEvt = DEVIO_STATEMACHINE_OK;
PDEVIO_EQUIP_WIT pCtxEq;
USHORT usErreur, usTypeRequest, usCmp, usCmpData;
PDEVIO_SRV_READ		psSrvRead;
PDEVIO_SRV_FILE		pReqEquipmentFile;
CHAR pszCodeRequest[DEVIO_LEN_ADDRESS+1];

	pCtxEq = (PDEVIO_EQUIP_WIT)	pvData;

	if(sDevioIEWit.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nActRepProgHorPE(%s) ",pCtxEq->achNameStateMachine);
	
	// On traite la réponse

	usErreur = DevioWITDecodeRequest(	pCtxEq->pRequestForDiscoveryOrFile,
										pCtxEq->usRidForDiscoveryOrFile,
										pCtxEq->pszLPDUReceive,
										pCtxEq->usLenLPDUReceive,
										pCtxEq);
	if(usErreur)
	{
		if(sDevioIEWit.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,
						   "\nERROR [%s] fct DevioWITDecodeRequest for RepProgHorPE returns(%d,%s)",
							pCtxEq->achNameStateMachine,
							usErreur,
							DevIOStatus2Text(usErreur));
		// réponse de type Statut : aucune exception paramétrée dans la plage
		// ou réponse à une ecriture incorrecte
		// on positionne l'événement
		iEvt = EVT_FILE_PE ;


	}
	else
	{
		// on analyse
		psSrvRead = (PDEVIO_SRV_READ)pCtxEq->pRequestForDiscoveryOrFile ;

		// on détermine le type d'échanges : type lecture / ecriture...
		usErreur = WITGetTypeRequest(pCtxEq->pRequestForDiscoveryOrFile, pCtxEq->usRidForDiscoveryOrFile, &usTypeRequest, pszCodeRequest);

		// si pas d'erreur
		if(usErreur == DEVIO_OK)
		{
			switch(usTypeRequest)
			{

			case WIT_REQ_R_PE:
				// réponse à PE pour les exceptions
				DevIOScreenMsg(DEVIO_SCR_BLACK,"\n PLANNING : WIT Response Request PE? for exceptions <%s> <%s>",
										psSrvRead->aucEquipmentAddress,
										psSrvRead->aucEquipmentCallAddress) ;

				pReqEquipmentFile = (PDEVIO_SRV_FILE ) pCtxEq->pRequest;

				
				usCmpData = 0; //  N° liste exception
				//en fct du décodage de réponse PE
				if (psSrvRead->sObject[usCmpData].sValue.us == 1) 
				{

					//on passe à l'objet suivant
					usCmpData ++;

					if (pCtxEq->psException1Request) 
					{
						for(usCmp = 1 ; usCmp <= MAX_EXCEPTION_CLIP ; usCmp++)
						{
					
							pCtxEq->psException1Request->sExceptionRecord[usCmp-1].usNumException =	usCmp ;	
							pCtxEq->psException1Request->sExceptionRecord[usCmp-1].usStartDateJour =	psSrvRead->sObject[usCmpData].sValue.us	;	
							pCtxEq->psException1Request->sExceptionRecord[usCmp-1].usStartDateMois =	psSrvRead->sObject[usCmpData+1].sValue.us ;	
							// on calcule la date de fin
							if (psSrvRead->sObject[usCmpData+2].sValue.us != 0)
							{
								WITCalculDateFin(psSrvRead->sObject[usCmpData].sValue.us,
											  psSrvRead->sObject[usCmpData+1].sValue.us,
											  psSrvRead->sObject[usCmpData+2].sValue.us,
											  &pCtxEq->psException1Request->sExceptionRecord[usCmp-1].usStopDateJour,
											  &pCtxEq->psException1Request->sExceptionRecord[usCmp-1].usStopDateMois);
							}
						
							// on passe à la série suivante
							usCmpData = usCmpData+3; // Jour + Mois + NbJour
	}				
					

					}
				}
				else if (psSrvRead->sObject[usCmpData].sValue.us == 2) 
				{

					//on passe à l'objet suivant
					usCmpData ++;

					if (pCtxEq->psException2Request) 
					{
						for(usCmp = 1 ; usCmp <= MAX_EXCEPTION_CLIP ; usCmp++)
						{
					
							pCtxEq->psException2Request->sExceptionRecord[usCmp-1].usNumException =	usCmp ;	
							pCtxEq->psException2Request->sExceptionRecord[usCmp-1].usStartDateJour =	psSrvRead->sObject[usCmpData].sValue.us	;	
							pCtxEq->psException2Request->sExceptionRecord[usCmp-1].usStartDateMois =	psSrvRead->sObject[usCmpData+1].sValue.us ;	
							// on calcule la date de fin
							if (psSrvRead->sObject[usCmpData+2].sValue.us != 0)
							{
								WITCalculDateFin(psSrvRead->sObject[usCmpData].sValue.us,
											  psSrvRead->sObject[usCmpData+1].sValue.us,
											  psSrvRead->sObject[usCmpData+2].sValue.us,
											  &pCtxEq->psException2Request->sExceptionRecord[usCmp-1].usStopDateJour,
											  &pCtxEq->psException2Request->sExceptionRecord[usCmp-1].usStopDateMois);
							}					
							// on passe à la série suivante
							usCmpData = usCmpData+3; // Jour + Mois + NbJour
						}				
					

					}
				}

				// on positionne l'événement
				iEvt = EVT_FILE_PE ;

				break;

			case WIT_REQ_R_eRESSL:

				for(usCmp = 1 ; usCmp <= psSrvRead->usNumberOfData ; usCmp++)
				{
					usCmpData = pCtxEq->psRessProgHoraire->usNumberOfElements;
					//sauvegarde si la ress est un prog horaire
					if (psSrvRead->sObject[usCmp].sValue.us == 340)
					{
						// prog quotidien
						pCtxEq->psRessProgHoraire->sRessourcePH[usCmpData].usClasse = 340;
						pCtxEq->psRessProgHoraire->sRessourcePH[usCmpData].usNumRess = atoi(psSrvRead->sObject[usCmp].aucAddress);
						pCtxEq->psRessProgHoraire->usNumberOfElements++;
					}
					else if (psSrvRead->sObject[usCmp].sValue.us == 341)
					{
						// prog hebdo
						pCtxEq->psRessProgHoraire->sRessourcePH[usCmpData].usClasse = 341;
						pCtxEq->psRessProgHoraire->sRessourcePH[usCmpData].usNumRess = atoi(psSrvRead->sObject[usCmp].aucAddress);
						pCtxEq->psRessProgHoraire->usNumberOfElements++;
					}


				}				
				// on positionne l'événement
				iEvt = EVT_FILE_PE ;
				break;
			case WIT_REQ_R_eRESSLALL:
								
				for(usCmp = 0 ; usCmp < psSrvRead->sObject[1].sValue.us ; usCmp++)
				{
					usCmpData = pCtxEq->psRessProgHoraire->usNumberOfElements;
					//sauvegarde si la ress est un prog horaire
					if (psSrvRead->sObject[0].sValue.us == 340)
					{
						// prog quotidien
						pCtxEq->psRessProgHoraire->sRessourcePH[usCmpData].usClasse = 340;
						pCtxEq->psRessProgHoraire->sRessourcePH[usCmpData].usNumRess = ((PUSHORT)psSrvRead->sObject[2].sValue.sBuffer.pvData)[usCmp];
						pCtxEq->psRessProgHoraire->usNumberOfElements++;
					}
					else if (psSrvRead->sObject[0].sValue.us == 341)
					{
						// prog hebdo
						pCtxEq->psRessProgHoraire->sRessourcePH[usCmpData].usClasse = 341;
						pCtxEq->psRessProgHoraire->sRessourcePH[usCmpData].usNumRess = ((PUSHORT)psSrvRead->sObject[2].sValue.sBuffer.pvData)[usCmp];
						pCtxEq->psRessProgHoraire->usNumberOfElements++;
					}


				}				

				// on positionne l'événement
				iEvt = EVT_FILE_PE ;
				break;

			case WIT_REQ_W_PE:
				
				// réponse de type Statut à une ecriture correcte
				DevIOScreenMsg(DEVIO_SCR_BLACK,"\n PLANNING : WIT Response Request PE! for exceptions <%s> <%s>",
												psSrvRead->aucEquipmentAddress,
												psSrvRead->aucEquipmentCallAddress) ;
				// on positionne l'événement
				iEvt = EVT_FILE_PE ;

				break;

			default:
				usErreur = DEVIO_NOT_SUPPORTED;
				// on positionne l'événement
				iEvt = EVT_FILE_NOT_OK; // ?? + libération ??

				break;
			}
			
			// on désalloue la requete de lecture
			DevIOMemFree((PCHAR)psSrvRead);
//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
			pCtxEq->pRequestForDiscoveryOrFile = NULL;

		}
		else
		{
			// on positionne l'événement
			iEvt = EVT_FILE_NOT_OK; // ?? + libération ??
		}
	}


	return(iEvt);
}

extern USHORT WITPHFoundHeure(USHORT us96quartsdheure);
extern USHORT WITPHFoundMinute(USHORT us96quartsdheure);
extern BYTE WITCalculChecksum(USHORT LongueurChaine,PBYTE pChaine);

USHORT WitPHEncodePlanning(PDEVIO_TIME_ZONE_PLANNING pPlanningEncours,PUSHORT pusLenLPDU,PSZ pszPDU)
{
	USHORT usError=DEVIO_OK;
	USHORT usLenPDU = 0;
	UCHAR  aucValueInPeriod[400];
	memset(aucValueInPeriod,0,400);

	if(strcmp(pPlanningEncours->achOffPeriodValue,"")!=0)
		sprintf(aucValueInPeriod,"Index.P0=%s%c",
				pPlanningEncours->achOffPeriodValue,
				sDevioIEWit.bySeparator);
	
	

	memset(pszPDU,0,LEN_BUFFER_LPDU+1);
	//debut de trame
	sprintf(pszPDU,"eRess!%c%s%c",
						sDevioIEWit.bySeparator,
						pPlanningEncours->achName,
						sDevioIEWit.bySeparator);
	usLenPDU= (USHORT)strlen(pszPDU);
	if(pPlanningEncours->usNbDays)
	{
		PDEVIO_TIME_ZONE_DAY pDay = pPlanningEncours->pFirstDay;	
		while(pDay)
		{
			UCHAR aucDayPeriods[96+1];
			
			switch(pDay->eIDDay)
			{
				case DEVIO_TIME_ZONE_ID_DAY_SUNDAY:
					sprintf(&pszPDU[usLenPDU],"Index.Sunday=");
					usLenPDU = (USHORT)(usLenPDU+strlen("Index.Sunday="));
				break;
				case DEVIO_TIME_ZONE_ID_DAY_MONDAY:
					sprintf(&pszPDU[usLenPDU],"Index.Monday=");
					usLenPDU = (USHORT)(usLenPDU+strlen("Index.Monday="));
				break;
				case DEVIO_TIME_ZONE_ID_DAY_TUESDAY:
					sprintf(&pszPDU[usLenPDU],"Index.Tuesday=");
					usLenPDU = (USHORT)(usLenPDU+strlen("Index.Tuesday="));
				break;
				case DEVIO_TIME_ZONE_ID_DAY_WEDNESDAY:
					sprintf(&pszPDU[usLenPDU],"Index.Wednesday=");
					usLenPDU = (USHORT)(usLenPDU+strlen("Index.Wednesday="));
				break;
				case DEVIO_TIME_ZONE_ID_DAY_THURSDAY:
					sprintf(&pszPDU[usLenPDU],"Index.Thursday=");
					usLenPDU = (USHORT)(usLenPDU+strlen("Index.Thursday="));
				break;
				case DEVIO_TIME_ZONE_ID_DAY_FRIDAY:
					sprintf(&pszPDU[usLenPDU],"Index.Friday=");
					usLenPDU = (USHORT)(usLenPDU+strlen("Index.Friday="));
				break;
				case DEVIO_TIME_ZONE_ID_DAY_SATURDAY:
					sprintf(&pszPDU[usLenPDU],"Index.Saturday=");
					usLenPDU = (USHORT)(usLenPDU+strlen("Index.Saturday="));
				break;
				case DEVIO_TIME_ZONE_ID_DAY_EVERYDAY:
					sprintf(&pszPDU[usLenPDU],"Index.Day=");
					usLenPDU = (USHORT)(usLenPDU+strlen("Index.Day="));
				break;
				default:
					usError = DEVIO_BAD_OBJECT;
				break;
			}
			if(usError)
				break;
			
			memset(aucDayPeriods,'0',96); 

			if(pDay->usNbTimePeriods)
			{
				PDEVIO_TIME_ZONE_TIME_PERIOD pPeriod  = pDay->pFirstTimePeriod; 
				while(pPeriod)
				{
					// par default on utilise l'index P1!
					UCHAR ucValInPeriod='1';
					PSZ pszValInPeriod;
					pszValInPeriod = strstr(pPeriod->achInPeriodValue,"LABEL_P");
					if(pszValInPeriod)
					{
						int iVal = atoi(&pszValInPeriod[strlen("LABEL_P")]);
						if(iVal > 0)
						{
							PSZ pszRealValInperiod;
							
							if(iVal <10)
								ucValInPeriod = (UCHAR) iVal + 0x30;
							else if(iVal == 10)
								ucValInPeriod = 'A';
							else if(iVal == 11)
								ucValInPeriod = 'B';
							else if(iVal == 12)
								ucValInPeriod = 'C';
							else if(iVal == 13)
								ucValInPeriod = 'D';
							else if(iVal == 14)
								ucValInPeriod = 'E';
							else
								ucValInPeriod=  '1';

							pszRealValInperiod = strchr(pszValInPeriod,':');
							
							if(pszRealValInperiod)
							{
								UCHAR aucIndexP[20];
								sprintf(aucIndexP,"Index.P%d=",iVal);

								if(!strstr(aucValueInPeriod,aucIndexP))
								{
									strcat(aucValueInPeriod,aucIndexP);
									strcat(aucValueInPeriod,&pszRealValInperiod[1]);
									aucValueInPeriod[strlen(aucValueInPeriod)]= sDevioIEWit.bySeparator;
								}
							}

						}
					}
					if((pPeriod->usStopHour != 0)||(pPeriod->usStopMinute !=0))
					{
						USHORT usQuartsheure = 0;
						for(usQuartsheure = 0; usQuartsheure < 96;usQuartsheure++)
						{
							//si la valueur de départ strictement inférieur à la fin de la tranche horaire 
							if(	(pPeriod->usStartHour < WITPHFoundHeure( (USHORT) (usQuartsheure+1)	))||
								(	(pPeriod->usStartHour == WITPHFoundHeure( (USHORT) (usQuartsheure+1)	))&&
									(pPeriod->usStartMinute < WITPHFoundMinute( (USHORT) (usQuartsheure+1)	))	)	)
							{
								//si la valueur de stop supérieur ou egal au debut de la tranche horaire
								if(	(pPeriod->usStopHour > WITPHFoundHeure(usQuartsheure))||
									(	(pPeriod->usStopHour == WITPHFoundHeure(usQuartsheure))&&
										(pPeriod->usStopMinute > WITPHFoundMinute(usQuartsheure))	)	)
								{
									aucDayPeriods[usQuartsheure] = ucValInPeriod;
								}
							}
						}
					}
/*Exemple:
P1 periodestart =  00H31
P1 periodstop = 01H26
P0 offvalue
tranche de 15 minute
|00H00 00H15|00H15 00H30|00H30 00H45|00H45 01H00|01H00 01H15|01H15 01H30|01H30 01H45|etc..

	PO			PO*			P1**		P1			P1			P1***		P0****		P0	


*	(P1start < 0h30)==FALSE
	(P1stop >= 0h15)==TRUE

**	(P1start < 0h45)==TRUE
	(P1stop >= 0h30)==TRUE

***	(P1start < 1H30)==TRUE
	(P1stop >= 1H15)==TRUE  

****	(P1start < 1H45)==TRUE
	(P1stop >= 1H30)==FALSE


*/
					pPeriod = pPeriod->pNextTimePeriod;
				}
			}
			//on copy les tranches horaires 
			
			memcpy(&pszPDU[usLenPDU],aucDayPeriods,96);
			usLenPDU = usLenPDU+96;
			pszPDU[usLenPDU++] = sDevioIEWit.bySeparator;
			pDay = pDay->pNextDay;
		}
		if(strcmp(aucValueInPeriod,"")!=0)
		{
			// on ajoute la valeur des periodes
			memcpy(&pszPDU[usLenPDU],aucValueInPeriod,strlen(aucValueInPeriod));
			usLenPDU = (USHORT)(usLenPDU + strlen(aucValueInPeriod));
		}
		pszPDU[usLenPDU] = WITCalculChecksum(usLenPDU, pszPDU);
		usLenPDU++;
		pszPDU[usLenPDU++] = sDevioIEWit.byEndCar;
	}
	else
	{
		usError = DEVIO_NO_DATA;
	}

	*pusLenLPDU = usLenPDU;

	return(usError);
}






INT ActEmetProgHorPB(PVOID pvData)
{
INT iEvt = DEVIO_STATEMACHINE_OK;
PDEVIO_EQUIP_WIT pCtxEq = NULL;
USHORT usErreur, usCmp, usCmpData; 
PDEVIO_SRV_FILE		pReqEquipmentFile = NULL;
CHAR	achAdresse[DEVIO_LEN_ADDRESS+1];
USHORT usNbElt, usCmpIndex, usCmpJour ;
ULONG ulTailleInitData;
PUCHAR pucDataBuffer = NULL;
ULONG	ulLenRequest; 
//ULONG	ulLenRecord; 
BOOL bRequeteAfaire = FALSE;
BOOL bClip = FALSE, bEasy = FALSE;

PWIT_INDEX_PERIOD_RECORD	pIndexRecord = NULL;
PDEVIO_SRV_READ		psSrvRead = NULL;
PDEVIO_TIME_ZONE_DAY pDay = NULL;
PDEVIO_TIME_ZONE_TIME_PERIOD pTimePeriod = NULL; 
PDEVIO_TIME_ZONE_EXCEPTION_PERIOD pExceptionPeriod = NULL;

	pCtxEq = (PDEVIO_EQUIP_WIT)	pvData;

	pReqEquipmentFile = (PDEVIO_SRV_FILE) pCtxEq->pRequest;
	
	DevIOScreenMsg(DEVIO_SCR_GREEN,"\nActEmetProgHorPB(%s) ",pCtxEq->achNameStateMachine);

		
	// AFAIRE
	// ?? tester si on repart à zero dans l'autodécouverte des ressources
	// pCtxEq->usNumRessForDiscovery = pCtxEq->usNumRessStart;
	// ou si continue
	// idem pour trace
	// pCtxEq->usNumTraceForDiscovery = pCtxEq->usNumTraceStart;

	// test sur le type d'équipement
	switch(pCtxEq->usTypeEqt)
	{
		case CLIPN: 
		case CLIP:
			// c'est un CLIP 
			bClip = TRUE;
			if((pCtxEq->usNumProgForFile-1)<pCtxEq->usNumProgEnd)
			{
				bRequeteAfaire = TRUE;
			}
			break;

		case EASY: 
			// c'est un EASY
			bEasy = TRUE;

			if(pCtxEq->bReadProg) 
			{
				if((pCtxEq->usNumProgForFile-1)<pCtxEq->psRessProgHoraire->usNumberOfElements)
				{
					bRequeteAfaire = TRUE;
				}
			}
			else
			{
				//si il n'y a plus de planning à ecrire
				if(pCtxEq->pPlanningEncours)
					bRequeteAfaire = TRUE;

			}

			break;
	}

	if(bRequeteAfaire)
	{
		if (bClip)
		{
			usNbElt = 2+ 7*4 + 2*4 ;
			// allocation complete de la requete
			// DEVIO_SRV_READ + n elt (donc n-1 car premier compris dans la structure DEVIO_SRV_READ)
			// + la taille max des elts de type ARRAY cad :
			// 50 caracteres pour la variable
			ulLenRequest = sizeof(DEVIO_SRV_READ) +  ((usNbElt - 1) * sizeof(DEVIO_SRV_OBJECT)) + 50;

			psSrvRead = (PDEVIO_SRV_READ)DevIOMemAlloc(ulLenRequest) ;

//			if(psSrvRead)
			memset(&psSrvRead->sHeader,0,sizeof(psSrvRead->sHeader));

			// type lecture ASYNCHRONE
			psSrvRead->sHeader.usAcces	= DEVIO_ASYNCHRONE ;
			// RAZ des status
			memset(&psSrvRead->sHeader.sStatus,0,sizeof(_DEVIO_STATUS) ) ;

			//les HANDLE  sont inconnus puisque non sollicités,
			psSrvRead->hEquipmentHandle				= DEVIO_NO_HANDLE ;
			psSrvRead->hBlocHandle					= DEVIO_NO_HANDLE ;
			psSrvRead->sHeader.sPassport.ulNumBloc	= DEVIO_UNSIGNIFIANT;

			// type d'I/O
			psSrvRead->usBlocTypeIO = DEVIO_INPUT_OUTPUT ;

			// Nombre d'infos du bloc..
			psSrvRead->usNumberOfData = usNbElt;  

			// Infos de l'équipement
			// on recopie l'adresse issue de la demande
			strcpy(psSrvRead->aucEquipmentAddress,
					pReqEquipmentFile->aucEquipmentAddress);

			// on recopie le call adresse issu de la demande
			strcpy(psSrvRead->aucEquipmentCallAddress,
					pReqEquipmentFile->aucEquipmentCallAddress);

			// on recopie les parametres issus de la demande
			strcpy(psSrvRead->aucEquipmentParameters,
					pReqEquipmentFile->aucEquipmentParameters);

			// Bloc associé aux informations de la requete PB
			strcpy(psSrvRead->aucBlocAddress, WIT_ADR_PB);
			
			usCmpData = 0;

			// le type 
			psSrvRead->sObject[usCmpData].usType = DEVIO_DATA_USHORT;
			// le type IO
			psSrvRead->sObject[usCmpData].usTypeIO =  DEVIO_INPUT_OUTPUT;

			// on modifie les adresses
			//memset(psSrvRead->sObject[usCmp].sValue,0,sizeof(_DEVIO_VALUE));
			// N° boucle
			memset(achAdresse,0,DEVIO_LEN_ADDRESS);
			sprintf(achAdresse,"%d", pCtxEq->usNumProgForFile);
			strcat(psSrvRead->sObject[usCmpData].aucAddress, achAdresse);
			psSrvRead->sObject[usCmpData].sValue.us = pCtxEq->usNumProgForFile ; // AFAIRE test ?? avec pCtxEqt->pPlanningEncours->achIDPlanning

			// on passe à l'objet suivant
			usCmpData++;
			ulTailleInitData = sizeof(DEVIO_SRV_READ) +  ((usNbElt - 1) * sizeof(DEVIO_SRV_OBJECT));
			pucDataBuffer = (PCHAR)((PUCHAR)(psSrvRead) + ulTailleInitData) ;
			// le type 
			psSrvRead->sObject[usCmpData].usType = DEVIO_DATA_CHAR;
			// le type IO
			psSrvRead->sObject[usCmpData].usTypeIO =  DEVIO_INPUT_OUTPUT;
			// init du pointeur de donnnee type tableau
			psSrvRead->sObject[usCmpData].sValue.sBuffer.pvData  = pucDataBuffer;
			// la taille max
			psSrvRead->sObject[usCmpData].sValue.sBuffer.usLengthMax = LEN_NAME_VAR;
			// on modifie les adresses
			//memset(psSrvRead->sObject[usCmp].sValue,0,sizeof(_DEVIO_VALUE));
			// Variable de commande
			strcpy(psSrvRead->sObject[usCmpData].aucAddress, WIT_ADR_PB_VAR);
			//Affectation 
			if(!pCtxEq->bReadProg) 
			{
				PCHAR pPHid=0;
				
				strcpy(psSrvRead->sObject[usCmpData].sValue.sBuffer.pvData, pCtxEq->pPlanningEncours->achName);	
				//DDM5899 on enleve le suffix (PH?) au nom
				pPHid = strstr(psSrvRead->sObject[usCmpData].sValue.sBuffer.pvData,"(PH"); 
				if(pPHid)
					pPHid[0]=0;
			}

			for(usCmp = 2 ; usCmp < usNbElt ; usCmp++)
			{
				// le type 
				psSrvRead->sObject[usCmp].usType = DEVIO_DATA_USHORT;
				// le type IO
				psSrvRead->sObject[usCmp].usTypeIO =  DEVIO_INPUT_OUTPUT;
			}
			
			// on modifie les adresses
			// on passe à l'objet suivant
			usCmpData++;
			// Plage pour Lundi début heure
			strcpy(psSrvRead->sObject[usCmpData].aucAddress, WIT_ADR_PB_LUNDI_DEB_H);
			if(!pCtxEq->bReadProg) 
			{
				pDay = pCtxEq->pPlanningEncours->pFirstDay;
				pTimePeriod = pDay->pFirstTimePeriod;

				if ( pDay->eIDDay == DEVIO_TIME_ZONE_ID_DAY_MONDAY)
				{
					psSrvRead->sObject[usCmpData].sValue.us = pTimePeriod->usStartHour;
				}
//				pTimePeriod = pTimePeriod->pNextTimePeriod;

			}
			// on passe à l'objet suivant
			usCmpData++;
			// Plage pour Lundi début minute 
			strcpy(psSrvRead->sObject[usCmpData].aucAddress, WIT_ADR_PB_LUNDI_DEB_M);
			if(!pCtxEq->bReadProg) 
			{
				if ( pDay->eIDDay == DEVIO_TIME_ZONE_ID_DAY_MONDAY)
				{
					psSrvRead->sObject[usCmpData].sValue.us = pTimePeriod->usStartMinute;
				}

			}
			// on passe à l'objet suivant
			usCmpData++;
			// Plage pour Lundi fin heure
			strcpy(psSrvRead->sObject[usCmpData].aucAddress, WIT_ADR_PB_LUNDI_FIN_H);
			if(!pCtxEq->bReadProg) 
			{
				if ( pDay->eIDDay == DEVIO_TIME_ZONE_ID_DAY_MONDAY)
				{
					psSrvRead->sObject[usCmpData].sValue.us = pTimePeriod->usStopHour;
				}

			}
			// on passe à l'objet suivant
			usCmpData++;
			// Plage pour Lundi fin minute 
			strcpy(psSrvRead->sObject[usCmpData].aucAddress, WIT_ADR_PB_LUNDI_FIN_M);
			if(!pCtxEq->bReadProg) 
			{
				if ( pDay->eIDDay == DEVIO_TIME_ZONE_ID_DAY_MONDAY)
				{
					psSrvRead->sObject[usCmpData].sValue.us = pTimePeriod->usStopMinute;
				}

			}
			
			// on passe à l'objet suivant
			usCmpData++;
			// Plage pour Mardi début heure
			strcpy(psSrvRead->sObject[usCmpData].aucAddress, WIT_ADR_PB_MARDI_DEB_H);
			if(!pCtxEq->bReadProg) 
			{
				pDay = pDay->pNextDay;
				pTimePeriod = pDay->pFirstTimePeriod;

				if ( pDay->eIDDay == DEVIO_TIME_ZONE_ID_DAY_TUESDAY)
				{
					psSrvRead->sObject[usCmpData].sValue.us = pTimePeriod->usStartHour;
				}

			}
			// on passe à l'objet suivant
			usCmpData++;
			// Plage pour Mardi début minute 
			strcpy(psSrvRead->sObject[usCmpData].aucAddress, WIT_ADR_PB_MARDI_DEB_M);
			if(!pCtxEq->bReadProg) 
			{
				if ( pDay->eIDDay == DEVIO_TIME_ZONE_ID_DAY_TUESDAY)
				{
					psSrvRead->sObject[usCmpData].sValue.us = pTimePeriod->usStartMinute;
				}

			}
			// on passe à l'objet suivant
			usCmpData++;
			// Plage pour Mardi fin heure
			strcpy(psSrvRead->sObject[usCmpData].aucAddress, WIT_ADR_PB_MARDI_FIN_H);
			if(!pCtxEq->bReadProg) 
			{
				if ( pDay->eIDDay == DEVIO_TIME_ZONE_ID_DAY_TUESDAY)
				{
					psSrvRead->sObject[usCmpData].sValue.us = pTimePeriod->usStopHour;
				}

			}
			// on passe à l'objet suivant
			usCmpData++;
			// Plage pour Mardi fin minute 
			strcpy(psSrvRead->sObject[usCmpData].aucAddress, WIT_ADR_PB_MARDI_FIN_M);
			if(!pCtxEq->bReadProg) 
			{
				if ( pDay->eIDDay == DEVIO_TIME_ZONE_ID_DAY_TUESDAY)
				{
					psSrvRead->sObject[usCmpData].sValue.us = pTimePeriod->usStopMinute;
				}

			}

			// on passe à l'objet suivant
			usCmpData++;
			// Plage pour Mercredi début heure
			strcpy(psSrvRead->sObject[usCmpData].aucAddress, WIT_ADR_PB_MERCREDI_DEB_H);
			if(!pCtxEq->bReadProg) 
			{
				pDay = pDay->pNextDay;
				pTimePeriod = pDay->pFirstTimePeriod;

				if ( pDay->eIDDay == DEVIO_TIME_ZONE_ID_DAY_WEDNESDAY)
				{
					psSrvRead->sObject[usCmpData].sValue.us = pTimePeriod->usStartHour;
				}

			}
			// on passe à l'objet suivant
			usCmpData++;
			// Plage pour Mercredi début minute 
			strcpy(psSrvRead->sObject[usCmpData].aucAddress, WIT_ADR_PB_MERCREDI_DEB_M);
			if(!pCtxEq->bReadProg) 
			{
				if ( pDay->eIDDay == DEVIO_TIME_ZONE_ID_DAY_WEDNESDAY)
				{
					psSrvRead->sObject[usCmpData].sValue.us = pTimePeriod->usStartMinute;
				}

			}
			// on passe à l'objet suivant
			usCmpData++;
			// Plage pour Mercredi fin heure
			strcpy(psSrvRead->sObject[usCmpData].aucAddress, WIT_ADR_PB_MERCREDI_FIN_H);
			if(!pCtxEq->bReadProg) 
			{
				if ( pDay->eIDDay == DEVIO_TIME_ZONE_ID_DAY_WEDNESDAY)
				{
					psSrvRead->sObject[usCmpData].sValue.us = pTimePeriod->usStopHour;
				}

			}
			// on passe à l'objet suivant
			usCmpData++;
			// Plage pour Mercredi fin minute 
			strcpy(psSrvRead->sObject[usCmpData].aucAddress, WIT_ADR_PB_MERCREDI_FIN_M);
			if(!pCtxEq->bReadProg) 
			{
				if ( pDay->eIDDay == DEVIO_TIME_ZONE_ID_DAY_WEDNESDAY)
				{
					psSrvRead->sObject[usCmpData].sValue.us = pTimePeriod->usStopMinute;
				}

			}

			// on passe à l'objet suivant
			usCmpData++;
			// Plage pour Jeudi début heure
			strcpy(psSrvRead->sObject[usCmpData].aucAddress, WIT_ADR_PB_JEUDI_DEB_H);
			if(!pCtxEq->bReadProg) 
			{
				pDay = pDay->pNextDay;
				pTimePeriod = pDay->pFirstTimePeriod;

				if ( pDay->eIDDay == DEVIO_TIME_ZONE_ID_DAY_THURSDAY)
				{
					psSrvRead->sObject[usCmpData].sValue.us = pTimePeriod->usStartHour;
				}

			}
			// on passe à l'objet suivant
			usCmpData++;
			// Plage pour Jeudi début minute 
			strcpy(psSrvRead->sObject[usCmpData].aucAddress, WIT_ADR_PB_JEUDI_DEB_M);
			if(!pCtxEq->bReadProg) 
			{
				if ( pDay->eIDDay == DEVIO_TIME_ZONE_ID_DAY_THURSDAY)
				{
					psSrvRead->sObject[usCmpData].sValue.us = pTimePeriod->usStartMinute;
				}

			}
			// on passe à l'objet suivant
			usCmpData++;
			// Plage pour Jeudi fin heure
			strcpy(psSrvRead->sObject[usCmpData].aucAddress, WIT_ADR_PB_JEUDI_FIN_H);
			if(!pCtxEq->bReadProg) 
			{
				if ( pDay->eIDDay == DEVIO_TIME_ZONE_ID_DAY_THURSDAY)
				{
					psSrvRead->sObject[usCmpData].sValue.us = pTimePeriod->usStopHour;
				}

			}
			// on passe à l'objet suivant
			usCmpData++;
			// Plage pour Jeudi fin minute 
			strcpy(psSrvRead->sObject[usCmpData].aucAddress, WIT_ADR_PB_JEUDI_FIN_M);
			if(!pCtxEq->bReadProg) 
			{
				if ( pDay->eIDDay == DEVIO_TIME_ZONE_ID_DAY_THURSDAY)
				{
					psSrvRead->sObject[usCmpData].sValue.us = pTimePeriod->usStopMinute;
				}

			}

			// on passe à l'objet suivant
			usCmpData++;
			// Plage pour Vendredi début heure
			strcpy(psSrvRead->sObject[usCmpData].aucAddress, WIT_ADR_PB_VENDREDI_DEB_H);
			if(!pCtxEq->bReadProg) 
			{
				pDay = pDay->pNextDay;
				pTimePeriod = pDay->pFirstTimePeriod;

				if ( pDay->eIDDay == DEVIO_TIME_ZONE_ID_DAY_FRIDAY)
				{
					psSrvRead->sObject[usCmpData].sValue.us = pTimePeriod->usStartHour;
				}

			}
			// on passe à l'objet suivant
			usCmpData++;
			// Plage pour Vendredi début minute 
			strcpy(psSrvRead->sObject[usCmpData].aucAddress, WIT_ADR_PB_VENDREDI_DEB_M);
			if(!pCtxEq->bReadProg) 
			{
				if ( pDay->eIDDay == DEVIO_TIME_ZONE_ID_DAY_FRIDAY)
				{
					psSrvRead->sObject[usCmpData].sValue.us = pTimePeriod->usStartMinute;
				}

			}
			// on passe à l'objet suivant
			usCmpData++;
			// Plage pour Vendredi fin heure
			strcpy(psSrvRead->sObject[usCmpData].aucAddress, WIT_ADR_PB_VENDREDI_FIN_H);
			if(!pCtxEq->bReadProg) 
			{
				if ( pDay->eIDDay == DEVIO_TIME_ZONE_ID_DAY_FRIDAY)
				{
					psSrvRead->sObject[usCmpData].sValue.us = pTimePeriod->usStopHour;
				}

			}
			// on passe à l'objet suivant
			usCmpData++;
			// Plage pour Vendredi fin minute 
			strcpy(psSrvRead->sObject[usCmpData].aucAddress, WIT_ADR_PB_VENDREDI_FIN_M);
			if(!pCtxEq->bReadProg) 
			{
				if ( pDay->eIDDay == DEVIO_TIME_ZONE_ID_DAY_FRIDAY)
				{
					psSrvRead->sObject[usCmpData].sValue.us = pTimePeriod->usStopMinute;
				}

			}

			// on passe à l'objet suivant
			usCmpData++;
			// Plage pour Samedi début heure
			strcpy(psSrvRead->sObject[usCmpData].aucAddress, WIT_ADR_PB_SAMEDI_DEB_H);
			if(!pCtxEq->bReadProg) 
			{
				pDay = pDay->pNextDay;
				pTimePeriod = pDay->pFirstTimePeriod;

				if ( pDay->eIDDay == DEVIO_TIME_ZONE_ID_DAY_SATURDAY)
				{
					psSrvRead->sObject[usCmpData].sValue.us = pTimePeriod->usStartHour;
				}

			}
			// on passe à l'objet suivant
			usCmpData++;
			// Plage pour Samedi début minute 
			strcpy(psSrvRead->sObject[usCmpData].aucAddress, WIT_ADR_PB_SAMEDI_DEB_M);
			if(!pCtxEq->bReadProg) 
			{
				if ( pDay->eIDDay == DEVIO_TIME_ZONE_ID_DAY_SATURDAY)
				{
					psSrvRead->sObject[usCmpData].sValue.us = pTimePeriod->usStartMinute;
				}

			}
			// on passe à l'objet suivant
			usCmpData++;
			// Plage pour Samedi fin heure
			strcpy(psSrvRead->sObject[usCmpData].aucAddress, WIT_ADR_PB_SAMEDI_FIN_H);
			if(!pCtxEq->bReadProg) 
			{
				if ( pDay->eIDDay == DEVIO_TIME_ZONE_ID_DAY_SATURDAY)
				{
					psSrvRead->sObject[usCmpData].sValue.us = pTimePeriod->usStopHour;
				}

			}
			// on passe à l'objet suivant
			usCmpData++;
			// Plage pour Samedi fin minute 
			strcpy(psSrvRead->sObject[usCmpData].aucAddress, WIT_ADR_PB_SAMEDI_FIN_M);
			if(!pCtxEq->bReadProg) 
			{
				if ( pDay->eIDDay == DEVIO_TIME_ZONE_ID_DAY_SATURDAY)
				{
					psSrvRead->sObject[usCmpData].sValue.us = pTimePeriod->usStopMinute;
				}

			}

			// on passe à l'objet suivant
			usCmpData++;
			// Plage pour Dimanche début heure
			strcpy(psSrvRead->sObject[usCmpData].aucAddress, WIT_ADR_PB_DIMANCHE_DEB_H);
			if(!pCtxEq->bReadProg) 
			{
				pDay = pDay->pNextDay;
				pTimePeriod = pDay->pFirstTimePeriod;

				if ( pDay->eIDDay == DEVIO_TIME_ZONE_ID_DAY_SUNDAY)
				{
					psSrvRead->sObject[usCmpData].sValue.us = pTimePeriod->usStartHour;
				}

			}
			// on passe à l'objet suivant
			usCmpData++;
			// Plage pour Dimanche début minute 
			strcpy(psSrvRead->sObject[usCmpData].aucAddress, WIT_ADR_PB_DIMANCHE_DEB_M);
			if(!pCtxEq->bReadProg) 
			{
				if ( pDay->eIDDay == DEVIO_TIME_ZONE_ID_DAY_SUNDAY)
				{
					psSrvRead->sObject[usCmpData].sValue.us = pTimePeriod->usStartMinute;
				}

			}
			// on passe à l'objet suivant
			usCmpData++;
			// Plage pour Dimanche fin heure
			strcpy(psSrvRead->sObject[usCmpData].aucAddress, WIT_ADR_PB_DIMANCHE_FIN_H);
			if(!pCtxEq->bReadProg) 
			{
				if ( pDay->eIDDay == DEVIO_TIME_ZONE_ID_DAY_SUNDAY)
				{
					psSrvRead->sObject[usCmpData].sValue.us = pTimePeriod->usStopHour;
				}

			}
			// on passe à l'objet suivant
			usCmpData++;
			// Plage pour Dimanche fin minute 
			strcpy(psSrvRead->sObject[usCmpData].aucAddress, WIT_ADR_PB_DIMANCHE_FIN_M);
			if(!pCtxEq->bReadProg) 
			{
				if ( pDay->eIDDay == DEVIO_TIME_ZONE_ID_DAY_SUNDAY)
				{
					psSrvRead->sObject[usCmpData].sValue.us = pTimePeriod->usStopMinute;
				}

			}

			// on passe à l'objet suivant
			usCmpData++;
			// Plage pour Exception 1 début heure
			strcpy(psSrvRead->sObject[usCmpData].aucAddress, WIT_ADR_PB_EXCEPTION1_DEB_H);
			if(!pCtxEq->bReadProg) 
			{
				pExceptionPeriod = pCtxEq->pPlanningEncours->pFirstExceptionPeriod;
				pDay = pExceptionPeriod->pFirstDay;
				pTimePeriod = pDay->pFirstTimePeriod;

				if ( pDay->eIDDay == DEVIO_TIME_ZONE_ID_DAY_EVERYDAY)
				{
					psSrvRead->sObject[usCmpData].sValue.us = pTimePeriod->usStartHour;
				}

			}
			// on passe à l'objet suivant
			usCmpData++;
			// Plage pour Exception 1 début minute 
			strcpy(psSrvRead->sObject[usCmpData].aucAddress, WIT_ADR_PB_EXCEPTION1_DEB_M);
			if(!pCtxEq->bReadProg) 
			{
				if ( pDay->eIDDay == DEVIO_TIME_ZONE_ID_DAY_EVERYDAY)
				{
					psSrvRead->sObject[usCmpData].sValue.us = pTimePeriod->usStartMinute;
				}

			}
			// on passe à l'objet suivant
			usCmpData++;
			// Plage pour Exception 1 fin heure
			strcpy(psSrvRead->sObject[usCmpData].aucAddress, WIT_ADR_PB_EXCEPTION1_FIN_H);
			if(!pCtxEq->bReadProg) 
			{
				if ( pDay->eIDDay == DEVIO_TIME_ZONE_ID_DAY_EVERYDAY)
				{
					psSrvRead->sObject[usCmpData].sValue.us = pTimePeriod->usStopHour;
				}

			}
			// on passe à l'objet suivant
			usCmpData++;
			// Plage pour Exception 1 fin minute 
			strcpy(psSrvRead->sObject[usCmpData].aucAddress, WIT_ADR_PB_EXCEPTION1_FIN_M);
			if(!pCtxEq->bReadProg) 
			{
				if ( pDay->eIDDay == DEVIO_TIME_ZONE_ID_DAY_EVERYDAY)
				{
					psSrvRead->sObject[usCmpData].sValue.us = pTimePeriod->usStopMinute;
				}

			}

			// on passe à l'objet suivant
			usCmpData++;
			// Plage pour Exception 2 début heure
			strcpy(psSrvRead->sObject[usCmpData].aucAddress, WIT_ADR_PB_EXCEPTION2_DEB_H);
			if(!pCtxEq->bReadProg) 
			{
				pExceptionPeriod = pExceptionPeriod->pNextExceptionPeriod;
				pDay = pExceptionPeriod->pFirstDay;
				pTimePeriod = pDay->pFirstTimePeriod;

				if ( pDay->eIDDay == DEVIO_TIME_ZONE_ID_DAY_EVERYDAY)
				{
					psSrvRead->sObject[usCmpData].sValue.us = pTimePeriod->usStartHour;
				}

			}
			// on passe à l'objet suivant
			usCmpData++;
			// Plage pour Exception 2 début minute 
			strcpy(psSrvRead->sObject[usCmpData].aucAddress, WIT_ADR_PB_EXCEPTION2_DEB_M);
			if(!pCtxEq->bReadProg) 
			{
				if ( pDay->eIDDay == DEVIO_TIME_ZONE_ID_DAY_EVERYDAY)
				{
					psSrvRead->sObject[usCmpData].sValue.us = pTimePeriod->usStartMinute;
				}

			}
			// on passe à l'objet suivant
			usCmpData++;
			// Plage pour Exception 2 fin heure
			strcpy(psSrvRead->sObject[usCmpData].aucAddress, WIT_ADR_PB_EXCEPTION2_FIN_H);
			if(!pCtxEq->bReadProg) 
			{
				if ( pDay->eIDDay == DEVIO_TIME_ZONE_ID_DAY_EVERYDAY)
				{
					psSrvRead->sObject[usCmpData].sValue.us = pTimePeriod->usStopHour;
				}

			}
			// on passe à l'objet suivant
			usCmpData++;
			// Plage pour Exception 2 fin minute 
			strcpy(psSrvRead->sObject[usCmpData].aucAddress, WIT_ADR_PB_EXCEPTION2_FIN_M);
			if(!pCtxEq->bReadProg) 
			{
				if ( pDay->eIDDay == DEVIO_TIME_ZONE_ID_DAY_EVERYDAY)
				{
					psSrvRead->sObject[usCmpData].sValue.us = pTimePeriod->usStopMinute;
				}

			}

			// on incremente le N° planning (boucle)
			pCtxEq->usNumProgForFile++;
				
			if(!pCtxEq->bReadProg) 
			{
				pCtxEq->pPlanningEncours = pCtxEq->pPlanningEncours->pNextPlanning;
			}
			


		}
		else if (bEasy)
		{
			if(pCtxEq->bReadProg) 
			{
				//Nombre d'elements 
				/*if(pCtxEq->bReadProg) 
				{*/
				//JR c'est con!
				//1 N°ress + 15 label + 15 value + 7 jours + 1 jour (si planning quotidien)
				//usNbElt = 1 + 15+ 15 + 7 + 1;	
				if(pCtxEq->psRessProgHoraire->sRessourcePH[pCtxEq->usNumProgForFile-1].usClasse == 340)
				{
					//1 N°ress + 15 label + 15 value  + 1 jour ( planning quotidien)
					usNbElt = 1 + 15+ 15 + 1;	

				}
				else
				{
					//1 N°ress + 15 label + 15 value + 7 jours  ( planning hebdo)
					usNbElt = 1 + 15+ 15 + 7 ;	
				}
					
				/*}
				else
				{
					//pas les 96 1/4
					usNbElt = 1 + 15+ 15 ;

				}*/

				// allocation complete de la requete
				// DEVIO_SRV_READ + n elt (donc n-1 car premier compris dans la structure DEVIO_SRV_READ)
				// + la taille max des elts de type ARRAY cad :
				// 20 * 15 + 10 * 15 + 100 * 7
	//oula (256+40)*15 + 100*8
				// 50 caracteres
				ulLenRequest = sizeof(DEVIO_SRV_READ) +  ((usNbElt - 1) * sizeof(DEVIO_SRV_OBJECT)) + 5240;

				psSrvRead = (PDEVIO_SRV_READ)DevIOMemAlloc(ulLenRequest) ;

	//			if(psSrvRead)
				memset(&psSrvRead->sHeader,0,sizeof(psSrvRead->sHeader));

				// type lecture ASYNCHRONE
				psSrvRead->sHeader.usAcces	= DEVIO_ASYNCHRONE ;
				// RAZ des status
				memset(&psSrvRead->sHeader.sStatus,0,sizeof(_DEVIO_STATUS) ) ;

				//les HANDLE  sont inconnus puisque non sollicités,
				psSrvRead->hEquipmentHandle				= DEVIO_NO_HANDLE ;
				psSrvRead->hBlocHandle					= DEVIO_NO_HANDLE ;
				psSrvRead->sHeader.sPassport.ulNumBloc	= DEVIO_UNSIGNIFIANT;

				// type d'I/O
				psSrvRead->usBlocTypeIO = DEVIO_INPUT_OUTPUT ;

				// Nombre d'infos du bloc..
				psSrvRead->usNumberOfData = usNbElt;  

				// Infos de l'équipement
				// on recopie l'adresse issue de la demande
				strcpy(psSrvRead->aucEquipmentAddress,
						pReqEquipmentFile->aucEquipmentAddress);

				// on recopie le call adresse issu de la demande
				strcpy(psSrvRead->aucEquipmentCallAddress,
						pReqEquipmentFile->aucEquipmentCallAddress);

				// on recopie les parametres issus de la demande
				strcpy(psSrvRead->aucEquipmentParameters,
						pReqEquipmentFile->aucEquipmentParameters);

				// Bloc associé aux informations de la requete eRESS
				strcpy(psSrvRead->aucBlocAddress, WIT_ADR_eRESS);
				
				usCmpData = 0;

				// le type 
				psSrvRead->sObject[usCmpData].usType = DEVIO_DATA_USHORT;
				// le type IO
				psSrvRead->sObject[usCmpData].usTypeIO =  DEVIO_INPUT_OUTPUT;

				// on modifie les adresses
				//memset(psSrvRead->sObject[usCmp].sValue,0,sizeof(_DEVIO_VALUE));
				// N° ressource
				/*if(pCtxEq->bReadProg) 
				{*/
					memset(achAdresse,0,DEVIO_LEN_ADDRESS);
					sprintf(achAdresse,"%d", pCtxEq->psRessProgHoraire->sRessourcePH[pCtxEq->usNumProgForFile-1].usNumRess);
					strcat(psSrvRead->sObject[usCmpData].aucAddress, achAdresse);
					
					psSrvRead->sObject[usCmpData].sValue.us = pCtxEq->psRessProgHoraire->sRessourcePH[pCtxEq->usNumProgForFile-1].usNumRess ; // AFAIRE test ?? avec pCtxEqt->pPlanningEncours->achIDPlanning

				/*}
				else
				{
					strcpy(psSrvRead->sObject[usCmpData].aucAddress,pCtxEq->pPlanningEncours->achName);
				}*/

				// on passe à l'objet suivant
				usCmpData++;
				ulTailleInitData = sizeof(DEVIO_SRV_READ) +  ((usNbElt - 1) * sizeof(DEVIO_SRV_OBJECT));
				pucDataBuffer = (PCHAR)((PUCHAR)(psSrvRead) + ulTailleInitData) ;

				// label et valeur associée
				/*if(!pCtxEq->bReadProg) 
				{
					// on alloue pour le stockage des index
					ulLenRecord = sizeof(PWIT_INDEX_PERIOD_RECORD) +  (MAX_INDEX_EASY * sizeof(WIT_INDEX_PERIOD)) ;
					pIndexRecord = (PWIT_INDEX_PERIOD_RECORD) DevIOMemAlloc(ulLenRecord) ;

					// on renseigne la structure des label, valeur
					WitAffecteIndexLabel(pCtxEq->pPlanningEncours, pIndexRecord);
				}*/
				
				for (usCmpIndex = 0 ; usCmpIndex<=14 ; usCmpIndex++)
				{
					// le type 
					psSrvRead->sObject[usCmpData].usType = DEVIO_DATA_CHAR;
					// le type IO
					psSrvRead->sObject[usCmpData].usTypeIO =  DEVIO_INPUT_OUTPUT;
					// init du pointeur de donnnee type tableau
					psSrvRead->sObject[usCmpData].sValue.sBuffer.pvData  = pucDataBuffer;
					// la taille max
					psSrvRead->sObject[usCmpData].sValue.sBuffer.usLengthMax = LEN_LIBELLE;

					// on modifie les adresses "label"
					memset(achAdresse,0,DEVIO_LEN_ADDRESS);
					sprintf(achAdresse,"%s%d", WIT_ADR_eRESS_P, usCmpIndex);
					strcat(psSrvRead->sObject[usCmpData].aucAddress, achAdresse);

					//Affectation 
					/*if(!pCtxEq->bReadProg) 
					{
						strcpy(psSrvRead->sObject[usCmpData].sValue.sBuffer.pvData, pIndexRecord->sWitIndexPeriod[usCmpData].aucLabel);	
					}*/

					// on incremente le pointeur de donnee type tableau
					pucDataBuffer += psSrvRead->sObject[usCmpData].sValue.sBuffer.usLengthMax ;

					// on passe à l'objet suivant
					usCmpData++;

					// le type 
					psSrvRead->sObject[usCmpData].usType = DEVIO_DATA_CHAR;
					// le type IO
					psSrvRead->sObject[usCmpData].usTypeIO =  DEVIO_INPUT_OUTPUT;
					// init du pointeur de donnnee type tableau
					psSrvRead->sObject[usCmpData].sValue.sBuffer.pvData  = pucDataBuffer;
					// la taille max
					psSrvRead->sObject[usCmpData].sValue.sBuffer.usLengthMax = LEN_NAME_VAR;

					// on modifie les adresses "value"
					memset(achAdresse,0,DEVIO_LEN_ADDRESS);
					sprintf(achAdresse,"%s%d", WIT_ADR_eRESS_VAL, usCmpIndex);
					strcat(psSrvRead->sObject[usCmpData].aucAddress, achAdresse);
					
					//Affectation 
					/*if(!pCtxEq->bReadProg) 
					{
						strcpy(psSrvRead->sObject[usCmpData].sValue.sBuffer.pvData, pIndexRecord->sWitIndexPeriod[usCmpData].aucValue);	
					}*/

					// on incremente le pointeur de donnee type tableau
					pucDataBuffer += psSrvRead->sObject[usCmpData].sValue.sBuffer.usLengthMax ;

					// on passe à l'objet suivant
					usCmpData++;

				}
				// on désalloue les index sauvegardées
				if(pIndexRecord) DevIOMemFree((PCHAR)pIndexRecord);

				/*if(pCtxEq->bReadProg) 
				{*/

					// uniquement pour la lecture
					// on ne peut pas ecrire les 96 quart d'heure 
					// JR ?!? je vais changer ça par magie car c'est la seule chose que l'on veut changer
					// quand on ecrit un prog horaire
					
					if(pCtxEq->psRessProgHoraire->sRessourcePH[pCtxEq->usNumProgForFile-1].usClasse == 340)
					{
						usCmpJour = 7; //Everyday
						psSrvRead->sObject[usCmpData].usType = DEVIO_DATA_CHAR;
						// le type IO
						psSrvRead->sObject[usCmpData].usTypeIO =  DEVIO_INPUT_OUTPUT;
						// init du pointeur de donnnee type tableau
						psSrvRead->sObject[usCmpData].sValue.sBuffer.pvData  = pucDataBuffer;
						// la taille max
						psSrvRead->sObject[usCmpData].sValue.sBuffer.usLengthMax = MAX_QUART_HEURE + 1;

						//les adresses
						WITBuildDataAdresseRessDay(psSrvRead->sObject[usCmpData].aucAddress, usCmpJour);
							
						// on incremente le pointeur de donnee type tableau
						pucDataBuffer += psSrvRead->sObject[usCmpData].sValue.sBuffer.usLengthMax ;

							// on passe à l'objet suivant
						usCmpData++;

					}
					else
					{
						// dimanche à samedi
						for (usCmpJour = 0 ; usCmpJour<7 ; usCmpJour++)
						{

							// le type 
							psSrvRead->sObject[usCmpData].usType = DEVIO_DATA_CHAR;
							// le type IO
							psSrvRead->sObject[usCmpData].usTypeIO =  DEVIO_INPUT_OUTPUT;
							// init du pointeur de donnnee type tableau
							psSrvRead->sObject[usCmpData].sValue.sBuffer.pvData  = pucDataBuffer;
							// la taille max
							psSrvRead->sObject[usCmpData].sValue.sBuffer.usLengthMax = MAX_QUART_HEURE + 1;

							//les adresses
							WITBuildDataAdresseRessDay(psSrvRead->sObject[usCmpData].aucAddress, usCmpJour);
							
							// on incremente le pointeur de donnee type tableau
							pucDataBuffer += psSrvRead->sObject[usCmpData].sValue.sBuffer.usLengthMax ;

							// on passe à l'objet suivant
							usCmpData++;
						}
					}
					
				/*}*/

				// on incremente le N° planning ou boucle
				pCtxEq->usNumProgForFile++;

				/*if(!pCtxEq->bReadProg) 
				{
					pCtxEq->pPlanningEncours = pCtxEq->pPlanningEncours->pNextPlanning;
					if(pCtxEq->pPlanningEncours) pCtxEq->psRessProgHoraire->usNumberOfElements++;
				}*/
			}
			else
			{

				usErreur = WitPHEncodePlanning(pCtxEq->pPlanningEncours,&(pCtxEq->usLenLPDUSend),pCtxEq->abyLPDUSend);
				/*
				int i;
				memset(pCtxEq->abyLPDUSend,0,LEN_BUFFER_LPDU+1);
				sprintf(pCtxEq->abyLPDUSend,"eRess!%c0%cIndex.day=",
						sDevioIEWit.bySeparator,
						sDevioIEWit.bySeparator);
				pCtxEq->usLenLPDUSend = strlen(pCtxEq->abyLPDUSend);
				for(i=0;i<96;i++)
				{
					if(i == 10)
						pCtxEq->abyLPDUSend[pCtxEq->usLenLPDUSend++] = 0x30;
					else if(i == 11)
						pCtxEq->abyLPDUSend[pCtxEq->usLenLPDUSend++] = 0x30;
					else if(i == 20)
						pCtxEq->abyLPDUSend[pCtxEq->usLenLPDUSend++] = 0x30;
					else if(i == 25)
						pCtxEq->abyLPDUSend[pCtxEq->usLenLPDUSend++] = 0x30;
					else if(i == 35)
						pCtxEq->abyLPDUSend[pCtxEq->usLenLPDUSend++] = 0x30;
					else
						pCtxEq->abyLPDUSend[pCtxEq->usLenLPDUSend++] = 0x30;
				}
				pCtxEq->abyLPDUSend[pCtxEq->usLenLPDUSend++] = sDevioIEWit.bySeparator;
				pCtxEq->abyLPDUSend[pCtxEq->usLenLPDUSend] = WITCalculChecksum(pCtxEq->usLenLPDUSend, pCtxEq->abyLPDUSend);
				pCtxEq->usLenLPDUSend++;
				pCtxEq->abyLPDUSend[pCtxEq->usLenLPDUSend++] = sDevioIEWit.byEndCar;
				*/	

				
				//On passe au planing suivant?
				pCtxEq->pPlanningEncours = pCtxEq->pPlanningEncours->pNextPlanning;
				if(pCtxEq->pPlanningEncours) pCtxEq->psRessProgHoraire->usNumberOfElements++;


				
			}
		}

		if(	bEasy&&(!pCtxEq->bReadProg)	)
		{
			 
			//si c'est un easy plus une ecriture alors
			//on arrete les connerie on a encodé la requete directement
			pCtxEq->pRequestForDiscoveryOrFile = NULL;
			if(!usErreur)
			{
				usErreur = DevioWitChannelSend(pReqEquipmentFile->sHeader.aucChannelInterface,
									pReqEquipmentFile->sHeader.aucChannelAddress,
									pReqEquipmentFile->aucEquipmentCallAddress,
									pCtxEq->aucEquipmentAddress,
									pCtxEq->ulTimeOut, // AFAIRE ??
									pCtxEq->usLenLPDUSend,
									pCtxEq->abyLPDUSend,
									FALSE,
									pCtxEq->bIncoming);

				if(usErreur)
				{
					if(sDevioIEWit.bScreen)
						DevIOScreenMsg(DEVIO_SCR_RED,
							   "\n PLANNING : ERROR [%s] fct DevioWitChannelSend return(%d,%s)",
								pCtxEq->achNameStateMachine,
								usErreur,
								DevIOStatus2Text(usErreur));
					AckRequestWithState(pCtxEq->pRequest,pCtxEq->usRid,usErreur);

					DevIOReqSendL(sDevioIEWit.aucServerName,pCtxEq->usRid,pCtxEq->pRequest,
													pCtxEq->ulLength,pCtxEq->usPriority);
					if(sDevioIEWit.bScreen)
						DevIOScreenReq(DEVIO_RESPONSE, pCtxEq->usRid,pCtxEq->pRequest);
					// on libère le service puisqu'il est acquitté
					DevIOMemFree(pCtxEq->pRequest);
					iEvt = EVT_FILE_NOT_OK;		
				}

			}
			else
			{
				if(sDevioIEWit.bScreen)
					DevIOScreenMsg(DEVIO_SCR_RED,
							   "\n PLANNING : ERROR [%s] fct DevioWITEncodeRequest return(%d,%s)",
								pCtxEq->achNameStateMachine,
								usErreur,
								DevIOStatus2Text(usErreur));
				AckRequestWithState(pCtxEq->pRequest,pCtxEq->usRid,usErreur);

				DevIOReqSendL(sDevioIEWit.aucServerName,pCtxEq->usRid,pCtxEq->pRequest,
													pCtxEq->ulLength,pCtxEq->usPriority);
				if(sDevioIEWit.bScreen)
					DevIOScreenReq(DEVIO_RESPONSE, pCtxEq->usRid,pCtxEq->pRequest);
				// on libère le service puisqu'il est acquitté
				DevIOMemFree(pCtxEq->pRequest);
				iEvt = EVT_FILE_NOT_OK;
				
			}

		}
		else
		{
			pCtxEq->pRequestForDiscoveryOrFile = psSrvRead;

			usErreur = DevioWITEncodeRequest(pCtxEq->pRequestForDiscoveryOrFile,
											pCtxEq->usRidForDiscoveryOrFile,
											pCtxEq->abyLPDUSend,
											&(pCtxEq->usLenLPDUSend),
											pCtxEq);
			
			if(!usErreur)
			{
				//ON place dans la file D'ENVOI

				pCtxEq->usCurrentRetry = 0;

				switch(pCtxEq->usRid)
				{
					case DEVIO_RID_FILE:
						usErreur = DevioWitChannelSend(pReqEquipmentFile->sHeader.aucChannelInterface,
									pReqEquipmentFile->sHeader.aucChannelAddress,
									pReqEquipmentFile->aucEquipmentCallAddress,
									pCtxEq->aucEquipmentAddress,
									pCtxEq->ulTimeOut, // AFAIRE ??
									pCtxEq->usLenLPDUSend,
									pCtxEq->abyLPDUSend,
									FALSE,
									pCtxEq->bIncoming);
						break;

				}
				if(usErreur)
				{
					if(sDevioIEWit.bScreen)
						DevIOScreenMsg(DEVIO_SCR_RED,
							   "\n PLANNING : ERROR [%s] fct DevioWitChannelSend return(%d,%s)",
								pCtxEq->achNameStateMachine,
								usErreur,
								DevIOStatus2Text(usErreur));
					AckRequestWithState(pCtxEq->pRequest,pCtxEq->usRid,usErreur);

					DevIOReqSendL(sDevioIEWit.aucServerName,pCtxEq->usRid,pCtxEq->pRequest,
													pCtxEq->ulLength,pCtxEq->usPriority);
					if(sDevioIEWit.bScreen)
						DevIOScreenReq(DEVIO_RESPONSE, pCtxEq->usRid,pCtxEq->pRequest);
					// on libère le service puisqu'il est acquitté
					DevIOMemFree(pCtxEq->pRequest);
					iEvt = EVT_FILE_NOT_OK;
					// on désalloue
					DevIOMemFree((PCHAR)psSrvRead);

				}
			}
			else
			{
				if(sDevioIEWit.bScreen)
					DevIOScreenMsg(DEVIO_SCR_RED,
							   "\n PLANNING : ERROR [%s] fct DevioWITEncodeRequest return(%d,%s)",
								pCtxEq->achNameStateMachine,
								usErreur,
								DevIOStatus2Text(usErreur));
				AckRequestWithState(pCtxEq->pRequest,pCtxEq->usRid,usErreur);

				DevIOReqSendL(sDevioIEWit.aucServerName,pCtxEq->usRid,pCtxEq->pRequest,
													pCtxEq->ulLength,pCtxEq->usPriority);
				if(sDevioIEWit.bScreen)
					DevIOScreenReq(DEVIO_RESPONSE, pCtxEq->usRid,pCtxEq->pRequest);
				// on libère le service puisqu'il est acquitté
				DevIOMemFree(pCtxEq->pRequest);
				iEvt = EVT_FILE_NOT_OK;
				
				// on désalloue
				DevIOMemFree((PCHAR)psSrvRead);
			}
		}

	}
	else
	{
		// on a terminé avec la requete PB pour les programmes horaires
		DevIOScreenMsg(DEVIO_SCR_BLACK,
			   "\n PLANNING : PB or eRESS End for ActEmetProgHorPB");
		// on remet le N° de ressource à sa valeur de départ
		pCtxEq->usNumProgForFile = pCtxEq->usNumProgStart;
		// on y va pour la requete PE pour les programmes
		iEvt = EVT_FILE_END;

	}

	

	
	return(iEvt);
}

//JR 
VOID DevioWITFiltreRepProgHoraire(PSZ pszLPDUReceive,USHORT usLenLPDUReceive,PSZ pszLPDURet,PUSHORT pusLenRet)
{
	BOOL bConvert  = FALSE;
	USHORT usCmpConvert = 0;
	USHORT usCmp;
	(*pusLenRet) = 0;
	memset(pszLPDURet,0,usLenLPDUReceive*2);

	for(usCmp = 0;usCmp < usLenLPDUReceive;usCmp++)
	{
		
		if(usCmp >= strlen("Day="))	
		{
			if(	(strcmp((&pszLPDURet[(*pusLenRet)-4]),"Day=")==0)||
				(strcmp((&pszLPDURet[(*pusLenRet)-4]),"day=")==0)	)
			{
				bConvert = TRUE;
				usCmpConvert = 0;
			}
		}

		if(usCmpConvert >= 48)
		{
			bConvert = FALSE;
			usCmpConvert = 0;
		}


		if(bConvert)
		{
			UCHAR ucPFortOctetVal;
			UCHAR ucPFaibleOctetVal;

			ucPFortOctetVal = (UCHAR) pszLPDUReceive[usCmp]/16;
			ucPFaibleOctetVal = (UCHAR) pszLPDUReceive[usCmp]%16;
			
			if(ucPFortOctetVal < 10)
			{
				pszLPDURet[(*pusLenRet)] = ucPFortOctetVal+0x30;
			}
			else if(ucPFortOctetVal == 10)
			{
				pszLPDURet[(*pusLenRet)] = 'A';
			}
			else if(ucPFortOctetVal == 11)
			{
				pszLPDURet[(*pusLenRet)] = 'B';
			}
			else if(ucPFortOctetVal == 12)
			{
				pszLPDURet[(*pusLenRet)] = 'C';
			}
			else if(ucPFortOctetVal == 13)
			{
				pszLPDURet[(*pusLenRet)] = 'D';
			}
			else if(ucPFortOctetVal == 14)
			{
				pszLPDURet[(*pusLenRet)] = 'E';
			}
			else
			{
				pszLPDURet[(*pusLenRet)] = 0x30;	
			}
			(*pusLenRet)++;

			if(ucPFaibleOctetVal < 10)
			{
				pszLPDURet[(*pusLenRet)] = ucPFaibleOctetVal+0x30;
			}
			else if(ucPFaibleOctetVal == 10)
			{
				pszLPDURet[(*pusLenRet)] = 'A';
			}
			else if(ucPFaibleOctetVal == 11)
			{
				pszLPDURet[(*pusLenRet)] = 'B';
			}
			else if(ucPFaibleOctetVal == 12)
			{
				pszLPDURet[(*pusLenRet)] = 'C';
			}
			else if(ucPFaibleOctetVal == 13)
			{
				pszLPDURet[(*pusLenRet)] = 'D';
			}
			else if(ucPFaibleOctetVal == 14)
			{
				pszLPDURet[(*pusLenRet)] = 'E';
			}
			else
			{
				pszLPDURet[(*pusLenRet)] = 0x30;	
			}
			(*pusLenRet)++;


			usCmpConvert++; 
		}
		else
		{
			pszLPDURet[(*pusLenRet)] = pszLPDUReceive[usCmp]; 
			(*pusLenRet)++;
		}
	}
}






INT ActRepProgHorPB(PVOID pvData)
{
INT iEvt = DEVIO_STATEMACHINE_OK;
PDEVIO_EQUIP_WIT pCtxEq;
USHORT usErreur, usTypeRequest; 
PDEVIO_SRV_READ		psSrvReadReqPB;

CHAR	pszCodeRequest[DEVIO_LEN_ADDRESS+1];

	pCtxEq = (PDEVIO_EQUIP_WIT)	pvData;

	DevIOScreenMsg(DEVIO_SCR_GREEN,"\nActRepProgHorPB(%s) ",pCtxEq->achNameStateMachine);
	
	// On traite la réponse

	//JR le WIT easy retourne son planing sous la forme:
	//	Day=	00000000111110000001111100... etc...
	//	ASCII    octet non ascii 
	// on se retrouve avec des octet "0" == fin chaine de carractères PB
	// on va les retransformer en ASCII
	// DevioWITFiltreREpProgHoraire(pCtxEq->pszLPDUReceive,pCtxEq->pszLPDUReceive);
	if(pCtxEq->usTypeEqt == EASY)
	{
		if(pCtxEq->bReadProg)
		{
			/*USHORT				usLenLPDUReceive2; 
			PSZ					pszLPDUReceive2;
			//on double la capacité
			pszLPDUReceive2 = DevIOMemAlloc(pCtxEq->usLenLPDUReceive * 2);

			usErreur = DEVIO_SYSTEM_ERROR;

			
			if(pszLPDUReceive2)
			{
				CHAR aucTrame[300+4];
				memset(aucTrame,0,300+4);
				DevioWITFiltreRepProgHoraire(pCtxEq->pszLPDUReceive,pCtxEq->usLenLPDUReceive,pszLPDUReceive2,&usLenLPDUReceive2);
				memcpy(aucTrame,pszLPDUReceive2,min(300,usLenLPDUReceive2));

				strcat(aucTrame,"...");


			
				DevIOScreenMsg(DEVIO_SCR_GREEN,"\nDevioWITFiltreREpProgHoraire len(%d)= %s",
					usLenLPDUReceive2,
					aucTrame);

								
				usErreur = DevioWITDecodeRequest(	pCtxEq->pRequestForDiscoveryOrFile,
											pCtxEq->usRidForDiscoveryOrFile,
											pszLPDUReceive2,
											usLenLPDUReceive2);
				DevIOMemFree(pszLPDUReceive2);

			}*/
			usErreur = DevioWITDecodeRequest(	pCtxEq->pRequestForDiscoveryOrFile,
										pCtxEq->usRidForDiscoveryOrFile,
										pCtxEq->pszLPDUReceive,
										pCtxEq->usLenLPDUReceive,
										pCtxEq);
		}
		else
		{
			//JR 
			if(	(strstr(pCtxEq->pszLPDUReceive,"000"))||
				(strstr(pCtxEq->pszLPDUReceive,"OK"))||
				(strstr(pCtxEq->pszLPDUReceive,"Ok"))	)
			{
				iEvt = EVT_FILE_PB ;
			}
			else if(strstr(pCtxEq->pszLPDUReceive,"132"))
			{
				// on positionne l'événement
				//on libere
				if ( pCtxEq->pFileOrder ) DevIOTimeZoneFreeFileOrder(pCtxEq->pFileOrder);

				// on désalloue les exceptions sauvegardées
				if(pCtxEq->psException1Request) DevIOMemFree((PCHAR)pCtxEq->psException1Request);
				if(pCtxEq->psException2Request) DevIOMemFree((PCHAR)pCtxEq->psException2Request);
				// on désalloue les ressources sauvegardées
				if(pCtxEq->psRessProgHoraire) DevIOMemFree((PCHAR)pCtxEq->psRessProgHoraire);
				// on libère
				//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!first probleme
				if(pCtxEq->pRequestForDiscoveryOrFile)
					DevIOMemFree(pCtxEq->pRequestForDiscoveryOrFile);

				pCtxEq->pRequestForDiscoveryOrFile = NULL;

				AckRequestWithState(pCtxEq->pRequest,pCtxEq->usRid,DEVIO_ILLEGAL);


				DevIOReqSendL(sDevioIEWit.aucServerName,pCtxEq->usRid,pCtxEq->pRequest,
														pCtxEq->ulLength,pCtxEq->usPriority);
				if(sDevioIEWit.bScreen)
					DevIOScreenReq(DEVIO_RESPONSE, pCtxEq->usRid,pCtxEq->pRequest);
				// on libère le service puisqu'il est acquitté
				DevIOMemFree(pCtxEq->pRequest);
	
				iEvt = EVT_FILE_NOT_OK; // ?? + libération ??
			
			}
			else if(strstr(pCtxEq->pszLPDUReceive,"133"))
			{
				// on positionne l'événement
				//on libere
				if ( pCtxEq->pFileOrder ) DevIOTimeZoneFreeFileOrder(pCtxEq->pFileOrder);

				// on désalloue les exceptions sauvegardées
				if(pCtxEq->psException1Request) DevIOMemFree((PCHAR)pCtxEq->psException1Request);
				if(pCtxEq->psException2Request) DevIOMemFree((PCHAR)pCtxEq->psException2Request);
				// on désalloue les ressources sauvegardées
				if(pCtxEq->psRessProgHoraire) DevIOMemFree((PCHAR)pCtxEq->psRessProgHoraire);
				// on libère
				//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!first probleme
				if(pCtxEq->pRequestForDiscoveryOrFile)
					DevIOMemFree(pCtxEq->pRequestForDiscoveryOrFile);

				pCtxEq->pRequestForDiscoveryOrFile = NULL;

				AckRequestWithState(pCtxEq->pRequest,pCtxEq->usRid,DEVIO_BAD_PARAMETERS);


				DevIOReqSendL(sDevioIEWit.aucServerName,pCtxEq->usRid,pCtxEq->pRequest,
														pCtxEq->ulLength,pCtxEq->usPriority);
				if(sDevioIEWit.bScreen)
					DevIOScreenReq(DEVIO_RESPONSE, pCtxEq->usRid,pCtxEq->pRequest);
				// on libère le service puisqu'il est acquitté
				DevIOMemFree(pCtxEq->pRequest);
				
				iEvt = EVT_FILE_NOT_OK; // ?? + libération ??
			}
			else
			{
				// on positionne l'événement
					// on positionne l'événement
				//on libere
				if ( pCtxEq->pFileOrder ) DevIOTimeZoneFreeFileOrder(pCtxEq->pFileOrder);

				// on désalloue les exceptions sauvegardées
				if(pCtxEq->psException1Request) DevIOMemFree((PCHAR)pCtxEq->psException1Request);
				if(pCtxEq->psException2Request) DevIOMemFree((PCHAR)pCtxEq->psException2Request);
				// on désalloue les ressources sauvegardées
				if(pCtxEq->psRessProgHoraire) DevIOMemFree((PCHAR)pCtxEq->psRessProgHoraire);
				// on libère
				//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!first probleme
				if(pCtxEq->pRequestForDiscoveryOrFile)
					DevIOMemFree(pCtxEq->pRequestForDiscoveryOrFile);

				pCtxEq->pRequestForDiscoveryOrFile = NULL;

				AckRequestWithState(pCtxEq->pRequest,pCtxEq->usRid,DEVIO_SYSTEM_ERROR);


				DevIOReqSendL(sDevioIEWit.aucServerName,pCtxEq->usRid,pCtxEq->pRequest,
														pCtxEq->ulLength,pCtxEq->usPriority);
				if(sDevioIEWit.bScreen)
					DevIOScreenReq(DEVIO_RESPONSE, pCtxEq->usRid,pCtxEq->pRequest);
				// on libère le service puisqu'il est acquitté
				DevIOMemFree(pCtxEq->pRequest);

				iEvt = EVT_FILE_NOT_OK; // ?? + libération ??
			}
			return(iEvt);
		}

		
	}
	else
	{
		usErreur = DevioWITDecodeRequest(	pCtxEq->pRequestForDiscoveryOrFile,
										pCtxEq->usRidForDiscoveryOrFile,
										pCtxEq->pszLPDUReceive,
										pCtxEq->usLenLPDUReceive,
										pCtxEq);
	}
	if(usErreur)
	{
		// réponse de type Statut : aucune boucle paramétrée
		// ou reponse à une ecriture incorrecte
		DevIOScreenMsg(DEVIO_SCR_RED,
						   "\nERROR [%s] fct DevioWITDecodeRequest for RepProgHorPB returns(%d,%s)",
							pCtxEq->achNameStateMachine,
							usErreur,
							DevIOStatus2Text(usErreur));

		//on libere
		if ( pCtxEq->pFileOrder ) DevIOTimeZoneFreeFileOrder(pCtxEq->pFileOrder);

		// on désalloue les exceptions sauvegardées
		if(pCtxEq->psException1Request) DevIOMemFree((PCHAR)pCtxEq->psException1Request);
		if(pCtxEq->psException2Request) DevIOMemFree((PCHAR)pCtxEq->psException2Request);
		// on désalloue les ressources sauvegardées
		if(pCtxEq->psRessProgHoraire) DevIOMemFree((PCHAR)pCtxEq->psRessProgHoraire);
		// on libère
		//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!first probleme
		if(pCtxEq->pRequestForDiscoveryOrFile)
			DevIOMemFree(pCtxEq->pRequestForDiscoveryOrFile);

		pCtxEq->pRequestForDiscoveryOrFile = NULL;

		AckRequestWithState(pCtxEq->pRequest,pCtxEq->usRid,usErreur);


		DevIOReqSendL(sDevioIEWit.aucServerName,pCtxEq->usRid,pCtxEq->pRequest,
												pCtxEq->ulLength,pCtxEq->usPriority);
		if(sDevioIEWit.bScreen)
			DevIOScreenReq(DEVIO_RESPONSE, pCtxEq->usRid,pCtxEq->pRequest);
		// on libère le service puisqu'il est acquitté
		DevIOMemFree(pCtxEq->pRequest);
		// on positionne l'événement
		iEvt = EVT_FILE_NOT_OK ;

	}
	else
	{
		// on analyse
		psSrvReadReqPB = (PDEVIO_SRV_READ)pCtxEq->pRequestForDiscoveryOrFile ;

		// on détermine le type d'échanges : type lecture PB...
		usErreur = WITGetTypeRequest(pCtxEq->pRequestForDiscoveryOrFile, pCtxEq->usRidForDiscoveryOrFile, &usTypeRequest, pszCodeRequest);

		// si pas d'erreur
		if(usErreur == DEVIO_OK)
		{
			switch(usTypeRequest)
			{

			case WIT_REQ_R_PB:
				// réponse à PB 
				DevIOScreenMsg(DEVIO_SCR_BLACK,"\n PLANNING : WIT Response Request PB? <%s> <%s>",
										psSrvReadReqPB->aucEquipmentAddress,
										psSrvReadReqPB->aucEquipmentCallAddress) ;

				// on a des reponses
				// on envoie au serveur
				usErreur = WITSendServerPlanningForClip(pCtxEq,  psSrvReadReqPB);
				
				// on positionne l'événement
				iEvt = EVT_FILE_PB ;

				break;

			case WIT_REQ_R_eRESS:
				// réponse à eRESS 

				// on envoie au serveur
				usErreur = WITSendServerPlanningForEasy(pCtxEq,  psSrvReadReqPB);

				// on positionne l'événement
				iEvt = EVT_FILE_PB ;

				break;

			case WIT_REQ_W_PB:
				// réponse de type Statut à une ecriture OK
				DevIOScreenMsg(DEVIO_SCR_BLACK,"\n PLANNING : WIT Response Request PB! <%s> <%s>",
										psSrvReadReqPB->aucEquipmentAddress,
										psSrvReadReqPB->aucEquipmentCallAddress) ;

				// on positionne l'événement
				iEvt = EVT_FILE_PB ;

				break;

			case WIT_REQ_W_eRESS:
				// réponse de type Statut à une ecriture OK
				DevIOScreenMsg(DEVIO_SCR_BLACK,"\n PLANNING : WIT Response Request eRESS! <%s> <%s>",
										psSrvReadReqPB->aucEquipmentAddress,
										psSrvReadReqPB->aucEquipmentCallAddress) ;

				// on positionne l'événement
				iEvt = EVT_FILE_PB ;

				break;
			default:
				usErreur = DEVIO_NOT_SUPPORTED;
				if ( pCtxEq->pFileOrder ) DevIOTimeZoneFreeFileOrder(pCtxEq->pFileOrder);

				// on désalloue les exceptions sauvegardées
				if(pCtxEq->psException1Request) DevIOMemFree((PCHAR)pCtxEq->psException1Request);
				if(pCtxEq->psException2Request) DevIOMemFree((PCHAR)pCtxEq->psException2Request);
				// on désalloue les ressources sauvegardées
				if(pCtxEq->psRessProgHoraire) DevIOMemFree((PCHAR)pCtxEq->psRessProgHoraire);

				AckRequestWithState(pCtxEq->pRequest,pCtxEq->usRid,usErreur);


				DevIOReqSendL(sDevioIEWit.aucServerName,pCtxEq->usRid,pCtxEq->pRequest,
														pCtxEq->ulLength,pCtxEq->usPriority);
				if(sDevioIEWit.bScreen)
					DevIOScreenReq(DEVIO_RESPONSE, pCtxEq->usRid,pCtxEq->pRequest);
				// on libère le service puisqu'il est acquitté
				DevIOMemFree(pCtxEq->pRequest);
				
				// on positionne l'événement
				iEvt = EVT_FILE_NOT_OK; // ?? + libération ??

				break;
			}

		}
		else
		{
			// on positionne l'événement
			if ( pCtxEq->pFileOrder ) DevIOTimeZoneFreeFileOrder(pCtxEq->pFileOrder);

			// on désalloue les exceptions sauvegardées
			if(pCtxEq->psException1Request) DevIOMemFree((PCHAR)pCtxEq->psException1Request);
			if(pCtxEq->psException2Request) DevIOMemFree((PCHAR)pCtxEq->psException2Request);
			// on désalloue les ressources sauvegardées
			if(pCtxEq->psRessProgHoraire) DevIOMemFree((PCHAR)pCtxEq->psRessProgHoraire);
			// on libère
			//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!first probleme

			pCtxEq->pRequestForDiscoveryOrFile = NULL;

			AckRequestWithState(pCtxEq->pRequest,pCtxEq->usRid,usErreur);


			DevIOReqSendL(sDevioIEWit.aucServerName,pCtxEq->usRid,pCtxEq->pRequest,
													pCtxEq->ulLength,pCtxEq->usPriority);
			if(sDevioIEWit.bScreen)
				DevIOScreenReq(DEVIO_RESPONSE, pCtxEq->usRid,pCtxEq->pRequest);
			// on libère le service puisqu'il est acquitté
			// on libère le service puisqu'il est acquitté
			DevIOMemFree(pCtxEq->pRequest);
			iEvt = EVT_FILE_NOT_OK; // ?? + libération ??
		}

		// on désalloue la requete de lecture
		DevIOMemFree((PCHAR)psSrvReadReqPB);
//!!!!!!!!!!!!!!!!!!!!!!!!
		pCtxEq->pRequestForDiscoveryOrFile = NULL;

	}


	return(iEvt);
}

/*
pour - acquitter la réponse au server
	 - envoyer les infos au server si besoin
*/
INT	ActAckProgHor(PVOID pvData)
{
INT iEvt = DEVIO_STATEMACHINE_OK;
PDEVIO_EQUIP_WIT pCtxEq;
USHORT usErreur = DEVIO_OK;
PDEVIO_SRV_FILE				pReqEquipmentFile;
	

	pCtxEq = (PDEVIO_EQUIP_WIT)	pvData;

	if(sDevioIEWit.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nActAckProgHor(%s) ",pCtxEq->achNameStateMachine);

	pReqEquipmentFile = (PDEVIO_SRV_FILE) pCtxEq->pRequest;

	// On envoie au serveur des infos si besoin

	if(pCtxEq->bReadProg)
	{
		// cas d'une lecture
		//on ecrit le fichier pour l'éqt
		if(pCtxEq->usTypeEqt == EASY)
			strcpy(pCtxEq->pFileOrder->achType,"EASY");
		else
			strcpy(pCtxEq->pFileOrder->achType,"CLIP");
		usErreur = DevIOTimeZoneWriteFile( pReqEquipmentFile->sFile.aucDirFileSource, pCtxEq->pFileOrder );
		if ( usErreur != DEVIO_OK )
		{
			DevIOScreenMsg(DEVIO_SCR_RED, "\n Can't write file %s", pReqEquipmentFile->sFile.aucDirFileSource);
		}

	}

	//on libere
	if ( pCtxEq->pFileOrder ) DevIOTimeZoneFreeFileOrder(pCtxEq->pFileOrder);
	

	// on désalloue les exceptions sauvegardées

	if(pCtxEq->psException1Request) DevIOMemFree((PCHAR)pCtxEq->psException1Request);
	if(pCtxEq->psException2Request) DevIOMemFree((PCHAR)pCtxEq->psException2Request);

	// on désalloue les ressources sauvegardées
	if(pCtxEq->psRessProgHoraire) DevIOMemFree((PCHAR)pCtxEq->psRessProgHoraire);

	// on libère
//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!first probleme
	if(pCtxEq->pRequestForDiscoveryOrFile)
		DevIOMemFree(pCtxEq->pRequestForDiscoveryOrFile);

	pCtxEq->pRequestForDiscoveryOrFile = NULL;
	
	AckRequestWithState(pCtxEq->pRequest,pCtxEq->usRid,usErreur);


	DevIOReqSendL(sDevioIEWit.aucServerName,pCtxEq->usRid,pCtxEq->pRequest,
											pCtxEq->ulLength,pCtxEq->usPriority);
	if(sDevioIEWit.bScreen)
		DevIOScreenReq(DEVIO_RESPONSE, pCtxEq->usRid,pCtxEq->pRequest);
		// on libère le service puisqu'il est acquitté
	DevIOMemFree(pCtxEq->pRequest);


	iEvt = DevioWITReturnTypeOfNextRequestIn2Queue(pCtxEq);
	
	return(iEvt);
}

