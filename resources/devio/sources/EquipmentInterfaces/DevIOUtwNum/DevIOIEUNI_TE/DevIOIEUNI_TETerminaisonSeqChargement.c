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

USHORT UTWTerminaisonSeqChargementDevIOQuery(USHORT usRid, USHORT usLength, USHORT usPriority,
									  UTWPDU sPDUinfos, 
									  PDEVIO_SRV_HEADER psSrvDevIO,
									  PBYTE abyPdu,
									  PUSHORT pusLenDataPdu,
									  USHORT usAddressObjectMin,
									  USHORT usAddressObjectMax)
{
USHORT usErreur = DEVIO_OK;


	*pusLenDataPdu	= 0 ; // pas d'octet de données 

return(usErreur);
}


USHORT UTWTerminaisonSeqChargementNetResponse(
							USHORT usRid, USHORT usLength, USHORT usPriority,
							UTWPDU sPDUInfos, 
							PDEVIO_SRV_HEADER psSrvDevIO,
							PBYTE abyPdu,
							USHORT usLenPDU)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED;
PDEVIO_SRV_FILE psSrvFile;
USHORT usStateTransfert;

	psSrvFile = (PDEVIO_SRV_FILE)psSrvDevIO;

	// la réponse est parvenue : on décode et on acquitte le serveur DEVIO
		// Réponse positive ou négative ?
	if(abyPdu[UTW_PDU_OFFSET_CODE_RESPONSE] == sPDUInfos.byCodeRespAck)
	{

		// la requête contient dans son champ  <data_liaison> :
		// Etat		(byte)		: état du transfert
		// la requête contient en terme de données 
		//  l'état :
		//  0 = requête exécutée.
		//  4 = pas de fichier en cours de chargement
		//  11 = fichier détruit : le dernier bloc chargé ne se termine pas par LF
		//  20 = autre chargement en cours, erreur émetteur
		//  28 = erreur système
		if(abyPdu[UTW_PDU_OFFSET_FILE_STATE] == DEVIO_OK)
		{
			//  Ok fin de téléchargement dans le cas ou il n'y a aucun PB
			usErreur = DEVIO_OK ;
			// on positionne les variables du bloc associé :

			// ETAT = on arrête
			//usStateTransfert = DEVIO_TASK_STOP ;
			//%MODIF
			usStateTransfert = DEVIO_OK;
			// POURCENTAGE
			UTWSetValueDoubleInBlocFile(psSrvFile,UTW_PREFIXE_ADR_POURCENT_FILE_LOAD,100.0,DEVIO_OK,NULL);	

			// TRANSFER EN COURS = Faux
			UTWSetValueIntInBlocFile(psSrvFile,UTW_PREFIXE_ADR_IN_PROCESS,FALSE,DEVIO_OK,NULL);			
		}
		else if ( abyPdu[UTW_PDU_OFFSET_FILE_STATE] == UTW_ERROR_FILE_DELETED && psSrvFile->sFile.ulSize == 0xFFFFFFFF )
		{
			//  Ok fin de téléchargement dans le cas ou il n'y a aucun PB
			usErreur = DEVIO_OK;

			// TRANSFER EN COURS = Faux
			UTWSetValueIntInBlocFile(psSrvFile,UTW_PREFIXE_ADR_IN_PROCESS,FALSE,DEVIO_OK,NULL);			
		}
	}
	else
	{
		usErreur = DEVIO_NO_OK ;
		// on positionne les variables du bloc associé :
		// ETAT = erreur de la CN
		usStateTransfert = (USHORT)	abyPdu[UTW_PDU_OFFSET_CODE_RESPONSE];
		// POURCENTAGE = 0 car rien n'est considéré comme chargé en final
		UTWSetValueDoubleInBlocFile(psSrvFile,UTW_PREFIXE_ADR_POURCENT_FILE_LOAD,0.0,DEVIO_OK,NULL);	
	}

	UTWFinTransfert(usLength,usPriority,psSrvFile,usStateTransfert,usErreur );

return(usErreur);
}


USHORT UTWTerminaisonSeqChargementNetQuery(UTWPDU sPDUInfos,PBYTE abyPdu, PUSHORT pusLenPDU)
{
USHORT usErreur = DEVIO_OK;

	// la requête contient en terme de données 
	//  l'état :
	//  0 = requête exécutée.
	//  1 = fichier déjà existant
	//  2 = autre chargement ou modification de programme en cours
	//  3 = place mémoire inférieure à 128 octest
	//  10 = la CN n'est pas en état RAZ
	//  11 = numéro de programme incohérnt ou taille buffer ppp incorrecte
	//  21 = type de fichier non reconnu
	//  28 = erreur système

	// y-a-t-il un transfert en cours ?
	if(pNUMServerFile)
	{
		abyPdu[UTW_PDU_OFFSET_FILE_STATE- UTW_PDU_OFFSET_DATA_RESPONSE] = DEVIO_OK ;
		fclose(pNUMServerFile);
		pNUMServerFile = NULL ;

	}
	else
	{
		abyPdu[UTW_PDU_OFFSET_FILE_STATE- UTW_PDU_OFFSET_DATA_RESPONSE] = UTW_ERROR_FILE_CNRAZ ;
	}
	
	DevIOScreenMsg(DEVIO_SCR_YELLOW,"\n Terminate File Write Return code %u :",
							(USHORT)abyPdu[UTW_PDU_OFFSET_FILE_STATE- UTW_PDU_OFFSET_DATA_RESPONSE]);
	// la réponse contient qu'un octet de données (état du transfert)
	*pusLenPDU = 1 ;

return(usErreur);
}


USHORT UTWTerminaisonSeqChargement(PSZ pszEquipmentAdr,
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
		usErreur = UTWTerminaisonSeqChargementDevIOQuery(usRid, usLength, usPriority,
							sPDUInfos,psSrvDevIO,abyPdu,pusLenDataPdu,
							usAddressObjectMin,usAddressObjectMax);
		break;
	case UTW_NET_RESPONSE:
		// réponse formulée par une station à la question de DEVIO.
		usErreur = UTWTerminaisonSeqChargementNetResponse(usRid, usLength, usPriority,
							sPDUInfos,psSrvDevIO,abyPdu,*pusLenDataPdu);
		break;

	// DEVIO est serveur UNI-TE...

	case UTW_NET_QUERY:
		// Question issue d'une station UNI-TE sur le réseau de communication 
		// le PDU Question existe et on renseigne le PDU réponse pour le réseau, en consultant
		// la mémoire du serveur Interne simulé
		usErreur = UTWTerminaisonSeqChargementNetQuery(sPDUInfos,abyPdu,pusLenDataPdu);
		break;
	default:
		break;
	}

return(usErreur);
}