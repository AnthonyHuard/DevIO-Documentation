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

USHORT UTWEcritureMotInterneDevIOQuery(USHORT usRid, USHORT usLength, USHORT usPriority,
									  UTWPDU sPDUinfos, 
									  PDEVIO_SRV_HEADER psSrvDevIO,
									  PBYTE abyPdu,
									  PUSHORT pusLenDataPdu,
									  USHORT usAddressObjectMin,
									  USHORT usAddressObjectMax)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED;
PUSHORT pusAdress, pusValue;
INT iAddressMot;
PDEVIO_SRV_READWRITE psSrvWrite;

	psSrvWrite = (PDEVIO_SRV_READWRITE)psSrvDevIO;

	// la requête contient dans son champ  <data_liaison> :
	//	WORD_NUMBER	:	(word)		: numéro de Mot à écrire
	//	WORD_VALUE	:	(word)		: valeur du Mot 

	// prendre l'adresse  de l'objet dans l'équipement
	usErreur = DevIOStringParameter2Int(psSrvWrite->sObject[0].aucAddress,
										UTW_PREFIXE_ADR_WORD_INTERNE,0,&iAddressMot );
	if(!usErreur)
	{
		pusAdress		= (PUSHORT)abyPdu ;
		*pusAdress		= (USHORT)iAddressMot;

		if( (psSrvWrite->sObject[0].usType >= DEVIO_DATA_BOOL) &&
			(psSrvWrite->sObject[0].usType <= DEVIO_DATA_SHORT) )
		{
			// valeur du Mot
			// on laisse faire l'union qui fait la sauce...
			pusValue = (PUSHORT)&abyPdu[2] ;
			*pusValue = psSrvWrite->sObject[0].sValue.us ;

			*pusLenDataPdu	= 3 ; // trois octets de données = adresse sur un WORD + valeur sur un byte
		}
		else
		{
			*pusLenDataPdu	= 0 ;
			usErreur = DEVIO_BAD_OBJECT;
		}
	}

return(usErreur);
}


USHORT UTWEcritureMotInterneNetResponse(
							USHORT usRid, USHORT usLength, USHORT usPriority,
							UTWPDU sPDUInfos, 
							PDEVIO_SRV_HEADER psSrvDevIO,
							PBYTE abyPdu,
							USHORT usLenPDU)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED;

	// la réponse est parvenue : on décode et on acquitte le serveur DEVIO
	// la lecture est de type BLOC : 8 Mots peuvent être lus simultanément
	// pour chaque Mot, il est possile d'otenir sa valeur mais également son forçage
	
	// la requête ne contient pas de données
	
	if(abyPdu[UTW_PDU_OFFSET_CODE_RESPONSE] == sPDUInfos.byCodeRespAck)
	{
		usErreur = DEVIO_OK ;
	}
	else
	{
		usErreur = DEVIO_ACCES_DENIED ;
	}

return(usErreur);
}


USHORT UTWEcritureMotInterneNetQuery(UTWPDU sPDUInfos,PBYTE abyPdu, USHORT usLenPDU)
{
USHORT usErreur = DEVIO_OK;

	// la réponse ne contient pas de données.
	
return(usErreur);
}


USHORT UTWEcritureMotInterne(UTW_REQ_ACCES byService, 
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
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nWrite internal Mot DevIO query");
		// demande issue de DEVIO : le PDU de question est à créer et émettre
		usErreur = UTWEcritureMotInterneDevIOQuery(usRid, usLength, usPriority,
							sPDUInfos,psSrvDevIO,abyPdu,pusLenDataPdu,
							usAddressObjectMin,usAddressObjectMax);
		break;
	case UTW_NET_RESPONSE:
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nWrite internal Mot Net response");
		// réponse formulée par une station à la question de DEVIO.
		usErreur = UTWEcritureMotInterneNetResponse(usRid, usLength, usPriority,
							sPDUInfos,psSrvDevIO,abyPdu,*pusLenDataPdu);
		break;

	// DEVIO est serveur UNI-TE...

	case UTW_NET_QUERY:
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nWrite internal Mot Net query");
		// Question issue d'une station UNI-TE sur le réseau de communication 
		// le PDU Question existe et on renseigne le PDU réponse pour le réseau, en consultant
		// la mémoire du serveur Interne simulé
		usErreur = UTWEcritureMotInterneNetQuery(sPDUInfos,abyPdu,*pusLenDataPdu);
		break;
	default:
		break;
	}

return(usErreur);
}