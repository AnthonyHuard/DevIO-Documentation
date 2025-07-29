//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: (33) 1 69 18 73 00				              |
//                      Fax:   (33) 1 69 07 85 53					          |
//                                                                            |
//                     Copyright (C) TECHNILOG 2005							  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------
/******************************************************************************/
/**																		     **/
/** FILE NAME: DEVIOWitDivers.c								V1.0		 **/	
/**																		     **/
/**   COMMENTS:															     **/
/**																		     **/
/**  Fct divers des WIT.
/**																		     **/
/**																			 **/
/**		WINDOWS :		
/**																		     **/
/**   REFERENCES  :														     **/
/**																		     **/
/** (c) Technilog - Gif Sur Yvette -							2005		 **/
/**--------------------------------------------------------------------------**/																	
/**	Historicals Informations :												 **/
/******************************************************************************/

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
#include "DevIOKitXmlTimeZone.h"

#include "DevIOIEWitnet.h"

extern DEVIO_WIT_GLOBAL_INFOS sDevioIEWit;
extern CHAR pszRepDataBase[MAX_PATH];

//----------------------------------------------------------------------------
//    FONCTION :
//       RemplaceVirguleParPoint()
//
//    DESCRIPTION :
//		Remplace le caractère , par le caractère .
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
VOID RemplaceVirguleParPoint(PBYTE pbyValeur, USHORT usLng)
{
	USHORT	usInd;

	for(usInd = 0; usInd<usLng; usInd++)
	{
		if(pbyValeur[usInd] == CAR_VIRGULE)
		{
			pbyValeur[usInd] = CAR_POINT;
		}
	}
}

//----------------------------------------------------------------------------
//    FONCTION :
//       RemplacePointParVirgule()
//
//    DESCRIPTION :
//		Remplace le caractère . par le caractère ,
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
VOID RemplacePointParVirgule(PBYTE pbyValeur, USHORT usLng)
{
	USHORT	usInd;

	for(usInd = 0; usInd<usLng; usInd++)
	{
		if(pbyValeur[usInd] == CAR_POINT)
		{
			pbyValeur[usInd] = CAR_VIRGULE;
		}
	}
}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITNotifyEquipmentStatus()
//
//    DESCRIPTION :
//		Informe du status de communication d'un WIT
//
//    PARAMETRES:
//		_DEVIO_OBJECT_HANDLE : handle
//		USHORT : Status
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------

VOID WITNotifyEquipmentStatus(	_DEVIO_OBJECT_HANDLE hObjectHandle,
									USHORT usStatus, BOOL bHeritage)
{
DEVIO_SRV_STATUS sSrvStatus;

	memset(&sSrvStatus,0,sizeof(sSrvStatus));

	// identité de l'objet pour le serveur
	sSrvStatus.sObjectId.hObjectHandle	= hObjectHandle;
	sSrvStatus.sObjectId.usObjectType	= DEVIO_EQUIPMENT ;

	sSrvStatus.bHeritage = bHeritage ;

	strcpy(sSrvStatus.sObjectId.aucName,""); //	strcpy(sSrvStatus.sObjectId.aucName,pszNameEquipment);
	
	sSrvStatus.sStatus.usEquipment = usStatus ;

	// dump écran de la requête
	DevIOScreenReq(DEVIO_RESPONSE, DEVIO_RID_STATUS,&sSrvStatus);
	// acquittement du service 
	DevIOReqSend(sDevioIEWit.aucServerName,DEVIO_RID_STATUS,&sSrvStatus,sizeof(sSrvStatus),
							DEVIO_PRIORITY_MIDLE_LOW);
}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITReturnStatusDevio()
//
//    DESCRIPTION :
//		retourne l'etat au sens Devio par rapport au status WIT
//
//    PARAMETRES:
//		USHORT : StatusWIT
//
//    CODE DE RETOUR :
//		USHORT : StatusDevio
//
//----------------------------------------------------------------------------
USHORT WITReturnStatusDevio(USHORT usStateWIT)
{
	USHORT usStateDevio;

	switch (usStateWIT)
	{
	// OK
	case 0:
		usStateDevio = DEVIO_OK;
		break;
	// NO DATA
	case 1:
		usStateDevio = DEVIO_NO_DATA;
		break;
	// le systeme est occupe et ne repond pas
	case 2:
		usStateDevio = DEVIO_BUSY;
		break;
	// Erreur dans le controle du checksum
	case 130:
		usStateDevio = DEVIO_CHECKSUM_ERROR;
		break;
	// Acces interdit
	case 132:
		usStateDevio = DEVIO_ACCES_DENIED;
		break;
	// Erreur de param
	case 133:
		usStateDevio = DEVIO_BAD_PARAMETERS;
		break;
	// Erreur de commande
	case 131:
	// Erreur de token
	case 144:
	case 145:
	case 146:
	case 147:
		usStateDevio = DEVIO_BAD_OBJECT;
		break;
	// toutes les autres erreur
	default:
		usStateDevio = DEVIO_NO_OK;
		break;
	}
	return(usStateDevio);
}


//----------------------------------------------------------------------------
//    FONCTION :
//       AckRequestWithState()
//
//    DESCRIPTION :
//  Aquittement d'une requete
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
VOID AckRequestWithState(PVOID pRequest,USHORT usRid,USHORT usState)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED ;
PDEVIO_SRV_READWRITE	psSrvReadWrite;
PDEVIO_SRV_HISTORICAL	psSrvHisto;
PDEVIO_SRV_TIME		 psSrvTime;
PDEVIO_SRV_FILE pReqFile;
PDEVIO_SRV_IOCTRL pReqIoCtrl;
USHORT usCmp;
_DEVIO_TIME sDevIOTime;

	// Datation
	DevIOGetTime(&sDevIOTime);

	// On acquitte la demande au serveur.
	switch(usRid)
	{
	case DEVIO_RID_EQUIPMENT:
		// CF ??
		break;
	
	case DEVIO_RID_READ :
	case DEVIO_RID_WRITE :
		psSrvReadWrite = (PDEVIO_SRV_READWRITE)pRequest ;

		for(usCmp = 0 ; usCmp < psSrvReadWrite->usNumberOfData ; usCmp++)
		{
			// état final des infos
			psSrvReadWrite->sObject[usCmp].usState = usState ;
			// datation
			psSrvReadWrite->sObject[usCmp].sTime = sDevIOTime ;
		}

		break;
	case DEVIO_RID_UNSOLLICITED_READ :
		psSrvReadWrite = (PDEVIO_SRV_READWRITE)pRequest ;

		for(usCmp = 0 ; usCmp < psSrvReadWrite->usNumberOfData ; usCmp++)
		{
			// état final des infos
			psSrvReadWrite->sObject[usCmp].usState = usState ;
			// datation
			psSrvReadWrite->sObject[usCmp].sTime = sDevIOTime ;
		}

		break;

	case DEVIO_RID_READ_DAYTIME :
	case DEVIO_RID_WRITE_DAYTIME :
		// Lecture écriture de l'heure équipement.
		psSrvTime = (PDEVIO_SRV_TIME)pRequest ;

		psSrvTime->sTime = sDevIOTime ;
		// Etat de l'info Date Heure.
		psSrvTime->usState = usState ;
		break;
	
	case DEVIO_RID_HISTORICAL:
	case DEVIO_RID_UNSOLLICITED_HISTORICAL:
		psSrvHisto = (PDEVIO_SRV_HISTORICAL)pRequest ;
		
		// datation de l'historique
		psSrvHisto->sTime = sDevIOTime;

		// Etat de l'historique.
		psSrvHisto->usState = usState ;

		break;

	case DEVIO_RID_FILE:
		pReqFile = (PDEVIO_SRV_FILE)pRequest;
		
		pReqFile->usState = usState ;

		break;

	case DEVIO_RID_IOCTRL:
		pReqIoCtrl = (PDEVIO_SRV_IOCTRL)pRequest;

		pReqIoCtrl->usState = usState ;
		 
		break;

	}

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Acquittement du serveur pour %d",usRid);

}


//----------------------------------------------------------------------------
//    FONCTION :
//       WITGetTypeRequest()
//
//    DESCRIPTION :
//		Recherche le type de requete .
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------

USHORT WITGetTypeRequest(PVOID pRequest,USHORT usRid, PUSHORT pusTypeEchange, PSZ pszCodeTrame)
{
USHORT usErreur = DEVIO_OK;
PDEVIO_SRV_HISTORICAL	psSrvHisto;
PDEVIO_SRV_READ		psSrvRead;
PDEVIO_SRV_WRITE	psSrvWrite;
PDEVIO_SRV_TIME		pReadWriteTime;
//PDEVIO_SRV_FILE		psSrvFile;

	*pusTypeEchange = WIT_REQ_INCONNU ;

	switch(usRid)	
	{
	case DEVIO_RID_READ :
		psSrvRead = (PDEVIO_SRV_READ)pRequest ;
		
		if(strcmp(psSrvRead->aucBlocAddress,CHAINE_VIDE) != 0 )
		{
			// L'adresse du bloc contient le "CodeTrame" demandée.
			strcpy(pszCodeTrame,psSrvRead->aucBlocAddress);
		}
		else 
		{
			// l'adresse de l'entrée unitaire contient le "CodeTrame" demandée
			// L'adresse du bloc contient le "CodeTrame" demandée.
			strcpy(pszCodeTrame,psSrvRead->sObject[0].aucAddress);
		}

		// req ACCES
		if(_stricmp(pszCodeTrame,WIT_ADR_ACCES_SYSTEME) == 0)
			*pusTypeEchange =  WIT_REQ_R_ACCES ;

		// req ACTIF
		else if(_stricmp(pszCodeTrame,WIT_ADR_ACTIF) == 0)
			*pusTypeEchange =  WIT_REQ_R_ACTIF ;

		// req APPLIC
		else if(_stricmp(pszCodeTrame,WIT_ADR_APPLIC) == 0)
			*pusTypeEchange =  WIT_REQ_R_APPLIC ;
		
		// req D
		else if(_stricmp(pszCodeTrame,WIT_ADR_D) == 0)
			*pusTypeEchange =  WIT_REQ_R_D ;

		// req DATE
		else if(_stricmp(pszCodeTrame,WIT_ADR_DATE) == 0)
			*pusTypeEchange =  WIT_REQ_R_DATE ;
		
		// req E
		else if(_stricmp(pszCodeTrame,WIT_ADR_E) == 0)
			*pusTypeEchange =  WIT_REQ_R_E ;

		// req eRESS
		else if(_stricmp(pszCodeTrame,WIT_ADR_eRESS) == 0)
			*pusTypeEchange =  WIT_REQ_R_eRESS ;

		// req eRESSL
		else if(_stricmp(pszCodeTrame,WIT_ADR_eRESSL) == 0)
			*pusTypeEchange =  WIT_REQ_R_eRESSL ;

		// req eRESSLALL
		else if(_stricmp(pszCodeTrame,WIT_ADR_eRESSLALL) == 0)
			*pusTypeEchange =  WIT_REQ_R_eRESSLALL ;

				// req ETAT
		else if(_stricmp(pszCodeTrame,WIT_ADR_ETAT) == 0)
			*pusTypeEchange =  WIT_REQ_R_ETAT ;

		// req ETAT pour n ressource
		else if(_stricmp(pszCodeTrame,WIT_ADR_ETATN) == 0)
			*pusTypeEchange =  WIT_REQ_R_ETATN ;

		// req EVAL
		else if(_stricmp(pszCodeTrame,WIT_ADR_EVAL) == 0)
			*pusTypeEchange =  WIT_REQ_R_EVAL ;
		
		// req EXT
		else if(_stricmp(pszCodeTrame,WIT_ADR_EXT) == 0)
			*pusTypeEchange =  WIT_REQ_R_EXT ;

		// req I
		else if(_stricmp(pszCodeTrame,WIT_ADR_I) == 0)
			*pusTypeEchange =  WIT_REQ_R_I ;

		// req IDENT
		else if(strcmp(pszCodeTrame,WIT_ADR_IDENT) == 0)
			*pusTypeEchange =  WIT_REQ_R_IDENT ;

		// req LVAR
		else if(_stricmp(pszCodeTrame,WIT_ADR_LVAR) == 0)
			*pusTypeEchange =  WIT_REQ_R_LVAR ;
		
		// req MEMOIRE
		else if(_stricmp(pszCodeTrame,WIT_ADR_MEMOIRE) == 0)
			*pusTypeEchange =  WIT_REQ_R_MEMOIRE ;
		
		// req MODEM
		else if(_stricmp(pszCodeTrame,WIT_ADR_MODEM) == 0)
			*pusTypeEchange =  WIT_REQ_R_MODEM ;

		// req PAR
		else if(_stricmp(pszCodeTrame,WIT_ADR_PAR) == 0)
			*pusTypeEchange =  WIT_REQ_R_PAR ;
		
		// req PB
		else if(_stricmp(pszCodeTrame,WIT_ADR_PB) == 0)
			*pusTypeEchange =  WIT_REQ_R_PB ;

		// req PE
		else if(_stricmp(pszCodeTrame,WIT_ADR_PE) == 0)
			*pusTypeEchange =  WIT_REQ_R_PE ;
		
		// req REF
		else if(_stricmp(pszCodeTrame,WIT_ADR_REF) == 0)
			*pusTypeEchange =  WIT_REQ_R_REF ;
		
		// req RESSN
		else if(_stricmp(pszCodeTrame,WIT_ADR_RESSN) == 0)
			*pusTypeEchange =  WIT_REQ_R_RESSN ;
		
		// req RESS
		else if(_stricmp(pszCodeTrame,WIT_ADR_RESS) == 0)
			*pusTypeEchange =  WIT_REQ_R_RESS ;
		
		// req TEL
		else if(_stricmp(pszCodeTrame,WIT_ADR_TEL) == 0)
			*pusTypeEchange =  WIT_REQ_R_TEL ;
		
		// req TP
		else if(_stricmp(pszCodeTrame,WIT_ADR_TP) == 0)
			*pusTypeEchange =  WIT_REQ_R_TP ;

		// Req VAR
		else if((pszCodeTrame[0] == 'V') || (pszCodeTrame[0] == 'v'))
			*pusTypeEchange =  WIT_REQ_R_VAR ;
		
		// req T
		else if(((pszCodeTrame[0] == 'T') || (pszCodeTrame[0] == 't')) &&
			(pszCodeTrame[1] == CAR_SLASH))
			*pusTypeEchange =  WIT_REQ_NOT_SUPPORTED ;

		// req TIME
		else if(_stricmp(pszCodeTrame,WIT_ADR_TIME) == 0)
			*pusTypeEchange =  WIT_REQ_R_TIME ;

		// req TRACE
		else if(((pszCodeTrame[0] == 'T') || (pszCodeTrame[0] == 't')) &&
			(pszCodeTrame[5] == CAR_SLASH))
			*pusTypeEchange =  WIT_REQ_NOT_SUPPORTED ;

		// req TRACE pour autodécouverte TRACED
//JR c'est n'importe quoi !!!!!!!!!!!!!
// tous le code à reprendre pour tous le reste 
// pszCodeTrame c'est l'adresse du bloc ou des données!
// on passe ici pour encoder  l'autodécouverte des HISTO des histo ICI!
		else if(((pszCodeTrame[0] == 'T') || (pszCodeTrame[0] == 't')) &&
			(pszCodeTrame[6] == CAR_SLASH))
			*pusTypeEchange =  WIT_REQ_R_TRACED ;
		/*else if(strncmp(pszCodeTrame,"TRACED",strlen("TRACED"))==0)
			*pusTypeEchange =  WIT_REQ_R_TRACED ;*/

		// req J
		else if((pszCodeTrame[0] == 'J') || (pszCodeTrame[0] == 'j'))
			*pusTypeEchange =  WIT_REQ_NOT_SUPPORTED ;

		else
			usErreur = DEVIO_BAD_CONFIG ;
		break;


	case DEVIO_RID_WRITE :
		psSrvWrite = (PDEVIO_SRV_WRITE)pRequest ;

		if(strcmp(psSrvWrite->aucBlocAddress,CHAINE_VIDE) != 0 )
		{
			// L'adresse du bloc contient le "CodeTrame" demandée.
			strcpy(pszCodeTrame,psSrvWrite->aucBlocAddress);
		}
		else 
		{
			// l'adresse de l'entrée unitaire contient le "CodeTrame" demandée
			// L'adresse du bloc contient le "CodeTrame" demandée.
			strcpy(pszCodeTrame,psSrvWrite->sObject[0].aucAddress);
		}

		// req ACTIF
		if(strcmp(pszCodeTrame,WIT_ADR_ACTIF) == 0)
			*pusTypeEchange =  WIT_REQ_W_ACTIF ;

		// req APPLIC
		else if(strcmp(pszCodeTrame,WIT_ADR_APPLIC) == 0)
			*pusTypeEchange =  WIT_REQ_W_APPLIC ;

		// req D
		else if(strcmp(pszCodeTrame,WIT_ADR_D) == 0)
			*pusTypeEchange =  WIT_REQ_W_D ;

		// req DATE
		else if(strcmp(pszCodeTrame,WIT_ADR_DATE) == 0)
			*pusTypeEchange =  WIT_REQ_W_DATE ;

		// req eRESS
		else if(_stricmp(pszCodeTrame,WIT_ADR_eRESS) == 0)
			*pusTypeEchange =  WIT_REQ_W_eRESS ;

		// req ETAT
		else if(strcmp(pszCodeTrame,WIT_ADR_ETAT) == 0)
			*pusTypeEchange =  WIT_REQ_W_ETAT ;

		// req ETAT for n ressource
		else if(strcmp(pszCodeTrame,WIT_ADR_ETATN) == 0)
			*pusTypeEchange =  WIT_REQ_W_ETATN ;

		// req IDENT
		else if(strcmp(pszCodeTrame,WIT_ADR_IDENT) == 0)
			*pusTypeEchange =  WIT_REQ_W_IDENT ;
		
		// req MEMOIRE
		else if(strcmp(pszCodeTrame,WIT_ADR_MEMOIRE) == 0)
			*pusTypeEchange =  WIT_REQ_W_MEMOIRE ;

		// req MODEM
		else if(strcmp(pszCodeTrame,WIT_ADR_MODEM) == 0)
			*pusTypeEchange =  WIT_REQ_W_MODEM ;

		// req PAR
		else if(strcmp(pszCodeTrame,WIT_ADR_PAR) == 0)
			*pusTypeEchange =  WIT_REQ_W_PAR ;

		// req PB
		else if(_stricmp(pszCodeTrame,WIT_ADR_PB) == 0)
			*pusTypeEchange =  WIT_REQ_W_PB ;

		// req PE
		else if(_stricmp(pszCodeTrame,WIT_ADR_PE) == 0)
			*pusTypeEchange =  WIT_REQ_W_PE ;

		// req TEL
		else if(strcmp(pszCodeTrame,WIT_ADR_TEL) == 0)
			*pusTypeEchange =  WIT_REQ_W_TEL ;

		// req TIME
		else if(strcmp(pszCodeTrame,WIT_ADR_TIME) == 0)
			*pusTypeEchange =  WIT_REQ_W_TIME ;

		// req TP
		else if(_stricmp(pszCodeTrame,WIT_ADR_TP) == 0)
			*pusTypeEchange =  WIT_REQ_W_TP ;

		// req TRACE
		else if(((pszCodeTrame[0] == 'T') || (pszCodeTrame[0] == 't')) &&
			(pszCodeTrame[5] == CAR_SLASH))
			*pusTypeEchange =  WIT_REQ_W_TRACE ;
	
		// req VAR
		else if((pszCodeTrame[0] == 'V') || (pszCodeTrame[0] == 'v'))
			*pusTypeEchange =  WIT_REQ_W_VAR ;
		
		else
			usErreur = DEVIO_BAD_CONFIG ;
		break;


	case DEVIO_RID_HISTORICAL:
	case DEVIO_RID_UNSOLLICITED_HISTORICAL:
		psSrvHisto = (PDEVIO_SRV_HISTORICAL)pRequest ;

		strcpy(pszCodeTrame,psSrvHisto->sHistorical.aucDirFileEquipment);

		// req J
		if(strncmp(pszCodeTrame,WIT_ADR_J,strlen(WIT_ADR_J))==0)
			*pusTypeEchange =  WIT_REQ_H_J ;
		// req T
		else if(strncmp(pszCodeTrame,WIT_ADR_EVEN,strlen(WIT_ADR_EVEN))==0)
			*pusTypeEchange =  WIT_REQ_H_EVEN ;
		// req TRACE
		else if(strncmp(pszCodeTrame,WIT_ADR_TRACE,strlen(WIT_ADR_TRACE))==0)
			*pusTypeEchange =  WIT_REQ_H_TRACE ;
		// req T
		else if(strncmp(pszCodeTrame,WIT_ADR_T,strlen(WIT_ADR_T))==0)
			*pusTypeEchange =  WIT_REQ_H_T ;
		else
			usErreur = DEVIO_BAD_CONFIG ;
		
		break;

	case DEVIO_RID_READ_DAYTIME:
		pReadWriteTime = (PDEVIO_SRV_TIME)pRequest ;
 
		strcpy(pszCodeTrame,WIT_ADR_D);

		// req Datation
		*pusTypeEchange =  WIT_REQ_D_READ ;

		break;

	case DEVIO_RID_WRITE_DAYTIME:
		pReadWriteTime = (PDEVIO_SRV_TIME)pRequest ;
 
		strcpy(pszCodeTrame,WIT_ADR_D);

		// req Datation
		*pusTypeEchange =  WIT_REQ_D_WRITE ;

		break;
		
	case DEVIO_RID_FILE:
	case DEVIO_RID_IOCTRL :
		usErreur = DEVIO_BAD_CONFIG ;
		break;
	
	default :
		usErreur = DEVIO_BAD_CONFIG ;
		break;
		
	}
return(usErreur);
}



//----------------------------------------------------------------------------
//    FONCTION :
//       WITCalculCheckSum()
//
//    DESCRIPTION :
//		calcul CRC
//
//    PARAMETRES:
//      USHORT : Lg de la trame.
//		PBYTE : pointeur sur la trame
//
//    CODE DE RETOUR :
//		CRC calculé
//
//----------------------------------------------------------------------------
BYTE WITCalculChecksum(USHORT LongueurChaine,PBYTE pChaine)
   {
	USHORT i;
	USHORT Somme;
	BYTE byCrc16 = 0;


	Somme = 0x0000;
	for(i=0;i<LongueurChaine;i++)
	  Somme +=(USHORT)(pChaine[i]);

	byCrc16=(BYTE)((64-(Somme%64))+64);
	//Modif CF 17/10/06
	if (byCrc16 == 128) byCrc16 =64;

	return (byCrc16);
	}

//----------------------------------------------------------------------------
//    FONCTION :
//       SearchMinMaxAddress()
//
//    DESCRIPTION :
//		retourne l'adresse min et max d'un bloc
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		USHORT : StatusDevio
//
//----------------------------------------------------------------------------
BOOL SearchMinMaxAddress(PDEVIO_SRV_WRITE pWriteData, PUSHORT pusInd, 
					  PULONG pulMax,
					  PULONG pulMin)
{
	BOOL bRetour = TRUE;
	CHAR achNbFin[MAX_PATH];
	CHAR achNbFinTmp[MAX_PATH];
	CHAR achAdrRefTmp[MAX_PATH];
	INT i,indChiffre,usLng,IndBloc ;
	BOOL	bChiffre;

	*pulMax = 0;
	*pulMin = 0;

	// pour toute les donnees du bloc
	for(IndBloc=0; IndBloc<pWriteData->usNumberOfData;IndBloc++)
	{
		strcpy(achAdrRefTmp,pWriteData->sObject[IndBloc].aucAddress);
		achNbFinTmp[0] = 0;
		usLng = strlen(achAdrRefTmp);
		bChiffre = TRUE;

		// il faut savoir si c'est une adresse compose que de chiffre
		for(i=0;i<usLng ;i++)
		{
			if(!((achAdrRefTmp[i] >= '0') && (achAdrRefTmp[i] <= '9')))
			{
				// pas que des chiffre
				bChiffre = FALSE;
				break;
			}
		}
		if(bChiffre)
		{
			strcpy(achNbFin,achAdrRefTmp);
		}
		else
		{
			// on recherche le nb de fin d'adresse 
			// Ex : EA12 -> nb de fin 12
			indChiffre =0;
			memset(achNbFinTmp, 0, MAX_PATH);
			for(i=usLng-1;i>0;i--)
			{
				if((achAdrRefTmp[i] >= '0') && (achAdrRefTmp[i] <= '9'))
				{
					// on enregistre la partie numérique
					achNbFinTmp[indChiffre] = achAdrRefTmp[i];
					indChiffre++;
				}
				else
				{
					// on recupere la partie alphabetique
					achAdrRefTmp[i+1] = 0;
					break;
				}
			}
			// il faut renverser la partie numerique
			indChiffre =0;
			memset(achNbFin, 0, MAX_PATH);
			usLng =strlen(achNbFinTmp); 
			for (i=usLng ; i>0; i--)
			{
				achNbFin[indChiffre] = achNbFinTmp[i-1];
				indChiffre++;
			}

		}

		// si pas indice 0
		if(IndBloc > 0)
		{
			if(*pulMin > (ULONG)(atol(achNbFin)))
			{
				*pulMin = atol(achNbFin);
				*pusInd = IndBloc;
			}
			else
			{
				if(*pulMax < (ULONG)(atol(achNbFin)))
				{
					*pulMax = atol(achNbFin);
				}
			}
		}
		else
		{
			// sauvegarde le niveau de l'adresse
			*pulMin = atol(achNbFin);
			*pulMax = atol(achNbFin);
			*pusInd = IndBloc;
		}
	}
	return (bRetour);
}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITRechercheAdrDonnees()
//
//    DESCRIPTION :
// il faut rechercher dans les donnees du bloc, la donnee ayant 
// pour adresse celle recherchee
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		TRUE si trouve sinon FALSE
//
//----------------------------------------------------------------------------
BOOL WITRechercheAdrDonnees(PDEVIO_SRV_READ psRequest, 
							PCHAR pchAdresse, 
							PUSHORT pusInd)
{
	BOOL bTrouve = FALSE;
	USHORT i;

	for(i=0; i<psRequest->usNumberOfData;i++)
	{
		if(_stricmp(psRequest->sObject[i].aucAddress,pchAdresse) == 0)
		{
			bTrouve = TRUE;
			*pusInd = i;
			break;
		}
	}
	return(bTrouve);
}


//----------------------------------------------------------------------------
//    FONCTION :
//       AnalyseAdresseLienHisto()
//
//    DESCRIPTION :
//		Recupere l'adresse bloc et l'adresse donnee du lien histo
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		TRUE si OK sinon FALSE
//
//----------------------------------------------------------------------------
BOOL AnalyseAdresseLienHisto(PCHAR pchChaineAdr, PCHAR pchAdrBloc,PCHAR pchAdrDonnee)
{
	BOOL	bRetour = TRUE;
	BOOL	bDebutAdrBloc = FALSE;
	BOOL	bDebutAdrDonnee = FALSE;
	BOOL	bToggleOuv = FALSE;
	BOOL	bToggleFerm = FALSE;
	USHORT  usLng,i, usIndAdrBloc,usIndAdrDonnee;

	// securite
	if((pchAdrBloc) && (pchAdrDonnee) && (pchChaineAdr))
	{
		usLng = (USHORT)strlen(pchChaineAdr);
		usIndAdrDonnee = 0;
		usIndAdrBloc = 0;

		// pour chaque caractere
		for(i=0; i<usLng ; i++)
		{
			// si debut adresse
			if(pchChaineAdr[i] == CAR_CROCHET_OUVERT)
			{
				if(bToggleOuv)
				{
					bDebutAdrDonnee = TRUE ;
					bToggleOuv = FALSE;
				}
				else
				{
					bDebutAdrBloc = TRUE ;
					bToggleOuv = TRUE;
				}
			}
			else if(pchChaineAdr[i] == CAR_CROCHET_FERME)
			{
				if(bToggleFerm)
				{
					bDebutAdrDonnee = FALSE;
					bToggleFerm = FALSE;
				}
				else
				{
					bDebutAdrBloc = FALSE;
					bToggleFerm = TRUE;
				}
			}
			else if(bDebutAdrBloc)
			{
				pchAdrBloc[usIndAdrBloc] = pchChaineAdr[i];
				usIndAdrBloc++;
			}
			else if(bDebutAdrDonnee)
			{
				pchAdrDonnee[usIndAdrDonnee] = pchChaineAdr[i];
				usIndAdrDonnee++;
			}
		}
	}
	else
	{
		bRetour = FALSE;
	}
	return(bRetour);
}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITRechercheAdrDonneesHisto()
//
//    DESCRIPTION :
// il faut rechercher dans les donnees du bloc histo, la donnee ayant 
// pour adresse celle recherchee
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		TRUE si trouve sinon FALSE
//
//----------------------------------------------------------------------------
BOOL WITRechercheAdrDonneesHisto(PDEVIO_SRV_HISTORICAL psRequest, 
							PCHAR pchAdresse, 
							PUSHORT pusInd)
{
	BOOL bTrouve = FALSE;
	USHORT i;
	CHAR	achAdresseDonnee[DEVIO_LEN_ADDRESS+1];
	CHAR	achAdresseBloc[DEVIO_LEN_ADDRESS+1];

	for(i=0; i<psRequest->usNumberOfData;i++)
	{
		memset(achAdresseDonnee, 0, DEVIO_LEN_ADDRESS);
		memset(achAdresseBloc, 0, DEVIO_LEN_ADDRESS);

		if(AnalyseAdresseLienHisto(psRequest->sObject[i].aucAddress,
								achAdresseBloc, achAdresseDonnee))
		{
			if(strncmp(achAdresseDonnee,pchAdresse,strlen(pchAdresse)) == 0)
			{
				bTrouve = TRUE;
				*pusInd = i;
				break;
			}
		}
	}
	return(bTrouve);
}


//----------------------------------------------------------------------------
//    FONCTION :
//       WITCalculNbChps()
//
//    DESCRIPTION :
//		compte le nb de separateur pour connaitre le nb de champs
//
//    PARAMETRES:
//      PSZ: Chaine.
//		BYTE : caractere separatueur
//
//    CODE DE RETOUR :
//		Nb de separateur
//
//----------------------------------------------------------------------------
USHORT WITCalculNbChps(PSZ pszChaine, BYTE bySeparateur)
{
	USHORT usNbChamps =0;
	BOOL bDebutGuillemet= FALSE;
	USHORT i;

	if(strcmp(pszChaine, CHAINE_VIDE) != 0)
	{
		// on a minimum un champs
		usNbChamps =1;

		for (i=0; i<strlen(pszChaine); i++)
		{
			// attention a ne pas prendre les separateur entre guillemet
			// Ex : le nom du WIT ("BASE 01")

			if((pszChaine[i] == CAR_GUILLEMET )&&(bySeparateur == CAR_SPACE))
			{
				bDebutGuillemet = !bDebutGuillemet ;
			}

			if(bDebutGuillemet== FALSE)
			{
				if(pszChaine[i] == bySeparateur )
				{
					usNbChamps++;
				}
			}
		}
		
	}
	return (usNbChamps);
}

//----------------------------------------------------------------------------
//    FONCTION :
//       RecupereChamps()
//
//    DESCRIPTION :
//		Recupere les champs sans les guillemets
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		TRUE si OK sinon FALSE
//
//----------------------------------------------------------------------------
BOOL RecupereChamps(PCHAR pchChaine, CHAR cSeparateur,
					USHORT usNbChps, PWIT_FIELD_RECEIVE psChamps)
{
BOOL bRetour = TRUE;
BOOL bDebutGuillemet = FALSE;
USHORT usIndSeparateur,usIndChps,usNbSeparateur,usLng,i;

	// securite
	if(psChamps )
	{
		bDebutGuillemet = FALSE;
		usNbSeparateur = 0;

		usLng = (USHORT)strlen(pchChaine);

		// recupere les champs de la reponse
		usIndSeparateur = 0;
		usIndChps = 0;
		bDebutGuillemet = FALSE;
		for(i=0; i<usLng ; i++)
		{
			// attention a ne pas prendre les separateur entre guillemet
			// Ex : le nom du WIT ("BASE 01")
			if((pchChaine[i] == CAR_GUILLEMET )&&(cSeparateur == CAR_SPACE))
			{
				bDebutGuillemet = !bDebutGuillemet ;
			}

			if(bDebutGuillemet== FALSE)
			{
				if(pchChaine[i] == cSeparateur)
				{
					if(usIndSeparateur<usNbChps)
					{
						usIndSeparateur++;
						usIndChps=0;
					}
					else
					{
						bRetour = FALSE;
						// sortir de la boucle
						break;
					}
				}
				else
				{
					if(pchChaine[i] != CAR_GUILLEMET)
					{
						psChamps[usIndSeparateur].acField[usIndChps]=pchChaine[i];
						usIndChps++;
					}
				}
			}
			else
			{
				if(pchChaine[i] != CAR_GUILLEMET)
				{
					psChamps[usIndSeparateur].acField[usIndChps]=pchChaine[i];
					usIndChps++;
				}
			}
		}
	}
	else
	{
		bRetour = FALSE;
	}
return(bRetour);
}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITRenseigneEtatT()
//
//    DESCRIPTION :
//		Renseigne l'etat de la trace (Marche ou Arret)
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
USHORT WITRenseigneEtatT(PDEVIO_SRV_HISTORICAL pReqHisto, PWIT_CONTEXT_HISTO psContexhisto)
{
USHORT usErreur = DEVIO_OK;
PDEVIO_SRV_READ psRequest = NULL;
USHORT	usInd;
INT		iAdresse;
USHORT	usStateTmp;
BOOL	bStateTmp;

	if(WITRechercheAdrDonneesHisto(pReqHisto,WIT_ADR_T_ETAT,&usInd))
	{
		// Etat
		if(psContexhisto->stEnteteT.cEtatTrace == CAR_MARCHE)
		{
			// 1 pour en marche
			usStateTmp = ETAT_TRACE_MARCHE;
			bStateTmp = TRUE;

		}
		else
		{
			// 0 pour en arret
			usStateTmp = ETAT_TRACE_ARRET;
			bStateTmp = FALSE;

		}
		// la valeur
		switch(pReqHisto->sObject[usInd].usType)
		{
		case DEVIO_DATA_BOOL :
			psContexhisto->sRecord.sValue.b = bStateTmp;
			break;
		
		case DEVIO_DATA_CHAR :
			psContexhisto->sRecord.sValue.c = psContexhisto->stEnteteT.cEtatTrace;
			break;
		
		case DEVIO_DATA_UCHAR :
			psContexhisto->sRecord.sValue.uc = psContexhisto->stEnteteT.cEtatTrace;
			break;
		
		case DEVIO_DATA_USHORT :
			psContexhisto->sRecord.sValue.us = usStateTmp;
			break;

		default:
			usErreur = DEVIO_ILLEGAL ;
			break;
		}

		if (usErreur == DEVIO_OK)
		{	
			// l'adresse bloc 
			// sRecord.aucBlocAddress = T/N°trace
			iAdresse = atoi(psContexhisto->stEnteteT.aucAddress);
			sprintf(psContexhisto->sRecord.aucBlocAddress,"%s%c%d",WIT_ADR_T,CAR_SLASH,iAdresse);
			
			// l'adresse donnee
			// sRecord.aucDataAddress = ETAT_T 
			strcpy(psContexhisto->sRecord.aucDataAddress,WIT_ADR_T_ETAT);

			// le type
			psContexhisto->sRecord.usObjectType = pReqHisto->sObject[usInd].usType ;

			// Etat specifique
			psContexhisto->sRecord.usFreeState = usStateTmp;

			// Etat Devio
			psContexhisto->sRecord.usState = DEVIO_OK;

			// horodatage
			// secondes
			psContexhisto->sRecord.sTime.ulTimeT = psContexhisto->stEnteteT.ulTempsPlusRecent ;
			// Ms
			psContexhisto->sRecord.sTime.usMs = 0;

			//c'est un historique mesure au sens de WIT
			psContexhisto->sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;

			// envoi de l'enregistrement
			DevIOSetHistoricalRecord(psContexhisto->hHistoricalHandle,
												psContexhisto->sRecord );
		}
		else
		{
			// Etat Devio
			psContexhisto->sRecord.usState = usErreur;

		}
	}
return(usErreur);

}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITRenseigneStatutCodeJ()
//
//    DESCRIPTION :
//		Renseigne la valeur booleen suivant le code Statut de l'événement
//		dans la req J
//			bValeur = TRUE si 'A' 
//					= FALSE si 'D'
//							et si '.' ou '#'
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
BOOL WITRenseigneStatutCodeJ(CHAR	cCodeEtat)
{
	BOOL	bValeur = FALSE;

	// si code Statut = A
	//JR DDM 2312 Inversion des valeurs remontées
	// dans le journal '.' signifie:  evenement standard == en apparition seulement
	// et non pas : La ressource n'est pas en alarme 
	if( (cCodeEtat == 'A')||(cCodeEtat == '.') )
	{
		bValeur = TRUE;
	}
	// si code Statut = D
	if (cCodeEtat == 'D')
	{
		bValeur = FALSE;
	}

	return(bValeur);
}
BOOL WITRenseigneMinValueStatutCodeJ(CHAR	cCodeEtat,PCHAR pszValue,PCHAR pszAttribut)
{
	BOOL	bValeur = FALSE;
	PSZ	pszMin;

	// si code Statut = A
	//JR DDM 2312 Inversion des valeurs remontées
	// dans le journal '.' signifie:  evenement standard == en apparition seulement
	// et non pas : La ressource n'est pas en alarme 
	if( (cCodeEtat == 'A')||(cCodeEtat == '.') )
	{
		pszMin = strstr(pszAttribut,"E-");
		if(pszMin)
		{
			bValeur = TRUE;
		}
		else
		{
			pszMin = strchr(pszValue,'-');
			if(pszMin)
			{
				do
				{
					// on cherche si c'est le moin de la valeur
					if(strlen(pszMin) >= 2)
					{
						if(!isdigit(pszMin[1] ))
						{
							bValeur = TRUE;
							break;
						}
							
						pszMin	= strchr(&pszMin[1],'-');
					}
					else
					{
						bValeur = TRUE;
						break;
					}
					
				}
				while(pszMin);
			}
			else
				bValeur = FALSE;
		}
	}
	// si code Statut = D
	if (cCodeEtat == 'D')
	{
		bValeur = FALSE;
	}

	return(bValeur);
}
BOOL WITRenseigneMaxValueStatutCodeJ(CHAR	cCodeEtat,PCHAR pszValue,PCHAR pszAttribut)
{
	BOOL	bValeur = FALSE;
	PSZ	pszMax;

	// si code Statut = A
	//JR DDM 2312 Inversion des valeurs remontées
	// dans le journal '.' signifie:  evenement standard == en apparition seulement
	// et non pas : La ressource n'est pas en alarme 
	if( (cCodeEtat == 'A')||(cCodeEtat == '.') )
	{
		pszMax = strstr(pszAttribut,"E+");
		if(pszMax)
		{
			bValeur = TRUE;
		}
		else
		{
			pszMax = strchr(pszValue,'+');
			if(pszMax)
			{
				do
				{
					// on cherche si c'est le signe moins de la valeur
					if(strlen(pszMax) >= 2)
					{
						if(!isdigit(pszMax[1] ))
						{
							bValeur = TRUE;
							break;
						}					
						pszMax	= strchr(&pszMax[1],'+');
					}
					else
					{
						bValeur = TRUE;
						break;
					}
					
				}
				while(pszMax);
			}
			else
				bValeur = FALSE;
		}
		
	}
	// si code Statut = D
	if (cCodeEtat == 'D')
	{
		bValeur = FALSE;
	}

	return(bValeur);
}



//----------------------------------------------------------------------------
//    FONCTION :
//       WITAffecteValeur()
//
//    DESCRIPTION :
//		Affecte la valeur suivant le type DEVIO
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		USHORT : StatusDevio
//
//----------------------------------------------------------------------------
USHORT WITAffecteValeur(PCHAR pchValeur, PDEVIO_SRV_OBJECT psObject)
{
	USHORT usErreur = DEVIO_OK;
	DOUBLE	dValeurTmp;
		
	// suivant le type 
	switch(psObject->usType)
	{
	case DEVIO_DATA_BOOL:
	case DEVIO_DATA_BYTE:
	case DEVIO_DATA_CHAR:
	case DEVIO_DATA_UCHAR:
	case DEVIO_DATA_SHORT:
	case DEVIO_DATA_USHORT:
	case DEVIO_DATA_INT:
	case DEVIO_DATA_UINT:
	case DEVIO_DATA_LONG:
	case DEVIO_DATA_ULONG:
	case DEVIO_DATA_FLOAT:
	case DEVIO_DATA_DOUBLE:
		// Ajout CF 05/08/07
		// remplacer la virgule par un point pour etre correctement
		// traduit en double
		RemplaceVirguleParPoint(pchValeur, (USHORT)strlen(pchValeur));
		
		dValeurTmp = atof(pchValeur);
		usErreur = DevIoDouble2Value(psObject->usType,dValeurTmp, &psObject->sValue);
		break;

	case DEVIO_DATA_ARRAY:
		// securite
		if(psObject->sValue.sBuffer.pvData)
		{
			if(strlen(pchValeur) < psObject->sValue.sBuffer.usLengthMax)
			{
				memcpy(psObject->sValue.sBuffer.pvData, pchValeur, strlen(pchValeur));
				psObject->sValue.sBuffer.usLength = (USHORT)strlen(pchValeur); // Modif CF Ajout de la longueur
			}
			else
			{
				usErreur = DEVIO_TOO_SMALL;
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
		}
		break;
	default:
		usErreur = DEVIO_BAD_CONFIG;
		break;
	}
	return(usErreur);
}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITRenseigneValeur()
//
//    DESCRIPTION :
//		Renseigne la valeur suivant le type et la valeur DEVIO
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		USHORT : StatusDevio
//
//----------------------------------------------------------------------------
USHORT WITRenseigneValeur(PCHAR pchValeur, PDEVIO_SRV_OBJECT psObject)
{
	USHORT usErreur = DEVIO_OK;

	// securite
	if(pchValeur)
	{
		// suivant le type 
		switch(psObject->usType)
		{
		case DEVIO_DATA_BOOL:
			sprintf(pchValeur, "%u", psObject->sValue.b);	
			break;
		case DEVIO_DATA_BYTE:
			sprintf(pchValeur, "%u", psObject->sValue.by);
			break;
		case DEVIO_DATA_CHAR:
			sprintf(pchValeur, "%u", psObject->sValue.c);
			break;
		case DEVIO_DATA_UCHAR:
			sprintf(pchValeur, "%u", psObject->sValue.uc);
			break;
		case DEVIO_DATA_SHORT:
			sprintf(pchValeur, "%hi", psObject->sValue.s);
			break;
		case DEVIO_DATA_USHORT:
			sprintf(pchValeur, "%hu", psObject->sValue.us);
			break;
		case DEVIO_DATA_INT:
			sprintf(pchValeur, "%i", psObject->sValue.i);
			break;
		case DEVIO_DATA_UINT:
			sprintf(pchValeur, "%ui", psObject->sValue.ui);
			break;
		case DEVIO_DATA_LONG:
			sprintf(pchValeur, "%li", psObject->sValue.l);
			break;
		case DEVIO_DATA_ULONG:
			sprintf(pchValeur, "%lu", psObject->sValue.ul);
			break;
		case DEVIO_DATA_FLOAT:
			sprintf(pchValeur, "%f", psObject->sValue.f);

			// Ajout CF 02/08/2007
			// remplacer le point par la virgule pour etre correctement
			// compris par l'équipement
			RemplacePointParVirgule(pchValeur, (USHORT) strlen(pchValeur));
		
			break;
		case DEVIO_DATA_DOUBLE:
			sprintf(pchValeur, "%f", psObject->sValue.d);
			
			// Ajout CF 02/08/2007
			// remplacer le point par la virgule pour etre correctement
			// compris par l'équipement
			RemplacePointParVirgule(pchValeur, (USHORT) strlen(pchValeur));

			break;
		case DEVIO_DATA_ARRAY:
			// securite
			if(psObject->sValue.sBuffer.pvData)
			{
				if( psObject->sValue.sBuffer.usLength < MAX_PATH)
				{
					memcpy(pchValeur,psObject->sValue.sBuffer.pvData, 
							psObject->sValue.sBuffer.usLength);
					pchValeur[psObject->sValue.sBuffer.usLength] = 0;
				}
				else
				{
					usErreur = DEVIO_SYSTEM_ERROR;
				}
			}
			else
			{
				usErreur = DEVIO_BAD_CONFIG;
			}
			break;
		default:
			usErreur = DEVIO_BAD_CONFIG;
			break;
		}
	}
	else
	{
		usErreur = DEVIO_SYSTEM_ERROR;
	}
	return(usErreur);
}
//----------------------------------------------------------------------------
//    FONCTION :
//       WITRenseigneValeurDef()
//
//    DESCRIPTION :
//		Renseigne la valeur par defaut suivant le type et la valeur DEVIO
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		USHORT : StatusDevio
//
//----------------------------------------------------------------------------
USHORT WITRenseigneValeurDef(PCHAR pchValeur, PDEVIO_SRV_OBJECT psObject)
{
	USHORT usErreur = DEVIO_OK;

	// securite
	if(pchValeur)
	{
		// suivant le type 
		switch(psObject->usType)
		{
		case DEVIO_DATA_BOOL:
			sprintf(pchValeur, "%u", 0);
			break;
		case DEVIO_DATA_BYTE:
			sprintf(pchValeur, "%u", 0);
			break;
		case DEVIO_DATA_CHAR:
			sprintf(pchValeur, "%u", 0);
			break;
		case DEVIO_DATA_UCHAR:
			sprintf(pchValeur, "%u", 0);
			break;
		case DEVIO_DATA_SHORT:
			sprintf(pchValeur, "%hi", 0);
			break;
		case DEVIO_DATA_USHORT:
			sprintf(pchValeur, "%hu", 0);
			break;
		case DEVIO_DATA_INT:
			sprintf(pchValeur, "%i", 0);
			break;
		case DEVIO_DATA_UINT:
			sprintf(pchValeur, "%ui", 0);
			break;
		case DEVIO_DATA_LONG:
			sprintf(pchValeur, "%li", 0);
			break;
		case DEVIO_DATA_ULONG:
			sprintf(pchValeur, "%lu", 0);
			break;
		case DEVIO_DATA_FLOAT:
			sprintf(pchValeur, "%f", (FLOAT)0);
			break;
		case DEVIO_DATA_DOUBLE:
			sprintf(pchValeur, "%f", (DOUBLE)0);
			break;
		case DEVIO_DATA_ARRAY:
			// valeur par def = chaine vide
			pchValeur[0] = 0;
			break;
		default:
			usErreur = DEVIO_BAD_CONFIG;
			break;
		}
	}
	else
	{
		usErreur = DEVIO_SYSTEM_ERROR;
	}
	return(usErreur);
}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITRenseigneValeurBOOL()
//
//    DESCRIPTION :
//		Renseigne la valeur booleen suivant le code Etat si lettre majuscule
//		bValeur = TRUE sinon FALSE (vu avec M.Cosson)
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
BOOL WITRenseigneValeurBOOL(CHAR	cCodeEtat)
{
	BOOL	bValeur = FALSE;

	// si code Etat = lettre majuscule (A -> Z)
	if((cCodeEtat >= 65) && (cCodeEtat <= 90))
	{
		bValeur = TRUE;
	}

	return(bValeur);
}


//----------------------------------------------------------------------------
//    FONCTION :
//       WITExtraitValeurNumerique()
//
//    DESCRIPTION :
//		Extrait la premiere valeur numerique trouve dans une chaine
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		USHORT : StatusDevio
//
//----------------------------------------------------------------------------
USHORT WITExtraitValeurNumerique(PCHAR pchChaine, USHORT usType, _PDEVIO_VALUE psValue)
{
	USHORT usErreur = DEVIO_OK;
	ULONG	ulLng;
	PCHAR	pchTmp;
	BOOL	bTrouve = FALSE;
	DOUBLE	dValeurTmp;


	// pointer sur la chaine
	pchTmp = pchChaine;

	// lng de la chaine
	ulLng = strlen(pchChaine);

	if(usType != DEVIO_DATA_ARRAY)
	{

//JR pb Elyo DDM 2133 
// on a pas forcement le ':' pour le EASY

		if(ulLng)
		{
			PSZ psz2point;
			psz2point = strchr(pchChaine,':');
			if(psz2point)
			{
				pchTmp = &psz2point[1];
				RemplaceVirguleParPoint(pchTmp, (USHORT)strlen(pchTmp));

				dValeurTmp = atof(pchTmp);

			}
			else
			{
				//JR pb Elyo DDM 2104 
				// on peut avoir egalement l'unite suivi d'une valeur:
				// "=deb/m3h 00112,1"
				USHORT usNbChps; 
				PWIT_FIELD_RECEIVE psChamps;

				dValeurTmp = 0;
				pchTmp = pchChaine;

				pchTmp = pchChaine;
				// Calcul du nombre de champs 
				usNbChps = WITCalculNbChps((PCHAR)pchTmp,' ');
				// allocation du nb de champs
				psChamps = (PWIT_FIELD_RECEIVE) DevIOMemAlloc((usNbChps) * sizeof(WIT_FIELD_RECEIVE));

				if(psChamps )
				{
					USHORT usCmp;

					memset(psChamps,0,(usNbChps) * sizeof(WIT_FIELD_RECEIVE));

					RecupereChamps((PCHAR)pchTmp
											,' ', usNbChps, psChamps);

					//on fait un atof jusqu'au dernier champs
					//ou jusqu'a la première valeur différente de 0
					for(usCmp = 0;usCmp <usNbChps;usCmp++)
					{
						if(strlen(psChamps->acField))
						{
							RemplaceVirguleParPoint(psChamps[usCmp].acField, (USHORT)strlen(psChamps[usCmp].acField));
							dValeurTmp = atof(psChamps[usCmp].acField);

						}
						if(dValeurTmp) 
							break;
						
					}

		
				}
			}

			usErreur = DevIoDouble2Value(usType,dValeurTmp, psValue);
		}	
		
	
	}
	else if(usType == DEVIO_DATA_ARRAY)
	{
		// securite
		if(psValue->sBuffer.pvData)
		{
			if(strlen(pchChaine) < psValue->sBuffer.usLengthMax)
			{
				memcpy(psValue->sBuffer.pvData, pchChaine, strlen(pchChaine)); 
				psValue->sBuffer.usLength = (USHORT)strlen(pchChaine);
			}
			else
			{
				usErreur = DEVIO_TOO_SMALL;
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
		}
		
	}

	return(usErreur);
}




//----------------------------------------------------------------------------
//    FONCTION :
//       RemplaceEspaceParSeparateur()
//
//    DESCRIPTION :
//		remplacer les caracteres espace par le champs separateur .
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
VOID RemplaceEspaceParSeparateur(PBYTE pbyValeur, USHORT usLng)
{
	USHORT	usInd;
	BOOL bDebut;

	bDebut = FALSE;
	for(usInd = 0; usInd<usLng; usInd++)
	{

		if(pbyValeur[usInd] == CAR_GUILLEMET)
		{
			bDebut = !bDebut;
		}
		if(bDebut == FALSE)
		{
			if(pbyValeur[usInd] == CAR_SPACE)
			{
				pbyValeur[usInd]= CAR_TAB;
			}
		}
			
	}

}
BOOL ExtraireUserCodeAccesEasy(PCHAR pchParam,PCHAR pchUser, PCHAR pchCode)
{
	BOOL bRetour = FALSE;
	PWIT_FIELD_RECEIVE psChamps;
	USHORT i,usNbChps ;

	// on recherche dans le champ paramètre
	usNbChps = WITCalculNbChps(pchParam,CAR_ESPACE); // Modif CF 15/11/06 CalculNbChamps remplacé par WITCalculNbChps

	if(usNbChps >0)
	{
		// allocation du nb de champs
		psChamps = (PWIT_FIELD_RECEIVE)DevIOMemAlloc((usNbChps) * sizeof(WIT_FIELD_RECEIVE));

		if(psChamps )
		{
			if(RecupereChamps(pchParam,CAR_ESPACE, usNbChps, psChamps))
			{
				for(i=0;i<usNbChps ;i++)
				{
					if(_stricmp(psChamps[i].acField,CHAMPS_USER) == 0)
					{
						// securite
						if((i+1)<usNbChps)
						{
							// securite
							if(strlen(psChamps[i+1].acField) < WIT_LEN_USER_ACCES_EASY + 1)
							{
								strcpy(pchUser, psChamps[i+1].acField);
								if(strlen(pchUser))
								{
									// securite 
									if(	(_stricmp(pchUser,CHAMPS_PWD) == 0)||
										(_stricmp(pchUser,CHAMPS_CODE) == 0))
										memset(pchUser,0,WIT_LEN_USER_ACCES_EASY + 1 );			
								}
							}
						}
					}

					if( (_stricmp(psChamps[i].acField,CHAMPS_PWD) == 0)||
						(_stricmp(psChamps[i].acField,CHAMPS_CODE) == 0) )
					{
						// securite
						if((i+1)<usNbChps)
						{
							// securite
							if(strlen(psChamps[i+1].acField) < WIT_LEN_CODE_ACCES_EASY + 1)
							{
								strcpy(pchCode, psChamps[i+1].acField);
								bRetour = TRUE;
							
							}
						}
					}
				}
			}
			DevIOMemFree((PCHAR)psChamps);
		}
	}
	return(bRetour);
}
//----------------------------------------------------------------------------
//    FONCTION :
//       ExtraireCodeAcces()
//
//    DESCRIPTION :
//		Extrait le code acces du champ parametre de l'eq
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		TRUE si OK sinon FALSE
//
//----------------------------------------------------------------------------
// dans l'avenir BOOL ExtraireCodeAcces(PCHAR pchUser, PCHAR pchParam, PCHAR pchCode)
BOOL ExtraireCodeAcces(PCHAR pchParam, PCHAR pchCode)
{
	BOOL bRetour = FALSE;
	PWIT_FIELD_RECEIVE psChamps;
	USHORT i,usNbChps ;
	

	// on recherche dans le champ paramètre
	usNbChps = WITCalculNbChps(pchParam,CAR_ESPACE); // Modif CF 15/11/06 CalculNbChamps remplacé par WITCalculNbChps

	if(usNbChps >0)
	{
		// allocation du nb de champs
		psChamps = (PWIT_FIELD_RECEIVE)DevIOMemAlloc((usNbChps) * sizeof(WIT_FIELD_RECEIVE));

		if(psChamps )
		{
			if(RecupereChamps(pchParam,CAR_ESPACE, usNbChps, psChamps))
			{

				//Modif JR 25 juin 2008 on recherche d'abord -PWD

				for(i=0;i<usNbChps ;i++)
				{
					if(_stricmp(psChamps[i].acField,CHAMPS_PWD) == 0)
					{
						// securite
						if((i+1)<usNbChps)
						{
							// securite
							if(strlen(psChamps[i+1].acField) < WIT_LEN_CODE_ACCES + 1)
							{
								strcpy(pchCode, psChamps[i+1].acField);
								bRetour = TRUE;
							}
						}
					}
				}
				
				// si pas trouvé et pour assurer compatibilité 
				if (!bRetour)
				{
					// on recherche le champs -CODE
					for(i=0;i<usNbChps ;i++)
					{
						if(_stricmp(psChamps[i].acField,CHAMPS_CODE) == 0)
						{
							// securite
							if((i+1)<usNbChps)
							{
								// securite
								if(strlen(psChamps[i+1].acField) < WIT_LEN_CODE_ACCES + 1)
								{
									strcpy(pchCode, psChamps[i+1].acField);
									bRetour = TRUE;
								}
							}
						}
					}
				}
			}
			DevIOMemFree((PCHAR)psChamps);
		}
	}
//	}
	return(bRetour);
}
//----------------------------------------------------------------------------
//    FONCTION :
//       WITReturnHistoJAcquittement()
//
//    DESCRIPTION :
//		retourne l'info d'acquittement  
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		DEVIO_OK
//
//----------------------------------------------------------------------------
USHORT WITReturnHistoJAcquittement(PDEVIO_SRV_HISTORICAL pReqHisto)
{
USHORT	usAcquitAfaire = DEVIO_OK ;
USHORT	usInd;	

	//la donnée "acquittement" existe t elle pour J ??
	if(WITRechercheAdrDonneesHisto(pReqHisto,WIT_ADR_J_ACQUIT,&usInd))
	{
		usAcquitAfaire = pReqHisto->sObject[usInd].sValue.us;
	}
	

	return(usAcquitAfaire);

}
//----------------------------------------------------------------------------
//    FONCTION :
//       WITRenseigneHistoRAZ()
//
//    DESCRIPTION :
//		Renseigne l'info Booléenne de RAZ  
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		DEVIO_OK
//
//----------------------------------------------------------------------------
USHORT WITRenseigneHistoRAZ(PDEVIO_SRV_HISTORICAL pReqHisto,BOOL bRazDate)
{
USHORT	usErreur = DEVIO_OK ;
USHORT	usInd;	
HANDLE  hHistoricalHandle;
_DEVIO_HISTO_RECORD sRecord;
CHAR	achAdresseDonnee[DEVIO_LEN_ADDRESS+1];
CHAR	achAdresseBloc[DEVIO_LEN_ADDRESS+1];
	
	// on prepare l'enregistrement
	// l'horodatage
	DevIOGetTime(&sRecord.sTime);

	// pas d'erreur possible à ce stade..
	// on affecte le statut de histo 
	sRecord.usState = sRecord.usFreeState = DEVIO_OK;

	// la valeur
	sRecord.sValue.b = bRazDate;

	//la donnée "RAZ de la date" existe t elle pour J ??
	if(WITRechercheAdrDonneesHisto(pReqHisto,WIT_ADR_J_RAZ_DATE,&usInd))
	{
		
		// on ouvre un contexte d'historiques pour DevI/O : 
		usErreur = DevIOStartHistoricalRecord(pReqHisto, &hHistoricalHandle);
		
		// l'adresse bloc 
		strcpy(sRecord.aucBlocAddress, WIT_ADR_J);
		
		// l'adresse donnee 
		strcpy(sRecord.aucDataAddress, WIT_ADR_J_RAZ_DATE);
		
		// le type
		sRecord.usObjectType = pReqHisto->sObject[usInd].usType ;
		//c'est un historique mesure au sens de WIT
		sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
		// envoi de l'enregistrement
		usErreur = DevIOSetHistoricalRecord(hHistoricalHandle,sRecord);

		// fin des historiques.... 
		DevIOStopHistoricalRecord(hHistoricalHandle,usErreur);

		// Ajout CF 21/11/07 on modifie la requête de demande 
		// pour le cas où on enchainerait les demandes en automatique
		pReqHisto->sObject[usInd].sValue.b = bRazDate;


	}
	
	//la donnée "RAZ de la date" existe t elle pour T ??
	if(WITRechercheAdrDonneesHisto(pReqHisto,WIT_ADR_T_RAZ_DATE,&usInd))
	{
		// on ouvre un contexte d'historiques pour DevI/O : 
		usErreur = DevIOStartHistoricalRecord(pReqHisto, &hHistoricalHandle);
		
		memset(achAdresseDonnee, 0, DEVIO_LEN_ADDRESS);
		memset(achAdresseBloc, 0, DEVIO_LEN_ADDRESS);

		if(AnalyseAdresseLienHisto(pReqHisto->sObject[usInd].aucAddress,
								achAdresseBloc, achAdresseDonnee))
		{
			// l'adresse bloc = T/N°trace
			strcpy(sRecord.aucBlocAddress, achAdresseBloc);
		}
		else
		{
			// l'adresse bloc = T/N°trace
			strcpy(sRecord.aucBlocAddress, pReqHisto->sHistorical.aucDirFileEquipment);
		}
		
		// l'adresse donnee 
		strcpy(sRecord.aucDataAddress, WIT_ADR_T_RAZ_DATE);
		
		// le type
		sRecord.usObjectType = pReqHisto->sObject[usInd].usType ;
		
		//c'est un historique mesure au sens de WIT
		sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
		// envoi de l'enregistrement
		usErreur = DevIOSetHistoricalRecord(hHistoricalHandle,sRecord);

		// fin des historiques.... 
		DevIOStopHistoricalRecord(hHistoricalHandle,usErreur);

		// Ajout CF 21/11/07 on modifie la requête de demande 
		// pour le cas où on enchainerait les demandes en automatique
		pReqHisto->sObject[usInd].sValue.b = bRazDate;

	}
	
	//la donnée "RAZ de la date" existe t elle pour Trace ??
	if(WITRechercheAdrDonneesHisto(pReqHisto,WIT_ADR_TRACE_RAZ_DATE,&usInd))
	{
		// on ouvre un contexte d'historiques pour DevI/O : 
		usErreur = DevIOStartHistoricalRecord(pReqHisto, &hHistoricalHandle);
		
		memset(achAdresseDonnee, 0, DEVIO_LEN_ADDRESS);
		memset(achAdresseBloc, 0, DEVIO_LEN_ADDRESS);

		if(AnalyseAdresseLienHisto(pReqHisto->sObject[usInd].aucAddress,
								achAdresseBloc, achAdresseDonnee))
		{
			// l'adresse bloc = T/N°trace
			strcpy(sRecord.aucBlocAddress, achAdresseBloc);
		}
		else
		{
			// l'adresse bloc = T/N°trace
			strcpy(sRecord.aucBlocAddress, pReqHisto->sHistorical.aucDirFileEquipment);
		}
		
		// l'adresse donnee 
		strcpy(sRecord.aucDataAddress, WIT_ADR_TRACE_RAZ_DATE);
		
		// le type
		sRecord.usObjectType = pReqHisto->sObject[usInd].usType ;
		
		//c'est un historique mesure au sens de WIT
		sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
		// envoi de l'enregistrement
		usErreur = DevIOSetHistoricalRecord(hHistoricalHandle,sRecord);

		// fin des historiques.... 
		DevIOStopHistoricalRecord(hHistoricalHandle,usErreur);

		// Ajout CF 21/11/07 on modifie la requête de demande 
		// pour le cas où on enchainerait les demandes en automatique
		pReqHisto->sObject[usInd].sValue.b = bRazDate;

	}

	return(usErreur);

}

//----------------------------------------------------------------------------
//    FONCTION :
//       ADDStartAndStopGuillemet()
//
//    DESCRIPTION :
//		ajoute un caractere " en début et fin de chaine.
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
VOID ADDStartAndStopGuillemet(PBYTE pbyValeur, PUSHORT pusLng)
{
CHAR	achAdresseGuillemet[DEVIO_LEN_ADDRESS_EQUIPMENT+1];

	memset(achAdresseGuillemet,0,DEVIO_LEN_ADDRESS_EQUIPMENT);

	if(pbyValeur[0] != CAR_GUILLEMET)
	{
		sprintf(achAdresseGuillemet,
					"%c%s%c",
					CAR_GUILLEMET,
					pbyValeur,
					CAR_GUILLEMET);

		strcpy(pbyValeur,achAdresseGuillemet);
		*pusLng = *pusLng + 2;


	}

}




VOID WITHistoReadDateUltimeInRequest(PDEVIO_SRV_HISTORICAL pReqHisto,PULONG pulTime)
{
	PSZ pszUltime;

	pszUltime = strstr(pReqHisto->sHistorical.achIEContext,"-ULTIME");

	if(pszUltime)
	{
		sscanf(&pszUltime[strlen("-ULTIME")],"%lu",pulTime);
	}
	else
		*pulTime = 0;
	
}


VOID WITHistoReadDateInRequest(PDEVIO_SRV_HISTORICAL pReqHisto,PSZ pszDate)
{
	PSZ pszUltime;

	pszUltime = strstr(pReqHisto->sHistorical.achIEContext,"-ULTIME");

	if(pszUltime)
		pszUltime[0] = 0;

	sprintf(pszDate,"%s",pReqHisto->sHistorical.achIEContext);


	if(pszUltime)
		pszUltime[0] = '-';
}



VOID WITHistoWriteDateUltimeInRequest(PDEVIO_SRV_HISTORICAL pReqHisto,ULONG ulTime)
{
	UCHAR aucUltime[DEVIO_LEN_PARAMETERS + 1];
	PSZ pszUltime;

	pszUltime = strstr(pReqHisto->sHistorical.achIEContext,"-ULTIME");

	if(pszUltime == 0)
	{
		sprintf(aucUltime,"-ULTIME%lu",ulTime);
		strcat(pReqHisto->sHistorical.achIEContext,aucUltime);
	}
	else
	{
		sprintf(pszUltime,"-ULTIME%lu",ulTime);
	}

}

VOID WITHistoWriteDateInRequest(PDEVIO_SRV_HISTORICAL pReqHisto,PSZ pszDate)
{
	UCHAR aucTmp[DEVIO_LEN_PARAMETERS + 1];
	PSZ pszUltime;


	memset(aucTmp,0,DEVIO_LEN_PARAMETERS + 1);
	pszUltime = strstr(pReqHisto->sHistorical.achIEContext,"-ULTIME");

	if(pszUltime)
		sprintf(aucTmp,"%s",pszUltime);

	sprintf(pReqHisto->sHistorical.achIEContext,"%s",pszDate);
	if(strlen(aucTmp))
		strcat(pReqHisto->sHistorical.achIEContext,aucTmp);
}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITHistoSaveContext()
//
//    DESCRIPTION :
//		Sauvegarde les infos utiles  (date, index ) pour les futures demandes
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		DEVIO_OK
//
//----------------------------------------------------------------------------
USHORT WITHistoSaveContext(PDEVIO_SRV_HISTORICAL pReqHisto, USHORT usTypeInfo, PWIT_CONTEXT_HISTO psContexthisto)
{
USHORT	usErreur = DEVIO_OK ;
UCHAR   pszRepfileHistoricalJ[MAX_PATH];
UCHAR   pszRepfileHistoricalJIndex[MAX_PATH];
UCHAR   pszRepfileHistoricalJIndexAcquit[MAX_PATH];
UCHAR   pszRepfileHistoricalT[MAX_PATH];
UCHAR   pszRepfileHistoricalTulTime[MAX_PATH];
UCHAR   pszRepfileHistoricalTRACE[MAX_PATH];
UCHAR   pszRepfileHistoricalTraceulTime[MAX_PATH];
FILE	*pFic;
INT		iAdresse;

	switch(usTypeInfo)	
	{
	case WIT_HISTO_INFO_DATEJ :
		// construction du fichier
		sprintf(pszRepfileHistoricalJ,
					"%s\\%s_%ld_%ld.txt", 
					pszRepDataBase, 
					WIT_FILE_SAVE_DATE_J,
					pReqHisto->hEquipmentHandle, // ou psContexthisto->hEquipmentHandle
					pReqHisto->hHandle);

		
		// ouverture du fichier de save en écriture 
		pFic = fopen(pszRepfileHistoricalJ,"w");
		
		if(pFic)
		{
			fprintf(pFic,"%s",psContexthisto->stEnteteJ.achDate);
			fclose(pFic);
		}
		break;


	case WIT_HISTO_INFO_INDEXJ :
		// construction du fichier
		sprintf(pszRepfileHistoricalJIndex,
					"%s\\%s_%ld_%ld.txt", 
					pszRepDataBase, 
					WIT_FILE_SAVE_DATE_J_INDEX,
					pReqHisto->hEquipmentHandle,
					pReqHisto->hHandle);
		
		// ouverture du fichier de save en écriture 
		pFic = fopen(pszRepfileHistoricalJIndex,"w");
		
		if(pFic)
		{
			fprintf(pFic,"%s",psContexthisto->stEnteteJ.achIndex);
			fclose(pFic);
		}
		break;

	case WIT_HISTO_INFO_INDEXJACQUIT : 
		// construction du fichier
		sprintf(pszRepfileHistoricalJIndexAcquit,
					"%s\\%s_%ld_%ld.txt", 
					pszRepDataBase, 
					WIT_FILE_SAVE_DATE_J_INDEX_ACQUIT,
					pReqHisto->hEquipmentHandle,
					pReqHisto->hHandle);

		
		// ouverture du fichier de save en écriture 
		pFic = fopen(pszRepfileHistoricalJIndexAcquit,"w");
		
		if(pFic)
		{
			fprintf(pFic,"%s",psContexthisto->stEnteteJ.achIndex);
			fclose(pFic);
		}
		break;

	case WIT_HISTO_INFO_DATET_ULTIME:
		// construction du fichier
		iAdresse = atoi(psContexthisto->stEnteteT.aucAddress);
		sprintf(pszRepfileHistoricalTulTime,
					"%s\\%s_%ld_%d.txt", 
					pszRepDataBase, 
					WIT_FILE_SAVE_DATE_T_ULTIME,
					pReqHisto->hEquipmentHandle,
					iAdresse);

		// ouverture du fichier de save en écriture 
		pFic = fopen(pszRepfileHistoricalTulTime,"w");
		if(pFic)
		{
			fprintf(pFic,"%lu",psContexthisto->stEnteteT.ulTempsPlusRecent);
			fclose(pFic);
		}
		break;


	case WIT_HISTO_INFO_DATET:
		// construction du fichier
		iAdresse = atoi(psContexthisto->stEnteteT.aucAddress);
		sprintf(pszRepfileHistoricalT,
					"%s\\%s_%ld_%d.txt", 
					pszRepDataBase, 
					WIT_FILE_SAVE_DATE_T,
					pReqHisto->hEquipmentHandle,
					iAdresse);

		// ouverture du fichier de save en écriture 
		pFic = fopen(pszRepfileHistoricalT, "w");
		if(pFic)
		{
			fprintf(pFic,"%s",psContexthisto->stEnteteT.achTempsPlusRecent);
			fclose(pFic);
		}

		break;
	case WIT_HISTO_INFO_DATETRACE_ULTIME:
		// construction du fichier
		iAdresse = atoi(psContexthisto->stEnteteT.aucAddress);
		sprintf(pszRepfileHistoricalTraceulTime,
					"%s\\%s_%ld_%d.txt", 
					pszRepDataBase, 
					WIT_FILE_SAVE_DATE_TRACE_ULTIME,
					pReqHisto->hEquipmentHandle,
					iAdresse);

		// ouverture du fichier de save en écriture 
		pFic = fopen(pszRepfileHistoricalTraceulTime,"w");
		if(pFic)
		{
			fprintf(pFic,"%llu",psContexthisto->sRecord.sTime.ulTimeT);
			fclose(pFic);
		}
		break;

	case WIT_HISTO_INFO_DATETRACE:
		// construction du fichier
		iAdresse = atoi(psContexthisto->stEnteteT.aucAddress);
		sprintf(pszRepfileHistoricalTRACE,
					"%s\\%s_%ld_%d.txt", 
					pszRepDataBase, 
					WIT_FILE_SAVE_DATE_TRACE,
					pReqHisto->hEquipmentHandle,
					iAdresse);

		// ouverture du fichier de save en écriture 
		pFic = fopen(pszRepfileHistoricalTRACE, "w");
		if(pFic)
		{
			fprintf(pFic,"%s",psContexthisto->stEnteteT.achTempsPlusRecent);
			fclose(pFic);
		}

		break;
	
	default :
			usErreur = DEVIO_NO_OK ;
		break;
		
	}

	return(usErreur);
}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITHistoReadContext()
//
//    DESCRIPTION :
//		Récupérer l'index ou la date dans le fichier
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		DEVIO_OK
//
//----------------------------------------------------------------------------
USHORT WITHistoReadContext(PDEVIO_SRV_HISTORICAL pReqHisto,USHORT usTypeInfo, PSZ pszIndexDate, PULONG pulLastTimeT)
{
USHORT	usErreur = DEVIO_NO_OK ;
UCHAR   pszRepfileHistoricalJ[MAX_PATH];
UCHAR   pszRepfileHistoricalJIndex[MAX_PATH];
UCHAR   pszRepfileHistoricalJIndexAcquit[MAX_PATH];
UCHAR   pszRepfileHistoricalTulTime[MAX_PATH];
UCHAR   pszRepfileHistoricalT[MAX_PATH];
UCHAR   pszRepfileHistoricalTraceulTime[MAX_PATH];
UCHAR   pszRepfileHistoricalTrace[MAX_PATH];
FILE	*pFic;
CHAR	achIndex[LEN_INDEX_J];
CHAR	achDate[LEN_DATE_J];
INT		iErreur;
INT		iAdresse;
ULONG	ulTimeTFile=0;
PCHAR	pchTmpAdresse;
USHORT	y ;


	switch(usTypeInfo)	
	{
	case WIT_HISTO_INFO_DATEJ :
		// construction du fichier
		sprintf(pszRepfileHistoricalJ,
					"%s\\%s_%ld_%ld.txt", 
					pszRepDataBase, 
					WIT_FILE_SAVE_DATE_J,
					pReqHisto->hEquipmentHandle,
					pReqHisto->hHandle);
		
		// ouverture du fichier de save en lecture 
		pFic = fopen(pszRepfileHistoricalJ,"r");
		if(pFic)
		{
			iErreur=fscanf(pFic,"%s",achDate);
			// securite
			if((strlen(achDate) > 0) && (iErreur > 0))
			{
				usErreur = DEVIO_OK;
				strcpy(pszIndexDate,achDate);
			}
			fclose(pFic);
		}
		break;


	case WIT_HISTO_INFO_INDEXJ :
		// construction du fichier
		sprintf(pszRepfileHistoricalJIndex,
					"%s\\%s_%ld_%ld.txt", 
					pszRepDataBase, 
					WIT_FILE_SAVE_DATE_J_INDEX,
					pReqHisto->hEquipmentHandle,
					pReqHisto->hHandle);
		
		// ouverture du fichier de save en lecture 
		pFic = fopen(pszRepfileHistoricalJIndex,"r");
		
		if(pFic)
		{
			iErreur=fscanf(pFic,"%s",achIndex);
			// securite
			if((strlen(achIndex) > 0) && (iErreur > 0))
			{
				usErreur = DEVIO_OK;
				strcpy(pszIndexDate,achIndex);
			}
			fclose(pFic);
		}

		break;

	case WIT_HISTO_INFO_INDEXJACQUIT : 
		// construction du fichier
		sprintf(pszRepfileHistoricalJIndexAcquit,
					"%s\\%s_%ld_%ld.txt", 
					pszRepDataBase, 
					WIT_FILE_SAVE_DATE_J_INDEX_ACQUIT,
					pReqHisto->hEquipmentHandle,
					pReqHisto->hHandle);

		// ouverture du fichier de save en lecture 
		pFic = fopen(pszRepfileHistoricalJIndexAcquit,"r");
		
		if(pFic)
		{
			iErreur=fscanf(pFic,"%s",achIndex);
			// securite
			if((strlen(achIndex) > 0) && (iErreur > 0))
			{
				usErreur = DEVIO_OK;
				strcpy(pszIndexDate,achIndex);
			}
			fclose(pFic);
		}

		break;
		
	case WIT_HISTO_INFO_DATET:
		// rechercher le numero de la trace 
		pchTmpAdresse = pReqHisto->sHistorical.aucDirFileEquipment;

		for(y=0; y<strlen(pReqHisto->sHistorical.aucDirFileEquipment) ;y++)
		{
			// si caractere slash +1 -> debut du numero de trace 
			if(pReqHisto->sHistorical.aucDirFileEquipment[y] == CAR_SLASH)
			{
				// securite
				if((y+1) < (USHORT)strlen(pReqHisto->sHistorical.aucDirFileEquipment))
				{
					pchTmpAdresse++;
					break;
				}
			}
			else
			{
				pchTmpAdresse++;
			}
		}
		iAdresse = atoi(pchTmpAdresse);

		// construction du fichier
		sprintf(pszRepfileHistoricalT,
					"%s\\%s_%ld_%d.txt", 
					pszRepDataBase, 
					WIT_FILE_SAVE_DATE_T,
					pReqHisto->hEquipmentHandle,
					iAdresse);

		// ouverture du fichier de save en lecture 
		// un fichier par trace, construit par rapport au numéro de trace
		pFic = fopen(pszRepfileHistoricalT,"r");
		if(pFic != NULL)
		{
			iErreur=fscanf(pFic,"%s",achDate);
			// securite
			if((strlen(achDate) > 0) && (iErreur > 0))
			{
				usErreur = DEVIO_OK;
				strcpy(pszIndexDate,achDate);
				
			}
			fclose(pFic);
		}

		break;

	case WIT_HISTO_INFO_DATET_ULTIME:
		// rechercher le numero de la trace 
		pchTmpAdresse = pReqHisto->sHistorical.aucDirFileEquipment;

		for(y=0; y<strlen(pReqHisto->sHistorical.aucDirFileEquipment) ;y++)
		{
			// si caractere slash +1 -> debut du numero de trace 
			if(pReqHisto->sHistorical.aucDirFileEquipment[y] == CAR_SLASH)
			{
				// securite
				if((y+1) < (USHORT)strlen(pReqHisto->sHistorical.aucDirFileEquipment))
				{
					pchTmpAdresse++;
					break;
				}
			}
			else
			{
				pchTmpAdresse++;
			}
		}
		iAdresse = atoi(pchTmpAdresse);

		// construction du fichier
		sprintf(pszRepfileHistoricalTulTime,
					"%s\\%s_%ld_%d.txt", 
					pszRepDataBase, 
					WIT_FILE_SAVE_DATE_T_ULTIME,
					pReqHisto->hEquipmentHandle,
					iAdresse);

		// ouverture du fichier de save en lecture 
		pFic = fopen(pszRepfileHistoricalTulTime,"r");
		if(pFic != NULL)
		{
			iErreur = fscanf(pFic,"%lu",&ulTimeTFile);

			// securite
			if((ulTimeTFile > 0) && (iErreur > 0))
			{
				usErreur = DEVIO_OK;
				//strcpy(pszIndexDate,achIndex);
				*pulLastTimeT = ulTimeTFile;
			}

			fclose(pFic);
		}

		break;
	case WIT_HISTO_INFO_DATETRACE:
		// rechercher le numero de la trace 
		pchTmpAdresse = pReqHisto->sHistorical.aucDirFileEquipment;

		for(y=0; y<strlen(pReqHisto->sHistorical.aucDirFileEquipment) ;y++)
		{
			// si caractere slash +1 -> debut du numero de trace 
			if(pReqHisto->sHistorical.aucDirFileEquipment[y] == CAR_SLASH)
			{
				// securite
				if((y+1) < (USHORT)strlen(pReqHisto->sHistorical.aucDirFileEquipment))
				{
					pchTmpAdresse++;
					break;
				}
			}
			else
			{
				pchTmpAdresse++;
			}
		}
		iAdresse = atoi(pchTmpAdresse);

		// construction du fichier
		sprintf(pszRepfileHistoricalTrace,
					"%s\\%s_%ld_%d.txt", 
					pszRepDataBase, 
					WIT_FILE_SAVE_DATE_TRACE_ULTIME,
					pReqHisto->hEquipmentHandle,
					iAdresse);

		// ouverture du fichier de save en lecture 
		// un fichier par trace, construit par rapport au numéro de trace
		pFic = fopen(pszRepfileHistoricalTrace,"r");
		if(pFic != NULL)
		{
			iErreur=fscanf(pFic,"%s",achDate);
			// securite
			if((strlen(achDate) > 0) && (iErreur > 0))
			{
				usErreur = DEVIO_OK;
				strcpy(pszIndexDate,achDate);
				
			}
			fclose(pFic);
		}

		break;

	case WIT_HISTO_INFO_DATETRACE_ULTIME:
		// rechercher le numero de la trace 
		pchTmpAdresse = pReqHisto->sHistorical.aucDirFileEquipment;

		for(y=0; y<strlen(pReqHisto->sHistorical.aucDirFileEquipment) ;y++)
		{
			// si caractere slash +1 -> debut du numero de trace 
			if(pReqHisto->sHistorical.aucDirFileEquipment[y] == CAR_SLASH)
			{
				// securite
				if((y+1) < (USHORT)strlen(pReqHisto->sHistorical.aucDirFileEquipment))
				{
					pchTmpAdresse++;
					break;
				}
			}
			else
			{
				pchTmpAdresse++;
			}
		}
		iAdresse = atoi(pchTmpAdresse);

		// construction du fichier
		sprintf(pszRepfileHistoricalTraceulTime,
					"%s\\%s_%ld_%d.txt", 
					pszRepDataBase, 
					WIT_FILE_SAVE_DATE_TRACE_ULTIME,
					pReqHisto->hEquipmentHandle,
					iAdresse);

		// ouverture du fichier de save en lecture 
		pFic = fopen(pszRepfileHistoricalTraceulTime,"r");
		if(pFic != NULL)
		{
			iErreur = fscanf(pFic,"%lu",&ulTimeTFile);

			// securite
			if((ulTimeTFile > 0) && (iErreur > 0))
			{
				usErreur = DEVIO_OK;
				//strcpy(pszIndexDate,achIndex);
				*pulLastTimeT = ulTimeTFile;
			}

			fclose(pFic);
			

		}
		break;
	
	default :
			usErreur = DEVIO_NO_OK ;
		break;
		
	}

	return(usErreur);
}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITHistoDeleteContext()
//
//    DESCRIPTION :
//		Supprimer le fichier pour l'index ou la date
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		DEVIO_OK
//
//----------------------------------------------------------------------------
USHORT WITHistoDeleteContext(PDEVIO_SRV_HISTORICAL pReqHisto,USHORT usTypeInfo)
{
USHORT	usErreur = DEVIO_NO_OK ;
//UCHAR   pszRepfileHistoricalJ[MAX_PATH];
UCHAR   pszRepfileHistoricalJIndex[MAX_PATH];
UCHAR   pszRepfileHistoricalJIndexAcquit[MAX_PATH];
UCHAR   pszRepfileHistoricalTulTime[MAX_PATH];
//UCHAR   pszRepfileHistoricalT[MAX_PATH];
UCHAR   pszRepfileHistoricalTraceulTime[MAX_PATH];
//UCHAR   pszRepfileHistoricalTrace[MAX_PATH];
//FILE	*pFic;
//CHAR	achIndex[LEN_INDEX_J];
//CHAR	achDate[LEN_DATE_J];
//INT		iErreur;
INT		iAdresse;
ULONG	ulTimeTFile=0;
PCHAR	pchTmpAdresse;
USHORT	y ;


	switch(usTypeInfo)	
	{
	case WIT_HISTO_INFO_DATEJ :
		break;


	case WIT_HISTO_INFO_INDEXJ : 

		break;

	case WIT_HISTO_INFO_INDEXJACQUIT : 
		// construction du fichier
		sprintf(pszRepfileHistoricalJIndexAcquit,
					"%s\\%s_%ld_%ld.txt", 
					pszRepDataBase, 
					WIT_FILE_SAVE_DATE_J_INDEX_ACQUIT,
					pReqHisto->hEquipmentHandle,
					pReqHisto->hHandle);

		// construction du fichier
		sprintf(pszRepfileHistoricalJIndex,
					"%s\\%s_%ld_%ld.txt", 
					pszRepDataBase, 
					WIT_FILE_SAVE_DATE_J_INDEX,
					pReqHisto->hEquipmentHandle,
					pReqHisto->hHandle);

		CopyFile(pszRepfileHistoricalJIndex,pszRepfileHistoricalJIndexAcquit,FALSE);

		break;

	case WIT_HISTO_INFO_DATET:

		break;

	case WIT_HISTO_INFO_DATET_ULTIME:
		// rechercher le numero de la trace 
		// strcpy(pchTmpAdresse,pReqHisto->sHistorical.aucDirFileEquipment);
		pchTmpAdresse = pReqHisto->sHistorical.aucDirFileEquipment;

		for(y=0; y<strlen(pReqHisto->sHistorical.aucDirFileEquipment) ;y++)
		{
			// si caractere slash +1 -> debut du numero de trace 
			if(pReqHisto->sHistorical.aucDirFileEquipment[y] == CAR_SLASH)
			{
				// securite
				if((y+1) < (USHORT)strlen(pReqHisto->sHistorical.aucDirFileEquipment))
				{
					pchTmpAdresse++;
					break;
				}
			}
			else
			{
				pchTmpAdresse++;
			}
		}
		iAdresse = atoi(pchTmpAdresse);

		// construction du fichier
		sprintf(pszRepfileHistoricalTulTime,
					"%s\\%s_%ld_%d.txt", 
					pszRepDataBase, 
					WIT_FILE_SAVE_DATE_T_ULTIME,
					pReqHisto->hEquipmentHandle,
					iAdresse);

		DeleteFile(pszRepfileHistoricalTulTime);

		break;
	case WIT_HISTO_INFO_DATETRACE:

		break;

	case WIT_HISTO_INFO_DATETRACE_ULTIME:
		// rechercher le numero de la trace 
		pchTmpAdresse = pReqHisto->sHistorical.aucDirFileEquipment;

		for(y=0; y<strlen(pReqHisto->sHistorical.aucDirFileEquipment) ;y++)
		{
			// si caractere slash +1 -> debut du numero de trace 
			if(pReqHisto->sHistorical.aucDirFileEquipment[y] == CAR_SLASH)
			{
				// securite
				if((y+1) < (USHORT)strlen(pReqHisto->sHistorical.aucDirFileEquipment))
				{
					pchTmpAdresse++;
					break;
				}
			}
			else
			{
				pchTmpAdresse++;
			}
		}
		iAdresse = atoi(pchTmpAdresse);
		// construction du fichier
		sprintf(pszRepfileHistoricalTraceulTime,
					"%s\\%s_%ld_%d.txt", 
					pszRepDataBase, 
					WIT_FILE_SAVE_DATE_TRACE_ULTIME,
					pReqHisto->hEquipmentHandle,
					iAdresse);

		DeleteFile(pszRepfileHistoricalTraceulTime);

		break;
	
	default :
			usErreur = DEVIO_NO_OK ;
		break;
		
	}

	return(usErreur);
}


BOOL WITExtractNumRessByName(PSZ pszName,INT len,
							   PINT piParameterValue,
							   PDEVIO_EQUIP_WIT pCtxEqt)
{
BOOL	bFindRessource = FALSE;
USHORT  usCmp;
	if(strcmp(pszName,"")!=0)
	{
		// les données du bloc pour les ressources découvertes
		for(usCmp = 0 ; usCmp < MAX_RESSOURCE ; usCmp++)
		{
			if(strncmp(pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usCmp].aucDescription,pszName, len)==0 &&
				(INT)strlen(pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usCmp].aucDescription) == len) // Ne pas détecter les sous chaines
			{
				bFindRessource = TRUE;
				*piParameterValue = pCtxEqt->psDiscoveryRessRequest->sDiscoveryRecordRess[usCmp].usNumRess;
				break;
			}
		}
	}
return(bFindRessource);
}




BOOL WITExtractNumRess(CHAR pszAllParameters[],		PSZ pszParameterLookfor,
							   PINT piParameterValue)
{
USHORT usErreur = DEVIO_OK;
PSZ pszParameter ;
CHAR  pszAllParametersSave[MAX_PATH];
BOOL	bFindRessource;

	// par défaut
	bFindRessource = FALSE;
	*piParameterValue = DISCO_PREFIXE_VARIABLE_RESSOURCE_DEFAUT;

	strcpy(pszAllParametersSave,pszAllParameters);

	// rechercher le numero de ressource associée, de type Brxxx, FRxxx
	if(pszParameter = strstr(pszAllParametersSave , pszParameterLookfor) )
	{
		if(pszParameter < (pszAllParametersSave + strlen(pszAllParametersSave) - strlen(pszParameterLookfor))   )
		{
			// se placer derrière la chaine (Br ou Fr)
			pszParameter = pszParameter + strlen(pszParameterLookfor) ;
			if((pszParameter[0] >= '0') && (pszParameter[0] <= '9')) // DDM5008
			{
				*piParameterValue = atoi(pszParameter);
				bFindRessource = TRUE ;
			}
		}
	}

return(bFindRessource);
}

USHORT WITCalculDateFin(USHORT usDayStart, USHORT usMonthStart,USHORT usNbJour, PUSHORT pusDayEnd, PUSHORT pusMonthEnd)

{
USHORT	usErreur = DEVIO_OK ;
FILETIME	sFileCurrentTime;
SYSTEMTIME	sSystCurrentTime;
ULONGLONG		ullStartTime;
ULONGLONG		ullNbJour;

	// Récupération de l'horodatage courant
	GetSystemTimeAsFileTime(&sFileCurrentTime);
	FileTimeToSystemTime( &sFileCurrentTime, &sSystCurrentTime);

	//on affecte les jours et mois
	sSystCurrentTime.wMonth = usMonthStart;
	sSystCurrentTime.wDay = usDayStart;
	sSystCurrentTime.wHour = 0;
	sSystCurrentTime.wMinute = 0;
	sSystCurrentTime.wSecond = 0;
	sSystCurrentTime.wMilliseconds = 0;

	// conversion
	SystemTimeToFileTime( &sSystCurrentTime, &sFileCurrentTime );

	// ajout de la durée
	ullStartTime = sFileCurrentTime.dwHighDateTime;
	ullStartTime = ullStartTime << 32;
	ullStartTime = ullStartTime +sFileCurrentTime.dwLowDateTime;
	ullNbJour = (ULONGLONG) usNbJour;

	ullStartTime = ullStartTime + (ullNbJour*24*60*60*1000*10000);
	sFileCurrentTime.dwHighDateTime =  (DWORD) (ullStartTime / 0x100000000);
	sFileCurrentTime.dwLowDateTime  =  (DWORD) (ullStartTime % 0x100000000);

	// conversion
	FileTimeToSystemTime( &sFileCurrentTime, &sSystCurrentTime);

	//extrait mois et jour
	*pusMonthEnd = sSystCurrentTime.wMonth ;
	*pusDayEnd = sSystCurrentTime.wDay;

	return(usErreur);

}

USHORT WITCalculNbJours(USHORT usDayStart, USHORT usMonthStart, USHORT usDayEnd, USHORT usMonthEnd, PUSHORT pusNbJour)

{
USHORT	usErreur = DEVIO_OK ;
FILETIME	sFileDateStartTime;
SYSTEMTIME	sSystDateStartTime;
FILETIME	sFileDateEndTime;
SYSTEMTIME	sSystDateEndTime;
ULONGLONG		ullStartTime;
ULONGLONG		ullEndTime;
ULONGLONG		ullDuree;
ULONGLONG		ullTmp;

	// Récupération de l'horodatage courant
	GetSystemTimeAsFileTime(&sFileDateStartTime);
	FileTimeToSystemTime( &sFileDateStartTime, &sSystDateStartTime);

	//on affecte les jours et mois
	sSystDateStartTime.wMonth = usMonthStart;
	sSystDateStartTime.wDay = usDayStart;
	sSystDateStartTime.wHour = 0;
	sSystDateStartTime.wMinute = 0;
	sSystDateStartTime.wSecond = 0;
	sSystDateStartTime.wMilliseconds = 0;

	// conversion
	SystemTimeToFileTime( &sSystDateStartTime, &sFileDateStartTime );
	ullStartTime = sFileDateStartTime.dwHighDateTime;
	ullStartTime = ullStartTime << 32;
	ullStartTime = ullStartTime +sFileDateStartTime.dwLowDateTime;


	// Récupération de l'horodatage courant
	GetSystemTimeAsFileTime(&sFileDateEndTime);
	FileTimeToSystemTime( &sFileDateEndTime, &sSystDateEndTime);

	//on affecte les jours et mois
	sSystDateEndTime.wMonth = usMonthEnd;
	sSystDateEndTime.wDay = usDayEnd;
	sSystDateEndTime.wHour = 0;
	sSystDateEndTime.wMinute = 0;
	sSystDateEndTime.wSecond = 0;
	sSystDateEndTime.wMilliseconds = 0;

	// conversion
	SystemTimeToFileTime( &sSystDateEndTime, &sFileDateEndTime );
	
	ullEndTime = sFileDateEndTime.dwHighDateTime;
	ullEndTime = ullEndTime << 32;
	ullEndTime = ullEndTime +sFileDateEndTime.dwLowDateTime;

	while (ullEndTime < ullStartTime)
	{
		// on recalcule avec une année en plus
		sSystDateEndTime.wYear ++;
		// conversion
		SystemTimeToFileTime( &sSystDateEndTime, &sFileDateEndTime );
		
		ullEndTime = sFileDateEndTime.dwHighDateTime;
		ullEndTime = ullEndTime << 32;
		ullEndTime = ullEndTime +sFileDateEndTime.dwLowDateTime;

	}
	
	// calcul de la durée
	ullDuree = ullEndTime - ullStartTime;

	// calcul du nbJours
	ullTmp = ullDuree / 24 /60 / 60 / 1000 / 10000;
	*pusNbJour = (USHORT)ullTmp;
	
	return(usErreur);

}

USHORT WITReadFileOrderForPE(PDEVIO_EQUIP_WIT pCtxEqt)

{
USHORT	usErreur = DEVIO_OK ;
USHORT	usCmp;

PDEVIO_TIME_ZONE_EXCEPTION_PERIOD pExceptionPeriod = pCtxEqt->pFileOrder->pFirstPlanning->pFirstExceptionPeriod;


	usCmp=0;
	while (( pExceptionPeriod ) && (usCmp < MAX_EXCEPTION_CLIP))
	{

		// Liste 1
		pCtxEqt->psException1Request->sExceptionRecord[usCmp].usStartDateJour =	
			pExceptionPeriod->usStartDay;

		pCtxEqt->psException1Request->sExceptionRecord[usCmp].usStartDateMois =	
			pExceptionPeriod->usStartMonth;
		
		pCtxEqt->psException1Request->sExceptionRecord[usCmp].usStopDateJour =	
			pExceptionPeriod->usStopDay;
		
		pCtxEqt->psException1Request->sExceptionRecord[usCmp].usStopDateMois =	
			pExceptionPeriod->usStopMonth;
		
		// Liste 2
		pExceptionPeriod = pExceptionPeriod->pNextExceptionPeriod;

		pCtxEqt->psException2Request->sExceptionRecord[usCmp].usStartDateJour =	
			pExceptionPeriod->usStartDay;

		pCtxEqt->psException2Request->sExceptionRecord[usCmp].usStartDateMois =	
			pExceptionPeriod->usStartMonth;
		
		pCtxEqt->psException2Request->sExceptionRecord[usCmp].usStopDateJour =	
			pExceptionPeriod->usStopDay;
		
		pCtxEqt->psException2Request->sExceptionRecord[usCmp].usStopDateMois =	
			pExceptionPeriod->usStopMonth;

		usCmp++;
		pExceptionPeriod = pExceptionPeriod->pNextExceptionPeriod;
	}


	return(usErreur);

}

USHORT WITPlanningAddDayException(PDEVIO_TIME_ZONE_EXCEPTION_PERIOD pExceptionPeriodEnCours, PDEVIO_SRV_READ psSrvReadPB, enum e_DevIOTimeZoneIdDay usDayType, PUSHORT pusIndiceTabStart)
{

USHORT			usErreur = DEVIO_OK ;
PDEVIO_TIME_ZONE_DAY pDayException;
PDEVIO_TIME_ZONE_TIME_PERIOD pTimePeriodException;

	pDayException = DevIOTimeZoneAllocDay();
	DevIOTimeZoneAddExceptionPeriodDay(pExceptionPeriodEnCours, pDayException);
	pDayException->eIDDay = usDayType ;
		
	// Heures d'exception issue de PB
	pTimePeriodException = DevIOTimeZoneAllocTimePeriod();
	DevIOTimeZoneAddDayTimePeriod(pDayException, pTimePeriodException);

	// ED le 21/1 2008 : créer un ID pour la tranche horaire : ON MET 1 EN DUR CAR IL N'Y AURA TOUJOURS QU'UNE SEULE PERIODE PAR JOUR..
	strcpy(pTimePeriodException->achIDTimePeriod,"1" );
	strcpy(pTimePeriodException->achName,"1" );

	pTimePeriodException->usStartHour = psSrvReadPB->sObject[*pusIndiceTabStart].sValue.us;
	(*pusIndiceTabStart)++;
	pTimePeriodException->usStartMinute = psSrvReadPB->sObject[*pusIndiceTabStart].sValue.us;
	(*pusIndiceTabStart)++;
	pTimePeriodException->usStopHour = psSrvReadPB->sObject[*pusIndiceTabStart].sValue.us;
	(*pusIndiceTabStart)++;
	pTimePeriodException->usStopMinute = psSrvReadPB->sObject[*pusIndiceTabStart].sValue.us;
	(*pusIndiceTabStart)++;

	return(usErreur);

}
USHORT WITPlanningAddDay(PDEVIO_TIME_ZONE_PLANNING pPlanningEnCours, PDEVIO_SRV_READ psSrvReadPB, enum e_DevIOTimeZoneIdDay usDayType, PUSHORT pusIndiceTabStart)
{

USHORT			usErreur = DEVIO_OK ;
PDEVIO_TIME_ZONE_DAY pDay;
PDEVIO_TIME_ZONE_TIME_PERIOD pTimePeriod;

	pDay = DevIOTimeZoneAllocDay();
	DevIOTimeZoneAddPlanningDay(pPlanningEnCours, pDay);
	pDay->eIDDay = usDayType; // DEVIO_TIME_ZONE_ID_DAY_MONDAY ;

	// plage horaire
	pTimePeriod = DevIOTimeZoneAllocTimePeriod();

	// ED le 21/1 2008 : créer un ID pour la tranche horaire : ON MET 1 EN DUR CAR IL N'Y AURA TOUJOURS QU'UNE SEULE PERIODE PAR JOUR..
	strcpy(pTimePeriod->achIDTimePeriod,"1");
	strcpy(pTimePeriod->achName,"1");

	DevIOTimeZoneAddDayTimePeriod(pDay, pTimePeriod);
 
	pTimePeriod->usStartHour = psSrvReadPB->sObject[*pusIndiceTabStart].sValue.us;
	(*pusIndiceTabStart)++;
	pTimePeriod->usStartMinute = psSrvReadPB->sObject[*pusIndiceTabStart].sValue.us;
	(*pusIndiceTabStart)++;
	pTimePeriod->usStopHour = psSrvReadPB->sObject[*pusIndiceTabStart].sValue.us;
	(*pusIndiceTabStart)++;
	pTimePeriod->usStopMinute = psSrvReadPB->sObject[*pusIndiceTabStart].sValue.us;
	(*pusIndiceTabStart)++;

	return(usErreur);

}

USHORT WITSendServerPlanningForClip(PDEVIO_EQUIP_WIT pCtxEqt, PDEVIO_SRV_READ	psSrvRead)
{
USHORT			usErreur = DEVIO_OK ;

USHORT	usCmp,usCmpData, usCmpDataException;

PDEVIO_TIME_ZONE_PLANNING pPlanning;
PDEVIO_TIME_ZONE_EXCEPTION_PERIOD pExceptionPeriod;


	pPlanning = DevIOTimeZoneAllocPlanning();

	DevIOTimeZoneAddPlanning(pCtxEqt->pFileOrder, pPlanning);

	usCmpData = 0; // => N° de boucle
	sprintf(pPlanning->achIDPlanning, "%d", psSrvRead->sObject[usCmpData].sValue.us ); // ou psSrvRead->sObject[0].aucAddress ou pCtxEqt->usNumProgForFile-1
	// on passe à l'objet suivant
	usCmpData ++; // => variable
	
	//strcpy(pPlanning->achName,psSrvRead->sObject[usCmpData].sValue.sBuffer.pvData );	DDM5899
	sprintf(pPlanning->achName,"%s(PH%s)",(char*)psSrvRead->sObject[usCmpData].sValue.sBuffer.pvData,pPlanning->achIDPlanning);

	// on passe à l'objet suivant
	usCmpData++; // les Plages Horaires du planning issues de PE
	//Lundi
	WITPlanningAddDay(pPlanning, psSrvRead, DEVIO_TIME_ZONE_ID_DAY_MONDAY, &usCmpData);
	//Mardi
	WITPlanningAddDay(pPlanning, psSrvRead, DEVIO_TIME_ZONE_ID_DAY_TUESDAY, &usCmpData);
	//Mercredi
	WITPlanningAddDay(pPlanning, psSrvRead, DEVIO_TIME_ZONE_ID_DAY_WEDNESDAY, &usCmpData);
	//Jeudi
	WITPlanningAddDay(pPlanning, psSrvRead, DEVIO_TIME_ZONE_ID_DAY_THURSDAY, &usCmpData);
	//Vendredi
	WITPlanningAddDay(pPlanning, psSrvRead, DEVIO_TIME_ZONE_ID_DAY_FRIDAY, &usCmpData);
	//Samedi
	WITPlanningAddDay(pPlanning, psSrvRead, DEVIO_TIME_ZONE_ID_DAY_SATURDAY, &usCmpData);
	//Dimanche
	WITPlanningAddDay(pPlanning, psSrvRead, DEVIO_TIME_ZONE_ID_DAY_SUNDAY, &usCmpData);

	// on sauve l'indice
	usCmpDataException = usCmpData;
	
	// Exceptions de 1 à 20 * 2
	for(usCmp = 1 ; usCmp <= MAX_EXCEPTION_CLIP ; usCmp++)
	{
		// Période d'exception issue de PE pour la Liste N°1
		pExceptionPeriod = DevIOTimeZoneAllocExceptionPeriod();
		DevIOTimeZoneAddExceptionPeriod(pPlanning, pExceptionPeriod);

		sprintf(pExceptionPeriod->achIDExceptionPeriod, "List1_Except%d", pCtxEqt->psException1Request->sExceptionRecord[usCmp-1].usNumException); //de 1 à 20
		sprintf(pExceptionPeriod->achName, "List1_Except%d", pCtxEqt->psException1Request->sExceptionRecord[usCmp-1].usNumException); //de 1 à 20
		
		pExceptionPeriod->usStartMonth = pCtxEqt->psException1Request->sExceptionRecord[usCmp-1].usStartDateMois;
		pExceptionPeriod->usStartDay = pCtxEqt->psException1Request->sExceptionRecord[usCmp-1].usStartDateJour;
		pExceptionPeriod->usStopMonth = pCtxEqt->psException1Request->sExceptionRecord[usCmp-1].usStopDateMois;
		pExceptionPeriod->usStopDay = pCtxEqt->psException1Request->sExceptionRecord[usCmp-1].usStopDateJour;

		// Journée type de l'exception (identique tous les jours)
		WITPlanningAddDayException(pExceptionPeriod, psSrvRead, DEVIO_TIME_ZONE_ID_DAY_EVERYDAY, &usCmpData);

		// idem pour la seconde plage (exception N°2)
		// Période d'exception issue de PE pour la Liste N°2
		pExceptionPeriod = DevIOTimeZoneAllocExceptionPeriod();
		DevIOTimeZoneAddExceptionPeriod(pPlanning, pExceptionPeriod);
		
		sprintf(pExceptionPeriod->achIDExceptionPeriod, "List2_Except%d", pCtxEqt->psException2Request->sExceptionRecord[usCmp-1].usNumException); //de 1 à 20
		sprintf(pExceptionPeriod->achName, "List2_Except%d", pCtxEqt->psException2Request->sExceptionRecord[usCmp-1].usNumException); //de 1 à 20
		
		pExceptionPeriod->usStartMonth = pCtxEqt->psException2Request->sExceptionRecord[usCmp-1].usStartDateMois;
		pExceptionPeriod->usStartDay = pCtxEqt->psException2Request->sExceptionRecord[usCmp-1].usStartDateJour;
		pExceptionPeriod->usStopMonth = pCtxEqt->psException2Request->sExceptionRecord[usCmp-1].usStopDateMois;
		pExceptionPeriod->usStopDay = pCtxEqt->psException2Request->sExceptionRecord[usCmp-1].usStopDateJour;

		// Journée type de l'exception (identique tous les jours)
		WITPlanningAddDayException(pExceptionPeriod, psSrvRead, DEVIO_TIME_ZONE_ID_DAY_EVERYDAY, &usCmpData);
		// on repart à l'indice des exceptions
		usCmpData = usCmpDataException;

	}
	return(usErreur);

}
USHORT WITAnalyseQuartHeure(PSZ pszChaine, PWIT_TIME_PERIOD_RECORD psWitTimePeriod)

{
USHORT	usErreur = DEVIO_OK ;
USHORT	usCmp, usNbQuartHeure, usNbHeure;
USHORT	usCmpData=0;


	//initialisation
	usNbQuartHeure = 1;
	usNbHeure =0;
	psWitTimePeriod->usNumberOfElements=0;
	psWitTimePeriod->sWitTimePeriod[usCmpData].usStartHour = 0;
	psWitTimePeriod->sWitTimePeriod[usCmpData].usStartMinute = 0;
	psWitTimePeriod->sWitTimePeriod[usCmpData].usIndexP = pszChaine[0];

	for(usCmp = 1; usCmp<=MAX_QUART_HEURE; usCmp++)
	{

		if(pszChaine[usCmp]==pszChaine[usCmp-1])
		{
			// un quart d'heure de plus
			usNbQuartHeure++;
			if (usNbQuartHeure == 4)
			{
				// une heure de plus
				usNbHeure++;
				usNbQuartHeure =0;
			}
		}
		else
		{
			// on change de période
			psWitTimePeriod->sWitTimePeriod[usCmpData].usStopHour = usNbHeure;
			psWitTimePeriod->sWitTimePeriod[usCmpData].usStopMinute = usNbQuartHeure * 15;
			// une periode de plus
			usCmpData++;
			psWitTimePeriod->usNumberOfElements++;
			// on initialise pour la prochaine periode
			psWitTimePeriod->sWitTimePeriod[usCmpData].usStartHour = usNbHeure;
			psWitTimePeriod->sWitTimePeriod[usCmpData].usStartMinute = usNbQuartHeure * 15;

			psWitTimePeriod->sWitTimePeriod[usCmpData].usIndexP = atoi(&pszChaine[usCmp]);

		}

	}


	return(usErreur);

}

USHORT WITAffecteQuartHeure (PDEVIO_SRV_READWRITE psSrvReadWrite,
						 PSZ pszChaine,
						 USHORT usNumJour)
{

USHORT usErreur = DEVIO_OK;
USHORT	usInd, usNbChpsQuartHeure, usLng;	
USHORT usIndReq = 0;   
BOOL	bFindQuartHeure;
PWIT_FIELD_RECEIVE psChampsQuartHeure;	
CHAR	achAdresse[DEVIO_LEN_ADDRESS+1];

	// Calcul du nombre de champs
	usNbChpsQuartHeure = WITCalculNbChps((PCHAR)pszChaine,CAR_EGAL);

	// on recupere le libellé
	// allocation du nb de champs
	psChampsQuartHeure = (PWIT_FIELD_RECEIVE)DevIOMemAlloc((usNbChpsQuartHeure) * sizeof(WIT_FIELD_RECEIVE));

	if(psChampsQuartHeure )
	{
		bFindQuartHeure = RecupereChamps((PCHAR)pszChaine,
							CAR_EGAL, usNbChpsQuartHeure, psChampsQuartHeure);

		if(bFindQuartHeure )
		{
			// on a au moins un caractère egal
			// les Quart Heure existent
			
			////////
			// Index.Pxxx
			////////
			// il faut rechercher dans les donnees du bloc, la donnee ayant 
			// pour adresse LABEL_Pxxx
			memset(achAdresse,0,DEVIO_LEN_ADDRESS);
			switch(usNumJour)
			{
				case DEVIO_TIME_ZONE_ID_DAY_SUNDAY:
					sprintf(achAdresse,"%s", WIT_ADR_eRESS_SUNDAY);
					break;

				case DEVIO_TIME_ZONE_ID_DAY_MONDAY:
					sprintf(achAdresse,"%s", WIT_ADR_eRESS_MONDAY);
					break;

				case DEVIO_TIME_ZONE_ID_DAY_TUESDAY:
					sprintf(achAdresse,"%s", WIT_ADR_eRESS_TUESDAY);
					break;

				case DEVIO_TIME_ZONE_ID_DAY_WEDNESDAY:
					sprintf(achAdresse,"%s", WIT_ADR_eRESS_WEDNESDAY);
					break;

				case DEVIO_TIME_ZONE_ID_DAY_THURSDAY:
					sprintf(achAdresse,"%s", WIT_ADR_eRESS_THURSDAY);
					break;

				case DEVIO_TIME_ZONE_ID_DAY_FRIDAY:
					sprintf(achAdresse,"%s", WIT_ADR_eRESS_FRIDAY);
					break;

				case DEVIO_TIME_ZONE_ID_DAY_SATURDAY:
					sprintf(achAdresse,"%s", WIT_ADR_eRESS_SATURDAY);
					break;

				case DEVIO_TIME_ZONE_ID_DAY_EVERYDAY:
					sprintf(achAdresse,"%s", WIT_ADR_eRESS_DAY);
					break;
			}

			if(WITRechercheAdrDonnees(psSrvReadWrite,achAdresse,&usInd))
			{
		
				usLng = (USHORT)strlen(psChampsQuartHeure[1].acField )+1;
				// securite
				if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
					(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
				{
					// sauvegarder la valeur
					strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, psChampsQuartHeure[1].acField);
					psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)strlen(psChampsQuartHeure[1].acField)+1;
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
				else
				{
					// erreur
					psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL;
				}
			}
			
		}
		if(psChampsQuartHeure )
		{
			DevIOMemFree((PCHAR)psChampsQuartHeure);
		}
	}

return(usErreur);

}

USHORT WITAffecteLabel (PDEVIO_SRV_READWRITE psSrvReadWrite,
						 PSZ pszChaine,
						 USHORT usNumIndex)
{

USHORT usErreur = DEVIO_OK;
USHORT	usInd, usNbChpsLabel, usLng;	
BOOL	bFindLabel;
PWIT_FIELD_RECEIVE psChampsLabel;	
CHAR	achAdresse[DEVIO_LEN_ADDRESS+1];
			
	// Calcul du nombre de champs
	usNbChpsLabel = WITCalculNbChps((PCHAR)pszChaine,CAR_EGAL);

	// on recupere le libellé
	// allocation du nb de champs
	psChampsLabel = (PWIT_FIELD_RECEIVE)DevIOMemAlloc((usNbChpsLabel) * sizeof(WIT_FIELD_RECEIVE));

	if(psChampsLabel )
	{
		bFindLabel = RecupereChamps((PCHAR)pszChaine,
							CAR_EGAL, usNbChpsLabel, psChampsLabel);

		if(bFindLabel )
		{
			// on a au moins un caractère egal
			// le label existe
			
			////////
			// Index.Pxxx
			////////
			// il faut rechercher dans les donnees du bloc, la donnee ayant 
			// pour adresse LABEL_Pxxx
			memset(achAdresse,0,DEVIO_LEN_ADDRESS);
			sprintf(achAdresse,"%s%d", WIT_ADR_eRESS_P, usNumIndex);
			
			if(WITRechercheAdrDonnees(psSrvReadWrite,achAdresse,&usInd))
			{
		
				usLng = (USHORT)strlen(psChampsLabel[1].acField )+1;
				// securite
				if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
					(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
				{
					// sauvegarder la valeur
					strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, psChampsLabel[1].acField);
					psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)strlen(psChampsLabel[1].acField)+1;
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
				else
				{
					// erreur
					psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL;
				}
			}
			
			if (usNbChpsLabel==3)
			{
				// valeur de la sortie associée à Index.Pxxx
				////////
				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse VALUE_Pxxx
				memset(achAdresse,0,DEVIO_LEN_ADDRESS);
				sprintf(achAdresse,"%s%d", WIT_ADR_eRESS_VAL, usNumIndex);
				if(WITRechercheAdrDonnees(psSrvReadWrite,achAdresse,&usInd))
				{

					usLng = (USHORT)strlen(psChampsLabel[2].acField )+1;
					// securite
					if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
						(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
					{
						// sauvegarder la valeur
						strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, psChampsLabel[2].acField);
						psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)strlen(psChampsLabel[2].acField)+1;
						psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
					}
					else
					{
						// erreur
						psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL;
					}
				}
			}
		}
		if(psChampsLabel )
		{
			DevIOMemFree((PCHAR)psChampsLabel);
		}
	}


return(usErreur);

}
USHORT WITBuildDataAdresseRessDay (PSZ pszAddress,	 enum e_DevIOTimeZoneIdDay usNumJour)
{

USHORT usErreur = DEVIO_OK;
CHAR achAdresse[DEVIO_LEN_ADDRESS+1];

	memset(achAdresse,0,DEVIO_LEN_ADDRESS);
	switch(usNumJour)
	{
		case DEVIO_TIME_ZONE_ID_DAY_SUNDAY:
			sprintf(achAdresse,"%s", WIT_ADR_eRESS_SUNDAY);
			break;

		case DEVIO_TIME_ZONE_ID_DAY_MONDAY:
			sprintf(achAdresse,"%s", WIT_ADR_eRESS_MONDAY);
			break;

		case DEVIO_TIME_ZONE_ID_DAY_TUESDAY:
			sprintf(achAdresse,"%s", WIT_ADR_eRESS_TUESDAY);
			break;

		case DEVIO_TIME_ZONE_ID_DAY_WEDNESDAY:
			sprintf(achAdresse,"%s", WIT_ADR_eRESS_WEDNESDAY);
			break;

		case DEVIO_TIME_ZONE_ID_DAY_THURSDAY:
			sprintf(achAdresse,"%s", WIT_ADR_eRESS_THURSDAY);
			break;

		case DEVIO_TIME_ZONE_ID_DAY_FRIDAY:
			sprintf(achAdresse,"%s", WIT_ADR_eRESS_FRIDAY);
			break;

		case DEVIO_TIME_ZONE_ID_DAY_SATURDAY:
			sprintf(achAdresse,"%s", WIT_ADR_eRESS_SATURDAY);
			break;

		case DEVIO_TIME_ZONE_ID_DAY_EVERYDAY:
			sprintf(achAdresse,"%s", WIT_ADR_eRESS_DAY);
			break;
	}

	strcpy(pszAddress, achAdresse);
return(usErreur);

}

/*USHORT WITPlanningAddDayForEasy(PDEVIO_TIME_ZONE_PLANNING pPlanningEnCours, PDEVIO_SRV_READ psSrvReadPB, enum e_DevIOTimeZoneIdDay usDayType)
{

USHORT			usErreur = DEVIO_OK ;
PDEVIO_TIME_ZONE_DAY pDay;
PDEVIO_TIME_ZONE_TIME_PERIOD pTimePeriod;
CHAR achAdresse[DEVIO_LEN_ADDRESS+1];
PWIT_TIME_PERIOD_RECORD psEasyTimePeriod;
ULONG	ulLenRecord;
USHORT	usNbTimePeriod, usInd;

	pDay = DevIOTimeZoneAllocDay();
	DevIOTimeZoneAddPlanningDay(pPlanningEnCours, pDay);
	pDay->eIDDay = usDayType; // DEVIO_TIME_ZONE_ID_DAY_MONDAY ;

	memset(achAdresse,0,DEVIO_LEN_ADDRESS);
	WITBuildDataAdresseRessDay(achAdresse, usDayType);
	if(WITRechercheAdrDonnees(psSrvReadPB,achAdresse,&usInd))
	{

		// on alloue pour le stockage des time period
		ulLenRecord = sizeof(PWIT_TIME_PERIOD_RECORD) +  (MAX_QUART_HEURE * sizeof(WIT_TIME_PERIOD)) ;
		psEasyTimePeriod = (PWIT_TIME_PERIOD_RECORD) DevIOMemAlloc(ulLenRecord) ;

		WITAnalyseQuartHeure(psSrvReadPB->sObject[usInd].sValue.sBuffer.pvData, psEasyTimePeriod);

	
		for (usNbTimePeriod=0; usNbTimePeriod<psEasyTimePeriod->usNumberOfElements;usNbTimePeriod++)
		{

	//		on prend toutes les périodes yc la 0 celle inactive
	//		if(psEasyTimePeriod->sWitTimePeriod[usNbTimePeriod].usIndexP!=0)
	//		{
				// plage horaire active
				pTimePeriod = DevIOTimeZoneAllocTimePeriod();

				// ED le 21/1/2008 : créer un ID pour la période
				sprintf(pTimePeriod->achIDTimePeriod,"%u",usNbTimePeriod+1);
				sprintf(pTimePeriod->achName,"%u",usNbTimePeriod+1);

				DevIOTimeZoneAddDayTimePeriod(pDay, pTimePeriod);
				
				// les heures
				pTimePeriod->usStartHour = psEasyTimePeriod->sWitTimePeriod[usNbTimePeriod].usStartHour;
				pTimePeriod->usStartMinute = psEasyTimePeriod->sWitTimePeriod[usNbTimePeriod].usStartMinute;
				pTimePeriod->usStopHour = psEasyTimePeriod->sWitTimePeriod[usNbTimePeriod].usStopHour;
				pTimePeriod->usStopMinute = psEasyTimePeriod->sWitTimePeriod[usNbTimePeriod].usStopMinute;

				//id
				sprintf(pTimePeriod->achIDTimePeriod,"P%d",psEasyTimePeriod->sWitTimePeriod[usNbTimePeriod].usIndexP );	
				//libelle
				memset(achAdresse,0,DEVIO_LEN_ADDRESS);
				sprintf(achAdresse,"%s%d", WIT_ADR_eRESS_P, psEasyTimePeriod->sWitTimePeriod[usNbTimePeriod].usIndexP);

				if(WITRechercheAdrDonnees(psSrvReadPB,achAdresse,&usInd))
				{
					strcpy(pTimePeriod->achName,psSrvReadPB->sObject[usInd].sValue.sBuffer.pvData );	

				}
				// valeur in periode
				memset(achAdresse,0,DEVIO_LEN_ADDRESS);
				sprintf(achAdresse,"%s%d", WIT_ADR_eRESS_VAL, psEasyTimePeriod->sWitTimePeriod[usNbTimePeriod].usIndexP);

				if(WITRechercheAdrDonnees(psSrvReadPB,achAdresse,&usInd))
				{
					strcpy(pTimePeriod->achInPeriodValue,psSrvReadPB->sObject[usInd].sValue.sBuffer.pvData );	

				}
			//}

		}
		// on désalloue
		DevIOMemFree((PCHAR)psEasyTimePeriod);

	
	}
				
	return(usErreur);

}*/
USHORT WITPHFoundHeure(USHORT us96quartsdheure)
{
	USHORT	 usRet = 0;
	usRet = us96quartsdheure/4;
	return(usRet);	
}
USHORT WITPHFoundMinute(USHORT us96quartsdheure)
{
	USHORT	 usRet = 0;
	usRet = us96quartsdheure%4;
	usRet = usRet*15;
	return(usRet);	
}

VOID WITPlanningAddDayForEasy(PDEVIO_TIME_ZONE_PLANNING pPlanning,PDEVIO_SRV_READ	psSrvRead,USHORT usIdDay,USHORT usInd)
{
	PDEVIO_TIME_ZONE_DAY pDay;
	PDEVIO_TIME_ZONE_TIME_PERIOD pTimePeriod;
	USHORT usIdPeriod = 0;
	// planning hebdomadaire EVERY DAY
	pDay = DevIOTimeZoneAllocDay();
	memset(pDay,0,sizeof(DEVIO_TIME_ZONE_DAY));
	pDay->eIDDay = usIdDay;
	if(psSrvRead->sObject[usInd].usState == DEVIO_OK)
	{
		USHORT usCmpCar;
		PSZ pszData;
		
		CHAR LastChar;

		pTimePeriod = 0;

		pszData = psSrvRead->sObject[usInd].sValue.sBuffer.pvData; 
		LastChar = '0';
		for(usCmpCar = 0 ;usCmpCar < psSrvRead->sObject[usInd].sValue.sBuffer.usLength;usCmpCar++)
		{
			if(pszData[usCmpCar] == '0')
			{
				//offperiod
				if(pTimePeriod)
				{
					pTimePeriod->usStopHour = WITPHFoundHeure((usCmpCar));
					pTimePeriod->usStopMinute = WITPHFoundMinute((usCmpCar));
					//si on avait une periode
					DevIOTimeZoneAddDayTimePeriod(pDay,pTimePeriod);
					pTimePeriod = 0;
				}
			}
			else 
			{
				if((LastChar != pszData[usCmpCar]) 	)
				{	
					USHORT usIndicePadd;
					CHAR aucAddress[50];
					INT iVal = 1;
					
					
					//periodchange!
					if(pTimePeriod)
					{
						pTimePeriod->usStopHour = WITPHFoundHeure((usCmpCar));
						pTimePeriod->usStopMinute = WITPHFoundMinute((usCmpCar));
						//si on avait une periode
						DevIOTimeZoneAddDayTimePeriod(pDay,pTimePeriod);
						pTimePeriod = 0;
					}
					pTimePeriod = DevIOTimeZoneAllocTimePeriod();
					memset(pTimePeriod,0,sizeof(DEVIO_TIME_ZONE_TIME_PERIOD));
					usIdPeriod++;
					sprintf(pTimePeriod->achIDTimePeriod,"%d",usIdPeriod);
					sprintf(pTimePeriod->achName,"%d",usIdPeriod);
					pTimePeriod->usStartHour = WITPHFoundHeure((usCmpCar));
					pTimePeriod->usStartMinute = WITPHFoundMinute((usCmpCar));
					switch(pszData[usCmpCar])
					{
						case '1':
							iVal = 1;
						break;
						case '2':
							iVal = 2;
						break;
						case '3':
							iVal = 3;
						break;
						case '4':
							iVal = 4;
						break;
						case '5':
							iVal = 5;
						break;
						case '6':
							iVal = 6;
						break;
						case '7':
							iVal = 7;
						break;
						case '8':
							iVal = 8;
						break;
						case '9':
							iVal = 9;
						break;
						case 'A':
							iVal = 10;
						break;
						case 'B':
							iVal = 11;
						break;
						case 'C':
							iVal = 12;
						break;
						case 'D':
							iVal = 13;
						break;
						case 'E':
							iVal = 14;
						break;								
					}
					sprintf(aucAddress,"%s%d",WIT_ADR_eRESS_P,iVal);
					if(WITRechercheAdrDonnees(psSrvRead,aucAddress,&usIndicePadd))
					{
						sprintf(pTimePeriod->achInPeriodValue,"%s",								
								psSrvRead->sObject[usIndicePadd].aucAddress);
							
						if(psSrvRead->sObject[usIndicePadd].usState == DEVIO_OK)
						{
							strcat(pTimePeriod->achInPeriodValue,":");
							memcpy(	(&pTimePeriod->achInPeriodValue[strlen(pTimePeriod->achInPeriodValue)]),
									psSrvRead->sObject[usIndicePadd].sValue.sBuffer.pvData,
									psSrvRead->sObject[usIndicePadd].sValue.sBuffer.usLength);
						}
					}
				}
			}
			LastChar = pszData[usCmpCar];
		}
		if(pTimePeriod)
		{
			//si on avait une periode en cours !
			pTimePeriod->usStopHour = 24;
			pTimePeriod->usStopMinute = 0;
			//si on avait une periode
			DevIOTimeZoneAddDayTimePeriod(pDay,pTimePeriod);
			pTimePeriod = 0;

		}
		
	}
	if(usIdPeriod == 0)
	{
		pTimePeriod = DevIOTimeZoneAllocTimePeriod();
		memset(pTimePeriod,0,sizeof(DEVIO_TIME_ZONE_TIME_PERIOD));
		usIdPeriod++;
		sprintf(pTimePeriod->achIDTimePeriod,"%d",usIdPeriod);
		sprintf(pTimePeriod->achName,"%d",usIdPeriod);
		pTimePeriod->usStartHour = 0;
		pTimePeriod->usStartMinute = 0;
		pTimePeriod->usStopHour = 0;
		pTimePeriod->usStopMinute = 0;
		//create periode par default
		DevIOTimeZoneAddDayTimePeriod(pDay,pTimePeriod);
		pTimePeriod = 0;
	}
	DevIOTimeZoneAddPlanningDay(pPlanning, pDay);
}

USHORT WITSendServerPlanningForEasy(PDEVIO_EQUIP_WIT pCtxEqt, PDEVIO_SRV_READ	psSrvRead)
{
USHORT			usErreur = DEVIO_OK ;

//USHORT	usCmpJour, usCmpData;
USHORT usInd;
PDEVIO_TIME_ZONE_PLANNING pPlanning;


	pPlanning = DevIOTimeZoneAllocPlanning();
	memset(pPlanning,0,sizeof(DEVIO_TIME_ZONE_PLANNING));

	//N° de ressource
	//la première donnée à comme adresse le numéro de ressource planning lu
	// et comme valeur l'index dans le fichier
	strcpy(pPlanning->achName, psSrvRead->sObject[0].aucAddress);
	//indice incrementer à la construction du pSrvRead
	sprintf(pPlanning->achIDPlanning, "%d", psSrvRead->sObject[0].sValue.us );

	
	if(WITRechercheAdrDonnees(psSrvRead,"LABEL_P0",&usInd))
	{
		if(psSrvRead->sObject[usInd].usState == DEVIO_OK)
		{
			// le label P0 représente la valeur dans les plages horaires non affectées
			memcpy(pPlanning->achOffPeriodValue,
				psSrvRead->sObject[usInd].sValue.sBuffer.pvData,
				psSrvRead->sObject[usInd].sValue.sBuffer.usLength);
		}
	}
	
	if(WITRechercheAdrDonnees(psSrvRead,WIT_ADR_eRESS_DAY,&usInd))
	{
		WITPlanningAddDayForEasy(pPlanning,psSrvRead,DEVIO_TIME_ZONE_ID_DAY_EVERYDAY,usInd);
	}
	else
	{
		if(WITRechercheAdrDonnees(psSrvRead,WIT_ADR_eRESS_MONDAY,&usInd))
		{
			WITPlanningAddDayForEasy(pPlanning,psSrvRead,DEVIO_TIME_ZONE_ID_DAY_MONDAY,usInd);
		}
		if(WITRechercheAdrDonnees(psSrvRead,WIT_ADR_eRESS_TUESDAY,&usInd))
		{
			WITPlanningAddDayForEasy(pPlanning,psSrvRead,DEVIO_TIME_ZONE_ID_DAY_TUESDAY,usInd);
		}
		if(WITRechercheAdrDonnees(psSrvRead,WIT_ADR_eRESS_WEDNESDAY,&usInd))
		{
			WITPlanningAddDayForEasy(pPlanning,psSrvRead,DEVIO_TIME_ZONE_ID_DAY_WEDNESDAY,usInd);
		}
		if(WITRechercheAdrDonnees(psSrvRead,WIT_ADR_eRESS_THURSDAY,&usInd))
		{
			WITPlanningAddDayForEasy(pPlanning,psSrvRead,DEVIO_TIME_ZONE_ID_DAY_THURSDAY,usInd);
		}
		if(WITRechercheAdrDonnees(psSrvRead,WIT_ADR_eRESS_FRIDAY,&usInd))
		{
			WITPlanningAddDayForEasy(pPlanning,psSrvRead,DEVIO_TIME_ZONE_ID_DAY_FRIDAY,usInd);
		}
		if(WITRechercheAdrDonnees(psSrvRead,WIT_ADR_eRESS_SATURDAY,&usInd))
		{
			WITPlanningAddDayForEasy(pPlanning,psSrvRead,DEVIO_TIME_ZONE_ID_DAY_SATURDAY,usInd);
		}
		if(WITRechercheAdrDonnees(psSrvRead,WIT_ADR_eRESS_SUNDAY,&usInd))
		{
			WITPlanningAddDayForEasy(pPlanning,psSrvRead,DEVIO_TIME_ZONE_ID_DAY_SUNDAY,usInd);
		}


	}




	



	DevIOTimeZoneAddPlanning(pCtxEqt->pFileOrder, pPlanning);

/*	DevIOTimeZoneAddPlanning(pCtxEqt->pFileOrder, pPlanning);

	usCmpData = 0; // => N° de ressource
	strcpy(pPlanning->achName, psSrvRead->sObject[usCmpData].aucAddress);
	sprintf(pPlanning->achIDPlanning, "%d", psSrvRead->sObject[usCmpData].sValue.us );

	// les Plages Horaires du planning issues de eRESS
	for(usCmpJour = 0 ; usCmpJour <= 6 ; usCmpJour++)
	{
		WITPlanningAddDayForEasy(pPlanning, psSrvRead, usCmpJour);
	}
*/

	return(usErreur);

}

// renseignement de la structure des label, valeur
USHORT WitAffecteIndexLabel(PDEVIO_TIME_ZONE_PLANNING pPlanning, PWIT_INDEX_PERIOD_RECORD	pIndexPeriodRecord)
{
USHORT			usErreur = DEVIO_OK ;
USHORT			usCmp;
//UCHAR			aucTmp[4];
INT				iIndice;
PDEVIO_TIME_ZONE_DAY pDay;
PDEVIO_TIME_ZONE_TIME_PERIOD pTimePeriod; 
//PBYTE				pbyBuffer;			
//UCHAR	aucTmp[MAX_PATH];
PBYTE	aucTmp;
	
	pDay = pPlanning->pFirstDay;

	
	// initialisation
	for (usCmp = 0; usCmp<=14; usCmp++)
	{
		// on met ? dans libelle
		sprintf(pIndexPeriodRecord->sWitIndexPeriod[usCmp].aucLabel,"%s",CH_INTTEROG);
		// AFAIRE dans Valeur ???
	}
	
	
	while(pDay)
	{
		pTimePeriod = pDay->pFirstTimePeriod;
	
		while(pTimePeriod)
		{
			// on recupère l'indice
			//strcpy(aucTmp,pTimePeriod->achIDTimePeriod);
			//on enlève le P
			aucTmp = strstr(pTimePeriod->achIDTimePeriod,"P");
			aucTmp++ ;
			iIndice = atoi(aucTmp);

			//le n° de l'index
			pIndexPeriodRecord->sWitIndexPeriod[iIndice].usIndexP = iIndice;
			//ID Pxx
			strcpy(pIndexPeriodRecord->sWitIndexPeriod[iIndice].aucIndexP,pTimePeriod->achIDTimePeriod);
			//libelle
			strcpy(pIndexPeriodRecord->sWitIndexPeriod[iIndice].aucLabel,pTimePeriod->achName);
			// valeur in periode
			if(strlen(pTimePeriod->achInPeriodValue)>0)
			{
				strcpy(pIndexPeriodRecord->sWitIndexPeriod[iIndice].aucValue,pTimePeriod->achInPeriodValue);
			}
			pTimePeriod = pTimePeriod->pNextTimePeriod;
		}

		pDay = pDay->pNextDay;
	}

	return(usErreur);

}
