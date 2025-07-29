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

USHORT UTWLectureObjetsStructuresDevIOQuery(USHORT usRid, USHORT usLength, USHORT usPriority,
									  UTWPDU sPDUinfos, 
									  PDEVIO_SRV_HEADER psSrvDevIO,
									  PBYTE abyPdu,
									  PUSHORT pusLenDataPdu,
									  USHORT usAddressObjectMin,
									  USHORT usAddressObjectMax)
{
USHORT usErreur = DEVIO_OK;
PDEVIO_SRV_READWRITE psSrvRead;
INT iSegment, iObject, iQuantity, iElement;
PUSHORT pusWord;

	psSrvRead = (PDEVIO_SRV_READWRITE)psSrvDevIO;

	*pusLenDataPdu	= 0 ; // 

	// la requête contient les données suivantes dans son champ  <data_liaison> :
	// SEGMENT			:	(byte)		: Numéro d'espace logique des objets de même structure
	// OBJECT-ADRESS	:	(word)		: adresse de l'objet dans le segment
	// ELEMENT-ADDRESS  :   (byte)		: adresse de l'élément dans l'objet
	// QUANTITY			:	(word)		: nombre d'éléments consécutifs à lire	

	// les informations sont dans un bloc DEVIO : l'adresse du BLOC précise
	// le SEGMENT, l'OBJECT-ADDRESS et l'ELEMENT
	// 	@bloc = Sxxx Oxxx Exxx 
	//  paramètres optionnels du bloc : QNNNN = Quantité à lire si les objets sont de taille
	//  très spécifiques.

	// valeur du SEGMENT
	usErreur = DevIOStringParameterSlash2Int(psSrvRead->aucBlocAddress, 
											UTW_NUMPREFIXE_ADR_SEGMENT,0,&iSegment);
	if(!usErreur)
	{
		// valeur de l'OBJET
		usErreur = DevIOStringParameterSlash2Int(psSrvRead->aucBlocAddress, 
												UTW_NUMPREFIXE_ADR_OBJECT,0,&iObject);
		if(!usErreur)
		{
			// valeur de l'ELEMENT
			usErreur = DevIOStringParameterSlash2Int(psSrvRead->aucBlocAddress, 
											UTW_NUMPREFIXE_ADR_ELEMENT,0,&iElement);
			if(!usErreur)
			{
				// valeur du NOMBRE d'éléments consécutifs
				usErreur = DevIOStringParameter2Int(psSrvRead->aucBlocParameters, 
										UTW_PREFIXE_PARAM_QUANTITY,0,&iQuantity);

				if(!usErreur)
				{
					// Encodage des datas PDU
					abyPdu[0] = (BYTE)iSegment;			// SEGMENT
					
					pusWord = (PUSHORT)&abyPdu[1] ;		// OBJECT ADDRESS
					*pusWord = (USHORT)iObject ;
	
					abyPdu[3] = (BYTE)iElement;				
											
					pusWord = (PUSHORT)&abyPdu[4] ;		// QUANTITY
					*pusWord = (USHORT)iQuantity ;

					*pusLenDataPdu = 6 ;		// taille des datas PDU = 6
				}
			}
		}
	}

return(usErreur);
}


USHORT UTWLectureObjetsStructuresNetResponse(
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
		// la requête est construite comme suit pour le champs de données :
		//	RESERVE		: (byte)			:	réservé
		//  DATA		: (Array of bytes)	: tableau des objets

		// l'adressage des données d'une trame d'object structurés est exprimé 
		// suivant les conventions d'adressage banalisé de DEVIO.
		// appel à la fonction du KIT.

		usErreur = DevIOPDUCommonDecoding(DEVIO_PDU_INTEL_CODING, DEVIO_MAX_IOTYPE,
										*pusLenPDU,
										&abyPdu[UTW_PDU_OFFSET_DATA_RESPONSE+1],
										psSrvRead);
	}
	else
	{
		usErreur = DEVIO_ACCES_DENIED ;
	}

return(usErreur);
}


USHORT UTWLectureObjetsStructuresNetQuery(UTWPDU sPDUInfos,PBYTE abyPdu, PUSHORT pusLenPDU)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n:ReadStructuresObjectsNetQuery [%x]",sPDUInfos.byCodeRequete);

	usErreur = UTWPDUSimul(abyPdu,pusLenPDU);

return(usErreur);
}


USHORT UTWLectureObjetsStructures(PSZ pszEquipmentAdr,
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
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nRead Structures Objets Devio query");
		// demande issue de DEVIO : le PDU de question est à créer et émettre
		usErreur = UTWLectureObjetsStructuresDevIOQuery(usRid, usLength, usPriority,
							sPDUInfos,psSrvDevIO,abyPdu,pusLenDataPdu,
							usAddressObjectMin,usAddressObjectMax);
		break;
	case UTW_NET_RESPONSE:
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nRead Structures Objets Net Response");
		// réponse formulée par une station à la question de DEVIO.
		usErreur = UTWLectureObjetsStructuresNetResponse(usRid, usLength, usPriority,
							sPDUInfos,psSrvDevIO,abyPdu,pusLenDataPdu);
		break;

	// DEVIO est serveur UNI-TE...

	case UTW_NET_QUERY:
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nRead Structures Objets Net Query");		
		// Question issue d'une station UNI-TE sur le réseau de communication 
		// le PDU Question existe et on renseigne le PDU réponse pour le réseau, en consultant
		// la mémoire du serveur Interne simulé
		usErreur = UTWLectureObjetsStructuresNetQuery(sPDUInfos,abyPdu,pusLenDataPdu);
		break;
	default:
		break;
	}

return(usErreur);
}