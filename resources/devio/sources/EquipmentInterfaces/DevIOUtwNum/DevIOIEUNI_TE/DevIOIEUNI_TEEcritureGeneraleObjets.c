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

USHORT UTWEcritureGeneraleObjetsDevIOQuery(USHORT usRid, USHORT usLength, USHORT usPriority,
									  UTWPDU sPDUinfos, 
									  PDEVIO_SRV_HEADER psSrvDevIO,
									  PBYTE abyPdu,
									  PUSHORT pusLenDataPdu,
									  USHORT usAddressObjectMin,
									  USHORT usAddressObjectMax)
{
USHORT usErreur = DEVIO_OK;
PDEVIO_SRV_READWRITE psSrvWrite;
INT iSegment, iObject, iQuantity,iType ;
PUSHORT pusWord;

	psSrvWrite = (PDEVIO_SRV_READWRITE)psSrvDevIO;

	// la requête contient les données suivantes dans son champ  <data_liaison> :
	// SEGMENT			:	(byte)		: Numéro d'espace logique des objets de même structure
	// TYPE				:	(byte)		: spécifque au type d'object
	// OBJECT-ADRESS	:	(word)		: adresse de l'objet dans le segment
	// QUANTITY			:	(word)		: nombre d'éléments consécutifs à écrire	
	// DATA				:    (array of bytes) : tableau d'objets

	// les informations sont dans un bloc DEVIO : l'adresse du BLOC précise
	// le SEGMENT, l'OBJECT-ADDRESS,. Le champs paramètre du bloc
	// précise le nombre d'objets à Ecrire QUANTITY (NNNN)

	// 	@bloc = [Sxxx] [Oxxx]  
	//  paramètres du bloc : [QNNNN]

	// valeur du SEGMENT
	usErreur = DevIOStringParameterSlash2Int(psSrvWrite->aucBlocAddress, 
											UTW_NUMPREFIXE_ADR_SEGMENT,0,&iSegment);
	if(!usErreur)
	{
		// valeur de l'OBJET
		usErreur = DevIOStringParameterSlash2Int(psSrvWrite->aucBlocAddress, 
												UTW_NUMPREFIXE_ADR_OBJECT,0,&iObject);
		if(!usErreur)
		{
			// valeur de l'ELEMENT
			// valeur du NOMBRE d'éléments consécutifs
			usErreur = DevIOStringParameter2Int(psSrvWrite->aucBlocParameters, 
												UTW_PREFIXE_PARAM_QUANTITY,0,&iQuantity);


			if(!usErreur)
			{
				// type d'object (Mot, double mot)...
				usErreur = DevIOStringParameter2Int(psSrvWrite->aucBlocParameters, 
										UTW_PREFIXE_PARAM_TYPE,0,&iType);
				if(!usErreur)
				{
					// Encodage des datas PDU
					abyPdu[0] = (BYTE)iSegment; // SEGMENT
					abyPdu[1] = (BYTE)iType ;	// Type d'object
					
					pusWord = (PUSHORT)&abyPdu[2] ;		// OBJECT ADDRESS
					*pusWord = (USHORT)iObject ;

					pusWord = (PUSHORT)&abyPdu[4] ;		// QUANTITY
					*pusWord = (USHORT)iQuantity ;

					// on encode les éléments les us à la suite des autres
					// l'adressage des données d'une trame d'object structurés est exprimé 
					// suivant les conventions d'adressage banalisé de DEVIO.
					// appel à la fonction du KIT.
					usErreur = DevIOPDUCommonEncoding(
											 DEVIO_PDU_INTEL_CODING, 
											 DEVIO_MAX_IOTYPE, // tous les types du BLOC
											 psSrvWrite,		// DEVIO_OUTPUT et
											 UTW_MAX_SIZE_PDU-6,		// 
											 &abyPdu[6],
											 pusLenDataPdu);		// derrière la QUANTITY


					*pusLenDataPdu += 6 ; // Attention la fonction d'encodage retourne le
									 // nombre d'octets encodés.. Il faut tenir compte
									 // des octets SEGMENT à QUANTITY..
				}
			}
		}

	}

return(usErreur);
}


USHORT UTWEcritureObjetsNumDevIOQuery(USHORT usRid, USHORT usLength, USHORT usPriority,
									  UTWPDU sPDUinfos, 
									  PDEVIO_SRV_HEADER psSrvDevIO,
									  PBYTE abyPdu,
									  PUSHORT pusLenDataPdu,
									  USHORT usAddressObjectMin,
									  USHORT usAddressObjectMax)
{
USHORT usErreur = DEVIO_OK;
PDEVIO_SRV_READWRITE psSrvWrite;
INT iSegment, iObject, iQuantity,iType ;
PUSHORT pusWord;

	psSrvWrite = (PDEVIO_SRV_READWRITE)psSrvDevIO;

	// la requête contient les données suivantes dans son champ  <data_liaison> :
	// SEGMENT			:	(byte)		: Numéro d'espace logique des objets de même structure
	// TYPE				:	(byte)		: spécifque au type d'object
	// OBJECT-ADRESS	:	(word)		: adresse de l'objet dans le segment
	// QUANTITY			:	(word)		: nombre d'éléments consécutifs à écrire	
	// DATA				:    (array of bytes) : tableau d'objets

	// les informations sont dans un bloc DEVIO : l'adresse du BLOC précise
	// le SEGMENT, l'OBJECT-ADDRESS,. Le champs paramètre du bloc
	// précise le nombre d'objets à Ecrire QUANTITY (NNNN)

	// 	@bloc = [Sxxx] [Oxxx]  
	//  paramètres du bloc : [QNNNN]

	usErreur = DevIOStringNumAddress(psSrvWrite->aucBlocAddress, &iSegment, &iObject, &iType);
	if(!usErreur)
	{
		// valeur de l'ELEMENT
		// valeur du NOMBRE d'éléments consécutifs
		usErreur = DevIOStringParameter2Int(psSrvWrite->aucBlocParameters, 
											UTW_PREFIXE_PARAM_QUANTITY,0,&iQuantity);


		if(!usErreur)
		{
			if (iType == -1)
			{
				// type d'object (Mot, double mot)...
				usErreur = DevIOStringParameter2Int(psSrvWrite->aucBlocParameters, 
										UTW_PREFIXE_PARAM_TYPE,0,&iType);
			}

			if(!usErreur)
			{
				// Encodage des datas PDU
				abyPdu[0] = (BYTE)iSegment; // SEGMENT
				abyPdu[1] = (BYTE)iType ;	// Type d'object
				
				pusWord = (PUSHORT)&abyPdu[2] ;		// OBJECT ADDRESS
				*pusWord = (USHORT)iObject ;

				pusWord = (PUSHORT)&abyPdu[4] ;		// QUANTITY
				*pusWord = (USHORT)iQuantity ;

				// on encode les éléments les us à la suite des autres
				// l'adressage des données d'une trame d'object structurés est exprimé 
				// suivant les conventions d'adressage banalisé de DEVIO.
				// appel à la fonction du KIT.
				usErreur = DevIOPDUCommonEncoding(
										 DEVIO_PDU_INTEL_CODING, 
										 DEVIO_MAX_IOTYPE, // tous les types du BLOC
										 psSrvWrite,		// DEVIO_OUTPUT et
										 UTW_MAX_SIZE_PDU-6,		// 
										 &abyPdu[6],
										 pusLenDataPdu);		// derrière la QUANTITY


				*pusLenDataPdu += 6 ; // Attention la fonction d'encodage retourne le
								 // nombre d'octets encodés.. Il faut tenir compte
								 // des octets SEGMENT à QUANTITY..
			}
		}
	}

return(usErreur);
}


USHORT UTWEcritureGeneraleObjetsNetResponse(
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
		usErreur = DEVIO_OK ;
	}
	else
	{
		usErreur = DEVIO_ACCES_DENIED ;
	}

return(usErreur);
}


USHORT UTWEcritureGeneraleObjetsNetQuery(UTWPDU sPDUInfos,PBYTE abyPdu, PUSHORT pusLenPDU)
{
USHORT usErreur = DEVIO_OK;
	
	// pas de données en retour
	UTWPDUDump(abyPdu,*pusLenPDU);

return(usErreur);
}


USHORT UTWEcritureGeneraleObjets(PSZ pszEquipmentAdr,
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
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nWrite General objets DevIO query");		
		// demande issue de DEVIO : le PDU de question est à créer et émettre
		usErreur = UTWEcritureGeneraleObjetsDevIOQuery(usRid, usLength, usPriority,
							sPDUInfos,psSrvDevIO,abyPdu,pusLenDataPdu,
							usAddressObjectMin,usAddressObjectMax);
		break;
	case UTW_NET_RESPONSE:
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nWrite General objets Net response");		

		// réponse formulée par une station à la question de DEVIO.
		usErreur = UTWEcritureGeneraleObjetsNetResponse(usRid, usLength, usPriority,
							sPDUInfos,psSrvDevIO,abyPdu,pusLenDataPdu);
		break;

	// DEVIO est serveur UNI-TE...

	case UTW_NET_QUERY:
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nWrite General objets Net Query :");		
		// Question issue d'une station UNI-TE sur le réseau de communication 
		// le PDU Question existe et on renseigne le PDU réponse pour le réseau, en consultant
		// la mémoire du serveur Interne simulé
		usErreur = UTWEcritureGeneraleObjetsNetQuery(sPDUInfos,abyPdu,pusLenDataPdu);
		break;
	default:
		break;
	}

return(usErreur);
}


USHORT UTWEcritureObjetsNum(PSZ pszEquipmentAdr,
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
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nWrite General objets DevIO query");		
		// demande issue de DEVIO : le PDU de question est à créer et émettre
		usErreur = UTWEcritureObjetsNumDevIOQuery(usRid, usLength, usPriority,
							sPDUInfos,psSrvDevIO,abyPdu,pusLenDataPdu,
							usAddressObjectMin,usAddressObjectMax);
		break;
	case UTW_NET_RESPONSE:
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nWrite General objets Net response");		

		// réponse formulée par une station à la question de DEVIO.
		usErreur = UTWEcritureGeneraleObjetsNetResponse(usRid, usLength, usPriority,
							sPDUInfos,psSrvDevIO,abyPdu,pusLenDataPdu);
		break;

	// DEVIO est serveur UNI-TE...

	case UTW_NET_QUERY:
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nWrite General objets Net Query :");		
		// Question issue d'une station UNI-TE sur le réseau de communication 
		// le PDU Question existe et on renseigne le PDU réponse pour le réseau, en consultant
		// la mémoire du serveur Interne simulé
		usErreur = UTWEcritureGeneraleObjetsNetQuery(sPDUInfos,abyPdu,pusLenDataPdu);
		break;
	default:
		break;
	}

return(usErreur);
}
