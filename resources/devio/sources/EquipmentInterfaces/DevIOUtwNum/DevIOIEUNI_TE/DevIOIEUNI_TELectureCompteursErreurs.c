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

USHORT UTWLectureCompteursErreursDevIOQuery(USHORT usRid, USHORT usLength, USHORT usPriority,
									  UTWPDU sPDUinfos, 
									  PDEVIO_SRV_HEADER psSrvDevIO,
									  PBYTE abyPdu,
									  PUSHORT pusLenDataPdu,
									  USHORT usAddressObjectMin,
									  USHORT usAddressObjectMax)
{
USHORT usErreur = DEVIO_OK;

	// la requête ne contient aps de données dans son champ  <data_liaison> :
	*pusLenDataPdu	= 0 ; // pas d'octet de données 

return(usErreur);
}


USHORT UTWLectureCompteursErreursNetResponse(
							USHORT usRid, USHORT usLength, USHORT usPriority,
							UTWPDU sPDUInfos, 
							PDEVIO_SRV_HEADER psSrvDevIO,
							PBYTE abyPdu,
							PUSHORT pusLenPDU)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED;
PDEVIO_SRV_READWRITE psSrvRead;

	psSrvRead = (PDEVIO_SRV_READWRITE)psSrvDevIO;

	// la réponse est parvenue : on décode et on acquitte le serveur DEVIO
	
	// Réponse positive ou négative ?
	if(abyPdu[UTW_PDU_OFFSET_CODE_RESPONSE] == sPDUInfos.byCodeRespAck)
	{

		// la requête contient les infos suivantes dans le <data_liaison>
		// NB MSG EMIS NON ACQUITTES	: (word) (entier signé)
		// NB MSG REFUSES				: (word) (entier signé)
		// NB MSG RECUS NON ACQUITTES	: (word) (entier signé)
		// NB MSG RECUS REFUSE			: (word) (entier signé)

		// l'adressage des données d'une trame de status est exprimé suivant les conventions
		// d'adressage banalisé de DEVIO.
		// appel à la fonction du KIT.

		usErreur = DevIOPDUCommonDecoding(DEVIO_PDU_INTEL_CODING, DEVIO_MAX_IOTYPE,
										*pusLenPDU,
										&abyPdu[UTW_PDU_OFFSET_DATA_RESPONSE],
										psSrvRead);
	}
	else
	{
		usErreur = DEVIO_ACCES_DENIED ;
		// positionner l'état de toutes les données du Bloc
	}

return(usErreur);
}


USHORT UTWLectureCompteursErreursNetQuery(UTWPDU sPDUInfos,PBYTE abyPdu, PUSHORT pusLenPDU)
{
USHORT usErreur = DEVIO_OK;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n:ReadErrorCountersNetQuery [%x]",sPDUInfos.byCodeRequete);

	// la requête contient les infos suivantes dans le <data_liaison>
	// NB MSG EMIS NON ACQUITTES	: (word) (entier signé)
	// NB MSG REFUSES				: (word) (entier signé)
	// NB MSG RECUS NON ACQUITTES	: (word) (entier signé)
	// NB MSG RECUS REFUSE			: (word) (entier signé)

	usErreur = UTWPDUSimul(abyPdu,pusLenPDU);
	
	*pusLenPDU = 4 *sizeof(USHORT) ; // quatre mots maxi

return(usErreur);
}


USHORT UTWLectureCompteursErreurs(PSZ pszEquipmentAdr,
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
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nError Counters DevIOQuery");
		// demande issue de DEVIO : le PDU de question est à créer et émettre
		UTWLectureCompteursErreursDevIOQuery(usRid, usLength, usPriority,
							sPDUInfos,psSrvDevIO,abyPdu,pusLenDataPdu,
							usAddressObjectMin,usAddressObjectMax);
		break;
	case UTW_NET_RESPONSE:
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nError Counters Net response");
		// réponse formulée par une station à la question de DEVIO.
		UTWLectureCompteursErreursNetResponse(usRid, usLength, usPriority,
							sPDUInfos,psSrvDevIO,abyPdu,pusLenDataPdu);
		break;

	// DEVIO est serveur UNI-TE...

	case UTW_NET_QUERY:
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nError Counters Net query");
		// Question issue d'une station UNI-TE sur le réseau de communication 
		// le PDU Question existe et on renseigne le PDU réponse pour le réseau, en consultant
		// la mémoire du serveur Interne simulé
		UTWLectureCompteursErreursNetQuery(sPDUInfos,abyPdu,pusLenDataPdu);
		break;
	default:
		break;
	}

return(usErreur);
}