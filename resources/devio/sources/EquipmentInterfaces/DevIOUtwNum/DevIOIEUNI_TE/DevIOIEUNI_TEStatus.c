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


USHORT UTWLectureStatusDevIOQuery(USHORT usRid, USHORT usLength, USHORT usPriority,
									  UTWPDU sPDUinfos, 
									  PDEVIO_SRV_HEADER psSrvDevIO,
									  PBYTE abyPdu,
									  PUSHORT pusLenDataPdu,
									  USHORT usAddressObjectMin,
									  USHORT usAddressObjectMax)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED;
INT iCodeStatus ; 
PDEVIO_SRV_READWRITE psSrvRead;
USHORT usIndex;
	 
	psSrvRead = (PDEVIO_SRV_READWRITE)psSrvDevIO;

	// la requête contient dans son champ  <data_liaison> :
	//	DETAIL-DESIRED	:	(byte)		:(codage suivant produit)  

	// rechercher dans les données du BLOC STATUS , la donnes en entrée associée
	// au DETAIL DESIRED....
	usErreur = UTWGetValueIntInBloc(psSrvRead,
										UTW_PREFIXE_ADR_STATUS_DETAIL_DESIRED,
										&iCodeStatus,NULL,&usIndex);
	if(usErreur)
	{
		// pas précisé par l'appli : on y va par défaut
		iCodeStatus = UTW_PREFIXE_STATUS_DETAIL_DESIRED_DEFAULT;
		usErreur = DEVIO_OK ;
	}
	else
	{
		psSrvRead->sObject[usIndex].usState = DEVIO_OK;	// la donnée est OK
	}

	if(!usErreur)
	{
		// un seul byte encodé = code du status demandé
		abyPdu[0] = (BYTE)iCodeStatus ;

		*pusLenDataPdu	= 1 ; // UN unique  octet de données 
	}

return(usErreur);
}


USHORT UTWLectureStatusNetResponse(
							USHORT usRid, USHORT usLength, USHORT usPriority,
							UTWPDU sPDUInfos, 
							PDEVIO_SRV_HEADER psSrvDevIO,
							PBYTE abyPdu,
							USHORT usLenPDU)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED;
PDEVIO_SRV_READWRITE psSrvRead;

	psSrvRead = (PDEVIO_SRV_READWRITE)psSrvDevIO;

	// la réponse est parvenue : on décode et on acquitte le serveur DEVIO
	
	// Réponse positive ou négative ?
	if(abyPdu[UTW_PDU_OFFSET_CODE_RESPONSE] == sPDUInfos.byCodeRespAck)
	{
		// l'adressage des données d'une trame de status est exprimé suivant les conventions
		// d'adressage banalisé de DEVIO.
		// appel à la fonction du KIT.

		// les valeurs et les états sont positionnés par la fonction
		//
		usErreur = DevIOPDUCommonDecoding(DEVIO_PDU_INTEL_CODING, DEVIO_MAX_IOTYPE,
										usLenPDU,
										&abyPdu[UTW_PDU_OFFSET_DATA_RESPONSE],
										psSrvRead);

		usErreur = DEVIO_OK; // l'acquittement sera "globalement" positif pour l'équipement
		// en notan tque certaines données peuvent être en erreur de configuration (
		// positionné par DevIOPDUCommonDecoding.
	}
	else
	{
		// positionner l'état de toutes les données du Bloc à refus de l'équipement
		usErreur = DEVIO_ACCES_DENIED ;
	}

return(usErreur);
}


USHORT UTWLectureStatusNetQuery(UTWPDU sPDUInfos,PBYTE abyPdu, PUSHORT pusLenPDU)
{
USHORT usErreur = DEVIO_OK;
		
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n:ReadStatusNetQuery [%x]",sPDUInfos.byCodeRequete);
	
	usErreur = UTWPDUSimul(abyPdu,pusLenPDU);

return(usErreur);
}


USHORT UTWLectureStatus(PSZ pszEquipmentAdr,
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
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nStatus Devio query");
		// demande issue de DEVIO : le PDU de question est à créer et émettre
		usErreur = UTWLectureStatusDevIOQuery(usRid, usLength, usPriority,
							sPDUInfos,psSrvDevIO,abyPdu,pusLenDataPdu,
							usAddressObjectMin,usAddressObjectMax);
		break;
	case UTW_NET_RESPONSE:
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nStatus Net response");
		// réponse formulée par une station à la question de DEVIO.
		usErreur = UTWLectureStatusNetResponse(usRid, usLength, usPriority,
							sPDUInfos,psSrvDevIO,abyPdu,*pusLenDataPdu);
		break;

	// DEVIO est serveur UNI-TE...

	case UTW_NET_QUERY:
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nStatus Net query");
		// Question issue d'une station UNI-TE sur le réseau de communication 
		// le PDU Question existe et on renseigne le PDU réponse pour le réseau, en consultant
		// la mémoire du serveur Interne simulé
		usErreur = UTWLectureStatusNetQuery(sPDUInfos,abyPdu,pusLenDataPdu);
		break;
	default:
		break;
	}

return(usErreur);
}