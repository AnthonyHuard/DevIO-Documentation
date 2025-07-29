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
extern BOOL WITExtractNumRess(CHAR pszAllParameters[],		PSZ pszParameterLookfor,
							   PINT piParameterValue);

extern BOOL WITExtractNumRessByName(PSZ pszName,INT len,
							   PINT piParameterValue,
							   PDEVIO_EQUIP_WIT pCtxEqt);

extern USHORT WITReadFileOrderForPE(PDEVIO_EQUIP_WIT pCtxEqt);


VOID WITFormatName( PUCHAR pucName, PCHAR pchDescription )
{
	USHORT usCmp;
	size_t len1 = strlen( pucName ),
		   len2 = strlen( pchDescription );

	while(	( len2 > 1 && pchDescription[ len2 - 1 ] == ' ' )||
			( len2 > 1 && pchDescription[ len2 - 1 ] == '.' )	)
	{
		pchDescription[ len2 - 1 ] = '\0';
		len2 -= 1;
	}
	
	if ( len1 + len2 + 1 > DEVIO_LEN_OBJECT_NAME )
	{
		len2 = DEVIO_LEN_OBJECT_NAME - 1 - len1; // Simple truncature
	}
	memmove( pucName + len2 + 1, pucName, len1 + 1 );

	for(usCmp = 0 ; usCmp < len2; usCmp++)
	{
		CHAR c = pchDescription[usCmp];
		if( c == 'é' || c == 'è' || c == 'ê' || c == 'ë' )
		{
			pucName[usCmp] = 'e';
		}
		else if(c == 'à' || c == 'â' || c == 'ä')
		{
			pucName[usCmp] = 'a';
		}
		else if(c == 'ù' || c == 'û' || c == 'ü')
		{
			pucName[usCmp] = 'u';
		}
		else if(c == 'ç')
		{
			pucName[usCmp] = 'c';
		}
/*		else if( c == '/' || c == '\\' )
		{
			pucName[usCmp] = '-';
		}
*/		else if(( c >= 'a' && c <= 'z' ) ||
				( c >= 'A' && c <= 'Z' ) ||
				( c >= '0' && c <= '9' ) )
		{
			pucName[usCmp] = c;
		}
		else
		{
			pucName[usCmp] = '_';
		}
	}

	pucName[ len2 ] = '_';
}



INT ActEmetDiscoveryRef(PVOID pvData)
{
INT iEvt = DEVIO_STATEMACHINE_OK;
PDEVIO_EQUIP_WIT pCtxEq = NULL;
USHORT usError, usNbElt, usCmp; 
USHORT usCmpData ;
PDEVIO_SRV_EQUIPMENT_DISCOVERY		pReqEquipmentDiscovery = NULL;
PDEVIO_SRV_FILE				pReqEquipmentFile = NULL;
ULONG ulTailleInitData;
PUCHAR pucDataBuffer = NULL;
CHAR	achEquipmentParameters[DEVIO_LEN_OBJECT_PARAMETERS+1];
UCHAR	aucEquipmentAddressSave[DEVIO_LEN_ADDRESS_EQUIPMENT+1];
UCHAR	aucEquipmentParametersSave[DEVIO_LEN_PARAMETERS+1];
UCHAR	aucEquipmentCallAddressSave[DEVIO_LEN_CALL_ADDRESS+1]; 
BOOL	bLectureOnly;
PDEVIO_SRV_READ		psSrvRead = NULL;
ULONG	ulLenRequest, ulLenRecord; 
_DEVIO_PSTRUCT						psDevIODBStruct;
_DEVIO_EQUIPMENT					sDevIOEquipment;

	pCtxEq = (PDEVIO_EQUIP_WIT)	pvData;

	DevIOScreenMsg(DEVIO_SCR_GREEN,"\nActEmetDiscoveryRef(%s) ",pCtxEq->achNameStateMachine);

	usError = DevioWITGetRequestInQueue(pCtxEq,
				   &(pCtxEq->pRequest),
				   &pCtxEq->usRid,
				   &pCtxEq->ulLength,
				   &pCtxEq->usPriority);
	

	if(!usError)
	{
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nActEmetDiscoveryRef(%s) version %d ucEquiptype %x",pCtxEq->achNameStateMachine,pCtxEq->usVersion,pCtxEq->ucEquipType);
		//DDM2966 si version du force inférieur à 66 (== 3.9) la requete REF est non supportée ( cf doc AD)
		if ( pCtxEq->ucEquipType >= 0x20 && pCtxEq->ucEquipType <= 0x28 && pCtxEq->usVersion < 66 )
		{
			switch(pCtxEq->usRid)
			{
				case DEVIO_RID_DISCOVERY:
					pReqEquipmentDiscovery = (PDEVIO_SRV_EQUIPMENT_DISCOVERY) pCtxEq->pRequest;
					// initialisation de l'AD
					pCtxEq->usNbRessInEqt = 0;
					pCtxEq->usIndice = 0;
					pCtxEq->usNbRessInReq = 10; // AFAIRE paramétrable
					pCtxEq->usNbTraceInReq = 10;

					if( strstr( pReqEquipmentDiscovery->achDiscoveryArguments, DEVIO_PREFIXE_DISCOVERY_ITEM_HISTORICAL_DATA_CREATE ))
					{
						// Duplication
						pCtxEq->bItemOPCRealTime= TRUE;
					}
					else
					{
						// pas de création Item OPC pour le temps réel
						pCtxEq->bItemOPCRealTime= FALSE;

					}
					// on alloue pour le stockage des ressources
					ulLenRecord = sizeof(PDISCOVERY_RECORD_RESS_REQUEST) +  ((MAX_RESSOURCE + 1 ) * sizeof(_DISCOVERY_RECORD_RESS)) ;
					pCtxEq->psDiscoveryRessRequest = (PDISCOVERY_RECORD_RESS_REQUEST) DevIOMemAlloc(ulLenRecord) ;

					// initialisation du type
					if(pCtxEq->psDiscoveryRessRequest) 	//securité
					{
						for(usCmp = 0 ; usCmp < MAX_RESSOURCE ; usCmp++)
						{
							pCtxEq->psDiscoveryRessRequest->sDiscoveryRecordRess[usCmp].usType = DEVIO_BLOC ; //7
						}
					}
					// initialisation de l'AD pour un force
					pCtxEq->usTypeEqt = FORCE; //bref c'est un force !

					pCtxEq->usNumRessStart = 0;
					pCtxEq->usNumRessEnd = 127;
					pCtxEq->usNumTraceStart = 1;
					pCtxEq->usNumTraceEnd = 26;
					pCtxEq->usNumRessForDiscovery = pCtxEq->usNumRessStart;
					pCtxEq->usNumTraceForDiscovery = pCtxEq->usNumTraceStart;
					//Ad de l'equip
					memset( &sDevIOEquipment, 0, sizeof(sDevIOEquipment) );

					memcpy( sDevIOEquipment.aucAddress, pReqEquipmentDiscovery->aucEquipmentAddress, DEVIO_LEN_ADDRESS_EQUIPMENT + 1 );
					memcpy( sDevIOEquipment.aucParameters, pReqEquipmentDiscovery->aucEquipmentParameters, DEVIO_LEN_PARAMETERS + 1 );

					psDevIODBStruct.psEquipment = &sDevIOEquipment;

							
							
					usError = DevIOStartDiscovery(pReqEquipmentDiscovery, // adresse de la requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
													
													  DEVIO_EQUIPMENT,		//	
													  psDevIODBStruct, // 
													  0,			
													  NULL,
													  &pCtxEq->HandleEquipementDiscovery,
														  DEVIO_NO_FLAG);									
					if(usError)
					{
						AckRequestWithState(pCtxEq->pRequest,pCtxEq->usRid,usError);

						DevIOReqSendL(sDevioIEWit.aucServerName,pCtxEq->usRid,pCtxEq->pRequest,
														pCtxEq->ulLength,pCtxEq->usPriority);
						DevIOScreenReq(DEVIO_RESPONSE, pCtxEq->usRid,pCtxEq->pRequest);
						// on libère le service puisqu'il est acquitté
						DevIOMemFree(pCtxEq->pRequest);

						// on positionne l'événement
						iEvt = EVT_DIS_NOT_OK; // + libération ??

					}
					else
					{		
						// on positionne l'événement pour cascader
						iEvt = EVT_DIS_RESS;
					}



					break;
				default:
					//un force ne supporte pas les plannings!
					usError = DEVIO_NOT_SUPPORTED;
					DevIOScreenMsg(DEVIO_SCR_RED,"\n DISCOVERY or FILE : Allocation Memory Error");
					AckRequestWithState(pCtxEq->pRequest,pCtxEq->usRid,usError);

					DevIOReqSendL(sDevioIEWit.aucServerName,pCtxEq->usRid,pCtxEq->pRequest,
													pCtxEq->ulLength,pCtxEq->usPriority);
					if(sDevioIEWit.bScreen)
						DevIOScreenReq(DEVIO_RESPONSE, pCtxEq->usRid,pCtxEq->pRequest);
					// on libère le service puisqu'il est acquitté
					DevIOMemFree(pCtxEq->pRequest);
					iEvt = EVT_ENCODE_ERROR;
					break;
			}


		}
		else
		{
		
			switch(pCtxEq->usRid)
			{
				case DEVIO_RID_DISCOVERY:
					pReqEquipmentDiscovery = (PDEVIO_SRV_EQUIPMENT_DISCOVERY) pCtxEq->pRequest;

					// initialisation
					pCtxEq->usNbRessInEqt = 0;
					pCtxEq->usIndice = 0;
					pCtxEq->usNbRessInReq = 10; // AFAIRE paramétrable
					pCtxEq->usNbTraceInReq = 10;

					memset(achEquipmentParameters,0,DEVIO_LEN_OBJECT_PARAMETERS ) ;
					strcpy(achEquipmentParameters, pCtxEq->aucEquipmentParameters);
					if( strstr( pReqEquipmentDiscovery->achDiscoveryArguments, DEVIO_PREFIXE_DISCOVERY_ITEM_HISTORICAL_DATA_CREATE ))
					{
						// Duplication
						pCtxEq->bItemOPCRealTime= TRUE;
					}
					else
					{
						// pas de création Item OPC pour le temps réel
						pCtxEq->bItemOPCRealTime= FALSE;

					}

					// on alloue pour le stockage des ressources
					ulLenRecord = sizeof(PDISCOVERY_RECORD_RESS_REQUEST) +  ((MAX_RESSOURCE + 1 ) * sizeof(_DISCOVERY_RECORD_RESS)) ;
					pCtxEq->psDiscoveryRessRequest = (PDISCOVERY_RECORD_RESS_REQUEST) DevIOMemAlloc(ulLenRecord) ;

					// initialisation du type
					if(pCtxEq->psDiscoveryRessRequest) 	//securité
					{
						for(usCmp = 0 ; usCmp < MAX_RESSOURCE ; usCmp++)
						{
							pCtxEq->psDiscoveryRessRequest->sDiscoveryRecordRess[usCmp].usType = DEVIO_BLOC ; //7
						}
					}

					memset(aucEquipmentAddressSave,0,DEVIO_LEN_ADDRESS_EQUIPMENT ) ;
					memset(aucEquipmentCallAddressSave,0,DEVIO_LEN_CALL_ADDRESS ) ;
					memset(aucEquipmentParametersSave,0,DEVIO_LEN_PARAMETERS ) ;
					// on sauvegarde l'adresse issue de la demande
					strcpy(aucEquipmentAddressSave,
							pReqEquipmentDiscovery->aucEquipmentAddress); 

					// on sauvegarde le call adresse issu de la demande
					strcpy(aucEquipmentCallAddressSave,
							pReqEquipmentDiscovery->aucEquipmentCallAddress);

					// on sauvegarde les parametres issus de la demande
					strcpy(aucEquipmentParametersSave,
							pReqEquipmentDiscovery->aucEquipmentParameters);

					break;

				case DEVIO_RID_FILE:
					pReqEquipmentFile = (PDEVIO_SRV_FILE) pCtxEq->pRequest;

					switch ( pReqEquipmentFile->sFile.usIoCtrl )
					{
						case DEVIO_UNLOAD:
							bLectureOnly = TRUE;
							pCtxEq->bReadProg = TRUE;
							pCtxEq->usRidForDiscoveryOrFile = DEVIO_RID_READ ;
							break;

						case DEVIO_LOAD:
							bLectureOnly = FALSE;
							pCtxEq->bReadProg = FALSE;
							pCtxEq->usRidForDiscoveryOrFile = DEVIO_RID_WRITE ;
							break;

						default:
							usError = DEVIO_NOT_SUPPORTED;
							break;

					}
					if ( usError != DEVIO_OK )
					{
						DevIOScreenMsg(DEVIO_SCR_RED, "\n Unsupported request");

					}
					else
					{


						if(strcmp(pReqEquipmentFile->aucFileAddress,WIT_ADR_PLANNING)==0)
						{
							// lecture du fichier
							usError = DevIOTimeZoneReadFile( pReqEquipmentFile->sFile.aucDirFileSource,
											&pCtxEq->pFileOrder,
											bLectureOnly );
							if ( usError != DEVIO_OK )
							{
								DevIOScreenMsg(DEVIO_SCR_RED, "\n Can't read file %s", pReqEquipmentFile->sFile.aucDirFileSource);
							}

						}
						else
						{
							DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad file address");
							usError = DEVIO_BAD_CONFIG;

						}

					}
					if ( usError != DEVIO_OK )
					{

						AckRequestWithState(pCtxEq->pRequest,pCtxEq->usRid,usError);

						DevIOReqSendL(sDevioIEWit.aucServerName,pCtxEq->usRid,pCtxEq->pRequest,
														pCtxEq->ulLength,pCtxEq->usPriority);
						if(sDevioIEWit.bScreen)
							DevIOScreenReq(DEVIO_RESPONSE, pCtxEq->usRid,pCtxEq->pRequest);
						// on libère le service puisqu'il est acquitté
						DevIOMemFree(pCtxEq->pRequest);

						iEvt = EVT_ENCODE_ERROR;
					}
					else
					{

						// initialisation
						//AFAIRE
						memset(aucEquipmentAddressSave,0,DEVIO_LEN_ADDRESS_EQUIPMENT ) ;
						memset(aucEquipmentCallAddressSave,0,DEVIO_LEN_CALL_ADDRESS ) ;
						memset(aucEquipmentParametersSave,0,DEVIO_LEN_PARAMETERS ) ;
						// on sauvegarde l'adresse issue de la demande
						strcpy(aucEquipmentAddressSave,
								pReqEquipmentFile->aucEquipmentAddress); 

						// on sauvegarde le call adresse issu de la demande
						strcpy(aucEquipmentCallAddressSave,
								pReqEquipmentFile->aucEquipmentCallAddress);

						// on sauvegarde les parametres issus de la demande
						strcpy(aucEquipmentParametersSave,
								pReqEquipmentFile->aucEquipmentParameters);
					}
					break;
			}

			if(!usError)
			{
				usNbElt = 1; // Version

				// allocation complete de la requete
				// DEVIO_SRV_READ + n elt (donc n-1 car premier compris dans la structure DEVIO_SRV_READ)
				// + la taille max des elts de type ARRAY cad :
				// 20 caracteres pour libelle
				// pour la taille des elts de type ARRAY il faut donc 60 caracteres
				ulLenRequest = sizeof(DEVIO_SRV_READ) +  (LEN_VERSION+1)*usNbElt;

				psSrvRead = (PDEVIO_SRV_READ)DevIOMemAlloc(ulLenRequest) ;

				if(psSrvRead)
				{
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
					psSrvRead->usBlocTypeIO = DEVIO_INPUT ;

					// Nombre d'infos du bloc..
					psSrvRead->usNumberOfData = usNbElt;  

					// infos de l'équipement
					// on recopie l'adresse issue de la demande
					strcpy(psSrvRead->aucEquipmentAddress, aucEquipmentAddressSave); 

					// on recopie le call adresse issu de la demande
					strcpy(psSrvRead->aucEquipmentCallAddress, aucEquipmentCallAddressSave);

					// on recopie les parametres issus de la demande
					strcpy(psSrvRead->aucEquipmentParameters, aucEquipmentParametersSave);

					// Bloc associé aux informations de la requete REF
					strcpy(psSrvRead->aucBlocAddress, WIT_ADR_REF);

					usCmpData = 0 ;
					ulTailleInitData = sizeof(DEVIO_SRV_READ) +  ((usNbElt - 1) * sizeof(DEVIO_SRV_OBJECT));
					pucDataBuffer = (PCHAR)((PUCHAR)(psSrvRead) + ulTailleInitData) ;

					// le type 
					psSrvRead->sObject[usCmpData].usType = DEVIO_DATA_ARRAY;
					// le type IO
					psSrvRead->sObject[usCmpData].usTypeIO =  DEVIO_INPUT;

					// init du pointeur de donnnee type tableau
					psSrvRead->sObject[usCmpData].sValue.sBuffer.pvData  = pucDataBuffer;

					// la taille max
					psSrvRead->sObject[usCmpData].sValue.sBuffer.usLengthMax = LEN_VERSION+1;

					// Version
					strcpy(psSrvRead->sObject[usCmpData].aucAddress, WIT_ADR_REF_VERSION);


					pCtxEq->pRequestForDiscoveryOrFile = psSrvRead;
					usError = DevioWITEncodeRequest(pCtxEq->pRequestForDiscoveryOrFile,
													DEVIO_RID_READ,
													pCtxEq->abyLPDUSend,
													&(pCtxEq->usLenLPDUSend),
													pCtxEq);
					if(!usError)
					{
						//ON place dans la file D'ENVOI
						pCtxEq->usCurrentRetry = 0;
						switch(pCtxEq->usRid)
						{
							case DEVIO_RID_DISCOVERY:
								usError = DevioWitChannelSend(pReqEquipmentDiscovery->sHeader.aucChannelInterface,
											pReqEquipmentDiscovery->sHeader.aucChannelAddress,
											pReqEquipmentDiscovery->aucEquipmentCallAddress,
											pCtxEq->aucEquipmentAddress,
											pCtxEq->ulTimeOut, // AFAIRE ??
											pCtxEq->usLenLPDUSend,
											pCtxEq->abyLPDUSend,
											FALSE,
											pCtxEq->bIncoming);
								break;

							case DEVIO_RID_FILE:
								usError = DevioWitChannelSend(pReqEquipmentFile->sHeader.aucChannelInterface,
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
						if(usError)
						{
							DevIOScreenMsg(DEVIO_SCR_RED,
									   "\n DISCOVERY or FILE: ERROR [%s] fct DevioWitChannelSend return(%d,%s)",
										pCtxEq->achNameStateMachine,
										usError,
										DevIOStatus2Text(usError));
							AckRequestWithState(pCtxEq->pRequest,pCtxEq->usRid,usError);

							DevIOReqSendL(sDevioIEWit.aucServerName,pCtxEq->usRid,pCtxEq->pRequest,
															pCtxEq->ulLength,pCtxEq->usPriority);
							if(sDevioIEWit.bScreen)
								DevIOScreenReq(DEVIO_RESPONSE, pCtxEq->usRid,pCtxEq->pRequest);
							// on libère le service puisqu'il est acquitté
							DevIOMemFree(pCtxEq->pRequest);
							iEvt = EVT_ENCODE_ERROR;
							// on désalloue
							DevIOMemFree((PCHAR)psSrvRead);

						}
					}
					else
					{
						if(sDevioIEWit.bScreen)
							DevIOScreenMsg(DEVIO_SCR_RED,
									   "\n DISCOVERY or FILE: ERROR [%s] fct DevioWITEncodeRequest return(%d,%s)",
										pCtxEq->achNameStateMachine,
										usError,
										DevIOStatus2Text(usError));
						AckRequestWithState(pCtxEq->pRequest,pCtxEq->usRid,usError);

						DevIOReqSendL(sDevioIEWit.aucServerName,pCtxEq->usRid,pCtxEq->pRequest,
															pCtxEq->ulLength,pCtxEq->usPriority);
						if(sDevioIEWit.bScreen)
							DevIOScreenReq(DEVIO_RESPONSE, pCtxEq->usRid,pCtxEq->pRequest);
						// on libère le service puisqu'il est acquitté
						DevIOMemFree(pCtxEq->pRequest);
						iEvt = EVT_ENCODE_ERROR;
						
						// on désalloue
						DevIOMemFree((PCHAR)psSrvRead);
					}

				}
				else
				{
					usError = DEVIO_SYSTEM_ERROR;
					DevIOScreenMsg(DEVIO_SCR_RED,"\n DISCOVERY or FILE : Allocation Memory Error");
					AckRequestWithState(pCtxEq->pRequest,pCtxEq->usRid,usError);

					DevIOReqSendL(sDevioIEWit.aucServerName,pCtxEq->usRid,pCtxEq->pRequest,
													pCtxEq->ulLength,pCtxEq->usPriority);
					if(sDevioIEWit.bScreen)
						DevIOScreenReq(DEVIO_RESPONSE, pCtxEq->usRid,pCtxEq->pRequest);
					// on libère le service puisqu'il est acquitté
					DevIOMemFree(pCtxEq->pRequest);
					iEvt = EVT_ENCODE_ERROR;
				}

			}
		}
	}
	else
	{
		iEvt = EVT_ENCODE_ERROR;
		if(sDevioIEWit.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,
						   "\n DISCOVERY or FILE: ERROR [%s] fct DevioWITGetRequestInQueue return(%d,%s)",
							pCtxEq->achNameStateMachine,
							usError,
							DevIOStatus2Text(usError));
	}

	
	return(iEvt);
}


INT	ActRepDiscoveryRef(PVOID pvData)
{
INT iEvt = DEVIO_STATEMACHINE_OK;
PDEVIO_EQUIP_WIT pCtxEq;
USHORT usErreur, usTypeRequest;
PDEVIO_SRV_READ		psSrvRead;
PDEVIO_SRV_EQUIPMENT_DISCOVERY		pReqEquipmentDiscovery; 

CHAR pszCodeRequest[DEVIO_LEN_ADDRESS+1];
DEVIO_DISCOVERY_OTHERS_PARAMETERS	sOthersParameters;
_DEVIO_PSTRUCT						psDevIODBStruct;
_DEVIO_EQUIPMENT					sDevIOEquipment;
CHAR pszTypeEqt[5];
ULONG	ulLenRecord; 

	pCtxEq = (PDEVIO_EQUIP_WIT)	pvData;

	if(sDevioIEWit.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nActRepDiscoveryRef(%s) ",pCtxEq->achNameStateMachine);
	
	// On traite la réponse et on sauvegarde dans pCtxEq->pRequestForDiscoveryOrFile

	usErreur = DevioWITDecodeRequest(	pCtxEq->pRequestForDiscoveryOrFile,
										DEVIO_RID_READ,
										pCtxEq->pszLPDUReceive,
										pCtxEq->usLenLPDUReceive,
										pCtxEq);
	if(usErreur)
	{
		if(sDevioIEWit.bScreen)
			DevIOScreenMsg(DEVIO_SCR_WHITE,
						   "\nResponse Statut [%s] fct DevioWITDecodeRequest for RepDiscoveryRef returns(%d,%s)",
							pCtxEq->achNameStateMachine,
							usErreur,
							DevIOStatus2Text(usErreur));
		// réponse de type Statut
		// on suppose que c'est un EASY
		pCtxEq->usTypeEqt = EASY ;

		switch(pCtxEq->usRid)
		{
			case DEVIO_RID_DISCOVERY:
				// initialisation
				//JR erreur dans la doc WIT
				pCtxEq->usNumRessStart = 0;
//				pCtxEq->usNumRessEnd = 254;
pCtxEq->usNumRessEnd = 999;// FIXME

				//pCtxEq->usNumRessStart = 1;
				//pCtxEq->usNumRessEnd = 255;
				pCtxEq->usNbTraceInReq = 1; // Ajout CF 17/12/07 d'après WIT, on ne peut interroger d'une trace à la fois !!
				pCtxEq->usNumTraceStart = 1;
				if(strstr(pCtxEq->aucEquipmentParameters,WIT_ARG_AD_999_TRACE))
					pCtxEq->usNumTraceEnd = 999;
				else
					pCtxEq->usNumTraceEnd = 99;
				pCtxEq->usNumRessForDiscovery = pCtxEq->usNumRessStart;
				pCtxEq->usNumTraceForDiscovery = pCtxEq->usNumTraceStart;
				
				// on envoie au serveur
				pReqEquipmentDiscovery = (PDEVIO_SRV_EQUIPMENT_DISCOVERY ) pCtxEq->pRequest;

				memset( &sDevIOEquipment, 0, sizeof(sDevIOEquipment) );

				memcpy( sDevIOEquipment.aucAddress, pReqEquipmentDiscovery->aucEquipmentAddress, DEVIO_LEN_ADDRESS_EQUIPMENT + 1 );
				memcpy( sDevIOEquipment.aucParameters, pReqEquipmentDiscovery->aucEquipmentParameters, DEVIO_LEN_PARAMETERS + 1 );

				psDevIODBStruct.psEquipment = &sDevIOEquipment;

				usErreur = DevIOStartDiscovery(pReqEquipmentDiscovery, // adresse de la requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
												
												  DEVIO_EQUIPMENT,		//	
												  psDevIODBStruct, // 
												  0,			// autres paramètres découverts Version
												  NULL, // tableaux des paramètres découverts
												  &pCtxEq->HandleEquipementDiscovery,
													  DEVIO_NO_FLAG);									
				if(usErreur)
				{
					AckRequestWithState(pCtxEq->pRequest,pCtxEq->usRid,usErreur);

					DevIOReqSendL(sDevioIEWit.aucServerName,pCtxEq->usRid,pCtxEq->pRequest,
													pCtxEq->ulLength,pCtxEq->usPriority);
					DevIOScreenReq(DEVIO_RESPONSE, pCtxEq->usRid,pCtxEq->pRequest);
					// on libère le service puisqu'il est acquitté
					DevIOMemFree(pCtxEq->pRequest);
					// on positionne l'événement
					iEvt = EVT_DIS_NOT_OK; 

				}
				else
				{
				
					// on positionne l'événement pour cascader
					iEvt = EVT_DIS_RESS;
				}
			
				break;

			case DEVIO_RID_FILE:
				// initialisation
				pCtxEq->usNumRessStartProg = 1;
				pCtxEq->usNumRessEndProg = MAX_RESSOURCE_EASY;
				pCtxEq->usNumRessForProg = MAX_RESSOURCE_EASY - 1;//2 classes 340 et 341 ou pCtxEq->usNumRessStartProg;
				pCtxEq->usNbRessInReqProg = 10; // AFAIRE paramétrable
				
				pCtxEq->usNumProgStart = 1;
				pCtxEq->usNumProgForFile = pCtxEq->usNumProgStart;
				
				// on alloue pour le stockage des ressources EASY
				ulLenRecord = sizeof(PPROG_HORAIRE_RECORD_RESS) +  (MAX_RESSOURCE_EASY * sizeof(_PROG_HORAIRE_RESS)) ;
				pCtxEq->psRessProgHoraire = (PPROG_HORAIRE_RECORD_RESS) DevIOMemAlloc(ulLenRecord) ;
				
				pCtxEq->psRessProgHoraire->usNumberOfElements = 0;
				
				if (!pCtxEq->bReadProg)
				{
					// on doit ecrire les programmes horaires
					//lecture du fichier pour renseigner pCtxEq->psRessProgHoraire->usNumberOfElements
					//WITReadFileOrderForPE(pCtxEq);
					//ou initialisation à 1 et incrementation à chaque fois
					pCtxEq->psRessProgHoraire->usNumberOfElements =1;
					pCtxEq->pPlanningEncours = pCtxEq->pFileOrder->pFirstPlanning;
					// on n'a pas besoin de 2 requêtes
					// on passe directement à PB
					pCtxEq->usNumRessForProg = MAX_RESSOURCE_EASY+1;

				}
				// on positionne l'événement
				iEvt = EVT_FILE_PE; 
				break;

		}

	}
	else
	{
		// on analyse
		psSrvRead = (PDEVIO_SRV_READ)pCtxEq->pRequestForDiscoveryOrFile ;

		// on détermine le type d'échanges : type lecture RESS, ETAT...
		usErreur = WITGetTypeRequest(pCtxEq->pRequestForDiscoveryOrFile, DEVIO_RID_READ, &usTypeRequest, pszCodeRequest);

		// si pas d'erreur
		if(usErreur == DEVIO_OK)
		{
			switch(usTypeRequest)
			{

			case WIT_REQ_R_REF:
				// réponse à REF 
				DevIOScreenMsg(DEVIO_SCR_BLACK,"\n DISCOVERY or FILE : WIT Response Request REF <%s> <%s>",
										psSrvRead->aucEquipmentAddress,
										psSrvRead->aucEquipmentCallAddress) ;


				// Version
				//psSrvReadDiscovery->sObject[0].sValue.sBuffer.usLength;	// taille du 	
				strcpy(pCtxEq->achVersion,psSrvRead->sObject[0].sValue.sBuffer.pvData );	
				
				// affectation type d'équipement
				memset(pszTypeEqt,0,4);
				strncpy(pszTypeEqt,pCtxEq->achVersion,2);
				if((pCtxEq->achVersion[0] == CAR_CLIP)||(pCtxEq->achVersion[0] == 'A')||(pCtxEq->achVersion[0] == 'L'))
				{
					pCtxEq->usTypeEqt = CLIP ;

					switch(pCtxEq->usRid)
					{
						case DEVIO_RID_DISCOVERY:
							// initialisation
							pCtxEq->usNumRessStart = 0;
							pCtxEq->usNumRessEnd = 254;
							pCtxEq->usNumTraceStart = 1;
							pCtxEq->usNumTraceEnd = 80;
							pCtxEq->usNumRessForDiscovery = pCtxEq->usNumRessStart;
							pCtxEq->usNumTraceForDiscovery = pCtxEq->usNumTraceStart;
							break;

						case DEVIO_RID_FILE:
							// initialisation
							pCtxEq->usNumProgStart = 1;
							pCtxEq->usNumProgEnd = 4; //AFAIRE existe 16 ou 120 ou 140
							pCtxEq->usNumProgForFile = pCtxEq->usNumProgStart;
							pCtxEq->usNumListExceptStart = 1;
							pCtxEq->usNumListExceptEnd = 2;
							pCtxEq->usNumListExceptForFile = pCtxEq->usNumListExceptStart;

							// on alloue pour le stockage des exceptions CLIP
							ulLenRecord = sizeof(PEXCEPTION_RECORD_REQUEST) +  (MAX_EXCEPTION_CLIP * sizeof(_EXCEPTION_RECORD_PLANNING)) ;
							pCtxEq->psException1Request = (PEXCEPTION_RECORD_REQUEST) DevIOMemAlloc(ulLenRecord) ;
							pCtxEq->psException2Request = (PEXCEPTION_RECORD_REQUEST) DevIOMemAlloc(ulLenRecord) ;

							if (!pCtxEq->bReadProg)
							{
								// on doit ecrire les programmes horaires
								//lecture du fichier pour renseigner psException1Request->sExceptionRecord[*]
								WITReadFileOrderForPE(pCtxEq);
								pCtxEq->pPlanningEncours = pCtxEq->pFileOrder->pFirstPlanning;

							}
							break;

					}

					if( (strcmp(pszTypeEqt,WIT_ADR_REF_TYPE_CLIPNANO) == 0)||
						(strcmp(pszTypeEqt,"La") == 0)	)
						pCtxEq->usTypeEqt = CLIPN ;

					else if((strcmp(pszTypeEqt,WIT_ADR_REF_TYPE_CLIP) == 0)||
						(strcmp(pszTypeEqt,"AQ") == 0)	)
						pCtxEq->usTypeEqt = CLIP ;
				}
				else if (pCtxEq->achVersion[0] == CAR_FORCE)
				{

					pCtxEq->usTypeEqt = FORCE ;

					switch(pCtxEq->usRid)
					{
						case DEVIO_RID_DISCOVERY:
							// initialisation
							pCtxEq->usNumRessStart = 0;
							pCtxEq->usNumRessEnd = 127;
							pCtxEq->usNumTraceStart = 1;
							pCtxEq->usNumTraceEnd = 26;
							pCtxEq->usNumRessForDiscovery = pCtxEq->usNumRessStart;
							pCtxEq->usNumTraceForDiscovery = pCtxEq->usNumTraceStart;
							break;

						case DEVIO_RID_FILE:
							usErreur = DEVIO_NOT_SUPPORTED;
							break;

					}
				
					if(	(strcmp(pszTypeEqt,WIT_ADR_REF_TYPE_FORCEPLUS) == 0)||
						(strcmp(pszTypeEqt,WIT_ADR_REF_TYP_FORCEPLUSmin) == 0)	)
						pCtxEq->usTypeEqt = FORCEP ;

					else if((strcmp(pszTypeEqt,WIT_ADR_REF_TYPE_FORCEX) == 0)||
							(strcmp(pszTypeEqt,WIT_ADR_REF_TYPE_FORCEXmin) == 0)	)
						pCtxEq->usTypeEqt = FORCEX ;
				}
				
				else
				{
					pCtxEq->usTypeEqt = UNKNOWN ;

				}

				
				switch(pCtxEq->usRid)
				{
					case DEVIO_RID_DISCOVERY:
						// on envoie au serveur
						pReqEquipmentDiscovery = (PDEVIO_SRV_EQUIPMENT_DISCOVERY ) pCtxEq->pRequest;

						memset( &sDevIOEquipment, 0, sizeof(sDevIOEquipment) );

						memcpy( sDevIOEquipment.aucAddress, pReqEquipmentDiscovery->aucEquipmentAddress, DEVIO_LEN_ADDRESS_EQUIPMENT + 1 );
						memcpy( sDevIOEquipment.aucParameters, pReqEquipmentDiscovery->aucEquipmentParameters, DEVIO_LEN_PARAMETERS + 1 );

						psDevIODBStruct.psEquipment = &sDevIOEquipment;

						memset(&sOthersParameters,0,sizeof(DEVIO_DISCOVERY_OTHERS_PARAMETERS));
						sOthersParameters.usID = DEVIO_ID_PARAMETER_SOFTWARE_VERSION;
						sOthersParameters.pszValue = pCtxEq->achVersion;
								
								
						usErreur = DevIOStartDiscovery(pReqEquipmentDiscovery, // adresse de la requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
														
														  DEVIO_EQUIPMENT,		//	
														  psDevIODBStruct, // 
														  0,			// autres paramètres découverts Version
														  &sOthersParameters, // tableaux des paramètres découverts
														  &pCtxEq->HandleEquipementDiscovery,
														  DEVIO_NO_FLAG);		
						if(usErreur)
						{
							AckRequestWithState(pCtxEq->pRequest,pCtxEq->usRid,usErreur);

							DevIOReqSendL(sDevioIEWit.aucServerName,pCtxEq->usRid,pCtxEq->pRequest,
															pCtxEq->ulLength,pCtxEq->usPriority);
							DevIOScreenReq(DEVIO_RESPONSE, pCtxEq->usRid,pCtxEq->pRequest);
							// on libère le service puisqu'il est acquitté
							DevIOMemFree(pCtxEq->pRequest);

							// on positionne l'événement
							iEvt = EVT_DIS_NOT_OK; // + libération ??

						}
						else
						{
						
							// on positionne l'événement pour cascader
							iEvt = EVT_DIS_RESS;
						}
						break;

					case DEVIO_RID_FILE:

						if(usErreur)
						{
							AckRequestWithState(pCtxEq->pRequest,pCtxEq->usRid,usErreur);

							DevIOReqSendL(sDevioIEWit.aucServerName,pCtxEq->usRid,pCtxEq->pRequest,
															pCtxEq->ulLength,pCtxEq->usPriority);
							DevIOScreenReq(DEVIO_RESPONSE, pCtxEq->usRid,pCtxEq->pRequest);
							// on libère le service puisqu'il est acquitté
							DevIOMemFree(pCtxEq->pRequest);
							// on positionne l'événement
							iEvt = EVT_FILE_NOT_OK;

						}
						else
						{
						
							// on positionne l'événement pour cascader
							iEvt = EVT_FILE_PE;
						}
						break;

				}
				break;


			default:
				usErreur = DEVIO_NOT_SUPPORTED;
				AckRequestWithState(pCtxEq->pRequest,pCtxEq->usRid,usErreur);

				DevIOReqSendL(sDevioIEWit.aucServerName,pCtxEq->usRid,pCtxEq->pRequest,
												pCtxEq->ulLength,pCtxEq->usPriority);
				DevIOScreenReq(DEVIO_RESPONSE, pCtxEq->usRid,pCtxEq->pRequest);
				// on libère le service puisqu'il est acquitté
				DevIOMemFree(pCtxEq->pRequest);

				// on positionne l'événement
				iEvt = EVT_DIS_NOT_OK;

				break;
			}
			
			// on libère la requete de lecture
			DevIOMemFree((PCHAR)psSrvRead);
//!!!!!!!!!!!!!!!!!!
			pCtxEq->pRequestForDiscoveryOrFile = NULL;


		}
		else
		{
			AckRequestWithState(pCtxEq->pRequest,pCtxEq->usRid,usErreur);

			DevIOReqSendL(sDevioIEWit.aucServerName,pCtxEq->usRid,pCtxEq->pRequest,
											pCtxEq->ulLength,pCtxEq->usPriority);
			DevIOScreenReq(DEVIO_RESPONSE, pCtxEq->usRid,pCtxEq->pRequest);
			// on libère le service puisqu'il est acquitté
			DevIOMemFree(pCtxEq->pRequest);
			// on positionne l'événement
			iEvt = EVT_DIS_NOT_OK; 
		}
	}


	return(iEvt);
}

INT ActEmetDiscoveryRess(PVOID pvData)
{
INT iEvt = DEVIO_STATEMACHINE_OK;
PDEVIO_EQUIP_WIT pCtxEq;
USHORT usErreur, usCmp; 
PDEVIO_SRV_EQUIPMENT_DISCOVERY		pReqEquipmentDiscovery;
CHAR	achAdresse[DEVIO_LEN_ADDRESS+1];
USHORT usNbElt, usNbEltRestant ;
ULONG ulTailleInitData;
PUCHAR pucDataBuffer;
ULONG	ulLenRequest; 

PDEVIO_SRV_READ		psSrvRead;
 

	pCtxEq = (PDEVIO_EQUIP_WIT)	pvData;

	pReqEquipmentDiscovery = (PDEVIO_SRV_EQUIPMENT_DISCOVERY) pCtxEq->pRequest;
	
	DevIOScreenMsg(DEVIO_SCR_GREEN,"\nActEmetDiscoveryRess(%s) ",pCtxEq->achNameStateMachine);

		
	// AFAIRE
	// ?? tester si on repart à zero dans l'autodécouverte des ressources
	// pCtxEq->usNumRessForDiscovery = pCtxEq->usNumRessStart;
	// ou si continue
	// idem pour trace
	// pCtxEq->usNumTraceForDiscovery = pCtxEq->usNumTraceStart;

	if((pCtxEq->usNumRessForDiscovery-1)<pCtxEq->usNumRessEnd)
	{
		usNbEltRestant = pCtxEq->usNumRessEnd - pCtxEq->usNumRessForDiscovery + 1;
		usNbElt = (usNbEltRestant < pCtxEq->usNbRessInReq) ? usNbEltRestant :pCtxEq->usNbRessInReq ;
		// allocation complete de la requete
		// DEVIO_SRV_READ + n elt (donc n-1 car premier compris dans la structure DEVIO_SRV_READ)
		// + la taille max des elts de type ARRAY cad :
		// 256 caracteres pour libelle
		// pour la taille des elts de type ARRAY il faut donc 256 caracteres
		ulLenRequest = sizeof(DEVIO_SRV_READ) +  ((usNbElt - 1) * sizeof(DEVIO_SRV_OBJECT)) + LEN_LIBELLE*usNbElt;

		psSrvRead = (PDEVIO_SRV_READ)DevIOMemAlloc(ulLenRequest) ;

		if(psSrvRead)
		{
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
			psSrvRead->usBlocTypeIO = DEVIO_INPUT ;

			// Nombre d'infos du bloc..
			psSrvRead->usNumberOfData = usNbElt;  

			// Infos de l'équipement
			// on recopie l'adresse issue de la demande
			strcpy(psSrvRead->aucEquipmentAddress,
					pReqEquipmentDiscovery->aucEquipmentAddress);

			// on recopie le call adresse issu de la demande
			strcpy(psSrvRead->aucEquipmentCallAddress,
					pReqEquipmentDiscovery->aucEquipmentCallAddress);

			// on recopie les parametres issus de la demande
			strcpy(psSrvRead->aucEquipmentParameters,
					pReqEquipmentDiscovery->aucEquipmentParameters);

			// Bloc associé aux informations de la requete RESS
			strcpy(psSrvRead->aucBlocAddress, WIT_ADR_RESSN);

			ulTailleInitData = sizeof(DEVIO_SRV_READ) +  ((usNbElt - 1) * sizeof(DEVIO_SRV_OBJECT));
			
			pucDataBuffer = (PCHAR)((PUCHAR)(psSrvRead) + ulTailleInitData) ;

			for(usCmp = 0 ; usCmp < usNbElt ; usCmp++)
			{
				// le type 
				psSrvRead->sObject[usCmp].usType = DEVIO_DATA_ARRAY;
				// le type IO
				psSrvRead->sObject[usCmp].usTypeIO =  DEVIO_INPUT;

				// init du pointeur de donnnee type tableau
				psSrvRead->sObject[usCmp].sValue.sBuffer.pvData  = pucDataBuffer;

				// la taille max
				psSrvRead->sObject[usCmp].sValue.sBuffer.usLengthMax = LEN_LIBELLE;

				// on modifie les adresses
				//memset(psSrvRead->sObject[usCmp].sValue,0,sizeof(_DEVIO_VALUE));
				// Libellé
				memset(achAdresse,0,DEVIO_LEN_ADDRESS);
				sprintf(achAdresse,"%s%c%d", WIT_ADR_LIB_RESS, CAR_SLASH, pCtxEq->usNumRessForDiscovery);
				strcat(psSrvRead->sObject[usCmp].aucAddress, achAdresse);
				
				// on incremente le pointeur de donnee type tableau
				pucDataBuffer += psSrvRead->sObject[usCmp].sValue.sBuffer.usLengthMax ;

				// on incremente le N° ressource
				pCtxEq->usNumRessForDiscovery++;
				
			}

			pCtxEq->pRequestForDiscoveryOrFile = psSrvRead;

			usErreur = DevioWITEncodeRequest(pCtxEq->pRequestForDiscoveryOrFile,
											DEVIO_RID_READ,
											pCtxEq->abyLPDUSend,
											&(pCtxEq->usLenLPDUSend),
											pCtxEq);
			if(!usErreur)
			{
				//ON place dans la file D'ENVOI

				pCtxEq->usCurrentRetry = 0;

				switch(pCtxEq->usRid)
				{
					case DEVIO_RID_DISCOVERY:
						usErreur = DevioWitChannelSend(pReqEquipmentDiscovery->sHeader.aucChannelInterface,
									pReqEquipmentDiscovery->sHeader.aucChannelAddress,
									pReqEquipmentDiscovery->aucEquipmentCallAddress,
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
							   "\n DISCOVERY : ERROR [%s] fct DevioWitChannelSend return(%d,%s)",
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
					iEvt = EVT_DIS_NOT_OK;
					// on désalloue
					DevIOMemFree((PCHAR)psSrvRead);

				}
			}
			else
			{
				if(sDevioIEWit.bScreen)
					DevIOScreenMsg(DEVIO_SCR_RED,
							   "\n DISCOVERY : ERROR [%s] fct DevioWITEncodeRequest return(%d,%s)",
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
				iEvt = EVT_DIS_NOT_OK;
				
				// on désalloue
				DevIOMemFree((PCHAR)psSrvRead);
			}
		}


	}
	else
	{
		// on a terminé avec la requete RESS pour les ressources 
		DevIOScreenMsg(DEVIO_SCR_BLACK,
			   "\n DISCOVERY : RESS End for ActEmetDiscoveryRess");
		// on remet le N° de ressource à sa valeur de départ
		pCtxEq->usNumRessForDiscovery = pCtxEq->usNumRessStart;
		// on y va pour la requete ETAT pour les ressources
		iEvt = EVT_DIS_ETAT;

	}

	

	
	return(iEvt);
}

INT	ActRepDiscoveryRess(PVOID pvData)
{
INT iEvt = DEVIO_STATEMACHINE_OK;
PDEVIO_EQUIP_WIT pCtxEq;
USHORT usErreur, usTypeRequest, usCmp;
PDEVIO_SRV_READ		psSrvRead;
PDEVIO_SRV_EQUIPMENT_DISCOVERY		pReqEquipmentDiscovery; 
CHAR	pszCodeRequest[DEVIO_LEN_ADDRESS+1];
UCHAR	aucNumRessource[DEVIO_LEN_ADDRESS+1]; // Numero ressource
INT		iNumRessource;
USHORT  usLng, y, i;
USHORT	usIndiceTab;

	pCtxEq = (PDEVIO_EQUIP_WIT)	pvData;

	if(sDevioIEWit.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nActRepDiscoveryRess(%s) ",pCtxEq->achNameStateMachine);
	
	// On traite la réponse

	usErreur = DevioWITDecodeRequest(	pCtxEq->pRequestForDiscoveryOrFile,
										DEVIO_RID_READ,
										pCtxEq->pszLPDUReceive,
										pCtxEq->usLenLPDUReceive,
										pCtxEq);
	if(usErreur)
	{
		if(sDevioIEWit.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,
						   "\nERROR [%s] fct DevioWITDecodeRequest for RepDiscoveryRess returns(%d,%s)",
							pCtxEq->achNameStateMachine,
							usErreur,
							DevIOStatus2Text(usErreur));
		// réponse de type Statut : aucune ressource paramétrée dans la plage
		
		// on positionne l'événement
		iEvt = EVT_DIS_RESS ;


	}
	else
	{
		// on analyse
		psSrvRead = (PDEVIO_SRV_READ)pCtxEq->pRequestForDiscoveryOrFile ;

		// on détermine le type d'échanges : type lecture RESS, ETAT...
		usErreur = WITGetTypeRequest(pCtxEq->pRequestForDiscoveryOrFile, DEVIO_RID_READ, &usTypeRequest, pszCodeRequest);

		// si pas d'erreur
		if(usErreur == DEVIO_OK)
		{
			switch(usTypeRequest)
			{

			case WIT_REQ_R_RESSN:
				// réponse à RESS pour n ressources 
				DevIOScreenMsg(DEVIO_SCR_BLACK,"\n DISCOVERY : WIT Response Request RESS for n ressources <%s> <%s>",
										psSrvRead->aucEquipmentAddress,
										psSrvRead->aucEquipmentCallAddress) ;

				pReqEquipmentDiscovery = (PDEVIO_SRV_EQUIPMENT_DISCOVERY ) pCtxEq->pRequest;

				
				//en fct du décodage de réponse RESS
				if (pCtxEq->psDiscoveryRessRequest) 
				{

					usIndiceTab = pCtxEq->usNumRessForDiscovery - psSrvRead->usNumberOfData; // pCtxEq->usNumRessForDiscovery - pCtxEq->usNbRessInReq ;
					// sauvegarde du libellé même vide
					for(usCmp = 0 ; usCmp < psSrvRead->usNumberOfData ; usCmp++) //pCtxEq->usNbRessInReq
					{
						// on retrouve le n° de ressource dans l'adresse

						usLng = (USHORT)strlen(psSrvRead->sObject[usCmp].aucAddress);
						y = 0;
						memset(aucNumRessource, 0, DEVIO_LEN_ADDRESS);
						for(i=0;i<usLng;i++)
						{
							if((psSrvRead->sObject[usCmp].aucAddress[i] >= '0')
								&& (psSrvRead->sObject[usCmp].aucAddress[i] <= '9'))
							{
								aucNumRessource[y] = psSrvRead->sObject[usCmp].aucAddress[i];
								y++;
							}
						}

						// Libellé
						iNumRessource = atoi(aucNumRessource);
						strcpy(pCtxEq->psDiscoveryRessRequest->sDiscoveryRecordRess[usIndiceTab].aucDescription,psSrvRead->sObject[usCmp].sValue.sBuffer.pvData ); 
						pCtxEq->psDiscoveryRessRequest->sDiscoveryRecordRess[usIndiceTab].usNumRess = iNumRessource ;

						usIndiceTab ++;

					}
				}
				// on positionne l'événement
				iEvt = EVT_DIS_RESS ;

				break;


			default:
				usErreur = DEVIO_NOT_SUPPORTED;
				AckRequestWithState(pCtxEq->pRequest,pCtxEq->usRid,usErreur);

				DevIOReqSendL(sDevioIEWit.aucServerName,pCtxEq->usRid,pCtxEq->pRequest,
												pCtxEq->ulLength,pCtxEq->usPriority);
				DevIOScreenReq(DEVIO_RESPONSE, pCtxEq->usRid,pCtxEq->pRequest);
				// on libère le service puisqu'il est acquitté
				DevIOMemFree(pCtxEq->pRequest);
				// on positionne l'événement
				iEvt = EVT_DIS_NOT_OK;

				break;
			}
			
			// on désalloue la requete de lecture
			DevIOMemFree((PCHAR)psSrvRead);
//!!!!!!!!!!!!!!
			pCtxEq->pRequestForDiscoveryOrFile = NULL;


		}
		else
		{
			AckRequestWithState(pCtxEq->pRequest,pCtxEq->usRid,usErreur);

			DevIOReqSendL(sDevioIEWit.aucServerName,pCtxEq->usRid,pCtxEq->pRequest,
											pCtxEq->ulLength,pCtxEq->usPriority);
			DevIOScreenReq(DEVIO_RESPONSE, pCtxEq->usRid,pCtxEq->pRequest);
			// on libère le service puisqu'il est acquitté
			DevIOMemFree(pCtxEq->pRequest);
			// on positionne l'événement
			iEvt = EVT_DIS_NOT_OK;
		}
	}


	return(iEvt);
}


INT ActEmetDiscoveryEtat(PVOID pvData)
{
INT iEvt = DEVIO_STATEMACHINE_OK;
PDEVIO_EQUIP_WIT pCtxEq;
USHORT usErreur, usCmp, usNbElt, usNbEltRestant; 
PDEVIO_SRV_EQUIPMENT_DISCOVERY		pReqEquipmentDiscovery;
CHAR	achAdresse[DEVIO_LEN_ADDRESS+1];

ULONG	ulLenRequest;
PDEVIO_SRV_READ		psSrvRead;
 

	pCtxEq = (PDEVIO_EQUIP_WIT)	pvData;

	pReqEquipmentDiscovery = (PDEVIO_SRV_EQUIPMENT_DISCOVERY) pCtxEq->pRequest;
	
	DevIOScreenMsg(DEVIO_SCR_GREEN,"\nActEmetDiscoveryEtat(%s) ",pCtxEq->achNameStateMachine);

		
	// AFAIRE
	// ?? tester si on repart à zero dans l'autodécouverte des ressources
	// pCtxEq->usNumRessForDiscovery = pCtxEq->usNumRessStart;
	// ou si continue
	// idem pour trace
	// pCtxEq->usNumTraceForDiscovery = pCtxEq->usNumTraceStart;



	if((pCtxEq->usNumRessForDiscovery-1)<pCtxEq->usNumRessEnd)
	{

		usNbEltRestant = pCtxEq->usNumRessEnd - pCtxEq->usNumRessForDiscovery + 1;
		usNbElt = (usNbEltRestant < pCtxEq->usNbRessInReq) ? usNbEltRestant :pCtxEq->usNbRessInReq ;
		// allocation complete de la requete
		// DEVIO_SRV_READ + n elt (donc n-1 car premier compris dans la structure DEVIO_SRV_READ)
		// + la taille max des elts de type ARRAY cad :
		// 0 caracteres 
		ulLenRequest = sizeof(DEVIO_SRV_READ) +  ((usNbElt - 1) * sizeof(DEVIO_SRV_OBJECT)) ;

		psSrvRead = (PDEVIO_SRV_READ)DevIOMemAlloc(ulLenRequest) ;

		if(psSrvRead)
		{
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
			psSrvRead->usBlocTypeIO = DEVIO_INPUT ;

			// Nombre d'infos du bloc..
			psSrvRead->usNumberOfData = usNbElt;  

			// Infos de l'équipement
			// on recopie l'adresse issue de la demande
			strcpy(psSrvRead->aucEquipmentAddress,
					pReqEquipmentDiscovery->aucEquipmentAddress);

			// on recopie le call adresse issu de la demande
			strcpy(psSrvRead->aucEquipmentCallAddress,
					pReqEquipmentDiscovery->aucEquipmentCallAddress);

			// on recopie les parametres issus de la demande
			strcpy(psSrvRead->aucEquipmentParameters,
					pReqEquipmentDiscovery->aucEquipmentParameters);

			// Bloc associé aux informations de la requete ETAT
			strcpy(psSrvRead->aucBlocAddress, WIT_ADR_ETATN);

			
			for(usCmp = 0 ; usCmp < usNbElt ; usCmp++)
			{

				// le type 
				psSrvRead->sObject[usCmp].usType = DEVIO_DATA_CHAR;
				// le type IO
				psSrvRead->sObject[usCmp].usTypeIO =  DEVIO_INPUT;

				// on modifie les adresses
				//memset(psSrvRead->sObject[usCmp].sValue,0,sizeof(_DEVIO_VALUE));
				// Code
				memset(achAdresse,0,DEVIO_LEN_ADDRESS);
				sprintf(achAdresse,"%s%c%d", WIT_ADR_CODE_ETAT, CAR_SLASH, pCtxEq->usNumRessForDiscovery);
				strcat(psSrvRead->sObject[usCmp].aucAddress, achAdresse);
				
				// on incremente le N° ressource
				pCtxEq->usNumRessForDiscovery++;
				
			}

			pCtxEq->pRequestForDiscoveryOrFile = psSrvRead;

			// requete ETAT
			pCtxEq->usIndice ++;


			usErreur = DevioWITEncodeRequest(pCtxEq->pRequestForDiscoveryOrFile,
											DEVIO_RID_READ,
											pCtxEq->abyLPDUSend,
											&(pCtxEq->usLenLPDUSend),
											pCtxEq);
			if(!usErreur)
			{
				//ON place dans la file D'ENVOI

				pCtxEq->usCurrentRetry = 0;

				switch(pCtxEq->usRid)
				{
					case DEVIO_RID_DISCOVERY:
						usErreur = DevioWitChannelSend(pReqEquipmentDiscovery->sHeader.aucChannelInterface,
									pReqEquipmentDiscovery->sHeader.aucChannelAddress,
									pReqEquipmentDiscovery->aucEquipmentCallAddress,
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
							   "\n DISCOVERY : ERROR [%s] fct DevioWitChannelSend return(%d,%s)",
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
					iEvt = EVT_DIS_NOT_OK;
					// on désalloue
					DevIOMemFree((PCHAR)psSrvRead);

				}
			}
			else
			{
				if(sDevioIEWit.bScreen)
					DevIOScreenMsg(DEVIO_SCR_RED,
							   "\n DISCOVERY : ERROR [%s] fct DevioWITEncodeRequest return(%d,%s)",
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
				iEvt = EVT_DIS_NOT_OK;
				
				// on désalloue
				DevIOMemFree((PCHAR)psSrvRead);
			}
		}


	}
	else
	{
		// on a terminé avec la requete ETAT pour les ressources 
		DevIOScreenMsg(DEVIO_SCR_BLACK,
			   "\n DISCOVERY : ETAT End for ActEmetDiscoveryEtat");

		// on y va pour les traces
		iEvt = EVT_DIS_TRACE;

	}

	

	
	return(iEvt);
}
	
USHORT WITSendServerDatation(DEVIO_DISCOVERY_OBJECT_HANDLE HandleEqtDiscovery)
{
USHORT			usErreur = DEVIO_OK ;
	
_DEVIO_PSTRUCT						psDevIODBStruct;
_DEVIO_DAY_TIME_DATA				sDayTime;
DEVIO_DISCOVERY_OBJECT_HANDLE		HandleDayTimeDiscovery;


	// Début de découverte de la Datation
	memset(&sDayTime,0,sizeof(sDayTime));

	strcpy(sDayTime.sHeader.aucName, "Time");

	sDayTime.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
		
	psDevIODBStruct.psDayTime = &sDayTime;

	usErreur = DevIOStartDiscovery(HandleEqtDiscovery, // adresse de la requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
									
									  DEVIO_DATA_DAY_TIME,		//	
									  psDevIODBStruct, // 
									  0,			// autres paramètres découverts Version
									  NULL, // tableaux des paramètres découverts
									  &HandleDayTimeDiscovery,
									  DEVIO_NO_FLAG);									


	if(!usErreur)
	{
		usErreur = DevIOStopDiscovery(HandleDayTimeDiscovery,DEVIO_OK,0);
	}


	return(usErreur);
}


USHORT WITSendServerPlanning(DEVIO_DISCOVERY_OBJECT_HANDLE HandleEqtDiscovery)
{
USHORT			usErreur = DEVIO_OK ;
	
_DEVIO_PSTRUCT						psDevIODBStruct;
_DEVIO_FILE_DATA				sDevIOFile;
DEVIO_DISCOVERY_OBJECT_HANDLE		HandleFileDiscovery;


	// Début de découverte du fichier planning
	memset(&sDevIOFile,0,sizeof(sDevIOFile));

	strcpy(sDevIOFile.sHeader.aucName, "Planning");

	strcpy(sDevIOFile.sHeaderIO.aucAddress, WIT_ADR_FILE );
	sDevIOFile.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
		
	psDevIODBStruct.psFile = &sDevIOFile;

	usErreur = DevIOStartDiscovery(HandleEqtDiscovery, // adresse de la requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
									
									  DEVIO_DATA_FILE,		//	
									  psDevIODBStruct, // 
									  0,			// autres paramètres découverts Version
									  NULL, // tableaux des paramètres découverts
									  &HandleFileDiscovery,
									  DEVIO_NO_FLAG);
									  									


	if(!usErreur)
	{
		usErreur = DevIOStopDiscovery(HandleFileDiscovery,DEVIO_OK,0);
	}

	return(usErreur);
}



USHORT WITSendServerHistoT(DEVIO_DISCOVERY_OBJECT_HANDLE HandleEqtDiscovery,
						  PDISCOVERY_RECORD_TRACE psDiscoveryHistoTrace,
						  USHORT usTypeEq, 
						  BOOL bItemOPCForRealTime,
						  BOOL bNumRessinName,
						  INT iNumberTrace,
						  PDEVIO_EQUIP_WIT pCtxEqt)
{
USHORT			usErreur = DEVIO_OK ;
	
_DEVIO_PSTRUCT						psDevIODBStruct;
_DEVIO_HISTORICAL_DATA				sDevIOHistorical;
_DEVIO_HISTORICAL_LINK				sDevIOHistoricalLink;
	
DEVIO_DISCOVERY_OBJECT_HANDLE		HandleHistoDiscovery;
DEVIO_DISCOVERY_OBJECT_HANDLE		HandleHistoLinkDiscovery ;
UCHAR	aucNameTmp[DEVIO_LEN_OBJECT_NAME+1];
CHAR	achAdresseTmp[DEVIO_LEN_ADDRESS+1];
UCHAR	aucNameTrace[6];
UCHAR	aucNameRazTrace[10];
UCHAR	aucNameValeurTrace[13];
BOOL	bEasy = FALSE;
USHORT usCmp;
ULONG ulInfoFlag;
DEVIO_DISCOVERY_OTHERS_PARAMETERS	sOthersParameters;
USHORT usNumberOfOthersParameters;

	memset(aucNameTrace,0,5);
	memset(aucNameRazTrace,0,9);
	memset(aucNameValeurTrace,0,12);
	// test sur le type d'équipement
	switch(usTypeEq)
	{
		case FORCE:
		case FORCEP: 
		case FORCEX:
		case FORCEI:
			// c'est un force 
			sprintf(aucNameTrace,"%s", WIT_ADR_TRACE);
			sprintf(aucNameRazTrace,"%s", WIT_ADR_TRACE_RAZ_DATE);
			sprintf(aucNameValeurTrace,"%s", WIT_ADR_TRACE_VALEUR);

			break;
	
		case CLIPN: 
		case CLIP:
			// c'est un CLIP 
			sprintf(aucNameTrace,"%s", WIT_ADR_T);
			sprintf(aucNameRazTrace,"%s", WIT_ADR_T_RAZ_DATE);
			sprintf(aucNameValeurTrace,"%s", WIT_ADR_T_VALEUR);

			break;

		case EASY: 
			// c'est un EASY 
			sprintf(aucNameTrace,"%s", WIT_ADR_T);
			sprintf(aucNameRazTrace,"%s", WIT_ADR_T_RAZ_DATE);
			sprintf(aucNameValeurTrace,"%s", WIT_ADR_T_VALEUR);
			bEasy = TRUE;

			break;
	}

	memset(&sDevIOHistorical,0,sizeof(sDevIOHistorical));

	memset(aucNameTmp,0,DEVIO_LEN_OBJECT_NAME);
	sprintf(aucNameTmp,"HISTO_%s%d", aucNameTrace,iNumberTrace);
	strcpy(sDevIOHistorical.sHeader.aucName, aucNameTmp);

	memset(achAdresseTmp,0,DEVIO_LEN_ADDRESS);
	sprintf(achAdresseTmp,"%s%c%d", aucNameTrace,CAR_SLASH,iNumberTrace);
	strcpy(sDevIOHistorical.sHeaderIO.aucAddress, achAdresseTmp );
	sDevIOHistorical.sHeaderIO.usIOType = DEVIO_INPUT;
		
	psDevIODBStruct.psHistorical = &sDevIOHistorical;

	usErreur = DevIOStartDiscovery(HandleEqtDiscovery, // adresse de la requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
									
									  DEVIO_DATA_HISTORICAL,		//	
									  psDevIODBStruct, // 
									  0,			// autres paramètres découverts Version
									  NULL, // tableaux des paramètres découverts
									  &HandleHistoDiscovery,
									  DEVIO_NO_FLAG);				


	if(!usErreur)
	{

		// les données pour piloter l'histo T bloc
		
		//RAZ_T
		memset(&sDevIOHistoricalLink,0,sizeof(sDevIOHistoricalLink));				

		memset(aucNameTmp,0,DEVIO_LEN_OBJECT_NAME);
		sprintf(aucNameTmp,"%s%d", aucNameRazTrace,iNumberTrace);
		
		strcpy(sDevIOHistoricalLink.aucBlocAddress, sDevIOHistorical.sHeaderIO.aucAddress );
		strcpy(sDevIOHistoricalLink.aucDataAddress, aucNameTmp);
		strcpy(sDevIOHistoricalLink.aucLinkAddress, aucNameTmp);

		psDevIODBStruct.psHistoricalLink = &sDevIOHistoricalLink;
	

		usErreur = DevIOStartDiscovery(HandleHistoDiscovery,										  
					
					  DEVIO_LINK_HISTORICAL,		//	
					  psDevIODBStruct, // 
					  0,			
					  NULL,
					  &HandleHistoLinkDiscovery,
					  DEVIO_NO_FLAG);
						
		if(!usErreur)
		{
			// AFAIRE test des erreurs
			usErreur = DevIOStopDiscovery(HandleHistoLinkDiscovery,DEVIO_OK,0);
		}
		//INCOMPLET_T si EASY
		if (bEasy)
		{
			memset(&sDevIOHistoricalLink,0,sizeof(sDevIOHistoricalLink));				
	
			memset(aucNameTmp,0,DEVIO_LEN_OBJECT_NAME);
			sprintf(aucNameTmp,"%s%d", WIT_ADR_HISTOT_DOWNLOAD,iNumberTrace);
			strcpy(sDevIOHistoricalLink.aucLinkAddress, aucNameTmp);

			strcpy(sDevIOHistoricalLink.aucBlocAddress, sDevIOHistorical.sHeaderIO.aucAddress );
			strcpy(sDevIOHistoricalLink.aucDataAddress, aucNameTmp);

			psDevIODBStruct.psHistoricalLink = &sDevIOHistoricalLink;
		

			usErreur = DevIOStartDiscovery(HandleHistoDiscovery,										  
						
						  DEVIO_LINK_HISTORICAL,		//	
						  psDevIODBStruct, // 
						  0,			
						  NULL,
						  &HandleHistoLinkDiscovery,
						  DEVIO_NO_FLAG);
							
			if(!usErreur)
			{
				// AFAIRE test des erreurs
				usErreur = DevIOStopDiscovery(HandleHistoLinkDiscovery,DEVIO_OK,0);
			}
		}

		// les données du bloc pour la trace découverte
		memset(&sDevIOHistoricalLink,0,sizeof(sDevIOHistoricalLink));				
	
		strcpy(sDevIOHistoricalLink.aucBlocAddress, sDevIOHistorical.sHeaderIO.aucAddress );

		if(!bNumRessinName)
			sprintf(sDevIOHistoricalLink.aucDataAddress,"%s%d", aucNameValeurTrace,iNumberTrace);
		else
			sprintf(sDevIOHistoricalLink.aucDataAddress,"%s%dR%d", aucNameValeurTrace,iNumberTrace,psDiscoveryHistoTrace->iNumRess);

		psDevIODBStruct.psHistoricalLink = &sDevIOHistoricalLink;

		memset(aucNameTmp,0,DEVIO_LEN_OBJECT_NAME);
		usNumberOfOthersParameters = 0;
		
		switch(psDiscoveryHistoTrace->usType)
		{

		case DEVIO_DATA_BOOL:
			

			if(!bNumRessinName) // duplication
			{
				sprintf(sDevIOHistoricalLink.aucLinkAddress,"%s%d", aucNameValeurTrace,iNumberTrace);
				ulInfoFlag = DEVIO_FLAG_HISTORICAL;
				memset(&sOthersParameters,0,sizeof(DEVIO_DISCOVERY_OTHERS_PARAMETERS));
				sOthersParameters.usID = DEVIO_ID_PARAMETER_DESCRIPTION;
				usNumberOfOthersParameters++;
				sOthersParameters.pszValue = psDiscoveryHistoTrace->aucDescription;
			}
			else
			{

				// le nom de la variable se nomme Br<n° de ressource>
				if(bItemOPCForRealTime)
				{
					sprintf(sDevIOHistoricalLink.aucLinkAddress,"%s%dR%d", aucNameValeurTrace,iNumberTrace,psDiscoveryHistoTrace->iNumRess);
					ulInfoFlag = DEVIO_FLAG_HISTORICAL; 
				}
				else
				{
					sprintf(sDevIOHistoricalLink.aucLinkAddress,"%s%c%d", WIT_ADR_CODE_ETAT, CAR_SLASH, psDiscoveryHistoTrace->iNumRess);
					ulInfoFlag = DEVIO_NO_FLAG;
				}
				memset(&sOthersParameters,0,sizeof(DEVIO_DISCOVERY_OTHERS_PARAMETERS));
				sOthersParameters.usID = DEVIO_ID_PARAMETER_DESCRIPTION;	
				// les données du bloc pour les ressources découvertes
				for(usCmp = 0 ; usCmp < MAX_RESSOURCE ; usCmp++)
				{
					if(pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usCmp].usNumRess == psDiscoveryHistoTrace->iNumRess)
					{
						if(strlen(pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usCmp].aucDescription))
						{
							sOthersParameters.pszValue = pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usCmp].aucDescription; 
							usNumberOfOthersParameters++;
						}
						break;
					}
				}
			}

			usErreur = DevIOStartDiscovery(HandleHistoDiscovery,										  
						
						  DEVIO_LINK_HISTORICAL,		//	
						  psDevIODBStruct, // 
						  usNumberOfOthersParameters,			
						  &sOthersParameters,
						  &HandleHistoLinkDiscovery,ulInfoFlag
						  );
							
			if(!usErreur)
			{
				// AFAIRE test des erreurs
				usErreur = DevIOStopDiscovery(HandleHistoLinkDiscovery,DEVIO_OK,0);
			}

			break;

		case DEVIO_DATA_FLOAT:


			if(!bNumRessinName) // duplication
			{
				sprintf(sDevIOHistoricalLink.aucLinkAddress,"%s%d", aucNameValeurTrace,iNumberTrace);
				ulInfoFlag = DEVIO_FLAG_HISTORICAL;
				memset(&sOthersParameters,0,sizeof(DEVIO_DISCOVERY_OTHERS_PARAMETERS));
				sOthersParameters.usID = DEVIO_ID_PARAMETER_DESCRIPTION;
				sOthersParameters.pszValue = psDiscoveryHistoTrace->aucDescription;

			}
			else
			{

				// le nom de la variable se nomme Br<n° de ressource>
				if(bItemOPCForRealTime)
				{
					sprintf(sDevIOHistoricalLink.aucLinkAddress,"%s%dR%d", aucNameValeurTrace,iNumberTrace,psDiscoveryHistoTrace->iNumRess);
					ulInfoFlag = DEVIO_FLAG_HISTORICAL; 
				}
				else
				{
					sprintf(sDevIOHistoricalLink.aucLinkAddress,"%s%c%d", WIT_ADR_RESSOURCE_ETAT, CAR_SLASH, psDiscoveryHistoTrace->iNumRess);
					ulInfoFlag = DEVIO_NO_FLAG;
				}
				memset(&sOthersParameters,0,sizeof(DEVIO_DISCOVERY_OTHERS_PARAMETERS));
				sOthersParameters.usID = DEVIO_ID_PARAMETER_DESCRIPTION;	
				// les données du bloc pour les ressources découvertes
				for(usCmp = 0 ; usCmp < MAX_RESSOURCE ; usCmp++)
				{
					if(pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usCmp].usNumRess == psDiscoveryHistoTrace->iNumRess)
					{
						if(strlen(pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usCmp].aucDescription))
						{
							sOthersParameters.pszValue= pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usCmp].aucDescription; 
							usNumberOfOthersParameters++;
						}
						break;
					}
				}
			}

			usErreur = DevIOStartDiscovery(HandleHistoDiscovery,										  
						
						  DEVIO_LINK_HISTORICAL,		//	
						  psDevIODBStruct, // 
						  usNumberOfOthersParameters,			
						  &sOthersParameters,
						  &HandleHistoLinkDiscovery,ulInfoFlag
						  );
							
			if(!usErreur)
			{
				// AFAIRE test des erreurs
				usErreur = DevIOStopDiscovery(HandleHistoLinkDiscovery,DEVIO_OK,0);
			}
			//JR on fait le lien de l'alarme min et max
			// on a pas cette information dans les histo TRACE ou dans les HISTO T 
			// le nom de la variable doit se nommer Fr<n° de ressource>, éventuellement Wr<n° de ressource>, éventuellement Lr<n° de ressource>  
			/*sprintf(sDevIOHistoricalLink.aucBlocAddress,WIT_ADR_ETATN);
			sprintf(sDevIOHistoricalLink.aucDataAddress,"%s//%d",WIT_ADR_RESSOURCE_AL_SEUIL_BAS,psDiscoveryHistoTrace->iNumRess);
			sprintf(sDevIOHistoricalLink.aucName,"%s_%d", WIT_ADR_RESSOURCE_AL_SEUIL_BAS,psDiscoveryHistoTrace->iNumRess);
			usErreur = DevIOStartDiscovery(HandleHistoDiscovery,										  
						
						  DEVIO_LINK_HISTORICAL,		//	
						  psDevIODBStruct, // 
						  0,			
						  NULL,
						  &HandleHistoLinkDiscovery
						  );
							
			if(!usErreur)
			{
				// AFAIRE test des erreurs
				usErreur = DevIOStopDiscovery(HandleHistoLinkDiscovery,DEVIO_OK,0);
			}
			sprintf(sDevIOHistoricalLink.aucBlocAddress,WIT_ADR_ETATN);
			sprintf(sDevIOHistoricalLink.aucDataAddress,"%s//%d",WIT_ADR_RESSOURCE_AL_SEUIL_BAS,psDiscoveryHistoTrace->iNumRess);
			sprintf(sDevIOHistoricalLink.aucName,"%s_%d", WIT_ADR_RESSOURCE_AL_SEUIL_HAUT,psDiscoveryHistoTrace->iNumRess);
			usErreur = DevIOStartDiscovery(HandleHistoDiscovery,										  
						
						  DEVIO_LINK_HISTORICAL,		//	
						  psDevIODBStruct, // 
						  0,			
						  NULL,
						  &HandleHistoLinkDiscovery
						  );
							
			if(!usErreur)
			{
				// AFAIRE test des erreurs
				usErreur = DevIOStopDiscovery(HandleHistoLinkDiscovery,DEVIO_OK,0);
			}*/


			break;


		default:

			usErreur = DEVIO_NOT_SUPPORTED;
			DevIOScreenMsg(DEVIO_SCR_RED, 
					   "\nERROR DataType for WITSendServerHistoT  (%d,%s)",
						usErreur,
						DevIOStatus2Text(usErreur));

			break;
		

		}
		// on a fini pour les liens
		if(!usErreur)
		{

			usErreur = DevIOStopDiscovery(HandleHistoDiscovery,DEVIO_OK,0);
			
		}

	}
	else
	{
		//
		DevIOScreenMsg(DEVIO_SCR_RED, 
		   "\nERROR DevIOStartDiscovery for WITSendServerHistoT  (%d,%s)",
			usErreur,
			DevIOStatus2Text(usErreur));

	}

	return(usErreur);
}


USHORT WITSendServerHistoJ(PDEVIO_EQUIP_WIT pCtxEqt)
{
USHORT			usErreur = DEVIO_OK ;
	
_DEVIO_PSTRUCT						psDevIODBStruct;
_DEVIO_HISTORICAL_DATA				sDevIOHistorical;
_DEVIO_HISTORICAL_LINK				sDevIOHistoricalLink;
	
BOOL			bJSupported = TRUE;
USHORT	usCmp;

DEVIO_DISCOVERY_OBJECT_HANDLE		HandleHistoDiscovery;
DEVIO_DISCOVERY_OBJECT_HANDLE		HandleHistoLinkDiscovery ;
UCHAR  aucNameTmp[DEVIO_LEN_OBJECT_NAME+1];
UCHAR	aucLnkAdresseTmp[DEVIO_LEN_ADDRESS+1];
CHAR	achAdresseTmp[DEVIO_LEN_ADDRESS+1];
DEVIO_DISCOVERY_OTHERS_PARAMETERS	sOthersParameters;


	memset(&sDevIOHistorical,0,sizeof(sDevIOHistorical));

	// les FORCE ( de 24 à 28 ) ne supportent pas J
	if ( pCtxEqt->ucEquipType >= 0x20 && pCtxEqt->ucEquipType <= 0x28 )
		bJSupported = FALSE;

	// les CLIP NANO ( 29 ) ne supportent pas J en version 40
	if ( pCtxEqt->ucEquipType == 0x29 && pCtxEqt->usVersion <= 40 )
		bJSupported = FALSE;

	// les CLIP ( 2A ) supportent J si version > 30
	if ( pCtxEqt->ucEquipType == 0x2A && pCtxEqt->usVersion <= 30 )
		bJSupported = FALSE;

	memset(aucNameTmp,0,DEVIO_LEN_OBJECT_NAME);
	sprintf(aucNameTmp,"HISTO_%s", bJSupported ? WIT_ADR_J : WIT_ADR_EVEN );
	strcpy(sDevIOHistorical.sHeader.aucName, aucNameTmp);

	// ED le 4/2/2008 : On ajoute un paramètre qui précise que cet historique est nécessaire en appel entrant..
	// SUr lecture à partir de l'IOCTRL OPC des histo "alarme", cet histo sera lu (et non les histo TRACE)
	sprintf(sDevIOHistorical.sHeaderIO.aucParameters,"%s %s", DEVIO_PARAMETER_HISTORICAL_INCOMING_CALL,DEVIO_PARAMETER_ALARMS );


	strcpy(sDevIOHistorical.sHeaderIO.aucAddress, bJSupported ? WIT_ADR_J : WIT_ADR_EVEN );
	sDevIOHistorical.sHeaderIO.usIOType = DEVIO_INPUT;
		
	psDevIODBStruct.psHistorical = &sDevIOHistorical;

	usErreur = DevIOStartDiscovery(pCtxEqt->HandleEquipementDiscovery, // adresse de la requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
									
									  DEVIO_DATA_HISTORICAL,		//	
									  psDevIODBStruct, // 
									  0,			// autres paramètres découverts Version
									  NULL, // tableaux des paramètres découverts
									  &HandleHistoDiscovery,DEVIO_NO_FLAG
									  );									


	if(!usErreur)
	{

		// les données pour piloter l'histo J bloc
		
		//INDEX
		memset(&sDevIOHistoricalLink,0,sizeof(sDevIOHistoricalLink));				
	
		strcpy(sDevIOHistoricalLink.aucBlocAddress, bJSupported ? WIT_ADR_J : WIT_ADR_EVEN );
		strcpy(sDevIOHistoricalLink.aucDataAddress, WIT_ADR_INDEX_J);
		strcpy(sDevIOHistoricalLink.aucLinkAddress, WIT_ADR_INDEX_J);

		psDevIODBStruct.psHistoricalLink = &sDevIOHistoricalLink;
	

		usErreur = DevIOStartDiscovery(HandleHistoDiscovery,										  
					
					  DEVIO_LINK_HISTORICAL,		//	
					  psDevIODBStruct, // 
					  0,			
					  NULL,
					  &HandleHistoLinkDiscovery,DEVIO_NO_FLAG
					  );
						
		if(!usErreur)
		{
			// AFAIRE test des erreurs
			usErreur = DevIOStopDiscovery(HandleHistoLinkDiscovery,DEVIO_OK,0);
		}

		//NBEVTS
		memset(&sDevIOHistoricalLink,0,sizeof(sDevIOHistoricalLink));				
	
		strcpy(sDevIOHistoricalLink.aucBlocAddress, bJSupported ? WIT_ADR_J : WIT_ADR_EVEN );
		strcpy(sDevIOHistoricalLink.aucDataAddress, WIT_ADR_NBEVT_J);
		strcpy(sDevIOHistoricalLink.aucLinkAddress, WIT_ADR_NBEVT_J);

		psDevIODBStruct.psHistoricalLink = &sDevIOHistoricalLink;
	

		usErreur = DevIOStartDiscovery(HandleHistoDiscovery,										  
					
					  DEVIO_LINK_HISTORICAL,		//	
					  psDevIODBStruct, // 
					  0,			
					  NULL,
					  &HandleHistoLinkDiscovery,DEVIO_NO_FLAG
					  );
						
		if(!usErreur)
		{
			// AFAIRE test des erreurs
			usErreur = DevIOStopDiscovery(HandleHistoLinkDiscovery,DEVIO_OK,0);
		}
		//GROUPE_EVT
		memset(&sDevIOHistoricalLink,0,sizeof(sDevIOHistoricalLink));				
	
		strcpy(sDevIOHistoricalLink.aucBlocAddress, bJSupported ? WIT_ADR_J : WIT_ADR_EVEN );
		strcpy(sDevIOHistoricalLink.aucDataAddress, WIT_ADR_GROUPE_J);
		strcpy(sDevIOHistoricalLink.aucLinkAddress, WIT_ADR_GROUPE_J);

		psDevIODBStruct.psHistoricalLink = &sDevIOHistoricalLink;
	

		usErreur = DevIOStartDiscovery(HandleHistoDiscovery,										  
					
					  DEVIO_LINK_HISTORICAL,		//	
					  psDevIODBStruct, // 
					  0,			
					  NULL,
					  &HandleHistoLinkDiscovery,DEVIO_NO_FLAG
					  );
						
		if(!usErreur)
		{
			// AFAIRE test des erreurs
			usErreur = DevIOStopDiscovery(HandleHistoLinkDiscovery,DEVIO_OK,0);
		}
		//RAZ_J
		memset(&sDevIOHistoricalLink,0,sizeof(sDevIOHistoricalLink));				
	
		strcpy(sDevIOHistoricalLink.aucBlocAddress, bJSupported ? WIT_ADR_J : WIT_ADR_EVEN );
		strcpy(sDevIOHistoricalLink.aucDataAddress, WIT_ADR_J_RAZ_DATE);
		strcpy(sDevIOHistoricalLink.aucLinkAddress, WIT_ADR_J_RAZ_DATE);

		psDevIODBStruct.psHistoricalLink = &sDevIOHistoricalLink;
	

		usErreur = DevIOStartDiscovery(HandleHistoDiscovery,										  
					
					  DEVIO_LINK_HISTORICAL,		//	
					  psDevIODBStruct, // 
					  0,			
					  NULL,
					  &HandleHistoLinkDiscovery,DEVIO_NO_FLAG
					  );
						
		if(!usErreur)
		{
			// AFAIRE test des erreurs
			usErreur = DevIOStopDiscovery(HandleHistoLinkDiscovery,DEVIO_OK,0);
		}
		//INCOMPLET_J
		memset(&sDevIOHistoricalLink,0,sizeof(sDevIOHistoricalLink));				
	
		strcpy(sDevIOHistoricalLink.aucBlocAddress, bJSupported ? WIT_ADR_J : WIT_ADR_EVEN );
		strcpy(sDevIOHistoricalLink.aucDataAddress, WIT_ADR_HISTOJ_DOWNLOAD);
		strcpy(sDevIOHistoricalLink.aucLinkAddress, WIT_ADR_HISTOJ_DOWNLOAD);

		psDevIODBStruct.psHistoricalLink = &sDevIOHistoricalLink;
	

		usErreur = DevIOStartDiscovery(HandleHistoDiscovery,										  
					
					  DEVIO_LINK_HISTORICAL,		//	
					  psDevIODBStruct, // 
					  0,			
					  NULL,
					  &HandleHistoLinkDiscovery,DEVIO_NO_FLAG
					  );
						
		if(!usErreur)
		{
			// AFAIRE test des erreurs
			usErreur = DevIOStopDiscovery(HandleHistoLinkDiscovery,DEVIO_OK,0);
		}

		// Ajout CF 17/12/07 : ACQUIT_ALARM
		memset(&sDevIOHistoricalLink,0,sizeof(sDevIOHistoricalLink));				
	
		strcpy(sDevIOHistoricalLink.aucBlocAddress, bJSupported ? WIT_ADR_J : WIT_ADR_EVEN );
		strcpy(sDevIOHistoricalLink.aucDataAddress, WIT_ADR_J_ACQUIT);
		strcpy(sDevIOHistoricalLink.aucLinkAddress, WIT_ADR_J_ACQUIT);

		psDevIODBStruct.psHistoricalLink = &sDevIOHistoricalLink;
	

		usErreur = DevIOStartDiscovery(HandleHistoDiscovery,										  
					
					  DEVIO_LINK_HISTORICAL,		//	
					  psDevIODBStruct, // 
					  0,			
					  NULL,
					  &HandleHistoLinkDiscovery,DEVIO_NO_FLAG
					  );
						
		if(!usErreur)
		{
			// AFAIRE test des erreurs
			usErreur = DevIOStopDiscovery(HandleHistoLinkDiscovery,DEVIO_OK,0);
		}

		
		
		// les données du bloc pour les ressources découvertes
		for(usCmp = 0 ; usCmp < MAX_RESSOURCE ; usCmp++)
		{
			memset(&sDevIOHistoricalLink,0,sizeof(sDevIOHistoricalLink));				
		
			strcpy(sDevIOHistoricalLink.aucBlocAddress, bJSupported ? WIT_ADR_J : WIT_ADR_EVEN );

			psDevIODBStruct.psHistoricalLink = &sDevIOHistoricalLink;

			memset(achAdresseTmp,0,DEVIO_LEN_ADDRESS);
			memset(aucLnkAdresseTmp,0,DEVIO_LEN_ADDRESS);

			switch(pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usCmp].usType)
			{

			case DEVIO_DATA_BOOL:	
				sprintf(achAdresseTmp,"%s%c%d", WIT_ADR_STATUT_J, CAR_SLASH, pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usCmp].usNumRess);
				strcpy(sDevIOHistoricalLink.aucDataAddress, achAdresseTmp);
	
				if( pCtxEqt->bItemOPCRealTime ) // duplication
					sprintf( aucLnkAdresseTmp, "%s%c%d", WIT_ADR_STATUT_J, CAR_SLASH, pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usCmp].usNumRess);
				else
					sprintf( aucLnkAdresseTmp,"%s%c%d", WIT_ADR_CODE_ETAT, CAR_SLASH, pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usCmp].usNumRess);

				strcpy(sDevIOHistoricalLink.aucLinkAddress, aucLnkAdresseTmp);
				memset(&sOthersParameters,0,sizeof(DEVIO_DISCOVERY_OTHERS_PARAMETERS));
				sOthersParameters.usID = DEVIO_ID_PARAMETER_DESCRIPTION;	
				// les données du bloc pour les ressources découvertes
				if(strlen(pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usCmp].aucDescription))
					sOthersParameters.pszValue = pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usCmp].aucDescription; 
					

				usErreur = DevIOStartDiscovery(HandleHistoDiscovery,										  
							
							  DEVIO_LINK_HISTORICAL,		//	
							  psDevIODBStruct, // 
							  1,			
							  &sOthersParameters,
							  &HandleHistoLinkDiscovery,
							  pCtxEqt->bItemOPCRealTime? (DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM) : DEVIO_NO_FLAG);
								
				if(!usErreur)
				{
					// AFAIRE test des erreurs
					usErreur = DevIOStopDiscovery(HandleHistoLinkDiscovery,DEVIO_OK,0);
				}

				break;

			case DEVIO_DATA_FLOAT:
				sprintf(achAdresseTmp,"%s%c%d", WIT_ADR_VALEUR_J, CAR_SLASH, pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usCmp].usNumRess);
				strcpy(sDevIOHistoricalLink.aucDataAddress, achAdresseTmp);

				if( pCtxEqt->bItemOPCRealTime ) // duplication
					sprintf( aucLnkAdresseTmp, "%s%c%d", WIT_ADR_VALEUR_J, CAR_SLASH, pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usCmp].usNumRess);
				else
					sprintf( aucLnkAdresseTmp, "%s%c%d", WIT_ADR_RESSOURCE_ETAT, CAR_SLASH, pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usCmp].usNumRess);

				strcpy( sDevIOHistoricalLink.aucLinkAddress, aucLnkAdresseTmp );
				memset(&sOthersParameters,0,sizeof(DEVIO_DISCOVERY_OTHERS_PARAMETERS));
				sOthersParameters.usID = DEVIO_ID_PARAMETER_DESCRIPTION;	
				// les données du bloc pour les ressources découvertes
				if(strlen(pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usCmp].aucDescription))
					sOthersParameters.pszValue = pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usCmp].aucDescription; 

				usErreur = DevIOStartDiscovery( HandleHistoDiscovery,										  
											    DEVIO_LINK_HISTORICAL,
											    psDevIODBStruct,
											    1,			
											    &sOthersParameters,
											    &HandleHistoLinkDiscovery ,
												pCtxEqt->bItemOPCRealTime? (DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM) : DEVIO_NO_FLAG);
								
				if(!usErreur)
				{
					// AFAIRE test des erreurs
					usErreur = DevIOStopDiscovery(HandleHistoLinkDiscovery,DEVIO_OK,0);
				}

				//+ ajout de l'alarme seuil MIN
				memset( achAdresseTmp, 0, DEVIO_LEN_ADDRESS );
				memset(aucLnkAdresseTmp,0,DEVIO_LEN_ADDRESS);

				sprintf( achAdresseTmp, "%s%c%d", WIT_ADR_RESSOURCE_AL_SEUIL_BAS, CAR_SLASH, pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usCmp].usNumRess );
				strcpy( sDevIOHistoricalLink.aucDataAddress, achAdresseTmp );

				if( pCtxEqt->bItemOPCRealTime ) // duplication
					sprintf( aucLnkAdresseTmp, "%s%c%d", WIT_ADR_RESSOURCE_AL_SEUIL_BAS, CAR_SLASH, pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usCmp].usNumRess );
				else
					sprintf( aucLnkAdresseTmp, "%s%c%d", WIT_ADR_RESSOURCE_AL_SEUIL_BAS, CAR_SLASH, pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usCmp].usNumRess );

				strcpy( sDevIOHistoricalLink.aucLinkAddress, aucLnkAdresseTmp );

				memset(&sOthersParameters,0,sizeof(DEVIO_DISCOVERY_OTHERS_PARAMETERS));
				sOthersParameters.usID = DEVIO_ID_PARAMETER_DESCRIPTION;	
				// les données du bloc pour les ressources découvertes
				if(strlen(pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usCmp].aucDescription))
					sOthersParameters.pszValue = pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usCmp].aucDescription; 


				usErreur = DevIOStartDiscovery( HandleHistoDiscovery,										  
											    DEVIO_LINK_HISTORICAL,
											    psDevIODBStruct,
											    1,			
											    &sOthersParameters,
											    &HandleHistoLinkDiscovery,
												pCtxEqt->bItemOPCRealTime? (DEVIO_FLAG_HISTORICAL + DEVIO_FLAG_AL_MIN) : DEVIO_FLAG_AL_MIN);								
				if(!usErreur)
				{
					// AFAIRE test des erreurs
					usErreur = DevIOStopDiscovery(HandleHistoLinkDiscovery,DEVIO_OK,0);
				}

				//+ ajout de l'alarme seuil MAX
				memset( achAdresseTmp, 0, DEVIO_LEN_ADDRESS );
				memset(aucLnkAdresseTmp,0,DEVIO_LEN_ADDRESS);

				sprintf( achAdresseTmp, "%s%c%d", WIT_ADR_RESSOURCE_AL_SEUIL_HAUT, CAR_SLASH, pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usCmp].usNumRess );
				strcpy( sDevIOHistoricalLink.aucDataAddress, achAdresseTmp );
				
				if( pCtxEqt->bItemOPCRealTime ) // duplication
					sprintf( aucLnkAdresseTmp, "%s%c%d", WIT_ADR_RESSOURCE_AL_SEUIL_HAUT, CAR_SLASH, pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usCmp].usNumRess );
				else
					sprintf( aucLnkAdresseTmp, "%s%c%d", WIT_ADR_RESSOURCE_AL_SEUIL_HAUT, CAR_SLASH, pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usCmp].usNumRess );

				strcpy( sDevIOHistoricalLink.aucLinkAddress, aucLnkAdresseTmp );

				memset(&sOthersParameters,0,sizeof(DEVIO_DISCOVERY_OTHERS_PARAMETERS));
				sOthersParameters.usID = DEVIO_ID_PARAMETER_DESCRIPTION;	
				// les données du bloc pour les ressources découvertes
				if(strlen(pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usCmp].aucDescription))
					sOthersParameters.pszValue = pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usCmp].aucDescription; 


				usErreur = DevIOStartDiscovery( HandleHistoDiscovery,										  
											    DEVIO_LINK_HISTORICAL,
											    psDevIODBStruct,
											    1,			
											    &sOthersParameters,
											    &HandleHistoLinkDiscovery,
												pCtxEqt->bItemOPCRealTime? (DEVIO_FLAG_HISTORICAL + DEVIO_FLAG_AL_MAX) : DEVIO_FLAG_AL_MAX);
								
				if(!usErreur)
				{
					// AFAIRE test des erreurs
					usErreur = DevIOStopDiscovery(HandleHistoLinkDiscovery,DEVIO_OK,0);
				}

				break;

			case DEVIO_DATA_LONG:
				sprintf(achAdresseTmp,"%s%c%d", WIT_ADR_VALEUR_J, CAR_SLASH, pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usCmp].usNumRess);
				strcpy(sDevIOHistoricalLink.aucDataAddress, achAdresseTmp);

				if( pCtxEqt->bItemOPCRealTime ) // duplication
					sprintf( aucLnkAdresseTmp, "%s%c%d", WIT_ADR_VALEUR_J, CAR_SLASH, pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usCmp].usNumRess);
				else
					sprintf( aucLnkAdresseTmp, "%s%c%d", WIT_ADR_RESSOURCE_ETAT, CAR_SLASH, pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usCmp].usNumRess);

				strcpy( sDevIOHistoricalLink.aucLinkAddress, aucLnkAdresseTmp );

				strcpy( sDevIOHistoricalLink.aucLinkAddress, aucLnkAdresseTmp );
				memset(&sOthersParameters,0,sizeof(DEVIO_DISCOVERY_OTHERS_PARAMETERS));
				sOthersParameters.usID = DEVIO_ID_PARAMETER_DESCRIPTION;	
				// les données du bloc pour les ressources découvertes
				if(strlen(pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usCmp].aucDescription))
					sOthersParameters.pszValue = pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usCmp].aucDescription; 

				
				usErreur = DevIOStartDiscovery( HandleHistoDiscovery,										  
											    DEVIO_LINK_HISTORICAL,
											    psDevIODBStruct,
											    1,			
											    &sOthersParameters,
											    &HandleHistoLinkDiscovery,
												pCtxEqt->bItemOPCRealTime? (DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM) : DEVIO_NO_FLAG);
				if(!usErreur)
				{
					// AFAIRE test des erreurs
					usErreur = DevIOStopDiscovery(HandleHistoLinkDiscovery,DEVIO_OK,0);
				}

				break;

			case DEVIO_BLOC:
			
				// ressource non definie

				DevIOScreenMsg(DEVIO_SCR_BLUE, 
						   "\nRessource (%d) doesn't exit for WITSendServerHistoJ, indice   (%d)",
							pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usCmp].usNumRess,
							usCmp);
				break;

			default:

				usErreur = DEVIO_NOT_SUPPORTED;
				DevIOScreenMsg(DEVIO_SCR_RED, 
						   "\nERROR in WITSendServerHistoJ : DataType for not supported for Ressource (%d), indice (%d)",
							pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usCmp].usNumRess,
							usCmp);

				break;

				
			}

		}
		// on a fini pour les liens
		if(!usErreur)
		{

			usErreur = DevIOStopDiscovery(HandleHistoDiscovery,DEVIO_OK,0);
			
		}

	}
	else
	{
		//
		DevIOScreenMsg(DEVIO_SCR_RED, 
		   "\nERROR DevIOStartDiscovery for WITSendServerHistoJ  (%d,%s)",
			usErreur,
			DevIOStatus2Text(usErreur));

	}

	return(usErreur);
}

USHORT WITSendServerBlocJ(PDEVIO_EQUIP_WIT pCtxEqt)
{
USHORT			usErreur = DEVIO_OK ;
BOOL			bJSupported = TRUE;
	
_DEVIO_PSTRUCT						psDevIODBStruct;
_DEVIO_BLOC							sDevIOBloc;
_DEVIO_DATA							sDevIOData;	
USHORT usNbrOfObjectsInBloc = 0;	

USHORT	usCmp;

DEVIO_DISCOVERY_OBJECT_HANDLE		HandleBlocDiscovery;
DEVIO_DISCOVERY_OBJECT_HANDLE		HandleDataDiscovery ;
DEVIO_DISCOVERY_OTHERS_PARAMETERS	sOthersParameters;
CHAR	achAdresseTmp[DEVIO_LEN_ADDRESS+1];



	memset(&sDevIOBloc,0,sizeof(sDevIOBloc));

	if(pCtxEqt->bItemOPCRealTime) // duplication
	{
		// rajouter 2 ressources par FLOAT (Min/Max)
		for( usCmp = 0; usCmp < pCtxEqt->usNbRessInEqt; usCmp++ )
		{
			if( pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usCmp].usType == DEVIO_DATA_FLOAT )
				usNbrOfObjectsInBloc += 2;
		}
		// ressources + données pour le pilotage
		usNbrOfObjectsInBloc = usNbrOfObjectsInBloc + pCtxEqt->usNbRessInEqt + 6;
	}
	else
	{
		// uniquement les données pour le pilotage
		usNbrOfObjectsInBloc = 6; //INDEX + NBEVTS + GROUPE_EVT + RAZ_J + INCOMPLET_J + ACQUIT_ALARM
	}

	// les FORCE ( de 20 à 28 ) ne supportent pas J
	if ( pCtxEqt->ucEquipType >= 0x20 && pCtxEqt->ucEquipType <= 0x28 )
		bJSupported = FALSE;

	// les CLIP NANO ( 29 ) ne supportent pas J en version 40
	if ( pCtxEqt->ucEquipType == 0x29 && pCtxEqt->usVersion <= 40 )
		bJSupported = FALSE;

	// les CLIP ( 2A ) supportent J si version > 30
	if ( pCtxEqt->ucEquipType == 0x2A && pCtxEqt->usVersion <= 30 )
		bJSupported = FALSE;

	

	strcpy(sDevIOBloc.sHeaderIO.aucAddress, bJSupported ? WIT_ADR_J : WIT_ADR_EVEN );
	sDevIOBloc.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	sDevIOBloc.usNumberOfObjects = usNbrOfObjectsInBloc;
		
	psDevIODBStruct.psBloc = &sDevIOBloc;

	usErreur = DevIOStartDiscovery(pCtxEqt->HandleEquipementDiscovery, // adresse de la requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
									
									  DEVIO_BLOC,		//	
									  psDevIODBStruct, // 
									  0,			// autres paramètres découverts Version
									  NULL, // tableaux des paramètres découverts
									  &HandleBlocDiscovery,DEVIO_NO_FLAG
									  );									


	if(!usErreur)
	{
		
		// les données pour piloter l'histo J bloc
		
		//INDEX
		memset(&sDevIOData,0,sizeof(sDevIOData));				
	
		sDevIOData.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
		
		strcpy(sDevIOData.sHeaderIO.aucAddress, WIT_ADR_INDEX_J);

		sDevIOData.sElectricalValue.sBuffer.usObjectType = DEVIO_DATA_CHAR;
		sDevIOData.sElectricalValue.sBuffer.usLengthMax = LEN_INDEX_J;

		psDevIODBStruct.psData = &sDevIOData;
	

		usErreur = DevIOStartDiscovery(HandleBlocDiscovery,										  
					
					  DEVIO_DATA_ARRAY,		//	
					  psDevIODBStruct, // 
					  0,			
					  NULL,
					  &HandleDataDiscovery,DEVIO_NO_FLAG
					  );
						
		if(!usErreur)
		{
			// AFAIRE test des erreurs
			usErreur = DevIOStopDiscovery(HandleDataDiscovery,DEVIO_OK,0);
		}

		//NBEVTS
		memset(&sDevIOData,0,sizeof(sDevIOData));				
	
		sDevIOData.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;

		
		strcpy(sDevIOData.sHeaderIO.aucAddress, WIT_ADR_NBEVT_J);

		psDevIODBStruct.psData = &sDevIOData;
	

		usErreur = DevIOStartDiscovery(HandleBlocDiscovery,										  
					
					  DEVIO_DATA_USHORT,		//	
					  psDevIODBStruct, // 
					  0,			
					  NULL,
					  &HandleDataDiscovery,DEVIO_NO_FLAG
					  );
						
		if(!usErreur)
		{
			// AFAIRE test des erreurs
			usErreur = DevIOStopDiscovery(HandleDataDiscovery,DEVIO_OK,0);
		}
		//GROUPE_EVT
		memset(&sDevIOData,0,sizeof(sDevIOData));				
	
		sDevIOData.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;

		
		strcpy(sDevIOData.sHeaderIO.aucAddress, WIT_ADR_GROUPE_J);

		sDevIOData.sElectricalValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
		sDevIOData.sElectricalValue.sBuffer.usLengthMax = LEN_INFO_J;

		psDevIODBStruct.psData = &sDevIOData;
	
		usErreur = DevIOStartDiscovery(HandleBlocDiscovery,										  
					
					  DEVIO_DATA_STRING,		//	
					  psDevIODBStruct, // 
					  0,			
					  NULL,
					  &HandleDataDiscovery,DEVIO_NO_FLAG
					  );
						
		if(!usErreur)
		{
			// AFAIRE test des erreurs
			usErreur = DevIOStopDiscovery(HandleDataDiscovery,DEVIO_OK,0);
		}
		//RAZ_J
		memset(&sDevIOData,0,sizeof(sDevIOData));				
	
		sDevIOData.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;

		
		strcpy(sDevIOData.sHeaderIO.aucAddress, WIT_ADR_J_RAZ_DATE);

		psDevIODBStruct.psData = &sDevIOData;
	

		usErreur = DevIOStartDiscovery(HandleBlocDiscovery,										  
					
					  DEVIO_DATA_BOOL,		//	
					  psDevIODBStruct, // 
					  0,			
					  NULL,
					  &HandleDataDiscovery,DEVIO_NO_FLAG
					  );
						
		if(!usErreur)
		{
			// AFAIRE test des erreurs
			usErreur = DevIOStopDiscovery(HandleDataDiscovery,DEVIO_OK,0);
		}
		//INCOMPLET_J
		memset(&sDevIOData,0,sizeof(sDevIOData));				
	
		sDevIOData.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;

		strcpy(sDevIOData.sHeaderIO.aucAddress, WIT_ADR_HISTOJ_DOWNLOAD);

		psDevIODBStruct.psData = &sDevIOData;
	

		usErreur = DevIOStartDiscovery(HandleBlocDiscovery,										  
					
					  DEVIO_DATA_BOOL,		
					  psDevIODBStruct,
					  0,			
					  NULL,
					  &HandleDataDiscovery,DEVIO_NO_FLAG
					  );
						
		if(!usErreur)
		{
			// AFAIRE test des erreurs
			usErreur = DevIOStopDiscovery(HandleDataDiscovery,DEVIO_OK,0);
		}


		//Ajout CF 17/12/07 : ACQUIT_ALARM
		memset(&sDevIOData,0,sizeof(sDevIOData));				
	
		sDevIOData.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
		
		strcpy(sDevIOData.sHeaderIO.aucAddress, WIT_ADR_J_ACQUIT);

		psDevIODBStruct.psData = &sDevIOData;
	

		usErreur = DevIOStartDiscovery(HandleBlocDiscovery,										  
					
					  DEVIO_DATA_USHORT,		//	
					  psDevIODBStruct, // 
					  0,			
					  NULL,
					  &HandleDataDiscovery,DEVIO_NO_FLAG
					  );
						
		if(!usErreur)
		{
			// AFAIRE test des erreurs
			usErreur = DevIOStopDiscovery(HandleDataDiscovery,DEVIO_OK,0);
		}

		if(pCtxEqt->bItemOPCRealTime) // duplication
		{
			// les données du bloc pour les ressources découvertes
			for(usCmp = 0 ; usCmp < MAX_RESSOURCE ; usCmp++)  //AFAIRE 0 à max ou start à pCtxEqt->usRessEnd
			{
				memset(&sDevIOData,0,sizeof(sDevIOData));				

				sDevIOData.sHeaderIO.usIOType = DEVIO_INPUT;


				memset(&sOthersParameters,0,sizeof(DEVIO_DISCOVERY_OTHERS_PARAMETERS));
				sOthersParameters.usID = DEVIO_ID_PARAMETER_DESCRIPTION;
				sOthersParameters.pszValue = pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usCmp].aucDescription;

				psDevIODBStruct.psData = &sDevIOData;
				
				memset(achAdresseTmp,0,DEVIO_LEN_ADDRESS);

				switch(pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usCmp].usType)
				{
				case DEVIO_DATA_BOOL:
					sprintf(achAdresseTmp,"%s%c%d", WIT_ADR_STATUT_J, CAR_SLASH, pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usCmp].usNumRess);
					strcpy(sDevIOData.sHeaderIO.aucAddress, achAdresseTmp);

					usErreur = DevIOStartDiscovery(HandleBlocDiscovery,										  
							
							  DEVIO_DATA_BOOL,		//	
							  psDevIODBStruct, // 
							  1,			// autres paramètres découverts Version
							  &sOthersParameters, // tableaux des paramètres découverts
							  &HandleDataDiscovery,DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM
							  );
								
					if(!usErreur)
					{
						// AFAIRE test des erreurs
						usErreur = DevIOStopDiscovery(HandleDataDiscovery,DEVIO_OK,0);
					}

					break;

				case DEVIO_DATA_FLOAT:

					sprintf(achAdresseTmp,"%s%c%d", WIT_ADR_VALEUR_J, CAR_SLASH, pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usCmp].usNumRess);
					strcpy(sDevIOData.sHeaderIO.aucAddress, achAdresseTmp);
				
					usErreur = DevIOStartDiscovery(HandleBlocDiscovery,										  
							
							  DEVIO_DATA_FLOAT,		//	
							  psDevIODBStruct, // 
							  1,			// autres paramètres découverts Version
							  &sOthersParameters, // tableaux des paramètres découverts
							  &HandleDataDiscovery,DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM
							  );
								
					if(!usErreur)
					{
						// AFAIRE test des erreurs
						usErreur = DevIOStopDiscovery(HandleDataDiscovery,DEVIO_OK,0);
					}

					//+ ajout de l'alarme seuil MIN
					memset( &sDevIOData, 0, sizeof( sDevIOData ));
					memset( achAdresseTmp, 0, DEVIO_LEN_ADDRESS );
					

					sprintf( achAdresseTmp, "%s%c%d", WIT_ADR_RESSOURCE_AL_SEUIL_BAS, CAR_SLASH, pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usCmp].usNumRess );
					strcpy( sDevIOData.sHeaderIO.aucAddress, achAdresseTmp );


					sDevIOData.sHeaderIO.usIOType = DEVIO_INPUT;
					psDevIODBStruct.psData = &sDevIOData;


					usErreur = DevIOStartDiscovery( HandleBlocDiscovery,										  
												    DEVIO_DATA_BOOL,
												    psDevIODBStruct,
												    1,			
												    &sOthersParameters,
												    &HandleDataDiscovery,DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_AL_MIN);
									
					if(!usErreur)
					{
						// AFAIRE test des erreurs
						usErreur = DevIOStopDiscovery(HandleDataDiscovery,DEVIO_OK,0);
					}

					//+ ajout de l'alarme seuil MAX
					memset( &sDevIOData, 0, sizeof( sDevIOData ));
					memset( achAdresseTmp, 0, DEVIO_LEN_ADDRESS );

					sprintf( achAdresseTmp, "%s%c%d", WIT_ADR_RESSOURCE_AL_SEUIL_HAUT, CAR_SLASH, pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usCmp].usNumRess );
					strcpy( sDevIOData.sHeaderIO.aucAddress, achAdresseTmp );
					

					sDevIOData.sHeaderIO.usIOType = DEVIO_INPUT;
					psDevIODBStruct.psData = &sDevIOData;


					usErreur = DevIOStartDiscovery( HandleBlocDiscovery,										  
												    DEVIO_DATA_BOOL,
												    psDevIODBStruct,
												    1,			
												    &sOthersParameters,
												    &HandleDataDiscovery,DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_AL_MAX );
									
					if(!usErreur)
					{
						// AFAIRE test des erreurs
						usErreur = DevIOStopDiscovery(HandleDataDiscovery,DEVIO_OK,0);
					}

					break;
				
				case DEVIO_DATA_LONG:
					sprintf(achAdresseTmp,"%s%c%d", WIT_ADR_VALEUR_J, CAR_SLASH, pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usCmp].usNumRess);
					strcpy(sDevIOData.sHeaderIO.aucAddress, achAdresseTmp);

				
					usErreur = DevIOStartDiscovery(HandleBlocDiscovery,										  
							
							  DEVIO_DATA_LONG,		//	
							  psDevIODBStruct, // 
							  1,			// autres paramètres découverts Version
							  &sOthersParameters, // tableaux des paramètres découverts
							  &HandleDataDiscovery,DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM
							  );
								
					if(!usErreur)
					{
						// AFAIRE test des erreurs
						usErreur = DevIOStopDiscovery(HandleDataDiscovery,DEVIO_OK,0);
					}


					break;

				case DEVIO_BLOC:
				
					// ressource non definie

					DevIOScreenMsg(DEVIO_SCR_BLUE, 
							   "\nRessource (%d) doesn't exit for WITSendServerBlocJ , indice %d ",
								pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usCmp].usNumRess, usCmp);
					break;

				default:

					usErreur = DEVIO_NOT_SUPPORTED;
					DevIOScreenMsg(DEVIO_SCR_RED, 
							   "\nERROR in WITSendServerBlocJ : DataType not supported for Ressource (%d), indice (%d)",
								pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usCmp].usNumRess,
								usCmp);

					break;
				
				}

			}
		}
		// on a fini pour le bloc
		if(!usErreur)
		{

			usErreur = DevIOStopDiscovery(HandleBlocDiscovery,DEVIO_OK,0);
			
		}


	}
	else
	{
		//
		DevIOScreenMsg(DEVIO_SCR_RED, 
		   "\nERROR DevIOStartDiscovery for WITSendServerBlocJ  (%d,%s)",
			usErreur,
			DevIOStatus2Text(usErreur));

	}

	return(usErreur);
}



USHORT WITSendServerBlocT(DEVIO_DISCOVERY_OBJECT_HANDLE HandleEqtDiscovery,
						  PDISCOVERY_RECORD_TRACE psDiscoveryBlocTrace,
						  USHORT usTypeEq, 
						  BOOL bItemOPCForRealTime,
						  BOOL bNumRessinName,
						  INT iNumberTrace,
						  PDEVIO_EQUIP_WIT pCtxEqt)
{
USHORT			usErreur = DEVIO_OK ;
	
_DEVIO_PSTRUCT						psDevIODBStruct;
_DEVIO_BLOC							sDevIOBloc;
_DEVIO_DATA							sDevIOData;	

DEVIO_DISCOVERY_OBJECT_HANDLE		HandleBlocDiscovery;
DEVIO_DISCOVERY_OBJECT_HANDLE		HandleDataDiscovery;
DEVIO_DISCOVERY_OTHERS_PARAMETERS	sOthersParameters;
UCHAR	aucNameTmp[DEVIO_LEN_OBJECT_NAME+1];
CHAR	achAdresseTmp[DEVIO_LEN_ADDRESS+1];
BOOL	bEasy = FALSE;
UCHAR	aucNameTrace[6];
UCHAR	aucNameRazTrace[10];
UCHAR	aucNameValeurTrace[13];
USHORT  usNbrOfObjectsInBloc=1; //RAZ_T
USHORT usCmp;
USHORT	usNumberOfOthersParameters;

	memset(aucNameTrace,0,5);
	memset(aucNameRazTrace,0,9);
	memset(aucNameValeurTrace,0,12);
	// test sur le type d'équipement
	switch(usTypeEq)
	{
		case FORCE:
		case FORCEP: 
		case FORCEX:
		case FORCEI:
			// c'est un force 
			sprintf(aucNameTrace,"%s", WIT_ADR_TRACE);
			sprintf(aucNameRazTrace,"%s", WIT_ADR_TRACE_RAZ_DATE);
			sprintf(aucNameValeurTrace,"%s", WIT_ADR_TRACE_VALEUR);

			break;
	
		case CLIPN: 
		case CLIP:
			// c'est un CLIP 
			sprintf(aucNameTrace,"%s", WIT_ADR_T);
			sprintf(aucNameRazTrace,"%s", WIT_ADR_T_RAZ_DATE);
			sprintf(aucNameValeurTrace,"%s", WIT_ADR_T_VALEUR);

			break;

		case EASY: 
			// c'est un EASY 
			sprintf(aucNameTrace,"%s", WIT_ADR_T);
			sprintf(aucNameRazTrace,"%s", WIT_ADR_T_RAZ_DATE);
			sprintf(aucNameValeurTrace,"%s", WIT_ADR_T_VALEUR);
			bEasy = TRUE;
			// ajout de INCOMPLET_T
			usNbrOfObjectsInBloc++;

			break;
	}
		
	// test sur la duplication
	if((bItemOPCForRealTime) || (!bNumRessinName))
	{
		// duplication
		// ajout de la valeur
		usNbrOfObjectsInBloc++;

	}


	memset(&sDevIOBloc,0,sizeof(sDevIOBloc));

	memset(aucNameTmp,0,DEVIO_LEN_OBJECT_NAME);
	sprintf(aucNameTmp,"BLOC_%s%d", aucNameTrace,iNumberTrace);
	//strcpy(sDevIOBloc.sHeader.aucName, aucNameTmp);

	memset(achAdresseTmp,0,DEVIO_LEN_ADDRESS);
	sprintf(achAdresseTmp,"%s%c%d", aucNameTrace,CAR_SLASH,iNumberTrace);
	strcpy(sDevIOBloc.sHeaderIO.aucAddress, achAdresseTmp );
	sDevIOBloc.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	sDevIOBloc.usNumberOfObjects = usNbrOfObjectsInBloc;
		
	psDevIODBStruct.psBloc = &sDevIOBloc;

	usErreur = DevIOStartDiscovery(HandleEqtDiscovery, // adresse de la requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
									
									  DEVIO_BLOC,		//	
									  psDevIODBStruct, // 
									  0,			// autres paramètres découverts Version
									  NULL, // tableaux des paramètres découverts
									  &HandleBlocDiscovery,
									  DEVIO_NO_FLAG);									


	if(!usErreur)
	{
		
		// les données pour piloter l'histo T bloc
		
		//RAZ_T
		memset(&sDevIOData,0,sizeof(sDevIOData));				
	
		sDevIOData.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;

		memset(aucNameTmp,0,DEVIO_LEN_OBJECT_NAME);
		sprintf(aucNameTmp,"%s%d", aucNameRazTrace,iNumberTrace);
		//strcpy(sDevIOData.sHeader.aucName, aucNameTmp);
		
		strcpy(sDevIOData.sHeaderIO.aucAddress, aucNameTmp);

		psDevIODBStruct.psData = &sDevIOData;
	

		usErreur = DevIOStartDiscovery(HandleBlocDiscovery,										  
					
					  DEVIO_DATA_BOOL,		//	
					  psDevIODBStruct, // 
					  0,			
					  NULL,
					  &HandleDataDiscovery,
					  DEVIO_NO_FLAG);	
						
		if(!usErreur)
		{
			// AFAIRE test des erreurs
			usErreur = DevIOStopDiscovery(HandleDataDiscovery,DEVIO_OK,0);
		}
		//INCOMPLET_T si EASY
		if (bEasy)
		{
			memset(&sDevIOData,0,sizeof(sDevIOData));				
		
			sDevIOData.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;

			memset(aucNameTmp,0,DEVIO_LEN_OBJECT_NAME);
			sprintf(aucNameTmp,"%s%d", WIT_ADR_HISTOT_DOWNLOAD,iNumberTrace);
			//strcpy(sDevIOData.sHeader.aucName, aucNameTmp);
			
			strcpy(sDevIOData.sHeaderIO.aucAddress, aucNameTmp);

			psDevIODBStruct.psData = &sDevIOData;
		

			usErreur = DevIOStartDiscovery(HandleBlocDiscovery,										  
						
						  DEVIO_DATA_BOOL,		
						  psDevIODBStruct,
						  0,			
						  NULL,
						  &HandleDataDiscovery,
						  DEVIO_NO_FLAG);	
							
			if(!usErreur)
			{
				// AFAIRE test des erreurs
				usErreur = DevIOStopDiscovery(HandleDataDiscovery,DEVIO_OK,0);
			}
		}

		if(!bNumRessinName) // duplication
		{
			// les données du bloc pour la trace découverte
			memset(&sDevIOData,0,sizeof(sDevIOData));				

			sDevIOData.sHeaderIO.usIOType = DEVIO_INPUT;

			sprintf(sDevIOData.sHeaderIO.aucAddress,"%s%d", aucNameValeurTrace,iNumberTrace);
			
			memset(&sOthersParameters,0,sizeof(DEVIO_DISCOVERY_OTHERS_PARAMETERS));
			sOthersParameters.usID = DEVIO_ID_PARAMETER_DESCRIPTION;
			sOthersParameters.pszValue = psDiscoveryBlocTrace->aucDescription ;


			psDevIODBStruct.psData = &sDevIOData;
			
			memset(aucNameTmp,0,DEVIO_LEN_OBJECT_NAME);

			switch(psDiscoveryBlocTrace->usType)
			{

			case DEVIO_DATA_BOOL:
			
				/*sprintf(aucNameTmp,"%s_%s", DISCO_NAME_BOOL_BLOCT,psDiscoveryBlocTrace->aucName);
				strcpy(sDevIOData.sHeader.aucName, aucNameTmp);*/
				

				usErreur = DevIOStartDiscovery(HandleBlocDiscovery,										  
						
						  DEVIO_DATA_BOOL,		//	
						  psDevIODBStruct, // 
						  1,			// autres paramètres découverts Version
						  &sOthersParameters, // tableaux des paramètres découverts
						  &HandleDataDiscovery,DEVIO_FLAG_HISTORICAL
						  );
							
				if(!usErreur)
				{
					// AFAIRE test des erreurs
					usErreur = DevIOStopDiscovery(HandleDataDiscovery,DEVIO_OK,0);
				}

				break;

			case DEVIO_DATA_FLOAT:
								
				/*sprintf(aucNameTmp,"%s_%s", DISCO_NAME_FLOAT_BLOCT,psDiscoveryBlocTrace->aucName);
				strcpy(sDevIOData.sHeader.aucName, aucNameTmp);*/
		
		
				usErreur = DevIOStartDiscovery(HandleBlocDiscovery,										  
						
						  DEVIO_DATA_FLOAT,		//	
						  psDevIODBStruct, // 
						  1,			// autres paramètres découverts Version
						  &sOthersParameters, // tableaux des paramètres découverts
						  &HandleDataDiscovery,DEVIO_FLAG_HISTORICAL
						  );
							
				if(!usErreur)
				{
					// AFAIRE test des erreurs
					usErreur = DevIOStopDiscovery(HandleDataDiscovery,DEVIO_OK,0);
				}

				break;
			

			default:

				usErreur = DEVIO_NOT_SUPPORTED;
				DevIOScreenMsg(DEVIO_SCR_RED, 
						   "\nERROR in WITSendServerBlocT : DataType not supported for Trace (%s)",
							sDevIOData.sHeader.aucName);

				break;
			
			}

		}
		else if(bItemOPCForRealTime)
		{
			USHORT	usTypeRessource;
			// les données du bloc pour la trace découverte
			memset(&sDevIOData,0,sizeof(sDevIOData));				

			sDevIOData.sHeaderIO.usIOType = DEVIO_INPUT;

			sprintf(sDevIOData.sHeaderIO.aucAddress,"%s%dR%d", aucNameValeurTrace,iNumberTrace,psDiscoveryBlocTrace->iNumRess);
			
			memset(&sOthersParameters,0,sizeof(DEVIO_DISCOVERY_OTHERS_PARAMETERS));
			sOthersParameters.usID = DEVIO_ID_PARAMETER_DESCRIPTION;
			usNumberOfOthersParameters = 0;
			for(usCmp = 0 ; usCmp < MAX_RESSOURCE ; usCmp++)
			{
				if(pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usCmp].usNumRess == psDiscoveryBlocTrace->iNumRess)
				{
					if(strlen(pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usCmp].aucDescription))
					{
						sOthersParameters.pszValue = pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usCmp].aucDescription;
						usNumberOfOthersParameters++;
					
					}
					break;
				}
			}


			psDevIODBStruct.psData = &sDevIOData;
			
		
			switch(psDiscoveryBlocTrace->usType)
			{
				case DEVIO_DATA_BOOL:
					usErreur = DevIOStartDiscovery(HandleBlocDiscovery,										  
							
							  DEVIO_DATA_BOOL,		//	
							  psDevIODBStruct, // 
							  usNumberOfOthersParameters,			// autres paramètres découverts Version
							  &sOthersParameters, // tableaux des paramètres découverts
							  &HandleDataDiscovery,DEVIO_FLAG_HISTORICAL
							  );
								
					if(!usErreur)
					{
						// AFAIRE test des erreurs
						usErreur = DevIOStopDiscovery(HandleDataDiscovery,DEVIO_OK,0);
					}
				break;

				case DEVIO_DATA_FLOAT:	
					//EVOL VEOLIA
					usTypeRessource = DEVIO_DATA_FLOAT;
					// L'historique doit prendre le type de l'information d'origine
					for(usCmp = 0 ; usCmp < MAX_RESSOURCE ; usCmp++)
					{
						if(pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usCmp].usNumRess == psDiscoveryBlocTrace->iNumRess)
						{
							if( strlen(pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usCmp].aucDescription) &&
								pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usCmp].usType != DEVIO_BLOC	)
							{
								usTypeRessource = pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usCmp].usType;
							}
							break;
						}
					}
					//fin EVOL VEOLIA
					usErreur = DevIOStartDiscovery(HandleBlocDiscovery,										  			
							  usTypeRessource,		//	
							  psDevIODBStruct, // 
							  usNumberOfOthersParameters,	// autres paramètres découverts Version
							  &sOthersParameters, // tableaux des paramètres découverts
							  &HandleDataDiscovery,DEVIO_FLAG_HISTORICAL
							  );
								
					if(!usErreur)
					{
						// AFAIRE test des erreurs
						usErreur = DevIOStopDiscovery(HandleDataDiscovery,DEVIO_OK,0);
					}
					break;
				default:
					usErreur = DEVIO_NOT_SUPPORTED;
					DevIOScreenMsg(DEVIO_SCR_RED, 
							   "\nERROR in WITSendServerBlocT : DataType not supported for Trace (%s)",
							sDevIOData.sHeader.aucName);
				break;
			}

		}
		// on a fini pour le bloc
		if(!usErreur)
		{

			usErreur = DevIOStopDiscovery(HandleBlocDiscovery,DEVIO_OK,0);
			
		}


	}
	else
	{
		//
		DevIOScreenMsg(DEVIO_SCR_RED, 
		   "\nERROR DevIOStartDiscovery for WITSendServerBlocT  (%d,%s)",
			usErreur,
			DevIOStatus2Text(usErreur));

	}

	return(usErreur);
}


USHORT WITSendServerBlocRess(PDEVIO_EQUIP_WIT pCtxEqt, USHORT usNbrOfObjectsInBloc, USHORT usIndiceTabStart, USHORT usNbEltRess)
{
USHORT			usErreur = DEVIO_OK ;
	
_DEVIO_PSTRUCT						psDevIODBStruct;
_DEVIO_BLOC							sDevIOBloc;
_DEVIO_DATA							sDevIOData;	
	

USHORT	usCmp;

DEVIO_DISCOVERY_OBJECT_HANDLE		HandleBlocDiscovery;
DEVIO_DISCOVERY_OBJECT_HANDLE		HandleDataDiscovery ;
DEVIO_DISCOVERY_OTHERS_PARAMETERS	sOthersParameters;
CHAR	achAdresseTmp[DEVIO_LEN_ADDRESS+1];
UCHAR	aucParametersTmp[DEVIO_LEN_PARAMETERS+1];


USHORT	usIndiceTab;
USHORT	usNbAlSeuil = 0;


	memset(&sDevIOBloc,0,sizeof(sDevIOBloc));



	// Bloc associé aux informations de la requete ETAT
	strcpy(sDevIOBloc.sHeaderIO.aucAddress, WIT_ADR_ETATN);

	memset(aucParametersTmp,0,DEVIO_LEN_PARAMETERS);
	sprintf(aucParametersTmp," %s", WIT_DEVIO_BLOC_SINGLE);
	strcpy(sDevIOBloc.sHeaderIO.aucParameters,aucParametersTmp);
	sDevIOBloc.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
//Jr on X3 sur toutes les données FLOAT 
//	sDevIOBloc.usNumberOfObjects = usNbrOfObjectsInBloc;
	usIndiceTab = usIndiceTabStart;
	for(usCmp = 0 ; usCmp < usNbEltRess ; usCmp++) // pCtxEqt->usNbRessInReq
	{
		if(pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usIndiceTab].usType == DEVIO_DATA_FLOAT)
		{
			usNbAlSeuil += 2;
		}
		usIndiceTab ++;
	}
	sDevIOBloc.usNumberOfObjects = usNbrOfObjectsInBloc+usNbAlSeuil;
		
	sDevIOBloc.sHeaderIO.ulPeriodicity = 1000; // ED par défaut 100 ms

	psDevIODBStruct.psBloc = &sDevIOBloc;
	usIndiceTab = usIndiceTabStart;

	usErreur = DevIOStartDiscovery(pCtxEqt->HandleEquipementDiscovery, // adresse de la requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
									
									  DEVIO_BLOC,		//	
									  psDevIODBStruct, // 
									  0,			// autres paramètres découverts Version
									  NULL, // tableaux des paramètres découverts
									  &HandleBlocDiscovery,DEVIO_NO_FLAG
									  );									


	if(!usErreur)
	{
		// les données du bloc pour les ressources découvertes
		for(usCmp = 0 ; usCmp < usNbEltRess ; usCmp++) // pCtxEqt->usNbRessInReq
		{
			memset(&sDevIOData,0,sizeof(sDevIOData));				
			
			memset(achAdresseTmp,0,DEVIO_LEN_ADDRESS);
	

			sDevIOData.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;

			memset(&sOthersParameters,0,sizeof(DEVIO_DISCOVERY_OTHERS_PARAMETERS));
			sOthersParameters.usID = DEVIO_ID_PARAMETER_DESCRIPTION;
			sOthersParameters.pszValue = pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usIndiceTab].aucDescription;


			switch(pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usIndiceTab].usType)
			{

			case DEVIO_DATA_BOOL:
			
				//Modif CF 30/11/07
				sprintf(achAdresseTmp,"%s%c%d", WIT_ADR_CODE_ETAT, CAR_SLASH, pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usIndiceTab].usNumRess);
				
				strcpy(sDevIOData.sHeaderIO.aucAddress, achAdresseTmp);
				psDevIODBStruct.psData = &sDevIOData;

				usErreur = DevIOStartDiscovery(HandleBlocDiscovery,										  
						
						  DEVIO_DATA_BOOL,		//	
						  psDevIODBStruct, // 
						  1,			// autres paramètres découverts Version
						  &sOthersParameters, // tableaux des paramètres découverts
						  &HandleDataDiscovery,DEVIO_NO_FLAG
						  );

				if(!usErreur)
				{
					// AFAIRE test des erreurs
					usErreur = DevIOStopDiscovery(HandleDataDiscovery,DEVIO_OK,0);
				}

				break;

			case DEVIO_DATA_FLOAT:
			
				sprintf(achAdresseTmp,"%s%c%d", WIT_ADR_RESSOURCE_ETAT, CAR_SLASH, pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usIndiceTab].usNumRess);
				strcpy(sDevIOData.sHeaderIO.aucAddress, achAdresseTmp);
				psDevIODBStruct.psData = &sDevIOData;

				usErreur = DevIOStartDiscovery(HandleBlocDiscovery,										  
						
						  DEVIO_DATA_FLOAT,		//	
						  psDevIODBStruct, // 
						  1,			// autres paramètres découverts Version
						  &sOthersParameters, // tableaux des paramètres découverts
						  &HandleDataDiscovery,DEVIO_NO_FLAG
						  );
							
				if(!usErreur)
				{
					// AFAIRE test des erreurs
					usErreur = DevIOStopDiscovery(HandleDataDiscovery,DEVIO_OK,0);
				}
				//+ ajout de l'alarme seuil MIN 
				memset(&sDevIOData,0,sizeof(sDevIOData));
				sprintf(sDevIOData.sHeaderIO.aucAddress,"%s%c%d", WIT_ADR_RESSOURCE_AL_SEUIL_BAS, CAR_SLASH,pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usIndiceTab].usNumRess);
				
				
				if(strlen(pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usIndiceTab].aucDescription))
				{
					WITFormatName(sDevIOData.sHeader.aucName,pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usIndiceTab].aucDescription);
				}


				sDevIOData.sHeaderIO.usIOType = DEVIO_INPUT;
				psDevIODBStruct.psData = &sDevIOData;


				usErreur = DevIOStartDiscovery(HandleBlocDiscovery,										  
						
						  DEVIO_DATA_BOOL,		//	
						  psDevIODBStruct, // 
						  1,			// autres paramètres découverts Version
						  &sOthersParameters, // tableaux des paramètres découverts
						  &HandleDataDiscovery,DEVIO_FLAG_AL_MIN
						  );

				if(!usErreur)
				{
					// AFAIRE test des erreurs
					usErreur = DevIOStopDiscovery(HandleDataDiscovery,DEVIO_OK,0);
				}

				//+ ajout de l'alarme seuil MAX
				memset(&sDevIOData,0,sizeof(sDevIOData));
				sprintf(sDevIOData.sHeaderIO.aucAddress,"%s%c%d", WIT_ADR_RESSOURCE_AL_SEUIL_HAUT, CAR_SLASH,pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usIndiceTab].usNumRess);
				

				if(strlen(pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usIndiceTab].aucDescription))
				{
					WITFormatName(sDevIOData.sHeader.aucName,pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usIndiceTab].aucDescription);
				}

				sDevIOData.sHeaderIO.usIOType = DEVIO_INPUT;
				psDevIODBStruct.psData = &sDevIOData;

				usErreur = DevIOStartDiscovery(HandleBlocDiscovery,										  
						
						  DEVIO_DATA_BOOL,		//	
						  psDevIODBStruct, // 
						  1,			// autres paramètres découverts Version
						  &sOthersParameters, // tableaux des paramètres découverts
						  &HandleDataDiscovery,DEVIO_FLAG_AL_MAX
						  );

				if(!usErreur)
				{
					// AFAIRE test des erreurs
					usErreur = DevIOStopDiscovery(HandleDataDiscovery,DEVIO_OK,0);
				}
				

				break;
			
			case DEVIO_DATA_LONG:
			
				sprintf(achAdresseTmp,"%s%c%d", WIT_ADR_RESSOURCE_ETAT, CAR_SLASH, pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usIndiceTab].usNumRess);
				strcpy(sDevIOData.sHeaderIO.aucAddress, achAdresseTmp);
				psDevIODBStruct.psData = &sDevIOData;

				usErreur = DevIOStartDiscovery(HandleBlocDiscovery,										  
						
						  DEVIO_DATA_LONG,		//	
						  psDevIODBStruct, // 
						  1,			// autres paramètres découverts Version
						  &sOthersParameters, // tableaux des paramètres découverts
						  &HandleDataDiscovery,DEVIO_NO_FLAG
						  );
							
				if(!usErreur)
				{
					// AFAIRE test des erreurs
					usErreur = DevIOStopDiscovery(HandleDataDiscovery,DEVIO_OK,0);
				}

				break;

			case DEVIO_BLOC:
			
				// ressource non definie

				DevIOScreenMsg(DEVIO_SCR_BLUE, 
						   "\nRessource (%d) doesn't exit for WITSendServerBlocRess, indice (%d)",
							pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usIndiceTab].usNumRess,
							usIndiceTab);
				break;
			default:

				usErreur = DEVIO_NOT_SUPPORTED;
				DevIOScreenMsg(DEVIO_SCR_RED, 
						   "\nERROR in WITSendServerBlocRess : DataType not supported for Ressource (%d), indice (%d)",
							pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usIndiceTab].usNumRess,
							usIndiceTab);

				break;
			
			}
			usIndiceTab ++;

		}
		// on a fini pour le bloc
		if(!usErreur)
		{

			usErreur = DevIOStopDiscovery(HandleBlocDiscovery,DEVIO_OK,0);
			
		}


	}
	else
	{
		//
		DevIOScreenMsg(DEVIO_SCR_RED, 
		   "\nERROR DevIOStartDiscovery for WITSendServerBlocRess  (%d,%s)",
			usErreur,
			DevIOStatus2Text(usErreur));

	}



return(usErreur);
}



INT	ActRepDiscoveryEtat(PVOID pvData)
{
INT iEvt = DEVIO_STATEMACHINE_OK;
PDEVIO_EQUIP_WIT pCtxEq;
USHORT usErreur, usTypeRequest; 
PDEVIO_SRV_READ		psSrvRead;
PDEVIO_SRV_EQUIPMENT_DISCOVERY		pReqEquipmentDiscovery; 
UCHAR	aucNumRessource[DEVIO_LEN_ADDRESS+1]; // Numero ressource
INT		iNumRessource;
USHORT  usLng, y, i;
USHORT	usTypeTmp, usNumberOfObjectsInBloc, usCmp;

CHAR	pszCodeRequest[DEVIO_LEN_ADDRESS+1];

USHORT	usIndiceTab, usIndiceTabInit;

	pCtxEq = (PDEVIO_EQUIP_WIT)	pvData;

	if(sDevioIEWit.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nActRepDiscoveryEtat(%s) ",pCtxEq->achNameStateMachine);
	
	// On traite la réponse

	usErreur = DevioWITDecodeRequest(	pCtxEq->pRequestForDiscoveryOrFile,
										DEVIO_RID_READ,
										pCtxEq->pszLPDUReceive,
										pCtxEq->usLenLPDUReceive,
										pCtxEq);
	if(usErreur)
	{
		if(sDevioIEWit.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,
						   "\nERROR [%s] fct DevioWITDecodeRequest for RepDiscoveryEtat returns(%d,%s)",
							pCtxEq->achNameStateMachine,
							usErreur,
							DevIOStatus2Text(usErreur));
		// réponse de type Statut : aucune ressource paramétrée dans la plage
		// on positionne l'événement
		iEvt = EVT_DIS_ETAT ;

	}
	else
	{
		// on analyse
		psSrvRead = (PDEVIO_SRV_READ)pCtxEq->pRequestForDiscoveryOrFile ;

		// on détermine le type d'échanges : type lecture RESS, ETAT...
		usErreur = WITGetTypeRequest(pCtxEq->pRequestForDiscoveryOrFile, DEVIO_RID_READ, &usTypeRequest, pszCodeRequest);

		// si pas d'erreur
		if(usErreur == DEVIO_OK)
		{
			switch(usTypeRequest)
			{

			case WIT_REQ_R_ETATN:
				// réponse à RESS pour n ressources 
				DevIOScreenMsg(DEVIO_SCR_BLACK,"\n DISCOVERY : WIT Response Request ETAT for n ressources <%s> <%s>",
										psSrvRead->aucEquipmentAddress,
										psSrvRead->aucEquipmentCallAddress) ;

				pReqEquipmentDiscovery = (PDEVIO_SRV_EQUIPMENT_DISCOVERY ) pCtxEq->pRequest;

				// on a des reponses
				// sauvegarde du code Etat même vide
				usNumberOfObjectsInBloc = psSrvRead->usNumberOfData; //pCtxEq->usNbRessInReq;
		
				if (pCtxEq->psDiscoveryRessRequest) 
				{

					usIndiceTabInit = pCtxEq->usNumRessForDiscovery - psSrvRead->usNumberOfData ; //pCtxEq->usNumRessForDiscovery - pCtxEq->usNbRessInReq
					usIndiceTab = usIndiceTabInit;

					for(usCmp = 0 ; usCmp < psSrvRead->usNumberOfData ; usCmp++) //pCtxEq->usNbRessInReq
					{
						// on retrouve le n° de ressource dans l'adresse

						usLng = (USHORT)strlen(psSrvRead->sObject[usCmp].aucAddress);
						y = 0;
						memset(aucNumRessource, 0, DEVIO_LEN_ADDRESS);
						for(i=0;i<usLng;i++)
						{
							if((psSrvRead->sObject[usCmp].aucAddress[i] >= '0')
								&& (psSrvRead->sObject[usCmp].aucAddress[i] <= '9'))
							{
								aucNumRessource[y] = psSrvRead->sObject[usCmp].aucAddress[i];
								y++;
							}
						}

						// N° Ressource
						iNumRessource = atoi(aucNumRessource);

						//Traitement du code ETAT 

						// Le Type est fonction du code ETAT
						if((psSrvRead->sObject[usCmp].sValue.c == '.') ||
							(psSrvRead->sObject[usCmp].sValue.c == 'A') ||
							(psSrvRead->sObject[usCmp].sValue.c == '!')||
							(psSrvRead->sObject[usCmp].sValue.c == 'P'))//DDM2960 (test cyclique) 'P' == "la ressource qui est une horloge périodique est active"
						{
							// TOR
							usTypeTmp = DEVIO_DATA_BOOL;
							// on ne sait pas si c'est une Alarme => J ??
							// on incremente le nombre de ressources trouvées
							pCtxEq->usNbRessInEqt++;
						}
						else if ((psSrvRead->sObject[usCmp].sValue.c == '-') ||
							(psSrvRead->sObject[usCmp].sValue.c == '=') ||
							(psSrvRead->sObject[usCmp].sValue.c == '+'))

						{
							// ANA => float
							usTypeTmp = DEVIO_DATA_FLOAT;
							// on incremente le nombre de ressources trouvées
							pCtxEq->usNbRessInEqt++;

						}
						else if ((psSrvRead->sObject[usCmp].sValue.c == 'c') ||
							(psSrvRead->sObject[usCmp].sValue.c == 'C'))
										
						{
							// Compteur => INT 
							usTypeTmp = DEVIO_DATA_LONG;
							// on incremente le nombre de ressources trouvées
							pCtxEq->usNbRessInEqt++;

						}
						// AFAIRE
//						else if (strcmp(psSrvRead->sObject[usCmp].sValue.c,CHAINE_VIDE) == 0 )
						else if (psSrvRead->sObject[usCmp].sValue.c == 0x00)
						{
							// champ vide => ressource non valide
							usTypeTmp = DEVIO_BLOC ;
							usNumberOfObjectsInBloc--;
						}

						//securité
						if(pCtxEq->psDiscoveryRessRequest->sDiscoveryRecordRess[usIndiceTab].usNumRess == iNumRessource)
						{
							pCtxEq->psDiscoveryRessRequest->sDiscoveryRecordRess[usIndiceTab].usType = usTypeTmp ;
						}
						else
						{
							// pb d'indice
							DevIOScreenMsg(DEVIO_SCR_RED,"\n DISCOVERY : ERROR unable to save ustype <%s> <%s>",
													psSrvRead->aucEquipmentAddress,
													psSrvRead->aucEquipmentCallAddress) ;
						}
						usIndiceTab ++;

					}
					
					// on envoie au serveur
					// les blocs pour les ressources découvertes
					if (usNumberOfObjectsInBloc>0)
					{
						usErreur = WITSendServerBlocRess(pCtxEq, usNumberOfObjectsInBloc, usIndiceTabInit, psSrvRead->usNumberOfData);
					}

				}

				
				
				// on positionne l'événement
				iEvt = EVT_DIS_ETAT ;

				break;


			default:
				usErreur = DEVIO_NOT_SUPPORTED;
				AckRequestWithState(pCtxEq->pRequest,pCtxEq->usRid,usErreur);

				DevIOReqSendL(sDevioIEWit.aucServerName,pCtxEq->usRid,pCtxEq->pRequest,
												pCtxEq->ulLength,pCtxEq->usPriority);
				DevIOScreenReq(DEVIO_RESPONSE, pCtxEq->usRid,pCtxEq->pRequest);
				// on libère le service puisqu'il est acquitté
				DevIOMemFree(pCtxEq->pRequest);
				// on positionne l'événement
				iEvt = EVT_DIS_NOT_OK;

				break;
			}

		}
		else
		{
			AckRequestWithState(pCtxEq->pRequest,pCtxEq->usRid,usErreur);

			DevIOReqSendL(sDevioIEWit.aucServerName,pCtxEq->usRid,pCtxEq->pRequest,
											pCtxEq->ulLength,pCtxEq->usPriority);
			DevIOScreenReq(DEVIO_RESPONSE, pCtxEq->usRid,pCtxEq->pRequest);
			// on libère le service puisqu'il est acquitté
			DevIOMemFree(pCtxEq->pRequest);
			// on positionne l'événement
			iEvt = EVT_DIS_NOT_OK; 
		}

		// on désalloue la requete de lecture
		DevIOMemFree((PCHAR)psSrvRead);
//!!!!!!!!!!!!!!
		pCtxEq->pRequestForDiscoveryOrFile = NULL;

	}


	return(iEvt);
}


INT ActEmetDiscoveryTrace(PVOID pvData)
{
INT iEvt = DEVIO_STATEMACHINE_OK;
PDEVIO_EQUIP_WIT pCtxEq = NULL;
USHORT usErreur = DEVIO_OK, usCmp, usCmpData; 
PDEVIO_SRV_EQUIPMENT_DISCOVERY		pReqEquipmentDiscovery = NULL;
CHAR	achAdresse[MAX_PATH];
USHORT usNbElt, usNbEltRestant, usNbEltMin ;
ULONG ulTailleInitData, ulLenRequest;
PUCHAR pucDataBuffer = NULL;

PDEVIO_SRV_READ		psSrvRead = NULL;
 

	pCtxEq = (PDEVIO_EQUIP_WIT)	pvData;

	pReqEquipmentDiscovery = (PDEVIO_SRV_EQUIPMENT_DISCOVERY) pCtxEq->pRequest;
	
	DevIOScreenMsg(DEVIO_SCR_GREEN,"\nActEmetDiscoveryTrace(%s) ",pCtxEq->achNameStateMachine);

		
	// AFAIRE
	// ?? tester si on repart à zero dans l'autodécouverte des traces
	// pCtxEq->usNumTraceForDiscovery = pCtxEq->usNumTraceStart;
	// ou si continue



	if((pCtxEq->usNumTraceForDiscovery-1)<pCtxEq->usNumTraceEnd)
	{

		
		// test sur le type d'équipement
		
		switch(pCtxEq->usTypeEqt)
		{
			case FORCE:
			case FORCEP:
			case FORCEX:
			case FORCEI:
				// c'est un force 


				usNbElt = 1 ;
				// allocation complete de la requete
				// DEVIO_SRV_READ + n elt (donc n-1 car premier compris dans la structure DEVIO_SRV_READ)
				// + la taille max des elts de type ARRAY cad :
				// 0 caracteres 
				ulLenRequest = sizeof(DEVIO_SRV_READ) +  ((usNbElt - 1) * sizeof(DEVIO_SRV_OBJECT)) ;

				psSrvRead = (PDEVIO_SRV_READ)DevIOMemAlloc(ulLenRequest) ;

				if(psSrvRead)
				{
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
					psSrvRead->usBlocTypeIO = DEVIO_INPUT ;

					// Nombre d'infos du bloc..
					psSrvRead->usNumberOfData = usNbElt;  

					// Infos de l'équipement
					// on recopie l'adresse issue de la demande
					strcpy(psSrvRead->aucEquipmentAddress,
							pReqEquipmentDiscovery->aucEquipmentAddress);

					// on recopie le call adresse issu de la demande
					strcpy(psSrvRead->aucEquipmentCallAddress,
							pReqEquipmentDiscovery->aucEquipmentCallAddress);

					// on recopie les parametres issus de la demande
					strcpy(psSrvRead->aucEquipmentParameters,
							pReqEquipmentDiscovery->aucEquipmentParameters);

					// Bloc associé aux informations de la requete TRACED
					memset(achAdresse,0,DEVIO_LEN_ADDRESS);
					sprintf(achAdresse,"%s%c%c%d", WIT_ADR_TRACE,CAR_D,CAR_SLASH, pCtxEq->usNumTraceForDiscovery);
					strcpy(psSrvRead->aucBlocAddress, achAdresse);


					// le type 
					psSrvRead->sObject[0].usType = DEVIO_DATA_CHAR;
					// le type IO
					psSrvRead->sObject[0].usTypeIO =  DEVIO_INPUT;

					// on modifie les adresses
					// Etat de la trace
					sprintf(psSrvRead->sObject[0].aucAddress,"%s%c%d", WIT_ADR_TRACE_ETAT,CAR_SLASH, pCtxEq->usNumTraceForDiscovery);
					
					pCtxEq->pRequestForDiscoveryOrFile = psSrvRead;
					
					// on incremente
					pCtxEq->usNumTraceForDiscovery++;
				}

				break;
		
			case CLIPN: 
			case CLIP:
			case EASY: 
				// c'est un CLIP ou un EASY
				// requête TP
				usNbEltRestant = pCtxEq->usNumTraceEnd - pCtxEq->usNumTraceForDiscovery + 1;
				usNbEltMin = (usNbEltRestant < pCtxEq->usNbTraceInReq) ? usNbEltRestant :pCtxEq->usNbTraceInReq ;
				usNbElt = usNbEltMin * 3 ; // nom de la variable + type + libelle


				// allocation complete de la requete
				// DEVIO_SRV_READ + n elt (donc n-1 car premier compris dans la structure DEVIO_SRV_READ)
				// + la taille max des elts de type ARRAY cad :
				// 20 pour nom de la variable
				// 256 caracteres pour libelle
				// pour la taille des elts de type ARRAY il faut donc 256 caracteres
				ulLenRequest = sizeof(DEVIO_SRV_READ) +  ((usNbElt - 1) * sizeof(DEVIO_SRV_OBJECT)) + LEN_LIBELLE*usNbElt;

				psSrvRead = (PDEVIO_SRV_READ)DevIOMemAlloc(ulLenRequest) ;

				if(psSrvRead)
				{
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
					psSrvRead->usBlocTypeIO = DEVIO_INPUT ;

					// Nombre d'infos du bloc..
					psSrvRead->usNumberOfData = usNbElt;  

					// Infos de l'équipement
					// on recopie l'adresse issue de la demande
					strcpy(psSrvRead->aucEquipmentAddress,
							pReqEquipmentDiscovery->aucEquipmentAddress);
			
					// on recopie le call adresse issu de la demande
					strcpy(psSrvRead->aucEquipmentCallAddress,
							pReqEquipmentDiscovery->aucEquipmentCallAddress);

					// on recopie les parametres issus de la demande
					strcpy(psSrvRead->aucEquipmentParameters,
							pReqEquipmentDiscovery->aucEquipmentParameters);

					// Bloc associé aux informations de la requete TP
					strcpy(psSrvRead->aucBlocAddress, WIT_ADR_TP);

					usCmpData = 0;
					ulTailleInitData = sizeof(DEVIO_SRV_READ) +  ((usNbElt - 1) * sizeof(DEVIO_SRV_OBJECT));
					pucDataBuffer = (PCHAR)((PUCHAR)(psSrvRead) + ulTailleInitData) ;
					
					for(usCmp = 0 ; usCmp < usNbEltMin ; usCmp++)
					{
						// le type 
						psSrvRead->sObject[usCmpData].usType = DEVIO_DATA_ARRAY;
						// le type IO
						psSrvRead->sObject[usCmpData].usTypeIO =  DEVIO_INPUT;

						// init du pointeur de donnnee type tableau
						psSrvRead->sObject[usCmpData].sValue.sBuffer.pvData  = pucDataBuffer;

						// la taille max
						psSrvRead->sObject[usCmpData].sValue.sBuffer.usLengthMax = 2*LEN_NAME_VAR; // Doit également accepter la fonction

						// on modifie les adresses
						//memset(psSrvRead->sObject[usCmp].sValue,0,sizeof(_DEVIO_VALUE));
						// nom de la var
						memset(achAdresse,0,DEVIO_LEN_ADDRESS);
						sprintf(achAdresse,"%s%c%d", WIT_ADR_TP_NAME, CAR_SLASH, pCtxEq->usNumTraceForDiscovery);
						strcat(psSrvRead->sObject[usCmpData].aucAddress, achAdresse);
						
						// on incremente le pointeur de donnee type tableau
						pucDataBuffer += psSrvRead->sObject[usCmpData].sValue.sBuffer.usLengthMax ;

						// on passe à l'objet suivant
						usCmpData += 1 ;
						
						// unité ?? // AFAIRE ??


						// le type 
						psSrvRead->sObject[usCmpData].usType = DEVIO_DATA_USHORT;
						// le type IO
						psSrvRead->sObject[usCmpData].usTypeIO =  DEVIO_INPUT;

						// on modifie les adresses
						// type de la trace
						memset(achAdresse,0,DEVIO_LEN_ADDRESS);
						sprintf(achAdresse,"%s%c%d", WIT_ADR_TP_TYPE, CAR_SLASH, pCtxEq->usNumTraceForDiscovery);
						strcat(psSrvRead->sObject[usCmpData].aucAddress, achAdresse);
						
						// on passe à l'objet suivant
						usCmpData += 1 ;
						
						
						// le type 
						psSrvRead->sObject[usCmpData].usType = DEVIO_DATA_ARRAY;
						// le type IO
						psSrvRead->sObject[usCmpData].usTypeIO =  DEVIO_INPUT;

						// init du pointeur de donnnee type tableau
						psSrvRead->sObject[usCmpData].sValue.sBuffer.pvData  = pucDataBuffer;

						// la taille max
						psSrvRead->sObject[usCmpData].sValue.sBuffer.usLengthMax = LEN_LIBELLE;

						// on modifie les adresses
						//memset(psSrvRead->sObject[usCmp].sValue,0,sizeof(_DEVIO_VALUE));
						// libelle de la var
						memset(achAdresse,0,DEVIO_LEN_ADDRESS);
						sprintf(achAdresse,"%s%c%d", WIT_ADR_TP_LIB, CAR_SLASH, pCtxEq->usNumTraceForDiscovery);
						strcat(psSrvRead->sObject[usCmpData].aucAddress, achAdresse);
						
						// on incremente le pointeur de donnee type tableau
						pucDataBuffer += psSrvRead->sObject[usCmpData].sValue.sBuffer.usLengthMax ;

						// on passe à l'objet suivant
						usCmpData += 1 ;
			
						// on incremente le N° trace
						pCtxEq->usNumTraceForDiscovery++;
						
					}
				}
				break;

			default :
				// trace ?? AFAIRE
				usErreur = DEVIO_NOT_SUPPORTED;

				DevIOScreenMsg(DEVIO_SCR_RED,
					   "\n DISCOVERY : ERROR ActEmetDiscoveryTrace for Equipment type (%d,%s)",
						usErreur,
						DevIOStatus2Text(usErreur));


				break;
		}

		if(!usErreur)
		{
			pCtxEq->pRequestForDiscoveryOrFile = psSrvRead;
			
			usErreur = DevioWITEncodeRequest(pCtxEq->pRequestForDiscoveryOrFile,
											DEVIO_RID_READ,
											pCtxEq->abyLPDUSend,
											&(pCtxEq->usLenLPDUSend),
											pCtxEq);
		}
		if(!usErreur)
		{
			//ON place dans la file D'ENVOI

			pCtxEq->usCurrentRetry = 0;

			switch(pCtxEq->usRid)
			{
				case DEVIO_RID_DISCOVERY:
					usErreur = DevioWitChannelSend(pReqEquipmentDiscovery->sHeader.aucChannelInterface,
								pReqEquipmentDiscovery->sHeader.aucChannelAddress,
								pReqEquipmentDiscovery->aucEquipmentCallAddress,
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
						   "\n DISCOVERY : ERROR [%s] fct DevioWitChannelSend return(%d,%s)",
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
				iEvt = EVT_DIS_NOT_OK;
				// on désalloue
				DevIOMemFree((PCHAR)psSrvRead);

			}
		}
		else
		{
			if(sDevioIEWit.bScreen)
				DevIOScreenMsg(DEVIO_SCR_RED,
						   "\n DISCOVERY : ERROR [%s] fct DevioWITEncodeRequest return(%d,%s)",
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
			iEvt = EVT_DIS_NOT_OK;
			
			// on désalloue
			DevIOMemFree((PCHAR)psSrvRead);
		}



	}
	else
	{
		// on a terminé avec la requete Trace/TP pour les Traces 
		DevIOScreenMsg(DEVIO_SCR_BLACK,
			   "\n DISCOVERY : Trace/TP End for ActEmetDiscoveryTrace");

		// on envoie au serveur
		iEvt = EVT_DIS_END;

	}

	

	
	return(iEvt);
}

INT	ActRepDiscoveryTrace(PVOID pvData)
{
INT iEvt = DEVIO_STATEMACHINE_OK;
PDEVIO_EQUIP_WIT pCtxEq;
USHORT usErreur, usTypeRequest;
PDEVIO_SRV_READ		psSrvRead;
PDEVIO_SRV_EQUIPMENT_DISCOVERY		pReqEquipmentDiscovery; 
UCHAR	aucNumTrace[DEVIO_LEN_ADDRESS+1]; // Numero trace
INT		iNumTrace;
BOOL	bTraceExist, bNumRessExist;
USHORT  usLng, usNbElt, y, i;
USHORT	usCmp, usCmpData;
CHAR	pszCodeRequest[DEVIO_LEN_ADDRESS+1];
_DISCOVERY_RECORD_TRACE sDiscoveryRecordTrace;
INT	iNumRessource;

	pCtxEq = (PDEVIO_EQUIP_WIT)	pvData;

	if(sDevioIEWit.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nActRepDiscoveryTrace(%s) ",pCtxEq->achNameStateMachine);
	
	// On traite la réponse

	usErreur = DevioWITDecodeRequest(	pCtxEq->pRequestForDiscoveryOrFile,
										DEVIO_RID_READ,
										pCtxEq->pszLPDUReceive,
										pCtxEq->usLenLPDUReceive,
										pCtxEq);
	if(usErreur)
	{
		if(sDevioIEWit.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,
						   "\nERROR [%s] fct DevioWITDecodeRequest for RepDiscoveryTrace returns(%d,%s)",
							pCtxEq->achNameStateMachine,
							usErreur,
							DevIOStatus2Text(usErreur));
		// réponse Statut :  aucune trace paramétrée dans la plage
		// on positionne l'événement
		iEvt = EVT_DIS_TRACE ;

	}
	else
	{
		// on analyse
		psSrvRead = (PDEVIO_SRV_READ)pCtxEq->pRequestForDiscoveryOrFile ;

		// on détermine le type d'échanges : type lecture RESS, ETAT...
		usErreur = WITGetTypeRequest(pCtxEq->pRequestForDiscoveryOrFile, DEVIO_RID_READ, &usTypeRequest, pszCodeRequest);

		// si pas d'erreur
		if(usErreur == DEVIO_OK)
		{
			switch(usTypeRequest)
			{

			case WIT_REQ_R_TP:
				// réponse à TP pour n traces 
				DevIOScreenMsg(DEVIO_SCR_BLACK,"\n DISCOVERY : WIT Response Request TP for n traces <%s> <%s>",
										psSrvRead->aucEquipmentAddress,
										psSrvRead->aucEquipmentCallAddress) ;

				pReqEquipmentDiscovery = (PDEVIO_SRV_EQUIPMENT_DISCOVERY ) pCtxEq->pRequest;

				// on a des reponses
				// sauvegarde

				usCmpData = 0;
				usNbElt = psSrvRead->usNumberOfData/3;

				for(usCmp = 0 ; usCmp < usNbElt ; usCmp++) //pCtxEq->usNbTraceInReq
				{
					// initialisation
					bTraceExist = FALSE ;
					bNumRessExist = FALSE;
					y = 0;
					memset(aucNumTrace, 0, DEVIO_LEN_ADDRESS);
					memset(&sDiscoveryRecordTrace,0,sizeof(_DISCOVERY_RECORD_TRACE));
						
					// on retrouve le n° de trace dans l'adresse
					usLng = (USHORT)strlen(psSrvRead->sObject[usCmpData].aucAddress);

					for(i=0;i<usLng;i++)
					{
						if((psSrvRead->sObject[usCmpData].aucAddress[i] >= '0')
							&& (psSrvRead->sObject[usCmpData].aucAddress[i] <= '9'))
						{
							aucNumTrace[y] = psSrvRead->sObject[usCmpData].aucAddress[i];
							y++;
						}
					}

					// N° trace
					iNumTrace = atoi(aucNumTrace);

					// Traitement du Nom
					strcpy(sDiscoveryRecordTrace.aucName,psSrvRead->sObject[usCmpData].sValue.sBuffer.pvData );
					//memcpy(sDiscoveryRecordTrace.aucName,psSrvRead->sObject[usCmpData].sValue.sBuffer.pvData,psSrvRead->sObject[usCmpData].sValue.sBuffer.usLength );

					// unité ?? // AFAIRE ??

					// on passe à l'objet suivant
					usCmpData += 1 ;
					// Traitement du type
					if(psSrvRead->sObject[usCmpData].sValue.us == 1) 
					{
						// trace TOR
						sDiscoveryRecordTrace.usType = DEVIO_DATA_BOOL;
						bTraceExist = TRUE;
						// le nom de la variable doit se nommer Br<n° de ressource>
						bNumRessExist = WITExtractNumRess(sDiscoveryRecordTrace.aucName, DISCO_PREFIXE_VARIABLE_RESSOURCE_BOOL, &iNumRessource);

					}
					else if (psSrvRead->sObject[usCmpData].sValue.us == 2)
					{
						// trace Ana => float
						sDiscoveryRecordTrace.usType = DEVIO_DATA_FLOAT;
						bTraceExist = TRUE;
						// le nom de la variable doit se nommer Fr<n° de ressource> 
						bNumRessExist = WITExtractNumRess(sDiscoveryRecordTrace.aucName, DISCO_PREFIXE_VARIABLE_RESSOURCE_FLOAT, &iNumRessource);
						if (!bNumRessExist)
						{
							// éventuellement Wr<n° de ressource>
							bNumRessExist = WITExtractNumRess(sDiscoveryRecordTrace.aucName, DISCO_PREFIXE_VARIABLE_RESSOURCE_MOT, &iNumRessource);
							if (!bNumRessExist)
							{
								// éventuellement Lr<n° de ressource>
								bNumRessExist = WITExtractNumRess(sDiscoveryRecordTrace.aucName, DISCO_PREFIXE_VARIABLE_RESSOURCE_LONG, &iNumRessource);
							}
						}
					}		
					// sauvegarde
					sDiscoveryRecordTrace.iNumRess = iNumRessource;
					
					// on passe à l'objet suivant
					usCmpData += 1 ;
					// Traitement du Libellé
					strcpy(sDiscoveryRecordTrace.aucDescription,psSrvRead->sObject[usCmpData].sValue.sBuffer.pvData );
				
					//JR On peut peut etre faire le lien avec les 2 descriptions si elle sont identiques
					if(!bNumRessExist)
					{
						
						// On peut avoir un Easy qui retourne le nom de la variable tracée (temperature bureau.output)
						if ( !( bNumRessExist = WITExtractNumRessByName(sDiscoveryRecordTrace.aucName,
																		strlen(sDiscoveryRecordTrace.aucName),
																		&iNumRessource,pCtxEq) ) )
						{
							PCHAR pt = strrchr( sDiscoveryRecordTrace.aucName, '.' );
							if ( pt != 0 )
							{
								INT len = pt - sDiscoveryRecordTrace.aucName;
								bNumRessExist = WITExtractNumRessByName(sDiscoveryRecordTrace.aucName,
																		len,&iNumRessource,pCtxEq);
							}
						}
						if(!bNumRessExist)
						{
							// DDM6247	On peut avoir un Easy qui retourne egalament le nom de la variable tracé dans la description 
							bNumRessExist = WITExtractNumRessByName(sDiscoveryRecordTrace.aucDescription,
																		strlen(sDiscoveryRecordTrace.aucDescription),
																		&iNumRessource,pCtxEq);
						}

						// sauvegarde
						sDiscoveryRecordTrace.iNumRess = iNumRessource;
					}
					// on passe à l'objet suivant
					usCmpData += 1 ;

					// on envoie au serveur si la trace existe
					if (bTraceExist)
					{
						// le bloc pour la trace découverte
						WITSendServerBlocT(pCtxEq->HandleEquipementDiscovery, 
											&sDiscoveryRecordTrace,
											pCtxEq->usTypeEqt,
											pCtxEq->bItemOPCRealTime,
											bNumRessExist,
											iNumTrace,
											pCtxEq);

						// on envoie au serveur
						// l' histo pour la trace découverte
						WITSendServerHistoT(pCtxEq->HandleEquipementDiscovery, 
											&sDiscoveryRecordTrace,
											pCtxEq->usTypeEqt,
											pCtxEq->bItemOPCRealTime,
											bNumRessExist,
											iNumTrace,
											pCtxEq);
					}

				}

				// on positionne l'événement
				iEvt = EVT_DIS_TRACE ;

				break;

			case WIT_REQ_R_TRACED:
				
				// réponse à TRACE pour 1 trace
				DevIOScreenMsg(DEVIO_SCR_BLACK,"\n DISCOVERY : WIT Response Request TRACE <%s> <%s>",
										psSrvRead->aucEquipmentAddress,
										psSrvRead->aucEquipmentCallAddress) ;

				pReqEquipmentDiscovery = (PDEVIO_SRV_EQUIPMENT_DISCOVERY ) pCtxEq->pRequest;

				// on a une reponse
				// la trace existe donc
				// sauvegarde
				// on retrouve le n° de trace dans l'adresse

				usLng = (USHORT)strlen(psSrvRead->sObject[0].aucAddress);
				y = 0;
				memset(aucNumTrace, 0, DEVIO_LEN_ADDRESS);
				memset(&sDiscoveryRecordTrace,0,sizeof(_DISCOVERY_RECORD_TRACE));
				
				for(i=0;i<usLng;i++)
				{
					if((psSrvRead->sObject[0].aucAddress[i] >= '0')
						&& (psSrvRead->sObject[0].aucAddress[i] <= '9'))
					{
						aucNumTrace[y] = psSrvRead->sObject[0].aucAddress[i];
						y++;
					}
				}

				// Traitement du Nom par Défaut N° de trace
				strcpy(sDiscoveryRecordTrace.aucName,aucNumTrace );

				// N° trace
				iNumTrace = atoi(aucNumTrace);

				// Traitement du type
				if(iNumTrace <= 16) 
				{
					// trace TOR
					sDiscoveryRecordTrace.usType = DEVIO_DATA_BOOL;

				}
				else 
				{
					// trace Ana => float
					sDiscoveryRecordTrace.usType = DEVIO_DATA_FLOAT;
				}
						
						

				// on envoie au serveur
				// le bloc pour la trace découverte
				WITSendServerBlocT(pCtxEq->HandleEquipementDiscovery, 
											&sDiscoveryRecordTrace,
											pCtxEq->usTypeEqt,
											pCtxEq->bItemOPCRealTime,
											FALSE,
											iNumTrace,
											pCtxEq);

				// on envoie au serveur
				// l' histo pour la trace découverte
				WITSendServerHistoT(pCtxEq->HandleEquipementDiscovery, 
									&sDiscoveryRecordTrace,
									pCtxEq->usTypeEqt,
									pCtxEq->bItemOPCRealTime,
									FALSE,
									iNumTrace,
									pCtxEq);

				// on positionne l'événement
				iEvt = EVT_DIS_TRACE ;
				
				break;

			default:
				usErreur = DEVIO_NOT_SUPPORTED;
				AckRequestWithState(pCtxEq->pRequest,pCtxEq->usRid,usErreur);

				DevIOReqSendL(sDevioIEWit.aucServerName,pCtxEq->usRid,pCtxEq->pRequest,
												pCtxEq->ulLength,pCtxEq->usPriority);
				DevIOScreenReq(DEVIO_RESPONSE, pCtxEq->usRid,pCtxEq->pRequest);
				// on libère le service puisqu'il est acquitté
				DevIOMemFree(pCtxEq->pRequest);

				// on positionne l'événement
				iEvt = EVT_DIS_NOT_OK;

				break;

			}
			// on désalloue la requete de lecture
			DevIOMemFree((PCHAR)psSrvRead);
//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
			pCtxEq->pRequestForDiscoveryOrFile = NULL;



		}
		else
		{
			AckRequestWithState(pCtxEq->pRequest,pCtxEq->usRid,usErreur);

			DevIOReqSendL(sDevioIEWit.aucServerName,pCtxEq->usRid,pCtxEq->pRequest,
											pCtxEq->ulLength,pCtxEq->usPriority);
			DevIOScreenReq(DEVIO_RESPONSE, pCtxEq->usRid,pCtxEq->pRequest);
			// on libère le service puisqu'il est acquitté
			DevIOMemFree(pCtxEq->pRequest);
			// on positionne l'événement
			iEvt = EVT_DIS_NOT_OK;
		}
	}


	return(iEvt);
}

/*
pour - acquitter la réponse au server
	 - envoyer les infos au server si besoin
*/
INT	ActAckDiscovery(PVOID pvData)
{
INT iEvt = DEVIO_STATEMACHINE_OK;
PDEVIO_EQUIP_WIT pCtxEq;
USHORT usErreur = DEVIO_OK;
	

	pCtxEq = (PDEVIO_EQUIP_WIT)	pvData;

	if(sDevioIEWit.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nActAckDiscovery(%s) ",pCtxEq->achNameStateMachine);


	// On envoie au serveur des infos si besoin
	// Bloc J
	usErreur = WITSendServerBlocJ(pCtxEq);

	// Histo J
	usErreur = WITSendServerHistoJ(pCtxEq);

	// Fichier planning
	switch(pCtxEq->usTypeEqt)
	{
		case CLIPN: 
		case CLIP:
		case EASY: 
			// c'est un CLIP ou un easy
			usErreur = WITSendServerPlanning(pCtxEq->HandleEquipementDiscovery);
			break;
	}
	
	// Datation
	usErreur = WITSendServerDatation(pCtxEq->HandleEquipementDiscovery);

	//Fin pour l'éqt
	usErreur = DevIOStopDiscovery(pCtxEq->HandleEquipementDiscovery,DEVIO_OK,0);


	// on désalloue les ressources sauvegardées
	if(pCtxEq->psDiscoveryRessRequest) DevIOMemFree((PCHAR)pCtxEq->psDiscoveryRessRequest);

	// on libère
//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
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

