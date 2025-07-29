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
/** FILE NAME: DEVIOIEUTWRequeteLibre.c			V1.0						 **/	
/**																		     **/
/**   COMMENTS:															     **/
/**																		     **/
/**   Fichier couches application UNI-TE 
/**   Gestion des requêtes libres en mode client et serveur
/**																			 **/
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

#include "DevIO.h"
#include "DevIOKit.h"

#include "DevIOIEDLLUtw.h"
#include "DevIOIEDLLUtwMasterSlave.h"
#include "DevIOIEUtwAddress.h"

#include "DevIOIEUniTe.h"

USHORT UTWLectureEcritureReqLibreDevIOQuery(USHORT usRid, USHORT usLength, USHORT usPriority,
									  UTWPDU sPDUinfos, 
									  PDEVIO_SRV_HEADER psSrvDevIO,
									  PBYTE abyPdu,
									  PUSHORT pusLenDataPdu,
									  USHORT usAddressObjectMin,
									  USHORT usAddressObjectMax)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED;
PDEVIO_SRV_READWRITE psSrvWrite;
PBYTE pbyCodeRequete ;
BOOL  bQuestion, bResponse;
USHORT usCmp;

	bQuestion = bResponse = FALSE ;
	
	psSrvWrite = (PDEVIO_SRV_READWRITE)psSrvDevIO;
	
	// Une requête libre est un bloc en E/S qui contient deux tableaux DEVIO_DATA_ARRAY
	// L'un des tableaux est d'adresse UTW_ADR_REQ_FREE_SEND et contient la "question"
	// l'autre est d'adresse UTW_ADR_REQ_FREE_RECEIVE et contient la "réponse"

	// Les tableaux contiennent le PDU encodé (<CODE-REQUËTE><DATA>)
	for(usCmp =0 ; usCmp < psSrvWrite->usNumberOfData ; usCmp++)
	{
		if((_stricmp(psSrvWrite->sObject[usCmp].aucAddress,UTW_ADR_OBJECT_SEND) == 0 )  &&
			(psSrvWrite->sObject[usCmp].usType == DEVIO_DATA_ARRAY ) )
		{
			// object associé à la question

			// le code requête a été mis au préalable à 0 par la fonction générique appelante.
			// Dans le cas d'une requête libre, ce code est dans les donneés 
			// (Array[0]) fournies par l'application..
			// On triche un peu pour la bonne cause....
			//      0			1		 2
			//<CodeRequête><catégorie><Data>
			pbyCodeRequete = abyPdu	- UTW_PDU_OFFSET_DATA_QUERY ;
			// premier caractère = Code Requête
			*pbyCodeRequete = ((PBYTE)(psSrvWrite->sObject[usCmp].sValue.sBuffer.pvData))[0] ;
			// attention, on ne compte pas le code Requête.
			*pusLenDataPdu = psSrvWrite->sObject[usCmp].sValue.sBuffer.usLength - 1 ;
			
			if(*pusLenDataPdu <= sPDUinfos.byMaxLenPDUQuestion)
			{
				// données libres...
				memcpy(abyPdu,psSrvWrite->sObject[usCmp].sValue.sBuffer.pvData,*pusLenDataPdu);
				// la catégorie est précisée au préalable, en fonction des arguments de
				// configuration de l'interface IE.
				bQuestion = TRUE ;
			}
		}
		else if((_stricmp(psSrvWrite->sObject[usCmp].aucAddress,UTW_ADR_OBJECT_RECEIVE) == 0 ) &&
			(psSrvWrite->sObject[usCmp].usType == DEVIO_DATA_ARRAY ) )
		{
			// object associé à la réponse : par défaut pas de données
			psSrvWrite->sObject[usCmp].sValue.sBuffer.usLength = 0 ;
			
			bResponse = TRUE ;
		}

	}

	if(bQuestion &&  bResponse)
	{
		// les données de configuration semblent OK.
		usErreur = DEVIO_OK ;
	}
	else
	{
		// la configuration n'est pas OK : il faut un TABLEAU (ARRAY) associé à la question
		// et un tableau associé à la réponse..
		usErreur = DEVIO_BAD_CONFIG;
	}

return(usErreur);
}


USHORT UTWLectureEcritureReqLibreNetResponse(
							USHORT usRid, USHORT usLength, USHORT usPriority,
							UTWPDU sPDUInfos, 
							PDEVIO_SRV_HEADER psSrvDevIO,
							PBYTE abyPdu,
							USHORT usLenPDU)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED;
PDEVIO_SRV_READWRITE psSrvRead;
USHORT usCmp;
BOOL bResponse;
	
	psSrvRead = (PDEVIO_SRV_READWRITE)psSrvDevIO;
	
	// Une requête libre est un bloc en E/S qui contient deux tableaux DEVIO_DATA_ARRAY
	// L'un des tableaux est d'adresse UTW_ADR_REQ_FREE_SEND et contient la "question"
	// l'autre est d'adresse UTW_ADR_REQ_FREE_RECEIVE et contient la "réponse"

	// Les tableaux contiennent le PDU encodé (<CODE-REQUËTE><DATA>)
	for(usCmp = 0 ; usCmp < psSrvRead->usNumberOfData ; usCmp++)
	{
		if((_stricmp(psSrvRead->sObject[usCmp].aucAddress,UTW_ADR_OBJECT_RECEIVE) == 0 )
			&&
			(psSrvRead->sObject[usCmp].usType == DEVIO_DATA_ARRAY ) )
		{
			// object associé à la réponse : par défaut pas de données
			psSrvRead->sObject[usCmp].sValue.sBuffer.usLength = 0 ;

			if(psSrvRead->sObject[usCmp].sValue.sBuffer.usLengthMax >= (USHORT) usLenPDU) 
			{
				psSrvRead->sObject[usCmp].sValue.sBuffer.usLength = usLenPDU ;
				
				memcpy(psSrvRead->sObject[usCmp].sValue.sBuffer.pvData,abyPdu,usLenPDU);

				bResponse = TRUE ;
			}
		}
	}

	if(bResponse)
	{
		// les données de configuration semblent OK.
		usErreur = DEVIO_OK ;
	}
	else
	{
		// la configuration n'est pas OK : il faut un TABLEAU (ARRAY) associé à la question
		// et un tableau associé à la réponse..
		usErreur = DEVIO_BAD_CONFIG;
	}

return(usErreur);
}


USHORT UTWLectureEcritureReqLibreNetQuery(UTWPDU sPDUInfos,PBYTE abyPdu,USHORT usLenPDU)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED;



return(usErreur);
}


USHORT UTWLectureEcritureRequeteLibre(UTW_REQ_ACCES byService, 
							USHORT usRid, USHORT usLength, USHORT usPriority,
							UTWPDU sPDUInfos, 
							PDEVIO_SRV_HEADER psSrvDevIO,
							PBYTE abyPdu,
							PUSHORT pusLenDataPdu,
							USHORT usAddressObjectMin,
							USHORT usAddressObjectMax)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED;

	// traitement des lecture de bits internes en fonction CLIENT ou SERVEUR
	// entre DEVIO et des stations UNI-TE sur le réseau de communication.

	switch(byService)		
	{
	// DEVIO est client UNI-TE...

	case UTW_DEVIO_QUERY:
		// demande issue de DEVIO : le PDU de question est à créer et émettre
		UTWLectureEcritureReqLibreDevIOQuery(usRid, usLength, usPriority,
							sPDUInfos,psSrvDevIO,abyPdu,pusLenDataPdu,
							usAddressObjectMin,usAddressObjectMax);
		break;
	case UTW_NET_RESPONSE:
		// réponse formulée par une station à la question de DEVIO.
		UTWLectureEcritureReqLibreNetResponse(usRid, usLength, usPriority,
										sPDUInfos,psSrvDevIO,abyPdu,*pusLenDataPdu);
		break;

	// DEVIO est serveur UNI-TE...

	case UTW_NET_QUERY:
		// Question issue d'une station UNI-TE sur le réseau de communication 
		// le PDU Question existe et on renseigne le PDU réponse pour le réseau, en consultant
		// la mémoire du serveur Interne simulé
		UTWLectureEcritureReqLibreNetQuery(sPDUInfos,abyPdu,*pusLenDataPdu);
		break;
	default:
		break;
	}

return(usErreur);
}