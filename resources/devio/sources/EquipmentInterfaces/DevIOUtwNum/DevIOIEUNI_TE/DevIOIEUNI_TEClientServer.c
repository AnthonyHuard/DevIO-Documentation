//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 01 69 18 73 00				                  |
//                      Fax:   01 69 07 85 53					              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2004					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------
/******************************************************************************/
/**																		     **/
/** FILE NAME: DEVIOIEUNI_TEClientServer.c			V1.0					 **/	
/**																		     **/
/**   COMMENTS:															     **/
/**																		     **/
/** 
/**																			 
/**		Serveur DevIO 
/**		-------------------------------									     
/**		IE DevIO : DevIOIEUNI_TE.exe
/**		-------------------------------
/**		IEDLL :    DevIOIEDLLUtwMaster.dll ou DevIOIEDLLUtwSlave.dll
/**		-------------------------------
/**		IC DevIO : DevIOICRs232.exe ou DevIOICTapi.exe
/**																		     **/
/**																			 **/
/**		WINDOWS :		DEVIOIEUNI_TE.EXE
/**																		     **/
/**   REFERENCES  :														     **/
/**																		     **/
/** (c) Technilog - Gif Sur Yvette -							2004		 **/
/**--------------------------------------------------------------------------**/																	
/**	Historicals Informations :												 **/
/**	23/08/2004	Création en vue de la laison Maître							 **/
/******************************************************************************/
#define INCL_BASE

#include <windows.h>	      

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>
#include <conio.h>

#include <sys\types.h>
#include <sys\stat.h>
#include <sys/timeb.h>

#include "DevIO.h"
#include "DevIOKit.h"

#include "DevIOIEDLLUtw.h"
#include "DevIOIEDLLUtwMasterSlave.h"
#include "DevIOIEUtwAddress.h"

#include "DevIOIEUniTe.h"


USHORT UTWServiceSendUnsollicitedDevIOOneFileData(USHORT usPriority, 
												   PDEVIO_SRV_FILE psSrvFile, 
												   PSZ pszAddressLookFor,
												   USHORT usTransfertState,
												   USHORT usObjectNumber)
{
USHORT usErreur = DEVIO_OK;
DEVIO_SRV_FILE sDevioUnsolDataFile;

   memset(&sDevioUnsolDataFile, 0, sizeof(DEVIO_SRV_FILE));

   //sDevioUnsolDataFile.sObject->usState = psSrvFile->sObject[usObjectNumber].usState;
   sDevioUnsolDataFile.sObject[0] = psSrvFile->sObject[usObjectNumber];
   sDevioUnsolDataFile.hHandle = psSrvFile->hHandle;
   sDevioUnsolDataFile.usNumberOfData = 1;
   sDevioUnsolDataFile.sTime = psSrvFile->sTime;

   strcpy(sDevioUnsolDataFile.aucBlocAddress, psSrvFile->aucBlocAddress);
   strcpy(sDevioUnsolDataFile.aucEquipmentAddress, psSrvFile->aucEquipmentAddress);
   strcpy(sDevioUnsolDataFile.aucFileAddress, psSrvFile->aucFileAddress);
   strcpy(sDevioUnsolDataFile.aucFileParameters, psSrvFile->aucFileParameters);
   sDevioUnsolDataFile.sFile = psSrvFile->sFile;
   sDevioUnsolDataFile.sHeader = psSrvFile->sHeader;
   sDevioUnsolDataFile.hEquipmentHandle = psSrvFile->hEquipmentHandle;  
   sDevioUnsolDataFile.usTypeIO = psSrvFile->usTypeIO;

   usErreur = DevIOReqSend(sUTW.aucServerName, DEVIO_RID_UNSOLLICITED_FILE,
						    &sDevioUnsolDataFile,sizeof(DEVIO_SRV_FILE), usPriority);
  
return usErreur;  
}


USHORT UTWServiceSendUnsollicitedDevIOAllFileData(USHORT usLength, USHORT usPriority,
												  PDEVIO_SRV_FILE psSrvFile,
												  USHORT usState)
{
USHORT usErreur = DEVIO_OK;
USHORT usTypeAccess;

	// Attention ce service etait synchrone ou asynchrone. dans le cas d'un non sollicité, le service
	// est toujours asynchrone car il n'influence pas la fonction DevioFile de l'appli
	usTypeAccess = psSrvFile->sHeader.usAcces ;

	psSrvFile->sHeader.usAcces = DEVIO_ASYNCHRONE ;

	// dump écran de la requête
	DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_FILE,(PDEVIO_SRV_HEADER)psSrvFile);
	// acquittement du service 
	usErreur = DevIOReqSend(sUTW.aucServerName,DEVIO_RID_UNSOLLICITED_FILE , psSrvFile, 
							usLength, usPriority);
	
	// on ne libère pas le service pour l'instant !!!!
	psSrvFile->sHeader.usAcces = usTypeAccess;

return(usErreur);
}

USHORT UTWServiceAcqAndFreeDevIOAllData(USHORT usRid, USHORT usLength, USHORT usPriority,
								 PDEVIO_SRV_HEADER psSrvHeader, USHORT usState)
{
USHORT usCmp = 0;
USHORT usErreur = DEVIO_OK;
struct _timeb sTimePtr ;
PDEVIO_SRV_READWRITE pWriteReadData ;
PDEVIO_SRV_FILE pSrvFile;

	// on positionne l'ensemble des variables de la demande en etat erreur
	psSrvHeader->sStatus.usEquipment = usState;

	switch(usRid)
		{
		case DEVIO_RID_READ:
		case DEVIO_RID_WRITE:
			
			pWriteReadData = (PDEVIO_SRV_READWRITE)psSrvHeader ;

			for(usCmp = 0 ; usCmp < pWriteReadData->usNumberOfData ; usCmp++)
			{
				// état dans les variables à défaut.
				pWriteReadData->sObject[usCmp].usState = usState;
				// datation.
				_ftime( &sTimePtr );
				pWriteReadData->sObject[usCmp].sTime.ulTimeT = (ULONG)sTimePtr.time ;
				pWriteReadData->sObject[usCmp].sTime.usMs = sTimePtr.millitm;

			}
			break;
		case DEVIO_RID_FILE:
			pSrvFile = (PDEVIO_SRV_FILE)psSrvHeader ;

			// etat du fichier
			pSrvFile->usState =  usState ;

			// etats des variales associées.
			for(usCmp = 0 ; usCmp < pSrvFile->usNumberOfData ; usCmp++)
			{
				// état dans les variables à défaut.
				pSrvFile->sObject[usCmp].usState = usState;
				// datation.
				_ftime( &sTimePtr );
				pSrvFile->sObject[usCmp].sTime.ulTimeT = (ULONG)sTimePtr.time ;
				pSrvFile->sObject[usCmp].sTime.usMs = sTimePtr.millitm;

			}

			// libération du fichier... en transfert unique par équipement...
			UTWUnregisterFileInProcess(
				pSrvFile->sHeader.aucChannelInterface, 
				pSrvFile->sHeader.aucChannelAddress, 
				pSrvFile->aucEquipmentAddress);


			// TRANSFER EN COURS = Faux
			UTWSetValueIntInBlocFile(pSrvFile,UTW_PREFIXE_ADR_IN_PROCESS,FALSE,
											usState,NULL);			

			break;
		}

	// dump écran de la requête
	DevIOScreenReq(DEVIO_RESPONSE, usRid,psSrvHeader);
	// acquittement du service 
	usErreur = DevIOReqSend(sUTW.aucServerName, usRid, psSrvHeader, usLength, usPriority);
	// on libère le service puisqu'il est acquitté
	DevIOMemFree((PVOID)psSrvHeader);

return (usErreur);
}

USHORT UTWServiceAcqAndFreeDevIO(USHORT usRid, USHORT usLength, USHORT usPriority,
								 PDEVIO_SRV_HEADER psSrvHeader)
{
USHORT usCmp = 0;
USHORT usErreur = DEVIO_OK;
struct _timeb sTimePtr ;
PDEVIO_SRV_READWRITE pWriteReadData ;
PDEVIO_SRV_FILE pSrvFile;

	psSrvHeader->sStatus.usEquipment = DEVIO_OK;

	switch(usRid)
		{
		case DEVIO_RID_READ:
		case DEVIO_RID_WRITE:
			
			pWriteReadData = (PDEVIO_SRV_READWRITE)psSrvHeader ;

			for(usCmp = 0 ; usCmp < pWriteReadData->usNumberOfData ; usCmp++)
			{
				pWriteReadData->sObject[usCmp].usState = DEVIO_OK;
				// datation.
				_ftime( &sTimePtr );
				pWriteReadData->sObject[usCmp].sTime.ulTimeT = (ULONG)sTimePtr.time ;
				pWriteReadData->sObject[usCmp].sTime.usMs = sTimePtr.millitm;

			}
			break;
		case DEVIO_RID_FILE:
			pSrvFile = (PDEVIO_SRV_FILE)psSrvHeader ;

			// etat du fichier
			pSrvFile->usState =  DEVIO_OK;

			// etats des variales associées.
			for(usCmp = 0 ; usCmp < pSrvFile->usNumberOfData ; usCmp++)
			{
				pSrvFile->sObject[usCmp].usState = DEVIO_OK;
				// datation.
				_ftime( &sTimePtr );
				pSrvFile->sObject[usCmp].sTime.ulTimeT = (ULONG)sTimePtr.time ;
				pSrvFile->sObject[usCmp].sTime.usMs = sTimePtr.millitm;

			}
			break;
		}

	
	// dump écran de la requête
	DevIOScreenReq(DEVIO_RESPONSE, usRid,psSrvHeader);
	// acquittement du service 
	usErreur = DevIOReqSend(sUTW.aucServerName, usRid, psSrvHeader, usLength, usPriority);
	// on libère le service puisqu'il est acquitté
	DevIOMemFree((PVOID)psSrvHeader);

return (usErreur);
}

USHORT UTWServiceDevIOSetStateAllData(USHORT usRid, USHORT usLength, USHORT usPriority,
								 PDEVIO_SRV_HEADER psSrvHeader, USHORT usState)
{
USHORT usCmp = 0;
USHORT usErreur = DEVIO_OK;
struct _timeb sTimePtr ;
PDEVIO_SRV_READWRITE pWriteReadData ;
PDEVIO_SRV_FILE pSrvFile;

	switch(usRid)
		{
		case DEVIO_RID_READ:
		case DEVIO_RID_WRITE:
			
			pWriteReadData = (PDEVIO_SRV_READWRITE)psSrvHeader ;

			for(usCmp = 0 ; usCmp < pWriteReadData->usNumberOfData ; usCmp++)
			{
				// datation.
				_ftime( &sTimePtr );
				pWriteReadData->sObject[usCmp].sTime.ulTimeT = (ULONG)sTimePtr.time ;
				pWriteReadData->sObject[usCmp].sTime.usMs = sTimePtr.millitm;
				pWriteReadData->sObject[usCmp].usState = usState ;

			}
			break;
		case DEVIO_RID_FILE:
			pSrvFile = (PDEVIO_SRV_FILE)psSrvHeader ;

			// etats des variales associées.
			for(usCmp = 0 ; usCmp < pSrvFile->usNumberOfData ; usCmp++)
			{
				// datation.
				_ftime( &sTimePtr );
				pSrvFile->sObject[usCmp].sTime.ulTimeT = (ULONG)sTimePtr.time ;
				pSrvFile->sObject[usCmp].sTime.usMs = sTimePtr.millitm;
				pSrvFile->sObject[usCmp].usState = usState ;
			}
			break;
		}

return (usErreur);
}

//
// Traitement des demandes de lectures dans un serveur interne à l'IE, allimenté par les 
//	 requêtes d'écritures du réseau UTW ou les écritures par routage DevIO.
//
USHORT UTWDevIoReadDataDansServerInterne(USHORT usRid, USHORT usLength, USHORT usPriority,
										 PDEVIO_SRV_READ psSrvReadData)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED;

return(usErreur);
}

//
// Traitement des demandes d'écritures dans un serveur interne à l'IE : 
// le réseau UTW peut consulter les données via des lectures
//
USHORT UTWDevIoWriteDataDansServerInterne(USHORT usRid, USHORT usLength, USHORT usPriority,
										 PDEVIO_SRV_WRITE psSrvWriteData)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED;

return(usErreur);
}


//
// On obtient les infos sur le PDU reçu à traiter en fonction de son code et de sa catégorie de requête.
//
USHORT UTWCodeCategorie2InfosPDU(USHORT usCodeRequete, USHORT usCatagorieRequete, PUTWPDU pPDUInfo)
{
USHORT usErreur = DEVIO_BAD_CONFIG;
USHORT usCmpRequete = 0;

	while(UtwInfoPDU[usCmpRequete].pFunction != NULL)
	{
		if(UtwInfoPDU[usCmpRequete].byCodeRequete ==  usCodeRequete)
		{
			*pPDUInfo = UtwInfoPDU[usCmpRequete];
			usErreur = DEVIO_OK ;
			break;
		}

		// suivante de ces dames...
		usCmpRequete += 1 ;
	}

return(usErreur);
}

// les adresses en configuration sont de type <Prefixe>[<AdresseObjectDansStation>]
// on obtient les infos sur le PDU à créer en fonction de la configuration des PDU.
//
USHORT UTWAddress2InfosPDU(USHORT usService,PSZ pszAddress,PSZ pszParameters,
						   PDEVIO_SRV_READWRITE pSrvReadWrite,
						   PUTWPDU pPDUInfo,
						   PUSHORT pusAddressObjectMin,PUSHORT pusAddressObjectMax)
{
USHORT usErreur = DEVIO_BAD_CONFIG;
USHORT usCmpRequete = 0;
PSZ pszPrefixeAddress;

	*pusAddressObjectMin =  *pusAddressObjectMax = 0 ;

	while(UtwInfoPDU[usCmpRequete].pFunction != NULL)
	{
		// trouver la ou les requêtes adressées comme précisé dans la demande
		pszPrefixeAddress = strstr(pszAddress,UtwInfoPDU[usCmpRequete].pszAdrDevIO);

		// on recherche les infos sur le PDU à créer et la fonction de traitement associée
		if((pszPrefixeAddress != NULL) && 
			( (UtwInfoPDU[usCmpRequete].byAcces == (BYTE)usService) || 
			(UtwInfoPDU[usCmpRequete].byAcces == UTW_REQ_RW) ) )

		{

			// c'est notre requête
			// prendre l'adresse  de l'objet dans l'équipement
			usErreur = DEVIO_OK ;

/*
			usErreur = UTWGetAddressObject(usService,pszAddress,pszParameters,
										 pSrvReadWrite,
										 pusAddressObjectMin,pusAddressObjectMax);

*/

			*pPDUInfo = UtwInfoPDU[usCmpRequete] ;
			break;
		}

		// suivante de ces dames...
		usCmpRequete += 1 ;
	}

return(usErreur);
}

//
// traitement des PDU reçus sur les couches basses UTW maître o esclave
//










//
// Traitement des demandes de lectures issues de DevIO
//
USHORT UTWDevIoReadWriteDataDansServerExterne(USHORT usRid, USHORT usLength, USHORT usPriority,
											  PDEVIO_SRV_READWRITE psSrvData) 
{
USHORT usErreur = DEVIO_NOT_SUPPORTED;
UTWPDU sPDUInfo;
USHORT usAddressObjectMin,usAddressObjectMax;	// adresses dans l'équipement
DEVIOIEDLLSENDRECEIVE  sSend;
USHORT usUTWService;

	if(psSrvData->sHeader.sPassport.ulNumBloc == DEVIO_UNSIGNIFIANT )
	{
		// données non en bloc..

		usUTWService = (usRid == DEVIO_RID_READ ) ? UTW_REQ_R : UTW_REQ_W ;
		// Recherche  de la fonction associée au traitement, du code requète, code d'erreur...
		// parmi les services supportant les blocs, tolérant cette catégorie de demandeur
		usErreur = UTWAddress2InfosPDU(usUTWService,
										psSrvData->sObject[0].aucAddress,
										psSrvData->sObject[0].aucParameters,
										psSrvData,
										&sPDUInfo,
										&usAddressObjectMin,
										&usAddressObjectMax);
	}
	else
	{
		usUTWService = (usRid == DEVIO_RID_READ ) ? UTW_REQ_BR : UTW_REQ_BW ;
		// Recherche  de la fonction associée au traitement, du code requète, code d'erreur...
		// parmi les services supportant les blocs, tolérant cette catégorie de demandeur
		usErreur = UTWAddress2InfosPDU(usUTWService,
										psSrvData->aucBlocAddress,
										psSrvData->aucBlocParameters,
										psSrvData,
										&sPDUInfo,
										&usAddressObjectMin,
										&usAddressObjectMax);
	}


	if(!usErreur)
	{
		memset( &sSend, 0, sizeof sSend );

		// INformation pour la couche inférieure LIAISON RESEAU UNITELWAY
		strcpy(sSend.aucEquipmentCallAddress,psSrvData->aucEquipmentCallAddress);
		strcpy(sSend.aucEquipmentAddress,psSrvData->aucEquipmentAddress);
		strcpy(sSend.aucEquipmentParameters,psSrvData->aucEquipmentParameters);
		strcpy(sSend.aucChannelInterface,psSrvData->sHeader.aucChannelInterface);
		strcpy(sSend.aucChannelAddress,psSrvData->sHeader.aucChannelAddress);
		// pas encore traité par la couche
		sSend.bProcess = FALSE;
		sSend.pNext = NULL; // pour être propre sur soi...
		// Pour association des questions DEVIO au réponse acquiitées à DEVIO
		sSend.psServerDevIORequest = (PDEVIO_SRV_HEADER)psSrvData;
		sSend.byCodeRequete = sPDUInfo.byCodeRequete ;
		sSend.usRid = usRid;
		sSend.usLength = usLength ;
		sSend.usPriority = usPriority;

		// mise à zéro par défaut
		memset(sSend.aucPDU,0,sizeof(sSend.aucPDU));

		sSend.aucPDU[UTW_PDU_OFFSET_REQUETE]	= sPDUInfo.byCodeRequete ;
			// catégorie prise par l'IE. par défaut APPLICATION_EXTERNE (superviseur)
		// modifiable par les arguments de l'IE
		sSend.aucPDU[UTW_PDU_OFFSET_CATEGORIE] = sUTW.byCategorie;		

		sSend.usPDULen = 0 ;
		sSend.bResponse = FALSE ; //  n'est pas une réponse à une question issue du réseau..

		// ce ne sont pas les données non sollicitées => une réponse va être associées
		sSend.byIdQuestionReponse = UTWGetIdQuestion(psSrvData->aucEquipmentAddress);

		if(sPDUInfo.byCodeRequete != UTW_REQ_DNS)
		{
			sSend.bDNS = FALSE ;
		}
		else
		{
			// Donnes non sollicitée => pas de réponse au niveau UNI-TE.
			sSend.bDNS = TRUE ;
		}

		// on appelle la fonction de traitement associée à la demande
		//  Cette dernière a été trouvée en fonction des adresses de configuration et des
		// type d'accès READ, WRITE, BLOC ou non, FICHIER
		// LA fonction encode les DATA du PDU
		usErreur = ((PUTWFCTREQUETE)(sPDUInfo.pFunction))("",
							UTW_DEVIO_QUERY,
							usRid, usLength, usPriority,
						    sPDUInfo,
						    (PDEVIO_SRV_HEADER)psSrvData,
						    &(sSend.aucPDU[UTW_PDU_OFFSET_DATA_QUERY]),
						    &sSend.usPDULen, // attention seule la longeur des <data> est retournée
						    usAddressObjectMin,
						    usAddressObjectMax);

		// Attention, la fonction si dessous à peut être réalisé l'émission
		// en changement de code requête (exemple : RELEASE => LIBERE, START => STOP
		// car certaine INFO BOOLENNE Sont en FlipFlop sur deux requêtes...
		// dans ce cas la fonction retourne DEVIO_BUSY.. et il ne faut rien faire..

		if(!usErreur)
		{
			sSend.usPDULen += 2 ; // pour le code requête et la catégorie.

			// emettre la requête à la couche inférieure
			usErreur = sUTW.UTWSend(&sSend);
		}

		if((usErreur) && (usErreur != DEVIO_BUSY) )
		{
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Query echec %s !",DevIOStatus2Text(usErreur));

			// traitement impossible en fonction des READ / WRITE et adresses précisées.
			// les états des données sont positionnés en fonction de l'erreur.
			// le Status de l'équipement est positionné.
			usErreur = UTWServiceAcqAndFreeDevIOAllData(usRid,usLength,usPriority,
												(PDEVIO_SRV_HEADER)psSrvData,usErreur);
		}
	}
	else
	{
		// traitement impossible en fonction des READ / WRITE et adresses précisées.
		// tous les états des données sont positionnés en fonction de l'erreur.
		usErreur = UTWServiceAcqAndFreeDevIOAllData(usRid,usLength,usPriority,
											(PDEVIO_SRV_HEADER)psSrvData,usErreur);
	}

return(usErreur);
}


//
// Traitement des demandes de lectures de données issues de DevIO
//

USHORT UTWDevIoReadData(USHORT usRid, USHORT usLength, USHORT usPriority,
						PDEVIO_SRV_READ psSrvReadData) 
{
USHORT usErreur = DEVIO_OK;


	if(strstr(psSrvReadData->aucEquipmentParameters,UTW_PREFIXE_PARAMETER_SERVER))
	{
		// C'est une lecture dans un équipement interne à l'IE, de type SERVEUR UNI-TE
		usErreur = UTWDevIoReadDataDansServerInterne(usRid,usLength,usPriority,
													 psSrvReadData);
	}
	else
	{
		// C'est une lecture dans un équipement sur le réseau, de type SERVEUR UNI-TE.
		usErreur = UTWDevIoReadWriteDataDansServerExterne(usRid,usLength,usPriority,
														  psSrvReadData);
	}

return(usErreur);
}


USHORT UTWDevIoWriteData(USHORT usRid, USHORT usLength, USHORT usPriority,
						PDEVIO_SRV_READ psSrvReadData) 
{
USHORT usErreur = DEVIO_OK;

	if(strstr(psSrvReadData->aucEquipmentParameters,UTW_PREFIXE_PARAMETER_SERVER))
	{
		// C'est une lecture dans un équipement interne à l'IE, de type SERVEUR UNI-TE
		usErreur = UTWDevIoWriteDataDansServerInterne(usRid,usLength,usPriority,
													 psSrvReadData);
	}
	else
	{
		// C'est une lecture dans un équipement sur le réseau, de type SERVEUR UNI-TE.
		usErreur = UTWDevIoReadWriteDataDansServerExterne(usRid,usLength,usPriority,
														  psSrvReadData);
	}

return(usErreur);
}

USHORT UTWDevIoProcessReqFile(USHORT usRid, USHORT usLength, USHORT usPriority,
								PDEVIO_SRV_FILE psSrvFile,
								UTWPDU sPDUInfo) 

{
DEVIOIEDLLSENDRECEIVE  sSend;
USHORT usErreur;

	memset( &sSend, 0, sizeof sSend );

	// INformation pour la couche inférieure LIAISON RESEAU UNITELWAY
	strcpy(sSend.aucEquipmentCallAddress,psSrvFile->aucEquipmentCallAddress);
	strcpy(sSend.aucEquipmentAddress,psSrvFile->aucEquipmentAddress);
	strcpy(sSend.aucEquipmentParameters,psSrvFile->aucEquipmentParameters);
	strcpy(sSend.aucChannelInterface,psSrvFile->sHeader.aucChannelInterface);
	strcpy(sSend.aucChannelAddress,psSrvFile->sHeader.aucChannelAddress);

	// pas encore traité par la couche
	sSend.bProcess = FALSE;
	sSend.pNext = NULL; // pour être propre sur soi...
	// Pour association des questions DEVIO au réponse acquiitées à DEVIO
	sSend.psServerDevIORequest = (PDEVIO_SRV_HEADER)psSrvFile;
	sSend.byIdQuestionReponse = UTWGetIdQuestion(psSrvFile->aucEquipmentAddress);
	sSend.bDNS = FALSE ;
	sSend.byCodeRequete = sPDUInfo.byCodeRequete ;
	sSend.usRid = usRid;
	sSend.usLength = usLength ;
	sSend.usPriority = usPriority;

	// mise à zéro par défaut
	memset(sSend.aucPDU,0,sizeof(sSend.aucPDU));

	sSend.aucPDU[UTW_PDU_OFFSET_REQUETE]	= sPDUInfo.byCodeRequete ;
		// catégorie prise par l'IE. par défaut APPLICATION_EXTERNE (superviseur)
	// modifiable par les arguments de l'IE
	sSend.aucPDU[UTW_PDU_OFFSET_CATEGORIE] = sUTW.byCategorie;		

	sSend.usPDULen = 0 ;
	// on appelle la fonction de traitement associée à la demande
	//  Cette dernière a été trouvée en fonction des adresses de configuration et des
	// type d'accès READ, WRITE, BLOC ou non, FICHIER
	// LA fonction encode les DATA du PDU
	usErreur = ((PUTWFCTREQUETE)(sPDUInfo.pFunction))("",
						UTW_DEVIO_QUERY,
						usRid, usLength, usPriority,
						sPDUInfo,
						(PDEVIO_SRV_HEADER)psSrvFile,
						&(sSend.aucPDU[UTW_PDU_OFFSET_DATA_QUERY]),
						&sSend.usPDULen, // attention seule la longeur des <data> est retournée
						0,	// Adresses Min Max nulles.. non significatives
						0);

	if(!usErreur)
	{
		sSend.bResponse = FALSE ; //  n'est pas une réponse à une question issue du réseau..
		sSend.usPDULen += 2 ; // pour le code requête et la catégorie.

		// emettre la requête à la couche inférieure
		usErreur = sUTW.UTWSend(&sSend);
	}

	if(usErreur)
	{
		// traitement impossible en fonction des READ / WRITE et adresses précisées.
		// les états des données sont positionnés en fonction de l'erreur.
		// le Status de l'équipement est positionné.
		DevIOScreenMsg(DEVIO_SCR_RED,"\n File Query echec %s !",
							DevIOStatus2Text(usErreur));

		UTWServiceAcqAndFreeDevIOAllData(usRid, usLength,usPriority,
														(PDEVIO_SRV_HEADER)psSrvFile,usErreur);
	}

return(usErreur);
}




//
// Traitement des demandes de traitement fichier de données issues de DevIO
//

USHORT UTWDevIoFile(USHORT usRid, USHORT usLength, USHORT usPriority,
						PDEVIO_SRV_FILE psSrvFile) 
{
USHORT usErreur = DEVIO_OK;
UTWPDU sPDUInfo;
PDEVIO_SRV_FILE psSrvFileLoad;

	if(strstr(psSrvFile->aucEquipmentParameters,UTW_PREFIXE_PARAMETER_SERVER))
	{
		// C'est un traitement dans un équipement interne à l'IE, de type SERVEUR UNI-TE
	}
	else
	{
		// c'est un traitement vis a vis d'un équipement externe sur le réseau	

		switch(psSrvFile->sFile.usIoCtrl)
		{
		case DEVIO_LOAD:
			{
				// chargement de fichier
				// obtenir les infos sur la requêtes de téléchargement de segments
				usErreur = UTWCodeCategorie2InfosPDU(UTW_REQ_LOAD_START, //code req transfert segment
													sUTW.byCategorie, 
													&sPDUInfo);
			}
			break;
		case DEVIO_UNLOAD:
			{
			// déchargement de fichier
			usErreur = UTWCodeCategorie2InfosPDU(UTW_REQ_UNLOAD_START, 
													sUTW.byCategorie, 
													&sPDUInfo);

			}
			break;
		case DEVIO_DEL:
			{
			// destruction d'un fichier
			usErreur = UTWCodeCategorie2InfosPDU(UTW_REQ_DEL, 
													sUTW.byCategorie, 
													&sPDUInfo);

			}
			break;
		case DEVIO_ABORT:
			/*{
			// suspendre le fichier en cours de transfert
			usErreur =	UTWUnregisterFileInProcess(
				psSrvFile->sHeader.aucChannelInterface,
				psSrvFile->sHeader.aucChannelAddress,
				psSrvFile->aucEquipmentAddress);
			}*/
			break;
		case DEVIO_DIR:
			{
			// catalogue - liste des fichiers
			usErreur = UTWCodeCategorie2InfosPDU(UTW_REQ_DIR_START,
													sUTW.byCategorie, 
													&sPDUInfo);

			}
			break;

		default:
			{
			// traitement impossible en fonction de IOCTRL précisés ou de la configuration adoptée.
			// les états des données sont positionnés en fonction de l'erreur.
			// le Status de l'équipement est positionné.
			DevIOScreenMsg(DEVIO_SCR_RED,"illegal file command for %s %s %s %s %u",
										psSrvFile->sHeader.aucChannelInterface,
										psSrvFile->sHeader.aucChannelAddress,
										psSrvFile->aucEquipmentAddress,
										psSrvFile->sFile.aucDirFileSource,
										psSrvFile->sFile.usIoCtrl);

			usErreur = DEVIO_ILLEGAL;
			}
			break;
		}

		
		// Attention l'ABORT est local : il est traiter dans le cycle de 
		// chargement
		if(!usErreur && (psSrvFile->sFile.usIoCtrl != DEVIO_ABORT) )
		{
			// on y va pour la requête de départ du service
			UTWDevIoProcessReqFile(usRid,usLength,usPriority,psSrvFile,sPDUInfo) ;
		}
		else if (psSrvFile->sFile.usIoCtrl == DEVIO_ABORT)
		{
			DevIOScreenMsg(DEVIO_SCR_BLUE,"Abort for %s %s %s %s !!...",
										psSrvFile->sHeader.aucChannelInterface,
										psSrvFile->sHeader.aucChannelAddress,
										psSrvFile->aucEquipmentAddress,
										psSrvFile->sFile.aucDirFileSource);

			//
			/*UTWServiceAcqAndFreeDevIOAllData(usRid, usLength,usPriority,
									(PDEVIO_SRV_HEADER)psSrvFile,usErreur);*/
			if ( UTWFileIsInProcess(
								psSrvFile->sHeader.aucChannelInterface,
								psSrvFile->sHeader.aucChannelAddress,
								psSrvFile->aucEquipmentAddress,
								&psSrvFileLoad) )
			{
				psSrvFileLoad->sFile.ulSize = 0xFFFFFFFF;
			}
			// dump écran de la requête
			DevIOScreenReq(DEVIO_RESPONSE, usRid,psSrvFile);
			// acquittement du service 
			usErreur = DevIOReqSend(sUTW.aucServerName, usRid, psSrvFile, usLength, usPriority);
			// on libère le service puisqu'il est acquitté
			DevIOMemFree((PVOID)psSrvFile);

		}
		else
		{
			// Bizarre, vous avez dit bizarre, comme c'est étrange...
			// un IOCTL inconnu ?
			UTWServiceAcqAndFreeDevIOAllData(usRid, usLength,usPriority,
										(PDEVIO_SRV_HEADER)psSrvFile,DEVIO_NOT_SUPPORTED);
		}
	}

return(usErreur);
}


// 
// Fonction de traitement des PDU reçus sur la laison maitre ou esclave.

USHORT UTWPDUReceive(PDEVIOIEDLLSENDRECEIVE psReceive)
{
UTWPDU sPDUInfo;
USHORT usErreur;
USHORT usCmp;

	// on a reçu un PDU :
	// c'est soit un PDU de réponse à l'une de nos questions,
	// ou soit un PDU de question..

	// on retrouve les infos sur le PDU concerné
	// soit le PDU est un PDU de réponse à une quesion, soit un PDU de question
	//le PDU de réponse ne contient pas le code catégorie: ce dernier est dans le contexte
	if(psReceive->usRid != DEVIO_RID_UNSOLLICITED_READ)
	{
		// C'est une réponse à l'une de nos question (READ ou WRITE ou FILE ), car il y a un service
		// de DEVIO associé (On est CLIENT) dans le usRid autre que non SOLLICITE
		// c'est une réponse => (READ ou WRITE) => le code Requête n'y est pas
		//
		// <code réponse><data>
		usErreur = UTWCodeCategorie2InfosPDU(psReceive->byCodeRequete,
										 psReceive->aucPDU[UTW_PDU_OFFSET_CATEGORIE],  
										&sPDUInfo);
	}
	else
	{
		// C'est une question d'un équipement : on est SERVER :
		// c'est une question => le code requête y est ainsi que la catégorie
		usErreur = UTWCodeCategorie2InfosPDU(psReceive->aucPDU[UTW_PDU_OFFSET_REQUETE],
										 psReceive->aucPDU[UTW_PDU_OFFSET_CATEGORIE],  
										&sPDUInfo);
	}

	if(!usErreur)
	{
		// Dump de la requête reçue.
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nReceive from %s Code 0x%x Ack=0x%x ; PDU Size %u ",
								psReceive->aucEquipmentAddress,
								sPDUInfo.byCodeRequete,
								psReceive->aucPDU[UTW_PDU_OFFSET_CODE_RESPONSE],
								psReceive->usPDULen);

		UTWPDUDump(psReceive->aucPDU,psReceive->usPDULen);

		if(psReceive->usRid != DEVIO_RID_UNSOLLICITED_READ)
		{
			// C'est une réponse à l'une de nos question (READ ou WRITE ou FILE ), car il y a un service
			// de DEVIO associé (On est CLIENT) dans le usRid autre que non SOLLICITE
			//
			// le status de communication issu de la couche inférieure maître ou esclave est-il
			// positif (question traitée, donc réponse correcte de l'équipement) 
			// ou négatif (question non taitée donc pas de réponse).
			if(psReceive->psServerDevIORequest->sStatus.usEquipment == DEVIO_OK)
			{
				// c'est une réponse qui a été reçue => on a un PDU de réponse à traiter 
				
				// Attention : le code de réponse peut être positif ou négatif 
				// on passe le <CODE REPONSE> et les <DATAS Eventuelles>
			
				// la longeur exprime la longueur des champs <CODE REPONSE> et<DATA>
				psReceive->usPDULen -= UTW_PDU_OFFSET_CODE_RESPONSE;

				usErreur = ((PUTWFCTREQUETE)(sPDUInfo.pFunction))("",
						UTW_NET_RESPONSE,
						psReceive->usRid,psReceive->usLength,psReceive->usPriority,
						sPDUInfo,
						(PDEVIO_SRV_HEADER)psReceive->psServerDevIORequest,
						// le PDU pointe sur la requête QUESTION et en rtour, pointe sur la requête
						// RESPONSE..
						&(psReceive->aucPDU[UTW_PDU_OFFSET_CODE_RESPONSE]),
						// attention seule la longeur des <data_qeustion> est fournie en entrée
						// et fournie en sortie <data_response>
						&psReceive->usPDULen, 
						0,0);

				// l'erreur est OK en sortie si l'on a su traiter le PDU (il peut y
				// avoir des données avec un état autre que OK...si le code réponse est négatif mais
				// que l'équipement comunique néanmoins des infos utiles à l'erreur
			}
			else
			{
				// pour positionner en retour dans l'acq devio..
				usErreur = psReceive->psServerDevIORequest->sStatus.usEquipment ;
			}
			
			// SI l'erreur est BUSY, c'est que le traitement est en cours de poursuite (exemple 
			// transfert de fichier sur plusieurs PDU... avant d'acquitter DEVIO
			if(usErreur && (usErreur != DEVIO_BUSY))
			{
				DevIOScreenMsg(DEVIO_SCR_RED,"\n Response echec %s !",
								DevIOStatus2Text(psReceive->psServerDevIORequest->sStatus.usEquipment));

				// une erreur en réception de la réponse ou en traitement de la réponse =>
				// toutes les données sont douteuses : etat positionnés pour toutes
				UTWServiceAcqAndFreeDevIOAllData(psReceive->usRid,
										psReceive->usLength, 
										psReceive->usPriority,
										psReceive->psServerDevIORequest,
										usErreur);
			}
			else if(!usErreur)
			{
				// pas d'erreur dans le traitement de la réponse, qui est finale (PAS BUSY)
				// => les états des données
				// ont été positionnés durant l'analyse du PDU => on transmet la réponse sans rien 
				// compléter.
				// un retour BUSY signifie que la demande DEVIO n'est pas finalisée ! exemple les
				// transfer de fichier qui se termine après N PDU échangés !!!
				UTWServiceAcqAndFreeDevIO(psReceive->usRid,
										psReceive->usLength, 
										psReceive->usPriority,
										psReceive->psServerDevIORequest);
			}

		}
		else
		{
			// C'est une question NON SOLLICITE d'un équipement : on est SERVER :
			// on ne communique pas le code requête et la catégorie : uniquement les données 
			// => LEN - UTW_PDU_OFFSET_DATA_QUERY
			psReceive->usPDULen -= UTW_PDU_OFFSET_DATA_QUERY;

			usErreur = ((PUTWFCTREQUETE)(sPDUInfo.pFunction))(psReceive->aucEquipmentAddress,
						UTW_NET_QUERY,
						psReceive->usRid,psReceive->usLength,psReceive->usPriority,
						sPDUInfo,
						(PDEVIO_SRV_HEADER)psReceive->psServerDevIORequest,
						// le PDU pointe sur la requête QUESTION et en rtour, pointe sur la requête
						// RESPONSE..
						&(psReceive->aucPDU[UTW_PDU_OFFSET_DATA_QUERY]),
						// attention seule la longeur des <data_qeustion> est fournie en entrée
						// et fournie en sortie <data_response>
						&psReceive->usPDULen , 
						0,0);
		}

		if(psReceive->usRid == DEVIO_RID_UNSOLLICITED_READ)
		{
			// c'était une question non sollicitée du réseau

			if(sPDUInfo.byCodeRequete != UTW_REQ_DNS)
			{
				// C'est une requête avec Acuittement de Niveau UNI-TE
				if(!usErreur)
				{
					// on a su traiter la question
					// on a la réponse OK : on communique le PDU acquitté positivement au demandeur
					psReceive->aucPDU[UTW_PDU_OFFSET_CODE_RESPONSE] = sPDUInfo.byCodeRespAck ;
				}
				else 
				{
					// on n'a pas su traiter la question
					// la réponse n'est pas OK, on acquitte le PDU négativement
					psReceive->aucPDU[UTW_PDU_OFFSET_CODE_RESPONSE] = sPDUInfo.byCodeRespNack ;
					DevIOScreenMsg(DEVIO_SCR_RED,"\n Query not Ok echec %s !",
																DevIOStatus2Text(usErreur) );
				}

				// attention, la réponse ne contient pas le code catégorie => les données
				// sont derrière le code réponse =>
				// on décale les caractères
				// reçu : <code requête><catégorie><dataX>
				// émis : <code réponse><dataY>
				for(usCmp = 0 ; usCmp < psReceive->usPDULen ; usCmp++)
				{
					// la fonction a mis les donées à partir de DATA_QUERY.
					psReceive->aucPDU[UTW_PDU_OFFSET_DATA_RESPONSE+usCmp] =
								psReceive->aucPDU[UTW_PDU_OFFSET_DATA_QUERY+usCmp] ;
				}

				// il faut compter le code de réponse en plus des données
				psReceive->usPDULen += 1 ;
				psReceive->bResponse = TRUE ; //  c'est  une réponse à une question issue du réseau..


				usErreur = sUTW.UTWSend(psReceive);
			}
			// else c'est une DNS donc rien à emettre
		}
	}
	else
	{
		// Dump de la requête reçue.
		DevIOScreenMsg(DEVIO_SCR_RED,"\nReceive , PDU Size %u ",psReceive->usPDULen);
		
		UTWPDUDump(psReceive->aucPDU,psReceive->usPDULen);
	}


return(usErreur);
}