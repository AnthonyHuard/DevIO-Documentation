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

USHORT UTWVersionProtocoleDevIOQuery(USHORT usRid, USHORT usLength, USHORT usPriority,
									  UTWPDU sPDUinfos, 
									  PDEVIO_SRV_HEADER psSrvDevIO,
									  PBYTE abyPdu,
									  PUSHORT pusLenDataPdu,
									  USHORT usAddressObjectMin,
									  USHORT usAddressObjectMax)
{
USHORT usErreur = DEVIO_OK;
PDEVIO_SRV_READWRITE psSrvRead;

	psSrvRead = (PDEVIO_SRV_READWRITE)psSrvDevIO;

	*pusLenDataPdu	= 0 ; // 

	// la requête contient les données suivantes dans son champ  <data_liaison> :
	// MAX-MSG-SIZE		:	(word)		:	
	// SEQ-LENGTH		:	(byte)		: nombre de versions supportées
	// VERSION			:	(byte)		: séquence d'octets (2 digits BCD)

	// le bloc est un bloc d'E/S qui contient des SORTIES utilisées à l'encodage de la demande
	// et des ENTREES utiles à la réponse
	
	if(psSrvRead->usBlocTypeIO == DEVIO_INPUT_OUTPUT)
	{
		// Ok : rechercher parmi les SORTIES du BLOC d'E/S les paramètres de la demande
		usErreur = DevIOPDUCommonEncoding(DEVIO_PDU_INTEL_CODING, DEVIO_OUTPUT, //DEVIO_PDU_INTEL_CODING
											  psSrvRead,
											  UTW_MAX_SIZE_PDU,
											  abyPdu,
											  pusLenDataPdu );
	}
	else
	{
		usErreur = DEVIO_BAD_CONFIG ;
	}

return(usErreur);
}


USHORT UTWVersionProtocoleNetResponse(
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

		// MAX-MSG-SIZE		:	(word)		:	
		// SEQ-LENGTH		:	(byte)		: nombre de versions supportées
		// VERSION			:	(byte)		: séquence d'octets (2 digits BCD)
		// TLIST-SIZE		:	(word)		: 0 si supporté, 256 en standard ou valeur différente

		// le bloc est un bloc d'E/S qui contient des SORTIES utilisées à l'encodage de la demande
		// et des ENTREES utiles à la réponse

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


USHORT UTWVersionProtocoleNetQuery(UTWPDU sPDUInfos,PBYTE abyPdu, PUSHORT pusLenPDU)
{
USHORT usErreur = DEVIO_OK;

	// MAX-MSG-SIZE		:	(word)		:	
	// SEQ-LENGTH		:	(byte)		: nombre de versions supportées
	// VERSION			:	(byte)		: séquence d'octets (2 digits BCD)
	// TLIST-SIZE		:	(word)		: 0 si supporté, 256 en standard ou valeur différente

	// on retourne le contenu de la question + le TLIST-SIZE
	*((PUSHORT)&abyPdu[4]) = 0 ;
			
	*pusLenPDU += 2 ; // la question + un word TLIST-SIZE

return(usErreur);
}


USHORT UTWVersionProtocole(PSZ pszEquipmentAdr,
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
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nProtocol Version DevIO Query");
		// demande issue de DEVIO : le PDU de question est à créer et émettre
		usErreur = UTWVersionProtocoleDevIOQuery(usRid, usLength, usPriority,
							sPDUInfos,psSrvDevIO,abyPdu,pusLenDataPdu,
							usAddressObjectMin,usAddressObjectMax);
		break;
	case UTW_NET_RESPONSE:
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nProtocol Version Net Response");
		// réponse formulée par une station à la question de DEVIO.
		usErreur = UTWVersionProtocoleNetResponse(usRid, usLength, usPriority,
							sPDUInfos,psSrvDevIO,abyPdu,pusLenDataPdu);
		break;

	// DEVIO est serveur UNI-TE...

	case UTW_NET_QUERY:
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nProtocol Version Net query");
		// Question issue d'une station UNI-TE sur le réseau de communication 
		// le PDU Question existe et on renseigne le PDU réponse pour le réseau, en consultant
		// la mémoire du serveur Interne simulé
		usErreur = UTWVersionProtocoleNetQuery(sPDUInfos,abyPdu,pusLenDataPdu);
		break;
	default:
		break;
	}

return(usErreur);
}