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

BOOL bReserve ; // indique si le serveur est réseervé ou non...

USHORT UTWReservationDevIOQuery(USHORT usRid, USHORT usLength, USHORT usPriority,
									  UTWPDU sPDUinfos, 
									  PDEVIO_SRV_HEADER psSrvDevIO,
									  PBYTE abyPdu,
									  PUSHORT pusLenDataPdu,
									  USHORT usAddressObjectMin,
									  USHORT usAddressObjectMax)
{
USHORT usErreur = DEVIO_OK;
PDEVIO_SRV_READWRITE psSrvWrite;
DEVIOIEDLLSENDRECEIVE  sSend;

	*pusLenDataPdu	= 0 ; // pas d'octet de données 

	psSrvWrite = (PDEVIO_SRV_READWRITE)psSrvDevIO;

	// la requête ne contient pas de données dans son champ  <data_liaison> :

	if(psSrvWrite->sObject[0].usType == DEVIO_DATA_BOOL) 
	{
		if(psSrvWrite->sObject[0].sValue.b == TRUE) 
		{
			// reservation : RESERVE = TRUE
			usErreur = DEVIO_OK ;
		}
		else if (psSrvWrite->sObject[0].sValue.b == FALSE) 
		{
			// liberation RESERVE = FALSE
			// ATTENTION il faut envoyer le bon code requête !!!

			memset( &sSend, 0, sizeof sSend );

			// INformation pour la couche inférieure LIAISON RESEAU UNITELWAY
			strcpy(sSend.aucEquipmentCallAddress,psSrvWrite->aucEquipmentCallAddress);
			strcpy(sSend.aucEquipmentAddress,psSrvWrite->aucEquipmentAddress);
			strcpy(sSend.aucEquipmentParameters,psSrvWrite->aucEquipmentParameters);
			strcpy(sSend.aucChannelInterface,psSrvWrite->sHeader.aucChannelInterface);
			strcpy(sSend.aucChannelAddress,psSrvWrite->sHeader.aucChannelAddress);
			// pas encore traité par la couche
			sSend.bProcess = FALSE;
			sSend.pNext = NULL; // pour être propre sur soi...
			// Pour association des questions DEVIO au réponse acquiitées à DEVIO
			sSend.psServerDevIORequest = (PDEVIO_SRV_HEADER)psSrvWrite;
			sSend.bDNS = FALSE;
			sSend.byIdQuestionReponse = UTWGetIdQuestion(psSrvWrite->aucEquipmentAddress);
			sSend.byCodeRequete = UTW_REQ_LIBERE ;
			sSend.usRid = usRid;
			sSend.usLength = usLength ;
			sSend.usPriority = usPriority;

			// mise à zéro par défaut
			memset(sSend.aucPDU,0,sizeof(sSend.aucPDU));

			sSend.aucPDU[UTW_PDU_OFFSET_REQUETE]	=  UTW_REQ_LIBERE;
				// catégorie prise par l'IE. par défaut APPLICATION_EXTERNE (superviseur)
			// modifiable par les arguments de l'IE
			sSend.aucPDU[UTW_PDU_OFFSET_CATEGORIE] = sUTW.byCategorie;		

			sSend.usPDULen = 2 ;	  // catégorie + code reqeuête	
			sSend.bResponse = FALSE ; //  n'est pas une réponse à une question issue du réseau..

			// emettre la requête à la couche inférieure
			usErreur = sUTW.UTWSend(&sSend);

			if(!usErreur )
			{
				// ne rien faire, la requête suit sont cours...
				usErreur = DEVIO_BUSY ;
			}
		}
		else
		{
			usErreur = DEVIO_DATA_ERROR ;
		}
	}
	else // pas le type attendu : on ne rigole pas avec le RUN....
	{
		usErreur = DEVIO_BAD_OBJECT ;
	}

return(usErreur);
}

USHORT UTWLiberationDevIOQuery(USHORT usRid, USHORT usLength, USHORT usPriority,
									  UTWPDU sPDUinfos, 
									  PDEVIO_SRV_HEADER psSrvDevIO,
									  PBYTE abyPdu,
									  PUSHORT pusLenDataPdu,
									  USHORT usAddressObjectMin,
									  USHORT usAddressObjectMax)
{
USHORT usErreur = DEVIO_OK;
PDEVIO_SRV_READWRITE psSrvWrite;
DEVIOIEDLLSENDRECEIVE  sSend;

	*pusLenDataPdu	= 0 ; // pas d'octet de données 
	psSrvWrite = (PDEVIO_SRV_READWRITE)psSrvDevIO;
	// la requête ne contient pas de données dans son champ  <data_liaison> :

	if(psSrvWrite->sObject[0].usType == DEVIO_DATA_BOOL) 
	{
		if(psSrvWrite->sObject[0].sValue.b == FALSE) 
		{
			// reservation : RESERVE = TRUE
			usErreur = DEVIO_OK ;
		}
		else if (psSrvWrite->sObject[0].sValue.b == TRUE) 
		{
			// liberation RESERVE = FALSE
			// ATTENTION il faut envoyer le bon code requête !!!

			memset( &sSend, 0, sizeof sSend );

			// INformation pour la couche inférieure LIAISON RESEAU UNITELWAY
			strcpy(sSend.aucEquipmentCallAddress,psSrvWrite->aucEquipmentCallAddress);
			strcpy(sSend.aucEquipmentAddress,psSrvWrite->aucEquipmentAddress);
			strcpy(sSend.aucEquipmentParameters,psSrvWrite->aucEquipmentParameters);
			strcpy(sSend.aucChannelInterface,psSrvWrite->sHeader.aucChannelInterface);
			strcpy(sSend.aucChannelAddress,psSrvWrite->sHeader.aucChannelAddress);
			// pas encore traité par la couche
			sSend.bProcess = FALSE;
			sSend.pNext = NULL; // pour être propre sur soi...
			// Pour association des questions DEVIO au réponse acquiitées à DEVIO
			sSend.psServerDevIORequest = (PDEVIO_SRV_HEADER)psSrvWrite;
			sSend.byIdQuestionReponse = UTWGetIdQuestion(psSrvWrite->aucEquipmentAddress);
			sSend.bDNS = FALSE;
			sSend.byCodeRequete = UTW_REQ_RESERVE ;
			sSend.usRid = usRid;
			sSend.usLength = usLength ;
			sSend.usPriority = usPriority;

			// mise à zéro par défaut
			memset(sSend.aucPDU,0,sizeof(sSend.aucPDU));

			sSend.aucPDU[UTW_PDU_OFFSET_REQUETE]	=  UTW_REQ_RESERVE;
				// catégorie prise par l'IE. par défaut APPLICATION_EXTERNE (superviseur)
			// modifiable par les arguments de l'IE
			sSend.aucPDU[UTW_PDU_OFFSET_CATEGORIE] = sUTW.byCategorie;		

			sSend.usPDULen = 2 ;	  // catégorie + code reqeuête	
			sSend.bResponse = FALSE ; //  n'est pas une réponse à une question issue du réseau..

			// emettre la requête à la couche inférieure
			usErreur = sUTW.UTWSend(&sSend);

			if(!usErreur )
			{
				// ne rien faire, la requête suit sont cours...
				usErreur = DEVIO_BUSY ;
			}
		}
		else
		{
			usErreur = DEVIO_DATA_ERROR ;
		}
	}
	else // pas le type attendu : on ne rigole pas avec le RUN....
	{
		usErreur = DEVIO_BAD_OBJECT ;
	}

return(usErreur);
}

USHORT UTWReservationNetResponse(USHORT usRid, USHORT usLength, USHORT usPriority,
							UTWPDU sPDUInfos, 
							PDEVIO_SRV_HEADER psSrvDevIO,
							PBYTE abyPdu,
							PUSHORT pusLenPDU)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED;
PDEVIO_SRV_READWRITE psSrvRead;

	psSrvRead = (PDEVIO_SRV_READWRITE)psSrvDevIO;

	// Réponse positive ou négative ?
	if(abyPdu[UTW_PDU_OFFSET_CODE_RESPONSE] == sPDUInfos.byCodeRespAck)
	{
		// la requête ne contient pas de données 
		usErreur = DEVIO_OK ;
	}
	else
	{
		usErreur = DEVIO_ACCES_DENIED ;
		// positionner l'état de toutes les données du Bloc
	}

return(usErreur);
}

USHORT UTWLiberationNetResponse(USHORT usRid, USHORT usLength, USHORT usPriority,
							UTWPDU sPDUInfos, 
							PDEVIO_SRV_HEADER psSrvDevIO,
							PBYTE abyPdu,
							PUSHORT pusLenPDU)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED;
PDEVIO_SRV_READWRITE psSrvRead;

	psSrvRead = (PDEVIO_SRV_READWRITE)psSrvDevIO;

	// Réponse positive ou négative ?
	if(abyPdu[UTW_PDU_OFFSET_CODE_RESPONSE] == sPDUInfos.byCodeRespAck)
	{
		// la requête ne contient pas de données 
		usErreur = DEVIO_OK ;
	}
	else
	{
		usErreur = DEVIO_ACCES_DENIED ;
		// positionner l'état de toutes les données du Bloc
	}

return(usErreur);
}

USHORT UTWReservationNetQuery(UTWPDU sPDUInfos,PBYTE abyPdu, PUSHORT pusLenPDU)
{
USHORT usErreur = DEVIO_ACCES_DENIED;

	*pusLenPDU = 0 ; // pas de données en réponse

	if(!bReserve)
	{
		// le serveur n'est ps réservé.. on reserve
		bReserve = TRUE ;
		usErreur = DEVIO_OK;
	}

return(usErreur);
}

USHORT UTWLiberationNetQuery(UTWPDU sPDUInfos,PBYTE abyPdu, PUSHORT pusLenPDU)
{
USHORT usErreur = DEVIO_OK;

	*pusLenPDU = 0 ; // pas de données en réponse

	bReserve = FALSE ;

return(usErreur);
}

USHORT UTWReservation(PSZ pszEqAdr, UTW_REQ_ACCES byService, 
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
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nReservation DevIO Query");
		usErreur = UTWReservationDevIOQuery(usRid, usLength, usPriority,
							sPDUInfos,psSrvDevIO,abyPdu,pusLenDataPdu,
							usAddressObjectMin,usAddressObjectMax);
		break;
	case UTW_NET_RESPONSE:
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nReservation Net response");
		// réponse formulée par une station à la question de DEVIO.
		usErreur = UTWReservationNetResponse(usRid, usLength, usPriority,
							sPDUInfos,psSrvDevIO,abyPdu,pusLenDataPdu);
		break;

	// DEVIO est serveur UNI-TE...

	case UTW_NET_QUERY:
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nReservation Net query");
		// Question issue d'une station UNI-TE sur le réseau de communication 
		// le PDU Question existe et on renseigne le PDU réponse pour le réseau, en consultant
		// la mémoire du serveur Interne simulé
		usErreur = UTWReservationNetQuery(sPDUInfos,abyPdu,pusLenDataPdu);
		break;
	default:
		break;
	}

return(usErreur);
}

USHORT UTWLiberation(PSZ pszEquipmentAdr,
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
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nLiberation DevIO Query");
		usErreur = UTWLiberationDevIOQuery(usRid, usLength, usPriority,
							sPDUInfos,psSrvDevIO,abyPdu,pusLenDataPdu,
							usAddressObjectMin,usAddressObjectMax);
		break;
	case UTW_NET_RESPONSE:
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nLiberation Net response");
		// réponse formulée par une station à la question de DEVIO.
		usErreur = UTWLiberationNetResponse(usRid, usLength, usPriority,
							sPDUInfos,psSrvDevIO,abyPdu,pusLenDataPdu);
		break;

	// DEVIO est serveur UNI-TE...

	case UTW_NET_QUERY:
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nLiberation Net query");
		// Question issue d'une station UNI-TE sur le réseau de communication 
		// le PDU Question existe et on renseigne le PDU réponse pour le réseau, en consultant
		// la mémoire du serveur Interne simulé
		usErreur = UTWLiberationNetQuery(sPDUInfos,abyPdu,pusLenDataPdu);
		break;
	default:
		break;
	}

return(usErreur);
}