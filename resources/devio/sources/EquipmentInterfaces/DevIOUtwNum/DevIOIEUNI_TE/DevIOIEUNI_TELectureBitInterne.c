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

USHORT UTWLectureBitInterneDevIOQuery(USHORT usRid, USHORT usLength, USHORT usPriority,
									  UTWPDU sPDUinfos, 
									  PDEVIO_SRV_HEADER psSrvDevIO,
									  PBYTE abyPdu,
									  PUSHORT pusLenDataPdu,
									  USHORT usAddressObjectMin,
									  USHORT usAddressObjectMax)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED;
PUSHORT pusAdress;
INT iAddressBit;
PDEVIO_SRV_READWRITE psSrvRead;
	
	psSrvRead = (PDEVIO_SRV_READWRITE)psSrvDevIO;
	// la requête contient dans son champ  <data_liaison> :
	//	BIT_NUMBER	:	(word)		: numéro de bit à lire

	// prendre l'adresse  de l'objet dans l'équipement
	usErreur = DevIOStringParameter2Int(psSrvRead->sObject[0].aucAddress,
										UTW_PREFIXE_ADR_BIT_INTERNE,0,&iAddressBit );
	if(!usErreur)
	{
		pusAdress		= (PUSHORT)abyPdu ;
		*pusAdress		= (USHORT)iAddressBit;
		*pusLenDataPdu	= 2 ; // deux octets de données = adresse sur un WORD
	}

return(usErreur);
}


USHORT UTWLectureBitInterneNetResponse(
							USHORT usRid, USHORT usLength, USHORT usPriority,
							UTWPDU sPDUInfos, 
							PDEVIO_SRV_HEADER psSrvDevIO,
							PBYTE abyPdu,
							PUSHORT pusLenPDU)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED;
BYTE byValue, byForce ;
INT iAddressBit,usRang ;
PDEVIO_SRV_READWRITE psSrvRead;
USHORT usCmp;
BOOL bValueInPDU;

	psSrvRead = (PDEVIO_SRV_READWRITE)psSrvDevIO;

	// la réponse est parvenue : on décode et on acquitte le serveur DEVIO
	// la lecture est de type BLOC : 8 bits peuvent être lus simultanément
	// pour chaque bit, il est possile d'otenir sa valeur mais également son forçage
	
	// la requête contient dans son champ  <data_liaison> :
	// VALUE	: (byte)	: le BIT-NUMBER demandé est le bit de rang (BIT-NUMBER modulo 8) de VALUE
	// FORCAGE	: (byte)	: Inficateur de forçage des bits (1= forcé, 0 = non forcé)
	
	if(abyPdu[UTW_PDU_OFFSET_CODE_RESPONSE] == sPDUInfos.byCodeRespAck)
	{
		byValue = abyPdu[UTW_PDU_OFFSET_DATA_RESPONSE] ;
		byForce = abyPdu[UTW_PDU_OFFSET_DATA_RESPONSE+1] ;

		for(usCmp = 0 ; usCmp < psSrvRead->usNumberOfData ; usCmp++)
		{
			// prendre l'adresse  de l'objet dans l'équipement
			usErreur = DevIOStringParameter2Int(psSrvRead->sObject[usCmp].aucAddress,
										UTW_PREFIXE_ADR_BIT_INTERNE,0,&iAddressBit );
			if(!usErreur)
			{
				// on demande la valeur du BIT

				// rang du bit demandé
				usRang = (iAddressBit % 8 ) ;

				// dans le bloc, les informations associées aux valeurs sont de même prefixe 
				// que le prefixe d'adressage réservé pour le bloc... à suivre..
				//
				// isoler le BIT associé à la valeur
				bValueInPDU = (BOOL)((byValue >> usRang) & 0x01)  ;
				// mettre à jour la valeur en tenant compte de son type demandé (DEVIO_DATA_BOOL .... DEVIO_DATA_DOUBLE)

				psSrvRead->sObject[usCmp].sValue.b = bValueInPDU;

				if( (psSrvRead->sObject[usCmp].usType >= DEVIO_DATA_BOOL) &&
					(psSrvRead->sObject[usCmp].usType <= DEVIO_DATA_SHORT) )
				{
					psSrvRead->sObject[usCmp].usState = DEVIO_OK ;
				}
				else
				{
					// mise à jour de l'état
					psSrvRead->sObject[usCmp].usState = DEVIO_BAD_OBJECT ;
				}
			}
			else
			{
				// prendre l'adresse  de l'objet dans l'équipement
				usErreur = DevIOStringParameter2Int(psSrvRead->sObject[usCmp].aucAddress,
									UTW_PREFIXE_ADR_FORCAGE_BIT_INTERNE,0,&iAddressBit );
				if(!usErreur)
				{
					// on demande la valeur du FORCAGE

					// rang du bit demandé
					usRang = (iAddressBit % 8 ) ;

					// dans le bloc, les informations associées aux valeurs sont de même prefixe 
					// que le prefixe d'adressage réservé pour le bloc... à suivre..
					//
					// isoler le BIT associé à la valeur
					bValueInPDU = (BOOL)((byValue >> usRang) & 0x01)  ;
					// mettre à jour la valeur en tenant compte de son type demandé (DEVIO_DATA_BOOL .... DEVIO_DATA_DOUBLE)
					psSrvRead->sObject[0].sValue.b = bValueInPDU;

					if( (psSrvRead->sObject[0].usType >= DEVIO_DATA_BOOL) &&
						(psSrvRead->sObject[0].usType <= DEVIO_DATA_SHORT) )
					{
						psSrvRead->sObject[usCmp].usState = DEVIO_OK ;
					}
					else
					{
						// mise à jour de l'état
						psSrvRead->sObject[usCmp].usState = DEVIO_BAD_OBJECT ;
					}
				}
				else
				{
					psSrvRead->sObject[usCmp].usState = usErreur ;
				}
			}
		}

		usErreur = DEVIO_OK ; // l'équipement est OK et les états sont positionnées
	}
	else
	{
		usErreur = 	DEVIO_ACCES_DENIED;
	}

return(usErreur);
}


USHORT UTWLectureBitInterneNetQuery(UTWPDU sPDUInfos,PBYTE abyPdu, PUSHORT pusLenPDU)
{
USHORT usErreur = DEVIO_OK;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n:ReadInternalBitNetQuery [%x]",sPDUInfos.byCodeRequete);
	
	usErreur = UTWPDUSimul(abyPdu,pusLenPDU);

	// la requête contient dans son champ  <data_liaison> :
	// VALUE	: (byte)	: le BIT-NUMBER demandé est le bit de rang (BIT-NUMBER modulo 8) de VALUE
	// FORCAGE	: (byte)	: Inficateur de forçage des bits (1= forcé, 0 = non forcé)
	*pusLenPDU = 2 ; // deux octets en retour..

return(usErreur);
}


USHORT UTWLectureBitInterne(PSZ pszEquipmentAdr,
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
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nRead internal Bit DevIO Query");
		// demande issue de DEVIO : le PDU de question est à créer et émettre
		usErreur = UTWLectureBitInterneDevIOQuery(usRid, usLength, usPriority,
							sPDUInfos,psSrvDevIO,abyPdu,pusLenDataPdu,
							usAddressObjectMin,usAddressObjectMax);
		break;
	case UTW_NET_RESPONSE:
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nRead internal Bit Net response");
		// réponse formulée par une station à la question de DEVIO.
		usErreur = UTWLectureBitInterneNetResponse(usRid, usLength, usPriority,
							sPDUInfos,psSrvDevIO,abyPdu,pusLenDataPdu);
		break;

	// DEVIO est serveur UNI-TE...

	case UTW_NET_QUERY:
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nRead  internal Bit Net query");
		// Question issue d'une station UNI-TE sur le réseau de communication 
		// le PDU Question existe et on renseigne le PDU réponse pour le réseau, en consultant
		// la mémoire du serveur Interne simulé
		usErreur = UTWLectureBitInterneNetQuery(sPDUInfos,abyPdu,pusLenDataPdu);
		break;
	default:
		break;
	}

return(usErreur);
}