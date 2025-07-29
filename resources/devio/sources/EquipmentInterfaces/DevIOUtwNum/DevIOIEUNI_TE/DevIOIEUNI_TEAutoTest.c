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

USHORT UTWAutoTestDevIOQuery(USHORT usRid, USHORT usLength, USHORT usPriority,
									  UTWPDU sPDUinfos, 
									  PDEVIO_SRV_HEADER psSrvDevIO,
									  PBYTE abyPdu,
									  PUSHORT pusLenDataPdu,
									  USHORT usAddressObjectMin,
									  USHORT usAddressObjectMax)
{
USHORT usErreur = DEVIO_BAD_CONFIG;
PUSHORT pusTestSpecific;
PDEVIO_SRV_READWRITE psSrvRead;
USHORT usCmp;	

	psSrvRead = (PDEVIO_SRV_READWRITE)psSrvDevIO;
	// la requête contient dans son champ  <data_liaison> :
	//	TEST TYPE	:	(byte)		: défaut 0
	//  DETAIL		:   (word)		: dépend du test type

	abyPdu[0] = 0 ; // par défaut TEST TYPE

	for(usCmp = 0 ; usCmp < psSrvRead->usNumberOfData ; usCmp++)
	{
		// provisoirement donnée inattendu.. puis
		psSrvRead->sObject[usCmp].usState = DEVIO_BAD_CONFIG ;

		// prendre l'adresse  de l'objet dans l'équipement
		if(strstr(psSrvRead->sObject[usCmp].aucAddress,UTW_PREFIXE_ADR_TEST_SPECIFIC))
		{
			if( (psSrvRead->sObject[usCmp].usType >= DEVIO_DATA_BOOL) &&
				(psSrvRead->sObject[usCmp].usType <= DEVIO_DATA_SHORT) )
			{
				pusTestSpecific		= (PUSHORT)&abyPdu[1] ;	// SPECIFIC
				
				// l'union fait la force.....
				*pusTestSpecific	= psSrvRead->sObject[usCmp].sValue.us ;

				*pusLenDataPdu	= 3 ; // trois octets de données = TEST TYPE (1) + DETAIL (2)
				usErreur = psSrvRead->sObject[usCmp].usState = DEVIO_OK ;

				/*usErreur = DevIOPDUCommonEncoding(
										  DEVIO_PDU_MIXTE_CODING, 
										  DEVIO_MAX_IOTYPE, // tous les types du BLOC
										  psSrvRead,		// DEVIO_OUTPUT et
										  psSrvRead->usNumberOfData,		// 
										  &abyPdu[UTW_PDU_OFFSET_DATA_RESPONSE],
										  pusLenDataPdu);		// derrière la QUANTITY*/
				//*pusLenDataPdu += 3;
			}
			else
			{
				// mise à jour de l'état
				usErreur = psSrvRead->sObject[usCmp].usState = DEVIO_BAD_OBJECT ;
			}
		}

		if(strstr(psSrvRead->sObject[usCmp].aucAddress,UTW_PREFIXE_ADR_TEST_TYPE))
		{
			if( (psSrvRead->sObject[usCmp].usType >= DEVIO_DATA_BOOL) &&
				(psSrvRead->sObject[usCmp].usType <= DEVIO_DATA_SHORT) )
			{
				usErreur = psSrvRead->sObject[usCmp].usState = DEVIO_OK ;				
				abyPdu[0] = psSrvRead->sObject[usCmp].sValue.by;	// TEST TYPE
			}
		}
	}

return(usErreur);
}


USHORT UTWAutoTestNetResponse(
							USHORT usRid, USHORT usLength, USHORT usPriority,
							UTWPDU sPDUInfos, 
							PDEVIO_SRV_HEADER psSrvDevIO,
							PBYTE abyPdu,
							PUSHORT pusLenPDU)
{
USHORT usErreur = DEVIO_OK;
PDEVIO_SRV_READWRITE psSrvRead;
USHORT usCmp;	

	psSrvRead = (PDEVIO_SRV_READWRITE)psSrvDevIO;

	// la réponse est parvenue : on décode et on acquitte le serveur DEVIO
	// la requête contient dans son champ  <data_liaison> :
	// PASS		:	(byte)	: TEST OK : 0 sinon code spécific
	// DETAIL	:	(word)	: code spécific
	
	if(abyPdu[UTW_PDU_OFFSET_CODE_RESPONSE] == sPDUInfos.byCodeRespAck)
	{
		for(usCmp = 0 ; usCmp < psSrvRead->usNumberOfData ; usCmp++)
		{
			// prendre l'adresse  de l'objet dans l'équipement
			if(strstr(psSrvRead->sObject[usCmp].aucAddress,UTW_PREFIXE_ADR_TEST_PASS))
			{
				if( (psSrvRead->sObject[usCmp].usType >= DEVIO_DATA_BOOL) &&
					(psSrvRead->sObject[usCmp].usType <= DEVIO_DATA_SHORT) )
				{			
	  				// l'union fait la sauce et la force..
					// on obtient le PASS
					psSrvRead->sObject[usCmp].sValue.by = abyPdu[UTW_PDU_OFFSET_DATA_RESPONSE] ;
					psSrvRead->sObject[usCmp].usState = DEVIO_OK ;
				}
				else
				{
					// mise à jour de l'état
					usErreur = psSrvRead->sObject[usCmp].usState = DEVIO_BAD_OBJECT ;
				}
			}

			if(strstr(psSrvRead->sObject[usCmp].aucAddress,UTW_PREFIXE_ADR_TEST_DETAIL))
			{
				if( (psSrvRead->sObject[usCmp].usType >= DEVIO_DATA_BOOL) &&
					(psSrvRead->sObject[usCmp].usType <= DEVIO_DATA_SHORT) )
				{

				   usErreur = DevIOPDUCommonDecoding(DEVIO_PDU_INTEL_CODING, DEVIO_MAX_IOTYPE,
											 		  psSrvRead->usNumberOfData,
											 		  &abyPdu[UTW_PDU_OFFSET_DATA_RESPONSE+1],
											 		  psSrvRead);

					// l'union fait la sauce et la force..
					// on obtient le DETAIL
					psSrvRead->sObject[usCmp].sValue.us = *((PUSHORT)&abyPdu[UTW_PDU_OFFSET_DATA_RESPONSE+1]) ;
					psSrvRead->sObject[usCmp].usState = DEVIO_OK ;
				}
				else
				{
					// mise à jour de l'état
					usErreur = psSrvRead->sObject[usCmp].usState = DEVIO_BAD_OBJECT ;
				}
			}
		}
	}
	else
	{
		usErreur = 	DEVIO_ACCES_DENIED;
	}

return(usErreur);
}


USHORT UTWAutoTestNetQuery(UTWPDU sPDUInfos,PBYTE abyPdu, PUSHORT pusLenPDU)
{
USHORT usErreur = DEVIO_OK;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n:ReadInternalMotWordQuery [%x]",sPDUInfos.byCodeRequete);
	
	usErreur = UTWPDUSimul(abyPdu,pusLenPDU);

	// la requête contient dans son champ  <data_liaison> :
	// la requête contient dans son champ  <data_liaison> :
	// PASS		:	(byte)	: TEST OK : 0 sinon code spécific
	// DETAIL	:	(word)	: code spécific
	
	*pusLenPDU = 3 ; // trois octets en retour..

return(usErreur);
}


USHORT UTWAutoTest(PSZ pszEquipmentAdr,UTW_REQ_ACCES byService, 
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
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nAuto Test DevIO Query");
		// demande issue de DEVIO : le PDU de question est à créer et émettre
		usErreur = UTWAutoTestDevIOQuery(usRid, usLength, usPriority,
							sPDUInfos,psSrvDevIO,abyPdu,pusLenDataPdu,
							usAddressObjectMin,usAddressObjectMax);
		break;
	case UTW_NET_RESPONSE:
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nAuto Test Net response");
		// réponse formulée par une station à la question de DEVIO.
		usErreur = UTWAutoTestNetResponse(usRid, usLength, usPriority,
							sPDUInfos,psSrvDevIO,abyPdu,pusLenDataPdu);
		break;

	// DEVIO est serveur UNI-TE...

	case UTW_NET_QUERY:
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nAuto Test Net query");
		// Question issue d'une station UNI-TE sur le réseau de communication 
		// le PDU Question existe et on renseigne le PDU réponse pour le réseau, en consultant
		// la mémoire du serveur Interne simulé
		usErreur = UTWAutoTestNetQuery(sPDUInfos,abyPdu,pusLenDataPdu);
		break;
	default:
		break;
	}

return(usErreur);
}