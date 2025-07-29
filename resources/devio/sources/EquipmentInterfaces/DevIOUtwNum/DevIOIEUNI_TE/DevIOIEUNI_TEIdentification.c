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

USHORT UTWIdentificationDevIOQuery(USHORT usRid, USHORT usLength, USHORT usPriority,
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


USHORT UTWIdentificationNetResponse(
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
		// TYPE-PRODUIT		: (byte)	:	
		//										Automate = 0
		//										X	=1
		//										Module Réseau	= 2
		//										Usage général = 3  -> 9
		//										Réserve Div1  = 10 -> 19
		//										Réserve Div2  = 20 -> 29
		//										Réserve Div3  = 30 -> 39
		//										Réserve Num SA  = 40 -> 49
		//										Réserve A.S.	= 50 -> 59
		//										Réserve Div4	= 60 -> 69
		//										Module NUM		= 61 -> 63
		//										Module Client	= 70 -> 79
		//										Libre			= 80 -> 255
		// SOUS-TYPE		: (byte)	:		Codage dépendant du type produit
		// VERSION PRODUIT  : (byte)	:		(deux quartets BCD)
		// DATA				  (N byte)	:		(Référence commerciale du produit)		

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
	}

return(usErreur);
}


USHORT UTWIdentificationNetQuery(UTWPDU sPDUInfos,PBYTE abyPdu, PUSHORT pusLenPDU)
{
USHORT usErreur = DEVIO_OK;

	// la requête contient les infos suivantes dans le <data_liaison>
	// TYPE-PRODUIT		: (byte)	:		
	//										Automate = 0
	//										X	=1
	//										Module Réseau	= 2
	//										Usage général = 3  -> 9
	//										Réserve Div1  = 10 -> 19
	//										Réserve Div2  = 20 -> 29
	//										Réserve Div3  = 30 -> 39
	//										Réserve Num SA  = 40 -> 49
	//										Réserve A.S.	= 50 -> 59
	//										Réserve Div4	= 60 -> 69
	//										Module NUM		= 61 -> 63
	//										Module Client	= 70 -> 79
	//										Libre			= 80 -> 255
	// SOUS-TYPE		: (byte)	:		Codage dépendant du type produit
	// VERSION PRODUIT  : (byte)	:		(deux quartets BCD)
	// DATA				  (N byte)	:		(Référence commerciale du produit)		

	abyPdu[0] = 80;     // module client = 80
	if(_stricmp(sUTW.pszPrefixeLayerDll,"master") == 0 )
		abyPdu[1] = 1;		// sous type = maitre
	else
		abyPdu[1] = 2;		// sous type = esclave

	abyPdu[2] = 0x10 ;		// 0x10;	// version 1.0 

	*pusLenPDU = sprintf(&abyPdu[3],"DEVIO %s",pszUTWVersion);

	*pusLenPDU += 3 ; // trois octets avant la référence commerciale

return(usErreur);
}


USHORT UTWIdentification(PSZ pszEquipmentAdr,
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
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nIdentity DevIO Query");
		// demande issue de DEVIO : le PDU de question est à créer et émettre
		usErreur=  UTWIdentificationDevIOQuery(usRid, usLength, usPriority,
							sPDUInfos,psSrvDevIO,abyPdu,pusLenDataPdu,
							usAddressObjectMin,usAddressObjectMax);
		break;
	case UTW_NET_RESPONSE:
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nIdentity Net Response");
		// réponse formulée par une station à la question de DEVIO.
		usErreur=  UTWIdentificationNetResponse(usRid, usLength, usPriority,
							sPDUInfos,psSrvDevIO,abyPdu,pusLenDataPdu);
		break;

	// DEVIO est serveur UNI-TE...

	case UTW_NET_QUERY:
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nIdentity Net Query");
		// Question issue d'une station UNI-TE sur le réseau de communication 
		// le PDU Question existe et on renseigne le PDU réponse pour le réseau, en consultant
		// la mémoire du serveur Interne simulé
		usErreur= UTWIdentificationNetQuery(sPDUInfos,abyPdu,pusLenDataPdu);
		break;
	default:
		break;
	}

return(usErreur);
}
