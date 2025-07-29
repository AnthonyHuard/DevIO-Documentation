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

USHORT UTWEmissionDonneesNonSolliciteesDevIOQuery(USHORT usRid, USHORT usLength, USHORT usPriority,
									  UTWPDU sPDUinfos, 
									  PDEVIO_SRV_HEADER psSrvDevIO,
									  PBYTE abyPdu,
									  PUSHORT pusLenDataPdu,
									  USHORT usAddressObjectMin,
									  USHORT usAddressObjectMax)
{
USHORT usErreur = DEVIO_BAD_CONFIG;
PDEVIO_SRV_READWRITE psSrvWrite;
	// 
	psSrvWrite = (PDEVIO_SRV_READWRITE)psSrvDevIO;
	
	// la requête contient dans son champ  <data_liaison> :
	//	<array of byte>	:	(N Byte)		: 0 à 126 octets
	usErreur = DevIOPDUCommonEncoding(DEVIO_PDU_INTEL_CODING, 
										 DEVIO_MAX_IOTYPE,  // tous les types du BLOC
										 psSrvWrite,		// DEVIO_OUTPUT et
										 UTW_MAX_SIZE_PDU,	// 
										 abyPdu,
										 pusLenDataPdu);	// 

return(usErreur);
}


USHORT UTWEmissionDonneesNonSolliciteesNetQuery(PSZ pszEquipmentAdr,
			UTWPDU sPDUInfos,PBYTE abyPdu, USHORT usLenPDU)
{
USHORT usErreur = DEVIO_OK;
PDEVIO_SRV_READ psSrvRead;
PBYTE  pbyData;

	// réception de données non sollicitées...
	UTWPDUDump(abyPdu,usLenPDU)	;


	// on crée une requête de réception de données non sollicitées

	// l'écriture des infos par le client distant est tansmise au serveur sous forme 
	// d'une lecture  sollicitée d'un ARRAY d'adresse "DNS"...
	psSrvRead = (PDEVIO_SRV_READ)DevIOMemAlloc(sizeof(DEVIO_SRV_READ) + usLenPDU ) ;

	if(psSrvRead)
	{
		memset(&psSrvRead->sHeader,0,sizeof(psSrvRead->sHeader));

		// type lecture ASYNCHRONE
		psSrvRead->sHeader.usAcces	= DEVIO_ASYNCHRONE ;
		// RAS des status
		memset(&psSrvRead->sHeader.sStatus,0,sizeof(_DEVIO_STATUS) ) ;
		
		//les HANDLE  sont inconnus puisque non sollicités,
		psSrvRead->hEquipmentHandle = DEVIO_NO_HANDLE ;
		psSrvRead->hBlocHandle = DEVIO_NO_HANDLE ;
		psSrvRead->sHeader.sPassport.ulNumBloc = DEVIO_UNSIGNIFIANT;

		// identification de l'adresse complète EQ/BLOC/DATA
		strcpy(psSrvRead->aucEquipmentAddress,pszEquipmentAdr);
		strcpy(psSrvRead->aucBlocAddress,"");	// pas de Bloc
		strcpy(psSrvRead->sObject[0].aucAddress,UTW_PREFIXE_ADR_ARRAY_BYTES_DNS );

		psSrvRead->usNumberOfData = 1 ; // une donnée de type ARRAY de BYTES
		psSrvRead->sObject[0].usType = DEVIO_DATA_ARRAY ;
		psSrvRead->sObject[0].sValue.sBuffer.usObjectType = DEVIO_DATA_BYTE ;

		psSrvRead->sObject[0].sValue.sBuffer.usLengthMax = 0 ; // taille maxi inconnue
		psSrvRead->sObject[0].sValue.sBuffer.usLength = usLenPDU;

		// ok on stocke les octest du tableau derrière le HEADER
		pbyData = (PBYTE)psSrvRead + sizeof(DEVIO_SRV_READ) ;
		memcpy(pbyData, abyPdu,usLenPDU);

		// transmision des données vers le serveur
		DevIOReqSend((PSZ)sUTW.aucServerName,
							(USHORT)DEVIO_RID_UNSOLLICITED_READ,
							(PVOID)psSrvRead,
							(USHORT)(sizeof(DEVIO_SRV_READ)+usLenPDU) ,
							(USHORT)DEVIO_PRIORITY_MIDLE_HIGHT);

		DevIOMemFree((PCHAR)psSrvRead);
	}

return(usErreur);
}


USHORT UTWDonneesNonSollicitees(PSZ pszEquipmentAdr,
							UTW_REQ_ACCES byService, 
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
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nUnsollicited Datas devio query");
		// demande issue de DEVIO : le PDU de question est à créer et émettre
		usErreur = UTWEmissionDonneesNonSolliciteesDevIOQuery(usRid, usLength, usPriority,
							sPDUInfos,psSrvDevIO,abyPdu,pusLenDataPdu,
							usAddressObjectMin,usAddressObjectMax);
		break;
	case UTW_NET_RESPONSE:
		DevIOScreenMsg(DEVIO_SCR_RED,"\nUnsollicited Datas net response ??? ");
		// réponse formulée par une station à la question de DEVIO.
		usErreur = DEVIO_OK ;
		break;

	// DEVIO est serveur UNI-TE...

	case UTW_NET_QUERY:
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nUnsollicited Datas net query : ");
		// Question issue d'une station UNI-TE sur le réseau de communication 
		// le PDU Question existe et on renseigne le PDU réponse pour le réseau, en consultant
		// la mémoire du serveur Interne simulé
		usErreur = UTWEmissionDonneesNonSolliciteesNetQuery(pszEquipmentAdr,
								sPDUInfos,abyPdu,*pusLenDataPdu);
		break;
	default:
		break;
	}

return(usErreur);
}