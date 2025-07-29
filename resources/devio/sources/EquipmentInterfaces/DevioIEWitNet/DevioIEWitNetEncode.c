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
extern BYTE WITCalculChecksum(USHORT LongueurChaine,PBYTE pChaine);
extern CHAR pszRepDataBase[MAX_PATH];

extern BOOL SearchMinMaxAddress(PDEVIO_SRV_WRITE pWriteData, PUSHORT pusInd, 
					  PULONG pulMax,
					  PULONG pulMin);

extern BOOL WITRechercheAdrDonnees(PDEVIO_SRV_READ psRequest, 
							PCHAR pchAdresse, 
							PUSHORT pusInd);

extern BOOL WITRechercheAdrDonneesHisto(PDEVIO_SRV_HISTORICAL psRequest, 
							PCHAR pchAdresse, 
							PUSHORT pusInd);

extern USHORT WITGetTypeRequest(PVOID pRequest,USHORT usRid, PUSHORT pusTypeEchange, PSZ pszCodeTrame);

// pour l'avenir extern BOOL ExtraireCodeAcces(PCHAR pchUser, PCHAR pchParam, PCHAR pchCode);
extern BOOL ExtraireCodeAcces(PCHAR pchParam, PCHAR pchCode);
extern BOOL ExtraireUserCodeAccesEasy(PCHAR pchParam,PCHAR pchUser, PCHAR pchCode);

extern VOID RemplaceEspaceParSeparateur(PBYTE pbyValeur, USHORT usLng);

extern BOOL RecupereChamps(PCHAR pchChaine, CHAR cSeparateur,
					USHORT usNbChps, PWIT_FIELD_RECEIVE psChamps);

extern USHORT WITCalculNbChps(PSZ pszChaine, BYTE bySeparateur);

extern USHORT WITRenseigneValeur(PCHAR pchValeur, PDEVIO_SRV_OBJECT psObject);

extern USHORT WITRenseigneValeurDef(PCHAR pchValeur, PDEVIO_SRV_OBJECT psObject);

extern USHORT WITRenseigneHistoRAZ(PDEVIO_SRV_HISTORICAL pReqHisto,BOOL bRazDate);

extern USHORT DevIOTraiteDiscoveryT(USHORT usRid, ULONG ulLength, USHORT usPriority,PVOID pRequest);
extern VOID ADDStartAndStopGuillemet(PBYTE pbyValeur, PUSHORT pusLng);

extern USHORT WITHistoDeleteContext(PDEVIO_SRV_HISTORICAL pReqHisto,USHORT usTypeInfo);

extern USHORT WITHistoReadContext(PDEVIO_SRV_HISTORICAL pReqHisto,USHORT usTypeInfo, PSZ pszIndexDate, PULONG ulLastTimeT);

extern USHORT WITReturnHistoJAcquittement(PDEVIO_SRV_HISTORICAL pReqHisto);

extern VOID WITHistoReadDateInRequest(PDEVIO_SRV_HISTORICAL pReqHisto,PSZ pszDate);

//----------------------------------------------------------------------------
//    FONCTION :
//       DevioWITEncodeDemIDENTforIncoming()
//
//    DESCRIPTION :
//		Encode la trame de demande d'identifiant (requete IDENT)
//		lors de la demande de connexion
//		pour les appels entrants
// 
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
VOID DevioWITEncodeESCW06(PSZ pszPDUSend,PUSHORT usLenPDUSend)
{

	memset(pszPDUSend,0,LEN_BUFFER_LPDU);
	pszPDUSend[0] = 27;
	pszPDUSend[1] = 87;
	pszPDUSend[2] = 48;
	pszPDUSend[3] = 54;
	*usLenPDUSend = 4;			
}

VOID DevioWITEncodeDemIDENTforIncoming(PSZ pszPDUSend,PUSHORT usLenPDUSend)
{
USHORT	usErreur = DEVIO_OK ;
UCHAR	aucReqTrame[LEN_BUFFER_LPDU+1];
USHORT	usLenLPDU; // taille du PDU associé au DATA
UCHAR	abyLPDU[LEN_BUFFER_LPDU+1]; // PDU à emettre 

	// construction de la req de trame a emettre
	memset(aucReqTrame,0,LEN_BUFFER_LPDU);
	memset(abyLPDU,0,LEN_BUFFER_LPDU);

	// IDENT?
	strcpy(aucReqTrame,WIT_ADR_IDENT);
	aucReqTrame[strlen(aucReqTrame)] = CAR_READ;
	aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;
	
	strcpy(abyLPDU,aucReqTrame);
	usLenLPDU =0;

	// on n'ajoute pas l'adresse eq dans le début de la trame
	// IDENT?|SEPARATOR|CRC|SEPARATOR|END


	// construction de la trame complete a emettre
	usLenLPDU = (USHORT)strlen(aucReqTrame);
	if(sDevioIEWit.bChecksum )
	{
		// calcul du checksum
		abyLPDU[usLenLPDU] = 
			WITCalculChecksum(usLenLPDU, abyLPDU);
	}
	else
	{
		// pas de checksum on le remplace par un espace
		abyLPDU[strlen(abyLPDU)] = CAR_SPACE;
	}
	usLenLPDU++;
	abyLPDU[strlen(abyLPDU)] = sDevioIEWit.byEndCar;
	usLenLPDU++;

	// securite 
	if(pszPDUSend )
	{
		memcpy(pszPDUSend,abyLPDU,usLenLPDU);
	}
	else
	{
		// erreur grave
		usErreur = DEVIO_SYSTEM_ERROR;
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Allocation Memory Error : PDUSend doesn't exist");

	}

	*usLenPDUSend = usLenLPDU;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Start Request IDENT for incoming connection ") ;			
}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITEncodePDURACCES()
//
//    DESCRIPTION :
//		Encode la requete ACCES de lecture
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
USHORT WITEncodePDURACCES(PDEVIO_SRV_READWRITE psSrvReadWrite, PSZ pszCodeRequest, PUCHAR pucPDUReqTrame)
{
USHORT	usErreur = DEVIO_OK ;
UCHAR	aucReqTrame[LEN_BUFFER_LPDU+1];
USHORT	usInd;
	
	// construction de la req de trame a emettre
	memset(aucReqTrame,0,LEN_BUFFER_LPDU);

	// ACCES|SEPARATOR|code d'accès
	strcpy(aucReqTrame,pszCodeRequest);
	aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;

	// recherche si donnee d'adresse CODE_ACCES
	if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_CODE_ACCES,&usInd))
	{
		// securite 
		if(psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData)
		{
			strcat(aucReqTrame, psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData);
			// il faut ajouter un caract 'Z' pour obtenir le niveau et les zones
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;
			aucReqTrame[strlen(aucReqTrame)] = 'Z';
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Request ACCES, Access code doesn't exist");
		}
	}

	// requete a emettre
	strcpy(pucPDUReqTrame,aucReqTrame);
		
	
return(usErreur);

}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITEncodePDURACTIF()
//
//    DESCRIPTION :
//		Encode la requete ACCES de lecture
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
USHORT WITEncodePDURACTIF(PDEVIO_SRV_READWRITE psSrvReadWrite, PSZ pszCodeRequest, PUCHAR pucPDUReqTrame)
{
USHORT	usErreur = DEVIO_OK ;
UCHAR	aucReqTrame[LEN_BUFFER_LPDU+1];
USHORT	usInd1, usInd2;
	
	// construction de la req de trame a emettre
	memset(aucReqTrame,0,LEN_BUFFER_LPDU);

	// Deux possiblilites :
	// soit le lien est dans la valeur de la donnee d'adresse ressource (solution 1)
	// ou directement dans l'adresse de la donnee (solution 2)
	// Exemple Adresse donnee : RESSOURCE -> Solution 1
	// Exemple Adresse donnee : 007 -> Solution 2
	// Avant toute chose on recupere l'indice de la donnee d'adresse ETAT
	if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_ETAT_ACTIF,&usInd1))
	{
		// ACTIF?|SEPARATOR|Syntaxe du lien
		strcpy(aucReqTrame,pszCodeRequest);
		aucReqTrame[strlen(aucReqTrame)] = CAR_READ;
		aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;

		// recherche si donnee d'adresse RESOURCE_ACTIF (pour Solution 1)
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_RESSOURCE_ACTIF,&usInd2))
		{
			// securite 
			if(psSrvReadWrite->sObject[usInd2].sValue.sBuffer.pvData)
			{
				strcat(aucReqTrame, psSrvReadWrite->sObject[usInd2].sValue.sBuffer.pvData);
				// on termine par un separateur
				aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;
			}
			else
			{
				usErreur = DEVIO_BAD_CONFIG;
			}
		}
		else
		{
			// existe il une adresse donnee resource (Solution 2)
			if(psSrvReadWrite->usNumberOfData == 2)
			{
				if(usInd1 == 0)
				{
					usInd2 = 1;
				}
				else
				{
					usInd2 = 0;
				}
				strcat(aucReqTrame, psSrvReadWrite->sObject[usInd2].aucAddress);
				// on termine par un separateur
				aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;
			}
			else
			{
				usErreur = DEVIO_BAD_CONFIG;
				DevIOScreenMsg(DEVIO_SCR_RED,"\n Request ACTIF?, RESSOURCE doesn't exist");
			}
		}
	}
	else
	{
		usErreur = DEVIO_BAD_CONFIG;
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request ACTIF?, ETAT doesn't exist");
	}

	
	// requete a emettre
	strcpy(pucPDUReqTrame,aucReqTrame);
		
	
return(usErreur);

}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITEncodePDURAPPLIC()
//
//    DESCRIPTION :
//		Encode la requete APPLIC de lecture
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
USHORT WITEncodePDURAPPLIC(PDEVIO_SRV_READWRITE psSrvReadWrite, PSZ pszCodeRequest, PUCHAR pucPDUReqTrame)
{
USHORT	usErreur = DEVIO_OK ;
UCHAR	aucReqTrame[LEN_BUFFER_LPDU+1];
USHORT	usInd, i, usConfigCorrecte=0;
	
	// construction de la req de trame a emettre
	memset(aucReqTrame,0,LEN_BUFFER_LPDU);

	// Deux possiblilites :
	// soit le lien est dans la valeur de la donnee d'adresse APPLIC_PORT (solution 1)
	// ou directement dans l'adresse de la donnee (solution 2)
	// Exemple Adresse donnee : APPLIC_PORT -> Solution 1
	// Exemple Adresse donnee : A -> Solution 2

	// APPLIC?|SEPARATOR|Lettre pour le port
	strcpy(aucReqTrame,pszCodeRequest);
	aucReqTrame[strlen(aucReqTrame)] = CAR_READ;
	aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;

	// recherche si donnee d'adresse APPIC_PORT (pour Solution 1)
	if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_APPLIC_PORT,&usInd))
	{
		aucReqTrame[strlen(aucReqTrame)] = psSrvReadWrite->sObject[usInd].sValue.c;
		usConfigCorrecte = 1;
		// on termine par un separateur
		aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;

	}
	else
	{
		// existe il une adresse donnee applic_port (Solution 2)
		for(i=0; i<=psSrvReadWrite->usNumberOfData-1;i++)
		{
			if (strlen(psSrvReadWrite->sObject[i].aucAddress)<=1)
			{
				strcat(aucReqTrame, psSrvReadWrite->sObject[i].aucAddress);
				usConfigCorrecte ++;
				// on termine par un separateur
				aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;
			}

		}
	}
	if(usConfigCorrecte != 1)
	{
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request APPLIC?, PORT doesn't exist");
	}

	
	// requete a emettre
	strcpy(pucPDUReqTrame,aucReqTrame);
		
	
return(usErreur);

}
	
//----------------------------------------------------------------------------
//    FONCTION :
//       WITEncodePDURD()
//
//    DESCRIPTION :
//		Encode la requete D de lecture
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
USHORT WITEncodePDURD(PDEVIO_SRV_READWRITE psSrvReadWrite, PSZ pszCodeRequest, PUCHAR pucPDUReqTrame)
{
USHORT	usErreur = DEVIO_OK ;
UCHAR	aucReqTrame[LEN_BUFFER_LPDU+1];
	
	// construction de la req de trame a emettre
	memset(aucReqTrame,0,LEN_BUFFER_LPDU);

	// D?
	strcpy(aucReqTrame,pszCodeRequest);
	aucReqTrame[strlen(aucReqTrame)] = CAR_READ;
	aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;

	// requete a emettre
	strcpy(pucPDUReqTrame,aucReqTrame);

return(usErreur);

}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITEncodePDURDATE()
//
//    DESCRIPTION :
//		Encode la requete DATE de lecture
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
USHORT WITEncodePDURDATE(PDEVIO_SRV_READWRITE psSrvReadWrite, PSZ pszCodeRequest, PUCHAR pucPDUReqTrame)
{
USHORT	usErreur = DEVIO_NOT_SUPPORTED ;
	

return(usErreur);

}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITEncodePDURE()
//
//    DESCRIPTION :
//		Encode la requete E de lecture
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
USHORT WITEncodePDURE(PDEVIO_SRV_READWRITE psSrvReadWrite, PSZ pszCodeRequest, PUCHAR pucPDUReqTrame)
{
USHORT	usErreur = DEVIO_OK ;
UCHAR	aucReqTrame[LEN_BUFFER_LPDU+1];
UCHAR	aucTmp[MAX_PATH];
USHORT	usInd1, usNbElt,  i;
USHORT  usLng,y;
ULONG	ulMin,ulMax;
	
	// construction de la req de trame a emettre
	memset(aucReqTrame,0,LEN_BUFFER_LPDU);


	// E?|SEPARATOR|numero de la premiere ressource|SEPARATOR|Nb de ressource a lire
	// Exemple E? 12 2
	strcpy(aucReqTrame,pszCodeRequest);
	aucReqTrame[strlen(aucReqTrame)] = CAR_READ;
	aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;

	// rechercher Min Max d'un bloc 
	if(SearchMinMaxAddress(psSrvReadWrite, &usInd1, &ulMax,&ulMin))
	{
		// retrouver le nb dans l'adresse 
		usLng = (USHORT)strlen(psSrvReadWrite->sObject[usInd1].aucAddress);
		y = 0;
		memset(aucTmp, 0, MAX_PATH);
		for(i=0;i<usLng;i++)
		{
			if((psSrvReadWrite->sObject[usInd1].aucAddress[i] >= '0')
				&& (psSrvReadWrite->sObject[usInd1].aucAddress[i] <= '9'))
			{
				aucTmp[y] = psSrvReadWrite->sObject[usInd1].aucAddress[i];
				y++;
			}
		}
		strcat(aucReqTrame,aucTmp);

		// calcul le nb d elements a lire
		usNbElt = (USHORT)(ulMax - ulMin) +1;
		aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;
		sprintf(aucTmp,"%d", usNbElt);
		strcat(aucReqTrame, aucTmp);
		// on termine par un separateur
		aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;
	}
	else
	{
		usErreur = DEVIO_BAD_CONFIG;
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request E?, Address doesn't exist");
	}


	// requete a emettre
	strcpy(pucPDUReqTrame,aucReqTrame);
		
	
return(usErreur);

}
	
//----------------------------------------------------------------------------
//    FONCTION :
//       WITEncodePDUReRESS()
//
//    DESCRIPTION :
//		Encode la requete eRESS de lecture
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
USHORT WITEncodePDUReRESS(PDEVIO_SRV_READWRITE psSrvReadWrite, PSZ pszCodeRequest, PUCHAR pucPDUReqTrame)
{
USHORT	usErreur = DEVIO_OK ;
UCHAR	aucReqTrame[LEN_BUFFER_LPDU+1];
USHORT	usInd, i, usConfigCorrecte=0 ;
UCHAR	aucTmp[MAX_PATH];
	
	// construction de la req de trame a emettre
	memset(aucReqTrame,0,LEN_BUFFER_LPDU);

	// Deux possiblilites :
	// soit le lien est dans la valeur de la donnee d'adresse NUM_RESS (solution 1)
	// ou directement dans l'adresse de la donnee (solution 2)
	// Exemple Adresse donnee : NUM_RESS -> Solution 1
	// Exemple Adresse donnee : 01 -> Solution 2

	// eRESS? |SEPARATOR| Numéro de la ressource |SEPARATOR| Label de la ressource
	strcpy(aucReqTrame,pszCodeRequest);
	aucReqTrame[strlen(aucReqTrame)] = CAR_READ;
	aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;

	DevIOScreenMsg(DEVIO_SCR_GREEN,"\n WITEncodePDUReRESS with:");
	for(i=0; i<=psSrvReadWrite->usNumberOfData-1;i++)
	{
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\naddress(%d) == %s",
			i,
			psSrvReadWrite->sObject[i].aucAddress);
	}

	// recherche si donnee d'adresse NUM_RESS (pour Solution 1)
	if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_eRESS_NUM_RESS,&usInd))
	{
		sprintf(aucTmp,"%03d", psSrvReadWrite->sObject[usInd].sValue.us);
		strcat(aucReqTrame,aucTmp);
		usConfigCorrecte = 1;

	}
	else
	{
		// existe il une adresse donnee num ress (Solution 2)
		for(i=0; i<=psSrvReadWrite->usNumberOfData-1;i++)
		{
			if (strlen(psSrvReadWrite->sObject[i].aucAddress)<=3)
			{
				strcat(aucReqTrame, psSrvReadWrite->sObject[i].aucAddress);
				usConfigCorrecte ++;
				break;
			}

		}
	}
	if(usConfigCorrecte != 1)
	{
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request eRESS?, Num RESSOURCE doesn't exist");
	}
	else
	{
	
		// recherche si donnee d'adresse LABEL_RESSOURCE
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_eRESS_LABEL_RESS,&usInd))
		{
			// on ajoute un separateur
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;
			// securite
			if(psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData)
			{
				strcat(aucReqTrame,psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData);
			}
			else
			{
				usErreur = DEVIO_BAD_CONFIG;
				DevIOScreenMsg(DEVIO_SCR_RED,"\n Request eRESS?, Buffer for LABEL_RESSOURCE doesn't exist");
			}
		}
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_eRESS_DAY,&usInd))
		{
			// on ajoute un separateur
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;
			strcat(aucReqTrame,"Index.Day");

		}
		else
		{
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_eRESS_MONDAY,&usInd))
			{
				// on ajoute un separateur
				aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;
				strcat(aucReqTrame,"Index.Monday");
			}
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_eRESS_TUESDAY,&usInd))
			{
				// on ajoute un separateur
				aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;
				strcat(aucReqTrame,"Index.Tuesday");
			}
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_eRESS_WEDNESDAY,&usInd))
			{
				// on ajoute un separateur
				aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;
				strcat(aucReqTrame,"Index.Wednesday");
			}
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_eRESS_THURSDAY,&usInd))
			{
				// on ajoute un separateur
				aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;
				strcat(aucReqTrame,"Index.Thursday");
			}
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_eRESS_FRIDAY,&usInd))
			{
				// on ajoute un separateur
				aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;
				strcat(aucReqTrame,"Index.Friday");
			}
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_eRESS_SATURDAY,&usInd))
			{
				// on ajoute un separateur
				aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;
				strcat(aucReqTrame,"Index.Saturday");
			}
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_eRESS_SUNDAY,&usInd))
			{
				// on ajoute un separateur
				aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;
				strcat(aucReqTrame,"Index.Sunday");
			}



		}

		for(i=0 ;i<=14;i++)
		{
			CHAR aucAddresse[25];
			CHAR auTrame[25];
			sprintf(aucAddresse,"%s%d",WIT_ADR_eRESS_P,i);
			if(WITRechercheAdrDonnees(psSrvReadWrite,aucAddresse,&usInd))
			{
				sprintf(auTrame,"Index.P%d",i);
				aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;
				strcat(aucReqTrame,auTrame);
			}


		}

	}

	// on termine par un separateur
	aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;
	// requete a emettre
	strcpy(pucPDUReqTrame,aucReqTrame);

return(usErreur);

}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITEncodePDUReRESSL()
//
//    DESCRIPTION :
//		Encode la requete eRESSL de lecture pour connaitre les classes de N ressources
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
USHORT WITEncodePDUReRESSL(PDEVIO_SRV_READWRITE psSrvReadWrite, PSZ pszCodeRequest, PUCHAR pucPDUReqTrame)
{
USHORT	usErreur = DEVIO_OK ;
UCHAR	aucReqTrame[LEN_BUFFER_LPDU+1];
UCHAR	aucTmp[MAX_PATH];
USHORT	usInd1,usInd, usNbElt,  i;
USHORT  usLng,y;
ULONG	ulMin,ulMax;
	
	// construction de la req de trame a emettre
	memset(aucReqTrame,0,LEN_BUFFER_LPDU);


	// eRESSL?|SEPARATOR|numero de la premiere ressource|SEPARATOR|Nb de ressource a lire
	//		  |SEPARATOR|numero de Classe d'objet		
	// Exemple eRESSL? 12 2 341 
	// 341 => planning hebdo
	strcpy(aucReqTrame,pszCodeRequest);
	aucReqTrame[strlen(aucReqTrame)] = CAR_READ;
	aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;

	// rechercher Min Max d'un bloc 
	if(SearchMinMaxAddress(psSrvReadWrite, &usInd1, &ulMax,&ulMin))
	{
		// retrouver le nb dans l'adresse 
		usLng = (USHORT)strlen(psSrvReadWrite->sObject[usInd1].aucAddress);
		y = 0;
		memset(aucTmp, 0, MAX_PATH);
		for(i=0;i<usLng;i++)
		{
			if((psSrvReadWrite->sObject[usInd1].aucAddress[i] >= '0')
				&& (psSrvReadWrite->sObject[usInd1].aucAddress[i] <= '9'))
			{
				aucTmp[y] = psSrvReadWrite->sObject[usInd1].aucAddress[i];
				y++;
			}
		}
		strcat(aucReqTrame,aucTmp);

		// calcul le nb d elements a lire
		usNbElt = (USHORT)(ulMax - ulMin) +1;
		aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;
		sprintf(aucTmp,"%d", usNbElt);
		strcat(aucReqTrame, aucTmp);
		// on termine par un separateur
		aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;

		// recherche si donnee d'adresse CLASSE_RESSOURCE
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_eRESSL_CLASSE_RESS,&usInd))
		{
			sprintf(aucTmp,"%d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame,aucTmp);
		}
		// on termine par un separateur
		aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;

	}
	else
	{
		usErreur = DEVIO_BAD_CONFIG;
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request eRESSL? for n ressources, Address doesn't exist");
	}


	// requete a emettre
	strcpy(pucPDUReqTrame,aucReqTrame);
		
	
return(usErreur);

}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITEncodePDUReRESSL()
//
//    DESCRIPTION :
//		Encode la requete eRESSL de lecture pour connaitre les classes de toutes les ressources
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
USHORT WITEncodePDUReRESSLAll(PDEVIO_SRV_READWRITE psSrvReadWrite, PSZ pszCodeRequest, PUCHAR pucPDUReqTrame)
{
USHORT	usErreur = DEVIO_OK ;
UCHAR	aucReqTrame[LEN_BUFFER_LPDU+1];
UCHAR	aucTmp[MAX_PATH];
USHORT	usInd;
//USHORT  usLng,y;
//ULONG	ulMin,ulMax;
	
	// construction de la req de trame a emettre
	memset(aucReqTrame,0,LEN_BUFFER_LPDU);


	// eRESSL?|SEPARATOR|numero de la premiere ressource|SEPARATOR|Nb de ressource a lire
	//		  |SEPARATOR|numero de Classe d'objet		
	// avec "numero de la premiere ressource" et "Nb de ressource a lire" vide 
	// Exemple eRESSL?   341 
	// 341 => planning hebdo
	strcpy(aucReqTrame,pszCodeRequest);
	aucReqTrame[strlen(aucReqTrame)-1] = CAR_READ; //on enlève le caractère A
	aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;

	aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;
	// on termine par un separateur
	aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;

	// recherche si donnee d'adresse CLASSE_RESSOURCE
	if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_eRESSL_CLASSE_RESS,&usInd))
	{
		sprintf(aucTmp,"%d", psSrvReadWrite->sObject[usInd].sValue.us);
		strcat(aucReqTrame,aucTmp);
	}
	// on termine par un separateur
	aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;


	// requete a emettre
	strcpy(pucPDUReqTrame,aucReqTrame);
		
	
return(usErreur);

}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITEncodePDURETATN()
//
//    DESCRIPTION :
//		Encode la requete ETAT de lecture pour N ressources
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
USHORT WITEncodePDURETATN(PDEVIO_SRV_READWRITE psSrvReadWrite, PSZ pszCodeRequest, PUCHAR pucPDUReqTrame)
{
USHORT	usErreur = DEVIO_OK ;
UCHAR	aucReqTrame[LEN_BUFFER_LPDU+1];
UCHAR	aucTmp[MAX_PATH];
USHORT	usInd1, usNbElt,  i;
USHORT  usLng,y;
ULONG	ulMin,ulMax;
	
	// construction de la req de trame a emettre
	memset(aucReqTrame,0,LEN_BUFFER_LPDU);


	// ETAT?|SEPARATOR|numero de la premiere ressource|SEPARATOR|Nb de ressource a lire
	// Exemple ETAT? 12 2
	strcpy(aucReqTrame,pszCodeRequest);
	aucReqTrame[strlen(aucReqTrame)-1] = CAR_READ; //on enlève le caractère N
	aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;

	// rechercher Min Max d'un bloc 
	if(SearchMinMaxAddress(psSrvReadWrite, &usInd1, &ulMax,&ulMin))
	{
		// retrouver le nb dans l'adresse 
		usLng = (USHORT)strlen(psSrvReadWrite->sObject[usInd1].aucAddress);
		y = 0;
		memset(aucTmp, 0, MAX_PATH);
		for(i=0;i<usLng;i++)
		{
			if((psSrvReadWrite->sObject[usInd1].aucAddress[i] >= '0')
				&& (psSrvReadWrite->sObject[usInd1].aucAddress[i] <= '9'))
			{
				aucTmp[y] = psSrvReadWrite->sObject[usInd1].aucAddress[i];
				y++;
			}
		}
		strcat(aucReqTrame,aucTmp);

		// calcul le nb d elements a lire
		usNbElt = (USHORT)(ulMax - ulMin) +1;
		aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;
		sprintf(aucTmp,"%d", usNbElt);
		strcat(aucReqTrame, aucTmp);
		// on termine par un separateur
		aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;
	}
	else
	{
		usErreur = DEVIO_BAD_CONFIG;
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request ETAT? for n ressources, Address doesn't exist");
	}


	// requete a emettre
	strcpy(pucPDUReqTrame,aucReqTrame);
		
	
return(usErreur);

}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITEncodePDURETAT()
//
//    DESCRIPTION :
//		Encode la requete ETAT de lecture
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
USHORT WITEncodePDURETAT(PDEVIO_SRV_READWRITE psSrvReadWrite, PSZ pszCodeRequest, PUCHAR pucPDUReqTrame)
{
USHORT	usErreur = DEVIO_OK ;
UCHAR	aucReqTrame[LEN_BUFFER_LPDU+1];
UCHAR	aucTmp[MAX_PATH];
USHORT	   usInd, i, usNbElt, usConfigCorrecte=0;
	
	// construction de la req de trame a emettre
	memset(aucReqTrame,0,LEN_BUFFER_LPDU);

	// Deux possiblilites :
	// soit le lien est dans la valeur de la donnee d'adresse WIT_ADR_NUM_RESSOURCE_ETAT (solution 1)
	// ou directement dans l'adresse de la donnee (solution 2)

	// ETAT?|SEPARATOR|N° ress|SEPARATOR|Nbre de ressources
	// plusieurs ressources non supportées !!
	strcpy(aucReqTrame,pszCodeRequest);
	aucReqTrame[strlen(aucReqTrame)] = CAR_READ;
	aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;

	// recherche si donnee d'adresse NUM_RESSOURCE (pour Solution 1)
	if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_NUM_RESSOURCE_ETAT,&usInd))
	{
		sprintf(aucTmp,"%03d", psSrvReadWrite->sObject[usInd].sValue.us);
		strcat(aucReqTrame,aucTmp);
		usConfigCorrecte = 1;
	}
	else
	{
		// existe il une adresse donnee (Solution 2)
		for(i=0; i<=psSrvReadWrite->usNumberOfData-1;i++)
		{
			if (strlen(psSrvReadWrite->sObject[i].aucAddress)<=3)
			{
				strcat(aucReqTrame, psSrvReadWrite->sObject[i].aucAddress);
				usConfigCorrecte ++;
			}

		}
	}

	if(usConfigCorrecte != 1)
	{
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request ETAT?, Num RESSOURCE doesn't exist");
	}
	else 
	{
		aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;
		// calcul le nb d elements a lire
		// on fixe à 1
		usNbElt = 1;
		sprintf(aucTmp,"%d", usNbElt);
		strcat(aucReqTrame, aucTmp);
		// on termine par un separateur
		aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;
	}	
		
	// requete a emettre
	strcpy(pucPDUReqTrame,aucReqTrame);
		
	
return(usErreur);

}
	
//----------------------------------------------------------------------------
//    FONCTION :
//       WITEncodePDUREVAL()
//
//    DESCRIPTION :
//		Encode la requete EVAL de lecture
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
USHORT WITEncodePDUREVAL(PDEVIO_SRV_READWRITE psSrvReadWrite, PSZ pszCodeRequest, PUCHAR pucPDUReqTrame)
{
USHORT	usErreur = DEVIO_NOT_SUPPORTED ;
	

return(usErreur);

}


//----------------------------------------------------------------------------
//    FONCTION :
//       WITEncodePDUREXT()
//
//    DESCRIPTION :
//		Encode la requete EXT de lecture
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
USHORT WITEncodePDUREXT(PDEVIO_SRV_READWRITE psSrvReadWrite, PSZ pszCodeRequest, PUCHAR pucPDUReqTrame)
{
USHORT	usErreur = DEVIO_OK ;
UCHAR	aucReqTrame[LEN_BUFFER_LPDU+1];
UCHAR	aucTmp[MAX_PATH];
USHORT	usInd, i, usConfigCorrecte=0;
INT		iNumExtension;
	
	// construction de la req de trame a emettre
	memset(aucReqTrame,0,LEN_BUFFER_LPDU);

	// Deux possiblilites :
	// soit le lien est dans la valeur de la donnee d'adresse NUM_EXT (solution 1)
	// ou directement dans l'adresse de la donnee (solution 2)
	// Exemple Adresse donnee : NUM_EXT -> Solution 1
	// Exemple Adresse donnee : 01 -> Solution 2

	// EXT? |SEPARATOR| Numero d'extension
	strcpy(aucReqTrame,pszCodeRequest);
	aucReqTrame[strlen(aucReqTrame)] = CAR_READ;
	aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;

	// recherche si donnee d'adresse NUM_EXT (pour Solution 1)
	if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_NUM_EXT,&usInd))
	{
		sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
		strcat(aucReqTrame,aucTmp);
		usConfigCorrecte = 1;
	}
	else
	{
		// existe il une adresse donnee num ext (Solution 2)
		for(i=0; i<=psSrvReadWrite->usNumberOfData-1;i++)
		{
			if (strlen(psSrvReadWrite->sObject[i].aucAddress)<=3)
			{
				iNumExtension = atoi(psSrvReadWrite->sObject[i].aucAddress);
				sprintf(aucTmp,"%02d", iNumExtension );
				strcat(aucReqTrame,aucTmp);
				usConfigCorrecte ++;
			}

		}
	}

	if(usConfigCorrecte != 1)
	{
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request EXT?, Num extension doesn't exist");
	}

	// on termine par un separateur
	aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;
	// requete a emettre
	strcpy(pucPDUReqTrame,aucReqTrame);
		
	
return(usErreur);

}
	
//----------------------------------------------------------------------------
//    FONCTION :
//       WITEncodePDURI()
//
//    DESCRIPTION :
//		Encode la requete I de lecture
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
USHORT WITEncodePDURI(PDEVIO_SRV_READWRITE psSrvReadWrite, PSZ pszCodeRequest, PUCHAR pucPDUReqTrame)
{
USHORT	usErreur = DEVIO_OK ;
UCHAR	aucReqTrame[LEN_BUFFER_LPDU+1];
	
	// construction de la req de trame a emettre
	memset(aucReqTrame,0,LEN_BUFFER_LPDU);

	// I?
	strcpy(aucReqTrame,pszCodeRequest);
	aucReqTrame[strlen(aucReqTrame)] = CAR_READ;
	aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;

	// requete a emettre
	strcpy(pucPDUReqTrame,aucReqTrame);

return(usErreur);

}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITEncodePDURIDENT()
//
//    DESCRIPTION :
//		Encode la requete IDENT de lecture
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
USHORT WITEncodePDURIDENT(PDEVIO_SRV_READWRITE psSrvReadWrite, PSZ pszCodeRequest, PUCHAR pucPDUReqTrame)
{
USHORT	usErreur = DEVIO_OK ;
UCHAR	aucReqTrame[LEN_BUFFER_LPDU+1];
	
	// construction de la req de trame a emettre
	memset(aucReqTrame,0,LEN_BUFFER_LPDU);

	// IDENT?
	strcpy(aucReqTrame,pszCodeRequest);
	aucReqTrame[strlen(aucReqTrame)] = CAR_READ;
	aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;

	// requete a emettre
	strcpy(pucPDUReqTrame,aucReqTrame);

return(usErreur);

}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITEncodePDURLVAR()
//
//    DESCRIPTION :
//		Encode la requete LVAR de lecture
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
USHORT WITEncodePDURLVAR(PDEVIO_SRV_READWRITE psSrvReadWrite, PSZ pszCodeRequest, PUCHAR pucPDUReqTrame)
{
USHORT	usErreur = DEVIO_OK ;
UCHAR	aucReqTrame[LEN_BUFFER_LPDU+1];
	
	// construction de la req de trame a emettre
	memset(aucReqTrame,0,LEN_BUFFER_LPDU);

	// LVAR?|SEPARATEUR|Position variable|SEPARATEUR|nombre de variables
	strcpy(aucReqTrame,pszCodeRequest);
	aucReqTrame[strlen(aucReqTrame)] = CAR_READ;
	aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;
	// securite 
	if(psSrvReadWrite->sObject[0].sValue.sBuffer.pvData)
	{
		strcat(aucReqTrame, psSrvReadWrite->sObject[0].sValue.sBuffer.pvData);
		aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;
		aucReqTrame[strlen(aucReqTrame)] = '9';
		// on termine par un separateur
		aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;

	}
	else
	{
		usErreur = DEVIO_BAD_CONFIG;
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request LVAR?, Data doesn't exist");
	}

	// requete a emettre
	strcpy(pucPDUReqTrame,aucReqTrame);

return(usErreur);

}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITEncodePDURMEMOIRE()
//
//    DESCRIPTION :
//		Encode la requete MEMOIRE de lecture
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
USHORT WITEncodePDURMEMOIRE(PDEVIO_SRV_READWRITE psSrvReadWrite, PSZ pszCodeRequest, PUCHAR pucPDUReqTrame)
{
USHORT	usErreur = DEVIO_OK ;
UCHAR	aucReqTrame[LEN_BUFFER_LPDU+1];
	
	// construction de la req de trame a emettre
	memset(aucReqTrame,0,LEN_BUFFER_LPDU);

	// MEMOIRE?
	strcpy(aucReqTrame,pszCodeRequest);
	aucReqTrame[strlen(aucReqTrame)] = CAR_READ;
	aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;

	// requete a emettre
	strcpy(pucPDUReqTrame,aucReqTrame);

return(usErreur);

}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITEncodePDURMODEM()
//
//    DESCRIPTION :
//		Encode la requete MODEM de lecture
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
USHORT WITEncodePDURMODEM(PDEVIO_SRV_READWRITE psSrvReadWrite, PSZ pszCodeRequest, PUCHAR pucPDUReqTrame)
{
USHORT	usErreur = DEVIO_OK ;
UCHAR	aucReqTrame[LEN_BUFFER_LPDU+1];
	
	// construction de la req de trame a emettre
	memset(aucReqTrame,0,LEN_BUFFER_LPDU);

	// MODEM?
	strcpy(aucReqTrame,pszCodeRequest);
	aucReqTrame[strlen(aucReqTrame)] = CAR_READ;
	aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;

	// requete a emettre
	strcpy(pucPDUReqTrame,aucReqTrame);

return(usErreur);

}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITEncodePDURPAR()
//
//    DESCRIPTION :
//		Encode la requete PAR de lecture
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
USHORT WITEncodePDURPAR(PDEVIO_SRV_READWRITE psSrvReadWrite, PSZ pszCodeRequest, PUCHAR pucPDUReqTrame)
{
USHORT	usErreur = DEVIO_OK ;
UCHAR	aucReqTrame[LEN_BUFFER_LPDU+1];
USHORT	usInd ;
UCHAR	aucTmp[MAX_PATH];
	
	// construction de la req de trame a emettre
	memset(aucReqTrame,0,LEN_BUFFER_LPDU);

	// PAR? |SEPARATOR|Adresse de debut
	strcpy(aucReqTrame,pszCodeRequest);
	aucReqTrame[strlen(aucReqTrame)] = CAR_READ;
	aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;

	// recherche si donnee d'adresse DEBUT_PAR
	if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_DEBUT_PAR,&usInd))
	{
		// convertir le ushort en chaine hexa
		// Ex 10 ->000A
		sprintf(aucTmp,"%4.4X" , psSrvReadWrite->sObject[usInd].sValue.us);
		strcat(aucReqTrame, aucTmp);
		aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;
	}
	else
	{
		usErreur = DEVIO_BAD_CONFIG;
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request PAR?, DEBUT_PAR doesn't exist");
	}

		
	// requete a emettre
	strcpy(pucPDUReqTrame,aucReqTrame);

return(usErreur);

}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITEncodePDURPB()
//
//    DESCRIPTION :
//		Encode la requete PB de lecture
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
USHORT WITEncodePDURPB(PDEVIO_SRV_READWRITE psSrvReadWrite, PSZ pszCodeRequest, PUCHAR pucPDUReqTrame)
{
USHORT	usErreur = DEVIO_OK ;
UCHAR	aucReqTrame[LEN_BUFFER_LPDU+1];
USHORT	usInd, usConfigCorrecte=0;	
UCHAR	aucNumBoucle[MAX_PATH];
INT i ;
	
	// construction de la req de trame a emettre
	memset(aucReqTrame,0,LEN_BUFFER_LPDU);

	// PB?|SEPARATOR|numero de la boucle de planning horaire (1 à 4)
	// Exemple PB? 1
	strcpy(aucReqTrame,pszCodeRequest);
	aucReqTrame[strlen(aucReqTrame)] = CAR_READ;
	aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;

	// recherche donnee d'adresse PB_NUM num de boucle de 1 à 4 (pour Solution 1)
	if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_NUM,&usInd))
	{
		sprintf(aucNumBoucle,"%03d", psSrvReadWrite->sObject[usInd].sValue.us);
		strcat(aucReqTrame,aucNumBoucle);
		usConfigCorrecte = 1;
	}
	else
	{
		// // existe il une adresse donnee num  de boucle (Solution 2)
		for(i=0; i<=psSrvReadWrite->usNumberOfData-1;i++)
		{
			if (strlen(psSrvReadWrite->sObject[i].aucAddress)<=2)
			{
				strcat(aucReqTrame, psSrvReadWrite->sObject[i].aucAddress);
				usConfigCorrecte ++;
			}

		}
	}

	if(usConfigCorrecte != 1)
	{
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request PB?, Num BOUCLE doesn't exist");
	}

	// on ajoute un separateur
	aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;

	// requete a emettre
	strcpy(pucPDUReqTrame,aucReqTrame);

return(usErreur);

}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITEncodePDURPE()
//
//    DESCRIPTION :
//		Encode la requete PE de lecture
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
USHORT WITEncodePDURPE(PDEVIO_SRV_READWRITE psSrvReadWrite, PSZ pszCodeRequest, PUCHAR pucPDUReqTrame)
{
USHORT	usErreur = DEVIO_OK ;
UCHAR	aucReqTrame[LEN_BUFFER_LPDU+1];
USHORT	usInd, usConfigCorrecte=0;	
UCHAR	aucNumException[MAX_PATH];
INT i ;
	
	// construction de la req de trame a emettre
	memset(aucReqTrame,0,LEN_BUFFER_LPDU);

	// PE?|SEPARATOR|numero de la liste d'exception du planning horaire (1 à 2)
	// Exemple PE? 1
	strcpy(aucReqTrame,pszCodeRequest);
	aucReqTrame[strlen(aucReqTrame)] = CAR_READ;
	aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;

	// recherche donnee d'adresse PE_NUM numéro de la liste d'exception 
	// du planning horaire de 1 à 2 (pour Solution 1)
	if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_NUM,&usInd))
	{
		sprintf(aucNumException,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
		strcat(aucReqTrame,aucNumException);
		usConfigCorrecte = 1;
	}
	else
	{
		// // existe il une adresse donnee num  de boucle (Solution 2)
		for(i=0; i<=psSrvReadWrite->usNumberOfData-1;i++)
		{
			if (strlen(psSrvReadWrite->sObject[i].aucAddress)<=2)
			{
				strcat(aucReqTrame, psSrvReadWrite->sObject[i].aucAddress);
				usConfigCorrecte ++;
			}

		}
	}

	if(usConfigCorrecte != 1)
	{
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request PE?, Num EXCEPTION doesn't exist (%d)", usConfigCorrecte);
	}

	// on ajoute un separateur
	aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;

	// requete a emettre
	strcpy(pucPDUReqTrame,aucReqTrame);
	
	
return(usErreur);

}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITEncodePDURREF()
//
//    DESCRIPTION :
//		Encode la requete REF de lecture
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
USHORT WITEncodePDURREF(PDEVIO_SRV_READWRITE psSrvReadWrite, PSZ pszCodeRequest, PUCHAR pucPDUReqTrame)
{
USHORT	usErreur = DEVIO_OK ;
UCHAR	aucReqTrame[LEN_BUFFER_LPDU+1];
	
	// construction de la req de trame a emettre
	memset(aucReqTrame,0,LEN_BUFFER_LPDU);

	// REF?
	strcpy(aucReqTrame,pszCodeRequest);
	aucReqTrame[strlen(aucReqTrame)] = CAR_READ;
	aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;

	// requete a emettre
	strcpy(pucPDUReqTrame,aucReqTrame);

return(usErreur);

}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITEncodePDURRESSN()
//
//    DESCRIPTION :
//		Encode la requete RESS de lecture pour N ressources
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
USHORT WITEncodePDURRESSN(PDEVIO_SRV_READWRITE psSrvReadWrite, PSZ pszCodeRequest, PUCHAR pucPDUReqTrame)
{
USHORT	usErreur = DEVIO_OK ;
UCHAR	aucReqTrame[LEN_BUFFER_LPDU+1];
UCHAR	aucTmp[MAX_PATH];
USHORT	usInd1, usNbElt,  i;
USHORT  usLng,y;
ULONG	ulMin,ulMax;
	
	// construction de la req de trame a emettre
	memset(aucReqTrame,0,LEN_BUFFER_LPDU);


	// RESS?|SEPARATOR|numero de la premiere ressource|SEPARATOR|Nb de ressource a lire
	// Exemple RESS? 12 2
	strcpy(aucReqTrame,pszCodeRequest);
	aucReqTrame[strlen(aucReqTrame)-1] = CAR_READ; //on enlève le caractère N
	aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;

	// rechercher Min Max d'un bloc 
	if(SearchMinMaxAddress(psSrvReadWrite, &usInd1, &ulMax,&ulMin))
	{
		// retrouver le nb dans l'adresse 
		usLng = (USHORT)strlen(psSrvReadWrite->sObject[usInd1].aucAddress);
		y = 0;
		memset(aucTmp, 0, MAX_PATH);
		for(i=0;i<usLng;i++)
		{
			if((psSrvReadWrite->sObject[usInd1].aucAddress[i] >= '0')
				&& (psSrvReadWrite->sObject[usInd1].aucAddress[i] <= '9'))
			{
				aucTmp[y] = psSrvReadWrite->sObject[usInd1].aucAddress[i];
				y++;
			}
		}
		strcat(aucReqTrame,aucTmp);

		// calcul le nb d elements a lire
		usNbElt = (USHORT)(ulMax - ulMin) +1;
		aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;
		sprintf(aucTmp,"%d", usNbElt);
		strcat(aucReqTrame, aucTmp);
		// on termine par un separateur
		aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;
	}
	else
	{
		usErreur = DEVIO_BAD_CONFIG;
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request RESS? for n ressources, Address doesn't exist");
	}


	// requete a emettre
	strcpy(pucPDUReqTrame,aucReqTrame);
		
	
return(usErreur);

}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITEncodePDURRESS()
//
//    DESCRIPTION :
//		Encode la requete RESS de lecture
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
USHORT WITEncodePDURRESS(PDEVIO_SRV_READWRITE psSrvReadWrite, PSZ pszCodeRequest, PUCHAR pucPDUReqTrame)
{
USHORT	usErreur = DEVIO_OK ;
UCHAR	aucReqTrame[LEN_BUFFER_LPDU+1];
USHORT	usInd, i, usConfigCorrecte=0 ;
UCHAR	aucTmp[MAX_PATH];
	
	// construction de la req de trame a emettre
	memset(aucReqTrame,0,LEN_BUFFER_LPDU);

	// Deux possiblilites :
	// soit le lien est dans la valeur de la donnee d'adresse NUM_RESS (solution 1)
	// ou directement dans l'adresse de la donnee (solution 2)
	// Exemple Adresse donnee : NUM_RESS -> Solution 1
	// Exemple Adresse donnee : 01 -> Solution 2

	// RESS? |SEPARATOR| Numéro de la ressource
	strcpy(aucReqTrame,pszCodeRequest);
	aucReqTrame[strlen(aucReqTrame)] = CAR_READ;
	aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;

	// recherche si donnee d'adresse NUM_RESS (pour Solution 1)
	if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_NUM_RESS,&usInd))
	{
		sprintf(aucTmp,"%03d", psSrvReadWrite->sObject[usInd].sValue.us);
		strcat(aucReqTrame,aucTmp);
		usConfigCorrecte = 1;

	}
	else
	{
		// existe il une adresse donnee num ress (Solution 2)
		for(i=0; i<=psSrvReadWrite->usNumberOfData-1;i++)
		{
			if (strlen(psSrvReadWrite->sObject[i].aucAddress)<=3)
			{
				strcat(aucReqTrame, psSrvReadWrite->sObject[i].aucAddress);
				usConfigCorrecte ++;
			}

		}
	}
	if(usConfigCorrecte != 1)
	{
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request RESS?, Num RESSOURCE doesn't exist");
	}

	// on termine par un separateur
	aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;
	// requete a emettre
	strcpy(pucPDUReqTrame,aucReqTrame);

return(usErreur);

}
//----------------------------------------------------------------------------
//    FONCTION :
//       WITEncodePDURTEL()
//
//    DESCRIPTION :
//		Encode la requete TEL de lecture
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
USHORT WITEncodePDURTEL(PDEVIO_SRV_READWRITE psSrvReadWrite, PSZ pszCodeRequest, PUCHAR pucPDUReqTrame)
{
USHORT	usErreur = DEVIO_OK ;
UCHAR	aucReqTrame[LEN_BUFFER_LPDU+1];
USHORT	usInd, i, usConfigCorrecte=0;
UCHAR	aucTmp[MAX_PATH];
	
	// construction de la req de trame a emettre
	memset(aucReqTrame,0,LEN_BUFFER_LPDU);

	// Deux possiblilites :
	// soit le lien est dans la valeur de la donnee d'adresse NUM_DIRECTION_TEL (solution 1)
	// ou directement dans l'adresse de la donnee (solution 2)

	// TEL? |SEPARATOR| numéro de direction (1 à 5)
	strcpy(aucReqTrame,pszCodeRequest);
	aucReqTrame[strlen(aucReqTrame)] = CAR_READ;
	aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;

	// recherche si donnee d'adresse NUM_DIRECTION_TEL (pour Solution 1)
	if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_NUM_DIRECTION_TEL,&usInd))
	{
		sprintf(aucTmp,"%01d", psSrvReadWrite->sObject[usInd].sValue.us);
		strcat(aucReqTrame,aucTmp);
		usConfigCorrecte = 1;
	}
	else
	{
		// // existe il une adresse donnee num   (Solution 2)
		for(i=0; i<=psSrvReadWrite->usNumberOfData-1;i++)
		{
			if (strlen(psSrvReadWrite->sObject[i].aucAddress)<=1)
			{
				strcat(aucReqTrame, psSrvReadWrite->sObject[i].aucAddress);
				usConfigCorrecte ++;
			}

		}
	}

	if(usConfigCorrecte != 1)
	{
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request TEL?, Num DIRECTION doesn't exist");
	}

	// on termine par un separateur
	aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;
	
	// requete a emettre
	strcpy(pucPDUReqTrame,aucReqTrame);

return(usErreur);

}


//----------------------------------------------------------------------------
//    FONCTION :
//       WITEncodePDURTIME()
//
//    DESCRIPTION :
//		Encode la requete TIME de lecture
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
USHORT WITEncodePDURTIME(PDEVIO_SRV_READWRITE psSrvReadWrite, PSZ pszCodeRequest, PUCHAR pucPDUReqTrame)
{
USHORT	usErreur = DEVIO_NOT_SUPPORTED ;

return(usErreur);

}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITEncodePDURTRACED()
//
//    DESCRIPTION :
//		Encode la requete TRACE de lecture pour autodécouverte
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
USHORT WITEncodePDURTRACED(PDEVIO_SRV_READWRITE psSrvReadWrite, PSZ pszCodeRequest, PUCHAR pucPDUReqTrame)
{
USHORT	usErreur = DEVIO_OK ;
UCHAR	aucReqTrame[LEN_BUFFER_LPDU+1];
UCHAR	aucTrameT[LEN_BUFFER_LPDU+1]; 
USHORT	y;
PCHAR	pchTmpAdresse;
BOOL	bConfigOk=FALSE;
	
	// construction de la req de trame a emettre
	memset(aucReqTrame,0,LEN_BUFFER_LPDU);
	memset(aucTrameT,0,LEN_BUFFER_LPDU);

	// TRACE?|SEPARATOR|Numero de la trace|
	strcpy(aucTrameT,WIT_ADR_TRACE);
	aucTrameT[strlen(aucTrameT)] = CAR_READ;
	aucTrameT[strlen(aucTrameT)] = sDevioIEWit.bySeparator ;
		
		
	// sauvegarde du debut de trame
	strcpy(aucReqTrame,aucTrameT);

	// rechercher le numero de la trace 
	pchTmpAdresse = pszCodeRequest;

	for(y=0; y<strlen(pszCodeRequest) ;y++)
	{
		// si caractere slash +1 -> debut du numero de trace 
		if(pszCodeRequest[y] == CAR_SLASH)
		{
			// securite
			if((y+1) < (USHORT)strlen(pszCodeRequest))
			{
				pchTmpAdresse++;
				bConfigOk = TRUE;
				break;
			}
		}
		else
		{
			pchTmpAdresse++;
		}
	}

	
	if (bConfigOk)
	{
		strcat(aucReqTrame, pchTmpAdresse);
		aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;


	}
	else
	{
		usErreur = DEVIO_BAD_CONFIG;
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request TRACE?, Unable to get the trace number");
	}
	

	// requete a emettre
	strcpy(pucPDUReqTrame,aucReqTrame);

return(usErreur);

}


//----------------------------------------------------------------------------
//    FONCTION :
//       WITEncodePDURTP()
//
//    DESCRIPTION :
//		Encode la requete TP de lecture pour N traces
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
USHORT WITEncodePDURTP(PDEVIO_SRV_READWRITE psSrvReadWrite, PSZ pszCodeRequest, PUCHAR pucPDUReqTrame)
{
USHORT	usErreur = DEVIO_OK ;
UCHAR	aucReqTrame[LEN_BUFFER_LPDU+1];
UCHAR	aucTmp[MAX_PATH];
USHORT	usInd1, usNbElt,  i;
USHORT  usLng,y;
ULONG	ulMin,ulMax;
	
	// construction de la req de trame a emettre
	memset(aucReqTrame,0,LEN_BUFFER_LPDU);


	// TP?|SEPARATOR|numero de la premiere trace|SEPARATOR|Nb de traces a lire
	// Exemple TP? 17 2
	strcpy(aucReqTrame,pszCodeRequest);
	aucReqTrame[strlen(aucReqTrame)] = CAR_READ;
	aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;

	// rechercher Min Max d'un bloc 
	if(SearchMinMaxAddress(psSrvReadWrite, &usInd1, &ulMax,&ulMin))
	{
		// retrouver le nb dans l'adresse 
		usLng = (USHORT)strlen(psSrvReadWrite->sObject[usInd1].aucAddress);
		y = 0;
		memset(aucTmp, 0, MAX_PATH);
		for(i=0;i<usLng;i++)
		{
			if((psSrvReadWrite->sObject[usInd1].aucAddress[i] >= '0')
				&& (psSrvReadWrite->sObject[usInd1].aucAddress[i] <= '9'))
			{
				aucTmp[y] = psSrvReadWrite->sObject[usInd1].aucAddress[i];
				y++;
			}
		}
		strcat(aucReqTrame,aucTmp);

		// calcul le nb d elements a lire
		usNbElt = (USHORT)(ulMax - ulMin) +1;
		aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;
		sprintf(aucTmp,"%d", usNbElt);
		strcat(aucReqTrame, aucTmp);
		// on termine par un separateur
		aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;
	}
	else
	{
		usErreur = DEVIO_BAD_CONFIG;
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request TP? , Address doesn't exist");
	}


	// requete a emettre
	strcpy(pucPDUReqTrame,aucReqTrame);
		
	
return(usErreur);

}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITEncodePDURVAR()
//
//    DESCRIPTION :
//		Encode la requete VAR de lecture
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
USHORT WITEncodePDURVAR(PDEVIO_SRV_READWRITE psSrvReadWrite, PSZ pszCodeRequest, PUCHAR pucPDUReqTrame)
{
USHORT	usErreur = DEVIO_OK ;
UCHAR	aucReqTrame[LEN_BUFFER_LPDU+1];
UCHAR	aucTmp[MAX_PATH];
USHORT	usInd1, usNbElt;
ULONG	ulMin,ulMax;
PWIT_FIELD_RECEIVE psChamps;
USHORT usNbChps;
	
	// construction de la req de trame a emettre
	memset(aucReqTrame,0,LEN_BUFFER_LPDU);

	// VAR? |SEPARATOR| Type et numéro de la variable |SEPARATOR| nombre de variables

	usNbChps = WITCalculNbChps(pszCodeRequest,CAR_SLASH);

	if(usNbChps > 0)
	{
		// allocation du nb de champs
		psChamps = (PWIT_FIELD_RECEIVE)DevIOMemAlloc((usNbChps) * sizeof(WIT_FIELD_RECEIVE));

		if(psChamps )
		{
			if(RecupereChamps(pszCodeRequest,CAR_SLASH, usNbChps, psChamps))
			{
				// Modif CF 19/12/06 pour prendre en compte 
				// le cas d'une seule donnée dans un bloc
				//if(psSrvReadWrite->usNumberOfData> 1)
				if(strcmp(psSrvReadWrite->aucBlocAddress,CHAINE_VIDE) != 0 ) 
				{
					// VAR en bloc
					if(usNbChps == 2)
					{
						// type sans numero de carte

						// construction de la trame
						strcpy(aucReqTrame,psChamps[0].acField );
						aucReqTrame[strlen(aucReqTrame)] = CAR_READ;
						aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
						strcat(aucReqTrame, psChamps[1].acField );

						// rechercher Min Max d'un bloc 
						if(SearchMinMaxAddress(psSrvReadWrite, &usInd1, &ulMax, &ulMin))
						{
							strcat(aucReqTrame,psSrvReadWrite->sObject[usInd1].aucAddress);

							// calcul le nb d elements a lire
							usNbElt = (USHORT)(ulMax - ulMin) +1;
							aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;
							sprintf(aucTmp,"%d", usNbElt);
							strcat(aucReqTrame, aucTmp);
						}
						else
						{
							usErreur = DEVIO_BAD_CONFIG;
							DevIOScreenMsg(DEVIO_SCR_RED,"\n Request VAR?, BLOCK bad configuration, number %u",usNbChps);
						}
					}
					else if(usNbChps == 3)
					{
						// type : avec numero de carte
						// construction de la trame
						strcpy(aucReqTrame,psChamps[0].acField );
						aucReqTrame[strlen(aucReqTrame)] = CAR_READ;
						aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
						strcat(aucReqTrame, psChamps[1].acField );
						//aucReqTrame[strlen(aucReqTrame)] = CAR_POINT ; // Modif CF 19/12/06
						strcat(aucReqTrame, psChamps[2].acField );
						aucReqTrame[strlen(aucReqTrame)] = CAR_POINT ;

						// rechercher Min Max d'un bloc 
						if(SearchMinMaxAddress(psSrvReadWrite, &usInd1, &ulMax, &ulMin))
						{
							strcat(aucReqTrame,psSrvReadWrite->sObject[usInd1].aucAddress);

							// calcul le nb d elements a lire
							usNbElt = (USHORT)(ulMax - ulMin) +1;
							aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;
							sprintf(aucTmp,"%d", usNbElt);
							strcat(aucReqTrame, aucTmp);
						}
						else
						{
							usErreur = DEVIO_BAD_CONFIG;
							DevIOScreenMsg(DEVIO_SCR_RED,"\n Request VAR?, BLOCK bad configuration, number %u",usNbChps);
						}
					}
					else
					{
						usErreur = DEVIO_BAD_CONFIG;
						DevIOScreenMsg(DEVIO_SCR_RED,"\n Request VAR?, BLOCK bad configuration");
					}
				}
				else
				{
					// VAR unitaire

					// securite 
					if(usNbChps == 2)
					{
						strcpy(aucReqTrame,psChamps[0].acField );
						aucReqTrame[strlen(aucReqTrame)] = CAR_READ;
						aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
						strcat(aucReqTrame, psChamps[1].acField );
						aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
						aucReqTrame[strlen(aucReqTrame)] = '1';
					}
					else
					{
						usErreur = DEVIO_BAD_CONFIG;
						DevIOScreenMsg(DEVIO_SCR_RED,"\n Request VAR?, single data bad configuration");
					}
				}

			}
			else
			{
				usErreur = DEVIO_BAD_PARAMETERS;
				DevIOScreenMsg(DEVIO_SCR_RED,"\n Request VAR?, unable to decode address, %s",DevIOStatus2Text(usErreur));
			}
			DevIOMemFree((PCHAR)psChamps);
		}
		else
		{
			usErreur = DEVIO_SYSTEM_ERROR;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Request VAR?, unable to alloc memory %s",DevIOStatus2Text(usErreur));
		}
	}
	else
	{
		usErreur = DEVIO_BAD_PARAMETERS;
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request VAR?, unable to get data, %s",DevIOStatus2Text(usErreur));
	}

	// on termine par un separateur
	aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;
	// requete a emettre
	strcpy(pucPDUReqTrame,aucReqTrame);

return(usErreur);

}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITEncodePDUWACTIF()
//
//    DESCRIPTION :
//		Encode la requete MODEM d'écriture
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
USHORT WITEncodePDUWACTIF(PDEVIO_SRV_READWRITE psSrvReadWrite, PSZ pszCodeRequest, PUCHAR pucPDUReqTrame)
{
	
USHORT	usErreur = DEVIO_OK ;
UCHAR	aucReqTrame[LEN_BUFFER_LPDU+1];
USHORT	usInd1,usInd2;	
	
	// construction de la req de trame a emettre
	memset(aucReqTrame,0,LEN_BUFFER_LPDU);

	// ACTIF!|SEPARATOR|Syntaxe du lien|Etat
	strcpy(aucReqTrame,pszCodeRequest);
	aucReqTrame[strlen(aucReqTrame)] = CAR_WRITE;
	aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;

	// Deux possiblilites :
	// soit le lien est dans la valeur de la donnee d'adresse ressource (solution 1)
	// ou directement dans l'adresse de la donnee (solution 2)
	// Exemple Adresse donnee : RESSOURCE -> Solution 1
	// Exemple Adresse donnee : 007 -> Solution 2
	// on recupere l'indice de la donnee d'adresse ETAT
	if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_ETAT_ACTIF,&usInd1))
	{
		// recherche si donnee d'adresse RESOURCE (pour Solution 1)
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_RESSOURCE_ACTIF,&usInd2))
		{
			// securite 
			if(psSrvReadWrite->sObject[usInd2].sValue.sBuffer.pvData)
			{
				strcat(aucReqTrame, psSrvReadWrite->sObject[usInd2].sValue.sBuffer.pvData);
				aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
				// suivant la valeur de l'etat TRUE->Actif('A') FALSE->Inactif ('I')
				if(psSrvReadWrite->sObject[usInd1].sValue.b)
				{
					aucReqTrame[strlen(aucReqTrame)] = 'A';
				}
				else
				{
					aucReqTrame[strlen(aucReqTrame)] = 'I';
				}

			}
			else
			{
				usErreur = DEVIO_BAD_CONFIG;
				DevIOScreenMsg(DEVIO_SCR_RED,"\n Request ACTIF!, Buffer doesn't exist");
			}
		}
		else
		{
			// existe il une adresse donnee resource (Solution 2)
			if(psSrvReadWrite->usNumberOfData == 2)
			{
				if(usInd1 == 0)
				{
					usInd2 = 1;
				}
				else
				{
					usInd2 = 0;
				}
				strcat(aucReqTrame, psSrvReadWrite->sObject[usInd2].aucAddress);
				aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
				// suivant la valeur de l'etat TRUE->Actif('A') FALSE->Inactif ('I')
				if(psSrvReadWrite->sObject[usInd1].sValue.b)
				{
					aucReqTrame[strlen(aucReqTrame)] = 'A';
				}
				else
				{
					aucReqTrame[strlen(aucReqTrame)] = 'I';
				}

			}
			else
			{
				usErreur = DEVIO_BAD_CONFIG;
				DevIOScreenMsg(DEVIO_SCR_RED,"\n Request ACTIF!, Data doesn't exist");
			}
		}
	}
	else
	{
		usErreur = DEVIO_BAD_CONFIG;
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request ACTIF!, data ETAT_ACTIF doesn't exist");
	}

	// on termine par un separateur
	aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;

	// requete a emettre
	strcpy(pucPDUReqTrame,aucReqTrame);
	

return(usErreur);

}
//----------------------------------------------------------------------------
//    FONCTION :
//       WITEncodePDUWAPPLIC()
//
//    DESCRIPTION :
//		Encode la requete APPLIC d'écriture
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
USHORT WITEncodePDUWAPPLIC(PDEVIO_SRV_READWRITE psSrvReadWrite, PSZ pszCodeRequest, PUCHAR pucPDUReqTrame)
{
USHORT	usErreur = DEVIO_OK ;
UCHAR	aucReqTrame[LEN_BUFFER_LPDU+1];
USHORT	usInd, i, usConfigCorrecte=0;
CHAR	achNumTmp[MAX_PATH];
	
	// construction de la req de trame a emettre
	memset(aucReqTrame,0,LEN_BUFFER_LPDU);
	memset(achNumTmp,0,MAX_PATH);

	// Deux possiblilites :
	// soit le lien est dans la valeur de la donnee d'adresse APPLIC_PORT (solution 1)
	// ou directement dans l'adresse de la donnee (solution 2)
	// Exemple Adresse donnee : APPLIC_PORT -> Solution 1
	// Exemple Adresse donnee : A -> Solution 2

	// APPLIC!|SEPARATOR|Lettre pour le port|SEPARATOR|Num application
	strcpy(aucReqTrame,pszCodeRequest);
	aucReqTrame[strlen(aucReqTrame)] = CAR_WRITE;
	aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;

	// recherche si donnee d'adresse APPIC_PORT (pour Solution 1)
	if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_APPLIC_PORT,&usInd))
	{
		aucReqTrame[strlen(aucReqTrame)] = psSrvReadWrite->sObject[usInd].sValue.c;
		usConfigCorrecte = 1;

	}
	else
	{
		// existe il une adresse donnee applic_port (Solution 2)
		for(i=0; i<=psSrvReadWrite->usNumberOfData-1;i++)
		{
			if (strlen(psSrvReadWrite->sObject[i].aucAddress)<=1)
			{
				strcat(aucReqTrame, psSrvReadWrite->sObject[i].aucAddress);
				usConfigCorrecte ++;
			}

		}
	}
	if(usConfigCorrecte != 1)
	{
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request APPLIC!, PORT doesn't exist");
	}

	// on recupere l'indice de la donnee d'adresse APPLIC_NUM
	else if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_APPLIC_NUM,&usInd))
	{
		// securite
		if(psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData)
		{
			// ajout du num appli
			strcpy(achNumTmp, psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData);
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			strcat(aucReqTrame, achNumTmp);

			// on termine par un separateur
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Request APPLIC!, buffer doesn't exist");
		}
	}
	else
	{
		usErreur = DEVIO_BAD_CONFIG;
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request APPLIC!, APPLIC_NUM doesn't exist");
	}
		
	
	// requete a emettre
	strcpy(pucPDUReqTrame,aucReqTrame);
		
	
return(usErreur);

}
	
//----------------------------------------------------------------------------
//    FONCTION :
//       WITEncodePDUWD()
//
//    DESCRIPTION :
//		Encode la requete D d'écriture
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
USHORT WITEncodePDUWD(PDEVIO_SRV_READWRITE psSrvReadWrite, PSZ pszCodeRequest, PUCHAR pucPDUReqTrame)
{
USHORT	usErreur = DEVIO_OK ;
UCHAR	aucReqTrame[LEN_BUFFER_LPDU+1];
USHORT usIndJour,usIndMois,usIndAnnee,usIndHeure,usIndMinute,usIndSeconde;
	
	// construction de la req de trame a emettre
	memset(aucReqTrame,0,LEN_BUFFER_LPDU);

	// D!|SEPARATOR|XX/XX/XXXX(Date)|SEPARATOR|XX:XX:XX(heure)
	// on recupere l'indice de la donnee d'adresse JOUR
	if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_D_JOUR,&usIndJour))
	{
		// on recupere l'indice de la donnee d'adresse MOIS
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_D_MOIS,&usIndMois))
		{
			// on recupere l'indice de la donnee d'adresse ANNEE
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_D_ANNEE,&usIndAnnee))
			{
				// on recupere l'indice de la donnee d'adresse HEURE
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_D_HEURE,&usIndHeure))
				{
					// on recupere l'indice de la donnee d'adresse Minute
					if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_D_MINUTE,&usIndMinute))
					{
						// on recupere l'indice de la donnee d'adresse SECONDE
						if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_D_SECONDE,&usIndSeconde))
						{
							sprintf(aucReqTrame,"%s%c%c%02u/%02u/%02u%c%02u:%02u:%02u",
								pszCodeRequest,
								CAR_WRITE,
								sDevioIEWit.bySeparator,
								psSrvReadWrite->sObject[usIndJour].sValue.i,
								psSrvReadWrite->sObject[usIndMois].sValue.i,
								psSrvReadWrite->sObject[usIndAnnee].sValue.i,
								sDevioIEWit.bySeparator,
								psSrvReadWrite->sObject[usIndHeure].sValue.i,
								psSrvReadWrite->sObject[usIndMinute].sValue.i,
								psSrvReadWrite->sObject[usIndSeconde].sValue.i);

							// on termine par un separateur
							aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;

						}
						else
						{
							// 
							usErreur = DEVIO_BAD_CONFIG;
							DevIOScreenMsg(DEVIO_SCR_RED,"\n Request D!, D_SECONDE doesn't exist");

						}
					}
					else
					{
						// 
						usErreur = DEVIO_BAD_CONFIG;
						DevIOScreenMsg(DEVIO_SCR_RED,"\n Request D!, D_MINUTE doesn't exist");
					}
				}
				else
				{
					// 
					usErreur = DEVIO_BAD_CONFIG;
					DevIOScreenMsg(DEVIO_SCR_RED,"\n Request D!, D_HEURE doesn't exist");
				}

			}
			else
			{
				// 
				usErreur = DEVIO_BAD_CONFIG;
				DevIOScreenMsg(DEVIO_SCR_RED,"\n Request D!, D_ANNEE doesn't exist");
			}

		}
		else
		{
			// 
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Request D!, D_MOIS doesn't exist");
		}
	}
	else
	{
		// 
		usErreur = DEVIO_BAD_CONFIG;
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request D!, D_JOUR doesn't exist");
	}

	// requete a emettre
	strcpy(pucPDUReqTrame,aucReqTrame);

return(usErreur);

}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITEncodePDUWDATE()
//
//    DESCRIPTION :
//		Encode la requete DATE d'écriture
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
USHORT WITEncodePDUWDATE(PDEVIO_SRV_READWRITE psSrvReadWrite, PSZ pszCodeRequest, PUCHAR pucPDUReqTrame)
{
USHORT	usErreur = DEVIO_NOT_SUPPORTED ;

return(usErreur);

}


//----------------------------------------------------------------------------
//    FONCTION :
//       WITEncodePDUWeRESS()
//
//    DESCRIPTION :
//		Encode la requete eRESS d'écriture
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
USHORT WITEncodePDUWeRESS(PDEVIO_SRV_READWRITE psSrvReadWrite, PSZ pszCodeRequest, PUCHAR pucPDUReqTrame)
{
USHORT	usErreur = DEVIO_OK ;
UCHAR	aucReqTrame[LEN_BUFFER_LPDU+1];
USHORT	usInd, i, usConfigCorrecte=0 ;
UCHAR	aucTmp[MAX_PATH];
USHORT usCmpIndex ;
CHAR	achAdresse[DEVIO_LEN_ADDRESS+1];
	
	// construction de la req de trame a emettre
	memset(aucReqTrame,0,LEN_BUFFER_LPDU);

	// Deux possiblilites :
	// soit le lien est dans la valeur de la donnee d'adresse NUM_RESS (solution 1)
	// ou directement dans l'adresse de la donnee (solution 2)
	// Exemple Adresse donnee : NUM_RESS -> Solution 1
	// Exemple Adresse donnee : 01 -> Solution 2

	// eRESS! |SEPARATOR| Numéro de la ressource |SEPARATOR| Var2
	//	avec Var2 = Label1=Valeur1|SEPARATOR|...  Labeln=Valeurn
	strcpy(aucReqTrame,pszCodeRequest);
	aucReqTrame[strlen(aucReqTrame)] = CAR_WRITE;
	aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;

	// recherche si donnee d'adresse NUM_RESS (pour Solution 1)
	if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_eRESS_NUM_RESS,&usInd))
	{
		sprintf(aucTmp,"%03d", psSrvReadWrite->sObject[usInd].sValue.us);
		strcat(aucReqTrame,aucTmp);
		usConfigCorrecte = 1;

	}
	else
	{
		// existe il une adresse donnee num ress (Solution 2)
		for(i=0; i<=psSrvReadWrite->usNumberOfData-1;i++)
		{
			if (strlen(psSrvReadWrite->sObject[i].aucAddress)<=3)
			{
				strcat(aucReqTrame, psSrvReadWrite->sObject[i].aucAddress);
				usConfigCorrecte ++;
			}

		}
	}
	if(usConfigCorrecte != 1)
	{
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request eRESS!, Num RESSOURCE doesn't exist");
	}
	else
	{
		// on ajoute un separateur
		aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;
		// recherche si donnee d'adresse LABEL
		for (usCmpIndex = 0 ; usCmpIndex<=14 ; usCmpIndex++)
		{
			// on modifie les adresses "label"
			memset(achAdresse,0,DEVIO_LEN_ADDRESS);
			sprintf(achAdresse,"%s%d", WIT_ADR_eRESS_P, usCmpIndex);

			if(WITRechercheAdrDonnees(psSrvReadWrite,achAdresse,&usInd))
			{
				// securite
				if(psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData)
				{
					// on ajoute Index.Pxx
					memset(achAdresse,0,DEVIO_LEN_ADDRESS);
					sprintf(achAdresse,"%s%d", WIT_ADR_eRESS_INDEX_P, usCmpIndex);
					strcat(aucReqTrame, achAdresse);
					// on ajoute un egal
					aucReqTrame[strlen(aucReqTrame)] = CAR_EGAL;
					strcat(aucReqTrame,psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData);

					// on modifie les adresses "valeur"
					memset(achAdresse,0,DEVIO_LEN_ADDRESS);
					sprintf(achAdresse,"%s%d", WIT_ADR_eRESS_VAL, usCmpIndex);

					if(WITRechercheAdrDonnees(psSrvReadWrite,achAdresse,&usInd))
					{
						// securite
						if(psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData)
						{
							// on ajoute un egal
							aucReqTrame[strlen(aucReqTrame)] = CAR_EGAL;
							strcat(aucReqTrame,psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData);
						
						}
						else
						{
							usErreur = DEVIO_BAD_CONFIG;
							DevIOScreenMsg(DEVIO_SCR_RED,"\n Request eRESS!, Buffer for VALUE (%s) doesn't exist", achAdresse);
						}

					}
				
				
				}
				else
				{
					usErreur = DEVIO_BAD_CONFIG;
					DevIOScreenMsg(DEVIO_SCR_RED,"\n Request eRESS!, Buffer for LABEL (%s) doesn't exist", achAdresse);
				}
				// on ajoute un separateur
				aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;
			}
		}
	}

	// on termine par un separateur
//	aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;
	// requete a emettre
	strcpy(pucPDUReqTrame,aucReqTrame);


return(usErreur);

}
//----------------------------------------------------------------------------
//    FONCTION :
//       WITEncodePDUWETAT()
//
//    DESCRIPTION :
//		Encode la requete ETAT d'écriture
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
USHORT WITEncodePDUWETAT(PDEVIO_SRV_READWRITE psSrvReadWrite, PSZ pszCodeRequest, PUCHAR pucPDUReqTrame)
{
USHORT	usErreur = DEVIO_OK ;
UCHAR	aucReqTrame[LEN_BUFFER_LPDU+1];
UCHAR	aucTmp[MAX_PATH];
USHORT	usInd, i, usConfigCorrecte=0;
CHAR	achNumTmp[MAX_PATH];
	
	// construction de la req de trame a emettre
	memset(aucReqTrame,0,LEN_BUFFER_LPDU);

	// Deux possiblilites :
	// soit le lien est dans la valeur de la donnee d'adresse WIT_ADR_NUM_RESSOURCE_ETAT (solution 1)
	// ou directement dans l'adresse de la donnee (solution 2)


	// ETAT!|SEPARATOR|numero Ressource|SEPARATOR|Etat de la Ressource
	strcpy(aucReqTrame,pszCodeRequest);
	aucReqTrame[strlen(aucReqTrame)] = CAR_WRITE;
	aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;

	// recherche si donnee d'adresse NUM_RESSOURCE (pour Solution 1)
	if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_NUM_RESSOURCE_ETAT,&usInd))
	{
		sprintf(aucTmp,"%03d", psSrvReadWrite->sObject[usInd].sValue.us);
		strcat(aucReqTrame,aucTmp);
		usConfigCorrecte = 1;
	}
	else
	{
		// existe il une adresse donnee (Solution 2)
		for(i=0; i<=psSrvReadWrite->usNumberOfData-1;i++)
		{
			if (strlen(psSrvReadWrite->sObject[i].aucAddress)<=3)
			{
				strcat(aucReqTrame, psSrvReadWrite->sObject[i].aucAddress);
				usConfigCorrecte ++;
			}

		}
	}

	if(usConfigCorrecte != 1)
	{
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request ETAT!, Num RESSOURCE doesn't exist");
	}
	else 
	{
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_RESSOURCE_ETAT,&usInd))
		{
			// securite
			if(psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData)
			{
				strcpy(achNumTmp,psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData);
			}
			else
			{
				usErreur = DEVIO_BAD_CONFIG;
				DevIOScreenMsg(DEVIO_SCR_RED,"\n Request ETAT!, buffer RESSOURCE_ETAT doesn't exist");
			}

		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Request ETAT!, RESSOURCE_ETAT Bad configuration");
		}
	}
	if(usErreur == DEVIO_OK)
	{
		aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
		strcat(aucReqTrame, achNumTmp);
		// on termine par un separateur
		aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;
	}
	// requete a emettre
	strcpy(pucPDUReqTrame,aucReqTrame);
		

return(usErreur);

}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITEncodePDUWETATN()
//
//    DESCRIPTION :
//		Encode la requete ETAT d'écriture pour une ressource grace au singlewrite
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
USHORT WITEncodePDUWETATN(PDEVIO_SRV_READWRITE psSrvReadWrite, PSZ pszCodeRequest, PUCHAR pucPDUReqTrame)
{
USHORT	usErreur = DEVIO_OK ;
UCHAR	aucReqTrame[LEN_BUFFER_LPDU+1];
USHORT	y ;
PCHAR	pchTmpAdresse;
BOOL	bConfigOk=FALSE;
UCHAR	achValeur[MAX_PATH+1];


	// construction de la req de trame a emettre
	memset(aucReqTrame,0,LEN_BUFFER_LPDU);

	// Deux possiblilites :
	// soit le lien est dans la valeur de la donnee d'adresse WIT_ADR_NUM_RESSOURCE_ETAT (solution 1)
	// ou directement dans l'adresse de la donnee (solution 2)

	if(	(strncmp(psSrvReadWrite->sObject[0].aucAddress,WIT_ADR_CODE_ETAT,strlen(WIT_ADR_CODE_ETAT))==0)&&
		(psSrvReadWrite->sObject[0].usType == DEVIO_DATA_BOOL)	)
	{
		CHAR chInActif;
		PSZ pszNumAddress;

		pszNumAddress = strchr(psSrvReadWrite->sObject[0].aucAddress,CAR_SLASH);
		if((pszNumAddress+1))
		{
			int iNumaddress= atoi((pszNumAddress+1));
			if(psSrvReadWrite->sObject[0].sValue.b == FALSE)
				chInActif = 'I';
			else
				chInActif = 'A';
			sprintf(aucReqTrame,"ACTIF!%c%03d%c%c%c",
					sDevioIEWit.bySeparator,
					iNumaddress,
					sDevioIEWit.bySeparator,
					chInActif,
					sDevioIEWit.bySeparator);

			// requete a emettre
			strcpy(pucPDUReqTrame,aucReqTrame);
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
		}

		
	}
	else
	{
		// ETAT!|SEPARATOR|numero Ressource|SEPARATOR|Etat de la Ressource
		strcpy(aucReqTrame,pszCodeRequest);
		aucReqTrame[strlen(aucReqTrame)-1] = CAR_WRITE; // on enlève le caractère N
		aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;

		// rechercher le numero de la ressource 
		pchTmpAdresse = psSrvReadWrite->sObject[0].aucAddress;

		for(y=0; y<strlen(psSrvReadWrite->sObject[0].aucAddress) ;y++)
		{
			// si caractere slash +1 -> debut du numero de ressource 
			if(psSrvReadWrite->sObject[0].aucAddress[y] == CAR_SLASH)
			{
				// securite
				if((y+1) < (USHORT)strlen(psSrvReadWrite->sObject[0].aucAddress))
				{
					pchTmpAdresse++;
					bConfigOk=TRUE;
					break;
				}
			}
			else
			{
				pchTmpAdresse++;
			}
		}

		if (bConfigOk)
		{
			strcat(aucReqTrame, pchTmpAdresse);
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;

			// Valeur de la donnee
			usErreur = WITRenseigneValeur(achValeur,&psSrvReadWrite->sObject[0]);
			if(usErreur == DEVIO_OK)
			{
				strcat(aucReqTrame, achValeur);
			}
		
			// on termine par un separateur
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;

			// requete a emettre
			strcpy(pucPDUReqTrame,aucReqTrame);

		}	

		else
		{
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Request ETAT!, Num RESSOURCE doesn't exist");
			usErreur = DEVIO_BAD_CONFIG;
		}
	}		

return(usErreur);

}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITEncodePDUWIDENT()
//
//    DESCRIPTION :
//		Encode la requete IDENT d'écriture
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
USHORT WITEncodePDUWIDENT(PDEVIO_SRV_READWRITE psSrvReadWrite,
							   PSZ pszCodeRequest, PUCHAR pucPDUReqTrame) 
{
USHORT	usErreur = DEVIO_OK ;
UCHAR	aucReqTrame[LEN_BUFFER_LPDU+1];
USHORT	usInd;	
	
	// construction de la req de trame a emettre
	memset(aucReqTrame,0,LEN_BUFFER_LPDU);

	// IDENT!|SEPARATOR|Identite de l'appareil
	// Exemple IDENT! STATION-1
	strcpy(aucReqTrame,pszCodeRequest);
	aucReqTrame[strlen(aucReqTrame)] = CAR_WRITE;
	aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
	// il faut rechercher dans le bloc la donnee d'adresse IDENT_APP
	if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_IDENT_APP,&usInd))
	{
		// securite
		if(psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData)
		{
			strcat(aucReqTrame,psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData);
			// on termine par un separateur
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Request IDENT!, Buffer doesn't exist");
		}
	}
	else
	{
		usErreur = DEVIO_BAD_CONFIG;
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request IDENT!, Data IDENT_APP doesn't exist");
	}
	
	// requete a emettre
	strcpy(pucPDUReqTrame,aucReqTrame);
	

return(usErreur);

}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITEncodePDUWMEMOIRE()
//
//    DESCRIPTION :
//		Encode la requete MEMOIRE d'écriture
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
USHORT WITEncodePDUWMEMOIRE(PDEVIO_SRV_READWRITE psSrvReadWrite, PSZ pszCodeRequest, PUCHAR pucPDUReqTrame)
{
USHORT	usErreur = DEVIO_OK ;
UCHAR	aucReqTrame[LEN_BUFFER_LPDU+1];
	
	// construction de la req de trame a emettre
	memset(aucReqTrame,0,LEN_BUFFER_LPDU);

	// MEMOIRE!|SEPARATOR|Cmde d'enregistrement
	// E : enreg des param
	// L : Lit memoire
	// i : Init de la mem de travail
	// @ : Reset du Clip ou du Force
	// Exemple MEMOIRE! E
	strcpy(aucReqTrame,pszCodeRequest);
	aucReqTrame[strlen(aucReqTrame)] = CAR_WRITE;
	aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
	// securite
	if((psSrvReadWrite->sObject[0].sValue.c == 'E') ||
		(psSrvReadWrite->sObject[0].sValue.c == 'L') ||
		(psSrvReadWrite->sObject[0].sValue.c == 'i') ||
		(psSrvReadWrite->sObject[0].sValue.c == '@') )
	{
		aucReqTrame[strlen(aucReqTrame)] = psSrvReadWrite->sObject[0].sValue.c;
		// on termine par un separateur
		aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;
	}
	else
	{
		usErreur = DEVIO_BAD_PARAMETERS;
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request MEMOIRE!, Bad value");
	}

	// requete a emettre
	strcpy(pucPDUReqTrame,aucReqTrame);

return(usErreur);

}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITEncodePDUWMODEM()
//
//    DESCRIPTION :
//		Encode la requete MODEM d'écriture
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
USHORT WITEncodePDUWMODEM(PDEVIO_SRV_READWRITE psSrvReadWrite, PSZ pszCodeRequest, PUCHAR pucPDUReqTrame)
{
USHORT	usErreur = DEVIO_OK ;
UCHAR	aucReqTrame[LEN_BUFFER_LPDU+1];
USHORT	usInd;	
	
	// construction de la req de trame a emettre
	memset(aucReqTrame,0,LEN_BUFFER_LPDU);

	// MODEM!|SEPARATOR|Cmde du modem
	strcpy(aucReqTrame,pszCodeRequest);
	aucReqTrame[strlen(aucReqTrame)] = CAR_WRITE;
	aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;


	// il faut rechercher dans le bloc la donnee d'adresse MODEM_CMDE
	if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_MODEM_CMDE,&usInd))
	{
		// suivant la valeur de la cmde
		switch(psSrvReadWrite->sObject[usInd].sValue.c)
		{
		// mise en veille du modem et oblige le clip a raccrocher
		case 'V':
			aucReqTrame[strlen(aucReqTrame)] = psSrvReadWrite->sObject[usInd].sValue.c;
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			break;
		// appel d'une direction tel
		case 'A':
			aucReqTrame[strlen(aucReqTrame)] = psSrvReadWrite->sObject[usInd].sValue.c;
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			// il faut rechercher dans le bloc la donnee d'adresse MODEM_TEL
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_MODEM_TEL,&usInd))
			{
				// securite
				if(psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData)
				{
					// ajout du caract T devant le num tel
					aucReqTrame[strlen(aucReqTrame)] = 'T';
					strcat(aucReqTrame, psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData);
					aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
				}
				else
				{
					usErreur = DEVIO_BAD_CONFIG;
					DevIOScreenMsg(DEVIO_SCR_RED,"\n Request MODEM!, Buffer for MODEM_TEL doesn't exist");

				}
			}
			else
			{
				usErreur = DEVIO_BAD_CONFIG;
				DevIOScreenMsg(DEVIO_SCR_RED,"\n Request MODEM!, data MODEM_TEL doesn't exist");
			}

			break;
		// Commande de vitesse ou du num application
		// le champs vitesse est facultatif
		case 'C':
			aucReqTrame[strlen(aucReqTrame)] = psSrvReadWrite->sObject[usInd].sValue.c;
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			// il faut rechercher dans le bloc la donnee d'adresse MODEM_NUM_APPLI
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_MODEM_NUM_APPLI,&usInd))
			{
				// securite
				if(psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData)
				{
					// ajout du num appli
					strcat(aucReqTrame, psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData);
					aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
					// il faut rechercher dans le bloc la donnee d'adresse MODEM_VITESSE(facultatif)
					if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_MODEM_VITESSE,&usInd))
					{
						if((psSrvReadWrite->sObject[usInd].sValue.c == 'R') ||
							(psSrvReadWrite->sObject[usInd].sValue.c == 'A'))
						{
							// ajout du caract de vitesse (A ou R)
							aucReqTrame[strlen(aucReqTrame)] = psSrvReadWrite->sObject[usInd].sValue.c;
							aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;
						}
					}
				}
				else
				{
					usErreur = DEVIO_BAD_CONFIG;
					DevIOScreenMsg(DEVIO_SCR_RED,"\n Request MODEM!, Buffer for MODEM_NUM_APPLI doesn't exist");
				}
			}
			else
			{
				usErreur = DEVIO_BAD_CONFIG;
				DevIOScreenMsg(DEVIO_SCR_RED,"\n Request MODEM!, Data MODEM_NUM_APPLI doesn't exist");
			}

			break;
		default:
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Request MODEM!, Bad value");
			break;
		}
	}
	else
	{
		usErreur = DEVIO_BAD_CONFIG;
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request MODEM!, Data MODEM_CMDE doesn't exist");
	}

	// requete a emettre
	strcpy(pucPDUReqTrame,aucReqTrame);

return(usErreur);

}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITEncodePDUWPAR()
//
//    DESCRIPTION :
//		Encode la requete PAR d'écriture
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
USHORT WITEncodePDUWPAR(PDEVIO_SRV_READWRITE psSrvReadWrite, PSZ pszCodeRequest, PUCHAR pucPDUReqTrame)
{
USHORT	usErreur = DEVIO_OK ;
UCHAR	aucReqTrame[LEN_BUFFER_LPDU+1];
USHORT	usInd;	
UCHAR	aucTmp[MAX_PATH];
	
	// construction de la req de trame a emettre
	memset(aucReqTrame,0,LEN_BUFFER_LPDU);

	// PAR!|SEPARATOR|Adresse du debut de lecture|SEPARATOR|les donnees
	// Exemple PAR! 000A 00124563.......
	strcpy(aucReqTrame,pszCodeRequest);
	aucReqTrame[strlen(aucReqTrame)] = CAR_WRITE;
	aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
	// on recupere l'indice de l'adresse de debut
	if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_DEBUT_PAR,&usInd))
	{
		sprintf(aucTmp,"%4.4X" , psSrvReadWrite->sObject[usInd].sValue.us);
		strcat(aucReqTrame, aucTmp);
		// on recupere l'indice des donnees
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_DONNEES_PAR,&usInd))
		{
			// securite
			if(psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData)
			{
				aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
				strcat(aucReqTrame,psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData);
				// on termine par un separateur
				aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;
			}
			else
			{
				usErreur = DEVIO_BAD_CONFIG;
				DevIOScreenMsg(DEVIO_SCR_RED,"\n Request PAR!, Buffer for ADR_DONNEES_PAR doesn't exist");
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Request PAR!, Data ADR_DONNEES_PAR doesn't exist");
		}

	}
	else
	{
		usErreur = DEVIO_BAD_CONFIG;
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request PAR!, Data ADR_DEBUT doesn't exist");
	}

	// requete a emettre
	strcpy(pucPDUReqTrame,aucReqTrame);

return(usErreur);

}
//----------------------------------------------------------------------------
//    FONCTION :
//       WITEncodePDUWPB()
//
//    DESCRIPTION :
//		Encode la requete PB d'écriture
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
USHORT WITEncodePDUWPB(PDEVIO_SRV_READWRITE psSrvReadWrite, PSZ pszCodeRequest, PUCHAR pucPDUReqTrame)
{
USHORT	usErreur = DEVIO_OK ;
UCHAR	aucReqTrame[LEN_BUFFER_LPDU+1];
USHORT	usInd, usConfigCorrecte=0;	
UCHAR	aucTmp[MAX_PATH];
UCHAR	aucNumBoucle[MAX_PATH];
INT i ;
	
	// construction de la req de trame a emettre
	memset(aucReqTrame,0,LEN_BUFFER_LPDU);

	// PB!|SEPARATOR|numero de la boucle de planing horaire|SEPARATOR|var cmde|SEPARATOR|Infos....
	// avec infos
	//				|SEPARATOR|hhmm : début de boucle en heure minute pour J1 (lundi)
	//				|SEPARATOR|hhmm : fin de boucle en heure minute pour J1 (lundi)
	//				idem pour autre jour (debut et fin)
	strcpy(aucReqTrame,pszCodeRequest);
	aucReqTrame[strlen(aucReqTrame)] = CAR_WRITE;
	aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;

	// recherche donnee d'adresse PB_NUM num de boucle de 1 à 4 (pour Solution 1)
	if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_NUM,&usInd))
	{
		sprintf(aucNumBoucle,"%03d", psSrvReadWrite->sObject[usInd].sValue.us);
		strcat(aucReqTrame,aucNumBoucle);
		usConfigCorrecte = 1;
	}
	else
	{
		// // existe il une adresse donnee num  de boucle (Solution 2)
		for(i=0; i<=psSrvReadWrite->usNumberOfData-1;i++)
		{
			if (strlen(psSrvReadWrite->sObject[i].aucAddress)<=2)
			{
				strcat(aucReqTrame, psSrvReadWrite->sObject[i].aucAddress);
				usConfigCorrecte ++;
			}

		}
	}

	if(usConfigCorrecte != 1)
	{
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request PB!, Num BOUCLE doesn't exist");
	}
	else
	{

		// on ajoute un separateur
		aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;

		// on recupere l'indice de la var de cmde
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_VAR,&usInd))
		{
			// securite
			if(psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData)
			{
				strcat(aucReqTrame,psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData);

			}
			else
			{
				usErreur = DEVIO_BAD_CONFIG;
				DevIOScreenMsg(DEVIO_SCR_RED,"\n Request PB!, Buffer for PB_VAR doesn't exist");
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Request PB!, Data PB_VAR doesn't exist");
		}
	}

	if(usErreur == DEVIO_OK)
	{
		// recup les infos (debut et fin de boucle du lundi au dimanche + 2 exceptions)

		// recherche donnee WIT_ADR_PB_LUNDI_DEB_H
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_LUNDI_DEB_H,&usInd))
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			strcat(aucReqTrame,"99"); // par défaut 99
		}
		// recherche donnee WIT_ADR_PB_LUNDI_DEB_M
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_LUNDI_DEB_M,&usInd))
		{
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			strcat(aucReqTrame,"99");
		}

		// recherche donnee WIT_ADR_PB_LUNDI_FIN_H
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_LUNDI_FIN_H,&usInd))
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			strcat(aucReqTrame,"99");
		}
		// recherche donnee WIT_ADR_PB_LUNDI_FIN_M
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_LUNDI_FIN_M,&usInd))
		{
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			strcat(aucReqTrame,"99");
		}
		// recherche donnee WIT_ADR_PB_MARDI_DEB_H
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_MARDI_DEB_H,&usInd))
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			strcat(aucReqTrame,"99");
		}
		// recherche donnee WIT_ADR_PB_MARDI_DEB_M
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_MARDI_DEB_M,&usInd))
		{
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			strcat(aucReqTrame,"99");
		}
		// recherche donnee WIT_ADR_PB_MARDI_FIN_H
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_MARDI_FIN_H,&usInd))
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			strcat(aucReqTrame,"99");
		}
		// recherche donnee WIT_ADR_PB_MARDI_FIN_M
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_MARDI_FIN_M,&usInd))
		{
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			strcat(aucReqTrame,"99");
		}
		// recherche donnee WIT_ADR_PB_MERCREDI_DEB_H
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_MERCREDI_DEB_H,&usInd))
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			strcat(aucReqTrame,"99");
		}
		// recherche donnee WIT_ADR_PB_MERCREDI_DEB_M
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_MERCREDI_DEB_M,&usInd))
		{
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			strcat(aucReqTrame,"99");
		}
		// recherche donnee WIT_ADR_PB_MERCREDI_FIN_H
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_MERCREDI_FIN_H,&usInd))
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			strcat(aucReqTrame,"99");
		}
		// recherche donnee WIT_ADR_PB_MERCREDI_FIN_M
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_MERCREDI_FIN_M,&usInd))
		{
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			strcat(aucReqTrame,"99");
		}
		// recherche donnee WIT_ADR_PB_JEUDI_DEB_H
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_JEUDI_DEB_H,&usInd))
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			strcat(aucReqTrame,"99");
		}
		// recherche donnee WIT_ADR_PB_JEUDI_DEB_M
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_JEUDI_DEB_M,&usInd))
		{
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			strcat(aucReqTrame,"99");
		}
		// recherche donnee WIT_ADR_PB_JEUDI_FIN_H
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_JEUDI_FIN_H,&usInd))
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			strcat(aucReqTrame,"99");
		}
		// recherche donnee WIT_ADR_PB_JEUDI_FIN_M
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_JEUDI_FIN_M,&usInd))
		{
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			strcat(aucReqTrame,"99");
		}
		// recherche donnee WIT_ADR_PB_VENDREDI_DEB_H
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_VENDREDI_DEB_H,&usInd))
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			strcat(aucReqTrame,"99");
		}
		// recherche donnee WIT_ADR_PB_VENDREDI_DEB_M
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_VENDREDI_DEB_M,&usInd))
		{
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			strcat(aucReqTrame,"99");
		}
		// recherche donnee WIT_ADR_PB_VENDREDI_FIN_H
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_VENDREDI_FIN_H,&usInd))
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			strcat(aucReqTrame,"99");
		}
		// recherche donnee WIT_ADR_PB_VENDREDI_FIN_M
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_VENDREDI_FIN_M,&usInd))
		{
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			strcat(aucReqTrame,"99");
		}
		// recherche donnee WIT_ADR_PB_SAMEDI_DEB_H
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_SAMEDI_DEB_H,&usInd))
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			strcat(aucReqTrame,"99");
		}
		// recherche donnee WIT_ADR_PB_SAMEDI_DEB_M
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_SAMEDI_DEB_M,&usInd))
		{
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			strcat(aucReqTrame,"99");
		}
		// recherche donnee WIT_ADR_PB_SAMEDI_FIN_H
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_SAMEDI_FIN_H,&usInd))
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			strcat(aucReqTrame,"99");
		}
		// recherche donnee WIT_ADR_PB_SAMEDI_FIN_M
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_SAMEDI_FIN_M,&usInd))
		{
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			strcat(aucReqTrame,"99");
		}
		// recherche donnee WIT_ADR_PB_DIMANCHE_DEB_H
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_DIMANCHE_DEB_H,&usInd))
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			strcat(aucReqTrame,"99");
		}
		// recherche donnee WIT_ADR_PB_DIMANCHE_DEB_M
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_DIMANCHE_DEB_M,&usInd))
		{
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			strcat(aucReqTrame,"99");
		}
		// recherche donnee WIT_ADR_PB_DIMANCHE_FIN_H
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_DIMANCHE_FIN_H,&usInd))
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			strcat(aucReqTrame,"99");
		}
		// recherche donnee WIT_ADR_PB_DIMANCHE_FIN_M
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_DIMANCHE_FIN_M,&usInd))
		{
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			strcat(aucReqTrame,"99");
		}
		// recherche donnee WIT_ADR_PB_EXCEPTION1_DEB_H
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_EXCEPTION1_DEB_H,&usInd))
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			strcat(aucReqTrame,"99");
		}
		// recherche donnee WIT_ADR_PB_EXCEPTION1_DEB_M
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_EXCEPTION1_DEB_M,&usInd))
		{
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			strcat(aucReqTrame,"99");
		}
		// recherche donnee WIT_ADR_PB_EXCEPTION1_FIN_H
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_EXCEPTION1_FIN_H,&usInd))
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			strcat(aucReqTrame,"99");
		}
		// recherche donnee WIT_ADR_PB_EXCEPTION1_FIN_M
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_EXCEPTION1_FIN_M,&usInd))
		{
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			strcat(aucReqTrame,"99");
		}
		// recherche donnee WIT_ADR_PB_EXCEPTION2_DEB_H
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_EXCEPTION2_DEB_H,&usInd))
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			strcat(aucReqTrame,"99");
		}
		// recherche donnee WIT_ADR_PB_EXCEPTION2_DEB_M
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_EXCEPTION2_DEB_M,&usInd))
		{
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			strcat(aucReqTrame,"99");
		}
		// recherche donnee WIT_ADR_PB_EXCEPTION2_FIN_H
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_EXCEPTION2_FIN_H,&usInd))
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			strcat(aucReqTrame,"99");
		}
		// recherche donnee WIT_ADR_PB_EXCEPTION2_FIN_M
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_EXCEPTION2_FIN_M,&usInd))
		{
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			strcat(aucReqTrame,"99");
		}

	}
	
	// on termine par un separateur
	aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;

	// requete a emettre
	strcpy(pucPDUReqTrame,aucReqTrame);

return(usErreur);

}
//----------------------------------------------------------------------------
//    FONCTION :
//       WITEncodePDUWPE()
//
//    DESCRIPTION :
//		Encode la requete PE d'écriture
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
USHORT WITEncodePDUWPE(PDEVIO_SRV_READWRITE psSrvReadWrite, PSZ pszCodeRequest, PUCHAR pucPDUReqTrame)
{
USHORT	usErreur = DEVIO_OK ;
UCHAR	aucReqTrame[LEN_BUFFER_LPDU+1];
USHORT	usInd, usConfigCorrecte = 0;	
UCHAR	aucTmp[MAX_PATH];
UCHAR	aucNumException[MAX_PATH];
INT i ;
	
	// construction de la req de trame a emettre
	memset(aucReqTrame,0,LEN_BUFFER_LPDU);

	// PE!|SEPARATOR|numero de la liste d'exception|SEPARATOR|Date1|SEPARATOR|Jour1 ...
	//	avec
	//				 Date 1 => Date de début d'exception 1 (jjmm)
	//				 Jour1 => Nbre de jours de l'exception (1 à 127)
	//				IDEM AUTRE exception
	strcpy(aucReqTrame,pszCodeRequest);
	aucReqTrame[strlen(aucReqTrame)] = CAR_WRITE;
	aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;

	// recherche donnee d'adresse PE_NUM numero de la liste d'exception (1 à 2)
	if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_NUM,&usInd))
	{
		sprintf(aucNumException,"%03d", psSrvReadWrite->sObject[usInd].sValue.us);
		strcat(aucReqTrame,aucNumException);
		usConfigCorrecte = 1;
	}
	else
	{
		// // existe il une adresse donnee num exception (Solution 2)
		for(i=0; i<=psSrvReadWrite->usNumberOfData-1;i++)
		{
			if (strlen(psSrvReadWrite->sObject[i].aucAddress)<=2)
			{
				strcat(aucReqTrame, psSrvReadWrite->sObject[i].aucAddress);
				usConfigCorrecte ++;
			}

		}
	}

	if(usConfigCorrecte != 1)
	{
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request PE!, Data NUM EXCEPTION doesn't exist");
	}
	else
	{

		// recherche donnee WIT_ADR_PE_DATE1_J
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE1_J,&usInd))
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			strcat(aucReqTrame,"00");
		}
		// recherche donnee WIT_ADR_PE_DATE1_M
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE1_M,&usInd))
		{
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			strcat(aucReqTrame,"00");
		}

		// recherche donnee WIT_ADR_PE_JOUR1
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_JOUR1,&usInd))
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			sprintf(aucTmp,"%03d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			strcat(aucReqTrame,"000");
		}

		// recherche donnee WIT_ADR_PE_DATE2_J
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE2_J,&usInd))
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			strcat(aucReqTrame,"00");
		}
		// recherche donnee WIT_ADR_PE_DATE2_M
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE2_M,&usInd))
		{
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			strcat(aucReqTrame,"00");
		}

		// recherche donnee WIT_ADR_PE_JOUR2
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_JOUR2,&usInd))
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			sprintf(aucTmp,"%03d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			strcat(aucReqTrame,"000");
		}
		// recherche donnee WIT_ADR_PE_DATE3_J
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE3_J,&usInd))
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			strcat(aucReqTrame,"00");
		}
		// recherche donnee WIT_ADR_PE_DATE3_M
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE3_M,&usInd))
		{
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			strcat(aucReqTrame,"00");
		}
		// recherche donnee WIT_ADR_PE_JOUR3
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_JOUR3,&usInd))
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			sprintf(aucTmp,"%03d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			strcat(aucReqTrame,"000");
		}
		// recherche donnee WIT_ADR_PE_DATE4_J
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE4_J,&usInd))
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			strcat(aucReqTrame,"00");
		}
		// recherche donnee WIT_ADR_PE_DATE4_M
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE4_M,&usInd))
		{
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			strcat(aucReqTrame,"00");
		}
		// recherche donnee WIT_ADR_PE_JOUR4
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_JOUR4,&usInd))
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			sprintf(aucTmp,"%03d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			strcat(aucReqTrame,"000");
		}
		// recherche donnee WIT_ADR_PE_DATE5_J
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE5_J,&usInd))
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			strcat(aucReqTrame,"00");
		}
		// recherche donnee WIT_ADR_PE_DATE5_M
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE5_M,&usInd))
		{
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			strcat(aucReqTrame,"00");
		}
		// recherche donnee WIT_ADR_PE_JOUR5
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_JOUR5,&usInd))
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			sprintf(aucTmp,"%03d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			strcat(aucReqTrame,"000");
		}
		// recherche donnee WIT_ADR_PE_DATE6_J
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE6_J,&usInd))
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			strcat(aucReqTrame,"00");
		}
		// recherche donnee WIT_ADR_PE_DATE6_M
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE6_M,&usInd))
		{
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			strcat(aucReqTrame,"00");
		}
		// recherche donnee WIT_ADR_PE_JOUR6
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_JOUR6,&usInd))
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			sprintf(aucTmp,"%03d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			strcat(aucReqTrame,"000");
		}
		// recherche donnee WIT_ADR_PE_DATE7_J
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE7_J,&usInd))
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			strcat(aucReqTrame,"00");
		}
		// recherche donnee WIT_ADR_PE_DATE7_M
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE7_M,&usInd))
		{
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			strcat(aucReqTrame,"00");
		}
		// recherche donnee WIT_ADR_PE_JOUR7
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_JOUR7,&usInd))
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			sprintf(aucTmp,"%03d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			strcat(aucReqTrame,"000");
		}
		// recherche donnee WIT_ADR_PE_DATE8_J
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE8_J,&usInd))
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			strcat(aucReqTrame,"00");
		}
		// recherche donnee WIT_ADR_PE_DATE8_M
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE8_M,&usInd))
		{
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			strcat(aucReqTrame,"00");
		}
		// recherche donnee WIT_ADR_PE_JOUR8
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_JOUR8,&usInd))
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			sprintf(aucTmp,"%03d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			strcat(aucReqTrame,"000");
		}
		// recherche donnee WIT_ADR_PE_DATE9_J
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE9_J,&usInd))
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			strcat(aucReqTrame,"00");
		}
		// recherche donnee WIT_ADR_PE_DATE9_M
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE9_M,&usInd))
		{
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			strcat(aucReqTrame,"00");
		}
		// recherche donnee WIT_ADR_PE_JOUR9
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_JOUR9,&usInd))
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			sprintf(aucTmp,"%03d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			strcat(aucReqTrame,"000");
		}
		// recherche donnee WIT_ADR_PE_DATE10_J
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE10_J,&usInd))
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			strcat(aucReqTrame,"00");
		}
		// recherche donnee WIT_ADR_PE_DATE10_M
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE10_M,&usInd))
		{
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			strcat(aucReqTrame,"00");
		}
		// recherche donnee WIT_ADR_PE_JOUR10
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_JOUR10,&usInd))
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			sprintf(aucTmp,"%03d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			strcat(aucReqTrame,"000");
		}
		// recherche donnee WIT_ADR_PE_DATE11_J
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE11_J,&usInd))
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			strcat(aucReqTrame,"00");
		}
		// recherche donnee WIT_ADR_PE_DATE11_M
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE11_M,&usInd))
		{
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			strcat(aucReqTrame,"00");
		}
		// recherche donnee WIT_ADR_PE_JOUR11
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_JOUR11,&usInd))
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			sprintf(aucTmp,"%03d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			strcat(aucReqTrame,"000");
		}
		// recherche donnee WIT_ADR_PE_DATE12_J
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE12_J,&usInd))
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			strcat(aucReqTrame,"00");
		}
		// recherche donnee WIT_ADR_PE_DATE12_M
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE12_M,&usInd))
		{
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			strcat(aucReqTrame,"00");
		}
		// recherche donnee WIT_ADR_PE_JOUR12
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_JOUR12,&usInd))
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			sprintf(aucTmp,"%03d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			strcat(aucReqTrame,"000");
		}
		// recherche donnee WIT_ADR_PE_DATE13_J
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE13_J,&usInd))
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			strcat(aucReqTrame,"00");
		}
		// recherche donnee WIT_ADR_PE_DATE13_M
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE13_M,&usInd))
		{
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			strcat(aucReqTrame,"00");
		}
		// recherche donnee WIT_ADR_PE_JOUR13
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_JOUR13,&usInd))
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			sprintf(aucTmp,"%03d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			strcat(aucReqTrame,"000");
		}
		// recherche donnee WIT_ADR_PE_DATE14_J
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE14_J,&usInd))
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			strcat(aucReqTrame,"00");
		}
		// recherche donnee WIT_ADR_PE_DATE14_M
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE14_M,&usInd))
		{
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			strcat(aucReqTrame,"00");
		}
		// recherche donnee WIT_ADR_PE_JOUR14
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_JOUR14,&usInd))
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			sprintf(aucTmp,"%03d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			strcat(aucReqTrame,"000");
		}
		// recherche donnee WIT_ADR_PE_DATE15_J
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE15_J,&usInd))
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			strcat(aucReqTrame,"00");
		}
		// recherche donnee WIT_ADR_PE_DATE15_M
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE15_M,&usInd))
		{
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			strcat(aucReqTrame,"00");
		}
		// recherche donnee WIT_ADR_PE_JOUR15
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_JOUR15,&usInd))
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			sprintf(aucTmp,"%03d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			strcat(aucReqTrame,"000");
		}
		// recherche donnee WIT_ADR_PE_DATE16_J
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE16_J,&usInd))
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			strcat(aucReqTrame,"00");
		}
		// recherche donnee WIT_ADR_PE_DATE16_M
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE16_M,&usInd))
		{
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			strcat(aucReqTrame,"00");
		}
		// recherche donnee WIT_ADR_PE_JOUR16
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_JOUR16,&usInd))
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			sprintf(aucTmp,"%03d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			strcat(aucReqTrame,"000");
		}
		// recherche donnee WIT_ADR_PE_DATE17_J
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE17_J,&usInd))
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			strcat(aucReqTrame,"00");
		}
		// recherche donnee WIT_ADR_PE_DATE17_M
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE17_M,&usInd))
		{
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			strcat(aucReqTrame,"00");
		}
		// recherche donnee WIT_ADR_PE_JOUR17
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_JOUR17,&usInd))
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			sprintf(aucTmp,"%03d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			strcat(aucReqTrame,"000");
		}
		// recherche donnee WIT_ADR_PE_DATE18_J
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE18_J,&usInd))
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			strcat(aucReqTrame,"00");
		}
		// recherche donnee WIT_ADR_PE_DATE18_M
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE18_M,&usInd))
		{
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			strcat(aucReqTrame,"00");
		}
		// recherche donnee WIT_ADR_PE_JOUR18
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_JOUR18,&usInd))
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			sprintf(aucTmp,"%03d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			strcat(aucReqTrame,"000");
		}
		// recherche donnee WIT_ADR_PE_DATE19_J
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE19_J,&usInd))
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			strcat(aucReqTrame,"00");
		}
		// recherche donnee WIT_ADR_PE_DATE19_M
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE19_M,&usInd))
		{
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			strcat(aucReqTrame,"00");
		}
		// recherche donnee WIT_ADR_PE_JOUR19
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_JOUR19,&usInd))
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			sprintf(aucTmp,"%03d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			strcat(aucReqTrame,"000");
		}
		// recherche donnee WIT_ADR_PE_DATE20_J
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE20_J,&usInd))
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			strcat(aucReqTrame,"00");
		}
		// recherche donnee WIT_ADR_PE_DATE20_M
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE20_M,&usInd))
		{
			sprintf(aucTmp,"%02d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			strcat(aucReqTrame,"00");
		}
		// recherche donnee WIT_ADR_PE_JOUR20
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_JOUR20,&usInd))
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			sprintf(aucTmp,"%03d", psSrvReadWrite->sObject[usInd].sValue.us);
			strcat(aucReqTrame, aucTmp);
		}
		else
		{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
			strcat(aucReqTrame,"000");
		}
	}
	
	// on termine par un separateur
	aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;

	// requete a emettre
	strcpy(pucPDUReqTrame,aucReqTrame);

return(usErreur);

}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITEncodePDUWTEL()
//
//    DESCRIPTION :
//		Encode la requete TEL d'écriture
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
USHORT WITEncodePDUWTEL(PDEVIO_SRV_READWRITE psSrvReadWrite, PSZ pszCodeRequest, PUCHAR pucPDUReqTrame)
{
USHORT	usErreur = DEVIO_OK ;
UCHAR	aucReqTrame[LEN_BUFFER_LPDU+1];
UCHAR	aucDirection[LEN_BUFFER_LPDU+1];
UCHAR	aucReqPager[LEN_BUFFER_LPDU+1];
UCHAR	aucCode[LEN_BUFFER_LPDU+1];
UCHAR	aucMode[LEN_BUFFER_LPDU+1];
USHORT	usInd1,usInd2,usInd3,usInd4,usInd5,usInd6,usInd7,usInd8 ;
USHORT	usInd10, usInd11,usInd12,usInd13,usInd14,usInd15,usInd16,usInd17;
USHORT	usInd20, usInd21,usInd22,usInd23,usInd24,usInd25,usInd26,usInd27;
INT i ;
BOOL	bPageur = FALSE;
USHORT	usConfigCorrecte=0;
	

	// construction de la req de trame a emettre
	memset(aucReqTrame,0,LEN_BUFFER_LPDU);
	memset(aucDirection,0,LEN_BUFFER_LPDU);
	memset(aucReqPager,0,LEN_BUFFER_LPDU);
	memset(aucCode,0,LEN_BUFFER_LPDU);
	memset(aucMode,0,LEN_BUFFER_LPDU);

	// Deux possiblilites :
	// soit le lien est dans la valeur de la donnee d'adresse NUM_DIRECTION_TEL (solution 1)
	// ou directement dans l'adresse de la donnee (solution 2)

	// TEL!|SEPARATOR|NUM_DIRECTION|SEPARATOR|TEMPO|SEPARATOR|NB_REPETITION|SEPARATOR|MODEM|SEPARATOR|APPLI|SEPARATOR|CODE|SEPARATOR|MODE|SEPARATOR|

	strcpy(aucReqTrame,pszCodeRequest);
	aucReqTrame[strlen(aucReqTrame)] = CAR_WRITE;
	aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;

	// recherche si donnee d'adresse NUM_DIRECTION_TEL (pour Solution 1)
	if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_NUM_DIRECTION_TEL,&usInd1))
	{
		sprintf(aucDirection,"%01d", psSrvReadWrite->sObject[usInd1].sValue.us);
		strcat(aucReqTrame,aucDirection);
		usConfigCorrecte = 1;
	}
	else
	{
		// // existe il une adresse donnee num   (Solution 2)
		for(i=0; i<=psSrvReadWrite->usNumberOfData-1;i++)
		{
			if (strlen(psSrvReadWrite->sObject[i].aucAddress)<=1)
			{
				strcat(aucReqTrame, psSrvReadWrite->sObject[i].aucAddress);
				usConfigCorrecte ++;
			}

		}
	}

	if(usConfigCorrecte != 1)
	{
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request TEL!, Num DIRECTION doesn't exist");
	}
	else
	{

		// on ajoute un separateur
		aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;

		// on recupere l'indice de la donnee d'adresse NUM_TEL
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_NUM_TEL,&usInd2))
		{
			// on recupere l'indice de la donnee d'adresse TEMPO_TEL
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_TEMPO_TEL,&usInd3))
			{
				// on recupere l'indice de la donnee d'adresse NB_REPETITION_TEL
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_NB_REPETITION_TEL,&usInd4))
				{
					// on recupere l'indice de la donnee d'adresse MODEM_TYPE_MODULATION
					if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_MODEM_TYPE_MODULATION,&usInd5))
					{
						// on recupere l'indice de la donnee d'adresse APPLI_TEL
						if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_APPLI_TEL,&usInd6))
						{
							if(psSrvReadWrite->sObject[usInd6].sValue.us == 15)
							{
								bPageur = TRUE;
								sprintf(aucReqPager,"%s%c%lu%c%u%c%u%c%u%c",
													(char*)psSrvReadWrite->sObject[usInd2].sValue.sBuffer.pvData,
													sDevioIEWit.bySeparator,
													psSrvReadWrite->sObject[usInd3].sValue.ul,
													sDevioIEWit.bySeparator,
													psSrvReadWrite->sObject[usInd4].sValue.us,
													sDevioIEWit.bySeparator,
													psSrvReadWrite->sObject[usInd5].sValue.us,
													sDevioIEWit.bySeparator,
													psSrvReadWrite->sObject[usInd6].sValue.us,
													sDevioIEWit.bySeparator);
							}
							else
							{
								sprintf(aucReqPager,"%s%c%lu%c%u%c%u%c%u%c%c%c%c%c%c%c%c%c%c%c",
													(char*)psSrvReadWrite->sObject[usInd2].sValue.sBuffer.pvData,
													sDevioIEWit.bySeparator,
													psSrvReadWrite->sObject[usInd3].sValue.ul,
													sDevioIEWit.bySeparator,
													psSrvReadWrite->sObject[usInd4].sValue.us,
													sDevioIEWit.bySeparator,
													psSrvReadWrite->sObject[usInd5].sValue.us,
													sDevioIEWit.bySeparator,
													psSrvReadWrite->sObject[usInd6].sValue.us,
													sDevioIEWit.bySeparator,
													sDevioIEWit.bySeparator,
													sDevioIEWit.bySeparator,
													sDevioIEWit.bySeparator,
													sDevioIEWit.bySeparator,
													sDevioIEWit.bySeparator,
													sDevioIEWit.bySeparator,
													sDevioIEWit.bySeparator,
													sDevioIEWit.bySeparator,
													sDevioIEWit.bySeparator,
													sDevioIEWit.bySeparator);

							}
							// on ajoute
							strcat(aucReqTrame,aucReqPager);
							
						}
						else
						{
							usErreur = DEVIO_BAD_CONFIG;
							DevIOScreenMsg(DEVIO_SCR_RED,"\n Request TEL!, Data NUM_APPLICATION doesn't exist");
						}
					}
					else
					{
						usErreur = DEVIO_BAD_CONFIG;
						DevIOScreenMsg(DEVIO_SCR_RED,"\n Request TEL!, Data TYPE_MODULATION doesn't exist");
					}

				}
				else
				{
					usErreur = DEVIO_BAD_CONFIG;
					DevIOScreenMsg(DEVIO_SCR_RED,"\n Request TEL!, Data NB_REPETITION_TEL doesn't exist");
				}

			}
			else
			{
				usErreur = DEVIO_BAD_CONFIG;
				DevIOScreenMsg(DEVIO_SCR_RED,"\n Request TEL!, Data TEMPO_TEL doesn't exist");
			}

		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Request TEL!, Data NUM_TEL doesn't exist");
		}
	}
	if ((usErreur == DEVIO_OK) && (bPageur))
	{

		// on recupere l'indice de la donnee d'adresse PAGER_TEL
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PAGER_TEL,&usInd7))
		{
			// on recupere l'indice de la donnee d'adresse PWD_TEL
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PWD_TEL,&usInd8))
			{

				// securite
				if(psSrvReadWrite->sObject[usInd8].sValue.sBuffer.pvData)
				{

					// on recupere l'indice de la donnee d'adresse CODE0_TEL
					if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_CODE0_TEL,&usInd10))
					{
						usConfigCorrecte=1;
						// securite
						if(psSrvReadWrite->sObject[usInd10].sValue.sBuffer.pvData)
						{
							sprintf(aucCode,"%u%c%s%c%s%c",
											psSrvReadWrite->sObject[usInd7].sValue.us,
											sDevioIEWit.bySeparator,
											(char*)psSrvReadWrite->sObject[usInd8].sValue.sBuffer.pvData,
											sDevioIEWit.bySeparator,
											(char*)psSrvReadWrite->sObject[usInd10].sValue.sBuffer.pvData,
											sDevioIEWit.bySeparator);

						}
						else
						{
							usErreur = DEVIO_BAD_CONFIG;
							DevIOScreenMsg(DEVIO_SCR_RED,"\n Request TEL!, Buffer for CODE0_TEL doesn't exist");
						}

					}
					else
					{
						sprintf(aucCode,"%u%c%s%c%c",
											psSrvReadWrite->sObject[usInd7].sValue.us,
											sDevioIEWit.bySeparator,
											(char*)psSrvReadWrite->sObject[usInd8].sValue.sBuffer.pvData,
											sDevioIEWit.bySeparator,
											sDevioIEWit.bySeparator);
					}
					// on ajoute pour les codes
					strcat(aucReqTrame,aucCode);
					memset(aucCode,0,LEN_BUFFER_LPDU);

				}
				else
				{
					usErreur = DEVIO_BAD_CONFIG;
					DevIOScreenMsg(DEVIO_SCR_RED,"\n Request TEL!, Buffer for PASSWORD_TEL doesn't exist");
				}

				// on recupere l'indice de la donnee d'adresse CODE1_TEL
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_CODE1_TEL,&usInd11))
				{
					usConfigCorrecte=1;
					// securite
					if(psSrvReadWrite->sObject[usInd11].sValue.sBuffer.pvData)
					{
						sprintf(aucCode,"%s%c",
										(char*)psSrvReadWrite->sObject[usInd11].sValue.sBuffer.pvData,
										sDevioIEWit.bySeparator);

					}
					else
					{
						usErreur = DEVIO_BAD_CONFIG;
						DevIOScreenMsg(DEVIO_SCR_RED,"\n Request TEL!, Buffer for CODE1_TEL doesn't exist");
					}

				}
				else
				{
					sprintf(aucCode,"%c",
										sDevioIEWit.bySeparator);
				}
				// on ajoute pour les codes
				strcat(aucReqTrame,aucCode);
				memset(aucCode,0,LEN_BUFFER_LPDU);

				// on recupere l'indice de la donnee d'adresse CODE2_TEL
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_CODE2_TEL,&usInd12))
				{
					usConfigCorrecte=1;
					// securite
					if(psSrvReadWrite->sObject[usInd10].sValue.sBuffer.pvData)
					{
						sprintf(aucCode,"%s%c",
										(char*)psSrvReadWrite->sObject[usInd12].sValue.sBuffer.pvData,
										sDevioIEWit.bySeparator);

					}
					else
					{
						usErreur = DEVIO_BAD_CONFIG;
						DevIOScreenMsg(DEVIO_SCR_RED,"\n Request TEL!, Buffer for CODE2_TEL doesn't exist");
					}

				}
				else
				{
					sprintf(aucCode,"%c",
										sDevioIEWit.bySeparator);
				}
				// on ajoute pour les codes
				strcat(aucReqTrame,aucCode);
				memset(aucCode,0,LEN_BUFFER_LPDU);

				// on recupere l'indice de la donnee d'adresse CODE3_TEL
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_CODE3_TEL,&usInd13))
				{
					usConfigCorrecte=1;
					// securite
					if(psSrvReadWrite->sObject[usInd13].sValue.sBuffer.pvData)
					{
						sprintf(aucCode,"%s%c",
										(char*)psSrvReadWrite->sObject[usInd13].sValue.sBuffer.pvData,
										sDevioIEWit.bySeparator);

					}
					else
					{
						usErreur = DEVIO_BAD_CONFIG;
						DevIOScreenMsg(DEVIO_SCR_RED,"\n Request TEL!, Buffer for CODE3_TEL doesn't exist");
					}

				}
				else
				{
					sprintf(aucCode,"%c",
										sDevioIEWit.bySeparator);
				}
				// on ajoute pour les codes
				strcat(aucReqTrame,aucCode);
				memset(aucCode,0,LEN_BUFFER_LPDU);

				// on recupere l'indice de la donnee d'adresse CODE4_TEL
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_CODE4_TEL,&usInd14))
				{
					usConfigCorrecte=1;
					// securite
					if(psSrvReadWrite->sObject[usInd14].sValue.sBuffer.pvData)
					{
						sprintf(aucCode,"%s%c",
										(char*)psSrvReadWrite->sObject[usInd14].sValue.sBuffer.pvData,
										sDevioIEWit.bySeparator);

					}
					else
					{
						usErreur = DEVIO_BAD_CONFIG;
						DevIOScreenMsg(DEVIO_SCR_RED,"\n Request TEL!, Buffer for CODE4_TEL doesn't exist");
					}

				}
				else
				{
					sprintf(aucCode,"%c",
										sDevioIEWit.bySeparator);
				}
				// on ajoute pour les codes
				strcat(aucReqTrame,aucCode);
				memset(aucCode,0,LEN_BUFFER_LPDU);

				// on recupere l'indice de la donnee d'adresse CODE5_TEL
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_CODE5_TEL,&usInd15))
				{
					usConfigCorrecte=1;
					// securite
					if(psSrvReadWrite->sObject[usInd15].sValue.sBuffer.pvData)
					{
						sprintf(aucCode,"%s%c",
										(char*)psSrvReadWrite->sObject[usInd15].sValue.sBuffer.pvData,
										sDevioIEWit.bySeparator);

					}
					else
					{
						usErreur = DEVIO_BAD_CONFIG;
						DevIOScreenMsg(DEVIO_SCR_RED,"\n Request TEL!, Buffer for CODE5_TEL doesn't exist");
					}

				}
				else
				{
					sprintf(aucCode,"%c",
										sDevioIEWit.bySeparator);
				}
				// on ajoute pour les codes
				strcat(aucReqTrame,aucCode);
				memset(aucCode,0,LEN_BUFFER_LPDU);

				// on recupere l'indice de la donnee d'adresse CODE6_TEL
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_CODE6_TEL,&usInd16))
				{
					usConfigCorrecte=1;
					// securite
					if(psSrvReadWrite->sObject[usInd16].sValue.sBuffer.pvData)
					{
						sprintf(aucCode,"%s%c",
										(char*)psSrvReadWrite->sObject[usInd16].sValue.sBuffer.pvData,
										sDevioIEWit.bySeparator);

					}
					else
					{
						usErreur = DEVIO_BAD_CONFIG;
						DevIOScreenMsg(DEVIO_SCR_RED,"\n Request TEL!, Buffer for CODE6_TEL doesn't exist");
					}

				}
				else
				{
					sprintf(aucCode,"%c",
										sDevioIEWit.bySeparator);
				}
				// on ajoute pour les codes
				strcat(aucReqTrame,aucCode);
				memset(aucCode,0,LEN_BUFFER_LPDU);

				// on recupere l'indice de la donnee d'adresse CODE7_TEL
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_CODE7_TEL,&usInd17))
				{
					usConfigCorrecte=1;
					// securite
					if(psSrvReadWrite->sObject[usInd17].sValue.sBuffer.pvData)
					{
						sprintf(aucCode,"%s%c",
										(char*)psSrvReadWrite->sObject[usInd17].sValue.sBuffer.pvData,
										sDevioIEWit.bySeparator);

					}
					else
					{
						usErreur = DEVIO_BAD_CONFIG;
						DevIOScreenMsg(DEVIO_SCR_RED,"\n Request TEL!, Buffer for CODE7_TEL doesn't exist");
					}

				}
				else
				{
					sprintf(aucCode,"%c",
										sDevioIEWit.bySeparator);
				}
				// on ajoute pour les codes
				strcat(aucReqTrame,aucCode);
				memset(aucCode,0,LEN_BUFFER_LPDU);

				
				
				if (usConfigCorrecte != 1)
				{
					usErreur = DEVIO_BAD_CONFIG;
					DevIOScreenMsg(DEVIO_SCR_RED,"\n Request TEL!, Data CODE doesn't exist for a class");
				}
				usConfigCorrecte = 0;

			}
			else
			{
				// 
				usErreur = DEVIO_BAD_CONFIG;
				DevIOScreenMsg(DEVIO_SCR_RED,"\n Request TEL!, Data PWD_TEL doesn't exist");
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Request TEL!, Data TYPE PAGER doesn't exist");
		}
	}

	if ((usErreur == DEVIO_OK) && (bPageur))
	{
		// on recupere l'indice de la donnee d'adresse MODE0_TEL
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_MODE0_TEL,&usInd20))
		{
			usConfigCorrecte=1;
			sprintf(aucMode,"%u%c",
								psSrvReadWrite->sObject[usInd20].sValue.us,
								sDevioIEWit.bySeparator);
		}
		else
		{
			sprintf(aucMode,"0%c",
								sDevioIEWit.bySeparator);
		}
		// on ajoute le mode
		strcat(aucReqTrame,aucMode);
		memset(aucMode,0,LEN_BUFFER_LPDU);

		// on recupere l'indice de la donnee d'adresse MODE1_TEL
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_MODE1_TEL,&usInd21))
		{
			usConfigCorrecte=1;
			// securite
			sprintf(aucMode,"%u%c",
								psSrvReadWrite->sObject[usInd21].sValue.us,
								sDevioIEWit.bySeparator);
		}
		else
		{
			sprintf(aucMode,"0%c",
								sDevioIEWit.bySeparator);
		}
		// on ajoute le mode
		strcat(aucReqTrame,aucMode);
		memset(aucMode,0,LEN_BUFFER_LPDU);

		// on recupere l'indice de la donnee d'adresse MODE2_TEL
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_MODE2_TEL,&usInd22))
		{
			usConfigCorrecte=1;
			sprintf(aucMode,"%u%c",
								psSrvReadWrite->sObject[usInd22].sValue.us,
								sDevioIEWit.bySeparator);
		}
		else
		{
			sprintf(aucMode,"0%c",
								sDevioIEWit.bySeparator);
		}
		// on ajoute le mode
		strcat(aucReqTrame,aucMode);
		memset(aucMode,0,LEN_BUFFER_LPDU);

		// on recupere l'indice de la donnee d'adresse MODE3_TEL
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_MODE3_TEL,&usInd23))
		{
			usConfigCorrecte=1;
			sprintf(aucMode,"%u%c",
								psSrvReadWrite->sObject[usInd23].sValue.us,
								sDevioIEWit.bySeparator);
		}
		else
		{
			sprintf(aucMode,"0%c",
								sDevioIEWit.bySeparator);
		}
		// on ajoute le mode
		strcat(aucReqTrame,aucMode);
		memset(aucMode,0,LEN_BUFFER_LPDU);

		// on recupere l'indice de la donnee d'adresse MODE4_TEL
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_MODE4_TEL,&usInd24))
		{
			usConfigCorrecte=1;
			sprintf(aucMode,"%u%c",
								psSrvReadWrite->sObject[usInd24].sValue.us,
								sDevioIEWit.bySeparator);
		}
		else
		{
			sprintf(aucMode,"0%c",
								sDevioIEWit.bySeparator);
		}
		// on ajoute le mode
		strcat(aucReqTrame,aucMode);
		memset(aucMode,0,LEN_BUFFER_LPDU);

		// on recupere l'indice de la donnee d'adresse MODE5_TEL
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_MODE5_TEL,&usInd25))
		{
			usConfigCorrecte=1;
			sprintf(aucMode,"%u%c",
								psSrvReadWrite->sObject[usInd25].sValue.us,
								sDevioIEWit.bySeparator);
		}
		else
		{
			sprintf(aucMode,"0%c",
								sDevioIEWit.bySeparator);
		}
		// on ajoute le mode
		strcat(aucReqTrame,aucMode);
		memset(aucMode,0,LEN_BUFFER_LPDU);

		// on recupere l'indice de la donnee d'adresse MODE6_TEL
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_MODE6_TEL,&usInd26))
		{
			usConfigCorrecte=1;
			sprintf(aucMode,"%u%c",
								psSrvReadWrite->sObject[usInd26].sValue.us,
								sDevioIEWit.bySeparator);
		}
		else
		{
			sprintf(aucMode,"0%c",
								sDevioIEWit.bySeparator);
		}
		// on ajoute le mode
		strcat(aucReqTrame,aucMode);
		memset(aucMode,0,LEN_BUFFER_LPDU);

		// on recupere l'indice de la donnee d'adresse MODE7_TEL
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_MODE7_TEL,&usInd27))
		{
			usConfigCorrecte=1;
			sprintf(aucMode,"%u%c",
								psSrvReadWrite->sObject[usInd27].sValue.us,
								sDevioIEWit.bySeparator);
		}
		else
		{
			sprintf(aucMode,"0%c",
								sDevioIEWit.bySeparator);
		}
		// on ajoute le mode
		strcat(aucReqTrame,aucMode);
		memset(aucMode,0,LEN_BUFFER_LPDU);

		
		
		if (usConfigCorrecte != 1)
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Request TEL!, Data MODE doesn't exist for a class");
		}



	}
	
	// requete a emettre
	strcpy(pucPDUReqTrame,aucReqTrame);

return(usErreur);

}



//----------------------------------------------------------------------------
//    FONCTION :
//       WITEncodePDUWTIME()
//
//    DESCRIPTION :
//		Encode la requete TIME d'écriture
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
USHORT WITEncodePDUWTIME(PDEVIO_SRV_READWRITE psSrvReadWrite, PSZ pszCodeRequest, PUCHAR pucPDUReqTrame)
{
USHORT	usErreur = DEVIO_NOT_SUPPORTED ;

return(usErreur);

}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITEncodePDUWTP()
//
//    DESCRIPTION :
//		traite l'encodage de la requête TP d'écriture
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		USHORT : StatusDevio
//
//----------------------------------------------------------------------------
USHORT WITEncodePDUWTP (PDEVIO_SRV_READWRITE psSrvReadWrite, PSZ pszCodeRequest, PUCHAR pucPDUReqTrame)
{

USHORT usErreur = DEVIO_NOT_SUPPORTED;

return(usErreur);

}
//----------------------------------------------------------------------------
//    FONCTION :
//       WITEncodePDUWTRACE()
//
//    DESCRIPTION :
//		Encode la requete TRACE d'écriture
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
USHORT WITEncodePDUWTRACE(PDEVIO_SRV_READWRITE psSrvReadWrite, PSZ pszCodeRequest, PUCHAR pucPDUReqTrame)
{
USHORT	usErreur = DEVIO_OK ;
UCHAR	aucReqTrame[LEN_BUFFER_LPDU+1];
UCHAR	aucTrameT[LEN_BUFFER_LPDU+1]; 
CHAR	cEtatTrace;
USHORT	usEtatTrace;
USHORT	y;
PCHAR	pchTmpAdresse;
BOOL	bConfigOk=FALSE;
USHORT usInd;
	
	// construction de la req de trame a emettre
	memset(aucReqTrame,0,LEN_BUFFER_LPDU);
	memset(aucTrameT,0,LEN_BUFFER_LPDU);

	// TRACE!|SEPARATOR|Numero de la trace|SEPARATOR|Etat de la trace (M : marche, A : Arret , C : Clear)
	strcpy(aucTrameT,WIT_ADR_TRACE);
	aucTrameT[strlen(aucTrameT)] = CAR_WRITE;
	aucTrameT[strlen(aucTrameT)] = sDevioIEWit.bySeparator ;
		
		
	// sauvegarde du debut de trame
	strcpy(aucReqTrame,aucTrameT);

	// rechercher le numero de la trace 
	pchTmpAdresse = pszCodeRequest;

	for(y=0; y<strlen(pszCodeRequest) ;y++)
	{
		// si caractere slash +1 -> debut du numero de trace 
		if(pszCodeRequest[y] == CAR_SLASH)
		{
			// securite
			if((y+1) < (USHORT)strlen(pszCodeRequest))
			{
				pchTmpAdresse++;
				bConfigOk = TRUE;
				break;
			}
		}
		else
		{
			pchTmpAdresse++;
		}
	}

	if (bConfigOk)
	{
		strcat(aucReqTrame, pchTmpAdresse);
		aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;

		//on recupere l'état de la trace
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_TRACE_ETAT,&usInd))
		{
			
			switch(psSrvReadWrite->sObject[usInd].usType)
			{
			
			case DEVIO_DATA_CHAR :
				cEtatTrace = psSrvReadWrite->sObject[usInd].sValue.c;
				break;
			
			case DEVIO_DATA_UCHAR :
				cEtatTrace = (CHAR)(psSrvReadWrite->sObject[usInd].sValue.uc);
				break;
			
			case DEVIO_DATA_USHORT :
				
				usEtatTrace = psSrvReadWrite->sObject[usInd].sValue.us;
				// M : marche, A : Arret , C : Clear
				if (usEtatTrace == ETAT_TRACE_MARCHE)
				{
					cEtatTrace = CAR_MARCHE;
				}
				else if (usEtatTrace == ETAT_TRACE_ARRET)
				{
					cEtatTrace = CAR_ARRET;
				}
				else if (usEtatTrace == ETAT_TRACE_CLEAR)
				{
					cEtatTrace = CAR_CLEAR;
				}
				else
				{
					usErreur = DEVIO_ILLEGAL;
					DevIOScreenMsg(DEVIO_SCR_RED,"\n Request TRACE!, Bad value for ETAT");

				}
				break;

			default:
				usErreur = DEVIO_BAD_CONFIG ;
				DevIOScreenMsg(DEVIO_SCR_RED,"\n Request TRACE!, Bad format for ETAT");
				break;
			}


		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Request TRACE!, data ETAT doesn't exist");
		}
	}
	else
	{
		usErreur = DEVIO_BAD_CONFIG;
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request TRACE!, Unable to get the trace number");
	}
	
	// si pas d'erreur
	if(usErreur == DEVIO_OK)
	{
		aucReqTrame[strlen(aucReqTrame)] = cEtatTrace;
		// on termine par un separateur
		aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;

	}	

	// requete a emettre
	strcpy(pucPDUReqTrame,aucReqTrame);

return(usErreur);

}
//----------------------------------------------------------------------------
//    FONCTION :
//       WITEncodePDUWVAR()
//
//    DESCRIPTION :
//		Encode la requete VAR d'écriture
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
USHORT WITEncodePDUWVAR(PDEVIO_SRV_READWRITE psSrvReadWrite, PSZ pszCodeRequest, PUCHAR pucPDUReqTrame)
{
USHORT	usErreur = DEVIO_OK ;
UCHAR	aucReqTrame[LEN_BUFFER_LPDU+1];
PWIT_FIELD_RECEIVE psChamps;
USHORT usNbChps;
USHORT	usInd, usInd1, usNbElt;
ULONG	ulMin,ulMax;
CHAR	achTmp[10];
UCHAR	achValeur[MAX_PATH+1];
INT i ;

	
	// construction de la req de trame a emettre
	memset(aucReqTrame,0,LEN_BUFFER_LPDU);

	// VAR! |SEPARATOR| Type et numéro de la variable |SEPARATOR| Valeur 1|SEPARATOR| Valeur 2...

	usNbChps = WITCalculNbChps(pszCodeRequest,CAR_SLASH);

	if(usNbChps > 0)
	{
		// allocation du nb de champs
		psChamps = (PWIT_FIELD_RECEIVE)DevIOMemAlloc((usNbChps) * sizeof(WIT_FIELD_RECEIVE));

		if(psChamps )
		{
			if(RecupereChamps(pszCodeRequest,CAR_SLASH, usNbChps, psChamps))
			{
				// Modif CF 19/12/06 pour prendre en compte 
				// le cas d'une seule donnée dans un bloc
				//if(psSrvReadWrite->usNumberOfData> 1)
				if(strcmp(psSrvReadWrite->aucBlocAddress,CHAINE_VIDE) != 0 ) 
				{
					// VAR en bloc
					if(usNbChps == 2)
					{
						// type sans numero de carte

						// construction de la trame
						strcpy(aucReqTrame,psChamps[0].acField );
						aucReqTrame[strlen(aucReqTrame)] = CAR_WRITE;
						aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
						strcat(aucReqTrame, psChamps[1].acField );

					}
					else if(usNbChps == 3)
					{
						// type : avec numero de carte
						// construction de la trame
						strcpy(aucReqTrame,psChamps[0].acField );
						aucReqTrame[strlen(aucReqTrame)] = CAR_WRITE;
						aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;
						strcat(aucReqTrame, psChamps[1].acField );
						//aucReqTrame[strlen(aucReqTrame)] = CAR_POINT ; // Modif CF 19/12/06
						strcat(aucReqTrame, psChamps[2].acField );
						aucReqTrame[strlen(aucReqTrame)] = CAR_POINT ;

					}
					else
					{
						usErreur = DEVIO_BAD_CONFIG;
						DevIOScreenMsg(DEVIO_SCR_RED,"\n Request VAR!, BLOCK bad configuration, number %u",usNbChps);
					}


					if(usErreur == DEVIO_OK)
					{

						// rechercher Min Max d'un bloc 
						if(SearchMinMaxAddress(psSrvReadWrite, &usInd1, &ulMax, &ulMin))
						{
							// calcul le nb d elements a lire
							usNbElt = (USHORT)(ulMax - ulMin) +1;

							// il faut concatener l'adresse de la premiere donnee
							strcat(aucReqTrame,psSrvReadWrite->sObject[usInd1].aucAddress);

							// pour tous les element lu
							for (i=ulMin;i<(INT)(usNbElt+ulMin) ;i++)
							{
								sprintf(achTmp,"%d",i);
								memset(achValeur,0,MAX_PATH);
								if(WITRechercheAdrDonnees(psSrvReadWrite,achTmp,&usInd))
								{
									// Valeur de la donnee
									usErreur = WITRenseigneValeur(achValeur,&psSrvReadWrite->sObject[usInd]);
									if(usErreur == DEVIO_OK)
									{
										aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;
										strcat(aucReqTrame, achValeur);
									}
								}
								else
								{
									// renseigner une valeur par defaut suivant le type de la premiere 
									// donnee du bloc
									usErreur = WITRenseigneValeurDef(achValeur,&psSrvReadWrite->sObject[0]);
									if(usErreur == DEVIO_OK)
									{
										aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;
										strcat(aucReqTrame, achValeur);
									}
								}
							}
						}
						else
						{
							usErreur = DEVIO_BAD_CONFIG;
							DevIOScreenMsg(DEVIO_SCR_RED,"\n Request VAR!, BLOCK bad configuration");
						}
					}


				}
				else
				{
					// VAR unitaire

					// securite 
					if(usNbChps == 2)
					{
						strcpy(aucReqTrame,psChamps[0].acField );
						aucReqTrame[strlen(aucReqTrame)] = CAR_WRITE;
						aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;

						strcat(aucReqTrame, psChamps[1].acField );
						// Valeur de la donnee
						usErreur = WITRenseigneValeur(achValeur,&psSrvReadWrite->sObject[0]);
						if(usErreur == DEVIO_OK)
						{
							aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;
							strcat(aucReqTrame, achValeur);
						}
					}
					else
					{
						usErreur = DEVIO_BAD_CONFIG;
						DevIOScreenMsg(DEVIO_SCR_RED,"\n Request VAR!, single data bad configuration");
					}
				}

			}
			else
			{
				usErreur = DEVIO_BAD_PARAMETERS;
				DevIOScreenMsg(DEVIO_SCR_RED,"\n Request VAR!, unable to decode address, %s",DevIOStatus2Text(usErreur));
			}
			DevIOMemFree((PCHAR)psChamps);
		}
		else
		{
			usErreur = DEVIO_SYSTEM_ERROR;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Request VAR!, unable to alloc memory %s",DevIOStatus2Text(usErreur));
		}
	}
	else
	{
		usErreur = DEVIO_BAD_PARAMETERS;
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request VAR!, unable to get data, %s",DevIOStatus2Text(usErreur));
	}

	
	// on termine par un separateur
	aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;
	
	// requete a emettre
	strcpy(pucPDUReqTrame,aucReqTrame);
	
return(usErreur);

}
//----------------------------------------------------------------------------
//    FONCTION :
//       WITEncodePDURDatation()
//
//    DESCRIPTION :
//		Encode la requete Datation en lecture
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
USHORT WITEncodePDURDatation(PDEVIO_SRV_TIME psSrvTimeRead, PSZ pszCodeRequest, PUCHAR pucPDUReqTrame)
{
USHORT	usErreur = DEVIO_OK ;
UCHAR	aucReqTrame[LEN_BUFFER_LPDU+1];
	
	// construction de la req de trame a emettre
	memset(aucReqTrame,0,LEN_BUFFER_LPDU);

	// D?
	strcpy(aucReqTrame,pszCodeRequest);
	aucReqTrame[strlen(aucReqTrame)] = CAR_READ;
	aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;

	// requete a emettre
	strcpy(pucPDUReqTrame,aucReqTrame);

return(usErreur);

}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITEncodePDUWDatation()
//
//    DESCRIPTION :
//		Encode la requete Datation en écriture
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
USHORT WITEncodePDUWDatation(PDEVIO_SRV_TIME psSrvTimeWrite, PSZ pszCodeRequest, PUCHAR pucPDUReqTrame)
{
USHORT	usErreur = DEVIO_OK ;
UCHAR	aucReqTrame[LEN_BUFFER_LPDU+1];
	
	// construction de la req de trame a emettre
	memset(aucReqTrame,0,LEN_BUFFER_LPDU);

	// D!|SEPARATOR|XX/XX/XXXX(Date)|SEPARATOR|XX:XX:XX(heure)

	sprintf(aucReqTrame,"%s%c%c%02u/%02u/%02u%c%02u:%02u:%02u",
		pszCodeRequest,
		CAR_WRITE,
		sDevioIEWit.bySeparator,
		psSrvTimeWrite->sDayTime.usDay,
		psSrvTimeWrite->sDayTime.usMonth,
		psSrvTimeWrite->sDayTime.usYear,
		sDevioIEWit.bySeparator,
		psSrvTimeWrite->sDayTime.usHour,
		psSrvTimeWrite->sDayTime.usMinute,
		psSrvTimeWrite->sDayTime.usSecond);

	// on termine par un separateur
	aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;

	// requete a emettre
	strcpy(pucPDUReqTrame,aucReqTrame);

return(usErreur);

}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITEncodePDUHistoJ()
//
//    DESCRIPTION :
//		Encode la requete J pour lecture Histo
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
USHORT WITEncodePDUHistoJ(PDEVIO_SRV_HISTORICAL pReqHisto, PSZ pszCodeRequest, PUCHAR pucPDUReqTrame,PDEVIO_EQUIP_WIT pCtxEq)
{
USHORT	usErreur = DEVIO_OK ;
UCHAR	aucReqTrame[LEN_BUFFER_LPDU+1];
USHORT	usInd;	
	
CHAR	achNbValeur[MAX_PATH];
FILE	*pFic = NULL;
BOOL	bIndexJ = FALSE, bRazDate = FALSE, bConfigOk=FALSE;

//UCHAR   pszRepfileHistoricalJ[MAX_PATH];
//UCHAR   pszRepfileHistoricalJIndex[MAX_PATH];
//INT		iErreur;
USHORT	ustmp=3;

ULONG	ulTimeTLastDate=0;
USHORT usCmpCar;


	// construction de la req de trame a emettre
	memset(aucReqTrame,0,LEN_BUFFER_LPDU);

	// J?|SEPARATOR|Index ou date|SEPARATOR|Groupe|SEPARATOR|Nb evenements
	// Exemple J? 1
	// Exemple J? #001 D1 12
	// le champs "Groupe" n'est pas obligatoire (par def : tous demande)
	// le champs "Nb evenement" n'est pas obligatoire (par def : 1)
	
	aucReqTrame[0] = CAR_J;
	aucReqTrame[strlen(aucReqTrame)] = CAR_READ;
	aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;

	//la donnée "RAZ de la date" existe t elle ??
	if(WITRechercheAdrDonneesHisto(pReqHisto,WIT_ADR_J_RAZ_DATE,&usInd))
	{
		bRazDate= pReqHisto->sObject[usInd].sValue.b;
	}
	else
	{
		bRazDate = 0;
	}
	
	// pour prendre en compte la date des evts ou le dernier index
	if (!bRazDate)
	{
		
	
		if(pCtxEq->bUseIndexJ)
		{
			//si on utilise l'index
			sprintf(&aucReqTrame[strlen(aucReqTrame)],"%s",pCtxEq->aucIndexJ);
		}
		else
		{
			if(strlen(pReqHisto->sHistorical.achIEContext))
			{
				WITHistoReadDateInRequest(pReqHisto,&aucReqTrame[strlen(aucReqTrame)]);
			}
		}
		
	}
	else
	{
		//remise à 0de la dernière date
		memset(pReqHisto->sHistorical.achIEContext,0,DEVIO_LEN_PARAMETERS+1);
		//remise à 0 de la variable! 
		WITRenseigneHistoRAZ(pReqHisto, FALSE);
	}
	

	// on ajoute tjs un séparateur
	aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;

	if(pCtxEq->bUseAckJ)
	{	
		BOOL bFoundGroupeEvt = FALSE;
		// rechercher la donnee d'adresse groupe
		if(WITRechercheAdrDonneesHisto(pReqHisto,WIT_ADR_GROUPE_J,&usInd))
		{
			
			// si l'adresse est de type WIT_ADR_GROUPE_J
			if((pReqHisto->sObject[usInd].sValue.sBuffer.pvData) &&
				(pReqHisto->sObject[usInd].sValue.sBuffer.usLength>0)&&
				(pCtxEq->usCmpMaxRetry == 0))
			{
				bFoundGroupeEvt = TRUE;
				// ED le 15/12/2007 : si on est en OPC, c'est un string , donc unicode, donc un caractère est codé sur sur 2 octets
				//
				if(pReqHisto->sObject[usInd].usType == DEVIO_DATA_STRING)
				{
					for(usCmpCar = 0; usCmpCar < pReqHisto->sObject[usInd].sValue.sBuffer.usLength ; usCmpCar+=2)
					{
						sprintf(&aucReqTrame[strlen(aucReqTrame)],"%c",((PCHAR)(pReqHisto->sObject[usInd].sValue.sBuffer.pvData))[usCmpCar] );
					}

				}
				else // ED le 15/12/2007 comme avant avec une châine quelconque ???
					strcat(aucReqTrame, pReqHisto->sObject[usInd].sValue.sBuffer.pvData);

				DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Acquit par STRING => trame : <%s>",aucReqTrame);

				// Ajout 02/08/2007 pour récupération groupe au démarrage du serveur Devio
				// tant que les array ne sont pas sauvegardées
				if((((PCHAR)(pReqHisto->sObject[usInd].sValue.sBuffer.pvData))[0]) != CAR_D) 
				{
					// On acquitte les alarmes avec D*
	//				aucReqTrame[strlen(aucReqTrame)] = CAR_D;
	//				aucReqTrame[strlen(aucReqTrame)] = CAR_ETOILE ;

				}
				aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;
			}
		}
		if(bFoundGroupeEvt == FALSE)
		{
			if(pCtxEq->usCmpMaxRetry == 0)
			{
				
				PSZ pszGroupeEvt;
				PSZ pszDebGroupeEvt;
				PSZ pszFinGroupeEvt;

				pszGroupeEvt = strstr(pCtxEq->aucEquipmentParameters,"-GROUPE_EVT ");
				if(pszGroupeEvt)
				{
					bFoundGroupeEvt = TRUE;
					pszDebGroupeEvt = &pszGroupeEvt[strlen("-GROUPE_EVT ")];
					pszFinGroupeEvt = strchr(pszDebGroupeEvt,' ');
					if(pszFinGroupeEvt)
						pszFinGroupeEvt[0] = 0;

					strcat(aucReqTrame,pszDebGroupeEvt);

					if(pszFinGroupeEvt)
						pszFinGroupeEvt[0] = ' ';
						
				}
				if(bFoundGroupeEvt == FALSE)
				{
					if(strlen(sDevioIEWit.aucAckJ))
					{
						strcat(aucReqTrame,sDevioIEWit.aucAckJ);
					}
				}
			
			}
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;
		}



	}
	else
	{
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;
	}

	if(pCtxEq->bUseAckJ)
	{
		
		// On veut juste acquitter les alarmes on demande 0 info 
		sprintf(achNbValeur ,"0");
		strcat(aucReqTrame, achNbValeur);
		aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;


	}
	else if(WITRechercheAdrDonneesHisto(pReqHisto,WIT_ADR_NBEVT_J,&usInd))
	{
		// si l'adresse est de type WIT_ADR_NBEVT_J
		if (pReqHisto->sObject[usInd].sValue.us != 0)
		{
			sprintf(achNbValeur ,"%d", pReqHisto->sObject[usInd].sValue.us);
			strcat(aucReqTrame, achNbValeur);
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;
		}
		else
		{
			// pour ne pas envoyer 0 !!
			sprintf(achNbValeur ,"10"); // idem CLIP TOOL
			strcat(aucReqTrame, achNbValeur);
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;

		}
	}
	else
	{
		// sinon présent  10
		sprintf(achNbValeur ,"10");
		strcat(aucReqTrame, achNbValeur);
		aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;
	}
		
	// requete a emettre
	strcpy(pucPDUReqTrame,aucReqTrame);
	

return(usErreur);

}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITEncodePDUHistoEVEN()
//
//    DESCRIPTION :
//		Encode la requete ETAT pour lecture Histo
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
USHORT WITEncodePDUHistoEVEN(PDEVIO_SRV_HISTORICAL pReqHisto, PSZ pszCodeRequest, PUCHAR pucPDUReqTrame, PDEVIO_EQUIP_WIT pCtxEq)
{
	USHORT usErreur = DEVIO_OK;

	// EVEN?|SEPARATOR|Direction choisie
	// Exemple EVEN? X
	// X pour toutes directions confondues

	strcat(pucPDUReqTrame, WIT_ADR_EVEN);
	if ( !pCtxEq->bAcquitAlarmeAFaire )
	{
		pucPDUReqTrame[strlen(pucPDUReqTrame)] = CAR_READ;
		pCtxEq->bAcquitAlarmeAFaire = TRUE;
		pCtxEq->bAcquitAlarmeEnCours = FALSE;
	}
	else
	{
		pucPDUReqTrame[strlen(pucPDUReqTrame)] = CAR_WRITE;
		pCtxEq->bAcquitAlarmeAFaire = FALSE;
		pCtxEq->bAcquitAlarmeEnCours = TRUE;
	}
	pucPDUReqTrame[strlen(pucPDUReqTrame)] = sDevioIEWit.bySeparator;

	strcat(pucPDUReqTrame, WIT_ADR_EVEN_ALL_DIR);
	pucPDUReqTrame[strlen(pucPDUReqTrame)] = sDevioIEWit.bySeparator;

	return usErreur;
}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITEncodePDUHistoT()
//
//    DESCRIPTION :
//		Encode la requete T pour lecture Histo sous forme de traces
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
USHORT WITEncodePDUHistoT(PDEVIO_SRV_HISTORICAL pReqHisto, PSZ pszCodeRequest, PUCHAR pucPDUReqTrame, PDEVIO_EQUIP_WIT pCtxEq)
{
USHORT	usErreur = DEVIO_OK ; //DEVIO_NO_DATA
UCHAR	aucReqTrame[LEN_BUFFER_LPDU+1];
USHORT	usInd;	
	
UCHAR	aucTrameT[LEN_BUFFER_LPDU+1]; 
USHORT	y ;
CHAR	achNbValeur[MAX_PATH];
PCHAR	pchTmpAdresse;
FILE	*pFic = NULL;
BOOL	bIndexJ = FALSE, bRazDate = FALSE, bConfigOk=FALSE;
//UCHAR   pszRepfileHistoricalT[MAX_PATH];
//INT		iErreur;
INT		iAdresse;
USHORT	ustmp=3;
//UCHAR   pszRepfileHistoricalTulTime[MAX_PATH];
ULONG	ulTimeTLastDate=0;

	//DDM7852
	if(!WITRechercheAdrDonneesHisto(pReqHisto,WIT_ADR_T_VALEUR,&usInd))
	{
		return(DEVIO_NO_BD_REFRESH);
	}
		
	// construction de la req de trame a emettre
	memset(aucReqTrame,0,LEN_BUFFER_LPDU);

	// T?|SEPARATOR|numero de la trace|SEPARATOR|Nb de trace
	// le champs "Nb de trace" n'est pas obligatoire (par def : toutes)
	// Exemple T? 1

	aucReqTrame[0] = CAR_T;

	aucReqTrame[strlen(aucReqTrame)] = CAR_READ;
	aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;

	// on envoie une seule requête T  
	memset(aucTrameT,0,LEN_BUFFER_LPDU);
	// sauvegarde du debut de trame
	strcpy(aucTrameT,aucReqTrame);

	// rechercher le numero de la trace 
	pchTmpAdresse = pszCodeRequest;

	for(y=0; y<strlen(pszCodeRequest) ;y++)
	{
		// si caractere slash +1 -> debut du numero de trace 
		if(pszCodeRequest[y] == CAR_SLASH)
		{
			// securite
			if((y+1) < (USHORT)strlen(pszCodeRequest))
			{
				pchTmpAdresse++;
				bConfigOk=TRUE;
				break;
			}
		}
		else
		{
			pchTmpAdresse++;
		}
	}

	if (bConfigOk)
	{
		strcat(aucTrameT, pchTmpAdresse);
		aucTrameT[strlen(aucTrameT)] = sDevioIEWit.bySeparator;
					
		//la donnée "RAZ de la date" existe t elle ??
		if(WITRechercheAdrDonneesHisto(pReqHisto,WIT_ADR_T_RAZ_DATE,&usInd))
		{
			bRazDate= pReqHisto->sObject[usInd].sValue.b;
		}

		iAdresse = atoi(pchTmpAdresse);

		// pour prendre en compte la date de la dernière trace et le nombre de pas
		if (!bRazDate)
		{
			//la donnée "Nb de valeurs" existe t elle ??
			if(WITRechercheAdrDonneesHisto(pReqHisto,WIT_ADR_T_NB_VALEURS,&usInd))
			{
				sprintf(achNbValeur ,"%3d", pReqHisto->sObject[usInd].sValue.us);
				strcat(aucTrameT, achNbValeur);
				aucTrameT[strlen(aucTrameT)] = sDevioIEWit.bySeparator;
			}
			else
			{
				if(pCtxEq->bQueryTypeT)
					strcat(aucTrameT,"1");
				else
				{
					if(pCtxEq->ulNbPas)
					{
						sprintf(achNbValeur ,"%3d",pCtxEq->ulNbPas);
							strcat(aucTrameT, achNbValeur);

					}
				}

				aucTrameT[strlen(aucTrameT)] = sDevioIEWit.bySeparator;
			}

			if(strlen(pReqHisto->sHistorical.achIEContext))
			{
				if((!pCtxEq->bQueryTypeT)&&(pCtxEq->ulNbPas == 0))
					WITHistoReadDateInRequest(pReqHisto,&aucTrameT[strlen(aucTrameT)]);
			}
			aucTrameT[strlen(aucTrameT)] = sDevioIEWit.bySeparator;

		}
		else
		{
			//remise à 0de la dernière date
			memset(pReqHisto->sHistorical.achIEContext,0,DEVIO_LEN_PARAMETERS+1);

			// Ajout CF 27/08/06 on repositionne à 0 pour éviter de le faire manuellement
			WITRenseigneHistoRAZ(pReqHisto, FALSE);

		}


		// requete a emettre
		strcpy(pucPDUReqTrame,aucTrameT);
	}
	else
	{
		usErreur = DEVIO_BAD_CONFIG;
	}

return(usErreur);

}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITEncodePDUHistoTRACE()
//
//    DESCRIPTION :
//		Encode la requete TRACE pour lecture Histo sous forme de traces
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
USHORT WITEncodePDUHistoTRACE(PDEVIO_SRV_HISTORICAL pReqHisto, PSZ pszCodeRequest, PUCHAR pucPDUReqTrame)
{
USHORT	usErreur = DEVIO_OK ; //DEVIO_NO_DATA
UCHAR	aucReqTrame[LEN_BUFFER_LPDU+1];
USHORT	usInd;	
	
UCHAR	aucTrameT[LEN_BUFFER_LPDU+1]; 
USHORT	y ;
CHAR	achNbValeur[MAX_PATH];
PCHAR	pchTmpAdresse;
FILE	*pFic = NULL;
BOOL	bIndexJ = FALSE, bRazDate = FALSE, bConfigOk=FALSE;

//UCHAR   pszRepfileHistoricalTrace[MAX_PATH];
//INT		iErreur;
INT		iAdresse;
USHORT	ustmp=3;
//UCHAR   pszRepfileHistoricalTraceulTime[MAX_PATH];
ULONG	ulTimeTLastDate=0;

	//DDM7852
	if(!WITRechercheAdrDonneesHisto(pReqHisto,WIT_ADR_TRACE_VALEUR,&usInd))
	{
		return(DEVIO_NO_BD_REFRESH);
	}
		
	// construction de la req de trame a emettre
	memset(aucReqTrame,0,LEN_BUFFER_LPDU);

	// TRACE?|SEPARATOR|numero de la trace|
	// Exemple TRACE? 1

	strcpy(aucReqTrame,WIT_ADR_TRACE);

	aucReqTrame[strlen(aucReqTrame)] = CAR_READ;
	aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator ;

	// on envoie une seule requête T  
	memset(aucTrameT,0,LEN_BUFFER_LPDU);
	// sauvegarde du debut de trame
	strcpy(aucTrameT,aucReqTrame);

	// rechercher le numero de la trace 
	pchTmpAdresse = pszCodeRequest;

	for(y=0; y<strlen(pszCodeRequest) ;y++)
	{
		// si caractere slash +1 -> debut du numero de trace 
		if(pszCodeRequest[y] == CAR_SLASH)
		{
			// securite
			if((y+1) < (USHORT)strlen(pszCodeRequest))
			{
				pchTmpAdresse++;
				bConfigOk=TRUE;
				break;
			}
		}
		else
		{
			pchTmpAdresse++;
		}
	}

	if (bConfigOk)
	{
		strcat(aucTrameT, pchTmpAdresse);
		aucTrameT[strlen(aucTrameT)] = sDevioIEWit.bySeparator;
					
		//la donnée "RAZ de la date" existe t elle ??
		if(WITRechercheAdrDonneesHisto(pReqHisto,WIT_ADR_TRACE_RAZ_DATE,&usInd))
		{
			bRazDate= pReqHisto->sObject[usInd].sValue.b;
		}

		iAdresse = atoi(pchTmpAdresse);

		// pour prendre en compte la date de la dernière trace et le nombre de pas
		if (!bRazDate)
		{
			//la donnée "Nb de valeurs" existe t elle ??
			if(WITRechercheAdrDonneesHisto(pReqHisto,WIT_ADR_TRACE_NB_VALEURS,&usInd))
			{
				sprintf(achNbValeur ,"%3d", pReqHisto->sObject[usInd].sValue.us);
				strcat(aucTrameT, achNbValeur);
				aucTrameT[strlen(aucTrameT)] = sDevioIEWit.bySeparator;
			}
			else
			{
				achNbValeur[0] = 0;
				aucTrameT[strlen(aucTrameT)] = sDevioIEWit.bySeparator;
			}

			if(strlen(pReqHisto->sHistorical.achIEContext))
			{
				WITHistoReadDateInRequest(pReqHisto,&aucTrameT[strlen(aucTrameT)]);
			}

			
			
/*			// construction du fichier
			// Modif CF 27/09/07 Les fichiers sont sous le rep de la base
			sprintf(pszRepfileHistoricalTrace,
					"%s\\%s_%ld_%d.txt", 
					pszRepDataBase, 
					WIT_FILE_SAVE_DATE_TRACE,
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
					memcpy(&aucTrameT[strlen(aucTrameT)], 
						achDate,
						strlen(achDate));
					
				}
				fclose(pFic);
				
				// on ajoute tjs un séparateur
				aucTrameT[strlen(aucTrameT)] = sDevioIEWit.bySeparator;

			}
*/
			// on ajoute tjs un séparateur
			aucTrameT[strlen(aucTrameT)] = sDevioIEWit.bySeparator;

		}
		else
		{
			//remise à 0de la dernière date
			memset(pReqHisto->sHistorical.achIEContext,0,DEVIO_LEN_PARAMETERS+1);
/*			sprintf(pszRepfileHistoricalTraceulTime,
					"%s\\%s_%ld_%d.txt", 
					pszRepDataBase, 
					WIT_FILE_SAVE_DATE_TRACE_ULTIME,
					pReqHisto->hEquipmentHandle,
					iAdresse);

			DeleteFile(pszRepfileHistoricalTraceulTime);
*/			
			// Ajout CF 27/08/06 on repositionne à 0 pour éviter de le faire manuellement
			WITRenseigneHistoRAZ(pReqHisto, FALSE);

		}

		// requete a emettre
		strcpy(pucPDUReqTrame,aucTrameT);
	}
	else
	{
		usErreur = DEVIO_BAD_CONFIG;
	}

return(usErreur);

}



//----------------------------------------------------------------------------
//    FONCTION :
//       DevioWITEncodeRequest()
//
//    DESCRIPTION :
//		Encode les requetes
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
USHORT DevioWITEncodeRequest(PVOID pRequest,USHORT usRid ,PSZ pszPDUSend,PUSHORT usLenPDUSend,PDEVIO_EQUIP_WIT pCtxEq)

{
USHORT	usErreur = DEVIO_NOT_SUPPORTED ;
UCHAR	aucReqTrame[LEN_BUFFER_LPDU+1]; 
USHORT	usLenLPDU; // taille du PDU associé au DATA
UCHAR	abyLPDU[LEN_BUFFER_LPDU+1]; // PDU à emettre 
CHAR	achAdresse[DEVIO_LEN_ADDRESS_EQUIPMENT+1];
CHAR	achEquipmentParameters[DEVIO_LEN_OBJECT_PARAMETERS+1];
USHORT	usInd;	
PDEVIO_SRV_READWRITE			psSrvReadWrite = NULL;
PDEVIO_SRV_HISTORICAL	psSrvHisto = NULL;
PDEVIO_SRV_TIME			psSrvTime = NULL;
//PDEVIO_SRV_FILE			psSrvFile;
CHAR pszCodeRequest[DEVIO_LEN_ADDRESS+1];
USHORT usTypeRequest;
BOOL			bJSupported = TRUE;


	// construction de la req de trame a emettre
	memset(aucReqTrame,0,LEN_BUFFER_LPDU);
	memset(abyLPDU,0,LEN_BUFFER_LPDU);
	
	switch(usRid)	
	{
	case DEVIO_RID_READ :
	case DEVIO_RID_WRITE :
		psSrvReadWrite = (PDEVIO_SRV_READWRITE)pRequest ;

		strcpy(achAdresse, psSrvReadWrite->aucEquipmentAddress);
		usInd = (USHORT)strlen(psSrvReadWrite->aucEquipmentAddress );
		strcpy(achEquipmentParameters, psSrvReadWrite->aucEquipmentParameters);

		break;

	case DEVIO_RID_HISTORICAL:
	case DEVIO_RID_UNSOLLICITED_HISTORICAL:
		psSrvHisto = (PDEVIO_SRV_HISTORICAL)pRequest ;

		strcpy(achAdresse, psSrvHisto->aucEquipmentAddress);
		usInd = (USHORT)strlen(psSrvHisto->aucEquipmentAddress );
		strcpy(achEquipmentParameters, psSrvHisto->aucEquipmentParameters);

		break;

/*	case DEVIO_RID_FILE:
		psSrvFile = (PDEVIO_SRV_FILE)pRequest ;

		strcpy(achAdresse, psSrvFile->aucEquipmentAddress);
		usInd = strlen(psSrvFile->aucEquipmentAddress );
		strcpy(achEquipmentParameters, psSrvFile->aucEquipmentParameters);

		break;
*/	case DEVIO_RID_READ_DAYTIME:
	case DEVIO_RID_WRITE_DAYTIME:
		psSrvTime = (PDEVIO_SRV_TIME)pRequest ;
 
		strcpy(achAdresse, psSrvTime->aucEquipmentAddress);
		usInd = (USHORT)strlen(psSrvTime->aucEquipmentAddress );
		strcpy(achEquipmentParameters, psSrvTime->aucEquipmentParameters);

		break;
	}
	
	// on détermine le type d'échanges à faire : type lecture , historique...
	usErreur = WITGetTypeRequest(pRequest, usRid, &usTypeRequest, pszCodeRequest);

	// si pas d'erreur
	if(usErreur == DEVIO_OK)
	{
		switch(usTypeRequest)
		{

		case WIT_REQ_R_ACCES:
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Start Request READ ACCES <%s> <%s>",
								psSrvReadWrite->aucEquipmentAddress,
								psSrvReadWrite->aucEquipmentCallAddress) ;			


			usErreur = WITEncodePDURACCES(psSrvReadWrite, pszCodeRequest, aucReqTrame);

			break;

		case WIT_REQ_R_ACTIF:
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Start Request READ ACTIF <%s> <%s>",
								psSrvReadWrite->aucEquipmentAddress,
								psSrvReadWrite->aucEquipmentCallAddress) ;			


			usErreur = WITEncodePDURACTIF(psSrvReadWrite, pszCodeRequest, aucReqTrame);

			break;

		case WIT_REQ_R_APPLIC:
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Start Request READ APPLIC <%s> <%s>",
								psSrvReadWrite->aucEquipmentAddress,
								psSrvReadWrite->aucEquipmentCallAddress) ;			


			usErreur = WITEncodePDURAPPLIC(psSrvReadWrite, pszCodeRequest, aucReqTrame);

			break;

		case WIT_REQ_R_D:
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Start Request READ D <%s> <%s>",
								psSrvReadWrite->aucEquipmentAddress,
								psSrvReadWrite->aucEquipmentCallAddress) ;			


			usErreur = WITEncodePDURD(psSrvReadWrite, pszCodeRequest, aucReqTrame);

			break;

		case WIT_REQ_R_DATE:
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Start Request READ DATE <%s> <%s>",
								psSrvReadWrite->aucEquipmentAddress,
								psSrvReadWrite->aucEquipmentCallAddress) ;			


			usErreur = WITEncodePDURDATE(psSrvReadWrite, pszCodeRequest, aucReqTrame);

			break;

		case WIT_REQ_R_E:
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Start Request READ E <%s> <%s>",
								psSrvReadWrite->aucEquipmentAddress,
								psSrvReadWrite->aucEquipmentCallAddress) ;			


			usErreur = WITEncodePDURE(psSrvReadWrite, pszCodeRequest, aucReqTrame);

			break;

		case WIT_REQ_R_eRESS:
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Start Request READ eRESS <%s> <%s>",
								psSrvReadWrite->aucEquipmentAddress,
								psSrvReadWrite->aucEquipmentCallAddress) ;			


			usErreur = WITEncodePDUReRESS(psSrvReadWrite, pszCodeRequest, aucReqTrame);

			break;

		case WIT_REQ_R_eRESSL:
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Start Request READ eRESSL <%s> <%s>",
								psSrvReadWrite->aucEquipmentAddress,
								psSrvReadWrite->aucEquipmentCallAddress) ;			


			usErreur = WITEncodePDUReRESSL(psSrvReadWrite, pszCodeRequest, aucReqTrame);

			break;

		case WIT_REQ_R_eRESSLALL:
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Start Request READ eRESSL <%s> <%s>",
								psSrvReadWrite->aucEquipmentAddress,
								psSrvReadWrite->aucEquipmentCallAddress) ;			


			usErreur = WITEncodePDUReRESSLAll(psSrvReadWrite, pszCodeRequest, aucReqTrame);

			break;

		case WIT_REQ_R_ETAT:
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Start Request READ ETAT <%s> <%s>",
								psSrvReadWrite->aucEquipmentAddress,
								psSrvReadWrite->aucEquipmentCallAddress) ;			


			usErreur = WITEncodePDURETAT(psSrvReadWrite, pszCodeRequest, aucReqTrame);

			break;

		case WIT_REQ_R_ETATN:
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Start Request READ ETAT for n Ressources <%s> <%s>",
								psSrvReadWrite->aucEquipmentAddress,
								psSrvReadWrite->aucEquipmentCallAddress) ;			


			usErreur = WITEncodePDURETATN(psSrvReadWrite, pszCodeRequest, aucReqTrame);

			break;
		case WIT_REQ_R_EVAL:
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Start Request READ EVAL <%s> <%s>",
								psSrvReadWrite->aucEquipmentAddress,
								psSrvReadWrite->aucEquipmentCallAddress) ;			


			usErreur = WITEncodePDUREVAL(psSrvReadWrite, pszCodeRequest, aucReqTrame);

			break;
		case WIT_REQ_R_EXT:
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Start Request READ EXT <%s> <%s>",
								psSrvReadWrite->aucEquipmentAddress,
								psSrvReadWrite->aucEquipmentCallAddress) ;			


			usErreur = WITEncodePDUREXT(psSrvReadWrite, pszCodeRequest, aucReqTrame);
 
			break;
		case WIT_REQ_R_I:
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Start Request READ I <%s> <%s>",
								psSrvReadWrite->aucEquipmentAddress,
								psSrvReadWrite->aucEquipmentCallAddress) ;			


			usErreur = WITEncodePDURI(psSrvReadWrite, pszCodeRequest, aucReqTrame);

			break;

		case WIT_REQ_R_IDENT:
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Start Request READ IDENT <%s> <%s>",
								psSrvReadWrite->aucEquipmentAddress,
								psSrvReadWrite->aucEquipmentCallAddress) ;			


			usErreur = WITEncodePDURIDENT(psSrvReadWrite, pszCodeRequest, aucReqTrame);
			break;


		case WIT_REQ_R_LVAR:
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Start Request READ LVAR <%s> <%s>",
								psSrvReadWrite->aucEquipmentAddress,
								psSrvReadWrite->aucEquipmentCallAddress) ;			


			usErreur = WITEncodePDURLVAR(psSrvReadWrite, pszCodeRequest, aucReqTrame);

			break;
		
		case WIT_REQ_R_MEMOIRE:
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Start Request READ MEMOIRE <%s> <%s>",
								psSrvReadWrite->aucEquipmentAddress,
								psSrvReadWrite->aucEquipmentCallAddress) ;			


			usErreur = WITEncodePDURMEMOIRE(psSrvReadWrite, pszCodeRequest, aucReqTrame);

			break;
		
		case WIT_REQ_R_MODEM:
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Start Request READ MODEM <%s> <%s>",
								psSrvReadWrite->aucEquipmentAddress,
								psSrvReadWrite->aucEquipmentCallAddress) ;			


			usErreur = WITEncodePDURMODEM(psSrvReadWrite, pszCodeRequest, aucReqTrame);

			break;
		
		case WIT_REQ_R_PAR:
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Start Request READ PAR <%s> <%s>",
								psSrvReadWrite->aucEquipmentAddress,
								psSrvReadWrite->aucEquipmentCallAddress) ;			


			usErreur = WITEncodePDURPAR(psSrvReadWrite, pszCodeRequest, aucReqTrame);

			break;
		
		case WIT_REQ_R_PB:
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Start Request READ PB <%s> <%s>",
								psSrvReadWrite->aucEquipmentAddress,
								psSrvReadWrite->aucEquipmentCallAddress) ;			


			usErreur = WITEncodePDURPB(psSrvReadWrite, pszCodeRequest, aucReqTrame);

			break;
		
		case WIT_REQ_R_PE:
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Start Request READ PE <%s> <%s>",
								psSrvReadWrite->aucEquipmentAddress,
								psSrvReadWrite->aucEquipmentCallAddress) ;			


			usErreur = WITEncodePDURPE(psSrvReadWrite, pszCodeRequest, aucReqTrame);

			break;

		case WIT_REQ_R_REF:
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Start Request READ REF <%s> <%s>",
								psSrvReadWrite->aucEquipmentAddress,
								psSrvReadWrite->aucEquipmentCallAddress) ;			


			usErreur = WITEncodePDURREF(psSrvReadWrite, pszCodeRequest, aucReqTrame);

			break;

		case WIT_REQ_R_RESS:
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Start Request READ RESS <%s> <%s>",
								psSrvReadWrite->aucEquipmentAddress,
								psSrvReadWrite->aucEquipmentCallAddress) ;			


			usErreur = WITEncodePDURRESS(psSrvReadWrite, pszCodeRequest, aucReqTrame);

			break;

		case WIT_REQ_R_RESSN:
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Start Request READ RESS for n Ressources <%s> <%s>",
								psSrvReadWrite->aucEquipmentAddress,
								psSrvReadWrite->aucEquipmentCallAddress) ;			


			usErreur = WITEncodePDURRESSN(psSrvReadWrite, pszCodeRequest, aucReqTrame);

			break;

		case WIT_REQ_R_TEL:
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Start Request READ TEL <%s> <%s>",
								psSrvReadWrite->aucEquipmentAddress,
								psSrvReadWrite->aucEquipmentCallAddress) ;			


			usErreur = WITEncodePDURTEL(psSrvReadWrite, pszCodeRequest, aucReqTrame);

			break;

		case WIT_REQ_R_TP:
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Start Request READ TP <%s> <%s>",
								psSrvReadWrite->aucEquipmentAddress,
								psSrvReadWrite->aucEquipmentCallAddress) ;			


			usErreur = WITEncodePDURTP(psSrvReadWrite, pszCodeRequest, aucReqTrame);

			break;

		case WIT_REQ_R_TIME:
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Start Request READ TIME <%s> <%s>",
								psSrvReadWrite->aucEquipmentAddress,
								psSrvReadWrite->aucEquipmentCallAddress) ;			


			usErreur = WITEncodePDURTIME(psSrvReadWrite, pszCodeRequest, aucReqTrame);

			break;

		case WIT_REQ_R_TRACED:
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Start Request READ TRACE for DISCOVERY <%s> <%s>",
								psSrvReadWrite->aucEquipmentAddress,
								psSrvReadWrite->aucEquipmentCallAddress) ;			


			usErreur = WITEncodePDURTRACED(psSrvReadWrite, pszCodeRequest, aucReqTrame);

			break;

		case WIT_REQ_R_VAR:
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Start Request READ VAR <%s> <%s>",
								psSrvReadWrite->aucEquipmentAddress,
								psSrvReadWrite->aucEquipmentCallAddress) ;			


			usErreur = WITEncodePDURVAR(psSrvReadWrite, pszCodeRequest, aucReqTrame);

			break;

		case WIT_REQ_W_ACTIF:
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Start Request WRITE ACTIF <%s> <%s>",
								psSrvReadWrite->aucEquipmentAddress,
								psSrvReadWrite->aucEquipmentCallAddress) ;			


			usErreur = WITEncodePDUWACTIF(psSrvReadWrite, pszCodeRequest, aucReqTrame);
			break;
		
		case WIT_REQ_W_APPLIC:
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Start Request WRITE APPLIC <%s> <%s>",
								psSrvReadWrite->aucEquipmentAddress,
								psSrvReadWrite->aucEquipmentCallAddress) ;			


			usErreur = WITEncodePDUWAPPLIC(psSrvReadWrite, pszCodeRequest, aucReqTrame);
			break;

		case WIT_REQ_W_D:
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Start Request WRITE D <%s> <%s>",
								psSrvReadWrite->aucEquipmentAddress,
								psSrvReadWrite->aucEquipmentCallAddress) ;			


			usErreur = WITEncodePDUWD(psSrvReadWrite, pszCodeRequest, aucReqTrame);
			break;

		case WIT_REQ_W_DATE:
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Start Request WRITE DATE <%s> <%s>",
								psSrvReadWrite->aucEquipmentAddress,
								psSrvReadWrite->aucEquipmentCallAddress) ;			


			usErreur = WITEncodePDUWDATE(psSrvReadWrite, pszCodeRequest, aucReqTrame);
			break;

		case WIT_REQ_W_eRESS:
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Start Request WRITE eRESS <%s> <%s>",
								psSrvReadWrite->aucEquipmentAddress,
								psSrvReadWrite->aucEquipmentCallAddress) ;			


			usErreur = WITEncodePDUWeRESS(psSrvReadWrite, pszCodeRequest, aucReqTrame);
			break;

		case WIT_REQ_W_ETAT:
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Start Request WRITE ETAT <%s> <%s>",
								psSrvReadWrite->aucEquipmentAddress,
								psSrvReadWrite->aucEquipmentCallAddress) ;			


			usErreur = WITEncodePDUWETAT(psSrvReadWrite, pszCodeRequest, aucReqTrame);
			break;

		case WIT_REQ_W_ETATN:
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Start Request WRITE ETAT for 1 Ressource <%s> <%s>",
								psSrvReadWrite->aucEquipmentAddress,
								psSrvReadWrite->aucEquipmentCallAddress) ;			


			usErreur = WITEncodePDUWETATN(psSrvReadWrite, pszCodeRequest, aucReqTrame);
			break;

		case WIT_REQ_W_IDENT:
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Start Request WRITE IDENT <%s> <%s>",
								psSrvReadWrite->aucEquipmentAddress,
								psSrvReadWrite->aucEquipmentCallAddress) ;			


			usErreur = WITEncodePDUWIDENT(psSrvReadWrite, pszCodeRequest, aucReqTrame);
			break;

		case WIT_REQ_W_MODEM:
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Start Request WRITE MODEM <%s> <%s>",
								psSrvReadWrite->aucEquipmentAddress,
								psSrvReadWrite->aucEquipmentCallAddress) ;			


			usErreur = WITEncodePDUWMODEM(psSrvReadWrite, pszCodeRequest, aucReqTrame);
			break;

		case WIT_REQ_W_MEMOIRE:
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Start Request WRITE MEMOIRE <%s> <%s>",
								psSrvReadWrite->aucEquipmentAddress,
								psSrvReadWrite->aucEquipmentCallAddress) ;			


			usErreur = WITEncodePDUWMEMOIRE(psSrvReadWrite, pszCodeRequest, aucReqTrame);
			break;

		case WIT_REQ_W_PAR:
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Start Request WRITE PAR <%s> <%s>",
								psSrvReadWrite->aucEquipmentAddress,
								psSrvReadWrite->aucEquipmentCallAddress) ;			


			usErreur = WITEncodePDUWPAR(psSrvReadWrite, pszCodeRequest, aucReqTrame);
			break;

		case WIT_REQ_W_PB:
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Start Request WRITE PB <%s> <%s>",
								psSrvReadWrite->aucEquipmentAddress,
								psSrvReadWrite->aucEquipmentCallAddress) ;			


			usErreur = WITEncodePDUWPB(psSrvReadWrite, pszCodeRequest, aucReqTrame);
			break;

		case WIT_REQ_W_PE:
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Start Request WRITE PE <%s> <%s>",
								psSrvReadWrite->aucEquipmentAddress,
								psSrvReadWrite->aucEquipmentCallAddress) ;			


			usErreur = WITEncodePDUWPE(psSrvReadWrite, pszCodeRequest, aucReqTrame);
			break;

		case WIT_REQ_W_TEL:
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Start Request WRITE TEL <%s> <%s>",
								psSrvReadWrite->aucEquipmentAddress,
								psSrvReadWrite->aucEquipmentCallAddress) ;			


			usErreur = WITEncodePDUWTEL(psSrvReadWrite, pszCodeRequest, aucReqTrame);
			break;

		case WIT_REQ_W_TIME:
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Start Request WRITE TIME <%s> <%s>",
								psSrvReadWrite->aucEquipmentAddress,
								psSrvReadWrite->aucEquipmentCallAddress) ;			


			usErreur = WITEncodePDUWTIME(psSrvReadWrite, pszCodeRequest, aucReqTrame);
			break;

		case WIT_REQ_W_TP:
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Start Request WRITE TP <%s> <%s>",
								psSrvReadWrite->aucEquipmentAddress,
								psSrvReadWrite->aucEquipmentCallAddress) ;			


			usErreur = WITEncodePDUWTP(psSrvReadWrite, pszCodeRequest, aucReqTrame);

			break;

		case WIT_REQ_W_TRACE:
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Start Request WRITE TRACE <%s> <%s>",
								psSrvReadWrite->aucEquipmentAddress,
								psSrvReadWrite->aucEquipmentCallAddress) ;			


			usErreur = WITEncodePDUWTRACE(psSrvReadWrite, pszCodeRequest, aucReqTrame);
			break;

		case WIT_REQ_W_VAR:
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Start Request WRITE VAR <%s> <%s>",
								psSrvReadWrite->aucEquipmentAddress,
								psSrvReadWrite->aucEquipmentCallAddress) ;			


			usErreur = WITEncodePDUWVAR(psSrvReadWrite, pszCodeRequest, aucReqTrame);
			break;

		case WIT_REQ_D_READ:
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Start Request READ Datation <%s> <%s>",
								psSrvTime->aucEquipmentAddress,
								psSrvTime->aucEquipmentCallAddress) ;			


			usErreur = WITEncodePDURDatation(psSrvTime, pszCodeRequest, aucReqTrame);

			break;

		case WIT_REQ_D_WRITE:
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Start Request WRITE Datation <%s> <%s>",
								psSrvTime->aucEquipmentAddress,
								psSrvTime->aucEquipmentCallAddress) ;			


			usErreur = WITEncodePDUWDatation(psSrvTime, pszCodeRequest, aucReqTrame);

			break;

		case WIT_REQ_H_J:
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Start Request READ Historical J <%s> <%s> \n	Nb erreur de communication = %d",
								psSrvHisto->aucEquipmentAddress,
								psSrvHisto->aucEquipmentCallAddress,pCtxEq->usCmpMaxRetry) ;
			
			// les FORCE ( de 20 à 28 ) ne supportent pas J 
			if ( pCtxEq->ucEquipType >= 0x20 && pCtxEq->ucEquipType <= 0x28 )
				bJSupported = FALSE;

			// les CLIP NANO ( 29 ) ne supportent pas J en version 40
			if ( pCtxEq->ucEquipType == 0x29 && pCtxEq->usVersion <= 40 )
				bJSupported = FALSE;

			// les CLIP ( 2A ) supportent J si version > 30
			if ( pCtxEq->ucEquipType == 0x2A && pCtxEq->usVersion <= 30 )
				bJSupported = FALSE;

			if(bJSupported)
				usErreur = WITEncodePDUHistoJ(psSrvHisto, pszCodeRequest, aucReqTrame, pCtxEq);
			else
				usErreur = WITEncodePDUHistoEVEN(psSrvHisto, pszCodeRequest, aucReqTrame, pCtxEq);
			

			break;

		case WIT_REQ_H_EVEN:
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Start Request READ Historical EVEN <%s> <%s>",
								psSrvHisto->aucEquipmentAddress,
								psSrvHisto->aucEquipmentCallAddress);



			usErreur = WITEncodePDUHistoEVEN(psSrvHisto, pszCodeRequest, aucReqTrame, pCtxEq);

			break;

		case WIT_REQ_H_T:
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Start Request READ Historical T <%s> <%s>",
								psSrvHisto->aucEquipmentAddress,
								psSrvHisto->aucEquipmentCallAddress) ;			


			usErreur = WITEncodePDUHistoT(psSrvHisto, pszCodeRequest, aucReqTrame, pCtxEq);

			break;
		case WIT_REQ_H_TRACE:
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Start Request READ Historical TRACE <%s> <%s>",
								psSrvHisto->aucEquipmentAddress,
								psSrvHisto->aucEquipmentCallAddress) ;			


			usErreur = WITEncodePDUHistoTRACE(psSrvHisto, pszCodeRequest, aucReqTrame);

			break;
		default:
			usErreur = DEVIO_NOT_SUPPORTED;
			break;


		}

		// si pas d'erreur
		if(usErreur == DEVIO_OK)
		{

			//trace
			DevIOScreenMsg(DEVIO_SCR_BLUE,"\n WIT Send Request <%s>",aucReqTrame );
			// on ajoute l'adresse eq dans le début de la trame si nécessaire
			// Ajout CF 01/08/2007 tenir compte du paramétrage de l'équipement
			if(	(strcmp(achAdresse, CH_INTTEROG)==0)||
				(strstr(achEquipmentParameters,WIT_REQUETE_SANS_IDENTITE))||
				(pCtxEq->bIncoming))
			{
				strcpy(abyLPDU,aucReqTrame);
				usLenLPDU =0;
			}
			else
			{
				// Modif CF 20/11/07 : on ajoute des "" en début et fin d'adresse 
				ADDStartAndStopGuillemet(achAdresse,&usInd);

				// remplacer les caracteres espace par le champs separateur si il est different
				if(sDevioIEWit.bySeparator != CAR_SPACE)
				{
					RemplaceEspaceParSeparateur(achAdresse, (USHORT)strlen(achAdresse));
				}


				// on ajoute l'adresse eq dans le début de la trame
				// Adresse eq|SEPARATOR|Requete|CRC|END
				strcpy(abyLPDU, achAdresse);
				usLenLPDU = usInd;
				abyLPDU[usInd] = sDevioIEWit.bySeparator;
				usLenLPDU++;
				strcat(abyLPDU,aucReqTrame);

			}


			// construction de la trame complete a emettre

			usInd = (USHORT)strlen(aucReqTrame);
			usLenLPDU = usLenLPDU + usInd;
			if(sDevioIEWit.bChecksum )
			{
				// calcul du checksum
				abyLPDU[usLenLPDU] = 
					WITCalculChecksum(usLenLPDU, abyLPDU);
			}
			else
			{
				// pas de checksum on le remplace par un espace
				abyLPDU[strlen(abyLPDU)] = CAR_SPACE;
			}
			usLenLPDU++;
			abyLPDU[strlen(abyLPDU)] = sDevioIEWit.byEndCar;
			usLenLPDU++;

			// securite 
			if(pszPDUSend )
			{
				memcpy(pszPDUSend,abyLPDU,usLenLPDU);
			}
			else
			{
				// erreur grave
				usErreur = DEVIO_SYSTEM_ERROR;
				DevIOScreenMsg(DEVIO_SCR_RED,"\n Allocation Memory Error, PDUSend doesn't exist");

			}

			*usLenPDUSend = usLenLPDU;
		}
		else
		{
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Request <%s> to send, Unable to Encode : %s", pszCodeRequest, DevIOStatus2Text(usErreur));
		}

	}
	else
	{
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request to send, Bad Config : %s", DevIOStatus2Text(usErreur));
	}

return(usErreur);

}










//----------------------------------------------------------------------------
//    FONCTION :
//       DevioWITEncodeDemIDENT()
//
//    DESCRIPTION :
//		Encode la trame de demande d'identifiant (requete IDENT)
//		lors de la demande de connexion
// 
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
USHORT DevioWITEncodeDemIDENT(PVOID pRequest,PSZ pszPDUSend,PUSHORT usLenPDUSend,PDEVIO_EQUIP_WIT pCtxEq)
{
USHORT	usErreur = DEVIO_OK ;
UCHAR	aucReqTrame[LEN_BUFFER_LPDU+1];
USHORT	usInd;	
PDEVIO_SRV_IOCTRL_EQUIPMENT psReqEquipment;
USHORT	usLenLPDU; // taille du PDU associé au DATA
UCHAR	abyLPDU[LEN_BUFFER_LPDU+1]; // PDU à emettre 
CHAR	achAdresse[DEVIO_LEN_ADDRESS_EQUIPMENT+1];

	// construction de la req de trame a emettre
	memset(aucReqTrame,0,LEN_BUFFER_LPDU);
	memset(abyLPDU,0,LEN_BUFFER_LPDU);

	// IDENT?
	strcpy(aucReqTrame,WIT_ADR_IDENT);
	aucReqTrame[strlen(aucReqTrame)] = CAR_READ;
	aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;
	
	psReqEquipment = (PDEVIO_SRV_IOCTRL_EQUIPMENT)pRequest ;

	if (psReqEquipment->usNumberOfEquipment ==1)
	{

		strcpy(achAdresse, psReqEquipment->sEquipment[0].aucAddress);
		usInd = (USHORT)strlen(psReqEquipment->sEquipment[0].aucAddress );
	
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Start Request IDENT for connection <%s> <%s>",
								psReqEquipment->sEquipment[0].aucAddress,
								psReqEquipment->sEquipment[0].aucEquipmentCallAddress) ;			


		// on ajoute l'adresse eq dans le début de la trame si nécessaire
		
		// Ajout CF 01/08/2007 tenir compte du paramétrage de l'équipement
		if(	(strcmp(achAdresse, CH_INTTEROG)==0)||
			(strstr(psReqEquipment->sEquipment[0].aucParameters,WIT_REQUETE_SANS_IDENTITE))||
			(pCtxEq->bIncoming))
		{
			strcpy(abyLPDU,aucReqTrame);
			usLenLPDU =0;
		}
		else
		{
			// Modif CF 20/11/07 : on ajoute des "" en début et fin d'adresse 
			ADDStartAndStopGuillemet(achAdresse,&usInd);

			// remplacer les caracteres espace par le champs separateur si il est different
			if(sDevioIEWit.bySeparator != CAR_SPACE)
			{
				RemplaceEspaceParSeparateur(achAdresse, (USHORT)strlen(achAdresse));
			}

			// on ajoute l'adresse eq dans le début de la trame
			// Adresse eq|SEPARATOR|Requete|CRC|END
			strcpy(abyLPDU, achAdresse);
			usLenLPDU = usInd;
			abyLPDU[usInd] = sDevioIEWit.bySeparator;
			usLenLPDU++;
			strcat(abyLPDU,aucReqTrame);

		}

		// construction de la trame complete a emettre

		usInd = (USHORT)strlen(aucReqTrame);
		usLenLPDU = usLenLPDU + usInd;
		if(sDevioIEWit.bChecksum )
		{
			// calcul du checksum
			abyLPDU[usLenLPDU] = 
				WITCalculChecksum(usLenLPDU, abyLPDU);
		}
		else
		{
			// pas de checksum on le remplace par un espace
			abyLPDU[strlen(abyLPDU)] = CAR_SPACE;
		}
		usLenLPDU++;
		abyLPDU[strlen(abyLPDU)] = sDevioIEWit.byEndCar;
		usLenLPDU++;

		// securite 
		if(pszPDUSend )
		{
			memcpy(pszPDUSend,abyLPDU,usLenLPDU);
		}
		else
		{
			// erreur grave
			usErreur = DEVIO_SYSTEM_ERROR;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Allocation Memory Error : PDUSend doesn't exist");

		}

		*usLenPDUSend = usLenLPDU;

	}
	else
	{
		usErreur = DEVIO_BAD_OBJECT;
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request IDENT? to send for connection, Unable to Encode ");
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Number of equipments too big : %u", psReqEquipment->usNumberOfEquipment);
	}


return(usErreur);

}

//----------------------------------------------------------------------------
//    FONCTION :
//       DevioWITEncodeDemACCES()
//
//    DESCRIPTION :
//		Encode la trame de demande de logon (requete ACCES)
//		lors de la demande de connexion
// 
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
USHORT DevioWITEncodeDemACCES(PVOID pRequest,PSZ pszPDUSend,PUSHORT usLenPDUSend,PDEVIO_EQUIP_WIT pCtxEq)
{

USHORT	usErreur = DEVIO_OK ;
UCHAR	aucReqTrame[LEN_BUFFER_LPDU+1];
USHORT	usInd;	
PDEVIO_SRV_IOCTRL_EQUIPMENT psReqEquipment;
USHORT	usLenLPDU; // taille du PDU associé au DATA
UCHAR	abyLPDU[LEN_BUFFER_LPDU+1]; // PDU à emettre 
CHAR	achAdresse[DEVIO_LEN_ADDRESS_EQUIPMENT+1];
BOOL bfound = FALSE;
CHAR achCodeAcces[WIT_LEN_CODE_ACCES+1];
CHAR achCodeAccesEasy[WIT_LEN_CODE_ACCES_EASY+1];
CHAR achUserAccesEasy[WIT_LEN_USER_ACCES_EASY+1];


	// construction de la req de trame a emettre
	memset(aucReqTrame,0,LEN_BUFFER_LPDU);
	memset(abyLPDU,0,LEN_BUFFER_LPDU);
	memset(achCodeAcces,0,WIT_LEN_CODE_ACCES+1);
	memset(achCodeAccesEasy,0,WIT_LEN_CODE_ACCES_EASY+1); 
	memset(achUserAccesEasy,0,WIT_LEN_USER_ACCES_EASY+1); 

	// ACCES/code d'accès
	strcpy(aucReqTrame,WIT_ADR_ACCES_SYSTEME);
	aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;
	
	psReqEquipment = (PDEVIO_SRV_IOCTRL_EQUIPMENT)pRequest ;

	if (psReqEquipment->usNumberOfEquipment ==1)
	{
		
		// extraire le code d'acces dans le paramètre de la structure Equipement (aucUser) ou dans le champs PARAM
		// dans l'avenir ExtraireCodeAcces(psReqEquipment->sEquipment[0].aucUser, psReqEquipment->sEquipment[0].aucParameters,achCodeAcces )

		if(pCtxEq->usTypeEqt == EASY)
			bfound = ExtraireUserCodeAccesEasy(psReqEquipment->sEquipment[0].aucParameters,
							achUserAccesEasy, achCodeAccesEasy );
		else
			bfound = ExtraireCodeAcces(psReqEquipment->sEquipment[0].aucParameters,
							achCodeAcces );
		if(bfound)
		{
			// Adresse
			strcpy(achAdresse, psReqEquipment->sEquipment[0].aucAddress);
			usInd = (USHORT)strlen(psReqEquipment->sEquipment[0].aucAddress );

			// Autre possibilité de construire la trame
/*			sprintf(	aucReqTrame,
						"%s%c%s",
						WIT_ADR_ACCES_SYSTEME,
						sDevioIEWit.bySeparator,
						achCodeAcces);
*/
			// Suite de la trame
			if(pCtxEq->usTypeEqt == EASY)
			{
				if(strlen(achUserAccesEasy))
				{
					strcat(aucReqTrame, achUserAccesEasy);
					aucReqTrame[strlen(aucReqTrame)] = ':';
				}
				strcat(aucReqTrame, achCodeAccesEasy);
			}
			else
				strcat(aucReqTrame, achCodeAcces);
			// il faut ajouter un caract 'Z' pour obtenir le niveau et les zones
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;
			aucReqTrame[strlen(aucReqTrame)] = 'Z';
			aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;

			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Start Request ACCES for connection <%s> <%s>",
							psReqEquipment->sEquipment[0].aucAddress,
							psReqEquipment->sEquipment[0].aucEquipmentCallAddress) ;			



			// on ajoute l'adresse eq dans le début de la trame si nécessaire
			// Ajout CF 01/08/2007 tenir compte du paramétrage de l'équipement
			if(	(strcmp(achAdresse, CH_INTTEROG)==0)||
				(strstr(psReqEquipment->sEquipment[0].aucParameters,WIT_REQUETE_SANS_IDENTITE))||
				(pCtxEq->bIncoming))
			{
				strcpy(abyLPDU,aucReqTrame);
				usLenLPDU =0;
			}
			else
			{
				// Modif CF 20/11/07 : on ajoute des "" en début et fin d'adresse 
				ADDStartAndStopGuillemet(achAdresse,&usInd);

				// remplacer les caracteres espace par le champs separateur si il est different
				if(sDevioIEWit.bySeparator != CAR_SPACE)
				{
					RemplaceEspaceParSeparateur(achAdresse, (USHORT)strlen(achAdresse));
				}

				// on ajoute l'adresse eq dans le début de la trame
				// Adresse eq|SEPARATOR|Requete|CRC|END
				strcpy(abyLPDU, achAdresse);
				usLenLPDU = usInd;
				abyLPDU[usInd] = sDevioIEWit.bySeparator;
				usLenLPDU++;
				strcat(abyLPDU,aucReqTrame);

			}

			// construction de la trame complete a emettre

			usInd = (USHORT)strlen(aucReqTrame);
			usLenLPDU = usLenLPDU + usInd;
			if(sDevioIEWit.bChecksum )
			{
				// calcul du checksum
				abyLPDU[usLenLPDU] = 
					WITCalculChecksum(usLenLPDU, abyLPDU);
			}
			else
			{
				// pas de checksum on le remplace par un espace
				abyLPDU[strlen(abyLPDU)] = CAR_SPACE;
			}
			usLenLPDU++;
			abyLPDU[strlen(abyLPDU)] = sDevioIEWit.byEndCar;
			usLenLPDU++;

			// securite 
			if(pszPDUSend )
			{
				memcpy(pszPDUSend,abyLPDU,usLenLPDU);
			}
			else
			{
				// erreur grave
				usErreur = DEVIO_SYSTEM_ERROR;
				DevIOScreenMsg(DEVIO_SCR_RED,"\n Allocation Memory Error : PDUSend doesn't exist");

			}

			*usLenPDUSend = usLenLPDU;

		}
		else
		{
			// noter l'erreur au niveau de l'equipement
			usErreur = DEVIO_BAD_PARAMETERS;
			//WITNotifyEquipmentStatus(psReqEquipment->sEquipment[0].hHandle,
			//					DEVIO_BAD_PARAMETERS,FALSE) ; // sans heritage sur les E/S

			DevIOScreenMsg(DEVIO_SCR_RED,"\n Request ACCES for connection, Bad parameters (Bad Access code)");
		}

	}
	else
	{
		usErreur = DEVIO_BAD_OBJECT;
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request ACCES to send for connection, Unable to Encode ");
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Number of equipments too big : %u", psReqEquipment->usNumberOfEquipment);
	}


return(usErreur);

}

//----------------------------------------------------------------------------
//    FONCTION :
//       DevioWITEncodeWriteDate()
//
//    DESCRIPTION :
//		Encode la trame de mise à l'heure (requete D)
//		après la demande de connexion
// 
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//----------------------------------------------------------------------------
USHORT DevioWITEncodeWriteDate(PVOID pRequest,PSZ pszPDUSend,PUSHORT usLenPDUSend,PDEVIO_EQUIP_WIT pCtxEq)
{
USHORT	usErreur = DEVIO_OK ;
UCHAR	aucReqTrame[LEN_BUFFER_LPDU+1];
USHORT	usInd;	
PDEVIO_SRV_IOCTRL_EQUIPMENT psReqEquipment;
USHORT	usLenLPDU; // taille du PDU associé au DATA
UCHAR	abyLPDU[LEN_BUFFER_LPDU+1]; // PDU à emettre 
CHAR	achAdresse[DEVIO_LEN_ADDRESS_EQUIPMENT+1];
struct tm*  psTime;
time_t  ulHoro = 0;

	// construction de la req de trame a emettre
	memset(aucReqTrame,0,LEN_BUFFER_LPDU);
	memset(abyLPDU,0,LEN_BUFFER_LPDU);

	psReqEquipment = (PDEVIO_SRV_IOCTRL_EQUIPMENT)pRequest ;

	// Lire la date et l'heure.
	time(&ulHoro);
	psTime = localtime(&ulHoro);

	// D!|SEPARATOR|XX/XX/XXXX(Date)|SEPARATOR|XX:XX:XX(heure)

	sprintf(aucReqTrame,"%s%c%c%02u/%02u/%02u%c%02u:%02u:%02u",
		WIT_ADR_D,
		CAR_WRITE,
		sDevioIEWit.bySeparator,
		psTime->tm_mday,
		psTime->tm_mon +1,// janvier = 1
		psTime->tm_year - 100, // année en dixaine et unité..
		sDevioIEWit.bySeparator,
		psTime->tm_hour,
		psTime->tm_min,
		psTime->tm_sec);

	// on termine par un separateur
	aucReqTrame[strlen(aucReqTrame)] = sDevioIEWit.bySeparator;

	if (psReqEquipment->usNumberOfEquipment ==1)
	{
		
		// Adresse
		strcpy(achAdresse, psReqEquipment->sEquipment[0].aucAddress);
		usInd = (USHORT)strlen(psReqEquipment->sEquipment[0].aucAddress );

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Start Request D after connection <%s> <%s>",
						psReqEquipment->sEquipment[0].aucAddress,
						psReqEquipment->sEquipment[0].aucEquipmentCallAddress) ;			

		// on ajoute l'adresse eq dans le début de la trame si nécessaire
		// tenir compte du paramétrage de l'équipement
		if(	(strcmp(achAdresse, CH_INTTEROG)==0)||
			(strstr(psReqEquipment->sEquipment[0].aucParameters,WIT_REQUETE_SANS_IDENTITE))||
			(pCtxEq->bIncoming))
		{
			strcpy(abyLPDU,aucReqTrame);
			usLenLPDU =0;
		}
		else
		{
			// Modif CF 20/11/07 : on ajoute des "" en début et fin d'adresse 
			ADDStartAndStopGuillemet(achAdresse,&usInd);

			// remplacer les caracteres espace par le champs separateur si il est different
			if(sDevioIEWit.bySeparator != CAR_SPACE)
			{
				RemplaceEspaceParSeparateur(achAdresse, (USHORT)strlen(achAdresse));
			}

			// on ajoute l'adresse eq dans le début de la trame
			// Adresse eq|SEPARATOR|Requete|CRC|END
			strcpy(abyLPDU, achAdresse);
			usLenLPDU = usInd;
			abyLPDU[usInd] = sDevioIEWit.bySeparator;
			usLenLPDU++;
			strcat(abyLPDU,aucReqTrame);

		}

		// construction de la trame complete a emettre

		usInd = (USHORT)strlen(aucReqTrame);
		usLenLPDU = usLenLPDU + usInd;
		if(sDevioIEWit.bChecksum )
		{
			// calcul du checksum
			abyLPDU[usLenLPDU] = 
				WITCalculChecksum(usLenLPDU, abyLPDU);
		}
		else
		{
			// pas de checksum on le remplace par un espace
			abyLPDU[strlen(abyLPDU)] = CAR_SPACE;
		}
		usLenLPDU++;
		abyLPDU[strlen(abyLPDU)] = sDevioIEWit.byEndCar;
		usLenLPDU++;

		// securite 
		if(pszPDUSend )
		{
			memcpy(pszPDUSend,abyLPDU,usLenLPDU);
		}
		else
		{
			// erreur grave
			usErreur = DEVIO_SYSTEM_ERROR;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Allocation Memory Error : PDUSend doesn't exist");

		}

		*usLenPDUSend = usLenLPDU;

	}
	else
	{
		usErreur = DEVIO_BAD_OBJECT;
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request D to send for connection, Unable to Encode ");
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Number of equipments too big : %u", psReqEquipment->usNumberOfEquipment);
	}


return(usErreur);

}

