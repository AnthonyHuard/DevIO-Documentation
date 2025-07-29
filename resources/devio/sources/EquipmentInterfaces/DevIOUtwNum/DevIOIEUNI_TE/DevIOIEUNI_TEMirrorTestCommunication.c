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

USHORT UTWLectureMirrorDevIOQuery(USHORT usRid, USHORT usLength, USHORT usPriority,
									  UTWPDU sPDUinfos, 
									  PDEVIO_SRV_HEADER psSrvDevIO,
									  PBYTE abyPdu,
									  PUSHORT pusLenDataPdu,
									  USHORT usAddressObjectMin,
									  USHORT usAddressObjectMax)
{
USHORT usErreur = DEVIO_BAD_CONFIG;
PDEVIO_SRV_READWRITE psSrvWrite;
USHORT usCmp;
	// 
	psSrvWrite = (PDEVIO_SRV_READWRITE)psSrvDevIO;
	
	*pusLenDataPdu	= 0 ; //  octets de données  à émettre

	// la requête contient dans son champ  <data_liaison> :
	//	<array of byte>	:	(N Byte)		: 0 à 126 octets

	// le type de donnée de DEVIO doit être un BLOC de deux ARRAY.	
	// L'ARRAY d'adresse "Q= QUESTION" représente les données émises, l'ARRAY d'adresse 
	// "R=RESPONSE" représente les données reçues.

	for(usCmp = 0 ; usCmp <  psSrvWrite->usNumberOfData ; usCmp++)
	{
		if(strstr(psSrvWrite->sObject[usCmp].aucAddress,UTW_ADR_OBJECT_SEND) )
		{
			if(psSrvWrite->sObject[usCmp].sValue.sBuffer.usLength <=
				sPDUinfos.byMaxLenPDUQuestion)
			{
				// c'est le tableau à émettre
				*pusLenDataPdu	= psSrvWrite->sObject[usCmp].sValue.sBuffer.usLength; 
				memcpy(abyPdu,
					  (PBYTE)psSrvWrite->sObject[usCmp].sValue.sBuffer.pvData,*pusLenDataPdu);
				psSrvWrite->sObject[usCmp].usState = DEVIO_OK ;
				usErreur = DEVIO_OK;
			}
			else
			{
				// pas en phase avec les tailles possibles de trames..
				psSrvWrite->sObject[usCmp].usState = DEVIO_TOO_SMALL ;
				usErreur = DEVIO_TOO_SMALL;
				DevIOScreenMsg(DEVIO_SCR_RED,"Send Miror : array too big....");
			}
			break;
		}
	}
	
return(usErreur);
}


USHORT UTWLectureMirrorNetResponse(
							USHORT usRid, USHORT usLength, USHORT usPriority,
							UTWPDU sPDUInfos, 
							PDEVIO_SRV_HEADER psSrvDevIO,
							PBYTE abyPdu,
							USHORT usLenPDU)
{
USHORT usErreur = DEVIO_OK;
PDEVIO_SRV_READWRITE psSrvRead;
USHORT usCmp,usObjectReceive,usObjectSend;

	psSrvRead = (PDEVIO_SRV_READWRITE)psSrvDevIO;

	usObjectReceive = usObjectSend = UTW_UNSIGNIFIANT ;

	// la réponse est parvenue : on décode et on acquitte le serveur DEVIO
	
	/// usLenPDU = longeur des données, sans code réponse

	//	<code réponse>	:	(byte)
	//	<array of byte>	:	(N Byte)		: 0 à 126 octets

	// le type de donnée de DEVIO doit être un BLOC de deux ARRAY.	
	// L'ARRAY d'adresse "Q= QUESTION" représente les données émises, l'ARRAY d'adresse 
	// "R=RESPONSE" représente les données reçues.
	
	// Réponse positive ou négative ?
	if(abyPdu[UTW_PDU_OFFSET_CODE_RESPONSE] == sPDUInfos.byCodeRespAck)
	{
		// réponse positives de l'équipement

		// on recherche les données émises dans la demandes
		for(usCmp = 0 ; usCmp <  psSrvRead->usNumberOfData ; usCmp++)
		{
			if(strstr(psSrvRead->sObject[usCmp].aucAddress,UTW_ADR_OBJECT_RECEIVE) )
			{
				// c'est pour les données reçues...
				// mémoriser la position de la réception dans le bloc DEVIO
				usObjectReceive = usCmp ;
				
				// peut-on fournir les données : test de la taille admissible
				if(psSrvRead->sObject[usCmp].sValue.sBuffer.usLengthMax >=
					usLenPDU)
				{
					// c'est le MIRROIR des données émises
					memcpy((PBYTE)psSrvRead->sObject[usCmp].sValue.sBuffer.pvData,
								&abyPdu[UTW_PDU_OFFSET_DATA_RESPONSE], usLenPDU);

					psSrvRead->sObject[usCmp].sValue.sBuffer.usLength = usLenPDU ;
					psSrvRead->sObject[usCmp].usState = DEVIO_OK ;
				}
				else
				{
					// pas en phase avec les tailles possibles de trames..
					psSrvRead->sObject[usCmp].usState = DEVIO_TOO_SMALL ;
					DevIOScreenMsg(DEVIO_SCR_RED,"Receive Miror : array too small....");
					usErreur = DEVIO_TOO_SMALL;
				}
			}
			else if(strstr(psSrvRead->sObject[usCmp].aucAddress,UTW_ADR_OBJECT_SEND) )
			{
				// mémoriser la position de l'émission dans le bloc DEVIO
				usObjectSend = usCmp ;
			}
			else
			{
				// ni objet émis ou reçu ??
				DevIOScreenMsg(DEVIO_SCR_RED,"Miror : send and receive object ?? bad config....");
				psSrvRead->sObject[usCmp].usState = DEVIO_BAD_CONFIG ;
			}
		}

		if((usObjectReceive != UTW_UNSIGNIFIANT) && (usObjectSend != UTW_UNSIGNIFIANT ) )
		{
			// OK on compare pour savoir si le reçu est ideentique à l'émis...
			for(usCmp = 0 ; usCmp < psSrvRead->sObject[usObjectSend].sValue.sBuffer.usLength ;
				usCmp++)
			{
				if( ((PBYTE)psSrvRead->sObject[usObjectSend].sValue.sBuffer.pvData)[usCmp] !=
					((PBYTE)psSrvRead->sObject[usObjectReceive].sValue.sBuffer.pvData)[usCmp] )
				{
					// indiquer la différence entre émission et réception..
					psSrvRead->sObject[usObjectReceive].usState = DEVIO_DATA_ERROR ;
					DevIOScreenMsg(DEVIO_SCR_RED,"Miror datas send and receive are differents !!.");
					break;
				}
			}
		}
		else
		{
			DevIOScreenMsg(DEVIO_SCR_RED,"Miror : send and receive object ?? bad config....");
			// bizarre mauvaise configuration => BAD CONFIG pour tous les données
			UTWServiceDevIOSetStateAllData(usRid, usLength, usPriority,
											psSrvDevIO,DEVIO_BAD_CONFIG);			
		}
	}
	else
	{
		DevIOScreenMsg(DEVIO_SCR_RED,"Miror : equipment send error %u ...",(USHORT)abyPdu[UTW_PDU_OFFSET_CODE_RESPONSE]);
		// réponse négative de l'équipement => ACCES_DENIED pour toutes les données
		UTWServiceDevIOSetStateAllData(usRid, usLength, usPriority,
											psSrvDevIO,DEVIO_ACCES_DENIED);			
	}

return(usErreur);
}


USHORT UTWLectureMirrorNetQuery(UTWPDU sPDUInfos,PBYTE abyPdu, USHORT usLenPDU)
{
USHORT usErreur = DEVIO_OK;



return(usErreur);
}


USHORT UTWMirrorTestCommunication(PSZ pszEquipmentAdr,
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
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nMirror devio query");
		// demande issue de DEVIO : le PDU de question est à créer et émettre
		usErreur = UTWLectureMirrorDevIOQuery(usRid, usLength, usPriority,
							sPDUInfos,psSrvDevIO,abyPdu,pusLenDataPdu,
							usAddressObjectMin,usAddressObjectMax);
		break;
	case UTW_NET_RESPONSE:
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nMirror net response");
		// réponse formulée par une station à la question de DEVIO.
		usErreur = UTWLectureMirrorNetResponse(usRid, usLength, usPriority,
							sPDUInfos,psSrvDevIO,abyPdu,*pusLenDataPdu);
		break;

	// DEVIO est serveur UNI-TE...

	case UTW_NET_QUERY:
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nMirror net query");
		// Question issue d'une station UNI-TE sur le réseau de communication 
		// le PDU Question existe et on renseigne le PDU réponse pour le réseau, en consultant
		// la mémoire du serveur Interne simulé
		usErreur = UTWLectureMirrorNetQuery(sPDUInfos,abyPdu,*pusLenDataPdu);
		break;
	default:
		break;
	}

return(usErreur);
}