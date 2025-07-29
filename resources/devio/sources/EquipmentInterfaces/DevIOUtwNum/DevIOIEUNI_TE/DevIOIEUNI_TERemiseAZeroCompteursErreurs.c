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

USHORT UTWRemiseAZeroCompteursErreursDevIOQuery(USHORT usRid, USHORT usLength, USHORT usPriority,
									  UTWPDU sPDUinfos, 
									  PDEVIO_SRV_HEADER psSrvDevIO,
									  PBYTE abyPdu,
									  PUSHORT pusLenDataPdu,
									  USHORT usAddressObjectMin,
									  USHORT usAddressObjectMax)
{
USHORT usErreur = DEVIO_OK;

	// la requête ne contient pas de données dans son champ  <data_liaison> :
	*pusLenDataPdu	= 0 ; // pas d'octet de données 

return(usErreur);
}


USHORT UTWRemiseAZeroCompteursErreursNetResponse(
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

		// la requête ne contient pas de données 
		usErreur = DEVIO_OK ;
	}
	else
	{
		usErreur = DEVIO_ACCES_DENIED ;
	}

return(usErreur);
}


USHORT UTWRemiseAZeroCompteursErreursNetQuery(UTWPDU sPDUInfos,PBYTE abyPdu, PUSHORT pusLenPDU)
{
USHORT usErreur = DEVIO_OK;

	// la réponse ne contient pas de données.
	*pusLenPDU =  0 ;

return(usErreur);
}


USHORT UTWRemiseAZeroCompteursErreurs(PSZ pszEquipmentAdr,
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
		// demande issue de DEVIO : le PDU de question est à créer et émettre
		usErreur = UTWRemiseAZeroCompteursErreursDevIOQuery(usRid, usLength, usPriority,
							sPDUInfos,psSrvDevIO,abyPdu,pusLenDataPdu,
							usAddressObjectMin,usAddressObjectMax);
		break;
	case UTW_NET_RESPONSE:
		// réponse formulée par une station à la question de DEVIO.
		usErreur = UTWRemiseAZeroCompteursErreursNetResponse(usRid, usLength, usPriority,
							sPDUInfos,psSrvDevIO,abyPdu,pusLenDataPdu);
		break;

	// DEVIO est serveur UNI-TE...

	case UTW_NET_QUERY:
		// Question issue d'une station UNI-TE sur le réseau de communication 
		// le PDU Question existe et on renseigne le PDU réponse pour le réseau, en consultant
		// la mémoire du serveur Interne simulé
		usErreur = UTWRemiseAZeroCompteursErreursNetQuery(sPDUInfos,abyPdu,pusLenDataPdu);
		break;
	default:
		break;
	}

return(usErreur);
}