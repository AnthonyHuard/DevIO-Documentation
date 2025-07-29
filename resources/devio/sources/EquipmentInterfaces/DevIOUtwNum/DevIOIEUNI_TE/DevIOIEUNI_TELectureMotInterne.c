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

USHORT UTWLectureMotInterneDevIOQuery(USHORT usRid, USHORT usLength, USHORT usPriority,
									  UTWPDU sPDUinfos, 
									  PDEVIO_SRV_HEADER psSrvDevIO,
									  PBYTE abyPdu,
									  PUSHORT pusLenDataPdu,
									  USHORT usAddressObjectMin,
									  USHORT usAddressObjectMax)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED;
PUSHORT pusAdress;
INT iAddressMot;
PDEVIO_SRV_READWRITE psSrvRead;
	
	psSrvRead = (PDEVIO_SRV_READWRITE)psSrvDevIO;
	// la requête contient dans son champ  <data_liaison> :
	//	MOT_NUMBER	:	(word)		: numéro de Mot à lire

	// prendre l'adresse  de l'objet dans l'équipement
	usErreur = DevIOStringParameter2Int(psSrvRead->sObject[0].aucAddress,
										UTW_PREFIXE_ADR_WORD_INTERNE,0,&iAddressMot );
	if(!usErreur)
	{
		pusAdress		= (PUSHORT)abyPdu ;
		*pusAdress		= (USHORT)iAddressMot;
		*pusLenDataPdu	= 2 ; // deux octets de données = adresse sur un WORD
	}

return(usErreur);
}


USHORT UTWLectureMotInterneNetResponse(
							USHORT usRid, USHORT usLength, USHORT usPriority,
							UTWPDU sPDUInfos, 
							PDEVIO_SRV_HEADER psSrvDevIO,
							PBYTE abyPdu,
							PUSHORT pusLenPDU)
{
USHORT usErreur = DEVIO_OK;
PUSHORT pusValue;
PDEVIO_SRV_READWRITE psSrvRead;

	psSrvRead = (PDEVIO_SRV_READWRITE)psSrvDevIO;

	// la réponse est parvenue : on décode et on acquitte le serveur DEVIO
	// la lecture est de type BLOC : 8 Mots peuvent être lus simultanément
	// pour chaque Mot, il est possile d'otenir sa valeur mais également son forçage
	
	// la requête contient dans son champ  <data_liaison> :
	// VALUE	: (word)	: le Mot-NUMBER demandé est le Mot de rang (Mot-NUMBER modulo 8) de VALUE
	
	if(abyPdu[UTW_PDU_OFFSET_CODE_RESPONSE] == sPDUInfos.byCodeRespAck)
	{
		// mise à jour de la valeur;
		pusValue = (PUSHORT)&abyPdu[UTW_PDU_OFFSET_DATA_RESPONSE];

		psSrvRead->sObject[0].sValue.us =  *pusValue ;

		if( (psSrvRead->sObject[0].usType >= DEVIO_DATA_BOOL) &&
			(psSrvRead->sObject[0].usType <= DEVIO_DATA_SHORT) )
		{
			psSrvRead->sObject[0].usState = DEVIO_OK ;
		}
		else
		{
			// mise à jour de l'état
			psSrvRead->sObject[0].usState = DEVIO_BAD_OBJECT ;
		}
	}
	else
	{
		usErreur = 	DEVIO_ACCES_DENIED;
	}

return(usErreur);
}


USHORT UTWLectureMotInterneNetQuery(UTWPDU sPDUInfos,PBYTE abyPdu, PUSHORT pusLenPDU)
{
USHORT usErreur = DEVIO_OK;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n:ReadInternalMotWordQuery [%x]",sPDUInfos.byCodeRequete);
	
	usErreur = UTWPDUSimul(abyPdu,pusLenPDU);

	// la requête contient dans son champ  <data_liaison> :
	// VALUE	: (word)	: le Mot-NUMBER demandé est le Mot de rang (Mot-NUMBER modulo 8) de VALUE
	*pusLenPDU = 2 ; // deux octets en retour..

return(usErreur);
}


USHORT UTWLectureMotInterne(UTW_REQ_ACCES byService, 
							USHORT usRid, USHORT usLength, USHORT usPriority,
							UTWPDU sPDUInfos, 
							PDEVIO_SRV_HEADER psSrvDevIO,
							PBYTE abyPdu,
							PUSHORT pusLenDataPdu,
							USHORT usAddressObjectMin,
							USHORT usAddressObjectMax)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED;

	// traitement des lecture de Mots internes en fonction CLIENT ou SERVEUR
	// entre DEVIO et des stations UNI-TE sur le réseau de communication.

	switch(byService)		
	{
	// DEVIO est client UNI-TE...

	case UTW_DEVIO_QUERY:
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nRead internal Mot DevIO Query");
		// demande issue de DEVIO : le PDU de question est à créer et émettre
		usErreur = UTWLectureMotInterneDevIOQuery(usRid, usLength, usPriority,
							sPDUInfos,psSrvDevIO,abyPdu,pusLenDataPdu,
							usAddressObjectMin,usAddressObjectMax);
		break;
	case UTW_NET_RESPONSE:
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nRead internal Mot Net response");
		// réponse formulée par une station à la question de DEVIO.
		usErreur = UTWLectureMotInterneNetResponse(usRid, usLength, usPriority,
							sPDUInfos,psSrvDevIO,abyPdu,pusLenDataPdu);
		break;

	// DEVIO est serveur UNI-TE...

	case UTW_NET_QUERY:
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nRead  internal Mot Net query");
		// Question issue d'une station UNI-TE sur le réseau de communication 
		// le PDU Question existe et on renseigne le PDU réponse pour le réseau, en consultant
		// la mémoire du serveur Interne simulé
		usErreur = UTWLectureMotInterneNetQuery(sPDUInfos,abyPdu,pusLenDataPdu);
		break;
	default:
		break;
	}

return(usErreur);
}