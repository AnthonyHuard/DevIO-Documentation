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
/** FILE NAME: DEVIOWitNetDecode.c								V1.0		 **/	
/**																		     **/
/**   COMMENTS:															     **/
/**																		     **/
/**  Fct decode des WIT.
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

extern USHORT WITReturnStatusDevio(USHORT usStateWIT); 

extern BOOL WITRechercheAdrDonnees(PDEVIO_SRV_READ psSrvReadWrite, 
							PCHAR pchAdresse, 
							PUSHORT pusInd);

extern BOOL SearchMinMaxAddress(PDEVIO_SRV_WRITE pWriteData, PUSHORT pusInd, 
					  PULONG pulMax,
					  PULONG pulMin);
// pour l'avenir extern BOOL ExtraireCodeAcces(PCHAR pchUser, PCHAR pchParam, PCHAR pchCode);
extern BOOL ExtraireCodeAcces(PCHAR pchParam, PCHAR pchCode);

extern BOOL WITRechercheAdrDonneesHisto(PDEVIO_SRV_HISTORICAL psRequest, 
							PCHAR pchAdresse, 
							PUSHORT pusInd);

extern USHORT WITGetTypeRequest(PVOID pRequest,USHORT usRid, PUSHORT pusTypeEchange, PSZ pszCodeTrame);

extern USHORT WITAffecteValeur(PCHAR pchValeur, PDEVIO_SRV_OBJECT psObject);

extern BOOL RecupereChamps(PCHAR pchChaine, CHAR cSeparateur,
					USHORT usNbChps, PWIT_FIELD_RECEIVE psChamps);

extern USHORT WITRenseigneEtatT(PDEVIO_SRV_HISTORICAL pReqHisto, PWIT_CONTEXT_HISTO psContexhisto);

extern BOOL WITRenseigneStatutCodeJ(CHAR	cCodeEtat);

extern VOID RemplaceVirguleParPoint(PBYTE pbyValeur, USHORT usLng);

extern VOID RemplacePointParVirgule(PBYTE pbyValeur, USHORT usLng);

extern VOID RemplaceEspaceParSeparateur(PBYTE pbyValeur, USHORT usLng);

extern USHORT WITCalculNbChps(PSZ pszChaine, BYTE bySeparateur);

extern BOOL WITRenseigneValeurBOOL(CHAR	cCodeEtat);

extern USHORT WITRenseigneHistoRAZ(PDEVIO_SRV_HISTORICAL pReqHisto,BOOL bRazDate);

extern USHORT WITAffecteLabel (PDEVIO_SRV_READWRITE psSrvReadWrite,
						 PSZ pszChaine,
						 USHORT usNumIndex);
extern USHORT WITAffecteQuartHeure (PDEVIO_SRV_READWRITE psSrvReadWrite,
						 PSZ pszChaine,
						 USHORT usNumJour);
extern VOID ADDStartAndStopGuillemet(PBYTE pbyValeur, PUSHORT pusLng);

extern USHORT WITHistoReadContext(PDEVIO_SRV_HISTORICAL pReqHisto,USHORT usTypeInfo, PSZ pszIndexDate, PULONG ulLastTimeT);

extern USHORT WITHistoSaveContext(PDEVIO_SRV_HISTORICAL pReqHisto, USHORT usTypeInfo, PWIT_CONTEXT_HISTO psContexthisto);

extern USHORT WITReturnHistoJAcquittement(PDEVIO_SRV_HISTORICAL pReqHisto);
// A voir
//extern USHORT WITRenseigneValeur(PCHAR pchValeur, PDEVIO_SRV_OBJECT psObject);

//extern USHORT WITRenseigneValeurDef(PCHAR pchValeur, PDEVIO_SRV_OBJECT psObject);
extern USHORT WITExtraitValeurNumerique(PCHAR pchChaine, USHORT usType, _PDEVIO_VALUE psValue);



extern VOID WITHistoWriteDateUltimeInRequest(PDEVIO_SRV_HISTORICAL pReqHisto,ULONG ulTime);

extern VOID WITHistoWriteDateInRequest(PDEVIO_SRV_HISTORICAL pReqHisto,PSZ pszDate);

extern VOID WITHistoReadDateUltimeInRequest(PDEVIO_SRV_HISTORICAL pReqHisto,PULONG pulTime);

extern BOOL WITRenseigneMinValueStatutCodeJ(CHAR	cCodeEtat,PCHAR pszValue,PCHAR pszAttribut);

extern BOOL WITRenseigneMaxValueStatutCodeJ(CHAR	cCodeEtat,PCHAR pszValue,PCHAR pszAttribut);

extern BOOL WITExtractNumRess(CHAR pszAllParameters[],		PSZ pszParameterLookfor,
							   PINT piParameterValue);

extern BOOL AnalyseAdresseLienHisto(PCHAR pchChaineAdr, PCHAR pchAdrBloc,PCHAR pchAdrDonnee);

static USHORT ReferenceDate [][12]=
    {
        {0,31,59,90,120,151,181,212,243,273,304,334},
        {0,31,60,91,121,152,182,213,244,274,305,335}
    };

BOOL HoroEstBisextile(USHORT Annee)	
{
    // Si l'année est divisible par 4 et pas par 100 ou est divisible par 400
    return ((Annee % 4 == 0 && Annee % 100 != 0) || Annee % 400 == 0);
}

VOID HoroDateSecondes(PSZ pszDateHeure,PULONG pulSecondes)
{
ULONG       ulNbJours = 0UL;
USHORT      usAnnee,usMois,usJour,usHeure,usMinute,usSeconde;
PSZ         pszTmp;
CHAR        szDateHeure[MAX_DATE_CHAINE+1];
struct tm str_time;


	strcpy(szDateHeure,pszDateHeure);
	pszTmp = szDateHeure;
	while(*pszTmp)          // Les séparateurs sont remplacés par des blancs.
	{
		switch(*pszTmp)
		{
			case '/':
			case '-':
			case ':':
				*pszTmp = ' ';
				break;

			default:
				break;
		}

		pszTmp++;
	}

	// Si le format de la date est correct...
	if(sscanf(szDateHeure,  // Les champs sont extraits de la chaîne.
			  "%hu%hu%hu%hu%hu%hu",
			  &usJour,
			  &usMois,
			  &usAnnee,
			  &usHeure,
			  &usMinute,
			  &usSeconde) == 6)
	{
		// modif pour prise en compte des formats date 
		// dont l'annee est sur 2 caracteres
		// fonctionnera jusqu'en 2070 !!!!!!!

		 
		if(usAnnee<=70)
		{
			usAnnee = 2000 + usAnnee;
		}
		else if((usAnnee > 70) && (usAnnee <=99))
		{
			usAnnee = 1900 + usAnnee;
		}

		str_time.tm_year = usAnnee - 1900;
		str_time.tm_mon = usMois -1;
		str_time.tm_mday = usJour;
		str_time.tm_hour = usHeure;	
		str_time.tm_min = usMinute;
		str_time.tm_sec = usSeconde;
		str_time.tm_isdst = -1;
	
		*pulSecondes    = (ULONG)mktime(&str_time);
	}
	else
	{
		*pulSecondes = 0;
	}
}

BOOL HeureEte(time_t Time)
{
BOOL        bDst;
struct tm   stGMTTime;
struct tm   stLocalTime;

    stGMTTime   = *gmtime(&Time);
    stLocalTime = *localtime(&Time);

    if(labs(stLocalTime.tm_hour - stGMTTime.tm_hour) > 1)
    {
        bDst = TRUE;
    }
    else
    {
        bDst = FALSE;
    }

    return(bDst);
}

time_t AjusterHoro(time_t lSeconde)
{
    // Ajuster en fonction du fuseau horaire et du DST 
    // (daylight saving time ou heure d'été hiver).
	_tzset();

    // Correction fuseau horaire.
	
    if(_timezone == 3600)
		lSeconde += 3600;
	else
		lSeconde -= 3600;


    // Si DST actif...
    if(_daylight)
    {
		// securite
		if(lSeconde > 0)
		{
			// Si on doit appliquer la conversion heure d'été.
			if(HeureEte(lSeconde))
				{
				// Correction DST.
				lSeconde -= 3600;
			}
		}
    }

    return(lSeconde);
}

VOID cleanEndSpaceIdent(PSZ pszIn,PSZ pszOut,int OutSize)
{
	int lg;
	memset(pszOut, '\0', OutSize);
	
	strncpy(pszOut,pszIn,OutSize-1);
	lg = strlen(pszOut);
	while((lg > 0)&&(pszOut[lg-1] == ' '))
	{
		pszOut[lg-1] = '\0';
		lg = strlen(pszOut);
	}
}
//----------------------------------------------------------------------------
//    FONCTION :
//       WITSendServerIDENTUnsollicited()
//
//    DESCRIPTION :
//		on crée une remontée non sollicitée de données, pour le serveur
//		pour traiter la reponse IDENT lors de la phase de connexion
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		USHORT : StatusDevio
//
//----------------------------------------------------------------------------
USHORT WITSendServerIDENTUnsollicited(PDEVIO_SRV_IOCTRL_EQUIPMENT psReqEquipment,BOOL bIncommingCall, PWIT_FIELD_RECEIVE psChamps, USHORT usNbChamps)
{
USHORT			usErreur = DEVIO_OK ;
PDEVIO_SRV_READ psSrvRead;
USHORT			usLenRequest, usLng, usType;
USHORT			usCmpData,usCmp ;
_DEVIO_TIME		sDevIOTime;
USHORT			usIndReq = 1; // 1er champ vaut IDENT=, on l'ignore
PUCHAR			pucDataBuffer;
ULONG			ulTailleInitData ;

	// allocation complete de la requete
	// DEVIO_SRV_READ + 4 elt (donc 3 car premier compris dans la structure DEVIO_SRV_READ)
	// + la taille max des elts de type ARRAY cad :
	// 16 caractere pour l'identite
	// 4 caractere pour la version logiciel
	// 20 caractere pour le type appareil sous forme libelle
	// pour la taille des elts de type ARRAY il faut donc 40 caracteres
	usLenRequest = sizeof(DEVIO_SRV_READ) +  (3 * sizeof(DEVIO_SRV_OBJECT)) + 40;

	psSrvRead = (PDEVIO_SRV_READ)DevIOMemAlloc(usLenRequest) ;

	if(psSrvRead)
	{
		memset(&psSrvRead->sHeader,0,sizeof(psSrvRead->sHeader));

		// type lecture ASYNCHRONE
		psSrvRead->sHeader.usAcces	= DEVIO_ASYNCHRONE ;
		// RAZ des status
		memset(&psSrvRead->sHeader.sStatus,0,sizeof(_DEVIO_STATUS) ) ;
		
		if(bIncommingCall)
		{
			// suite à appel entrant
			psSrvRead->sHeader.sStatus.usEquipment = DEVIO_INCOMING_CALL;
		}

		//les HANDLE  sont inconnus puisque non sollicités,
		psSrvRead->hEquipmentHandle				= DEVIO_NO_HANDLE ;
		psSrvRead->hBlocHandle					= DEVIO_NO_HANDLE ;
		psSrvRead->sHeader.sPassport.ulNumBloc	= DEVIO_UNSIGNIFIANT;


		// Bloc associé aux informations de la requete IDENT
		strcpy(psSrvRead->aucBlocAddress, WIT_ADR_IDENT);
		// type d'I/O
		psSrvRead->usBlocTypeIO = DEVIO_INPUT ;

		usCmpData = 0 ;
		ulTailleInitData = sizeof(DEVIO_SRV_READ) +  (3 * sizeof(DEVIO_SRV_OBJECT));
		pucDataBuffer = (PCHAR)((PUCHAR)(psSrvRead) + ulTailleInitData) ;


		// Info identite de l'appareil WIT_ADR_IDENT_APP
		
		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est l'identite de l'appareil
			// pour adresse IDENT_APP
			// adresse 
			strcpy(psSrvRead->sObject[usCmpData].aucAddress, WIT_ADR_IDENT_APP);
			// la taille max
			psSrvRead->sObject[usCmpData].sValue.sBuffer.usLengthMax = 16;
			// le type 
			psSrvRead->sObject[usCmpData].usType = DEVIO_DATA_ARRAY;
			// le type IO
			psSrvRead->sObject[usCmpData].usTypeIO =  DEVIO_INPUT_OUTPUT;

			
			usLng = (USHORT)strlen(psChamps[usIndReq].acField )+1;
			// securite
			if(usLng <= psSrvRead->sObject[usCmpData].sValue.sBuffer.usLengthMax)
			{
				// init du pointeur de donnnee type tableau
				psSrvRead->sObject[usCmpData].sValue.sBuffer.pvData  = pucDataBuffer;
				// sauvegarder la valeur de l'identite de l'appareil
				strcpy((PCHAR)psSrvRead->sObject[usCmpData].sValue.sBuffer.pvData,psChamps[usIndReq].acField );
				psSrvRead->sObject[usCmpData].sValue.sBuffer.usLength = (USHORT)strlen(psChamps[usIndReq].acField )+1;
				psSrvRead->sObject[usCmpData].sValue.sBuffer.usObjectType = DEVIO_DATA_CHAR;
				// statut
				psSrvRead->sObject[usCmpData].usState = DEVIO_OK;

			}
			else
			{
				psSrvRead->sObject[usCmpData].usState = DEVIO_TOO_SMALL;
			}
		}
		else
		{
			usErreur = DEVIO_FRAMING_ERROR;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request IDENT for connection, Unable to find Identity ");

		}
		

		// on incremente le pointeur de donnee type tableau
		pucDataBuffer += psSrvRead->sObject[usCmpData].sValue.sBuffer.usLengthMax ;
		
		// Info version logicielle

		// on passe au champs suivant et à l'objet suivant
		usIndReq++;
		usCmpData += 1 ;

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est la version logicielle
			// pour adresse VERSION_LOG
			// adresse 
			strcpy(psSrvRead->sObject[usCmpData].aucAddress, WIT_ADR_VERSION_LOG);
			// la taille max
			psSrvRead->sObject[usCmpData].sValue.sBuffer.usLengthMax = 4;
			// le type 
			psSrvRead->sObject[usCmpData].usType = DEVIO_DATA_ARRAY;
			// le type IO
			psSrvRead->sObject[usCmpData].usTypeIO =  DEVIO_INPUT;

			
			usLng = (USHORT)strlen(psChamps[usIndReq].acField )+1;
			// securite
			if(usLng <= psSrvRead->sObject[usCmpData].sValue.sBuffer.usLengthMax)
			{
				// init du pointeur de donnnee type tableau
				psSrvRead->sObject[usCmpData].sValue.sBuffer.pvData  = pucDataBuffer;
				// sauvegarder la valeur de l'identite de l'appareil
				strcpy((PCHAR)psSrvRead->sObject[usCmpData].sValue.sBuffer.pvData,psChamps[usIndReq].acField );
				psSrvRead->sObject[usCmpData].sValue.sBuffer.usLength = (USHORT)strlen(psChamps[usIndReq].acField )+1;
				psSrvRead->sObject[usCmpData].sValue.sBuffer.usObjectType = DEVIO_DATA_CHAR;
				// statut
				psSrvRead->sObject[usCmpData].usState = DEVIO_OK;

			}
			else
			{
				psSrvRead->sObject[usCmpData].usState = DEVIO_TOO_SMALL;
			}
		}
		else
		{
			usErreur = DEVIO_FRAMING_ERROR;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request IDENT for connection, Unable to find Software Version ");
		}
		
		// on incremente le pointeur de donnee type tableau
		pucDataBuffer += psSrvRead->sObject[usCmpData].sValue.sBuffer.usLengthMax ;
		
		// Info type de l'appareil WIT_ADR_TYPE_APP

		// on passe au champs suivant et à l'objet suivant
		usIndReq++;
		usCmpData += 1 ;

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est le type de l'appareil en hexa
			// pour adresse WIT_ADR_TYPE_APP
			// adresse 
			strcpy(psSrvRead->sObject[usCmpData].aucAddress, WIT_ADR_TYPE_APP);
			// le type 
			psSrvRead->sObject[usCmpData].usType = DEVIO_DATA_USHORT;
			// le type IO
			psSrvRead->sObject[usCmpData].usTypeIO =  DEVIO_INPUT;

			sscanf(psChamps[usIndReq].acField,"%hx" , &usType); // atoi(psChamps[usIndReq].acField)

			// sauvegarder la valeur du type de l'appareil
			psSrvRead->sObject[usCmpData].sValue.us = usType;

			// statut
			psSrvRead->sObject[usCmpData].usState = DEVIO_OK;

		}
		else
		{
			usErreur = DEVIO_FRAMING_ERROR;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request IDENT for connection, Unable to find Type ");
		}
		

		// Info type de l'appareil WIT_ADR_TYPE_APP_LIB
		// c'est une traduction en texte du type exprimé en hexa
		// le libellé n'est pas remonté dans la trame

		// on passe à l'objet suivant
		usCmpData += 1 ;

		// objet d'adresse WIT_ADR_TYPE_APP_LIB
		// adresse 
		strcpy(psSrvRead->sObject[usCmpData].aucAddress, WIT_ADR_TYPE_APP_LIB);
		// la taille max
		psSrvRead->sObject[usCmpData].sValue.sBuffer.usLengthMax = 20;
		// le type 
		psSrvRead->sObject[usCmpData].usType = DEVIO_DATA_ARRAY;
		// le type IO
		psSrvRead->sObject[usCmpData].usTypeIO =  DEVIO_INPUT;

		
		// securite
		if(psSrvRead->sObject[usCmpData].sValue.sBuffer.usLengthMax >=MAX_LEN_TYPE_APP )
		{
			// init du pointeur de donnnee type tableau
			psSrvRead->sObject[usCmpData].sValue.sBuffer.pvData  = pucDataBuffer;
			// sauvegarder la valeur du type de l'appareil
			// suivant le type 
			switch(usType)
			{
			case 16:
				strcpy(psSrvRead->sObject[usCmpData].sValue.sBuffer.pvData, LIB_MONET2);
				psSrvRead->sObject[usCmpData].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_MONET2)+1);
				break;
			case 18:
				strcpy(psSrvRead->sObject[usCmpData].sValue.sBuffer.pvData, LIB_BIMONET);
				psSrvRead->sObject[usCmpData].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_BIMONET)+1);
				break;
			case 32:
				strcpy(psSrvRead->sObject[usCmpData].sValue.sBuffer.pvData, LIB_FORCE100);
				psSrvRead->sObject[usCmpData].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_FORCE100)+1);
				break;
			case 36:
				strcpy(psSrvRead->sObject[usCmpData].sValue.sBuffer.pvData, LIB_FORCEX);
				psSrvRead->sObject[usCmpData].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_FORCEX)+1);
				break;
			case 37:
				strcpy(psSrvRead->sObject[usCmpData].sValue.sBuffer.pvData, LIB_FORCEBIMODEM);
				psSrvRead->sObject[usCmpData].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_FORCEBIMODEM)+1);
				break;
			case 38:
				strcpy(psSrvRead->sObject[usCmpData].sValue.sBuffer.pvData, LIB_FORCEMINI);
				psSrvRead->sObject[usCmpData].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_FORCEMINI)+1);
				break;
			case 39:
				strcpy(psSrvRead->sObject[usCmpData].sValue.sBuffer.pvData, LIB_FORCEPLUS);
				psSrvRead->sObject[usCmpData].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_FORCEPLUS)+1);
				break;
			case 40:
				strcpy(psSrvRead->sObject[usCmpData].sValue.sBuffer.pvData, LIB_FORCEECO);
				psSrvRead->sObject[usCmpData].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_FORCEECO)+1);
				break;
			case 42:
				strcpy(psSrvRead->sObject[usCmpData].sValue.sBuffer.pvData, LIB_CLIP);
				psSrvRead->sObject[usCmpData].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_CLIP)+1);
				break;
			case 41:
				strcpy(psSrvRead->sObject[usCmpData].sValue.sBuffer.pvData, LIB_CLIPNANO);
				psSrvRead->sObject[usCmpData].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_CLIPNANO)+1);
				break;
			case 48:
				strcpy(psSrvRead->sObject[usCmpData].sValue.sBuffer.pvData, LIB_MODEMRTC);
				psSrvRead->sObject[usCmpData].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_MODEMRTC)+1);
				break;
			case 49:
				strcpy(psSrvRead->sObject[usCmpData].sValue.sBuffer.pvData, LIB_MODEMBUS);
				psSrvRead->sObject[usCmpData].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_MODEMBUS)+1);
				break;
			case 50:
				strcpy(psSrvRead->sObject[usCmpData].sValue.sBuffer.pvData, LIB_MODEMRADIO);
				psSrvRead->sObject[usCmpData].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_MODEMRADIO)+1);
				break;
			case 51:
				strcpy(psSrvRead->sObject[usCmpData].sValue.sBuffer.pvData, LIB_MODEMLS);
				psSrvRead->sObject[usCmpData].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_MODEMLS)+1);
				break;
			}

			psSrvRead->sObject[usCmpData].sValue.sBuffer.usObjectType = DEVIO_DATA_CHAR;
			// statut
			psSrvRead->sObject[usCmpData].usState = DEVIO_OK;

		}
		else
		{
			psSrvRead->sObject[usCmpData].usState = DEVIO_TOO_SMALL;
		}
		
		
		usCmpData += 1 ;

		// Nombre d'infos du bloc..
		psSrvRead->usNumberOfData = usCmpData ; 

		// adresse de l'équipement
		// on recopie l'adresse issue de la demande
		strcpy(psSrvRead->aucEquipmentAddress,
				psReqEquipment->sEquipment[0].aucAddress);
		DevIOGetTime(&sDevIOTime);

		for(usCmp = 0 ; usCmp < usCmpData ; usCmp++)
		{
			psSrvRead->sObject[usCmp].sTime = sDevIOTime;
		}

		// transmision des données vers le serveur
		DevIOReqSend((PSZ)sDevioIEWit.aucServerName,
							(USHORT)DEVIO_RID_UNSOLLICITED_READ,
							(PVOID)psSrvRead,
							usLenRequest ,
							(USHORT)DEVIO_PRIORITY_MIDLE_HIGHT);

		DevIOMemFree((PCHAR)psSrvRead);
	}
	else
	{
		usErreur = DEVIO_SYSTEM_ERROR;
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Allocation Memory Error");
	}


return(usErreur);
}


//----------------------------------------------------------------------------
//    FONCTION :
//       DevioWITDecodeRepIDENT()
//
//    DESCRIPTION :
//		traite la reponse IDENT lors de la phase de connexion
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		USHORT : StatusDevio
//
//----------------------------------------------------------------------------
USHORT DevioWITDecodeRepIDENT(PVOID pRequest,
						 PSZ pszPDUReceive,
						 USHORT usLenPDUReceive,PDEVIO_EQUIP_WIT pCtxEq)
{
	
	
BOOL	bResponseStatut = FALSE;
BOOL	bFindField;
USHORT	usErreur = DEVIO_OK ;	
USHORT	usIndReq = 0;		
USHORT	usNbChps, usLng;
CHAR	achAdresse[DEVIO_LEN_ADDRESS_EQUIPMENT+1];
PBYTE				pbyBuffer = NULL;
PBYTE				pbyTmp = NULL;
PWIT_FIELD_RECEIVE	psChamps = NULL;
PDEVIO_SRV_IOCTRL_EQUIPMENT psReqEquipment = NULL;
CHAR    achIdentClean[DEVIO_LEN_ADDRESS_EQUIPMENT+1];

	
	psReqEquipment = (PDEVIO_SRV_IOCTRL_EQUIPMENT)pRequest ;

	if (psReqEquipment->usNumberOfEquipment ==1)
	{

		// retirer le caract checksum,le caract separateur, caract de fin de trame
		if(usLenPDUReceive >3)
		{
			pszPDUReceive[usLenPDUReceive-3]=0 ; 

		}
		else
		{
			// erreur de longueur
			usErreur = DEVIO_FRAMING_ERROR;

			// @@ BG trace pour test
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Frame Error");

		}
		// si pas d'erreur
		if(usErreur == DEVIO_OK)
		{
			// trace
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Start Decoding Response IDENT for connection : lng %u",usLenPDUReceive);	
			strcpy(achAdresse, psReqEquipment->sEquipment[0].aucAddress);
	
			// si l'adresse de l'equipement a été renseignée au depart
			// donc le champs Requete se trouve decale du nb de chps concernant l'adresse eq
			// Ajout CF 01/08/2007 tenir compte du paramétrage de l'équipement
			if((strcmp(achAdresse, CH_INTTEROG)==0)||
			   (strstr(psReqEquipment->sEquipment[0].aucParameters,WIT_REQUETE_SANS_IDENTITE))||
			   (pCtxEq->bIncoming)	)
			{
				pbyBuffer = pszPDUReceive;
			}
			else
			{
				// Modif CF 20/11/07 : on ajoute des "" en début et fin d'adresse 
				usLng= (USHORT)strlen(achAdresse);
				ADDStartAndStopGuillemet(achAdresse,&usLng);


				if(sDevioIEWit.bySeparator == CAR_SPACE)
				{
					pbyBuffer = strstr(pszPDUReceive,achAdresse);
					if(pbyBuffer)
					{
						pbyBuffer = strchr(&pbyBuffer[strlen(achAdresse)],sDevioIEWit.bySeparator);
						if(pbyBuffer)
						{
							pbyBuffer++;
						}
						else
						{
							usErreur = DEVIO_FRAMING_ERROR;
							DevIOScreenMsg(DEVIO_SCR_RED,"\nERROR decoding not found first separator");
						}					
					}
					else
					{
						usErreur = DEVIO_FRAMING_ERROR;
						DevIOScreenMsg(DEVIO_SCR_RED,"\nERROR decoding Bad address");
					}

				}
				else
				{
					pbyBuffer = strchr(pszPDUReceive,sDevioIEWit.bySeparator);
					if(pbyBuffer)
					{
						pbyBuffer++;
					}
					else
					{
						usErreur = DEVIO_FRAMING_ERROR;
						DevIOScreenMsg(DEVIO_SCR_RED,"\nERROR decoding not found first separator");
					}				
				}
			
			}
		}	
		
		// si pas d'erreur
		if(usErreur == DEVIO_OK)
		{
		
			// Calcul du nombre de champs
			usNbChps = WITCalculNbChps((PCHAR)pbyBuffer,sDevioIEWit.bySeparator);
			
			if(usNbChps > 0)
			{
				// allocation du nb de champs
				psChamps = (PWIT_FIELD_RECEIVE)DevIOMemAlloc((usNbChps) * sizeof(WIT_FIELD_RECEIVE));

				if(psChamps )
				{
					bFindField = RecupereChamps((PCHAR)pbyBuffer
										,sDevioIEWit.bySeparator, usNbChps, psChamps);
					if (bFindField == FALSE )
					{
						// Erreur grave
						DevIOScreenMsg(DEVIO_SCR_RED,"\n Error to find fields in response IDENT for connexion !!!");
						usErreur = DEVIO_FRAMING_ERROR;
					}

				}
				else
				{
					usErreur = DEVIO_SYSTEM_ERROR;
					DevIOScreenMsg(DEVIO_SCR_RED,"\n Allocation Memory Error");
				}


			}
			else
			{
				// Erreur grave
				DevIOScreenMsg(DEVIO_SCR_RED,"\n Error to count fields in response IDENT for connexion !!!");
				usErreur = DEVIO_FRAMING_ERROR;
			}


		}	
		
		// si pas d'erreur
		if(usErreur == DEVIO_OK)
		{

			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Response Request IDENT for connection <%s> <%s>",
						psReqEquipment->sEquipment[0].aucAddress,
						psReqEquipment->sEquipment[0].aucEquipmentCallAddress) ;			

			if(usNbChps >= 4)
			{
				DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Response Request IDENT=%s",psChamps[1].acField); 
				cleanEndSpaceIdent(psChamps[1].acField,achIdentClean,DEVIO_LEN_ADDRESS_EQUIPMENT+1);
				if(strncmp(psReqEquipment->sEquipment[0].aucAddress, achIdentClean,strlen(achIdentClean))==0)
				{
					USHORT usData;

					//on dialogue avec le bon site!
					usErreur = WITSendServerIDENTUnsollicited(psReqEquipment,FALSE,psChamps,usNbChps); // FALSE = pas de statut INCOMING_CALL pour
																				// l'équipement

					sscanf( psChamps[3].acField, "%hx", &usData );
					pCtxEq->ucEquipType = (UCHAR)usData;
					if(pCtxEq->ucEquipType == 0x2C)
						pCtxEq->usTypeEqt = EASY ;
					sscanf( psChamps[2].acField, "%hd", &usData );
					pCtxEq->usVersion = usData;
				}
				else
				{
					usErreur = DEVIO_BAD_CONFIG;
				}
			}
			else
			{
				usErreur = DEVIO_FRAMING_ERROR;
			}
		}
	}

	else
	{
		usErreur = DEVIO_BAD_OBJECT;
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request IDENT for connection, Unable to Decode ");
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Number of equipments too big : %u", psReqEquipment->usNumberOfEquipment);
	}
	if(psChamps )
	{
		DevIOMemFree((PCHAR)psChamps);
	}
return(usErreur);

}

//----------------------------------------------------------------------------
//    FONCTION :
//       DevioWITFoundEqAddrWithIDENT()
//
//    DESCRIPTION :
//		traite la reponse IDENT en recherchant l'adresse de l'équipement
//		tournelors de la phase de connexion
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		USHORT : StatusDevio
//
//----------------------------------------------------------------------------
USHORT DevioWITFoundEqAddrWithIDENT(PSZ pszPDUReceive,
						 USHORT usLenPDUReceive,
						 PSZ pszEqAddress)
{
	
	
BOOL	bFindField;
USHORT	usErreur = DEVIO_OK ;
USHORT	usNbChps;
PWIT_FIELD_RECEIVE	psChamps = NULL;
//PSZ					pszSpace;

	
	// retirer le caract checksum,le caract separateur, caract de fin de trame
	if(usLenPDUReceive >3)
	{
		pszPDUReceive[usLenPDUReceive-3]=0 ; 

	}
	else
	{
		// erreur de longueur
		usErreur = DEVIO_FRAMING_ERROR;

		// @@ BG trace pour test
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Frame Error");

	}


	// si pas d'erreur
	if(usErreur == DEVIO_OK)
	{

		// l'adresse de l'equipement n'a pas été renseignée au depart
		// il n'est pas nécessaire de l'enlever
	
		// Calcul du nombre de champs
		usNbChps = WITCalculNbChps((PCHAR)pszPDUReceive,sDevioIEWit.bySeparator);
		
		if(usNbChps > 0)
		{
			// allocation du nb de champs
			psChamps = (PWIT_FIELD_RECEIVE)DevIOMemAlloc((usNbChps) * sizeof(WIT_FIELD_RECEIVE));

			if(psChamps )
			{
				bFindField = RecupereChamps((PCHAR)pszPDUReceive
									,sDevioIEWit.bySeparator, usNbChps, psChamps);
				if (bFindField )
				{
					DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Response Request IDENT for incoming connection ");
					
					// Modif CF 20/11/07 : on ne met plus des "" en début et fin d'adresse 
/*					pszSpace = strchr(psChamps[1].acField,' ');
					if(pszSpace != NULL)
					{
						sprintf(pszEqAddress,"%c%s%c",
								CAR_GUILLEMET,
								psChamps[1].acField,
								CAR_GUILLEMET);
					}
					else
					{
						// sauvegarde pour affectation de l'adresse equipement
						strcpy(pszEqAddress, psChamps[1].acField);
					}
*/	
					// sauvegarde pour affectation de l'adresse equipement
					strcpy(pszEqAddress, psChamps[1].acField);

				}
				else
				{
					// Erreur grave
					DevIOScreenMsg(DEVIO_SCR_RED,"\n Error to find fields in response IDENT for incoming connexion !!!");
					usErreur = DEVIO_FRAMING_ERROR;
				}

			}
			else
			{
				usErreur = DEVIO_SYSTEM_ERROR;
				DevIOScreenMsg(DEVIO_SCR_RED,"\n Allocation Memory Error");
			}


		}
		else
		{
			// Erreur grave
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Error to count fields in response IDENT for incoming connexion !!!");
			usErreur = DEVIO_FRAMING_ERROR;
		}


	}	
		
	if(psChamps )
	{
		DevIOMemFree((PCHAR)psChamps);
	}

return(usErreur);

}


//----------------------------------------------------------------------------
//    FONCTION :
//       WITSendServerACCESUnsollicited()
//
//    DESCRIPTION :
//		on crée une remontée non sollicitée de données, pour le serveur
//		pour traiter la reponse ACCES lors de la phase de connexion
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		USHORT : StatusDevio
//
//----------------------------------------------------------------------------
USHORT WITSendServerACCESUnsollicited(PDEVIO_SRV_IOCTRL_EQUIPMENT psRequest,
									  BOOL bIncommingCall, 
									  PWIT_FIELD_RECEIVE psChamps,
									  USHORT usNbChamps)
{
USHORT usErreur = DEVIO_OK ;
PDEVIO_SRV_READ psSrvRead;
USHORT usLenRequest, usLng, i;
USHORT usCmpData,usCmp ;
_DEVIO_TIME sDevIOTime;
USHORT usIndReq = 3; // 1er champ vaut STATUT, on l'ignore, suivi de 000 OK
ULONG ulTailleInitData;
PUCHAR pucDataBuffer;
CHAR achCodeAcces[WIT_LEN_CODE_ACCES+1];

	// allocation complete de la requete
	// DEVIO_SRV_READ + 10 elts (donc 9 car premier compris dans la structure DEVIO_SRV_READ)
	// + la taille max des elts de type ARRAY cad :
	// 9 caractere pour le code acces
	// car l'objet WIT_ADR_CODE_ACCES est mis à jour
	// même s'il nest pas remonté dans la requete

	usLenRequest = sizeof(DEVIO_SRV_READ) +  (9 * sizeof(DEVIO_SRV_OBJECT)) + 9;

	psSrvRead = (PDEVIO_SRV_READ)DevIOMemAlloc(usLenRequest) ;

	if(psSrvRead)
	{
		memset(&psSrvRead->sHeader,0,sizeof(psSrvRead->sHeader));

		// type lecture ASYNCHRONE
		psSrvRead->sHeader.usAcces	= DEVIO_ASYNCHRONE ;
		// RAZ des status
		memset(&psSrvRead->sHeader.sStatus,0,sizeof(_DEVIO_STATUS) ) ;
		
		if(bIncommingCall)
		{
			// suite à appel entrant
			psSrvRead->sHeader.sStatus.usEquipment = DEVIO_INCOMING_CALL;
		}

		//les HANDLE  sont inconnus puisque non sollicités,
		psSrvRead->hEquipmentHandle				= DEVIO_NO_HANDLE ;
		psSrvRead->hBlocHandle					= DEVIO_NO_HANDLE ;
		psSrvRead->sHeader.sPassport.ulNumBloc	= DEVIO_UNSIGNIFIANT;


		// Bloc associé aux informations de la requete ACCES
		strcpy(psSrvRead->aucBlocAddress, WIT_ADR_ACCES_SYSTEME);
		// type d'I/O
		psSrvRead->usBlocTypeIO = DEVIO_INPUT_OUTPUT ;

		usCmpData = 0 ;
		ulTailleInitData = sizeof(DEVIO_SRV_READ) +  (9 * sizeof(DEVIO_SRV_OBJECT));
		pucDataBuffer = (PCHAR)((PUCHAR)(psSrvRead) + ulTailleInitData) ;

		// Code d'accès 
		// pour adresse WIT_ADR_CODE_ACCES
		// adresse 
		strcpy(psSrvRead->sObject[usCmpData].aucAddress, WIT_ADR_CODE_ACCES);
		// le type 
		psSrvRead->sObject[usCmpData].usType = DEVIO_DATA_ARRAY;
		// le type IO
		psSrvRead->sObject[usCmpData].usTypeIO =  DEVIO_INPUT_OUTPUT;

		// init du pointeur de donnnee type tableau
		psSrvRead->sObject[usCmpData].sValue.sBuffer.pvData  = pucDataBuffer;

		// la taille max
		psSrvRead->sObject[usCmpData].sValue.sBuffer.usLengthMax = WIT_LEN_CODE_ACCES+1;

		// sauvegarder la valeur du Code d'accès

		// extraire le code d'acces dans le paramètre de la structure Equipement (aucUser) ou dans le champs PARAM
		// dans l'avenir ExtraireCodeAcces(psReqEquipment->sEquipment[0].aucUser, psReqEquipment->sEquipment[0].aucParameters,achCodeAcces )
		if(ExtraireCodeAcces(psRequest->sEquipment[0].aucParameters,
							achCodeAcces ))
		{
			usLng = (USHORT)strlen(achCodeAcces )+1;
			// securite
			if(usLng <= psSrvRead->sObject[usCmpData].sValue.sBuffer.usLengthMax)
			{
				// init du pointeur de donnnee type tableau
				psSrvRead->sObject[usCmpData].sValue.sBuffer.pvData  = pucDataBuffer;
				// sauvegarder la valeur de l'identite de l'appareil
				strcpy((PCHAR)psSrvRead->sObject[usCmpData].sValue.sBuffer.pvData,achCodeAcces );
				psSrvRead->sObject[usCmpData].sValue.sBuffer.usLength = usLng;
				psSrvRead->sObject[usCmpData].sValue.sBuffer.usObjectType = DEVIO_DATA_CHAR;

				// statut
				psSrvRead->sObject[usCmpData].usState = DEVIO_OK;

			}
			else
			{
				psSrvRead->sObject[usCmpData].usState = DEVIO_TOO_SMALL;
			}
		}


		// on passe à l'objet suivant
		usCmpData += 1 ;

		// Info  niveau d'accès 
		
		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est le niveau d'accès
			// pour adresse WIT_ADR_NIVEAU_ACCES
			// adresse 
			strcpy(psSrvRead->sObject[usCmpData].aucAddress, WIT_ADR_NIVEAU_ACCES);
			// le type 
			psSrvRead->sObject[usCmpData].usType = DEVIO_DATA_USHORT;
			// le type IO
			psSrvRead->sObject[usCmpData].usTypeIO =  DEVIO_INPUT;

			// sauvegarder la valeur du niveau d'accès
			psSrvRead->sObject[usCmpData].sValue.us = atoi(psChamps[usIndReq].acField);


			// on passe au champs suivant et à l'objet suivant
			usIndReq++;
			usCmpData += 1 ;

			// securite
			if(usIndReq < usNbChamps)
			{
				// les champs suivants sont les zones associées
				// pour l'adresse WIT_ADR_ZONE_A_ACCES
				// adresse 
				strcpy(psSrvRead->sObject[usCmpData].aucAddress, WIT_ADR_ZONE_A_ACCES);
				// le type 
				psSrvRead->sObject[usCmpData].usType = DEVIO_DATA_BOOL;
				// le type IO
				psSrvRead->sObject[usCmpData].usTypeIO =  DEVIO_INPUT;

				// sauvegarder la valeur de la zone associée
				psSrvRead->sObject[usCmpData].sValue.b = FALSE;
				usLng = (USHORT)strlen(psChamps[usIndReq].acField );

				for (i=0; i<usLng ; i++)
				{
					if((psChamps[usIndReq].acField[i] == 'A') ||
						(psChamps[usIndReq].acField[i] == 'a'))
					{
						psSrvRead->sObject[usCmpData].sValue.b = TRUE;
					}
				}

				
				// on passe à l'objet suivant
				usCmpData += 1 ;
		
				// pour l'adresse WIT_ADR_ZONE_B_ACCES
				// adresse 
				strcpy(psSrvRead->sObject[usCmpData].aucAddress, WIT_ADR_ZONE_B_ACCES);
				// le type 
				psSrvRead->sObject[usCmpData].usType = DEVIO_DATA_BOOL;
				// le type IO
				psSrvRead->sObject[usCmpData].usTypeIO =  DEVIO_INPUT;

				// sauvegarder la valeur de la zone associée
				psSrvRead->sObject[usCmpData].sValue.b = FALSE;
				usLng = (USHORT)strlen(psChamps[usIndReq].acField );

				for (i=0; i<usLng ; i++)
				{
					if((psChamps[usIndReq].acField[i] == 'B') ||
						(psChamps[usIndReq].acField[i] == 'b'))
					{
						psSrvRead->sObject[usCmpData].sValue.b = TRUE;
					}
				}
				
		
				// on passe à l'objet suivant
				usCmpData += 1 ;
		
				// pour l'adresse WIT_ADR_ZONE_C_ACCES
				// adresse 
				strcpy(psSrvRead->sObject[usCmpData].aucAddress, WIT_ADR_ZONE_C_ACCES);
				// le type 
				psSrvRead->sObject[usCmpData].usType = DEVIO_DATA_BOOL;
				// le type IO
				psSrvRead->sObject[usCmpData].usTypeIO =  DEVIO_INPUT;

				// sauvegarder la valeur de la zone associée
				psSrvRead->sObject[usCmpData].sValue.b = FALSE;
				usLng = (USHORT)strlen(psChamps[usIndReq].acField );

				for (i=0; i<usLng ; i++)
				{
					if((psChamps[usIndReq].acField[i] == 'C') ||
						(psChamps[usIndReq].acField[i] == 'c'))
					{
						psSrvRead->sObject[usCmpData].sValue.b = TRUE;
					}
				}
				
		
				// on passe à l'objet suivant
				usCmpData += 1 ;
		
				// pour l'adresse WIT_ADR_ZONE_D_ACCES
				// adresse 
				strcpy(psSrvRead->sObject[usCmpData].aucAddress, WIT_ADR_ZONE_D_ACCES);
				// le type 
				psSrvRead->sObject[usCmpData].usType = DEVIO_DATA_BOOL;
				// le type IO
				psSrvRead->sObject[usCmpData].usTypeIO =  DEVIO_INPUT;

				// sauvegarder la valeur de la zone associée
				psSrvRead->sObject[usCmpData].sValue.b = FALSE;
				usLng = (USHORT)strlen(psChamps[usIndReq].acField );

				for (i=0; i<usLng ; i++)
				{
					if((psChamps[usIndReq].acField[i] == 'D') ||
						(psChamps[usIndReq].acField[i] == 'd'))
					{
						psSrvRead->sObject[usCmpData].sValue.b = TRUE;
					}
				}
				
		
				// on passe à l'objet suivant
				usCmpData += 1 ;
		
				// pour l'adresse WIT_ADR_ZONE_E_ACCES
				// adresse 
				strcpy(psSrvRead->sObject[usCmpData].aucAddress, WIT_ADR_ZONE_E_ACCES);
				// le type 
				psSrvRead->sObject[usCmpData].usType = DEVIO_DATA_BOOL;
				// le type IO
				psSrvRead->sObject[usCmpData].usTypeIO =  DEVIO_INPUT;

				// sauvegarder la valeur de la zone associée
				psSrvRead->sObject[usCmpData].sValue.b = FALSE;
				usLng = (USHORT)strlen(psChamps[usIndReq].acField );

				for (i=0; i<usLng ; i++)
				{
					if((psChamps[usIndReq].acField[i] == 'E') ||
						(psChamps[usIndReq].acField[i] == 'e'))
					{
						psSrvRead->sObject[usCmpData].sValue.b = TRUE;
					}
				}
				
		
				// on passe à l'objet suivant
				usCmpData += 1 ;
		
				// pour l'adresse WIT_ADR_ZONE_F_ACCES
				// adresse 
				strcpy(psSrvRead->sObject[usCmpData].aucAddress, WIT_ADR_ZONE_F_ACCES);
				// le type 
				psSrvRead->sObject[usCmpData].usType = DEVIO_DATA_BOOL;
				// le type IO
				psSrvRead->sObject[usCmpData].usTypeIO =  DEVIO_INPUT;

				// sauvegarder la valeur de la zone associée
				psSrvRead->sObject[usCmpData].sValue.b = FALSE;
				usLng = (USHORT)strlen(psChamps[usIndReq].acField );

				for (i=0; i<usLng ; i++)
				{
					if((psChamps[usIndReq].acField[i] == 'F') ||
						(psChamps[usIndReq].acField[i] == 'f'))
					{
						psSrvRead->sObject[usCmpData].sValue.b = TRUE;
					}
				}
				
		
				// on passe à l'objet suivant
				usCmpData += 1 ;
		
				// pour l'adresse WIT_ADR_ZONE_G_ACCES
				// adresse 
				strcpy(psSrvRead->sObject[usCmpData].aucAddress, WIT_ADR_ZONE_G_ACCES);
				// le type 
				psSrvRead->sObject[usCmpData].usType = DEVIO_DATA_BOOL;
				// le type IO
				psSrvRead->sObject[usCmpData].usTypeIO =  DEVIO_INPUT;

				// sauvegarder la valeur de la zone associée
				psSrvRead->sObject[usCmpData].sValue.b = FALSE;
				usLng = (USHORT)strlen(psChamps[usIndReq].acField );

				for (i=0; i<usLng ; i++)
				{
					if((psChamps[usIndReq].acField[i] == 'G') ||
						(psChamps[usIndReq].acField[i] == 'g'))
					{
						psSrvRead->sObject[usCmpData].sValue.b = TRUE;
					}
				}
				
		
				// on passe à l'objet suivant
				usCmpData += 1 ;
		
				// pour l'adresse WIT_ADR_ZONE_H_ACCES
				// adresse 
				strcpy(psSrvRead->sObject[usCmpData].aucAddress, WIT_ADR_ZONE_H_ACCES);
				// le type 
				psSrvRead->sObject[usCmpData].usType = DEVIO_DATA_BOOL;
				// le type IO
				psSrvRead->sObject[usCmpData].usTypeIO =  DEVIO_INPUT;

				// sauvegarder la valeur de la zone associée
				psSrvRead->sObject[usCmpData].sValue.b = FALSE;
				usLng = (USHORT)strlen(psChamps[usIndReq].acField );

				for (i=0; i<usLng ; i++)
				{
					if((psChamps[usIndReq].acField[i] == 'H') ||
						(psChamps[usIndReq].acField[i] == 'h'))
					{
						psSrvRead->sObject[usCmpData].sValue.b = TRUE;
					}
				}
				
				// une donnée en plus
				usCmpData += 1 ;
			}
			else
			{
				usErreur = DEVIO_FRAMING_ERROR;
				DevIOScreenMsg(DEVIO_SCR_RED,"\n Response ACCES for connection : unable to find areas ABC...");
			}
		

		}
		else
		{
			usErreur = DEVIO_FRAMING_ERROR;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Response ACCES for connection : unable to find level acces");
		}
		// Nombre d'infos du bloc..
		psSrvRead->usNumberOfData = usCmpData ; 

		// adresse de l'équipement
		strcpy(psSrvRead->aucEquipmentAddress,
							psRequest->sEquipment[0].aucAddress);
	
		DevIOGetTime(&sDevIOTime);

		for(usCmp = 0 ; usCmp < usCmpData ; usCmp++)
		{
			psSrvRead->sObject[usCmp].sTime = sDevIOTime;
			psSrvRead->sObject[usCmp].usState = DEVIO_OK;
		}

		// transmision des données vers le serveur
		DevIOReqSend((PSZ)sDevioIEWit.aucServerName,
							(USHORT)DEVIO_RID_UNSOLLICITED_READ,
							(PVOID)psSrvRead,
							usLenRequest ,
							(USHORT)DEVIO_PRIORITY_MIDLE_HIGHT);

		DevIOMemFree((PCHAR)psSrvRead);
	}
	else
	{
		usErreur = DEVIO_SYSTEM_ERROR;
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Allocation Memory Error");
	}


return(usErreur);
}

//----------------------------------------------------------------------------
//    FONCTION :
//       DevioWITDecodeRepACCES()
//
//    DESCRIPTION :
//		traite la reponse ACCES lors de la phase de connexion
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		USHORT : StatusDevio
//
//----------------------------------------------------------------------------
USHORT DevioWITDecodeRepACCES(PVOID pRequest,
						 PSZ pszPDUReceive,
						 USHORT usLenPDUReceive,
						 PDEVIO_EQUIP_WIT pCtxEq)
{
	
	
BOOL	bResponseStatut = FALSE;
BOOL	bFindField;
USHORT	usErreur = DEVIO_OK, usStateWIT ;	
USHORT	usIndReq = 0;		
USHORT	usNbChps, usLng;
CHAR	achAdresse[DEVIO_LEN_ADDRESS_EQUIPMENT+1];
PBYTE				pbyBuffer = NULL;			
PBYTE				pbyTmp = NULL;
PWIT_FIELD_RECEIVE	psChamps = NULL;
PDEVIO_SRV_IOCTRL_EQUIPMENT psReqEquipment = NULL;

	
	psReqEquipment = (PDEVIO_SRV_IOCTRL_EQUIPMENT)pRequest ;

	if (psReqEquipment->usNumberOfEquipment ==1)
	{
		
		// retirer le caract checksum,le caract separateur, caract de fin de trame
		if(usLenPDUReceive >3)
		{
			pszPDUReceive[usLenPDUReceive-3]=0 ; 

		}
		else
		{
			// erreur de longueur
			usErreur = DEVIO_FRAMING_ERROR;

			// @@ BG trace pour test
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Frame Error");

		}
		// si pas d'erreur
		if(usErreur == DEVIO_OK)
		{
			// trace
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Start Decoding Response ACCES for connection : lng %u",usLenPDUReceive);	
			strcpy(achAdresse, psReqEquipment->sEquipment[0].aucAddress);
	
			// si l'adresse de l'equipement a été renseignée au depart
			// donc le champs Requete se trouve decale du nb de chps concernant l'adresse eq
			// Ajout CF 01/08/2007 tenir compte du paramétrage de l'équipement
			if( (strcmp(achAdresse, CH_INTTEROG)==0)||
				(strstr(psReqEquipment->sEquipment[0].aucParameters,WIT_REQUETE_SANS_IDENTITE))||
				(pCtxEq->bIncoming)	)
			{
				pbyBuffer = pszPDUReceive;
			}
			else
			{
				// Modif CF 20/11/07 : on ajoute des "" en début et fin d'adresse 
				usLng = (USHORT)strlen(achAdresse);
				ADDStartAndStopGuillemet(achAdresse,&usLng);
				
				if(sDevioIEWit.bySeparator == CAR_SPACE)
				{
					pbyBuffer = strstr(pszPDUReceive,achAdresse);
					if(pbyBuffer)
					{
						pbyBuffer = strchr(&pbyBuffer[strlen(achAdresse)],sDevioIEWit.bySeparator);
						if(pbyBuffer)
						{
							pbyBuffer++;
						}
						else
						{
							usErreur = DEVIO_FRAMING_ERROR;
							DevIOScreenMsg(DEVIO_SCR_RED,"\nERROR decoding not found first separator");
						}					
					}
					else
					{
						usErreur = DEVIO_FRAMING_ERROR;
						DevIOScreenMsg(DEVIO_SCR_RED,"\nERROR decoding Bad address");
					}

				}
				else
				{
					pbyBuffer = strchr(pszPDUReceive,sDevioIEWit.bySeparator);
					if(pbyBuffer)
					{
						pbyBuffer++;
					}
					else
					{
						usErreur = DEVIO_FRAMING_ERROR;
						DevIOScreenMsg(DEVIO_SCR_RED,"\nERROR decoding not found first separator");
					}				
				}
			
			}
		}	
		
		// si pas d'erreur
		if(usErreur == DEVIO_OK)
		{
		
			// Calcul du nombre de champs
			usNbChps = WITCalculNbChps((PCHAR)pbyBuffer,sDevioIEWit.bySeparator);
			
			if(usNbChps > 0)
			{
				// allocation du nb de champs
				psChamps = (PWIT_FIELD_RECEIVE)DevIOMemAlloc((usNbChps) * sizeof(WIT_FIELD_RECEIVE));

				if(psChamps )
				{
					bFindField = RecupereChamps((PCHAR)pbyBuffer
										,sDevioIEWit.bySeparator, usNbChps, psChamps);
					if (bFindField == FALSE )
					{
						// Erreur grave
						DevIOScreenMsg(DEVIO_SCR_RED,"\n Error to find fields in response ACCES for connexion !!!");
						usErreur = DEVIO_FRAMING_ERROR;
					}

				}
				else
				{
					usErreur = DEVIO_SYSTEM_ERROR;
					DevIOScreenMsg(DEVIO_SCR_RED,"\n Allocation Memory Error");
				}


			}
			else
			{
				// Erreur grave
				DevIOScreenMsg(DEVIO_SCR_RED,"\n Error to count fields in response ACCES for connexion !!!");
				usErreur = DEVIO_FRAMING_ERROR;
			}


		}	
		
		// si pas d'erreur
		if(usErreur == DEVIO_OK)
		{

			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Response Request ACCES for connection <%s> <%s>",
						psReqEquipment->sEquipment[0].aucAddress,
						psReqEquipment->sEquipment[0].aucEquipmentCallAddress) ;			

			
			// REPONSE : STATUT 000 OK ou STATUT 132 acces interdit
			// suivi du niveau d'acces et des zones associées (pour le clip uniquement)
			if(_stricmp(psChamps[usIndReq].acField ,WIT_STATUT) == 0) // 1er champ
			{
				// on continue et on passe au champs suivant
				usIndReq++;

				// code statut WIT
				usStateWIT = atoi(psChamps[usIndReq].acField);

				DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Statut for ACCES Response : %d",usStateWIT);

				if(usStateWIT == 0)
				{
					// Pour le CLIP, 
					if (usNbChps >=4)
					{
						if(pCtxEq->usTypeEqt != EASY)
							usErreur = WITSendServerACCESUnsollicited(psReqEquipment,
																FALSE,	// FALSE = pas de statut INCOMMING_CALL pour l'équipement
																psChamps,
																usNbChps); 
					}
				}
				else
				{
					// code statut Devio
					usErreur = WITReturnStatusDevio(usStateWIT );
				}
			
			}
			else
			{
				// mauvaise réponse ou mauvais décodage
				usErreur = DEVIO_FRAMING_ERROR;
				DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request ACCES for connection, Unable to find STATUT ");
			}
			
			
		}
	}

	else
	{
		usErreur = DEVIO_FRAMING_ERROR;
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request ACCES for connection, Unable to Decode ");
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Number of equipments too big : %u", psReqEquipment->usNumberOfEquipment);
	}

	if(psChamps )
	{
		DevIOMemFree((PCHAR)psChamps);
	}

return(usErreur);

}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITDecodePDURACCES()
//
//    DESCRIPTION :
//		traite la reponse ACCES
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		USHORT : StatusDevio
//
//----------------------------------------------------------------------------
USHORT WITDecodePDURACCES (PDEVIO_SRV_READWRITE psSrvReadWrite,
						 PWIT_FIELD_RECEIVE psChamps,
						 USHORT usNbChamps)
{

USHORT usErreur = DEVIO_OK;
USHORT	usStateWIT ;
USHORT	usInd,i;	
USHORT usIndReq = 0; 
USHORT	usLng;
	
	// REPONSE : STATUT 000 OK ou STATUT 132 acces interdit
	// suivi du niveau d'acces et des zones associées (pour le clip uniquement)
	if(_stricmp(psChamps[usIndReq].acField ,WIT_STATUT) == 0) // 1er champ
	{
		// on continue et on passe au champs suivant
		usIndReq++;

		// code statut WIT
		usStateWIT = atoi(psChamps[usIndReq].acField);

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Statut for ACCES Response : %d",usStateWIT);

		if(usStateWIT == 0)
		{
			// Pour le CLIP, 
			if (usNbChamps >=4)
			{
				// on passe au champs suivant
				usIndReq++;
				usIndReq++;

				// securite
				if(usIndReq < usNbChamps)
				{
					// le champ suivant est le niveau d'acces
					// il faut rechercher dans les donnees du bloc, la donnee ayant 
					// pour adresse NIVEAU_ACCES
					if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_NIVEAU_ACCES,&usInd))
					{
						psSrvReadWrite->sObject[usInd].sValue.us = atoi(psChamps[usIndReq].acField);
						psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
					}
				}

				// passer au champs suivant
				usIndReq++;

				// securite
				if(usIndReq < usNbChamps)
				{
					// il faut rechercher dans les donnees du bloc, la donnee ayant 
					// pour adresse ADR_ZONE_A
					if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_ZONE_A_ACCES,&usInd))
					{
						psSrvReadWrite->sObject[usInd].sValue.b = FALSE;
						usLng = (USHORT)strlen(psChamps[usIndReq].acField );

						for (i=0; i<usLng ; i++)
						{
							if((psChamps[usIndReq].acField[i] == 'A') ||
								(psChamps[usIndReq].acField[i] == 'a'))
							{
								psSrvReadWrite->sObject[usInd].sValue.b = TRUE;
								psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
							}
						}
					}
					// il faut rechercher dans les donnees du bloc, la donnee ayant 
					// pour adresse ADR_ZONE_B
					if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_ZONE_B_ACCES,&usInd))
					{
						psSrvReadWrite->sObject[usInd].sValue.b = FALSE;
						usLng = (USHORT)strlen(psChamps[usIndReq].acField );

						for (i=0; i<usLng ; i++)
						{
							if((psChamps[usIndReq].acField[i] == 'B') ||
								(psChamps[usIndReq].acField[i] == 'b'))
							{
								psSrvReadWrite->sObject[usInd].sValue.b = TRUE;
								psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
							}
						}
					}
					// il faut rechercher dans les donnees du bloc, la donnee ayant 
					// pour adresse ADR_ZONE_C
					if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_ZONE_C_ACCES,&usInd))
					{
						psSrvReadWrite->sObject[usInd].sValue.b = FALSE;
						usLng = (USHORT)strlen(psChamps[usIndReq].acField );

						for (i=0; i<usLng ; i++)
						{
							if((psChamps[usIndReq].acField[i] == 'C') ||
								(psChamps[usIndReq].acField[i] == 'c'))
							{
								psSrvReadWrite->sObject[usInd].sValue.b = TRUE;
								psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
							}
						}
					}
					// il faut rechercher dans les donnees du bloc, la donnee ayant 
					// pour adresse ADR_ZONE_D
					if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_ZONE_D_ACCES,&usInd))
					{
						psSrvReadWrite->sObject[usInd].sValue.b = FALSE;
						usLng = (USHORT)strlen(psChamps[usIndReq].acField );

						for (i=0; i<usLng ; i++)
						{
							if((psChamps[usIndReq].acField[i] == 'D') ||
								(psChamps[usIndReq].acField[i] == 'd'))
							{
								psSrvReadWrite->sObject[usInd].sValue.b = TRUE;
								psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
							}
						}
					}
					// il faut rechercher dans les donnees du bloc, la donnee ayant 
					// pour adresse ADR_ZONE_E
					if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_ZONE_E_ACCES,&usInd))
					{
						psSrvReadWrite->sObject[usInd].sValue.b = FALSE;
						usLng = (USHORT)strlen(psChamps[usIndReq].acField );

						for (i=0; i<usLng ; i++)
						{
							if((psChamps[usIndReq].acField[i] == 'E') ||
								(psChamps[usIndReq].acField[i] == 'e'))
							{
								psSrvReadWrite->sObject[usInd].sValue.b = TRUE;
								psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
							}
						}
					}
					// il faut rechercher dans les donnees du bloc, la donnee ayant 
					// pour adresse ADR_ZONE_F
					if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_ZONE_F_ACCES,&usInd))
					{
						psSrvReadWrite->sObject[usInd].sValue.b = FALSE;
						usLng = (USHORT)strlen(psChamps[usIndReq].acField );

						for (i=0; i<usLng ; i++)
						{
							if((psChamps[usIndReq].acField[i] == 'F') ||
								(psChamps[usIndReq].acField[i] == 'f'))
							{
								psSrvReadWrite->sObject[usInd].sValue.b = TRUE;
								psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
							}
						}
					}
					// il faut rechercher dans les donnees du bloc, la donnee ayant 
					// pour adresse ADR_ZONE_G
					if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_ZONE_G_ACCES,&usInd))
					{
						psSrvReadWrite->sObject[usInd].sValue.b = FALSE;
						usLng = (USHORT)strlen(psChamps[usIndReq].acField );

						for (i=0; i<usLng ; i++)
						{
							if((psChamps[usIndReq].acField[i] == 'G') ||
								(psChamps[usIndReq].acField[i] == 'g'))
							{
								psSrvReadWrite->sObject[usInd].sValue.b = TRUE;
								psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
							}
						}
					}
					// il faut rechercher dans les donnees du bloc, la donnee ayant 
					// pour adresse ADR_ZONE_H
					if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_ZONE_H_ACCES,&usInd))
					{
						psSrvReadWrite->sObject[usInd].sValue.b = FALSE;
						usLng = (USHORT)strlen(psChamps[usIndReq].acField );

						for (i=0; i<usLng ; i++)
						{
							if((psChamps[usIndReq].acField[i] == 'H') ||
								(psChamps[usIndReq].acField[i] == 'h'))
							{
								psSrvReadWrite->sObject[usInd].sValue.b = TRUE;
								psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
							}
						}
					}
				}


			}
		
		}
		else
		{
			// code statut Devio
			usErreur = WITReturnStatusDevio(usStateWIT );
		}
	
	}
	else
	{
		// mauvaise réponse ou mauvais décodage
		usErreur = DEVIO_FRAMING_ERROR;
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request ACCES, Unable to find STATUT ");
	}
		
		
return(usErreur);

}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITDecodePDURACTIF()
//
//    DESCRIPTION :
//		traite la reponse ACTIF
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		USHORT : StatusDevio
//
//----------------------------------------------------------------------------
USHORT WITDecodePDURACTIF (PDEVIO_SRV_READWRITE psSrvReadWrite,
						 PWIT_FIELD_RECEIVE psChamps,
						 USHORT usNbChamps)
{

USHORT usErreur = DEVIO_OK;
USHORT	usInd;	
USHORT usIndReq = 0;   
	
	// REPONSE : ACTIF=|SEPARATOR|Syntaxe du lien|SEPARATOR|Etat du lien
	// Ajout CF 05/08/07 pour sécurité
	// on teste le premier champs
	if((psChamps[usIndReq].acField[0] == 'A') || (psChamps[usIndReq].acField[0] == 'a'))
	{
		// on continue
		usIndReq = 2; // on ignore les 2 premiers champs
	
		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est l'etat du lien
			// il faut rechercher dans les donnees du bloc, la donnee ayant 
			// pour adresse ETAT
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_ETAT_ACTIF,&usInd))
			{
				if((psChamps[usIndReq].acField[0] == 'A') ||
					(psChamps[usIndReq].acField[0] == 'a'))
				{
					psSrvReadWrite->sObject[usInd].sValue.b = TRUE;
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
				else if ((psChamps[usIndReq].acField[0] == 'I') ||
					(psChamps[usIndReq].acField[0] == 'i'))
				{
					psSrvReadWrite->sObject[usInd].sValue.b = FALSE;
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
				else
				{
					// erreur
					usErreur = DEVIO_BAD_CONFIG;
					DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request ACTIF, bad value : %s ", &psChamps[usIndReq].acField[0]);
				}
			}
		}
		else
		{
			// mauvaise réponse ou mauvais décodage
			usErreur = DEVIO_FRAMING_ERROR;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request ACTIF, Unable to find LINK ");
		}
		
	}
	else
	{
		// trame non attendu
		usErreur = DEVIO_FRAMING_ERROR;
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request ACTIF= expected");
	}
		
return(usErreur);

}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITDecodePDURAPPLIC()
//
//    DESCRIPTION :
//		traite la reponse APPLIC
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		USHORT : StatusDevio
//
//----------------------------------------------------------------------------
USHORT WITDecodePDURAPPLIC (PDEVIO_SRV_READWRITE psSrvReadWrite,
						 PWIT_FIELD_RECEIVE psChamps,
						 USHORT usNbChamps)
{

USHORT usErreur = DEVIO_OK;
USHORT	usInd;	
USHORT usIndReq = 0;   
USHORT	usLng;
	
	// REPONSE : // APPLIC=|SEPARATOR|Lettre pour le port|SEPARATOR|Numero application|SEPARATOR|Libellé application

	// Ajout CF 05/08/07 pour sécurité
	// on teste le premier champs
	if((psChamps[usIndReq].acField[0] == 'A') || (psChamps[usIndReq].acField[0] == 'a'))
	{
		// on continue
		usIndReq = 1; // on ignore le premier champs

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est le numéro de port
			// il faut rechercher dans les donnees du bloc, la donnee ayant 
			// pour adresse APPLIC_PORT
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_APPLIC_PORT,&usInd))
			{
				// sauvegarder le numero d'application
				psSrvReadWrite->sObject[usInd].sValue.c = psChamps[usIndReq].acField[0];
				psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request APPLIC, Unable to find APPLIC_PORT ");
		}

		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est le numéro d'application
			// il faut rechercher dans les donnees du bloc, la donnee ayant 
			// pour adresse APPLIC_NUM
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_APPLIC_NUM,&usInd))
			{
				usLng = (USHORT)strlen(psChamps[usIndReq].acField )+1;
				// securite
				if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
					(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
				{
					// sauvegarder le numero d'application
					strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData,psChamps[usIndReq].acField );
					psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(psChamps[usIndReq].acField )+1);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
				else
				{
					psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL;
				}
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request APPLIC, Unable to find APPLIC_NUM ");
		}


		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est le libelle d'application
			// il faut rechercher dans les donnees du bloc, la donnee ayant 
			// pour adresse APPLIC_LIB
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_APPLIC_LIB,&usInd))
			{
				usLng = (USHORT)strlen(psChamps[usIndReq].acField )+1;
				// securite
				if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
					(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
				{
					// sauvegarder la valeur du libelle d'application
					strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData,psChamps[usIndReq].acField );
					psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(psChamps[usIndReq].acField )+1);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
				else
				{
					psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL;
				}
			}
			
		}
		else
		{
			// mauvaise réponse ou mauvais décodage
			usErreur = DEVIO_FRAMING_ERROR;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request APPLIC, Unable to find APPLIC_LIB ");
		}
		
	}
	else
	{
		// trame non attendu
		usErreur = DEVIO_FRAMING_ERROR;
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request APPLIC= expected");
	}
		
return(usErreur);

}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITDecodePDURD()
//
//    DESCRIPTION :
//		traite la reponse D
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		USHORT : StatusDevio
//
//----------------------------------------------------------------------------
USHORT WITDecodePDURD (PDEVIO_SRV_READWRITE psSrvReadWrite,
						 PWIT_FIELD_RECEIVE psChamps,
						 USHORT usNbChamps)
{

USHORT usErreur = DEVIO_OK;
USHORT	usInd;	
USHORT usIndReq = 0;   
USHORT	usLng;
CHAR	achTmp[5];
	
	// REPONSE : // D=|SEPARATOR|Jour 01 à 31|SEPARATOR|Mois de 01 à 12|SEPARATOR|Année... Seconde
	// Ajout CF 05/08/07 pour sécurité
	// on teste le premier champs
	if((psChamps[usIndReq].acField[0] == 'D') || (psChamps[usIndReq].acField[0] == 'd'))
	{
		// on continue
		usIndReq = 1; // on ignore le premier champs


		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est la date
			// type de date reçue XX/XX/XXXX
			usLng = (USHORT)strlen(psChamps[usIndReq].acField);
			// securite
			if(usLng >= 8)
			{
				// renseigne le jour 
				achTmp[0] = psChamps[usIndReq].acField[0];
				achTmp[1] = psChamps[usIndReq].acField[1];
				achTmp[2] = 0;
				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse JOUR
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_D_JOUR,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.i = atoi(achTmp);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
				// si pas d'erreur 
				if(usErreur == DEVIO_OK)
				{
					// renseigne le mois
					achTmp[0] = psChamps[usIndReq].acField[3];
					achTmp[1] = psChamps[usIndReq].acField[4];
					achTmp[2] = 0;
					// il faut rechercher dans les donnees du bloc, la donnee ayant 
					// pour adresse MOIS
					if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_D_MOIS,&usInd))
					{
						psSrvReadWrite->sObject[usInd].sValue.i = atoi(achTmp);
						psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
					}
				}
				// si pas d'erreur 
				if(usErreur == DEVIO_OK)
				{
					// renseigne l'annee
					if(usLng >8)
					{
						achTmp[0] = psChamps[usIndReq].acField[6];
						achTmp[1] = psChamps[usIndReq].acField[7];
						achTmp[2] = psChamps[usIndReq].acField[8];
						achTmp[3] = psChamps[usIndReq].acField[9];
						achTmp[4] = 0;
					}
					else
					{
						achTmp[0] = psChamps[usIndReq].acField[6];
						achTmp[1] = psChamps[usIndReq].acField[7];
						achTmp[2] = 0;
					}
					// il faut rechercher dans les donnees du bloc, la donnee ayant 
					// pour adresse ANNEE
					if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_D_ANNEE,&usInd))
					{
						psSrvReadWrite->sObject[usInd].sValue.i = atoi(achTmp);
						psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
					}
				}
			}
			else
			{
				// erreur
				usErreur = DEVIO_BAD_CONFIG;
				DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request D, Unable to find DD/MM/YYYY ");
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request D, Unable to Decode ");
		}
		// si pas d'erreur
		if(usErreur == DEVIO_OK)
		{
			// passer au champs suivant
			usIndReq++;

			// securite
			if(usIndReq < usNbChamps)
			{
				// le champ suivant est l'heure
				// type heure reçue XX:XX:XX
				usLng = (USHORT)strlen(psChamps[usIndReq].acField);
				// securite
				if(usLng >= 8)
				{
					// renseigne l'heure
					achTmp[0] = psChamps[usIndReq].acField[0];
					achTmp[1] = psChamps[usIndReq].acField[1];
					achTmp[2] = 0;
					// il faut rechercher dans les donnees du bloc, la donnee ayant 
					// pour adresse HEURE
					if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_D_HEURE,&usInd))
					{
						psSrvReadWrite->sObject[usInd].sValue.i = atoi(achTmp);
						psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
					}
					// si pas d'erreur 
					if(usErreur == DEVIO_OK)
					{
						// renseigne les minutes
						achTmp[0] = psChamps[usIndReq].acField[3];
						achTmp[1] = psChamps[usIndReq].acField[4];
						achTmp[2] = 0;
						// il faut rechercher dans les donnees du bloc, la donnee ayant 
						// pour adresse MINUTE
						if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_D_MINUTE,&usInd))
						{
							psSrvReadWrite->sObject[usInd].sValue.i = atoi(achTmp);
							psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
						}
					}
					// si pas d'erreur 
					if(usErreur == DEVIO_OK)
					{
						// renseigne les secondes
						achTmp[0] = psChamps[usIndReq].acField[6];
						achTmp[1] = psChamps[usIndReq].acField[7];
						achTmp[2] = 0;

						// il faut rechercher dans les donnees du bloc, la donnee ayant 
						// pour adresse SECONDE
						if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_D_SECONDE,&usInd))
						{
							psSrvReadWrite->sObject[usInd].sValue.i = atoi(achTmp);
							psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
						}
					}
				}
				else
				{
					// erreur
					usErreur = DEVIO_BAD_CONFIG;
					DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request D, Unable to find HH:MM:SS ");
				}
			}
			else
			{
				usErreur = DEVIO_BAD_CONFIG;
				DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request D, Unable to Decode ");
			}
		}
	
	}
	else
	{
		// trame non attendu
		usErreur = DEVIO_FRAMING_ERROR;
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request D= expected");
	}

return(usErreur);

}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITDecodePDURDATE()
//
//    DESCRIPTION :
//		traite la reponse DATE
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		USHORT : StatusDevio
//
//----------------------------------------------------------------------------
USHORT WITDecodePDURDATE (PDEVIO_SRV_READWRITE psSrvReadWrite,
						 PWIT_FIELD_RECEIVE psChamps,
						 USHORT usNbChamps)
{

USHORT usErreur = DEVIO_NOT_SUPPORTED;

return(usErreur);

}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITDecodePDURE()
//
//    DESCRIPTION :
//		traite la reponse E
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		USHORT : StatusDevio
//
//----------------------------------------------------------------------------
USHORT WITDecodePDURE (PDEVIO_SRV_READWRITE psSrvReadWrite,
						 PWIT_FIELD_RECEIVE psChamps,
						 USHORT usNbChamps)
{

USHORT usErreur = DEVIO_OK;
USHORT	usInd;	
USHORT usIndReq = 0;   
CHAR	achNumRessource[MAX_PATH];
CHAR	achAdresse[MAX_PATH];
BOOL	bFin;
USHORT usIndRessource = 0;
BOOL	bIncrementeInd;
CHAR	cCodeEtat;
INT		iNumRessource;
	
	// REPONSE : // E=|SEPARATOR|N° Ressource|SEPARATOR|Mode|SEPARATOR|Code etat
	//				|SEPARATOR|Etat ressource|SEPARATOR|Type ressource
	//				idem pour les autres ressources					


	// Ajout CF 05/08/07 pour sécurité
	// on teste le premier champs
	if((psChamps[usIndReq].acField[0] == 'E') || (psChamps[usIndReq].acField[0] == 'e'))
	{
		// on continue

		// securite
		if(usIndReq < usNbChamps)
		{
			bFin = FALSE;
			bIncrementeInd = FALSE;

			// DEBUT pour le max de ressource demandee Boucle A
			while((usIndRessource < psSrvReadWrite->usNumberOfData) && (bFin == FALSE))
			{
				// passer au champs suivant
				usIndReq++;

				// si pas la fin de la requete
				if(usIndReq < usNbChamps)
				{
					// on recupere le numero de ressource 
					strcpy(achNumRessource, psChamps[usIndReq].acField);
					iNumRessource = atoi(achNumRessource);

					
					// pour les 4 donnees de la ressource
					////////
					// Mode
					///////

					sprintf(achAdresse,"%s%c%d", WIT_ADR_MODE_E, CAR_SLASH,iNumRessource);
					// passer au champs suivant
					usIndReq++;

					// securite
					if(usIndReq < usNbChamps)
					{
						// le champ suivant est le mode 
						// il faut rechercher dans les donnees du bloc, la donnee ayant 
						// pour adresse MODE_E_xxx
						if(WITRechercheAdrDonnees(psSrvReadWrite,achAdresse,&usInd))
						{
							// sauvegarder la valeur du mode 
							psSrvReadWrite->sObject[usInd].sValue.by = psChamps[usIndReq].acField[0] - 48;
							psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;

							// si pas deja incremente pour la ressource en cours
							if(bIncrementeInd == FALSE)
							{
								usIndRessource++;
								//bIncrementeInd = TRUE;
							}
						}
					}
					else
					{
						usErreur = DEVIO_BAD_CONFIG;
						bFin = TRUE;
						DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request E, Unable to Decode MODE for %s",achNumRessource);
					}

					////////
					// Code
					////////
					sprintf(achAdresse,"%s%c%d", WIT_ADR_CODE_E, CAR_SLASH,iNumRessource);
					// passer au champs suivant
					usIndReq++;

					// securite
					if(usIndReq < usNbChamps)
					{
						// le champ suivant est le code
						// il faut rechercher dans les donnees du bloc, la donnee ayant 
						// pour adresse CODE_E_xxx
						if(WITRechercheAdrDonnees(psSrvReadWrite,achAdresse,&usInd))
						{
							// sauvegarder la valeur du code
							cCodeEtat = psChamps[usIndReq].acField[0];
							psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
							switch(psSrvReadWrite->sObject[usInd].usType)
							{
							case DEVIO_DATA_BOOL:
								psSrvReadWrite->sObject[usInd].sValue.b= 
									WITRenseigneValeurBOOL(cCodeEtat);
								break;
							case DEVIO_DATA_CHAR:
								psSrvReadWrite->sObject[usInd].sValue.c= psChamps[usIndReq].acField[0];
								break;
							case DEVIO_DATA_UCHAR:
								psSrvReadWrite->sObject[usInd].sValue.uc= psChamps[usIndReq].acField[0];
								break;
							default:
								psSrvReadWrite->sObject[usInd].usState = DEVIO_BAD_CONFIG ;
								break;
							}
							// si pas deja incremente pour la ressource en cours
							if(bIncrementeInd == FALSE)
							{
								usIndRessource++;
								//bIncrementeInd = TRUE;
							}

						}
					}
					else
					{
						usErreur = DEVIO_BAD_CONFIG;
						bFin = TRUE;
						DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request E, Unable to Decode CODE for %s",achNumRessource);
					}

					////////
					// Etat de la ressource
					////////
					sprintf(achAdresse,"%s%c%d", WIT_ADR_RESSOURCE_E, CAR_SLASH,iNumRessource);
					// passer au champs suivant
					usIndReq++;

					// securite
					if(usIndReq < usNbChamps)
					{
						// le champ suivant est l'etat
						// il faut rechercher dans les donnees du bloc, la donnee ayant 
						// pour adresse RESSOURCE_E_xxx
						if(WITRechercheAdrDonnees(psSrvReadWrite,achAdresse,&usInd))
						{
							// suivant le type de donnees
							// Modif CF 17/10/06
							usErreur = WITExtraitValeurNumerique(psChamps[usIndReq].acField,psSrvReadWrite->sObject[usInd].usType,&(psSrvReadWrite->sObject[usInd].sValue));
							psSrvReadWrite->sObject[usInd].usState = usErreur; //DEVIO_OK ;
							
							// si pas deja incremente pour la ressource en cours
							if(bIncrementeInd == FALSE)
							{
								usIndRessource++;
								//bIncrementeInd = TRUE;
							}
						}
					}
					else
					{
						usErreur = DEVIO_BAD_CONFIG;
						bFin = TRUE;
						DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request E, Unable to Decode ETAT_RESSOURCE for %s",achNumRessource);
					}

					////////
					// Type
					////////
					sprintf(achAdresse,"%s%c%d", WIT_ADR_TYPE_RESSOURCE_E, CAR_SLASH,iNumRessource);
					// passer au champs suivant
					usIndReq++;

					// securite
					if(usIndReq < usNbChamps)
					{
						// le champ suivant est le type
						// il faut rechercher dans les donnees du bloc, la donnee ayant 
						// pour adresse TYPE_RESSOURCE_E_xxx
						if(WITRechercheAdrDonnees(psSrvReadWrite,achAdresse,&usInd))
						{
							// sauvegarder la valeur du type de ressource
							psSrvReadWrite->sObject[usInd].sValue.us = atoi(psChamps[usIndReq].acField);
							psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;

							// si pas deja incremente pour la ressource en cours
							if(bIncrementeInd == FALSE)
							{
								usIndRessource++;
								//bIncrementeInd = TRUE;
							}
						}
					}
					else
					{
						usErreur = DEVIO_BAD_CONFIG;
						bFin = TRUE;
						DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request E, Unable to Decode TYPE_RESSOURCE for %s",achNumRessource);
					}

					//bIncrementeInd = FALSE;
				}
				else
				{
					// fin de traitement
					bFin = TRUE;
				}
			
			}// FIN pour le max de ressource (255)

		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request E, Unable to Decode ");
		}

	}
	else
	{
		// trame non attendu
		usErreur = DEVIO_FRAMING_ERROR;
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request E= expected");
	}


return(usErreur);

}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITDecodePDUReRESS()
//
//    DESCRIPTION :
//		traite la reponse eRESS pour 1 ressource :
//				label de la ressource
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		USHORT : StatusDevio
//
//----------------------------------------------------------------------------
USHORT WITDecodePDUReRESS (PDEVIO_SRV_READWRITE psSrvReadWrite,
						 PWIT_FIELD_RECEIVE psChamps,
						 USHORT usNbChamps)
{

USHORT usErreur = DEVIO_OK;
USHORT	usInd;	
//USHORT	usCmpIndex, usCmpJour, usLng;	
USHORT usIndReq = 0;   

	// REPONSE : // eRESS=|SEPARATOR|N° de ressource|SEPARATOR|Var2
	//	avec Var2 = Label1=Valeur1|SEPARATOR|...  Labeln=Valeurn

	// pour sécurité
	// on teste le premier champs

//JR il faut mieu Tous reécrire
	if(usNbChamps >= 2)
	{
		if(strcmp(psChamps[1].acField,psSrvReadWrite->sObject[0].aucAddress)!=0)
		{
			usErreur = DEVIO_NO_OK;
			return(usErreur); 
		}
	}


	if(strcmp(psChamps[usIndReq].acField,WIT_ADR_eRESS_REPONSE) == 0)
	{
		for(usIndReq = 1; usIndReq <  usNbChamps;usIndReq++ )
		{
			PSZ pzsfielddecode;
			pzsfielddecode = strstr(psChamps[usIndReq].acField, "Index.Day");
			if(pzsfielddecode)
			{
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_eRESS_DAY,&usInd))
				{
					if(pzsfielddecode[strlen("Index.Day")] == '?')
					{
						psSrvReadWrite->sObject[usInd].usState = DEVIO_NO_DATA;
					}
					else if(pzsfielddecode[strlen("Index.Day")] == '=')
					{
						PSZ pszData;
						pszData = (&pzsfielddecode[strlen("Index.Day=")]);
						psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength =
											(USHORT)min(strlen(pszData),
											psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax);
						memcpy(psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData,
							   pszData,
							   psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength);

						psSrvReadWrite->sObject[usInd].usState = DEVIO_OK;
					}
					else
					{
						psSrvReadWrite->sObject[usInd].usState = DEVIO_FRAMING_ERROR;

					}		
				}
			}
			pzsfielddecode = strstr(psChamps[usIndReq].acField, "Index.Monday");
			if(pzsfielddecode)
			{
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_eRESS_MONDAY,&usInd))
				{
					if(pzsfielddecode[strlen("Index.Monday")] == '?')
					{
						psSrvReadWrite->sObject[usInd].usState = DEVIO_NO_DATA;
					}
					else if(pzsfielddecode[strlen("Index.Monday")] == '=')
					{
						PSZ pszData;
						pszData = (&pzsfielddecode[strlen("Index.Monday=")]);
						psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength =
											(USHORT)min(strlen(pszData),
											psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax);
						memcpy(psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData,
							   pszData,
							   psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength);

						psSrvReadWrite->sObject[usInd].usState = DEVIO_OK;
					}
					else
					{
						psSrvReadWrite->sObject[usInd].usState = DEVIO_FRAMING_ERROR;

					}		
				}
			}
			pzsfielddecode = strstr(psChamps[usIndReq].acField, "Index.Tuesday");
			if(pzsfielddecode)
			{
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_eRESS_TUESDAY,&usInd))
				{
					if(pzsfielddecode[strlen("Index.Tuesday")] == '?')
					{
						psSrvReadWrite->sObject[usInd].usState = DEVIO_NO_DATA;
					}
					else if(pzsfielddecode[strlen("Index.Tuesday")] == '=')
					{
						PSZ pszData;
						pszData = (&pzsfielddecode[strlen("Index.Tuesday=")]);
						psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength =
											(USHORT)min(strlen(pszData),
											psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax);
						memcpy(psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData,
							   pszData,
							   psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength);

						psSrvReadWrite->sObject[usInd].usState = DEVIO_OK;
					}
					else
					{
						psSrvReadWrite->sObject[usInd].usState = DEVIO_FRAMING_ERROR;

					}		
				}
			}
			pzsfielddecode = strstr(psChamps[usIndReq].acField, "Index.Wednesday");
			if(pzsfielddecode)
			{
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_eRESS_WEDNESDAY,&usInd))
				{
					if(pzsfielddecode[strlen("Index.Wednesday")] == '?')
					{
						psSrvReadWrite->sObject[usInd].usState = DEVIO_NO_DATA;
					}
					else if(pzsfielddecode[strlen("Index.Wednesday")] == '=')
					{
						PSZ pszData;
						pszData = (&pzsfielddecode[strlen("Index.Wednesday=")]);
						psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength =
											(USHORT)min(strlen(pszData),
											psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax);
						memcpy(psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData,
							   pszData,
							   psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength);

						psSrvReadWrite->sObject[usInd].usState = DEVIO_OK;
					}
					else
					{
						psSrvReadWrite->sObject[usInd].usState = DEVIO_FRAMING_ERROR;

					}		
				}
			}
			pzsfielddecode = strstr(psChamps[usIndReq].acField, "Index.Thursday");
			if(pzsfielddecode)
			{
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_eRESS_THURSDAY,&usInd))
				{
					if(pzsfielddecode[strlen("Index.Thursday")] == '?')
					{
						psSrvReadWrite->sObject[usInd].usState = DEVIO_NO_DATA;
					}
					else if(pzsfielddecode[strlen("Index.Thursday")] == '=')
					{
						PSZ pszData;
						pszData = (&pzsfielddecode[strlen("Index.Thursday=")]);
						psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength =
											(USHORT)min(strlen(pszData),
											psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax);
						memcpy(psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData,
							   pszData,
							   psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength);

						psSrvReadWrite->sObject[usInd].usState = DEVIO_OK;
					}
					else
					{
						psSrvReadWrite->sObject[usInd].usState = DEVIO_FRAMING_ERROR;

					}		
				}
			}
			pzsfielddecode = strstr(psChamps[usIndReq].acField, "Index.Friday");
			if(pzsfielddecode)
			{
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_eRESS_FRIDAY,&usInd))
				{
					if(pzsfielddecode[strlen("Index.Friday")] == '?')
					{
						psSrvReadWrite->sObject[usInd].usState = DEVIO_NO_DATA;
					}
					else if(pzsfielddecode[strlen("Index.Friday")] == '=')
					{
						PSZ pszData;
						pszData = (&pzsfielddecode[strlen("Index.Friday=")]);
						psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength =
											(USHORT)min(strlen(pszData),
											psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax);
						memcpy(psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData,
							   pszData,
							   psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength);

						psSrvReadWrite->sObject[usInd].usState = DEVIO_OK;
					}
					else
					{
						psSrvReadWrite->sObject[usInd].usState = DEVIO_FRAMING_ERROR;

					}		
				}
			}
			pzsfielddecode = strstr(psChamps[usIndReq].acField, "Index.Saturday");
			if(pzsfielddecode)
			{
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_eRESS_SATURDAY,&usInd))
				{
					if(pzsfielddecode[strlen("Index.Saturday")] == '?')
					{
						psSrvReadWrite->sObject[usInd].usState = DEVIO_NO_DATA;
					}
					else if(pzsfielddecode[strlen("Index.Saturday")] == '=')
					{
						PSZ pszData;
						pszData = (&pzsfielddecode[strlen("Index.Saturday=")]);
						psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength =
											(USHORT)min(strlen(pszData),
											psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax);
						memcpy(psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData,
							   pszData,
							   psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength);

						psSrvReadWrite->sObject[usInd].usState = DEVIO_OK;
					}
					else
					{
						psSrvReadWrite->sObject[usInd].usState = DEVIO_FRAMING_ERROR;

					}		
				}
			}
			pzsfielddecode = strstr(psChamps[usIndReq].acField, "Index.Sunday");
			if(pzsfielddecode)
			{
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_eRESS_SUNDAY,&usInd))
				{
					if(pzsfielddecode[strlen("Index.Sunday")] == '?')
					{
						psSrvReadWrite->sObject[usInd].usState = DEVIO_NO_DATA;
					}
					else if(pzsfielddecode[strlen("Index.Sunday")] == '=')
					{
						PSZ pszData;
						pszData = (&pzsfielddecode[strlen("Index.Sunday=")]);
						psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength =
											(USHORT)min(strlen(pszData),
											psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax);
						memcpy(psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData,
							   pszData,
							   psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength);

						psSrvReadWrite->sObject[usInd].usState = DEVIO_OK;
					}
					else
					{
						psSrvReadWrite->sObject[usInd].usState = DEVIO_FRAMING_ERROR;

					}		
				}
			}

			pzsfielddecode = strstr(psChamps[usIndReq].acField, "Index.P");
			if(pzsfielddecode)
			{
				CHAR aucAddresse[25];
				int iPNumber;
				iPNumber = atoi(&pzsfielddecode[strlen("Index.P")]);

				
				sprintf(aucAddresse,"%s%d",WIT_ADR_eRESS_P,iPNumber);
				if(WITRechercheAdrDonnees(psSrvReadWrite,aucAddresse,&usInd))
				{
					PSZ pszData;
					pszData= strchr(pzsfielddecode,'=');
					if(pszData)
					{
						pszData++;
						psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength =
											(USHORT)min(strlen(pszData),
											psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax);
						memcpy(psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData,
							   pszData,
							   psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength);

						psSrvReadWrite->sObject[usInd].usState = DEVIO_OK;
					}
					else
					{
						if(strchr(pzsfielddecode,'?'))
						{
							psSrvReadWrite->sObject[usInd].usState = DEVIO_NO_DATA;
						}
						else
						{
							psSrvReadWrite->sObject[usInd].usState = DEVIO_FRAMING_ERROR;
						}
					}

				}
			}

			
		}
	}
	else
	{
		usErreur = DEVIO_FRAMING_ERROR;
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request eRESS= for one ressource expected");
	}

/*	if(strcmp(psChamps[usIndReq].acField,WIT_ADR_eRESS_REPONSE) == 0)
	{
		// on continue

		// passer au champs suivant
		usIndReq++;

		if(usIndReq < usNbChamps)
		{
				
			// on ne s'interesse qu'au INDEX !!
			while (strstr(psChamps[usIndReq].acField, WIT_ADR_eRESS_INDEX))
			{
				// passer au champs suivant
				usIndReq++;
			}

			////////
			// Index de la période en cours
			////////
			// il faut rechercher dans les donnees du bloc, la donnee ayant 
			// pour adresse LABEL_INDEX
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_eRESS_INDEX,&usInd))
			{
				
				usLng = strlen(psChamps[usIndReq].acField )+1;
				// securite
				if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
					(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
				{
					// sauvegarder la valeur
					strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, psChamps[usIndReq].acField);
					psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = strlen(psChamps[usIndReq].acField)+1;
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
				else
				{
					// erreur
					psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL;
				}
				
			}
			// passer au champs suivant
			usIndReq++;
			
		}
		
		usCmpIndex =0;
		while((usIndReq < usNbChamps)&&(usCmpIndex<=14))
		{

			WITAffecteLabel(psSrvReadWrite, (PCHAR)psChamps[usIndReq].acField,usCmpIndex);
			
			// passer au champs suivant
			usIndReq++;
			usCmpIndex++;
		}

		if (strstr(psChamps[usIndReq].acField,"Monday"))
		{	
			// Planning Hebdo
			usCmpJour =1;
			while((usIndReq < usNbChamps)&&(usCmpJour<=6))
			{

				WITAffecteQuartHeure(psSrvReadWrite, (PCHAR)psChamps[usIndReq].acField,usCmpJour);
				
				// passer au champs suivant
				usIndReq++;
				usCmpJour++;
			}
			//dimanche en dernier
			usCmpJour =0;
			if(usIndReq < usNbChamps)		
			{

				WITAffecteQuartHeure(psSrvReadWrite, (PCHAR)psChamps[usIndReq].acField,usCmpJour);
				
			}
		}
		else
		{
			//planning quotidien
			usCmpJour =7;
			if(usIndReq < usNbChamps)		
			{

				WITAffecteQuartHeure(psSrvReadWrite, (PCHAR)psChamps[usIndReq].acField,usCmpJour);
				
			}
		}

	}
	else
	{
		// trame non attendu
		usErreur = DEVIO_FRAMING_ERROR;
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request eRESS= for one ressource expected");
	}*/


return(usErreur);

}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITDecodePDUReRESSL()
//
//    DESCRIPTION :
//		traite la reponse eRESSL pour n ressources
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		USHORT : StatusDevio
//
//----------------------------------------------------------------------------
USHORT WITDecodePDUReRESSL (PDEVIO_SRV_READWRITE psSrvReadWrite,
						 PWIT_FIELD_RECEIVE psChamps,
						 USHORT usNbChamps)
{

USHORT usErreur = DEVIO_OK;
USHORT	usInd;	
USHORT usIndReq = 0;   
CHAR	achNumRessource[MAX_PATH];
CHAR	achAdresse[MAX_PATH];
BOOL	bFindRessClass;
INT		iNumRessource;
PWIT_FIELD_RECEIVE psChampsRessClass;	
DOUBLE	dValeurTmp;

	// REPONSE : // eRESSL=|SEPARATOR|Var1
	//	avec Var1 = N° de ressource|Classe 
	//				le separateur est le caractère Pipe "|"
	//				idem pour les autres ressources					
	// pour sécurité
	// on teste le premier champs
	if(strcmp(psChamps[usIndReq].acField,WIT_ADR_eRESSL_REPONSE) == 0)
	{
		// on continue

		// passer au champs suivant
		usIndReq++;

		// DEBUT pour le max de ressource demandee
		while(usIndReq < usNbChamps)
		{
				
			////////
			// Classe de la ressource
			////////
			// on recupere le numero de ressource et la classe
			// allocation du nb de champs
			psChampsRessClass = (PWIT_FIELD_RECEIVE)DevIOMemAlloc((2) * sizeof(WIT_FIELD_RECEIVE));

			if(psChampsRessClass )
			{
				bFindRessClass = RecupereChamps((PCHAR)psChamps[usIndReq].acField
									,CAR_PIPE, 2, psChampsRessClass);

				if(bFindRessClass )
				{
					strcpy(achNumRessource, psChampsRessClass[0].acField);
					iNumRessource = atoi(achNumRessource);

					sprintf(achAdresse,"%d", iNumRessource);

					// il faut rechercher dans les donnees du bloc, la donnee ayant 
					// pour adresse le N° de ress
					if(WITRechercheAdrDonnees(psSrvReadWrite,achAdresse,&usInd))
					{
						
						dValeurTmp = atof(psChampsRessClass[1].acField);

						usErreur = DevIoDouble2Value(psSrvReadWrite->sObject[usInd].usType,dValeurTmp, &psSrvReadWrite->sObject[usInd].sValue);
					
						psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
						
					}
				}
				else
				{
					// Erreur grave
					DevIOScreenMsg(DEVIO_SCR_RED,"\n Error to find Class in response eRESSL !!!");
					usErreur = DEVIO_FRAMING_ERROR;
				}
				if(psChampsRessClass )
				{
					DevIOMemFree((PCHAR)psChampsRessClass);
				}

			}
			// passer au champs suivant
			usIndReq++;

			
		}// FIN pour le max de ressource (255)

	}
	else
	{
		// trame non attendu
		usErreur = DEVIO_FRAMING_ERROR;
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request eRESSL= for n ressources expected");
	}


return(usErreur);

}


//----------------------------------------------------------------------------
//    FONCTION :
//       WITDecodePDUReRESSL()
//
//    DESCRIPTION :
//		traite la reponse eRESSL pour n ressources
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		USHORT : StatusDevio
//
//----------------------------------------------------------------------------
USHORT WITDecodePDUReRESSLAll (PDEVIO_SRV_READWRITE psSrvReadWrite,
						 PWIT_FIELD_RECEIVE psChamps,
						 USHORT usNbChamps)
{

USHORT usErreur = DEVIO_OK;
USHORT	usInd, usNbRessource=0;	
USHORT usIndReq = 0;   
CHAR	achNumRessource[MAX_PATH];
BOOL	bFindRessClass;
INT		iNumRessource;
PWIT_FIELD_RECEIVE psChampsRessClass;	
USHORT	usLng=0;

	// REPONSE : // eRESSL=|SEPARATOR|Var1
	//	avec Var1 = N° de ressource|Classe 
	//				le separateur est le caractère Pipe "|"
	//				idem pour les autres ressources					
	// pour sécurité
	// on teste le premier champs
	if(strcmp(psChamps[usIndReq].acField,WIT_ADR_eRESSL_REPONSE) == 0)
	{
		// on continue

		// passer au champs suivant
		usIndReq++;

		// il faut rechercher dans les donnees du bloc, la donnee ayant 
		// pour adresse la liste des ress
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_eRESSL_LISTE_RESS,&usInd))
		{
			// DEBUT pour le max de ressource demandee
			while(usIndReq < usNbChamps)
			{
					
				// on recupere le numero de ressource et la classe
				// allocation du nb de champs
				psChampsRessClass = (PWIT_FIELD_RECEIVE)DevIOMemAlloc((2) * sizeof(WIT_FIELD_RECEIVE));

				if(psChampsRessClass )
				{
					bFindRessClass = RecupereChamps((PCHAR)psChamps[usIndReq].acField
										,CAR_PIPE, 2, psChampsRessClass);

					if(bFindRessClass )
					{
						strcpy(achNumRessource, psChampsRessClass[0].acField);
						iNumRessource = atoi(achNumRessource);

	//					sprintf(achAdresse,"%d", iNumRessource);

							
							// si tableau de char
/*							usLng = usLng + strlen(psChampsRessClass[0].acField)+1;
							// securite
							if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
								(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
							{
								// ajouter un PIPE
								//AFAIRE
								// sauvegarder le n° de ressource
								strcat((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData,psChampsRessClass[0].acField );
								psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = usLng;
								psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
							}
*/

						//si tableau de ushort
						// securite
						if(psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData)
						{
							// sauvegarder le n° de ressource
							((PUSHORT)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData)[usNbRessource]= iNumRessource;
							psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
						}

						usNbRessource++;	
						
					}
					else
					{
						// Erreur grave
						DevIOScreenMsg(DEVIO_SCR_RED,"\n Error to find Class in response eRESSL for all ressources !!!");
						usErreur = DEVIO_FRAMING_ERROR;
					}
					if(psChampsRessClass )
					{
						DevIOMemFree((PCHAR)psChampsRessClass);
					}

				}
				// passer au champs suivant
				usIndReq++;

				
			}// FIN pour le nbre de champs
		}
		if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_eRESSL_NB_RESS,&usInd))
		{
			psSrvReadWrite->sObject[usInd].sValue.us= usNbRessource;
			psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
		}


	}
	else
	{
		// trame non attendu
		usErreur = DEVIO_FRAMING_ERROR;
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request eRESSL= for all ressources expected");
	}


return(usErreur);

}


//----------------------------------------------------------------------------
//    FONCTION :
//       WITDecodePDURETAT()
//
//    DESCRIPTION :
//		traite la reponse ETAT
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		USHORT : StatusDevio
//
//----------------------------------------------------------------------------
USHORT WITDecodePDURETAT (PDEVIO_SRV_READWRITE psSrvReadWrite,
						 PWIT_FIELD_RECEIVE psChamps,
						 USHORT usNbChamps)
{

USHORT usErreur = DEVIO_OK;
USHORT	usInd;	
USHORT usIndReq = 0;    
CHAR	cCodeEtat;

	// REPONSE : // ETAT=|SEPARATOR|N° Ressource|SEPARATOR|Code etat
	//				|SEPARATOR|Etat ressource
	//				idem pour les autres ressources					

	// Ajout CF 05/08/07 pour sécurité
	// on teste le premier champs
	if((psChamps[usIndReq].acField[0] == 'E') || (psChamps[usIndReq].acField[0] == 'e'))
	{
		// on continue
		usIndReq = 2; // on ignore les 2 premiers champs

		// securite
		if(usIndReq < usNbChamps)
		{

			// le champ suivant est le code etat
			// il faut rechercher dans les donnees du bloc, la donnee ayant 
			// pour adresse CODE_ETAT

			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_CODE_ETAT,&usInd))
			{
				// sauvegarder la valeur du code etat
				cCodeEtat = psChamps[usIndReq].acField[0];

				psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				switch(psSrvReadWrite->sObject[usInd].usType)
				{
				case DEVIO_DATA_BOOL:
					psSrvReadWrite->sObject[usInd].sValue.b= 
						WITRenseigneValeurBOOL(cCodeEtat);
					break;
				case DEVIO_DATA_CHAR:
					psSrvReadWrite->sObject[usInd].sValue.c= psChamps[usIndReq].acField[0];
					break;
				case DEVIO_DATA_UCHAR:
					psSrvReadWrite->sObject[usInd].sValue.uc= psChamps[usIndReq].acField[0];
					break;
				default:
					psSrvReadWrite->sObject[usInd].usState = DEVIO_BAD_CONFIG ;
					break;
				}

			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request ETAT, Unable to find CODE_ETAT ");
		}

		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est l'etat de la ressource
			// il faut rechercher dans les donnees du bloc, la donnee ayant 
			// pour adresse RESSOURCE_ETAT
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_RESSOURCE_ETAT,&usInd))
			{
				
				// Modif CF 17/10/06 idem TraiteRepE
				usErreur = WITExtraitValeurNumerique(psChamps[usIndReq].acField,psSrvReadWrite->sObject[usInd].usType,&(psSrvReadWrite->sObject[usInd].sValue));
				psSrvReadWrite->sObject[usInd].usState = usErreur;

			}
		}
		else
		{
			// erreur de conf
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request ETAT, Unable to find RESSOURCE_ETAT ");
		}

	}
	else
	{
		// trame non attendu
		usErreur = DEVIO_FRAMING_ERROR;
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request ETAT= expected");
	}

return(usErreur);

}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITDecodePDURETATN()
//
//    DESCRIPTION :
//		traite la reponse ETAT pour n ressources
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		USHORT : StatusDevio
//
//----------------------------------------------------------------------------
USHORT WITDecodePDURETATN (PDEVIO_SRV_READWRITE psSrvReadWrite,
						 PWIT_FIELD_RECEIVE psChamps,
						 USHORT usNbChamps)
{

USHORT usErreur = DEVIO_OK;
USHORT	usInd;	
USHORT usIndReq = 0;   
CHAR	achNumRessource[MAX_PATH];
CHAR	achAdresse[MAX_PATH];
BOOL	bFin;
USHORT usIndRessource = 0;
BOOL	bIncrementeInd;
CHAR	cCodeEtat;
INT		iNumRessource;
	

	// REPONSE : // ETAT=|SEPARATOR|N° Ressource|SEPARATOR|Code etat
	//				|SEPARATOR|Etat ressource
	//				|SEPARATOR|Code etat
	//				|SEPARATOR|Etat ressource
	//				idem pour les autres ressources					
	// Ajout CF 05/08/07 pour sécurité
	// on teste le premier champs
	if((psChamps[usIndReq].acField[0] == 'E') || (psChamps[usIndReq].acField[0] == 'e'))
	{
		// on continue

		// securite
		if(usIndReq < usNbChamps)
		{
			bFin = FALSE;
			bIncrementeInd = FALSE;

			// passer au champs suivant
			usIndReq++;

			// si pas la fin de la requete
			if(usIndReq < usNbChamps)
			{
				// on recupere le numero de ressource 
				strcpy(achNumRessource, psChamps[usIndReq].acField);
				iNumRessource = atoi(achNumRessource);
			}
			else
			{
				// fin de traitement
				bFin = TRUE;
				usErreur = DEVIO_BAD_CONFIG;
				DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request ETAT for n ressources, Unable to Decode Num Ressource ");
			}

			// DEBUT pour le max de ressource demandee Boucle A
			while((usIndRessource < psSrvReadWrite->usNumberOfData) && (bFin == FALSE))
			{
				
				// pour les 2 donnees de la ressource

				////////
				// Code
				////////
				sprintf(achAdresse,"%s%c%d", WIT_ADR_CODE_ETAT, CAR_SLASH, iNumRessource);
				// passer au champs suivant
				usIndReq++;

				// securite
				if(usIndReq < usNbChamps)
				{
					// le champ suivant est le code
					// il faut rechercher dans les donnees du bloc, la donnee ayant 
					// pour adresse CODE_ETAT/xxx
					if(WITRechercheAdrDonnees(psSrvReadWrite,achAdresse,&usInd))
					{
						// sauvegarder la valeur du code
						cCodeEtat = psChamps[usIndReq].acField[0];
						psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
						switch(psSrvReadWrite->sObject[usInd].usType)
						{
						case DEVIO_DATA_BOOL:
							psSrvReadWrite->sObject[usInd].sValue.b= 
								WITRenseigneValeurBOOL(cCodeEtat);
							break;
						case DEVIO_DATA_CHAR:
							psSrvReadWrite->sObject[usInd].sValue.c= psChamps[usIndReq].acField[0];
							break;
						case DEVIO_DATA_UCHAR:
							psSrvReadWrite->sObject[usInd].sValue.uc= psChamps[usIndReq].acField[0];
							break;
						default:
							psSrvReadWrite->sObject[usInd].usState = DEVIO_BAD_CONFIG ;
							break;
						}
						// si pas deja incremente pour la ressource en cours
//JR rien compris au bIncrementeInd
// si on a trouvé la ressource =>on incremente
						usIndRessource++;
						/*if(bIncrementeInd == FALSE)
						{
							usIndRessource++;
							bIncrementeInd = TRUE ;
						}*/

					}

					cCodeEtat = psChamps[usIndReq].acField[0];
					sprintf(achAdresse,"%s%c%d", WIT_ADR_RESSOURCE_AL_SEUIL_BAS, CAR_SLASH, iNumRessource);
					if(	(WITRechercheAdrDonnees(psSrvReadWrite,achAdresse,&usInd)	)&&
						((cCodeEtat == '=')||(cCodeEtat == '-')||(cCodeEtat == '+')	)	)				
					{
						// sauvegarder la valeur du code
						psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
						if(cCodeEtat == '-')
						{
							psSrvReadWrite->sObject[usInd].sValue.b = TRUE;
						}
						else
						{
							psSrvReadWrite->sObject[usInd].sValue.b = FALSE;
						}
						//on a trouvé la donnée
						usIndRessource++;
						
					}
					sprintf(achAdresse,"%s%c%d", WIT_ADR_RESSOURCE_AL_SEUIL_HAUT, CAR_SLASH, iNumRessource);
					if(	(WITRechercheAdrDonnees(psSrvReadWrite,achAdresse,&usInd)	)&&
						((cCodeEtat == '=')||(cCodeEtat == '-')||(cCodeEtat == '+')	)	)				
					{
						// sauvegarder la valeur du code
						if(cCodeEtat == '+')
						{
							psSrvReadWrite->sObject[usInd].sValue.b = TRUE;
						}
						else
						{
							psSrvReadWrite->sObject[usInd].sValue.b = FALSE;
						}
						//on a trouvé la donnée
						usIndRessource++;
						
					}

				}
				else
				{
					usErreur = DEVIO_BAD_CONFIG;
					bFin = TRUE;
					DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request ETAT for n ressources, Unable to Decode CODE for %s \n usIndReq: %d > usNbChamps %d",
									achNumRessource,
									usIndReq,
									usNbChamps);
				}

				////////
				// Etat de la ressource
				////////
				sprintf(achAdresse,"%s%c%d", WIT_ADR_RESSOURCE_ETAT, CAR_SLASH, iNumRessource);
				// passer au champs suivant
				usIndReq++;

				// securite
				if(usIndReq < usNbChamps)
				{
					// le champ suivant est l'etat
					// il faut rechercher dans les donnees du bloc, la donnee ayant 
					// pour adresse RESSOURCE_ETAT/xxx
					if(WITRechercheAdrDonnees(psSrvReadWrite,achAdresse,&usInd))
					{
						// suivant le type de donnees
						// Modif CF 17/10/06
						usErreur = WITExtraitValeurNumerique(psChamps[usIndReq].acField,psSrvReadWrite->sObject[usInd].usType,&(psSrvReadWrite->sObject[usInd].sValue));
						psSrvReadWrite->sObject[usInd].usState = usErreur; //DEVIO_OK ;
						
						// si pas deja incremente pour la ressource en cours
// JR idem
						usIndRessource++;	
						/*if(bIncrementeInd == FALSE)
						{
							
							bIncrementeInd = TRUE ;
						}*/
					}
				}
				else
				{
					usErreur = DEVIO_BAD_CONFIG;
					bFin = TRUE;
					DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request ETAT for n ressources, Unable to Decode ETAT_RESSOURCE for %s\n usIndReq: %d > usNbChamps %d",
									achNumRessource,
									usIndReq,
									usNbChamps);
				}
				
				bIncrementeInd = FALSE ;
//JR ici c'est l'incrémentation pour la ressource suivante
				iNumRessource++;

			
			}// FIN pour le max de ressource (255)

		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request ETAT for n ressources, Unable to Decode ");
		}

	}
	else
	{
		// trame non attendu
		usErreur = DEVIO_FRAMING_ERROR;
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request ETAT= for n ressources expected");
	}


return(usErreur);

}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITDecodePDUREVAL()
//
//    DESCRIPTION :
//		traite la reponse EVAL
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		USHORT : StatusDevio
//
//----------------------------------------------------------------------------
USHORT WITDecodePDUREVAL (PDEVIO_SRV_READWRITE psSrvReadWrite,
						 PWIT_FIELD_RECEIVE psChamps,
						 USHORT usNbChamps)
{

USHORT usErreur = DEVIO_NOT_SUPPORTED;

return(usErreur);

}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITDecodePDUREXT()
//
//    DESCRIPTION :
//		traite la reponse EXT
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		USHORT : StatusDevio
//
//----------------------------------------------------------------------------
USHORT WITDecodePDUREXT (PDEVIO_SRV_READWRITE psSrvReadWrite,
						 PWIT_FIELD_RECEIVE psChamps,
						 USHORT usNbChamps)
{

USHORT usErreur = DEVIO_OK;
USHORT	usInd;	
USHORT usIndReq = 0;   // on ignore le premier champs 
USHORT usLng,usEtat;
PCHAR	pszToken = NULL;

	// REPONSE : // EXT=|SEPARATOR|N° serie extension|SEPARATOR|type de carte
	//				|SEPARATOR|N° version|SEPARATOR|Etat extension

	// Ajout CF 05/08/07 pour sécurité
	// on teste le premier champs
	if((psChamps[usIndReq].acField[0] == 'E') || (psChamps[usIndReq].acField[0] == 'e'))
	{
		// on continue
		usIndReq = 1; // on ignore le premier champs

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est le numero de serie
			// il faut rechercher dans les donnees du bloc, la donnee ayant 
			// pour adresse NUM_SERIE_EXT
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_NUM_SERIE_EXT,&usInd))
			{
				psSrvReadWrite->sObject[usInd].sValue.ul = atol(psChamps[usIndReq].acField);
				psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request EXT, Unable to find RESSOURCE_ETAT ");
		}

		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est le type de carte compose de plusieurs donnees
			pszToken = strtok(psChamps[usIndReq].acField, CH_PIPE );

			if (pszToken != NULL)
			{
				// Nb Di
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_NB_DI_EXT,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi( pszToken );
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}

				pszToken = strtok(NULL , CH_PIPE );
				if (pszToken != NULL)
				{
					// Nb Do
					if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_NB_DO_EXT,&usInd))
					{
						psSrvReadWrite->sObject[usInd].sValue.us = atoi( pszToken );
						psSrvReadWrite->sObject[usInd].usState = DEVIO_OK;
					}

					pszToken = strtok(NULL , CH_PIPE );
					if (pszToken != NULL)
					{
						// Nb Ai
						if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_NB_AI_EXT,&usInd))
						{
							psSrvReadWrite->sObject[usInd].sValue.us = atoi( pszToken );
							psSrvReadWrite->sObject[usInd].usState = DEVIO_OK;
						}

						pszToken = strtok(NULL , CH_PIPE );
						if (pszToken != NULL)
						{
							// Nb Ao
							if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_NB_AO_EXT,&usInd))
							{
								psSrvReadWrite->sObject[usInd].sValue.us = atoi( pszToken );
								psSrvReadWrite->sObject[usInd].usState = DEVIO_OK;
							}

							pszToken = strtok(NULL , CH_PIPE );
							if (pszToken != NULL)
							{
								// Nb Uart
								if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_NB_UART_EXT,&usInd))
								{
									psSrvReadWrite->sObject[usInd].sValue.us = atoi( pszToken );
									psSrvReadWrite->sObject[usInd].usState = DEVIO_OK;
								}

								pszToken = strtok(NULL , CH_PIPE );
								if (pszToken != NULL)
								{
									// Nb Divers
									if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_NB_DIVERS_EXT,&usInd))
									{
										psSrvReadWrite->sObject[usInd].sValue.us = atoi( pszToken );
										psSrvReadWrite->sObject[usInd].usState = DEVIO_OK;
									}
								}

							}

						}

					}

				}
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request EXT, Unable to find TYPE of CARD ");
		}

		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est le numero de version
			// il faut rechercher dans les donnees du bloc, la donnee ayant 
			// pour adresse NUM_VERSION_EXT
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_NUM_VERSION_EXT,&usInd))
			{
				usLng = (USHORT)(strlen(psChamps[usIndReq].acField)+1);
				// securite
				if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
					(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
				{
					// sauvegarder la valeur de la version
					strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData,psChamps[usIndReq].acField );
					psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(psChamps[usIndReq].acField )+1);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request EXT, Unable to find VERSION ");
		}

		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est l'etat de l'extention
			// il faut rechercher dans les donnees du bloc, la donnee ayant 
			// pour adresse ETAT_EXT
			// numerique
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_ETAT_EXT,&usInd))
			{
				psSrvReadWrite->sObject[usInd].sValue.us = atoi( psChamps[usIndReq].acField ); // BUG !! psChamps[usIndReq].acField remplace pszToken
				psSrvReadWrite->sObject[usInd].usState = DEVIO_OK;
			}
			
			// libelle
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_ETAT_LIB_EXT,&usInd))
			{
				usEtat = atoi( psChamps[usIndReq].acField);

				// suivant la valeur de l'etat
				switch(usEtat)
				{
				case 0:
					usLng = (USHORT)(strlen(LIB_00_EXT)+1);
					// securite
					if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
						(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
					{
						// sauvegarder la valeur de la version
						strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData,LIB_00_EXT);
						psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_00_EXT )+1);
						psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;

					}
					else
					{
						psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL ;
					}

					break;
				case 1:
					usLng = (USHORT)(strlen(LIB_01_EXT)+1);
					// securite
					if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
						(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
					{
						// sauvegarder la valeur de la version
						strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData,LIB_01_EXT );
						psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_01_EXT)+1);
						psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;

					}
					else
					{
						psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL ;
					}

					break;
				case 2:
					usLng = (USHORT)(strlen(LIB_02_EXT)+1);
					// securite
					if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
						(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
					{
						// sauvegarder la valeur de la version
						strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData,LIB_02_EXT );
						psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_02_EXT )+1);
						psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;

					}
					else
					{
						psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL ;
					}

					break;
				case 3:
					usLng = (USHORT)(strlen(LIB_03_EXT)+1);
					// securite
					if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
						(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
					{
						// sauvegarder la valeur de la version
						strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData,LIB_03_EXT );
						psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_03_EXT )+1);
						psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;

					}
					else
					{
						psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL ;
					}

					break;
				case 4:
					usLng = (USHORT)(strlen(LIB_04_EXT)+1);
					// securite
					if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
						(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
					{
						// sauvegarder la valeur de la version
						strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData,LIB_04_EXT );
						psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_04_EXT )+1);
						psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;

					}
					else
					{
						psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL ;
					}

					break;
				case 5:
					usLng = (USHORT)(strlen(LIB_05_EXT)+1);
					// securite
					if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
						(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
					{
						// sauvegarder la valeur de la version
						strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData,LIB_05_EXT);
						psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_05_EXT)+1);
						psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;

					}
					else
					{
						psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL ;
					}

					break;
				case 6:
					usLng = (USHORT)(strlen(LIB_06_EXT)+1);
					// securite
					if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
						(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
					{
						// sauvegarder la valeur de la version
						strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData,LIB_06_EXT);
						psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_06_EXT )+1);
						psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;

					}
					else
					{
						psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL ;
					}

					break;
				case 7:
					usLng = (USHORT)(strlen(LIB_07_EXT)+1);
					// securite
					if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
						(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
					{
						// sauvegarder la valeur de la version
						strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData,LIB_07_EXT);
						psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_07_EXT )+1);
						psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;

					}
					else
					{
						psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL ;
					}

					break;
				case 8:
					usLng = (USHORT)(strlen(LIB_08_EXT)+1);
					// securite
					if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
						(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
					{
						// sauvegarder la valeur de la version
						strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData,LIB_08_EXT);
						psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_08_EXT )+1);
						psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;

					}
					else
					{
						psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL ;
					}

					break;
				case 9:
					usLng = (USHORT)(strlen(LIB_09_EXT)+1);
					// securite
					if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
						(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
					{
						// sauvegarder la valeur de la version
						strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData,LIB_09_EXT);
						psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_09_EXT )+1);
						psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;

					}
					else
					{
						psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL ;
					}

					break;
				case 10:
					usLng = (USHORT)(strlen(LIB_10_EXT)+1);
					// securite
					if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
						(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
					{
						// sauvegarder la valeur de la version
						strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData,LIB_10_EXT);
						psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_10_EXT )+1);
						psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;

					}
					else
					{
						psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL ;
					}

					break;
				case 11:
					usLng = (USHORT)(strlen(LIB_11_EXT)+1);
					// securite
					if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
						(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
					{
						// sauvegarder la valeur de la version
						strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData,LIB_11_EXT );
						psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_11_EXT )+1);
						psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;

					}
					else
					{
						psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL ;
					}

					break;
				case 12:
					usLng = (USHORT)(strlen(LIB_12_EXT)+1);
					// securite
					if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
						(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
					{
						// sauvegarder la valeur de la version
						strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData,LIB_12_EXT);
						psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_12_EXT)+1);
						psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;

					}
					else
					{
						psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL ;
					}

					break;
				case 13:
					usLng = (USHORT)(strlen(LIB_13_EXT)+1);
					// securite
					if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
						(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
					{
						// sauvegarder la valeur de la version
						strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData,LIB_13_EXT );
						psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_13_EXT)+1);
						psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;

					}
					else
					{
						psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL ;
					}

					break;
				case 14:
					usLng = (USHORT)(strlen(LIB_14_EXT)+1);
					// securite
					if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
						(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
					{
						// sauvegarder la valeur de la version
						strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData,LIB_14_EXT);
						psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_14_EXT)+1);
						psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;

					}
					else
					{
						psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL ;
					}

					break;
				
				default:
					usLng = (USHORT)(strlen(LIB_15_EXT)+1);
					// securite
					if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
						(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
					{
						// sauvegarder la valeur de la version
						strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData,LIB_15_EXT);
						psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_15_EXT)+1);
						psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;

					}
					else
					{
						psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL ;
					}

					break;
				}
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request EXT, Unable to find STATE ");
		}

	}
	else
	{
		// trame non attendu
		usErreur = DEVIO_FRAMING_ERROR;
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request EXT= expected");
	}

return(usErreur);

}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITDecodePDURI()
//
//    DESCRIPTION :
//		traite la reponse I
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		USHORT : StatusDevio
//
//----------------------------------------------------------------------------
USHORT WITDecodePDURI (PDEVIO_SRV_READWRITE psSrvReadWrite,
						 PWIT_FIELD_RECEIVE psChamps,
						 USHORT usNbChamps)
{

USHORT usErreur = DEVIO_OK;
USHORT	usInd;	
USHORT usIndReq = 0;   // on ignore le premier champs 
USHORT usLng, usType;

	// REPONSE : // I=|SEPARATOR|identité|SEPARATOR|n° serie
	//				|SEPARATOR|type appareil|SEPARATOR|Version
	//				|SEPARATOR|N° tel ou adresse|SEPARATOR|N° identification

	// Ajout CF 05/08/07 pour sécurité
	// on teste le premier champs
	if((psChamps[usIndReq].acField[0] == 'I') || (psChamps[usIndReq].acField[0] == 'i'))
	{
		// on continue
		usIndReq = 1; // on ignore le premier champs

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est l'identite de l'appareil
			// il faut rechercher dans les donnees du bloc, la donnee ayant 
			// pour adresse APP_I
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_APP_I,&usInd))
			{
				usLng = (USHORT)(strlen(psChamps[usIndReq].acField )+1);
				// securite
				if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
					(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
				{
					// sauvegarder la valeur de l'identite de l'appareil
					strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData,psChamps[usIndReq].acField );
					psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(psChamps[usIndReq].acField )+1);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
				else
				{
					psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL;
				}
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request I, Unable to find IDENTITY ");
		}

		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est le numero de serie
			// il faut rechercher dans les donnees du bloc, la donnee ayant 
			// pour adresse NUM_SERIE_I
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_NUM_SERIE_I,&usInd))
			{
				usLng = (USHORT)(strlen(psChamps[usIndReq].acField )+1);
				// securite
				if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
					(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
				{
					// sauvegarder la valeur de l'identite de l'appareil
					strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData,psChamps[usIndReq].acField );
					psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(psChamps[usIndReq].acField )+1);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
				else
				{
					psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL;
				}
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request I, Unable to find Serial Number ");
		}

		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est le type de l'appareil
			// il faut rechercher dans les donnees du bloc, la donnee ayant 
			// pour adresse TYPE_APP
			sscanf(psChamps[usIndReq].acField,"%hx" , &usType);
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_TYPE_APP_I,&usInd))
			{
				// sauvegarder la valeur de l'identite de l'appareil (en hexa)
				psSrvReadWrite->sObject[usInd].sValue.us = usType;
				psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
			}
			// il peut etre remonte sous forme de libelle
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_TYPE_APP_LIB_I,&usInd))
			{
				// securite
				if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
					(psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax >=MAX_LEN_TYPE_APP))
				{
					// suivant le type 
					switch(usType)
					{
					case 16:
						strcpy(psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, LIB_MONET2);
						break;
					case 18:
						strcpy(psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, LIB_BIMONET);
						break;
					case 32:
						strcpy(psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, LIB_FORCE100);
						break;
					case 36:
						strcpy(psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, LIB_FORCEX);
						break;
					case 37:
						strcpy(psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, LIB_FORCEBIMODEM);
						break;
					case 38:
						strcpy(psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, LIB_FORCEMINI);
						break;
					case 39:
						strcpy(psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, LIB_FORCEPLUS);
						break;
					case 40:
						strcpy(psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, LIB_FORCEECO);
						break;
					case 42:
						strcpy(psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, LIB_CLIP);
						break;
					case 41:
						strcpy(psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, LIB_CLIPNANO);
						break;
					case 48:
						strcpy(psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, LIB_MODEMRTC);
						break;
					case 49:
						strcpy(psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, LIB_MODEMBUS);
						break;
					case 50:
						strcpy(psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, LIB_MODEMRADIO);
						break;
					case 51:
						strcpy(psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, LIB_MODEMLS);
						break;
					}
				}
				else
				{
					psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL ;
				}
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request I, Unable to find TYPE ");
		}

		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est version logiciel
			// il faut rechercher dans les donnees du bloc, la donnee ayant 
			// pour adresse VERSION_LOG_I
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_VERSION_LOG_I,&usInd))
			{
				usLng = (USHORT)(strlen(psChamps[usIndReq].acField )+1);
				// securite
				if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
					(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
				{
					// sauvegarder la valeur de l'identite de l'appareil
					strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData,psChamps[usIndReq].acField );
					psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(psChamps[usIndReq].acField )+1);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
				else
				{
					psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL;
				}
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request I, Unable to find VERSION ");
		}

		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est numero d'identification du site
			// il faut rechercher dans les donnees du bloc, la donnee ayant 
			// pour adresse NUM_ID_I
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_NUM_ID_I,&usInd))
			{
				usLng = (USHORT)(strlen(psChamps[usIndReq].acField )+1);
				// securite
				if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
					(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
				{
					// sauvegarder la valeur de l'identite de l'appareil
					strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData,psChamps[usIndReq].acField );
					psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(psChamps[usIndReq].acField )+1);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
				else
				{
					psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL;
				}
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request I, Unable to find SITE Number ");
		}

		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est numero de tel ou adresse reseau
			// il faut rechercher dans les donnees du bloc, la donnee ayant 
			// pour adresse NUM_TEL_I
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_NUM_TEL_I,&usInd))
			{
				usLng = (USHORT)(strlen(psChamps[usIndReq].acField )+1);
				// securite
				if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
					(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
				{
					// sauvegarder la valeur de l'identite de l'appareil
					strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData,psChamps[usIndReq].acField );
					psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(psChamps[usIndReq].acField )+1);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
				else
				{
					psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL;
				}
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request I, Unable to find Telephon number ");
		}

	}
	else
	{
		// trame non attendu
		usErreur = DEVIO_FRAMING_ERROR;
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request I= expected");
	}

return(usErreur);

}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITDecodePDURIDENT()
//
//    DESCRIPTION :
//		traite la reponse IDENT
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		USHORT : StatusDevio
//
//----------------------------------------------------------------------------
USHORT WITDecodePDURIDENT (PDEVIO_SRV_READWRITE psSrvReadWrite,
						 PWIT_FIELD_RECEIVE psChamps,
						 USHORT usNbChamps)
{
	
	USHORT usErreur = DEVIO_OK;
	USHORT usInd, usLng, usType;
	USHORT usIndReq = 0;

	// Ajout CF 05/08/07 pour sécurité
	// on teste le premier champs
	if((psChamps[usIndReq].acField[0] == 'I') || (psChamps[usIndReq].acField[0] == 'i'))
	{
		// on continue
		usIndReq = 1; // on ignore le premier champs

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est l'identite de l'appareil
			// il faut rechercher dans les donnees du bloc, la donnee ayant 
			// pour adresse IDENT_APP
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_IDENT_APP,&usInd))
			{
				usLng = (USHORT)(strlen(psChamps[usIndReq].acField )+1);
				// securite
				if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
					(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
				{
					// sauvegarder la valeur de l'identite de l'appareil
					strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData,psChamps[usIndReq].acField );
					psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(psChamps[usIndReq].acField )+1);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
				else
				{
					psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL;
				}
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request IDENT, Unable to find Identity ");
		}

		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est la version logicielle
			// il faut rechercher dans les donnees du bloc, la donnee ayant 
			// pour adresse VERSION_LOG
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_VERSION_LOG,&usInd))
			{
				usLng = (USHORT)(strlen(psChamps[usIndReq].acField )+1);
				// securite
				if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
					(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
				{
					// sauvegarder la valeur de l'identite de l'appareil
					strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData,psChamps[usIndReq].acField );
					psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(psChamps[usIndReq].acField )+1);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
				else
				{
					psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL ;
				}
			}
		}
		else
		{
			// erreur de conf
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request IDENT, Unable to find VERSION ");
		}

		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est le type de l'appareil
			// il faut rechercher dans les donnees du bloc, la donnee ayant 
			// pour adresse TYPE_APP
			sscanf(psChamps[usIndReq].acField,"%hx" , &usType);
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_TYPE_APP,&usInd))
			{
				// sauvegarder la valeur de l'identite de l'appareil (en hexa)
				psSrvReadWrite->sObject[usInd].sValue.us = usType;
				psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
			}
			// il peut etre remonte sous forme de libelle
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_TYPE_APP_LIB,&usInd))
			{
				// securite
				if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
					(psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax >=MAX_LEN_TYPE_APP))
				{
					// suivant le type 
					switch(usType)
					{
					case 16:
						strcpy(psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, LIB_MONET2);
						psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_MONET2)+1);
						break;
					case 18:
						strcpy(psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, LIB_BIMONET);
						psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_BIMONET)+1);
						break;
					case 32:
						strcpy(psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, LIB_FORCE100);
						psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_FORCE100)+1);
						break;
					case 36:
						strcpy(psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, LIB_FORCEX);
						psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_FORCEX)+1);
						break;
					case 37:
						strcpy(psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, LIB_FORCEBIMODEM);
						psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_FORCEBIMODEM)+1);
						break;
					case 38:
						strcpy(psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, LIB_FORCEMINI);
						psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_FORCEMINI)+1);
						break;
					case 39:
						strcpy(psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, LIB_FORCEPLUS);
						psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_FORCEPLUS)+1);
						break;
					case 40:
						strcpy(psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, LIB_FORCEECO);
						psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_FORCEECO)+1);
						break;
					case 42:
						strcpy(psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, LIB_CLIP);
						psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_CLIP)+1);
						break;
					case 41:
						strcpy(psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, LIB_CLIPNANO);
						psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_CLIPNANO)+1);
						break;
					case 48:
						strcpy(psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, LIB_MODEMRTC);
						psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_MODEMRTC)+1);
						break;
					case 49:
						strcpy(psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, LIB_MODEMBUS);
						psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_MODEMBUS)+1);
						break;
					case 50:
						strcpy(psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, LIB_MODEMRADIO);
						psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_MODEMRADIO)+1);
						break;
					case 51:
						strcpy(psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, LIB_MODEMLS);
						psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_MODEMLS)+1);
						break;
					default:
						strcpy(psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, LIB_DEFAUT);
						psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_DEFAUT)+1);
						break;
				}
				}
				else
				{
					psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL ;
				}
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request IDENT, Unable to find TYPE ");
		}

	}
	else
	{
		// trame non attendu
		usErreur = DEVIO_FRAMING_ERROR;
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request IDENT= expected");
	}


return(usErreur);

}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITDecodePDURLVAR()
//
//    DESCRIPTION :
//		traite la reponse LVAR
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		USHORT : StatusDevio
//
//----------------------------------------------------------------------------
USHORT WITDecodePDURLVAR (PDEVIO_SRV_READWRITE psSrvReadWrite,
						 PWIT_FIELD_RECEIVE psChamps,
						 USHORT usNbChamps)
{

USHORT usErreur = DEVIO_NOT_SUPPORTED;

return(usErreur);

}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITDecodePDURMEMOIRE()
//
//    DESCRIPTION :
//		traite la reponse MEMOIRE
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		USHORT : StatusDevio
//
//----------------------------------------------------------------------------
USHORT WITDecodePDURMEMOIRE (PDEVIO_SRV_READWRITE psSrvReadWrite,
						 PWIT_FIELD_RECEIVE psChamps,
						 USHORT usNbChamps)
{

USHORT usErreur = DEVIO_OK;
USHORT usIndReq = 1;   // on ignore le premier champs 
USHORT usValeur;

	// REPONSE : // STATUT 000 OK ou STATUT 002 BUSY

	// securite
	if(usIndReq < usNbChamps)
	{
		// le champ suivant est l'etat de la memoire
		usValeur = atoi(psChamps[usIndReq].acField);
		if(usValeur > 0)
		{
			psSrvReadWrite->sObject[0].sValue.c = '2';
		}
		else
		{
			psSrvReadWrite->sObject[0].sValue.c = '0';
		}
		psSrvReadWrite->sObject[0].usState = DEVIO_OK ;
	}
	else
	{
		usErreur = DEVIO_BAD_CONFIG;
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request MEMOIRE, Unable to find STATUT Code ");
	}

return(usErreur);

}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITDecodePDURMODEM()
//
//    DESCRIPTION :
//		traite la reponse MODEM
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		USHORT : StatusDevio
//
//----------------------------------------------------------------------------
USHORT WITDecodePDURMODEM (PDEVIO_SRV_READWRITE psSrvReadWrite,
						 PWIT_FIELD_RECEIVE psChamps,
						 USHORT usNbChamps)
{

USHORT usErreur = DEVIO_OK;
USHORT	usInd;	
USHORT usIndReq = 0; 
USHORT usLng;
BOOL bCommunication = FALSE;

	// REPONSE : // MODEM=|SEPARATOR|Phase|SEPARATOR|ETat
	//				|SEPARATOR|Mode


	// Ajout CF 05/08/07 pour sécurité
	// on teste le premier champs
	if((psChamps[usIndReq].acField[0] == 'M') || (psChamps[usIndReq].acField[0] == 'm'))
	{
		// on continue
		usIndReq = 1;   // on ignore le premier champs
	
		// securite
		if(usIndReq < usNbChamps)
		{
			// obligatoire pour la suite
			if(psChamps[usIndReq].acField[0] == 'C')
			{
				bCommunication = TRUE;
			}
			// le champ suivant est la phase du modem
			// il faut rechercher dans les donnees du bloc, la donnee ayant 
			// pour adresse MODEM_PHASE
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_MODEM_PHASE,&usInd))
			{
				psSrvReadWrite->sObject[usInd].sValue.c = psChamps[usIndReq].acField[0];
				psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
			}

			// il faut rechercher dans les donnees du bloc, la donnee ayant 
			// pour adresse MODEM_PHASE type libelle
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_MODEM_PHASE_LIB,&usInd))
			{
				// suivant le caract de phase
				switch(psChamps[usIndReq].acField[0])
				{
				// phase veille
				case 'V':
					usLng = (USHORT)(strlen(LIB_VEILLE)+1);
					// securite
					if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
						(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
					{
						// sauvegarder la valeur de la phase
						strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, LIB_VEILLE);
						psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_VEILLE )+1);
						psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
					}
					else
					{
						psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL ;
					}
					break;
				// phase Acheminement
				case 'A':
					usLng = (USHORT)(strlen(LIB_ACHEMINEMENT)+1);
					// securite
					if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
						(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
					{
						// sauvegarder la valeur de la phase
						strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, LIB_ACHEMINEMENT);
						psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_ACHEMINEMENT )+1);
						psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
					}
					else
					{
						psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL ;
					}
					break;
				// phase Reponse
				case 'R':
					usLng = (USHORT)(strlen(LIB_REPONSE)+1);
					// securite
					if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
						(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
					{
						// sauvegarder la valeur de la phase
						strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, LIB_REPONSE);
						psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_REPONSE )+1);
						psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
					}
					else
					{
						psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL ;
					}
					break;
				// phase Communication
				case 'C':
					usLng = (USHORT)(strlen(LIB_COMMUNICATION)+1);
					// securite
					if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
						(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
					{
						// sauvegarder la valeur de la phase
						strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, LIB_COMMUNICATION);
						psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_COMMUNICATION)+1);
						psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
					}
					else
					{
						psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL ;
					}
					break;
				default:
					// erreur
					usErreur = DEVIO_BAD_CONFIG;
					DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request MODEM, Bad value for PHASE ");
					break;
				}
			}
			// si pas d'erreur 
			if(usErreur == DEVIO_OK)
			{
				// passer au champs suivant
				usIndReq++;

				// securite
				if(usIndReq < usNbChamps)
				{
					// le champ suivant est l etat du modem
					// il faut rechercher dans les donnees du bloc, la donnee ayant 
					// pour adresse MODEM_ETAT sauf si communication 
					// c'est le numero de port utilise par le modem

					if(bCommunication)
					{
						// Etat renseigne a chaine vide
						// en libelle 
						if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_MODEM_ETAT_LIB,&usInd))
						{
							// securite
							if(psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData)
							{
								strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, CHAINE_VIDE);
								psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = 0;
								psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
							}
							else
							{
								psSrvReadWrite->sObject[usInd].usState = DEVIO_BAD_CONFIG;
							}
						}
						// en valeur numerique
						if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_MODEM_ETAT,&usInd))
						{
							psSrvReadWrite->sObject[usInd].sValue.c = 0;
							psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
						}

						// il faut renseigner le champs
						// Numero de port utilise
						if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_MODEM_NUM_APPLI,&usInd))
						{
							usLng = (USHORT)(strlen(psChamps[usIndReq].acField)+1);
							// securite
							if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
								(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
							{
								// sauvegarder la valeur de la phase
								strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, psChamps[usIndReq].acField);
								psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = usLng;
								psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
							}
							else
							{
								psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL ;
							}
						}
					}
					else
					{
						// le champ suivant est la phase du modem
						// il faut rechercher dans les donnees du bloc, la donnee ayant 
						// pour adresse MODEM_ETAT
						// en char
						if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_MODEM_ETAT,&usInd))
						{
							psSrvReadWrite->sObject[usInd].sValue.c = psChamps[usIndReq].acField[0];
							psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
						}

						// en libelle 
						if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_MODEM_ETAT_LIB,&usInd))
						{
							// suivant le caract de l'etat
							switch(psChamps[usIndReq].acField[0])
							{
							case '.':
								usLng = (USHORT)(strlen(LIB_ATTENTE)+1);
								// securite
								if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
									(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
								{
									// sauvegarder la valeur de l'etat
									strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, LIB_ATTENTE);
									psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_ATTENTE)+1);
									psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
								}
								else
								{
									psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL ;
								}
								break;
							case 'X':
								usLng = (USHORT)(strlen(LIB_DEF_CNX)+1);
								// securite
								if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
									(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
								{
									// sauvegarder la valeur de l'etat
									strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, LIB_DEF_CNX);
									psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_DEF_CNX)+1);
									psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
								}
								else
								{
									psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL ;
								}
								break;
							case '?':
								usLng = (USHORT)(strlen(LIB_PAS_CORRESPONDANT)+1);
								// securite
								if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
									(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
								{
									// sauvegarder la valeur de l'etat
									strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, LIB_PAS_CORRESPONDANT);
									psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_PAS_CORRESPONDANT)+1);
									psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
								}
								else
								{
									psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL ;
								}
								break;
							case '!':
								usLng = (USHORT)(strlen(LIB_TPS_MAX_ACHEMINEMENT)+1);
								// securite
								if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
									(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
								{
									// sauvegarder la valeur de l'etat
									strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, LIB_TPS_MAX_ACHEMINEMENT);
									psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_TPS_MAX_ACHEMINEMENT)+1);
									psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
								}
								else
								{
									psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL ;
								}
								break;
							case 'R':
								usLng = (USHORT)(strlen(LIB_DEF_RETOUR)+1);
								// securite
								if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
									(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
								{
									// sauvegarder la valeur de l'etat
									strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, LIB_DEF_RETOUR);
									psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_DEF_RETOUR)+1);
									psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
								}
								else
								{
									psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL ;
								}
								break;
							case 'A':
								usLng = (USHORT)(strlen(LIB_DEF_ALLER)+1);
								// securite
								if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
									(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
								{
									// sauvegarder la valeur de l'etat
									strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, LIB_DEF_ALLER);
									psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_DEF_ALLER)+1);
									psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
								}
								else
								{
									psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL ;
								}
								break;
							case 'H':
								usLng = (USHORT)(strlen(LIB_DIR_HS)+1);
								// securite
								if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
									(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
								{
									// sauvegarder la valeur de l'etat
									strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, LIB_DIR_HS);
									psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_DIR_HS)+1);
									psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
								}
								else
								{
									psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL ;
								}
								break;
							case 'I':
								usLng = (USHORT)(strlen(LIB_DEMANDE_RACCROCHE)+1);
								// securite
								if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
									(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
								{
									// sauvegarder la valeur de l'etat
									strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, LIB_DEMANDE_RACCROCHE);
									psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_DEMANDE_RACCROCHE)+1);
									psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
								}
								else
								{
									psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL ;
								}
								break;
							case 'E':
								usLng = (USHORT)(strlen(LIB_APPEL_ERRONE)+1);
								// securite
								if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
									(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
								{
									// sauvegarder la valeur de l'etat
									strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, LIB_APPEL_ERRONE);
									psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_APPEL_ERRONE)+1);
									psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
								}
								else
								{
									psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL ;
								}
								break;
							case '1':
								usLng = (USHORT)(strlen(LIB_DEF_APPEL_V21)+1);
								// securite
								if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
									(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
								{
									// sauvegarder la valeur de l'etat
									strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, LIB_DEF_APPEL_V21);
									psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_DEF_APPEL_V21)+1);
									psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
								}
								else
								{
									psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL ;
								}
								break;
							case '2':
								usLng = (USHORT)(strlen(LIB_DEF_APPEL_V22)+1);
								// securite
								if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
									(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
								{
									// sauvegarder la valeur de l'etat
									strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, LIB_DEF_APPEL_V22);
									psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_DEF_APPEL_V22)+1);
									psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
								}
								else
								{
									psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL ;
								}
								break;
							case '5':
								usLng = (USHORT)(strlen(LIB_ERR_REP_V22)+1);
								// securite
								if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
									(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
								{
									// sauvegarder la valeur de l'etat
									strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, LIB_ERR_REP_V22);
									psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_ERR_REP_V22)+1);
									psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
								}
								else
								{
									psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL ;
								}
								break;
							case 'S':
								usLng = (USHORT)(strlen(LIB_RACCROCHE_NUM)+1);
								// securite
								if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
									(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
								{
									// sauvegarder la valeur de l'etat
									strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, LIB_RACCROCHE_NUM);
									psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_RACCROCHE_NUM)+1);
									psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
								}
								else
								{
									psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL ;
								}
								break;
							case 'T':
								usLng = (USHORT)(strlen(LIB_DEF_TONALITE)+1);
								// securite
								if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
									(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
								{
									// sauvegarder la valeur de l'etat
									strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, LIB_DEF_TONALITE);
									psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_DEF_TONALITE)+1);
									psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
								}
								else
								{
									psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL ;
								}
								break;
							case 'O':
								usLng = (USHORT)(strlen(LIB_OCCUPE)+1);
								// securite
								if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
									(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
								{
									// sauvegarder la valeur de l'etat
									strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, LIB_OCCUPE);
									psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_OCCUPE)+1);
									psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
								}
								else
								{
									psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL ;
								}
								break;
							case 'D':
								usLng = (USHORT)(strlen(LIB_PERTE_PORTEUSE)+1);
								// securite
								if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
									(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
								{
									// sauvegarder la valeur de l'etat
									strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, LIB_PERTE_PORTEUSE);
									psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_PERTE_PORTEUSE)+1);
									psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
								}
								else
								{
									psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL ;
								}
								break;
							default:
								// Erreur etat Inconnu
								usErreur = DEVIO_BAD_CONFIG;
								DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request MODEM, Bad value for STATE ");
								break;

							}
						}
					}
					// si pas d'erreur 
					if(usErreur == DEVIO_OK)
					{
						// passer au champs suivant
						usIndReq++;

						// securite
						if(usIndReq < usNbChamps)
						{
							// le champ suivant est le mode
							// il faut rechercher dans les donnees du bloc, la donnee ayant 
							// pour adresse MODEM_MODE
							// en char
							if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_MODEM_MODE,&usInd))
							{
								psSrvReadWrite->sObject[usInd].sValue.c = psChamps[usIndReq].acField[0];
								psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
							}

							// en libelle
							if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_MODEM_MODE_LIB,&usInd))
							{
								// suivant le caract du mode
								switch(psChamps[usIndReq].acField[0])
								{
								case 'A':
									usLng = (USHORT)(strlen(LIB_ALLER)+1);
									// securite
									if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
										(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
									{
										// sauvegarder la valeur de l'etat
										strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, LIB_ALLER);
										psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_ALLER)+1);
										psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
									}
									else
									{
										psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL ;
									}
									break;
								case 'R':
									usLng = (USHORT)(strlen(LIB_RETOUR)+1);
									// securite
									if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
										(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
									{
										// sauvegarder la valeur de l'etat
										strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, LIB_RETOUR);
										psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(LIB_RETOUR)+1);
										psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
									}
									else
									{
										psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL ;
									}
									break;
								default:
									// mode inconnu
									usErreur = DEVIO_BAD_CONFIG;
									DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request MODEM, Bad value for MODE ");
								}
							}
						}
						else
						{
							usErreur = DEVIO_BAD_CONFIG;
							DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request MODEM, Unable to find MODE ");
						}

					}
				}
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request MODEM, Unable to decode ");
		}

	}
	else
	{
		// trame non attendu
		usErreur = DEVIO_FRAMING_ERROR;
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request MODEM= expected");
	}
	
return(usErreur);

}
//----------------------------------------------------------------------------
//    FONCTION :
//       WITDecodePDURPAR()
//
//    DESCRIPTION :
//		traite la reponse PAR
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		USHORT : StatusDevio
//
//----------------------------------------------------------------------------
USHORT WITDecodePDURPAR (PDEVIO_SRV_READWRITE psSrvReadWrite,
						 PWIT_FIELD_RECEIVE psChamps,
						 USHORT usNbChamps)
{


USHORT usErreur = DEVIO_OK;
USHORT	usInd;	
USHORT usIndReq = 0; 
USHORT usLng;

	// REPONSE : // PAR=|SEPARATOR|Adresse du début de lecture|
	//				|SEPARATOR|100 octets de données en hexa ou moins

	// Ajout CF 05/08/07 pour sécurité
	// on teste le premier champs
	if((psChamps[usIndReq].acField[0] == 'P') || (psChamps[usIndReq].acField[0] == 'p'))
	{
		// on continue
		usIndReq = 2; // on ignore les 2 premiers champs

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est les donnees
			// il faut rechercher dans les donnees du bloc, la donnee ayant 
			// pour adresse DONNEES_PAR
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_DONNEES_PAR,&usInd))
			{
				usLng = (USHORT)(strlen(psChamps[usIndReq].acField )+1);
				// securite
				if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
					(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
				{
					// sauvegarder la valeur de la phase
					strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, psChamps[usIndReq].acField);
					psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(psChamps[usIndReq].acField)+1);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
				else
				{
					// erreur
					usErreur = DEVIO_BAD_CONFIG;
					DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PAR, Buffer doesn't exist ");
				}
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PAR, Unable to decode ");
		}

	}
	else
	{
		// trame non attendu
		usErreur = DEVIO_FRAMING_ERROR;
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request PAR= expected");
	}


return(usErreur);

}
//----------------------------------------------------------------------------
//    FONCTION :
//       WITDecodePDURPB()
//
//    DESCRIPTION :
//		traite la reponse PB
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		USHORT : StatusDevio
//
//----------------------------------------------------------------------------
USHORT WITDecodePDURPB (PDEVIO_SRV_READWRITE psSrvReadWrite,
						 PWIT_FIELD_RECEIVE psChamps,
						 USHORT usNbChamps)
{


USHORT usErreur = DEVIO_OK;
USHORT	usInd;	
USHORT usIndReq = 0;  
USHORT usLng;
CHAR	achHeure[3];
CHAR	achMinute[3];

	// REPONSE : // PB=|SEPARATOR|N° de boucle (1 à 4)|
	//				|SEPARATOR|Variable de commande associée à la boucle
	//				|SEPARATOR|hhmm : début de boucle en heure minute pour J1 (lundi)
	//				|SEPARATOR|hhmm : fin de boucle en heure minute pour J1 (lundi)
	//					...
	//				|SEPARATOR|hhmm : début de boucle en heure minute pour J7 (dimanche)
	//				|SEPARATOR|hhmm : fin de boucle en heure minute pour J7 (dimanche)
	//				|SEPARATOR|hhmm : début d'exception en heure minute pour exception N°1
	//				|SEPARATOR|hhmm : fin d'exception en heure minute pour exception N°1
	//				|SEPARATOR|hhmm : début d'exception en heure minute pour exception N°2
	//				|SEPARATOR|hhmm : fin d'exception en heure minute pour exception N°2

	// Ajout CF 05/08/07 pour sécurité
	// on teste le premier champs
	if((psChamps[usIndReq].acField[0] == 'P') || (psChamps[usIndReq].acField[0] == 'p'))
	{
		// on continue
		usIndReq = 1; // on ignore le premier champs

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est le numéro de la boucle
			// il faut rechercher dans les donnees du bloc, la donnee ayant 
			// pour adresse PB_NUM
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_NUM,&usInd))
			{
				// sauvegarder le numero de boucle
				psSrvReadWrite->sObject[usInd].sValue.us = atoi(psChamps[usIndReq].acField);
				psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PB, Unable to decode PB_NUM ");
		}

		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// il faut rechercher dans les donnees du bloc, la donnee ayant 
			// pour adresse PB_VAR
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_VAR,&usInd))
			{
				usLng = (USHORT)(strlen(psChamps[usIndReq].acField )+1);
				// securite
				if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
					(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
				{
					// sauvegarder la valeur de la cmde associe
					strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, psChamps[usIndReq].acField);
					psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(psChamps[usIndReq].acField)+1);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
				else
				{
					// erreur
					usErreur = DEVIO_BAD_CONFIG;
					DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PB, Buffer for PB_VAR doesn't exist");
				}
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PB, Unable to decode PB_VAR ");
		}
		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est le lundi debut
			// on extrait lE JOUR et le MOIS du champs
			// securite
			if(strlen(psChamps[usIndReq].acField) == 4)
			{
				achHeure[0] = psChamps[usIndReq].acField[0];
				achHeure[1] = psChamps[usIndReq].acField[1];
				achHeure[2] = 0;
				achMinute[0] = psChamps[usIndReq].acField[2];
				achMinute[1] = psChamps[usIndReq].acField[3];
				achMinute[2] = 0;

				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PB_LUNDI_DEB_H (heure)
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_LUNDI_DEB_H,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achHeure);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PB_LUNDI_DEB_M (mois)
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_LUNDI_DEB_M,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achMinute);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PB, Unable to decode LUNDI_DEB ");
		}

		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est le lundi fin
			// on extrait lE JOUR et le MOIS du champs
			// securite
			if(strlen(psChamps[usIndReq].acField) == 4)
			{
				achHeure[0] = psChamps[usIndReq].acField[0];
				achHeure[1] = psChamps[usIndReq].acField[1];
				achHeure[2] = 0;
				achMinute[0] = psChamps[usIndReq].acField[2];
				achMinute[1] = psChamps[usIndReq].acField[3];
				achMinute[2] = 0;

				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PB_LUNDI_FIN_H (heure)
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_LUNDI_FIN_H,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achHeure);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PB_LUNDI_FIN_M (mois)
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_LUNDI_FIN_M,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achMinute);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PB, Unable to decode LUNDI_FIN ");
		}

		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est le MARDI debut
			// on extrait lE JOUR et le MOIS du champs
			// securite
			if(strlen(psChamps[usIndReq].acField) == 4)
			{
				achHeure[0] = psChamps[usIndReq].acField[0];
				achHeure[1] = psChamps[usIndReq].acField[1];
				achHeure[2] = 0;
				achMinute[0] = psChamps[usIndReq].acField[2];
				achMinute[1] = psChamps[usIndReq].acField[3];
				achMinute[2] = 0;

				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PB_MARDI_DEB_H (heure)
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_MARDI_DEB_H,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achHeure);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PB_MARDI_DEB_M (mois)
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_MARDI_DEB_M,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achMinute);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PB, Unable to decode MARDI_DEB ");
		}

		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est le MARDI fin
			// on extrait lE JOUR et le MOIS du champs
			// securite
			if(strlen(psChamps[usIndReq].acField) == 4)
			{
				achHeure[0] = psChamps[usIndReq].acField[0];
				achHeure[1] = psChamps[usIndReq].acField[1];
				achHeure[2] = 0;
				achMinute[0] = psChamps[usIndReq].acField[2];
				achMinute[1] = psChamps[usIndReq].acField[3];
				achMinute[2] = 0;

				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PB_MARDI_FIN_H (heure)
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_MARDI_FIN_H,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achHeure);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PB_MARDI_FIN_M (mois)
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_MARDI_FIN_M,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achMinute);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PB, Unable to decode MARDI_FIN ");
		}

		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est le MERCREDI debut
			// on extrait lE JOUR et le MOIS du champs
			// securite
			if(strlen(psChamps[usIndReq].acField) == 4)
			{
				achHeure[0] = psChamps[usIndReq].acField[0];
				achHeure[1] = psChamps[usIndReq].acField[1];
				achHeure[2] = 0;
				achMinute[0] = psChamps[usIndReq].acField[2];
				achMinute[1] = psChamps[usIndReq].acField[3];
				achMinute[2] = 0;

				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PB_MERCREDI_DEB_H (heure)
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_MERCREDI_DEB_H,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achHeure);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PB_MERCREDI_DEB_M (mois)
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_MERCREDI_DEB_M,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achMinute);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PB, Unable to decode MERCREDI_DEB ");
		}

		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est le MERCREDI fin
			// on extrait lE JOUR et le MOIS du champs
			// securite
			if(strlen(psChamps[usIndReq].acField) == 4)
			{
				achHeure[0] = psChamps[usIndReq].acField[0];
				achHeure[1] = psChamps[usIndReq].acField[1];
				achHeure[2] = 0;
				achMinute[0] = psChamps[usIndReq].acField[2];
				achMinute[1] = psChamps[usIndReq].acField[3];
				achMinute[2] = 0;

				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PB_MERCREDI_FIN_H (heure)
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_MERCREDI_FIN_H,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achHeure);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PB_MERCREDI_FIN_M (mois)
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_MERCREDI_FIN_M,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achMinute);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PB, Unable to decode MERCREDI_FIN ");
		}

		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est le JEUDI debut
			// on extrait lE JOUR et le MOIS du champs
			// securite
			if(strlen(psChamps[usIndReq].acField) == 4)
			{
				achHeure[0] = psChamps[usIndReq].acField[0];
				achHeure[1] = psChamps[usIndReq].acField[1];
				achHeure[2] = 0;
				achMinute[0] = psChamps[usIndReq].acField[2];
				achMinute[1] = psChamps[usIndReq].acField[3];
				achMinute[2] = 0;

				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PB_JEUDI_DEB_H (heure)
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_JEUDI_DEB_H,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achHeure);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PB_JEUDI_DEB_M (mois)
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_JEUDI_DEB_M,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achMinute);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PB, Unable to decode JEUDI_DEB ");
		}

		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est le JEUDI fin
			// on extrait lE JOUR et le MOIS du champs
			// securite
			if(strlen(psChamps[usIndReq].acField) == 4)
			{
				achHeure[0] = psChamps[usIndReq].acField[0];
				achHeure[1] = psChamps[usIndReq].acField[1];
				achHeure[2] = 0;
				achMinute[0] = psChamps[usIndReq].acField[2];
				achMinute[1] = psChamps[usIndReq].acField[3];
				achMinute[2] = 0;

				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PB_JEUDI_FIN_H (heure)
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_JEUDI_FIN_H,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achHeure);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PB_JEUDI_FIN_M (mois)
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_JEUDI_FIN_M,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achMinute);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PB, Unable to decode JEUDI_FIN ");
		}

		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est le VENDREDI debut
			// on extrait lE JOUR et le MOIS du champs
			// securite
			if(strlen(psChamps[usIndReq].acField) == 4)
			{
				achHeure[0] = psChamps[usIndReq].acField[0];
				achHeure[1] = psChamps[usIndReq].acField[1];
				achHeure[2] = 0;
				achMinute[0] = psChamps[usIndReq].acField[2];
				achMinute[1] = psChamps[usIndReq].acField[3];
				achMinute[2] = 0;

				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PB_VENDREDI_DEB_H (heure)
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_VENDREDI_DEB_H,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achHeure);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PB_VENDREDI_DEB_M (mois)
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_VENDREDI_DEB_M,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achMinute);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PB, Unable to decode VENDREDI_DEB ");
		}

		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est le VENDREDI fin
			// on extrait lE JOUR et le MOIS du champs
			// securite
			if(strlen(psChamps[usIndReq].acField) == 4)
			{
				achHeure[0] = psChamps[usIndReq].acField[0];
				achHeure[1] = psChamps[usIndReq].acField[1];
				achHeure[2] = 0;
				achMinute[0] = psChamps[usIndReq].acField[2];
				achMinute[1] = psChamps[usIndReq].acField[3];
				achMinute[2] = 0;

				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PB_VENDREDI_FIN_H (heure)
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_VENDREDI_FIN_H,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achHeure);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PB_VENDREDI_FIN_M (mois)
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_VENDREDI_FIN_M,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achMinute);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PB, Unable to decode VENDREDI_FIN ");
		}

		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est le SAMEDI debut
			// on extrait lE JOUR et le MOIS du champs
			// securite
			if(strlen(psChamps[usIndReq].acField) == 4)
			{
				achHeure[0] = psChamps[usIndReq].acField[0];
				achHeure[1] = psChamps[usIndReq].acField[1];
				achHeure[2] = 0;
				achMinute[0] = psChamps[usIndReq].acField[2];
				achMinute[1] = psChamps[usIndReq].acField[3];
				achMinute[2] = 0;

				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PB_SAMEDI_DEB_H (heure)
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_SAMEDI_DEB_H,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achHeure);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PB_SAMEDI_DEB_M (mois)
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_SAMEDI_DEB_M,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achMinute);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PB, Unable to decode SAMEDI_DEB ");
		}

		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est le SAMEDI fin
			// on extrait lE JOUR et le MOIS du champs
			// securite
			if(strlen(psChamps[usIndReq].acField) == 4)
			{
				achHeure[0] = psChamps[usIndReq].acField[0];
				achHeure[1] = psChamps[usIndReq].acField[1];
				achHeure[2] = 0;
				achMinute[0] = psChamps[usIndReq].acField[2];
				achMinute[1] = psChamps[usIndReq].acField[3];
				achMinute[2] = 0;

				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PB_SAMEDI_FIN_H (heure)
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_SAMEDI_FIN_H,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achHeure);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PB_SAMEDI_FIN_M (mois)
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_SAMEDI_FIN_M,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achMinute);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PB, Unable to decode SAMEDI_FIN ");
		}

		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est le DIMANCHE debut
			// on extrait lE JOUR et le MOIS du champs
			// securite
			if(strlen(psChamps[usIndReq].acField) == 4)
			{
				achHeure[0] = psChamps[usIndReq].acField[0];
				achHeure[1] = psChamps[usIndReq].acField[1];
				achHeure[2] = 0;
				achMinute[0] = psChamps[usIndReq].acField[2];
				achMinute[1] = psChamps[usIndReq].acField[3];
				achMinute[2] = 0;

				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PB_DIMANCHE_DEB_H (heure)
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_DIMANCHE_DEB_H,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achHeure);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PB_DIMANCHE_DEB_M (mois)
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_DIMANCHE_DEB_M,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achMinute);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PB, Unable to decode DIMANCHE_DEB ");
		}

		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est le DIMANCHE fin
			// on extrait lE JOUR et le MOIS du champs
			// securite
			if(strlen(psChamps[usIndReq].acField) == 4)
			{
				achHeure[0] = psChamps[usIndReq].acField[0];
				achHeure[1] = psChamps[usIndReq].acField[1];
				achHeure[2] = 0;
				achMinute[0] = psChamps[usIndReq].acField[2];
				achMinute[1] = psChamps[usIndReq].acField[3];
				achMinute[2] = 0;

				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PB_DIMANCHE_FIN_H (heure)
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_DIMANCHE_FIN_H,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achHeure);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PB_DIMANCHE_FIN_M (mois)
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_DIMANCHE_FIN_M,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achMinute);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PB, Unable to decode DIMANCHE_FIN ");
		}

		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est le EXCEPTION1 debut
			// on extrait lE JOUR et le MOIS du champs
			// securite
			if(strlen(psChamps[usIndReq].acField) == 4)
			{
				achHeure[0] = psChamps[usIndReq].acField[0];
				achHeure[1] = psChamps[usIndReq].acField[1];
				achHeure[2] = 0;
				achMinute[0] = psChamps[usIndReq].acField[2];
				achMinute[1] = psChamps[usIndReq].acField[3];
				achMinute[2] = 0;

				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PB_EXCEPTION1_DEB_H (heure)
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_EXCEPTION1_DEB_H,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achHeure);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PB_EXCEPTION1_DEB_M (mois)
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_EXCEPTION1_DEB_M,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achMinute);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PB, Unable to decode EXCEPTION1_DEB ");
		}

		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est le EXCEPTION1 Fin
			// on extrait lE JOUR et le MOIS du champs
			// securite
			if(strlen(psChamps[usIndReq].acField) == 4)
			{
				achHeure[0] = psChamps[usIndReq].acField[0];
				achHeure[1] = psChamps[usIndReq].acField[1];
				achHeure[2] = 0;
				achMinute[0] = psChamps[usIndReq].acField[2];
				achMinute[1] = psChamps[usIndReq].acField[3];
				achMinute[2] = 0;

				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PB_EXCEPTION1_FIN_H (heure)
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_EXCEPTION1_FIN_H,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achHeure);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PB_EXCEPTION1_FIN_M (mois)
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_EXCEPTION1_FIN_M,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achMinute);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PB, Unable to decode EXCEPTION1_FIN ");
		}

		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est le EXCEPTION2 debut
			// on extrait lE JOUR et le MOIS du champs
			// securite
			if(strlen(psChamps[usIndReq].acField) == 4)
			{
				achHeure[0] = psChamps[usIndReq].acField[0];
				achHeure[1] = psChamps[usIndReq].acField[1];
				achHeure[2] = 0;
				achMinute[0] = psChamps[usIndReq].acField[2];
				achMinute[1] = psChamps[usIndReq].acField[3];
				achMinute[2] = 0;

				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PB_EXCEPTION2_DEB_H (heure)
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_EXCEPTION2_DEB_H,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achHeure);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PB_EXCEPTION2_DEB_M (mois)
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_EXCEPTION2_DEB_M,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achMinute);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PB, Unable to decode EXCEPTION2_DEB ");
		}

		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est le EXCEPTION2 fin
			// on extrait lE JOUR et le MOIS du champs
			// securite
			if(strlen(psChamps[usIndReq].acField) == 4)
			{
				achHeure[0] = psChamps[usIndReq].acField[0];
				achHeure[1] = psChamps[usIndReq].acField[1];
				achHeure[2] = 0;
				achMinute[0] = psChamps[usIndReq].acField[2];
				achMinute[1] = psChamps[usIndReq].acField[3];
				achMinute[2] = 0;

				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PB_EXCEPTION2_FIN_H (heure)
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_EXCEPTION2_FIN_H,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achHeure);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PB_EXCEPTION2_FIN_M (mois)
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PB_EXCEPTION2_FIN_M,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achMinute);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PB, Unable to decode EXCEPTION2_FIN ");
		}

	}
	else
	{
		// trame non attendu
		usErreur = DEVIO_FRAMING_ERROR;
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request PB= expected");
	}


return(usErreur);

}
//----------------------------------------------------------------------------
//    FONCTION :
//       WITDecodePDURPE()
//
//    DESCRIPTION :
//		traite la reponse PE
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		USHORT : StatusDevio
//
//----------------------------------------------------------------------------
USHORT WITDecodePDURPE (PDEVIO_SRV_READWRITE psSrvReadWrite,
						 PWIT_FIELD_RECEIVE psChamps,
						 USHORT usNbChamps)
{


USHORT usErreur = DEVIO_OK;
USHORT	usInd;	
USHORT usIndReq = 0;  
CHAR	achHeure[3];
CHAR	achMinute[3];

	// REPONSE : // PE=|SEPARATOR|N° de la liste d'exception du planning horaire|
	//				|SEPARATOR|Date de début d'exception 1 (jjmm)
	//				|SEPARATOR|Nbre de jours de l'exception (1 à 127)
	//				|SEPARATOR|Date de début d'exception 2 (jjmm)
	//				|SEPARATOR|Nbre de jours de l'exception (1 à 127)
	//					...
	//				|SEPARATOR|Date de début d'exception 20 (jjmm)
	//				|SEPARATOR|Nbre de jours de l'exception (1 à 127)

	// Ajout CF 05/08/07 pour sécurité
	// on teste le premier champs
	if((psChamps[usIndReq].acField[0] == 'P') || (psChamps[usIndReq].acField[0] == 'p'))
	{
		// on continue
		usIndReq = 1; // on ignore le premier champs

		// securite
		if(usIndReq < usNbChamps)
		{
			// il faut rechercher dans les donnees du bloc, la donnee ayant 
			// pour adresse PE_NUM
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_NUM,&usInd))
			{
				psSrvReadWrite->sObject[usInd].sValue.us = atoi(psChamps[usIndReq].acField);
				psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PE, Unable to decode PE_NUM ");
		}

		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est la date 1
			// on extrait lE JOUR et le MOIS du champs
			// securite
			if(strlen(psChamps[usIndReq].acField) == 4)
			{
				achHeure[0] = psChamps[usIndReq].acField[0];
				achHeure[1] = psChamps[usIndReq].acField[1];
				achHeure[2] = 0;
				achMinute[0] = psChamps[usIndReq].acField[2];
				achMinute[1] = psChamps[usIndReq].acField[3];
				achMinute[2] = 0;

				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PE_DATE1_J
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE1_J,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achHeure);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PE_DATE1_M 
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE1_M,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achMinute);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PE, Unable to decode DATE1 ");
		}
		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// il faut rechercher dans les donnees du bloc, la donnee ayant 
			// pour adresse PE_JOUR1
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_JOUR1,&usInd))
			{
				psSrvReadWrite->sObject[usInd].sValue.us = atoi(psChamps[usIndReq].acField);
				psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PE, Unable to decode JOUR1 ");
		}

		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est la date 2
			// on extrait lE JOUR et le MOIS du champs
			// securite
			if(strlen(psChamps[usIndReq].acField) == 4)
			{
				achHeure[0] = psChamps[usIndReq].acField[0];
				achHeure[1] = psChamps[usIndReq].acField[1];
				achHeure[2] = 0;
				achMinute[0] = psChamps[usIndReq].acField[2];
				achMinute[1] = psChamps[usIndReq].acField[3];
				achMinute[2] = 0;

				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PE_DATE2_J
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE2_J,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achHeure);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PE_DATE2_M (mois)
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE2_M,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achMinute);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PE, Unable to decode DATE2 ");
		}
		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// il faut rechercher dans les donnees du bloc, la donnee ayant 
			// pour adresse PE_JOUR2
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_JOUR2,&usInd))
			{
				psSrvReadWrite->sObject[usInd].sValue.us = atoi(psChamps[usIndReq].acField);
				psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PE, Unable to decode JOUR2 ");
		}

			// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est la date 3
			// on extrait lE JOUR et le MOIS du champs
			// securite
			if(strlen(psChamps[usIndReq].acField) == 4)
			{
				achHeure[0] = psChamps[usIndReq].acField[0];
				achHeure[1] = psChamps[usIndReq].acField[1];
				achHeure[2] = 0;
				achMinute[0] = psChamps[usIndReq].acField[2];
				achMinute[1] = psChamps[usIndReq].acField[3];
				achMinute[2] = 0;

				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PE_DATE3_J
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE3_J,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achHeure);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PE_DATE3_M (mois)
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE3_M,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achMinute);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PE, Unable to decode DATE3 ");
		}
		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// il faut rechercher dans les donnees du bloc, la donnee ayant 
			// pour adresse PE_JOUR3
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_JOUR3,&usInd))
			{
				psSrvReadWrite->sObject[usInd].sValue.us = atoi(psChamps[usIndReq].acField);
				psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PE, Unable to decode JOUR3 ");
		}

		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est la date 4
			// on extrait lE JOUR et le MOIS du champs
			// securite
			if(strlen(psChamps[usIndReq].acField) == 4)
			{
				achHeure[0] = psChamps[usIndReq].acField[0];
				achHeure[1] = psChamps[usIndReq].acField[1];
				achHeure[2] = 0;
				achMinute[0] = psChamps[usIndReq].acField[2];
				achMinute[1] = psChamps[usIndReq].acField[3];
				achMinute[2] = 0;

				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PE_DATE4_J
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE4_J,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achHeure);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PE_DATE4_M (mois)
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE4_M,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achMinute);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PE, Unable to decode DATE4 ");
		}
		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// il faut rechercher dans les donnees du bloc, la donnee ayant 
			// pour adresse PE_JOUR4
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_JOUR4,&usInd))
			{
				psSrvReadWrite->sObject[usInd].sValue.us = atoi(psChamps[usIndReq].acField);
				psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PE, Unable to decode JOUR4 ");
		}

		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est la date 5
			// on extrait lE JOUR et le MOIS du champs
			// securite
			if(strlen(psChamps[usIndReq].acField) == 4)
			{
				achHeure[0] = psChamps[usIndReq].acField[0];
				achHeure[1] = psChamps[usIndReq].acField[1];
				achHeure[2] = 0;
				achMinute[0] = psChamps[usIndReq].acField[2];
				achMinute[1] = psChamps[usIndReq].acField[3];
				achMinute[2] = 0;

				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PE_DATE5_J
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE5_J,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achHeure);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PE_DATE5_M (mois)
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE5_M,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achMinute);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PE, Unable to decode DATE5 ");
		}
		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// il faut rechercher dans les donnees du bloc, la donnee ayant 
			// pour adresse PE_JOUR5
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_JOUR5,&usInd))
			{
				psSrvReadWrite->sObject[usInd].sValue.us = atoi(psChamps[usIndReq].acField);
				psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PE, Unable to decode JOUR5 ");
		}

		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est la date 6
			// on extrait lE JOUR et le MOIS du champs
			// securite
			if(strlen(psChamps[usIndReq].acField) == 4)
			{
				achHeure[0] = psChamps[usIndReq].acField[0];
				achHeure[1] = psChamps[usIndReq].acField[1];
				achHeure[2] = 0;
				achMinute[0] = psChamps[usIndReq].acField[2];
				achMinute[1] = psChamps[usIndReq].acField[3];
				achMinute[2] = 0;

				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PE_DATE6_J
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE6_J,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achHeure);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PE_DATE6_M (mois)
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE6_M,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achMinute);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PE, Unable to decode DATE6 ");
		}
		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// il faut rechercher dans les donnees du bloc, la donnee ayant 
			// pour adresse PE_JOUR6
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_JOUR6,&usInd))
			{
				psSrvReadWrite->sObject[usInd].sValue.us = atoi(psChamps[usIndReq].acField);
				psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PE, Unable to decode JOUR6 ");
		}

		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est la date 7
			// on extrait lE JOUR et le MOIS du champs
			// securite
			if(strlen(psChamps[usIndReq].acField) == 4)
			{
				achHeure[0] = psChamps[usIndReq].acField[0];
				achHeure[1] = psChamps[usIndReq].acField[1];
				achHeure[2] = 0;
				achMinute[0] = psChamps[usIndReq].acField[2];
				achMinute[1] = psChamps[usIndReq].acField[3];
				achMinute[2] = 0;

				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PE_DATE7_J
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE7_J,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achHeure);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PE_DATE7_M (mois)
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE7_M,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achMinute);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PE, Unable to decode DATE7 ");
		}
		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// il faut rechercher dans les donnees du bloc, la donnee ayant 
			// pour adresse PE_JOUR7
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_JOUR7,&usInd))
			{
				psSrvReadWrite->sObject[usInd].sValue.us = atoi(psChamps[usIndReq].acField);
				psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PE, Unable to decode JOUR7 ");
		}

		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est la date 8
			// on extrait lE JOUR et le MOIS du champs
			// securite
			if(strlen(psChamps[usIndReq].acField) == 4)
			{
				achHeure[0] = psChamps[usIndReq].acField[0];
				achHeure[1] = psChamps[usIndReq].acField[1];
				achHeure[2] = 0;
				achMinute[0] = psChamps[usIndReq].acField[2];
				achMinute[1] = psChamps[usIndReq].acField[3];
				achMinute[2] = 0;

				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PE_DATE8_J
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE8_J,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achHeure);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PE_DATE8_M (mois)
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE8_M,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achMinute);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PE, Unable to decode DATE8 ");
		}
		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// il faut rechercher dans les donnees du bloc, la donnee ayant 
			// pour adresse PE_JOUR8
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_JOUR8,&usInd))
			{
				psSrvReadWrite->sObject[usInd].sValue.us = atoi(psChamps[usIndReq].acField);
				psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PE, Unable to decode JOUR8 ");
		}

		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est la date 9
			// on extrait lE JOUR et le MOIS du champs
			// securite
			if(strlen(psChamps[usIndReq].acField) == 4)
			{
				achHeure[0] = psChamps[usIndReq].acField[0];
				achHeure[1] = psChamps[usIndReq].acField[1];
				achHeure[2] = 0;
				achMinute[0] = psChamps[usIndReq].acField[2];
				achMinute[1] = psChamps[usIndReq].acField[3];
				achMinute[2] = 0;

				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PE_DATE9_J
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE9_J,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achHeure);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PE_DATE9_M (mois)
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE9_M,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achMinute);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PE, Unable to decode DATE9 ");
		}
		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// il faut rechercher dans les donnees du bloc, la donnee ayant 
			// pour adresse PE_JOUR9
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_JOUR9,&usInd))
			{
				psSrvReadWrite->sObject[usInd].sValue.us = atoi(psChamps[usIndReq].acField);
				psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PE, Unable to decode JOUR9 ");
		}

		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est la date 10
			// on extrait lE JOUR et le MOIS du champs
			// securite
			if(strlen(psChamps[usIndReq].acField) == 4)
			{
				achHeure[0] = psChamps[usIndReq].acField[0];
				achHeure[1] = psChamps[usIndReq].acField[1];
				achHeure[2] = 0;
				achMinute[0] = psChamps[usIndReq].acField[2];
				achMinute[1] = psChamps[usIndReq].acField[3];
				achMinute[2] = 0;

				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PE_DATE10_J
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE10_J,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achHeure);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PE_DATE10_M (mois)
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE10_M,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achMinute);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PE, Unable to decode DATE10 ");
		}
		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// il faut rechercher dans les donnees du bloc, la donnee ayant 
			// pour adresse PE_JOUR10
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_JOUR10,&usInd))
			{
				psSrvReadWrite->sObject[usInd].sValue.us = atoi(psChamps[usIndReq].acField);
				psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PE, Unable to decode JOUR10 ");
		}

		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est la date 11
			// on extrait lE JOUR et le MOIS du champs
			// securite
			if(strlen(psChamps[usIndReq].acField) == 4)
			{
				achHeure[0] = psChamps[usIndReq].acField[0];
				achHeure[1] = psChamps[usIndReq].acField[1];
				achHeure[2] = 0;
				achMinute[0] = psChamps[usIndReq].acField[2];
				achMinute[1] = psChamps[usIndReq].acField[3];
				achMinute[2] = 0;

				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PE_DATE11_J
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE11_J,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achHeure);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PE_DATE11_M (mois)
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE11_M,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achMinute);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PE, Unable to decode DATE11 ");
		}
		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// il faut rechercher dans les donnees du bloc, la donnee ayant 
			// pour adresse PE_JOUR11
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_JOUR11,&usInd))
			{
				psSrvReadWrite->sObject[usInd].sValue.us = atoi(psChamps[usIndReq].acField);
				psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PE, Unable to decode JOUR11 ");
		}

		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est la date 12
			// on extrait lE JOUR et le MOIS du champs
			// securite
			if(strlen(psChamps[usIndReq].acField) == 4)
			{
				achHeure[0] = psChamps[usIndReq].acField[0];
				achHeure[1] = psChamps[usIndReq].acField[1];
				achHeure[2] = 0;
				achMinute[0] = psChamps[usIndReq].acField[2];
				achMinute[1] = psChamps[usIndReq].acField[3];
				achMinute[2] = 0;

				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PE_DATE12_J
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE12_J,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achHeure);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PE_DATE12_M (mois)
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE12_M,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achMinute);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PE, Unable to decode DATE12 ");
		}
		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// il faut rechercher dans les donnees du bloc, la donnee ayant 
			// pour adresse PE_JOUR12
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_JOUR12,&usInd))
			{
				psSrvReadWrite->sObject[usInd].sValue.us = atoi(psChamps[usIndReq].acField);
				psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PE, Unable to decode JOUR12 ");
		}

		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est la date 13
			// on extrait lE JOUR et le MOIS du champs
			// securite
			if(strlen(psChamps[usIndReq].acField) == 4)
			{
				achHeure[0] = psChamps[usIndReq].acField[0];
				achHeure[1] = psChamps[usIndReq].acField[1];
				achHeure[2] = 0;
				achMinute[0] = psChamps[usIndReq].acField[2];
				achMinute[1] = psChamps[usIndReq].acField[3];
				achMinute[2] = 0;

				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PE_DATE13_J
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE13_J,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achHeure);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PE_DATE13_M (mois)
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE13_M,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achMinute);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PE, Unable to decode DATE13 ");
		}
		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// il faut rechercher dans les donnees du bloc, la donnee ayant 
			// pour adresse PE_JOUR13
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_JOUR13,&usInd))
			{
				psSrvReadWrite->sObject[usInd].sValue.us = atoi(psChamps[usIndReq].acField);
				psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PE, Unable to decode JOUR13 ");
		}

		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est la date 14
			// on extrait lE JOUR et le MOIS du champs
			// securite
			if(strlen(psChamps[usIndReq].acField) == 4)
			{
				achHeure[0] = psChamps[usIndReq].acField[0];
				achHeure[1] = psChamps[usIndReq].acField[1];
				achHeure[2] = 0;
				achMinute[0] = psChamps[usIndReq].acField[2];
				achMinute[1] = psChamps[usIndReq].acField[3];
				achMinute[2] = 0;

				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PE_DATE14_J
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE14_J,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achHeure);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PE_DATE14_M (mois)
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE14_M,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achMinute);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PE, Unable to decode DATE14 ");
		}
		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// il faut rechercher dans les donnees du bloc, la donnee ayant 
			// pour adresse PE_JOUR14
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_JOUR14,&usInd))
			{
				psSrvReadWrite->sObject[usInd].sValue.us = atoi(psChamps[usIndReq].acField);
				psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PE, Unable to decode JOUR14 ");
		}

		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est la date 15
			// on extrait lE JOUR et le MOIS du champs
			// securite
			if(strlen(psChamps[usIndReq].acField) == 4)
			{
				achHeure[0] = psChamps[usIndReq].acField[0];
				achHeure[1] = psChamps[usIndReq].acField[1];
				achHeure[2] = 0;
				achMinute[0] = psChamps[usIndReq].acField[2];
				achMinute[1] = psChamps[usIndReq].acField[3];
				achMinute[2] = 0;

				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PE_DATE15_J
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE15_J,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achHeure);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PE_DATE15_M (mois)
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE15_M,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achMinute);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PE, Unable to decode DATE15 ");
		}
		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// il faut rechercher dans les donnees du bloc, la donnee ayant 
			// pour adresse PE_JOUR15
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_JOUR15,&usInd))
			{
				psSrvReadWrite->sObject[usInd].sValue.us = atoi(psChamps[usIndReq].acField);
				psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PE, Unable to decode JOUR15 ");
		}

		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est la date 16
			// on extrait lE JOUR et le MOIS du champs
			// securite
			if(strlen(psChamps[usIndReq].acField) == 4)
			{
				achHeure[0] = psChamps[usIndReq].acField[0];
				achHeure[1] = psChamps[usIndReq].acField[1];
				achHeure[2] = 0;
				achMinute[0] = psChamps[usIndReq].acField[2];
				achMinute[1] = psChamps[usIndReq].acField[3];
				achMinute[2] = 0;

				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PE_DATE16_J
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE16_J,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achHeure);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PE_DATE16_M (mois)
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE16_M,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achMinute);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PE, Unable to decode DATE16 ");
		}
		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// il faut rechercher dans les donnees du bloc, la donnee ayant 
			// pour adresse PE_JOUR16
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_JOUR16,&usInd))
			{
				psSrvReadWrite->sObject[usInd].sValue.us = atoi(psChamps[usIndReq].acField);
				psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PE, Unable to decode JOUR16 ");
		}

		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est la date 17
			// on extrait lE JOUR et le MOIS du champs
			// securite
			if(strlen(psChamps[usIndReq].acField) == 4)
			{
				achHeure[0] = psChamps[usIndReq].acField[0];
				achHeure[1] = psChamps[usIndReq].acField[1];
				achHeure[2] = 0;
				achMinute[0] = psChamps[usIndReq].acField[2];
				achMinute[1] = psChamps[usIndReq].acField[3];
				achMinute[2] = 0;

				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PE_DATE17_J
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE17_J,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achHeure);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PE_DATE17_M (mois)
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE17_M,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achMinute);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PE, Unable to decode DATE17 ");
		}
		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// il faut rechercher dans les donnees du bloc, la donnee ayant 
			// pour adresse PE_JOUR17
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_JOUR17,&usInd))
			{
				psSrvReadWrite->sObject[usInd].sValue.us = atoi(psChamps[usIndReq].acField);
				psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PE, Unable to decode JOUR17 ");
		}

		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est la date 18
			// on extrait lE JOUR et le MOIS du champs
			// securite
			if(strlen(psChamps[usIndReq].acField) == 4)
			{
				achHeure[0] = psChamps[usIndReq].acField[0];
				achHeure[1] = psChamps[usIndReq].acField[1];
				achHeure[2] = 0;
				achMinute[0] = psChamps[usIndReq].acField[2];
				achMinute[1] = psChamps[usIndReq].acField[3];
				achMinute[2] = 0;

				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PE_DATE18_J
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE18_J,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achHeure);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PE_DATE18_M (mois)
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE18_M,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achMinute);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PE, Unable to decode DATE18 ");
		}
		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// il faut rechercher dans les donnees du bloc, la donnee ayant 
			// pour adresse PE_JOUR18
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_JOUR18,&usInd))
			{
				psSrvReadWrite->sObject[usInd].sValue.us = atoi(psChamps[usIndReq].acField);
				psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PE, Unable to decode JOUR18 ");
		}

		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est la date 19
			// on extrait lE JOUR et le MOIS du champs
			// securite
			if(strlen(psChamps[usIndReq].acField) == 4)
			{
				achHeure[0] = psChamps[usIndReq].acField[0];
				achHeure[1] = psChamps[usIndReq].acField[1];
				achHeure[2] = 0;
				achMinute[0] = psChamps[usIndReq].acField[2];
				achMinute[1] = psChamps[usIndReq].acField[3];
				achMinute[2] = 0;

				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PE_DATE19_J
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE19_J,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achHeure);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PE_DATE19_M (mois)
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE19_M,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achMinute);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PE, Unable to decode DATE19 ");
		}
		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// il faut rechercher dans les donnees du bloc, la donnee ayant 
			// pour adresse PE_JOUR19
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_JOUR19,&usInd))
			{
				psSrvReadWrite->sObject[usInd].sValue.us = atoi(psChamps[usIndReq].acField);
				psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PE, Unable to decode JOUR19 ");
		}

		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est la date 20
			// on extrait lE JOUR et le MOIS du champs
			// securite
			if(strlen(psChamps[usIndReq].acField) == 4)
			{
				achHeure[0] = psChamps[usIndReq].acField[0];
				achHeure[1] = psChamps[usIndReq].acField[1];
				achHeure[2] = 0;
				achMinute[0] = psChamps[usIndReq].acField[2];
				achMinute[1] = psChamps[usIndReq].acField[3];
				achMinute[2] = 0;

				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PE_DATE20J
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE20_J,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achHeure);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse PE_DATE20_M (mois)
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_DATE20_M,&usInd))
				{
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(achMinute);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PE, Unable to decode DATE20 ");
		}
		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// il faut rechercher dans les donnees du bloc, la donnee ayant 
			// pour adresse PE_JOUR20
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PE_JOUR20,&usInd))
			{
				psSrvReadWrite->sObject[usInd].sValue.us = atoi(psChamps[usIndReq].acField);
				psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request PE, Unable to decode JOUR20 ");
		}

	}
	else
	{
		// trame non attendu
		usErreur = DEVIO_FRAMING_ERROR;
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request PE= expected");
	}

return(usErreur);

}
//----------------------------------------------------------------------------
//    FONCTION :
//       WITDecodePDURREF()
//
//    DESCRIPTION :
//		traite la reponse REF
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		USHORT : StatusDevio
//
//----------------------------------------------------------------------------
USHORT WITDecodePDURREF (PDEVIO_SRV_READWRITE psSrvReadWrite,
						 PWIT_FIELD_RECEIVE psChamps,
						 USHORT usNbChamps)
{
	
	USHORT usErreur = DEVIO_OK;
	USHORT usInd, usLng;
	USHORT usIndReq = 0;

	// REPONSE : // REF=|SEPARATOR|Identité du logiciel|
	//				
	//	Exemple : Identité du logiciel = Cc_00011.30a
	//	Identité du logiciel peut se décomposer en 
	//							type d'appareil
	//							type de logiciel
	//							langue
	//							agréement
	//							version logicielle
	// pour sécurité
	// on teste le premier champs
	if(strcmp(psChamps[usIndReq].acField,WIT_ADR_REF_REPONSE) == 0)
//	if((psChamps[usIndReq].acField[0] == 'R') || (psChamps[usIndReq].acField[0] == 'r'))
	{
		// on continue
		usIndReq = 1; // on ignore le premier champs

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est l'identite du logiciel
			// il faut rechercher dans les donnees du bloc, la donnee ayant 
			// pour adresse VERSION_REF
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_REF_VERSION,&usInd))
			{
				usLng = (USHORT)(strlen(psChamps[usIndReq].acField )+1);
				// securite
				if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
					(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
				{
					// sauvegarder la valeur de l'identite du logiciel
					strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData,psChamps[usIndReq].acField );
					psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(psChamps[usIndReq].acField )+1);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
				else
				{
					psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL;
				}
			}

		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request REF, Unable to find Identity ");
		}


	}
	else
	{
		// trame non attendu
		usErreur = DEVIO_FRAMING_ERROR;
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request REF= expected");
	}


return(usErreur);

}


//----------------------------------------------------------------------------
//    FONCTION :
//       WITDecodePDURRESSN()
//
//    DESCRIPTION :
//		traite la reponse RESS pour n ressources
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		USHORT : StatusDevio
//
//----------------------------------------------------------------------------
USHORT WITDecodePDURRESSN (PDEVIO_SRV_READWRITE psSrvReadWrite,
						 PWIT_FIELD_RECEIVE psChamps,
						 USHORT usNbChamps)
{

USHORT usErreur = DEVIO_OK;
USHORT	usInd, usLng;	
USHORT usIndReq = 0;   
CHAR	achNumRessource[MAX_PATH];
CHAR	achAdresse[MAX_PATH];
BOOL	bFin;
USHORT usIndRessource = 0;
BOOL	bIncrementeInd;
INT		iNumRessource;
	

	// REPONSE : // RESS=|SEPARATOR|N° de ressource|
	//				|SEPARATOR|Fonction logicielle de la ressource
	//				|SEPARATOR|Zone
	//				|SEPARATOR|Classe
	//				|SEPARATOR|Libellé
	//				idem pour les autres ressources					
	// pour sécurité
	// on teste le premier champs
	if(strcmp(psChamps[usIndReq].acField,WIT_ADR_RESS_REPONSE) == 0)
//	if((psChamps[usIndReq].acField[0] == 'R') || (psChamps[usIndReq].acField[0] == 'r'))
	{
		// on continue

		// securite
		if(usIndReq < usNbChamps)
		{
			bFin = FALSE;
			bIncrementeInd = FALSE;

			// passer au champs suivant
			usIndReq++;

			// si pas la fin de la requete
			if(usIndReq < usNbChamps)
			{
				// on recupere le numero de ressource 
				strcpy(achNumRessource, psChamps[usIndReq].acField);
				iNumRessource = atoi(achNumRessource);
			}
			else
			{
				// fin de traitement
				bFin = TRUE;
				usErreur = DEVIO_BAD_CONFIG;
				DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request RESS for n ressources, Unable to Decode Num Ressource ");
			}

			// DEBUT pour le max de ressource demandee Boucle A
			while((usIndRessource < psSrvReadWrite->usNumberOfData) && (bFin == FALSE))
			{
				
				// pour les 4 donnees de la ressource

				////////
				// Fonction logicielle
				////////
				sprintf(achAdresse,"%s%c%d", WIT_ADR_FCT_RESS, CAR_SLASH, iNumRessource);
				// passer au champs suivant
				usIndReq++;

				// securite
				if(usIndReq < usNbChamps)
				{
					// le champ suivant est la Fonction logicielle
					// il faut rechercher dans les donnees du bloc, la donnee ayant 
					// pour adresse FONCTION_LOGICIELLE/xxx
					if(WITRechercheAdrDonnees(psSrvReadWrite,achAdresse,&usInd))
					{
						// sauvegarder la Fonction logicielle
						usLng = (USHORT)(strlen(psChamps[usIndReq].acField)+1);
						// securite
						if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData)  &&
							(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
						{
							// sauvegarder la valeur de la fonction
							strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData,psChamps[usIndReq].acField );
							psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(psChamps[usIndReq].acField )+1);
							psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
						}
						else
						{
							psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL;
						}
						// si pas deja incremente pour la ressource en cours
						if(bIncrementeInd == FALSE)
						{
							usIndRessource++;
							bIncrementeInd = TRUE ;
						}

					}
				}
				else
				{
					usErreur = DEVIO_BAD_CONFIG;
					bFin = TRUE;
					DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request RESS for n ressources, Unable to Decode FONCTION for %d",iNumRessource);
				}

				////////
				// Zone de la ressource
				////////
				sprintf(achAdresse,"%s%c%d", WIT_ADR_ZONE_RESS, CAR_SLASH, iNumRessource);
				// passer au champs suivant
				usIndReq++;

				// securite
				if(usIndReq < usNbChamps)
				{
					// le champ suivant est la zone ressource
					// il faut rechercher dans les donnees du bloc, la donnee ayant 
					// pour adresse ZONE_RESS/xxx
					if(WITRechercheAdrDonnees(psSrvReadWrite,achAdresse,&usInd))
					{
						psSrvReadWrite->sObject[usInd].sValue.c = psChamps[usIndReq].acField[0];
						psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
						
						// si pas deja incremente pour la ressource en cours
						if(bIncrementeInd == FALSE)
						{
							usIndRessource++;
							bIncrementeInd = TRUE ;
						}
					}
				}
				else
				{
					usErreur = DEVIO_BAD_CONFIG;
					bFin = TRUE;
					DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request RESS for n ressources, Unable to Decode ZONE for %d",iNumRessource);
				}
				
			
				////////
				// Classe de la ressource
				////////
				sprintf(achAdresse,"%s%c%d", WIT_ADR_CLASSE_RESS, CAR_SLASH, iNumRessource);
				// passer au champs suivant
				usIndReq++;

				// securite
				if(usIndReq < usNbChamps)
				{
					// le champ suivant est la zone ressource
					// il faut rechercher dans les donnees du bloc, la donnee ayant 
					// pour adresse CLASSE_RESS/xxx
					if(WITRechercheAdrDonnees(psSrvReadWrite,achAdresse,&usInd))
					{
						psSrvReadWrite->sObject[usInd].sValue.c = psChamps[usIndReq].acField[0];
						psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
						
						// si pas deja incremente pour la ressource en cours
						if(bIncrementeInd == FALSE)
						{
							usIndRessource++;
							bIncrementeInd = TRUE ;
						}
					}
				}
				else
				{
					usErreur = DEVIO_BAD_CONFIG;
					bFin = TRUE;
					DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request RESS for n ressources, Unable to Decode CLASSE for %d",iNumRessource);
				}
				

				////////
				// Libellé de la ressource
				////////
				sprintf(achAdresse,"%s%c%d", WIT_ADR_LIB_RESS, CAR_SLASH, iNumRessource);
				// passer au champs suivant
				usIndReq++;

				// securite
				if(usIndReq < usNbChamps)
				{
					// le champ suivant est le libelle
					// il faut rechercher dans les donnees du bloc, la donnee ayant 
					// pour adresse LIB_RESS/xxx
					if(WITRechercheAdrDonnees(psSrvReadWrite,achAdresse,&usInd))
					{
						usLng = (USHORT)(strlen(psChamps[usIndReq].acField)+1);
						// securite
						if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData)  &&
							(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
						{
							// sauvegarder la valeur du libelle
							strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData,psChamps[usIndReq].acField );
							psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(psChamps[usIndReq].acField )+1);
							psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
						}
						else
						{
							psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL;
						}
						
						// si pas deja incremente pour la ressource en cours
						if(bIncrementeInd == FALSE)
						{
							usIndRessource++;
							bIncrementeInd = TRUE ;
						}
					}
				}
				else
				{
					usErreur = DEVIO_BAD_CONFIG;
					bFin = TRUE;
					DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request RESS for n ressources, Unable to Decode LIBELLE for %d",iNumRessource);
				}
				
				
				bIncrementeInd = FALSE ;
				iNumRessource++;

			
			}// FIN pour le max de ressource (255)

		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request RESS for n ressources, Unable to Decode ");
		}

	}
	else
	{
		// trame non attendu
		usErreur = DEVIO_FRAMING_ERROR;
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request RESS= for n ressources expected");
	}


return(usErreur);

}


//----------------------------------------------------------------------------
//    FONCTION :
//       WITDecodePDURRESS()
//
//    DESCRIPTION :
//		traite la reponse RESS
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		USHORT : StatusDevio
//
//----------------------------------------------------------------------------
USHORT WITDecodePDURRESS (PDEVIO_SRV_READWRITE psSrvReadWrite,
						 PWIT_FIELD_RECEIVE psChamps,
						 USHORT usNbChamps)
{


USHORT usErreur = DEVIO_OK;
USHORT	usInd;	
USHORT usIndReq = 0;   
USHORT usLng;
PCHAR	pszToken = NULL;

	// REPONSE : // RESS=|SEPARATOR|N° de ressource|
	//				|SEPARATOR|Fonction logicielle de la ressource
	//				|SEPARATOR|Zone
	//				|SEPARATOR|Classe
	//				|SEPARATOR|Libellé

	// Ajout CF 05/08/07 pour sécurité
	// on teste le premier champs
	if((psChamps[usIndReq].acField[0] == 'R') || (psChamps[usIndReq].acField[0] == 'r'))
	{
		// on continue
		usIndReq = 2; // on ignore les 2 premiers champs

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est la fonction
			// il faut rechercher dans les donnees du bloc, la donnee ayant 
			// pour adresse FCT_RESS
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_FCT_RESS,&usInd))
			{
				usLng = (USHORT)(strlen(psChamps[usIndReq].acField)+1);
				// securite
				if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData)  &&
					(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
				{
					// sauvegarder la valeur de la fonction
					strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData,psChamps[usIndReq].acField );
					psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(psChamps[usIndReq].acField )+1);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
				else
				{
					psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL;
				}
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request RESS, Unable to decode FONCTION ");
		}

		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est la zone ressource
			// il faut rechercher dans les donnees du bloc, la donnee ayant 
			// pour adresse ZONE_RESS
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_ZONE_RESS,&usInd))
			{
				psSrvReadWrite->sObject[usInd].sValue.c = psChamps[usIndReq].acField[0];
				psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request RESS, Unable to decode ZONE ");
		}

		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est la classe ressource
			// il faut rechercher dans les donnees du bloc, la donnee ayant 
			// pour adresse CLASSE_RESS
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_CLASSE_RESS,&usInd))
			{
				psSrvReadWrite->sObject[usInd].sValue.c = psChamps[usIndReq].acField[0];
				psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request RESS, Unable to decode CLASSE ");
		}
		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est le libelle
			// il faut rechercher dans les donnees du bloc, la donnee ayant 
			// pour adresse LIB_RESS
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_LIB_RESS,&usInd))
			{
				usLng = (USHORT)(strlen(psChamps[usIndReq].acField)+1);
				// securite
				if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData)  &&
					(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
				{
					// sauvegarder la valeur du libelle
					strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData,psChamps[usIndReq].acField );
					psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(psChamps[usIndReq].acField )+1);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
				else
				{
					psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL;
				}
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request RESS, Unable to decode LIBELLE ");
		}

	}
	else
	{
		// trame non attendu
		usErreur = DEVIO_FRAMING_ERROR;
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request RESS= expected");
	}


return(usErreur);

}
//----------------------------------------------------------------------------
//    FONCTION :
//       WITDecodePDURTEL()
//
//    DESCRIPTION :
//		traite la reponse TEL
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		USHORT : StatusDevio
//
//----------------------------------------------------------------------------
USHORT WITDecodePDURTEL (PDEVIO_SRV_READWRITE psSrvReadWrite,
						 PWIT_FIELD_RECEIVE psChamps,
						 USHORT usNbChamps)
{

USHORT usErreur = DEVIO_OK;
USHORT	usInd;	
USHORT usIndReq = 0;    
USHORT usLng;
BOOL	bPageur = FALSE;

	// REPONSE : // TEL=|SEPARATOR|N° de la direction téléphonique|
	//				|SEPARATOR|N° de téléphone
	//				|SEPARATOR|Temporisation
	//				|SEPARATOR|Nbre de répétitions
	//				|SEPARATOR|Type de modulation
	//				|SEPARATOR|N° d'application
	//				|SEPARATOR|Type de pager
	//				|SEPARATOR|Password
	//				|SEPARATOR|Code pageur pour la classe X
	//				|SEPARATOR|Mode pageur pour la classe X

	// Ajout CF 05/08/07 pour sécurité
	// on teste le premier champs
	if((psChamps[usIndReq].acField[0] == 'T') || (psChamps[usIndReq].acField[0] == 't'))
	{
		// on continue
		usIndReq = 1; // on ignore le premier champs

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est le numéro de la direction tel
			// il faut rechercher dans les donnees du bloc, la donnee ayant 
			// pour adresse NUM_DIRECTION_TEL
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_NUM_DIRECTION_TEL,&usInd))
			{
				// sauvegarder le numero de direction
				psSrvReadWrite->sObject[usInd].sValue.us = atoi(psChamps[usIndReq].acField);
				psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request TEL, Unable to decode DIRECTION ");
		}

		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// il faut rechercher dans les donnees du bloc, la donnee ayant 
			// pour adresse WIT_ADR_NUM_TEL
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_NUM_TEL,&usInd))
			{
				usLng = (USHORT)(strlen(psChamps[usIndReq].acField )+1);
				// securite
				if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
					(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
				{
					// sauvegarder la valeur num tel
					strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, psChamps[usIndReq].acField);
					psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(psChamps[usIndReq].acField)+1);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
				else
				{
					// erreur
					psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL;
				}
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request TEL, Unable to decode NUMERO ");
		}

		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est la tempo
			// il faut rechercher dans les donnees du bloc, la donnee ayant 
			// pour adresse WIT_ADR_TEMPO_TEL
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_TEMPO_TEL,&usInd))
			{
				// sauvegarder la tempo
				psSrvReadWrite->sObject[usInd].sValue.ul = atol(psChamps[usIndReq].acField);
				psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request TEL, Unable to decode TEMPORISATION ");
		}

		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est le nb de repetition
			// il faut rechercher dans les donnees du bloc, la donnee ayant 
			// pour adresse WIT_ADR_NB_REPETITION_TEL
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_NB_REPETITION_TEL,&usInd))
			{
				// sauvegarder le nb de repetition
				psSrvReadWrite->sObject[usInd].sValue.us = atoi(psChamps[usIndReq].acField);
				psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request TEL, Unable to decode NB_REPETITION ");
		}

		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est le type de modulation
			// il faut rechercher dans les donnees du bloc, la donnee ayant 
			// pour adresse WIT_ADR_MODEM_TYPE_MODULATION
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_MODEM_TYPE_MODULATION,&usInd))
			{
				// sauvegarder le type de modulation
				psSrvReadWrite->sObject[usInd].sValue.us = atoi(psChamps[usIndReq].acField);
				psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request TEL, Unable to decode TYPE_MODULATION ");
		}

		// passer au champs suivant
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est le numéro d'application utilisee
			// il faut rechercher dans les donnees du bloc, la donnee ayant 
			// pour adresse WIT_ADR_APPLI_TEL
			if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_APPLI_TEL,&usInd))
			{
				// sauvegarder le numéro d'application utilisee
				psSrvReadWrite->sObject[usInd].sValue.us = atoi(psChamps[usIndReq].acField);
				if(psSrvReadWrite->sObject[usInd].sValue.us == 15)
				{
					bPageur = TRUE;
				}
				psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request TEL, Unable to decode NUM_APPLICATION ");
		}

		// les champs suivants sont presents que si le numero d'application utilisee
		// est un Pageur
		if(bPageur)
		{

			// passer au champs suivant
			usIndReq++;

			// securite
			if(usIndReq < usNbChamps)
			{
				// le champ suivant est le type de pageur
				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse WIT_ADR_PAGER_TEL
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PAGER_TEL,&usInd))
				{
					// sauvegarder le pageur
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(psChamps[usIndReq].acField);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
			}
			else
			{
				usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request TEL, Unable to decode TYPE_PAGEUR ");
			}

			// passer au champs suivant
			usIndReq++;

			// securite
			if(usIndReq < usNbChamps)
			{
				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse WIT_ADR_PWD_TEL
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_PWD_TEL,&usInd))
				{
					usLng = (USHORT)(strlen(psChamps[usIndReq].acField )+1);
					// securite
					if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
						(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
					{
						// sauvegarder la valeur du password
						strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, psChamps[usIndReq].acField);
						psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(psChamps[usIndReq].acField)+1);
						psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
					}
					else
					{
						// erreur
						psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL;
					}
				}
			}
			else
			{
				usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request TEL, Unable to decode PASSWORD ");
			}
			
			// recuperer le code pageur pour les 8 classes
			// passer au champs suivant
			usIndReq++;

			// securite
			if(usIndReq < usNbChamps)
			{
				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse WIT_ADR_CODE0_TEL
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_CODE0_TEL,&usInd))
				{
					usLng = (USHORT)(strlen(psChamps[usIndReq].acField )+1);
					// securite
					if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
						(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
					{
						// sauvegarder la valeur du password
						strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, psChamps[usIndReq].acField);
						psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(psChamps[usIndReq].acField)+1);
						psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
					}
					else
					{
						// erreur
						psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL;
					}
				}
			}
			else
			{
				usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request TEL, Unable to decode CODE for Classe 0 ");
			}
			// passer au champs suivant
			usIndReq++;

			// securite
			if(usIndReq < usNbChamps)
			{
				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse WIT_ADR_CODE1_TEL
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_CODE1_TEL,&usInd))
				{
					usLng = (USHORT)(strlen(psChamps[usIndReq].acField )+1);
					// securite
					if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
						(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
					{
						// sauvegarder la valeur du password
						strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, psChamps[usIndReq].acField);
						psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(psChamps[usIndReq].acField)+1);
						psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
					}
					else
					{
						// erreur
						psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL;
					}
				}
			}
			else
			{
				usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request TEL, Unable to decode CODE for Classe 1 ");
			}
			// passer au champs suivant
			usIndReq++;

			// securite
			if(usIndReq < usNbChamps)
			{
				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse WIT_ADR_CODE2_TEL
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_CODE2_TEL,&usInd))
				{
					usLng = (USHORT)(strlen(psChamps[usIndReq].acField )+1);
					// securite
					if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
						(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
					{
						// sauvegarder la valeur du password
						strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, psChamps[usIndReq].acField);
						psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(psChamps[usIndReq].acField)+1);
						psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
					}
					else
					{
						// erreur
						psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL;
					}
				}
			}
			else
			{
				usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request TEL, Unable to decode CODE for Classe 2 ");
			}
			// passer au champs suivant
			usIndReq++;

			// securite
			if(usIndReq < usNbChamps)
			{
				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse WIT_ADR_CODE3_TEL
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_CODE3_TEL,&usInd))
				{
					usLng = (USHORT)(strlen(psChamps[usIndReq].acField )+1);
					// securite
					if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
						(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
					{
						// sauvegarder la valeur du password
						strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, psChamps[usIndReq].acField);
						psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(psChamps[usIndReq].acField)+1);
						psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
					}
					else
					{
						// erreur
						psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL;
					}
				}
			}
			else
			{
				usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request TEL, Unable to decode CODE for Classe 3 ");
			}
			// passer au champs suivant
			usIndReq++;

			// securite
			if(usIndReq < usNbChamps)
			{
				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse WIT_ADR_CODE4_TEL
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_CODE4_TEL,&usInd))
				{
					usLng = (USHORT)(strlen(psChamps[usIndReq].acField )+1);
					// securite
					if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
						(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
					{
						// sauvegarder la valeur du password
						strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, psChamps[usIndReq].acField);
						psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(psChamps[usIndReq].acField)+1);
						psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
					}
					else
					{
						// erreur
						psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL;
					}
				}
			}
			else
			{
				usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request TEL, Unable to decode CODE for Classe 4 ");
			}
			// passer au champs suivant
			usIndReq++;

			// securite
			if(usIndReq < usNbChamps)
			{
				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse WIT_ADR_CODE5_TEL
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_CODE5_TEL,&usInd))
				{
					usLng = (USHORT)(strlen(psChamps[usIndReq].acField )+1);
					// securite
					if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
						(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
					{
						// sauvegarder la valeur du password
						strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, psChamps[usIndReq].acField);
						psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(psChamps[usIndReq].acField)+1);
						psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
					}
					else
					{
						// erreur
						psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL;
					}
				}
			}
			else
			{
				usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request TEL, Unable to decode CODE for Classe 5 ");
			}
			// passer au champs suivant
			usIndReq++;

			// securite
			if(usIndReq < usNbChamps)
			{
				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse WIT_ADR_CODE6_TEL
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_CODE6_TEL,&usInd))
				{
					usLng = (USHORT)(strlen(psChamps[usIndReq].acField )+1);
					// securite
					if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
						(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
					{
						// sauvegarder la valeur du password
						strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, psChamps[usIndReq].acField);
						psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(psChamps[usIndReq].acField)+1);
						psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
					}
					else
					{
						// erreur
						psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL;
					}
				}
			}
			else
			{
				usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request TEL, Unable to decode CODE for Classe 6 ");
			}
			// passer au champs suivant
			usIndReq++;

			// securite
			if(usIndReq < usNbChamps)
			{
				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse WIT_ADR_CODE7_TEL
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_CODE7_TEL,&usInd))
				{
					usLng = (USHORT)(strlen(psChamps[usIndReq].acField )+1);
					// securite
					if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData) && 
						(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
					{
						// sauvegarder la valeur du password
						strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData, psChamps[usIndReq].acField);
						psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(psChamps[usIndReq].acField)+1);
						psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
					}
					else
					{
						// erreur
						psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL;
					}
				}
			}
			else
			{
				usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request TEL, Unable to decode CODE for Classe 7 ");
			}
			
			// recuperer le mode pageur pour les 8 classes
			// passer au champs suivant
			usIndReq++;

			// securite
			if(usIndReq < usNbChamps)
			{
				// le champ suivant est le type de pageur
				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse WIT_ADR_MODE0_TEL
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_MODE0_TEL,&usInd))
				{
					// sauvegarder le pageur
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(psChamps[usIndReq].acField);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
			}
			else
			{
				usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request TEL, Unable to decode MODE PAGEUR for Classe 0");
			}

			// passer au champs suivant
			usIndReq++;

			// securite
			if(usIndReq < usNbChamps)
			{
				// le champ suivant est le type de pageur
				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse WIT_ADR_MODE1_TEL
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_MODE1_TEL,&usInd))
				{
					// sauvegarder le pageur
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(psChamps[usIndReq].acField);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
			}
			else
			{
				usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request TEL, Unable to decode MODE PAGEUR for Classe 1");
			}

			// passer au champs suivant
			usIndReq++;

			// securite
			if(usIndReq < usNbChamps)
			{
				// le champ suivant est le type de pageur
				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse WIT_ADR_MODE2_TEL
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_MODE2_TEL,&usInd))
				{
					// sauvegarder le pageur
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(psChamps[usIndReq].acField);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
			}
			else
			{
				usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request TEL, Unable to decode MODE PAGEUR for Classe 2");
			}

			// passer au champs suivant
			usIndReq++;

			// securite
			if(usIndReq < usNbChamps)
			{
				// le champ suivant est le type de pageur
				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse WIT_ADR_MODE3_TEL
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_MODE3_TEL,&usInd))
				{
					// sauvegarder le pageur
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(psChamps[usIndReq].acField);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
			}
			else
			{
				usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request TEL, Unable to decode MODE PAGEUR for Classe 3");
			}

			// passer au champs suivant
			usIndReq++;

			// securite
			if(usIndReq < usNbChamps)
			{
				// le champ suivant est le type de pageur
				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse WIT_ADR_MODE4_TEL
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_MODE4_TEL,&usInd))
				{
					// sauvegarder le pageur
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(psChamps[usIndReq].acField);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
			}
			else
			{
				usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request TEL, Unable to decode MODE PAGEUR for Classe 4");
			}

			// passer au champs suivant
			usIndReq++;

			// securite
			if(usIndReq < usNbChamps)
			{
				// le champ suivant est le type de pageur
				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse WIT_ADR_MODE5_TEL
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_MODE5_TEL,&usInd))
				{
					// sauvegarder le pageur
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(psChamps[usIndReq].acField);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
			}
			else
			{
				usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request TEL, Unable to decode MODE PAGEUR for Classe 5");
			}

			// passer au champs suivant
			usIndReq++;

			// securite
			if(usIndReq < usNbChamps)
			{
				// le champ suivant est le type de pageur
				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse WIT_ADR_MODE6_TEL
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_MODE6_TEL,&usInd))
				{
					// sauvegarder le pageur
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(psChamps[usIndReq].acField);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
			}
			else
			{
				usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request TEL, Unable to decode MODE PAGEUR for Classe 6");
			}

			// passer au champs suivant
			usIndReq++;

			// securite
			if(usIndReq < usNbChamps)
			{
				// le champ suivant est le type de pageur
				// il faut rechercher dans les donnees du bloc, la donnee ayant 
				// pour adresse WIT_ADR_MODE7_TEL
				if(WITRechercheAdrDonnees(psSrvReadWrite,WIT_ADR_MODE7_TEL,&usInd))
				{
					// sauvegarder le pageur
					psSrvReadWrite->sObject[usInd].sValue.us = atoi(psChamps[usIndReq].acField);
					psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
				}
			}
			else
			{
				usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request TEL, Unable to decode MODE PAGEUR for Classe 7");
			}

		}

	}
	else
	{
		// trame non attendu
		usErreur = DEVIO_FRAMING_ERROR;
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request TEL= expected");
	}

return(usErreur);

}
//----------------------------------------------------------------------------
//    FONCTION :
//       WITDecodePDURTIME()
//
//    DESCRIPTION :
//		traite la reponse TIME
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		USHORT : StatusDevio
//
//----------------------------------------------------------------------------
USHORT WITDecodePDURTIME (PDEVIO_SRV_READWRITE psSrvReadWrite,
						 PWIT_FIELD_RECEIVE psChamps,
						 USHORT usNbChamps)
{

USHORT usErreur = DEVIO_NOT_SUPPORTED;

return(usErreur);

}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITDecodePDURTRACED()
//
//    DESCRIPTION :
//		traite la reponse TRACE pour autodécouverte
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		USHORT : StatusDevio
//
//----------------------------------------------------------------------------
USHORT WITDecodePDURTRACED (PDEVIO_SRV_READWRITE psSrvReadWrite,
						 PWIT_FIELD_RECEIVE psChamps,
						 USHORT usNbChamps)
{

USHORT usErreur = DEVIO_OK;

	// on n'analyse pas
	// on sait que la trace existe

return(usErreur);

}
//----------------------------------------------------------------------------
//    FONCTION :
//       WITDecodePDURTP()
//
//    DESCRIPTION :
//		traite la reponse TP pour n traces
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		USHORT : StatusDevio
//
//----------------------------------------------------------------------------
USHORT WITDecodePDURTP (PDEVIO_SRV_READWRITE psSrvReadWrite,
						 PWIT_FIELD_RECEIVE psChamps,
						 USHORT usNbChamps)
{

USHORT usErreur = DEVIO_OK;
USHORT	usInd, usLng;	
USHORT usIndReq = 0;   
CHAR	achNumTrace[MAX_PATH];
CHAR	achAdresse[MAX_PATH];
BOOL	bFin;
//USHORT usIndTrace = 0;
//BOOL	bIncrementeInd;
INT		iNumTrace;
USHORT	usStateTmp;
BOOL	bStateTmp;
DOUBLE	dValeurTmp;
	

	// REPONSE : // TP=|SEPARATOR|N° de trace|
	//				|SEPARATOR|etat de la trace
	//				|SEPARATOR|nom de la variable tracée
	//				|SEPARATOR|nbre de pas
	//				|SEPARATOR|unité du pas
	//				|SEPARATOR|moyenne
	//				|SEPARATOR|val min
	//				|SEPARATOR|val max
	//				|SEPARATOR|type de trace
	//				|SEPARATOR|Libellé de la variable tracée
	//				idem pour les autres traces	
	//				ca commence par le N° de trace				
	// pour sécurité
	// on teste le premier champs
	if(strcmp(psChamps[usIndReq].acField,WIT_ADR_TP_REPONSE) == 0)
//	if((psChamps[usIndReq].acField[0] == 'T') || (psChamps[usIndReq].acField[0] == 't'))
	{
		// on continue

		// securite
		if(usIndReq < usNbChamps)
		{
			bFin = FALSE;

			// passer au champs suivant
			usIndReq++;


			// DEBUT pour le max de traces demandees Boucle A
			while( (bFin == FALSE) && (usIndReq < usNbChamps)) //(usIndTrace < psSrvReadWrite->usNumberOfData) &&
			{
				
				// si pas la fin de la requete
				if(usIndReq < usNbChamps)
				{
					int iNumTraceInAD;
					// on recupere le numero de trace 
					strcpy(achNumTrace, psChamps[usIndReq].acField);
					iNumTrace = atoi(achNumTrace);
					sprintf(achAdresse,"%s%c", WIT_ADR_TP_NAME, CAR_SLASH);
					WITExtractNumRess(psSrvReadWrite->sObject[0].aucAddress,achAdresse,&iNumTraceInAD);
					if(iNumTraceInAD != iNumTrace)
					{
						if((iNumTraceInAD % 100) == iNumTrace)
							iNumTrace = iNumTraceInAD;
					}
				}
				else
				{
					// fin de traitement
					bFin = TRUE;
					usErreur = DEVIO_BAD_CONFIG;
					DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request TP for n traces, Unable to Decode Num Trace ");
				}

				
				
				
				
				// pour les 9 donnees de la trace

				////////
				// Etat de la trace
				////////

				sprintf(achAdresse,"%s%c%d", WIT_ADR_TP_ETAT, CAR_SLASH, iNumTrace);
				// passer au champs suivant
				usIndReq++;

				// securite
				if(usIndReq < usNbChamps)
				{
					// le champ suivant est l'Etat de la trace
					// il faut rechercher dans les donnees du bloc, la donnee ayant 
					// pour adresse ETAT_TP/xxx
					if(WITRechercheAdrDonnees(psSrvReadWrite,achAdresse,&usInd))
					{
						// Etat
						if(psChamps[usIndReq].acField[0] == CAR_MARCHE)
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

						psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;

						// selon le type CHAR, UCHAR, BOOL, USHORT 
						switch(psSrvReadWrite->sObject[usInd].usType)
						{
						case DEVIO_DATA_BOOL :
							psSrvReadWrite->sObject[usInd].sValue.b = bStateTmp;
							break;
						
						case DEVIO_DATA_CHAR :
							psSrvReadWrite->sObject[usInd].sValue.c = psChamps[usIndReq].acField[0];
							break;
						
						case DEVIO_DATA_UCHAR :
							psSrvReadWrite->sObject[usInd].sValue.uc = psChamps[usIndReq].acField[0];
							break;
						
						case DEVIO_DATA_USHORT :
							psSrvReadWrite->sObject[usInd].sValue.us = usStateTmp;
							break;

						default:
							psSrvReadWrite->sObject[usInd].usState = DEVIO_BAD_CONFIG ;
							break;
						}
						
					}
				}
				else
				{
					usErreur = DEVIO_BAD_CONFIG;
					bFin = TRUE;
					DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request TP for n traces, Unable to Decode STATE for %d",iNumTrace);
				}
				

				////////
				// Nom de la variable tracée
				////////

				sprintf(achAdresse,"%s%c%d", WIT_ADR_TP_NAME, CAR_SLASH, iNumTrace);
				// passer au champs suivant
				usIndReq++;

				// securite
				if(usIndReq < usNbChamps)
				{
					// le champ suivant est la Fonction logicielle
					// il faut rechercher dans les donnees du bloc, la donnee ayant 
					// pour adresse NOM_TP/xxx
					if(WITRechercheAdrDonnees(psSrvReadWrite,achAdresse,&usInd))
					{
						// sauvegarder la Fonction logicielle
						usLng = (USHORT)(strlen(psChamps[usIndReq].acField)+1);
						// securite
						if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData)  &&
							(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
						{
							// sauvegarder la valeur de la fonction
							strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData,psChamps[usIndReq].acField );
							psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(psChamps[usIndReq].acField )+1);
							psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
						}
						else
						{
							psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL;
						}
					}
				}
				else
				{
					usErreur = DEVIO_BAD_CONFIG;
					bFin = TRUE;
					DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request TP for n traces, Unable to Decode NAME for %d",iNumTrace);
				}


				////////
				// nbre de pas
				////////

				sprintf(achAdresse,"%s%c%d", WIT_ADR_TP_NBPAS, CAR_SLASH, iNumTrace);
				// passer au champs suivant
				usIndReq++;

				// securite
				if(usIndReq < usNbChamps)
				{
					// le champ suivant est la zone ressource
					// il faut rechercher dans les donnees du bloc, la donnee ayant 
					// pour adresse NB_TP/xxx
					if(WITRechercheAdrDonnees(psSrvReadWrite,achAdresse,&usInd))
					{
						
						// remplacer la virgule par un point pour etre correctement
						// traduit en double
						RemplaceVirguleParPoint(psChamps[usIndReq].acField, (USHORT)strlen(psChamps[usIndReq].acField));
						dValeurTmp = atof(psChamps[usIndReq].acField);

						usErreur = DevIoDouble2Value(psSrvReadWrite->sObject[usInd].usType,dValeurTmp, &psSrvReadWrite->sObject[usInd].sValue);

						psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
						
					}
				}
				else
				{
					usErreur = DEVIO_BAD_CONFIG;
					bFin = TRUE;
					DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request TP for n traces, Unable to Decode DELAY for %d",iNumTrace);
				}


				////////
				// Unité
				////////
				sprintf(achAdresse,"%s%c%d", WIT_ADR_TP_UNIT, CAR_SLASH, iNumTrace);
				// passer au champs suivant
				usIndReq++;

				// securite
				if(usIndReq < usNbChamps)
				{
					// le champ suivant est la Fonction logicielle
					// il faut rechercher dans les donnees du bloc, la donnee ayant 
					// pour adresse UNITE_TP/xxx
					if(WITRechercheAdrDonnees(psSrvReadWrite,achAdresse,&usInd))
					{
						// sauvegarder la Fonction logicielle
						usLng = (USHORT)(strlen(psChamps[usIndReq].acField)+1);
						// securite
						if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData)  &&
							(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
						{
							// sauvegarder la valeur de la fonction
							strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData,psChamps[usIndReq].acField );
							psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(psChamps[usIndReq].acField )+1);
							psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
						}
						else
						{
							psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL;
						}
					}
				}
				else
				{
					usErreur = DEVIO_BAD_CONFIG;
					bFin = TRUE;
					DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request TP for n traces, Unable to Decode UNIT for %d",iNumTrace);
				}

				////////
				// Moyenne de la trace
				////////

				sprintf(achAdresse,"%s%c%d", WIT_ADR_TP_MOYENNE, CAR_SLASH, iNumTrace);
				// passer au champs suivant
				usIndReq++;

				// securite
				if(usIndReq < usNbChamps)
				{
					// le champ suivant est l'Etat de la trace
					// il faut rechercher dans les donnees du bloc, la donnee ayant 
					// pour adresse MOY_TP/xxx
					if(WITRechercheAdrDonnees(psSrvReadWrite,achAdresse,&usInd))
					{
						// Etat
						if(psChamps[usIndReq].acField[0] == CAR_UN)
						{
							// 1 pour OUI
							bStateTmp = TRUE;

						}
						else
						{
							// 0 pour NON
							bStateTmp = FALSE;

						}

						psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;

						// selon le type CHAR, UCHAR, BOOL, USHORT 
						switch(psSrvReadWrite->sObject[usInd].usType)
						{
						case DEVIO_DATA_BOOL :
							psSrvReadWrite->sObject[usInd].sValue.b = bStateTmp;
							break;

						default:
							psSrvReadWrite->sObject[usInd].usState = DEVIO_BAD_CONFIG ;
							break;
						}
						
					
					}
				}
				else
				{
					usErreur = DEVIO_BAD_CONFIG;
					bFin = TRUE;
					DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request TP for n traces, Unable to Decode MOYENNE for %d",iNumTrace);
				}

				
				////////
				// Valeur min
				////////

				sprintf(achAdresse,"%s%c%d", WIT_ADR_TP_MINI, CAR_SLASH, iNumTrace);
				// passer au champs suivant
				usIndReq++;

				// securite
				if(usIndReq < usNbChamps)
				{
					// le champ suivant est la zone ressource
					// il faut rechercher dans les donnees du bloc, la donnee ayant 
					// pour adresse MINI_TP/xxx
					if(WITRechercheAdrDonnees(psSrvReadWrite,achAdresse,&usInd))
					{
						
						// remplacer la virgule par un point pour etre correctement
						// traduit en double
						RemplaceVirguleParPoint(psChamps[usIndReq].acField, (USHORT)strlen(psChamps[usIndReq].acField));
						dValeurTmp = atof(psChamps[usIndReq].acField);

						usErreur = DevIoDouble2Value(psSrvReadWrite->sObject[usInd].usType,dValeurTmp, &psSrvReadWrite->sObject[usInd].sValue);

						psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
						
					}
				}
				else
				{
					usErreur = DEVIO_BAD_CONFIG;
					bFin = TRUE;
					DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request TP for n traces, Unable to Decode MIN for %d",iNumTrace);
				}
				

				////////
				// Valeur max
				////////

				sprintf(achAdresse,"%s%c%d", WIT_ADR_TP_MAX, CAR_SLASH, iNumTrace);
				// passer au champs suivant
				usIndReq++;

				// securite
				if(usIndReq < usNbChamps)
				{
					// le champ suivant est la zone ressource
					// il faut rechercher dans les donnees du bloc, la donnee ayant 
					// pour adresse MAX_TP/xxx
					if(WITRechercheAdrDonnees(psSrvReadWrite,achAdresse,&usInd))
					{
						
						// remplacer la virgule par un point pour etre correctement
						// traduit en double
						RemplaceVirguleParPoint(psChamps[usIndReq].acField, (USHORT)strlen(psChamps[usIndReq].acField));
						dValeurTmp = atof(psChamps[usIndReq].acField);

						usErreur = DevIoDouble2Value(psSrvReadWrite->sObject[usInd].usType,dValeurTmp, &psSrvReadWrite->sObject[usInd].sValue);

						psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
						
					}
				}
				else
				{
					usErreur = DEVIO_BAD_CONFIG;
					bFin = TRUE;
					DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request TP for n traces, Unable to Decode MAX for %d",iNumTrace);
				}
				
				
				////////
				// Type de la trace
				////////

				sprintf(achAdresse,"%s%c%d", WIT_ADR_TP_TYPE, CAR_SLASH, iNumTrace);
				// passer au champs suivant
				usIndReq++;

				// securite
				if(usIndReq < usNbChamps)
				{
					// le champ suivant est la zone ressource
					// il faut rechercher dans les donnees du bloc, la donnee ayant 
					// pour adresse TYPE_TP/xxx
					if(WITRechercheAdrDonnees(psSrvReadWrite,achAdresse,&usInd))
					{
						
						psSrvReadWrite->sObject[usInd].sValue.us = atoi(psChamps[usIndReq].acField);

						psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
						
					}
				}
				else
				{
					usErreur = DEVIO_BAD_CONFIG;
					bFin = TRUE;
					DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request TP for n traces, Unable to Decode TYPE for %d",iNumTrace);
				}
				

				////////
				// Libellé de la trace
				////////
				sprintf(achAdresse,"%s%c%d", WIT_ADR_TP_LIB, CAR_SLASH, iNumTrace);
				// passer au champs suivant
				usIndReq++;

				// securite
				if(usIndReq < usNbChamps)
				{
					// le champ suivant est le libelle
					// il faut rechercher dans les donnees du bloc, la donnee ayant 
					// pour adresse LIB_TP/xxx
					if(WITRechercheAdrDonnees(psSrvReadWrite,achAdresse,&usInd))
					{
						usLng = (USHORT)(strlen(psChamps[usIndReq].acField)+1);
						// securite
						if((psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData)  &&
							(usLng <= psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLengthMax))
						{
							// sauvegarder la valeur du libelle
							strcpy((PCHAR)psSrvReadWrite->sObject[usInd].sValue.sBuffer.pvData,psChamps[usIndReq].acField );
							psSrvReadWrite->sObject[usInd].sValue.sBuffer.usLength = (USHORT)(strlen(psChamps[usIndReq].acField )+1);
							psSrvReadWrite->sObject[usInd].usState = DEVIO_OK ;
						}
						else
						{
							psSrvReadWrite->sObject[usInd].usState = DEVIO_TOO_SMALL;
						}
					}
				}
				else
				{
					usErreur = DEVIO_BAD_CONFIG;
					bFin = TRUE;
					DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request TP for n traces, Unable to Decode LIBELLE for %d",iNumTrace);
				}
				
				
				// passer au champs suivant
				usIndReq++;

			
			}// FIN pour le max de traces

		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request TP for n traces, Unable to Decode ");
		}

	}
	else
	{
		// trame non attendu
		usErreur = DEVIO_FRAMING_ERROR;
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request TP= expected");
	}


return(usErreur);

}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITDecodePDURVAR()
//
//    DESCRIPTION :
//		traite la reponse VAR
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		USHORT : StatusDevio
//
//----------------------------------------------------------------------------
USHORT WITDecodePDURVAR (PDEVIO_SRV_READWRITE psSrvReadWrite,
						 PWIT_FIELD_RECEIVE psChamps,
						 USHORT usNbChamps)
{

USHORT	usErreur = DEVIO_OK;
USHORT	usInd;	
USHORT	usIndReq = 0;    
CHAR	achAdrRef[MAX_PATH];
INT		i;
BOOL	bTrouve = FALSE;
USHORT	usInd1, usNbElt;
ULONG	ulMin,ulMax;
CHAR	achTmp[10];

	// REPONSE : // VAR=|SEPARATOR|Type et N° variable|
	//				|SEPARATOR|Valeur de la première variable (décimal)
	//				|SEPARATOR|liste des valeurs des variables suivantes

	// Ajout CF 23/03/07 pour sécurité
	// on teste le premier champs
	if((psChamps[usIndReq].acField[0] == 'V') || (psChamps[usIndReq].acField[0] == 'v'))
	{
		// on continue
		usIndReq++;

		// securite
		if(usIndReq < usNbChamps)
		{
			// sauvegarde de l'adresse de base 
			strcpy(achAdrRef,psChamps[usIndReq].acField);


			// si mode donnee bloc
			if(psSrvReadWrite->usNumberOfData > 1)
			{
				// rechercher Min Max d'un bloc 
				if(SearchMinMaxAddress(psSrvReadWrite , &usInd1, &ulMax,&ulMin))
				{
					// calcul le nb d elements a lire
					usNbElt = (USHORT)(ulMax - ulMin) +1;

					// pour tous les element lu
					for (i=ulMin;i<(INT)(usNbElt+ulMin) ;i++)
					{
						// passer au champs suivant
						usIndReq++;

						// le champs suivant est la valeur

						// securite
						if(usIndReq < usNbChamps)
						{
							sprintf(achTmp,"%d",i);
							if(WITRechercheAdrDonnees(psSrvReadWrite,achTmp,&usInd))
							{
								// affectation valeur de la donnee
								usErreur = WITAffecteValeur(psChamps[usIndReq].acField,&psSrvReadWrite->sObject[usInd]);
								psSrvReadWrite->sObject[usInd].usState = usErreur ;
							}
						}
						else
						{
							usErreur = DEVIO_BAD_CONFIG;
							DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request VAR, Unable to decode VALEUR ");
						}
					}
				}
				else
				{
					usErreur = DEVIO_BAD_CONFIG;
					DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request VAR, Unable to Find variables ");
				}
			}
			else
			{
				// passer au champs suivant
				usIndReq++;

				// le champs suivant est la valeur

				// securite
				if(usIndReq < usNbChamps)
				{
					// donnee unitaire
					usErreur = WITAffecteValeur(psChamps[usIndReq].acField,&psSrvReadWrite->sObject[0]);
					psSrvReadWrite->sObject[0].usState = usErreur ;
				}
				else
				{
					usErreur = DEVIO_BAD_CONFIG;
					DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request VAR, Unable to decode VALUE ");
				}
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request VAR, Unable to decode ");
		}
	}
	else
	{
		// trame non attendu
		usErreur = DEVIO_FRAMING_ERROR;
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request VAR= expected");
	}


return(usErreur);

}
//----------------------------------------------------------------------------
//    FONCTION :
//       WITDecodePDURDatation()
//
//    DESCRIPTION :
//		traite la reponse Datation
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		USHORT : StatusDevio
//
//----------------------------------------------------------------------------
USHORT WITDecodePDURDatation (PDEVIO_SRV_TIME psSrvReadTime,
						 PWIT_FIELD_RECEIVE psChamps,
						 USHORT usNbChamps)
{

USHORT	usErreur = DEVIO_OK;
USHORT	usIndReq = 0;    
USHORT	usLng;
CHAR	achTmp[5];
CHAR	achDateHeureTmp[MAX_PATH];
ULONG   ulTime = 0;

	// REPONSE : // D=|SEPARATOR|Jour
	//				|SEPARATOR|Mois
	//				|SEPARATOR|Année
	//				|SEPARATOR|Heure
	//				|SEPARATOR|Minute
	//				|SEPARATOR|Seconde

	// Ajout CF 05/08/07 pour sécurité
	// on teste le premier champs
	if((psChamps[usIndReq].acField[0] == 'D') || (psChamps[usIndReq].acField[0] == 'd'))
	{
		// on continue
		usIndReq = 1; // on ignore le premier champs

		// securite
		if(usIndReq < usNbChamps)
		{
			// le champ suivant est la date
			// type de date reçue XX/XX/XXXX
			usLng = (USHORT)strlen(psChamps[usIndReq].acField);
			// securite
			if(usLng >= 8)
			{
				// renseigne le jour 
				achTmp[0] = psChamps[usIndReq].acField[0];
				achTmp[1] = psChamps[usIndReq].acField[1];
				achTmp[2] = 0;
				psSrvReadTime->sDayTime.usDay = atoi(achTmp);
				// renseigne le mois
				achTmp[0] = psChamps[usIndReq].acField[3];
				achTmp[1] = psChamps[usIndReq].acField[4];
				achTmp[2] = 0;
				psSrvReadTime->sDayTime.usMonth = atoi(achTmp);
				// renseigne l'annee
				if(usLng >8)
				{
					achTmp[0] = psChamps[usIndReq].acField[6];
					achTmp[1] = psChamps[usIndReq].acField[7];
					achTmp[2] = psChamps[usIndReq].acField[8];
					achTmp[3] = psChamps[usIndReq].acField[9];
					achTmp[4] = 0;
				}
				else
				{
					achTmp[0] = psChamps[usIndReq].acField[6];
					achTmp[1] = psChamps[usIndReq].acField[7];
					achTmp[2] = 0;
				}
				psSrvReadTime->sDayTime.usYear = atoi(achTmp);
			}
			else
			{
				// erreur
				usErreur = DEVIO_BAD_CONFIG;
				DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request Datation, Unable to decode JJ/MM/AA ");
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request Datation, Unable to decode DATE ");
		}

		// si pas d'erreur
		if(usErreur == DEVIO_OK)
		{
			// passer au champs suivant
			usIndReq++;

			// securite
			if(usIndReq < usNbChamps)
			{
				// le champ suivant est l'heure
				// type heure reçue XX:XX:XX
				usLng = (USHORT)strlen(psChamps[usIndReq].acField);
				// securite
				if(usLng >= 8)
				{
					// renseigne l'heure
					achTmp[0] = psChamps[usIndReq].acField[0];
					achTmp[1] = psChamps[usIndReq].acField[1];
					achTmp[2] = 0;
					psSrvReadTime->sDayTime.usHour = atoi(achTmp);
					// renseigne les minutes
					achTmp[0] = psChamps[usIndReq].acField[3];
					achTmp[1] = psChamps[usIndReq].acField[4];
					achTmp[2] = 0;
					psSrvReadTime->sDayTime.usMinute = atoi(achTmp);
					// renseigne les secondes
					achTmp[0] = psChamps[usIndReq].acField[6];
					achTmp[1] = psChamps[usIndReq].acField[7];
					achTmp[2] = 0;
					psSrvReadTime->sDayTime.usSecond = atoi(achTmp);

					psSrvReadTime->usState = DEVIO_OK;

					// Ajout CF 12/03/2007 pour remontée en OPC
					// il faut convertir la date heure en seconde depuis le 1/01/70
					sprintf(achDateHeureTmp,"%02u/%02u/%d %02u:%02u:%02u"
											,psSrvReadTime->sDayTime.usDay
											,psSrvReadTime->sDayTime.usMonth
											,psSrvReadTime->sDayTime.usYear
											,psSrvReadTime->sDayTime.usHour
											,psSrvReadTime->sDayTime.usMinute
											,psSrvReadTime->sDayTime.usSecond);

					HoroDateSecondes(achDateHeureTmp, &ulTime);

					psSrvReadTime->sDayTime.sTime.ulTimeT = ulTime;

					if(psSrvReadTime->sDayTime.sTime.ulTimeT == 0)
					{
						usErreur = DEVIO_BAD_PARAMETERS;
						DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request Datation, Unable to convert HH:MM:SS ");
					}

				}
				else
				{
					// erreur
					usErreur = DEVIO_BAD_CONFIG;
					DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request Datation, Unable to decode HH:MM:SS ");
				}
			}
			else
			{
				usErreur = DEVIO_BAD_CONFIG;
				DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request Datation, Unable to decode HEURE ");
			}

		}
	}
	else
	{
		// trame non attendu
		usErreur = DEVIO_FRAMING_ERROR;
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request D= expected");
	}

return(usErreur);

}
//----------------------------------------------------------------------------
//    FONCTION :
//       AnalyseTrameEnteteTRACE()
//
//    DESCRIPTION :
//		Analyse et sauvegarde les infos de l'entête de la Requete TRACE
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		USHORT : StatusDevio
//
//----------------------------------------------------------------------------
USHORT AnalyseTrameEnteteTRACE(PDEVIO_SRV_HISTORICAL pReqHisto, PWIT_CONTEXT_HISTO psContexhisto)

{
USHORT usErreur = DEVIO_BAD_CONFIG;
USHORT usIndChamps,i,y;
BYTE	abyTmp[MAX_PATH];
BYTE	abyValeur[MAX_PATH];
CHAR	achJourTmp[MAX_PATH];
CHAR	achMoisTmp[MAX_PATH];
CHAR	achAnneeTmp[MAX_PATH];
CHAR	achHeureTmp[MAX_PATH];
CHAR	achMinuteTmp[MAX_PATH];
CHAR	achDateHeureTmp[MAX_PATH];
CHAR	achTempsPlusRecent[MAX_PATH];
ULONG   ulTime = 0;
//UCHAR   pszRepfileHistoricalTRACE[MAX_PATH];
//FILE	*pFic;
//INT		iAdresse;

	memset(abyTmp,0,MAX_PATH);

	// pour tous les caract de l'entete
	usIndChamps = 0;
	y =0;
	for(i=0; i<psContexhisto->usLenLPDUReceive+1 ; i++)
	{
		// si separateur 
		if(psContexhisto->pszLPDUReceive[i] == sDevioIEWit.bySeparator)
		{
			usIndChamps++;
			y=0;
			strcpy(abyValeur,abyTmp);
			memset(abyTmp,0,MAX_PATH);
		}
		else
		{
			// suivant l indice du champs a traiter
			switch(usIndChamps)
			{
			case 0:
				// on ne fait rien champ "TRACE=" 
				break;
			case 1:
				// on recupere le numero de la trace
				abyTmp[y] = psContexhisto->pszLPDUReceive[i];
				break;
			case 2:
				// si premier passage
				if(y==0)
				{
					// on sauvegarde le numero de la trace
					strcpy(psContexhisto->stEnteteT.aucAddress,abyValeur);
				}
				// on recupere le type
				abyTmp[y] = psContexhisto->pszLPDUReceive[i];
				break;
			case 3:
				// si premier passage
				if(y==0)
				{
					// on sauvegarde l'etat
					psContexhisto->stEnteteT.cEtatTrace = abyValeur[y];
				}
					// on recupere le nombre de pas
				abyTmp[y] = psContexhisto->pszLPDUReceive[i];
				break;
			case 4:
				// si premier passage
				if(y==0)
				{
					// on sauvegarde le nombre de pas
					psContexhisto->stEnteteT.usTypeorNbPas = atoi(abyValeur);
				}
				// on recupere la freq d'echantillonnage
				abyTmp[y] = psContexhisto->pszLPDUReceive[i];
				break;
			case 5:
				// si premier passage
				if(y==0)
				{
					// on sauvegarde la freq d'echantillonage en secondes
					psContexhisto->stEnteteT.ulPas = atol(abyValeur) * 60;
				}
				// on recupere la date d'echantillonage la plus recente
				abyTmp[y] = psContexhisto->pszLPDUReceive[i];
				break;
			case 6:
				// si premier passage
				if(y==0)
				{
					// on sauvegarde temporairement 
					// le jour d'echantillonage la plus recente
					strcpy(achJourTmp,abyValeur);
				}
				// on recupere le mois d'echantillonage la plus recente
				abyTmp[y] = psContexhisto->pszLPDUReceive[i];
				break;
			case 7:
				// si premier passage
				if(y==0)
				{
					// on sauvegarde temporairement 
					// le mois d'echantillonage la plus recente
					strcpy(achMoisTmp,abyValeur);
				}
				// on recupere l'annee d'echantillonage la plus recente
				abyTmp[y] = psContexhisto->pszLPDUReceive[i];
				break;
			case 8:
				// si premier passage
				if(y==0)
				{
					// on sauvegarde temporairement 
					// l'annee d'echantillonage la plus recente
					strcpy(achAnneeTmp,abyValeur);
				}
				// on recupere l'heure d'echantillonage la plus recente
				abyTmp[y] = psContexhisto->pszLPDUReceive[i];
				break;
			case 9:
				// si premier passage
				if(y==0)
				{
					// on sauvegarde temporairement 
					// l heure d'echantillonage la plus recente
					strcpy(achHeureTmp,abyValeur);
				}
				// on recupere les minutes d'echantillonage la plus recente
				abyTmp[y] = psContexhisto->pszLPDUReceive[i];
				break;
			case 10:
				// si premier passage
				if(y==0)
				{
					// on sauvegarde temporairement 
					// les minutes d'echantillonage la plus recente
					strcpy(achMinuteTmp,abyValeur);

					// on sauvegarde la date heure du plus récent
					sprintf(achTempsPlusRecent,"%s%s%s%s%s00"				// les secondes n'existent pas
													,achAnneeTmp  // format aaaa 
													,achMoisTmp
													,achJourTmp
													,achHeureTmp
													,achMinuteTmp);

					// sauvegarde de la date
					strcpy(psContexhisto->stEnteteT.achTempsPlusRecent,achTempsPlusRecent);

					
					WITHistoWriteDateInRequest(pReqHisto,psContexhisto->stEnteteT.achTempsPlusRecent);
					//usErreur = WITHistoSaveContext(pReqHisto, WIT_HISTO_INFO_DATETRACE, psContexhisto);
/*					iAdresse = atoi(psContexhisto->stEnteteT.aucAddress);
					// Modif CF 27/09/07 Les fichiers sont sous le rep de la base
					sprintf(pszRepfileHistoricalTRACE,
							"%s\\%s_%ld_%d.txt", 
							pszRepDataBase, 
							WIT_FILE_SAVE_DATE_TRACE,
							psContexhisto->hEquipmentHandle,
							iAdresse);
	
					pFic = fopen(pszRepfileHistoricalTRACE, "w");
					if(pFic)
					{
						fprintf(pFic,"%s",achTempsPlusRecent);
						fclose(pFic);
					}

*/					
					
					// il faut convertir la date heure en seconde depuis le 1/01/70
					sprintf(achDateHeureTmp,"%s/%s/%s %s:%s:00"
													,achJourTmp
													,achMoisTmp
													,achAnneeTmp
													,achHeureTmp
													,achMinuteTmp);

					HoroDateSecondes(achDateHeureTmp, &ulTime);

					psContexhisto->stEnteteT.ulTempsPlusRecent = ulTime;

					if(psContexhisto->stEnteteT.ulTempsPlusRecent > 0)
					{
						usErreur = DEVIO_OK;
					}
				}
				break;
			}
			y++;
		}
	}

return(usErreur);
}
//----------------------------------------------------------------------------
//    FONCTION :
//       EnregistrerValeurTRACE()
//
//    DESCRIPTION :
//		Enregistre les valeurs et calcul l'horodatage des valeurs
//		pour les historiques TRACE
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		USHORT : StatusDevio
//
//----------------------------------------------------------------------------
USHORT EnregistrerValeurTRACE(PDEVIO_SRV_HISTORICAL psSrvHisto,
						  PWIT_CONTEXT_HISTO psContexhisto,
						  BOOL bStoreAll)
{
USHORT usErreur = DEVIO_OK;
BYTE	abyTmp[MAX_PATH];
CHAR	achJourTmp[MAX_PATH];
CHAR	achMoisTmp[MAX_PATH];
CHAR	achAnneeTmp[MAX_PATH];
CHAR	achHeureTmp[MAX_PATH];
CHAR	achMinuteTmp[MAX_PATH];
CHAR	achSecondeTmp[MAX_PATH];
USHORT  usInd;
USHORT	usCmp = 0,usLenTmp;
INT		iAdresse;
DOUBLE	dValeurTmp;
//UCHAR   pszRepfileHistoricalTraceulTime[MAX_PATH];
FILE	*pFic = NULL;
ULONG	ulTimeTLastDate=0;
//CHAR	pszIndexDate[LEN_DATE_J];

	// init tableau horodatage
	memset(achJourTmp, 0, MAX_PATH);
	memset(achMoisTmp, 0, MAX_PATH);
	memset(achAnneeTmp, 0, MAX_PATH);
	memset(achHeureTmp, 0, MAX_PATH);
	memset(achMinuteTmp, 0, MAX_PATH);
	memset(achSecondeTmp, 0, MAX_PATH);

		
	memset(abyTmp,0,MAX_PATH);

	if (bStoreAll)
	{
		usLenTmp = psContexhisto->usLenLPDUReceive; // pas de caractère séparateur à la fin
	}
	else
	{		
		usLenTmp = psContexhisto->usLenLPDUReceive - 1; // caractère séparateur à la fin

	}

	iAdresse = atoi(psContexhisto->stEnteteT.aucAddress);

	// horodatage
	// secondes
	psContexhisto->sRecord.sTime.ulTimeT = 
		psContexhisto->stEnteteT.ulTempsPlusRecent -
		(psContexhisto->stEnteteT.ulPas * 
		(psContexhisto->stEnteteT.usTypeorNbPas - psContexhisto->stEnteteT.ulNbValeur - 1 )); // Modif CF 23/02/07 Les valeurs sont dans l'ordre l'inverse de T
																						// du + ancien au + récent
 																						// le nombre de pas (usTypeorNbPas) est donné par l'entête de la requete
																						// - 1 car ulNbValeur commence à 0
	// Ms
	psContexhisto->sRecord.sTime.usMs = 0;


	// Ajout CF 05/03/07 pour supprimer les doublons (valeurs déjà remontées)
	// on recupére la date dans le fichier
	WITHistoReadDateUltimeInRequest(psSrvHisto,&ulTimeTLastDate);
	//WITHistoReadContext(psSrvHisto, WIT_HISTO_INFO_DATETRACE_ULTIME, pszIndexDate, &ulTimeTLastDate);

/*	sprintf(pszRepfileHistoricalTraceulTime,
			"%s\\%s_%ld_%d.txt", 
			pszRepDataBase, 
			WIT_FILE_SAVE_DATE_TRACE_ULTIME,
			psContexhisto->hEquipmentHandle,
			iAdresse);

	pFic = fopen(pszRepfileHistoricalTraceulTime,"r");
	if(pFic != NULL)
	{
		fscanf(pFic,"%lu",&ulTimeTLastDate);
		fclose(pFic);
		

	}
*/
	if (psContexhisto->sRecord.sTime.ulTimeT > ulTimeTLastDate)
	{
		// on enregistre

		memcpy(abyTmp,
				psContexhisto->pszLPDUReceive,
				usLenTmp);

		// remplacer la virgule par un point pour etre correctement
		// traduit en double
		RemplaceVirguleParPoint(abyTmp, usLenTmp);
		dValeurTmp = atof(abyTmp);
		
		


		// la valeur
		if(WITRechercheAdrDonneesHisto(psSrvHisto,WIT_ADR_TRACE_VALEUR,&usInd))
		{
			CHAR	achAdresseBloc[DEVIO_LEN_ADDRESS+1]; 

			AnalyseAdresseLienHisto(psSrvHisto->sObject[usInd].aucAddress,
								achAdresseBloc, psContexhisto->sRecord.aucDataAddress);

			DevIoDouble2Value(psSrvHisto->sObject[usInd].usType,dValeurTmp, 
											&(psContexhisto->sRecord.sValue));
			// le type
			psContexhisto->sRecord.usObjectType = psSrvHisto->sObject[usInd].usType ;

		}
				
		// l'adresse bloc 
		// sRecord.aucBlocAddress = TRACE/N°trace
		sprintf(psContexhisto->sRecord.aucBlocAddress,"%s%c%d",WIT_ADR_TRACE,CAR_SLASH,iAdresse);
		
		
		// Etat specifique
		if(psContexhisto->stEnteteT.cEtatTrace == CAR_MARCHE)
		{
			// 1 pour en marche
			psContexhisto->sRecord.usFreeState = ETAT_TRACE_MARCHE;
		}
		else
		{
			// 0 pour en arret
			psContexhisto->sRecord.usFreeState = ETAT_TRACE_ARRET;
		}

		// Etat Devio
		psContexhisto->sRecord.usState = DEVIO_OK;



		
		// on sauvegarde la date dans le fichier 
		WITHistoWriteDateUltimeInRequest(psSrvHisto,psContexhisto->sRecord.sTime.ulTimeT);
		//usErreur = WITHistoSaveContext(psSrvHisto, WIT_HISTO_INFO_DATETRACE_ULTIME, psContexhisto);

/*		pFic = fopen(pszRepfileHistoricalTraceulTime, "w");
		if(pFic)
		{
			fprintf(pFic,"%lu",psContexhisto->sRecord.sTime.ulTimeT);
			fclose(pFic);
		}
*/
	}
	else
	{
		usErreur = DEVIO_NO_BD_REFRESH;

	}


return(usErreur);
}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITDecodePDUHistoTRACE()
//
//    DESCRIPTION :
//		traite la reponse histo TRACE
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		USHORT : StatusDevio
//
//----------------------------------------------------------------------------
USHORT WITDecodePDUHistoTRACE(	PDEVIO_SRV_HISTORICAL psSrvHisto,
						PSZ pbyBufferHisto,
						USHORT usLngBufferHisto)

{
	
USHORT  usErreur = DEVIO_OK ; 
USHORT	usStatus = DEVIO_OK ; 
USHORT  usCmp ; 
BOOL  bDebut = FALSE;
WIT_CONTEXT_HISTO sContextHisto;

	usCmp = 0 ; 

	memset(&sContextHisto,0,sizeof(WIT_CONTEXT_HISTO));

	sContextHisto.pszLPDUReceive = DevIOMemAlloc(usLngBufferHisto);

	sContextHisto.hEquipmentHandle = psSrvHisto->hEquipmentHandle;
	sContextHisto.usLenLPDUReceive = 0;

	// Ajout CF 23/03/07 pour sécurité
	if(((pbyBufferHisto[0] == 'T') || (pbyBufferHisto[0] == 't')) &&
			(pbyBufferHisto[5] == CAR_EGAL))
	{
		// on continue
		
		if ((pbyBufferHisto)&&(sContextHisto.pszLPDUReceive))
		{
			// on analyse les caractères reçus
			while((usCmp < usLngBufferHisto ) && (usErreur == DEVIO_OK)) 
			{
				
				// sauvegarde de l'octet
				sContextHisto.pszLPDUReceive[sContextHisto.usLenLPDUReceive] = pbyBufferHisto[usCmp];
				sContextHisto.usLenLPDUReceive++;

				// si separateur de champs et debut Entete
				if((pbyBufferHisto[sContextHisto.usLenLPDUReceive-1] == 
					sDevioIEWit.bySeparator) && 
					(sContextHisto.stEnteteT.bEnteteReq == FALSE))
				{
					// si nb de separateur = 6 cela correspond a la fin de l'entete
					if(sContextHisto.stEnteteT.usNbChpsEntete == WIT_NB_SEP_ENTETE_TRACE)
					{
						// analyser la trame entete reçue
						// et sauvegarde des infos génrales : etat, pas , date plus récent...
						usErreur = AnalyseTrameEnteteTRACE(psSrvHisto, &sContextHisto);

						if(usErreur == DEVIO_OK)
						{
							sContextHisto.stEnteteT.bEnteteReq = TRUE;
							sContextHisto.stEnteteT.ulNbValeur = 0;

							// Demarrer l'historique
							usErreur = DevIOStartHistoricalRecord(psSrvHisto, 
															&sContextHisto.hHistoricalHandle);

							// si pas d'erreur 
							if(usErreur == DEVIO_OK)
							{
								sContextHisto.usLenLPDUReceive = 0;
							
								bDebut = TRUE;
								
								// placer l'etat de la trace (Marche ou Arret)
								usErreur = WITRenseigneEtatT(psSrvHisto,&sContextHisto);

								if(usErreur == DEVIO_OK)
								{
									DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Record State T" );

								}
								else
								{
									DevIOScreenMsg(DEVIO_SCR_RED,"\n Record failure for State T: %s",DevIOStatus2Text(usErreur));
								}

							}

						}
						else
						{
							// erreur
							DevIOScreenMsg(DEVIO_SCR_RED,"\n Error AnalyseTrameEnteteTrace !!!!");
						}
					}
					else
					{
						// on incremente le nb de separateur de l'entete
						sContextHisto.stEnteteT.usNbChpsEntete++;
					}
				}
				// si caract separateur ET Fin entete
				else if((sContextHisto.pszLPDUReceive[sContextHisto.usLenLPDUReceive-1] == sDevioIEWit.bySeparator) &&
					(sContextHisto.stEnteteT.bEnteteReq ))
				{
					// Traiter la valeur reçue
					usErreur = EnregistrerValeurTRACE(psSrvHisto,&sContextHisto, FALSE);

					sContextHisto.stEnteteT.ulNbValeur++;

					if(usErreur == DEVIO_OK)
					{
						
						//c'est un historique mesure au sens de WIT
						sContextHisto.sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
						// envoi de l'enregistrement
						usErreur = DevIOSetHistoricalRecord(sContextHisto.hHistoricalHandle,
															sContextHisto.sRecord );

						sContextHisto.usLenLPDUReceive = 0;					
						
						
					}
					else if (usErreur == DEVIO_NO_BD_REFRESH)
					{
						// Ajout CF 05/02/07 pour les doublons
						// pas d'envoi de l'enregistrement
						sContextHisto.usLenLPDUReceive = 0;	
						DevIOScreenMsg(DEVIO_SCR_RED,"\n Record already exists : %s",DevIOStatus2Text(usErreur));
						
						usErreur = DEVIO_OK; // pour continuer
					}
					else
					{
						DevIOScreenMsg(DEVIO_SCR_RED,"\n Record failure : %s",DevIOStatus2Text(usErreur));
					}
				}
			usCmp ++ ;
			}
			if(usErreur!= DEVIO_OK)
			{
				//WITComError(psContexhisto, usErreur) ;
				//DevIOStateMachineRun(&(psContexhisto->hStateMachine),EVT_RETRY);
			}
			else
			{
				if(bDebut )  // si on a réussi à Demarrer l'historique
				{
					// Traiter la dernière valeur reçue
					usErreur = EnregistrerValeurTRACE(psSrvHisto,&sContextHisto, TRUE);

					if (usErreur != DEVIO_NO_BD_REFRESH)
					{
						//c'est un historique mesure au sens de WIT
						sContextHisto.sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
						// envoi de l'enregistrement
						usErreur = DevIOSetHistoricalRecord(sContextHisto.hHistoricalHandle,
															sContextHisto.sRecord );
					}
					// STOP_HISTO
					DevIOStopHistoricalRecord(sContextHisto.hHistoricalHandle,usErreur);
				}
			}
		}
		else
		{
			usErreur = DEVIO_SYSTEM_ERROR;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Allocation Memory Error, BufferHisto doesn't exist");
		}
	}
	else
	{
		// trame non attendu
		usErreur = DEVIO_FRAMING_ERROR;
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request TRACE= expected");
	}

	if(sContextHisto.pszLPDUReceive)
		DevIOMemFree(sContextHisto.pszLPDUReceive);

return(usErreur);

}

//----------------------------------------------------------------------------
//    FONCTION :
//       EnregistrerValeurJ()
//
//    DESCRIPTION :
//		Enregistre les valeurs et calcul l'horodatage des valeurs
//		envoi l'enregistrement
//		pour les historiques J
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		USHORT : StatusDevio
//
//----------------------------------------------------------------------------
USHORT EnregistrerValeurJ(PDEVIO_SRV_HISTORICAL psSrvHisto,
						  PWIT_CONTEXT_HISTO psContexhisto,
						  BOOL bStoreAll,
						  PDEVIO_EQUIP_WIT pCtxEq)
{
USHORT usErreur = DEVIO_OK;
CHAR	achJourTmp[MAX_PATH];
CHAR	achMoisTmp[MAX_PATH];
CHAR	achAnneeTmp[MAX_PATH];
CHAR	achHeureTmp[MAX_PATH];
CHAR	achMinuteTmp[MAX_PATH];
CHAR	achSecondeTmp[MAX_PATH];
CHAR	achDateHeureTmp[MAX_PATH];
PCHAR	pchDateOri;
USHORT  i,usInd;
USHORT	usIndValue = 0;
USHORT	usCmp = 0;
ULONG   ulTime = 0;
PCHAR	pchRepComplete = NULL;
INT	iTmp = 0;
INT		iNumRessource;
BOOL	bTrouve = FALSE;
//UCHAR   pszRepfileHistoricalJ[MAX_PATH];
//UCHAR   pszRepfileHistoricalJIndex[MAX_PATH];


	USHORT  usLng;
//	FILE	*pFic;
	CHAR	achAdresseTmp[MAX_PATH];

	// init tableau horodatage
	memset(achJourTmp, 0, MAX_PATH);
	memset(achMoisTmp, 0, MAX_PATH);
	memset(achAnneeTmp, 0, MAX_PATH);
	memset(achHeureTmp, 0, MAX_PATH);
	memset(achMinuteTmp, 0, MAX_PATH);
	memset(achSecondeTmp, 0, MAX_PATH);


	// l'adresse bloc 
	// sRecord.aucBlocAddress = J
	strcpy(psContexhisto->sRecord.aucBlocAddress, WIT_ADR_J);
	

	// etat free de devio 
	// on affecte le statut de histo J 
	psContexhisto->sRecord.usFreeState = psContexhisto->stEnteteJ.achStatut[0];

	// Etat Devio
	psContexhisto->sRecord.usState = DEVIO_OK;

	// Numero de ressource en numérique (001 devient 1)
	iNumRessource = atoi(psContexhisto->stEnteteJ.achIDPoint);
		
	
	/////////////
	// horodatage
	/////////////
//sauvegarde du dernier enregistrement
	WITHistoWriteDateInRequest(psSrvHisto,psContexhisto->stEnteteJ.achDate);
	
//sauvegarde du dernier index

	sprintf(pCtxEq->aucIndexJ,"%s",psContexhisto->stEnteteJ.achIndex);
	// forme de la date recuperer du protocole 
	// aaaammjjhhmmss ou aammjjhhmmss
	// il faut la transformer sous forme 
	// aaaa/mm/jj hh:mm:ss ou aa/mm/jj hh:mm:ss
	pchDateOri = psContexhisto->stEnteteJ.achDate;
	if(strlen(pchDateOri) == 14)
	{
		// cas de l'annee sur 4 caracteres
		strncpy(achAnneeTmp,pchDateOri , 4);

		// passe au champs suivant de la date
		for(i=0; i< 4; i++)
			pchDateOri++;

	}
	else if(strlen(pchDateOri) == 12)
	{
		// cas de l'annee sur 2 caracteres
		strncpy(achAnneeTmp,pchDateOri , 2);

		// passe au champs suivant de la date
		for(i=0; i< 2; i++)
			pchDateOri++;

	}
	else
	{
		// erreur 
		usErreur = DEVIO_BAD_PARAMETERS;
	}
	if(usErreur == DEVIO_OK)
	{
		// le champs mois sur 2 caracteres
		strncpy(achMoisTmp,pchDateOri , 2);
		// passe au champs suivant de la date
		for(i=0; i< 2; i++)
			pchDateOri++;
		// le champs jours sur 2 caracteres
		strncpy(achJourTmp,pchDateOri, 2);
		// passe au champs suivant de la date
		for(i=0; i< 2; i++)
			pchDateOri++;
		// le champs heure sur 2 caracteres
		strncpy(achHeureTmp,pchDateOri, 2);
		// passe au champs suivant de la date
		for(i=0; i< 2; i++)
			pchDateOri++;
		// le champs minute sur 2 caracteres
		strncpy(achMinuteTmp,pchDateOri, 2);
		// passe au champs suivant de la date
		for(i=0; i< 2; i++)
			pchDateOri++;
		// le champs seconde sur 2 caracteres
		strncpy(achSecondeTmp,pchDateOri, 2);

		// il faut convertir la date heure en seconde depuis le 1/01/70
		sprintf(achDateHeureTmp,"%s/%s/%s %s:%s:%s"
										,achJourTmp
										,achMoisTmp
										,achAnneeTmp
										,achHeureTmp
										,achMinuteTmp
										,achSecondeTmp);

		HoroDateSecondes(achDateHeureTmp, &ulTime);

		psContexhisto->sRecord.sTime.ulTimeT = ulTime;

		if(psContexhisto->sRecord.sTime.ulTimeT == 0)
		{
			usErreur = DEVIO_BAD_PARAMETERS;
		}
		
	}
	// Ms
	psContexhisto->sRecord.sTime.usMs = 0;



	// l'adresse donnee
	// sRecord.aucDataAddress = adresse du champ/N°Ressource (ex: adresse du champ =VALEUR)
	// N°Ressource = psContexhisto->stEnteteJ.achIDPoint


	if(usErreur == DEVIO_OK)
	{
		// Statut code
		sprintf(achAdresseTmp,"%s%c%d", WIT_ADR_STATUT_J,CAR_SLASH,iNumRessource );
		if(WITRechercheAdrDonneesHisto(psSrvHisto,achAdresseTmp,&usInd))
		{
			// l'adresse donnee
			strcpy(psContexhisto->sRecord.aucDataAddress, achAdresseTmp);
			
			// le type
			psContexhisto->sRecord.usObjectType = psSrvHisto->sObject[usInd].usType ;

			//suivant le type sauvegarder la valeur
		
			if (psSrvHisto->sObject[usInd].usType != DEVIO_DATA_BOOL)
			{
				// sauvegarder la valeur du Statut code
				psContexhisto->sRecord.sValue.c = psContexhisto->stEnteteJ.achStatut[0];
				
			}
			else
			{
				psContexhisto->sRecord.sValue.b = WITRenseigneStatutCodeJ(psContexhisto->stEnteteJ.achStatut[0]);
				
			}
			//c'est un historique alarme au sens de WIT
			psContexhisto->sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;

			// envoi de l'enregistrement
			usErreur = DevIOSetHistoricalRecord(psContexhisto->hHistoricalHandle,
											psContexhisto->sRecord );

		}
		//RAZ
		achAdresseTmp[0]=0;
	}

//JR ajout des alarmes seuils Min 
	if(usErreur == DEVIO_OK)
	{
		// Statut code
		sprintf(achAdresseTmp,"%s%c%d", WIT_ADR_RESSOURCE_AL_SEUIL_BAS,CAR_SLASH,iNumRessource );
		if(WITRechercheAdrDonneesHisto(psSrvHisto,achAdresseTmp,&usInd))
		{
			// l'adresse donnee
			strcpy(psContexhisto->sRecord.aucDataAddress, achAdresseTmp);
			
			// le type
			psContexhisto->sRecord.usObjectType = psSrvHisto->sObject[usInd].usType ;

			//suivant le type sauvegarder la valeur

			if(psContexhisto->stEnteteJ.achStatut[0] == '-')
				psContexhisto->sRecord.sValue.b = TRUE;
			else
				psContexhisto->sRecord.sValue.b = WITRenseigneMinValueStatutCodeJ(psContexhisto->stEnteteJ.achStatut[0],psContexhisto->stEnteteJ.achValeur,psContexhisto->stEnteteJ.achAttribut);

			//c'est un historique alarme au sens de WIT
			psContexhisto->sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;

			if(	(psContexhisto->stEnteteJ.achStatut[0] != '+')&&
				(WITRenseigneMaxValueStatutCodeJ(psContexhisto->stEnteteJ.achStatut[0],psContexhisto->stEnteteJ.achValeur,psContexhisto->stEnteteJ.achAttribut) != TRUE)) //DDM3484 sur seuil haut on envoi pas de RAN du seuil BAS
			{				
				// envoi de l'enregistrement
				usErreur = DevIOSetHistoricalRecord(psContexhisto->hHistoricalHandle,
											psContexhisto->sRecord );
			}

		}
		//RAZ
		achAdresseTmp[0]=0;
	}
//JR ajout des alarmes seuils Max 
	if(usErreur == DEVIO_OK)
	{
		// Statut code
		sprintf(achAdresseTmp,"%s%c%d", WIT_ADR_RESSOURCE_AL_SEUIL_HAUT,CAR_SLASH,iNumRessource );
		if(WITRechercheAdrDonneesHisto(psSrvHisto,achAdresseTmp,&usInd))
		{
			// l'adresse donnee
			strcpy(psContexhisto->sRecord.aucDataAddress, achAdresseTmp);
			
			// le type
			psContexhisto->sRecord.usObjectType = psSrvHisto->sObject[usInd].usType ;

			//suivant le type sauvegarder la valeur

			if(psContexhisto->stEnteteJ.achStatut[0] == '+')
				psContexhisto->sRecord.sValue.b = TRUE;
			else
				psContexhisto->sRecord.sValue.b = WITRenseigneMaxValueStatutCodeJ(psContexhisto->stEnteteJ.achStatut[0],psContexhisto->stEnteteJ.achValeur,psContexhisto->stEnteteJ.achAttribut);

			//c'est un historique alarme au sens de WIT
			psContexhisto->sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;

			// envoi de l'enregistrement
			if(	(psContexhisto->stEnteteJ.achStatut[0] != '-')&&
				(WITRenseigneMinValueStatutCodeJ(psContexhisto->stEnteteJ.achStatut[0],psContexhisto->stEnteteJ.achValeur,psContexhisto->stEnteteJ.achAttribut) != TRUE))//DDM3484 sur seuil BAS on envoi pas de RAN du seuil haut
			{	
				usErreur = DevIOSetHistoricalRecord(psContexhisto->hHistoricalHandle,
											psContexhisto->sRecord );
			}

		}
		//RAZ
		achAdresseTmp[0]=0;
	}

	if(usErreur == DEVIO_OK)
	{
		// Valeur
		sprintf(achAdresseTmp,"%s%c%d", WIT_ADR_VALEUR_J,CAR_SLASH,iNumRessource );

		if(WITRechercheAdrDonneesHisto(psSrvHisto,achAdresseTmp,&usInd))
		{
			// l'adresse donnee
			strcpy(psContexhisto->sRecord.aucDataAddress, achAdresseTmp);
			
			// le type
			psContexhisto->sRecord.usObjectType = psSrvHisto->sObject[usInd].usType ;
			
			usLng = (USHORT)(strlen(psContexhisto->stEnteteJ.achValeur )+1);
			
			//suivant le type sauvegarder la valeur
			if (psSrvHisto->sObject[usInd].usType == DEVIO_DATA_ARRAY)
			{
				psContexhisto->sRecord.sValue.sBuffer.pvData = (PCHAR)DevIOMemAlloc((ULONG)((usLng*sizeof(CHAR))+100));
				psContexhisto->sRecord.sValue.sBuffer.usLength = usLng;
				psContexhisto->sRecord.sValue.sBuffer.usLengthMax = psSrvHisto->sObject[usInd].sValue.sBuffer.usLengthMax ;
				psContexhisto->sRecord.sValue.sBuffer.usObjectType = psSrvHisto->sObject[usInd].sValue.sBuffer.usObjectType;
			}
			usErreur = WITExtraitValeurNumerique(psContexhisto->stEnteteJ.achValeur,psSrvHisto->sObject[usInd].usType,&(psContexhisto->sRecord.sValue));
			

			if(usErreur == DEVIO_OK)
			{
				//c'est un historique alarme au sens de WIT
				psContexhisto->sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;

				// envoi de l'enregistrement
				usErreur = DevIOSetHistoricalRecord(psContexhisto->hHistoricalHandle,
											psContexhisto->sRecord );
			}
			else
			{
				psSrvHisto->sObject[usInd].usState = usErreur;
			}
			//RAZ
			if( (psContexhisto->sRecord.sValue.sBuffer.pvData)&&
				(psSrvHisto->sObject[usInd].usType == DEVIO_DATA_ARRAY) )	
			{
				DevIOMemFree(psContexhisto->sRecord.sValue.sBuffer.pvData);
			}

		}
		//RAZ
		achAdresseTmp[0]=0;
	}

	
return(usErreur);
}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITDecodePDUHistoJ()
//
//    DESCRIPTION :
//		traite la reponse histo T
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		USHORT : StatusDevio
//
//----------------------------------------------------------------------------
USHORT WITDecodePDUHistoJ(	PDEVIO_SRV_HISTORICAL psSrvHisto,
						PSZ pbyBufferHisto,
						USHORT usLngBufferHisto,PDEVIO_EQUIP_WIT pCtxEq)

{
USHORT usErreur = DEVIO_OK;
USHORT	usStatus = DEVIO_OK ; 
USHORT  usCmp,i ; 
WIT_CONTEXT_HISTO sContextHisto;
USHORT	usNbChamps = 0;
BOOL	bEnregistrement = FALSE;
BOOL	bDebut = TRUE;
BOOL	bDernierChamps = FALSE;
USHORT	usIndTmp = 0;
PCHAR	pchReqATraiter;

	usCmp = 0 ; 

	memset(&sContextHisto,0,sizeof(WIT_CONTEXT_HISTO));

	sContextHisto.pszLPDUReceive = DevIOMemAlloc(usLngBufferHisto);

	sContextHisto.hEquipmentHandle = psSrvHisto->hEquipmentHandle;
	sContextHisto.usLenLPDUReceive = 0;

	// Ajout CF 23/03/07 pour sécurité
	if((pbyBufferHisto[0] == 'J') || (pbyBufferHisto[0] == 'j')) 
	{
		// on continue

		if ((pbyBufferHisto)&&(sContextHisto.pszLPDUReceive))
		{
			
			// retirer la tete de la req (J=Separateur)
			pchReqATraiter = pbyBufferHisto;
			for(i=0;i<3;i++)
			{
				pchReqATraiter++;
			}

			
			// on analyse les caractères reçus
			while((usCmp < usLngBufferHisto-3 ) && (usErreur == DEVIO_OK)) 
			{
				// sauvegarde de l'octet
				sContextHisto.pszLPDUReceive[sContextHisto.usLenLPDUReceive] = pchReqATraiter[usCmp];

				// si separateur de champs et debut Entete
				if(pchReqATraiter[usCmp] == sDevioIEWit.bySeparator)
				{
					// si fin d'un enregistrment
					if(usNbChamps == 9)
					{
						bDernierChamps = TRUE;
						// on repart au debut d'un enregistrement
						usNbChamps = 0;

						// on place le drapeau "enregistrement a faire"
						bEnregistrement = TRUE;
					}
					else
					{
						// on passe au champs suivant
						usNbChamps++;

						if(usNbChamps == 9)
						{
							bDernierChamps = TRUE;
						}
					}
					usIndTmp = 0;
				}
				else
				{
					// suivant le champs a traiter
					switch(usNbChamps)
					{
					case 0:
						// si on a reçu un enregistrement complet 
						if(bEnregistrement)
						{
							// si debut -> Start histo
							if(bDebut)
							{
								// Demarrer l'historique
								usErreur = DevIOStartHistoricalRecord(psSrvHisto, 
															&sContextHisto.hHistoricalHandle);

								bDebut = FALSE;
							}
							// si pas d'erreur 
							if(usErreur == DEVIO_OK)
							{
								// Enregistrer dans sRecord et envoi de l'enregistrement par SetHistorical
								usErreur = EnregistrerValeurJ(psSrvHisto,&sContextHisto,FALSE,pCtxEq);

								sContextHisto.usLenLPDUReceive = 0;

								if(usErreur == DEVIO_OK)
								{
									// Memset a zero de chaque tableau d'enreg
									// achIndex, achDate .......etc
									memset(sContextHisto.stEnteteJ.achIndex, 0, LEN_INDEX_J);
									memset(sContextHisto.stEnteteJ.achAttribut , 0, LEN_ATTRIBUT_J);
									memset(sContextHisto.stEnteteJ.achDate , 0, LEN_DATE_J);
									memset(sContextHisto.stEnteteJ.achIDPoint , 0, LEN_POINTID_J);
									memset(sContextHisto.stEnteteJ.achIDSite , 0, LEN_SITEID_J);
									memset(sContextHisto.stEnteteJ.achInfo , 0, LEN_INFO_J);
									memset(sContextHisto.stEnteteJ.achNomPoint , 0, LEN_NOMPOINT_J);
									memset(sContextHisto.stEnteteJ.achNomSite , 0, LEN_NOMSITE_J);
									memset(sContextHisto.stEnteteJ.achStatut , 0, LEN_STATUT_J);
									memset(sContextHisto.stEnteteJ.achValeur , 0, LEN_VALEUR_J);
								}

								bEnregistrement = FALSE;
								
								bDernierChamps = FALSE;
							}

						}
						// securite
						if(usIndTmp < LEN_INDEX_J)
						{
							// Sauvegarde caracteres du champs index
							sContextHisto.stEnteteJ.achIndex[usIndTmp] = 
								pchReqATraiter[usCmp];
						}
						break;
					case 1:
						// securite
						if(usIndTmp < LEN_DATE_J)
						{
							// Sauvegarde caracteres du champs date
							sContextHisto.stEnteteJ.achDate[usIndTmp] = 
								pchReqATraiter[usCmp];
						}

						break;
					case 2:
						// securite
						if(usIndTmp < LEN_SITEID_J)
						{
							// Sauvegarde caracteres du champs ID Site
							sContextHisto.stEnteteJ.achIDSite[usIndTmp] = 
								pchReqATraiter[usCmp];
						}
						break;
					case 3:
						// securite
						if(usIndTmp < LEN_NOMSITE_J)
						{
							// Sauvegarde caracteres du champs  Nom Site
							sContextHisto.stEnteteJ.achNomSite[usIndTmp] = 
								pchReqATraiter[usCmp];
						}
						break;
					case 4:
						// securite
						if(usIndTmp < LEN_POINTID_J)
						{
							// Sauvegarde caracteres du champs ID Point
							sContextHisto.stEnteteJ.achIDPoint[usIndTmp] = 
								pchReqATraiter[usCmp];
						}
						break;
					case 5:
						// securite
						if(usIndTmp < LEN_NOMPOINT_J)
						{
							// Sauvegarde caracteres du champs Nom point
							sContextHisto.stEnteteJ.achNomPoint[usIndTmp] = 
								pchReqATraiter[usCmp];
						}
						break;
					case 6:
						// securite
						if(usIndTmp < LEN_STATUT_J)
						{
							// Sauvegarde caracteres du champs Statut
							sContextHisto.stEnteteJ.achStatut[usIndTmp] = 
								pchReqATraiter[usCmp];
						}
						break;
					case 7:
						// securite
						if(usIndTmp < LEN_VALEUR_J)
						{
							// Sauvegarde caracteres du champs Valeur
							sContextHisto.stEnteteJ.achValeur[usIndTmp] = 
								pchReqATraiter[usCmp];
						}
						break;
					case 8:
						// securite
						if(usIndTmp < LEN_ATTRIBUT_J)
						{
							// Sauvegarde caracteres du champs Attribut
							sContextHisto.stEnteteJ.achAttribut[usIndTmp] = 
								pchReqATraiter[usCmp];
						}
						break;
					case 9:
						// securite
						if(usIndTmp < LEN_INFO_J)
						{
							// Sauvegarde caracteres du champs ID Site
							sContextHisto.stEnteteJ.achInfo[usIndTmp] = 
								pchReqATraiter[usCmp];
						}
						bDernierChamps = TRUE;
						break;
					}


					usIndTmp++;
				}
				usCmp ++;
				sContextHisto.usLenLPDUReceive++;


			}

			// pour traiter dernier enreg
			// si on a reçu un enregistrement complet 
			if(bDernierChamps)
			{
				// si debut -> Start histo
				if(bDebut) // ??CF?? Cas d'un J avec un seul enregistrement ???
				{
					// Demarrer l'historique
					usErreur = DevIOStartHistoricalRecord(psSrvHisto, 
												&sContextHisto.hHistoricalHandle);
				}
				// Enregistrer dans sRecord et envoi de l'enregistrement par SetHistorical
				usErreur = EnregistrerValeurJ(psSrvHisto,&sContextHisto,bDernierChamps,pCtxEq);

				bEnregistrement = FALSE;
				
				bDernierChamps = FALSE;

			}

			if(sContextHisto.hHistoricalHandle) // si on a réussi à Demarrer l'historique			
				DevIOStopHistoricalRecord(sContextHisto.hHistoricalHandle,usErreur);// STOP_HISTO
		}
		else
		{
			usErreur = DEVIO_SYSTEM_ERROR;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Allocation Memory Error, BufferHisto doesn't exist");
		}
	}
	else
	{
		// trame non attendu
		usErreur = DEVIO_FRAMING_ERROR;
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request J= expected");
	}

	if(sContextHisto.pszLPDUReceive)
		DevIOMemFree(sContextHisto.pszLPDUReceive);

return(usErreur);

}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITDecodePDUHistoEVEN()
//
//    DESCRIPTION :
//		traite la reponse histo EVEN
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		USHORT : StatusDevio
//
//----------------------------------------------------------------------------
USHORT WITDecodePDUHistoEVEN(	PDEVIO_SRV_HISTORICAL psSrvHisto,
								PWIT_FIELD_RECEIVE psChamps,
								USHORT usNbChamps)
{
	USHORT usErreur = DEVIO_OK;
	HANDLE hHistoricalHandle = 0;
	_DEVIO_HISTO_RECORD sRecord;
	INT iNumRessource;
	CHAR achAdresseTmp[MAX_PATH];
	USHORT usInd;
	CHAR achDateHeureTmp[MAX_PATH];

	if ( _stricmp(psChamps[0].acField, WIT_ADR_EVEN_REPONSE) != 0 )
	{
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request %s expected", WIT_ADR_EVEN_REPONSE);
		return DEVIO_FRAMING_ERROR;
	}

	if ( usNbChamps <= WIT_ADR_EVEN_REPONSE_VAR )
	{
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Request %s incomplete", WIT_ADR_EVEN_REPONSE);
		return DEVIO_FRAMING_ERROR;
	}

	usErreur = DevIOStartHistoricalRecord(psSrvHisto, &hHistoricalHandle);

	if ( usErreur == DEVIO_OK )
	{
		memset( &sRecord, 0, sizeof(sRecord) );


		//DDM 3352 ancienne AD/AC equipement decouvert avec J
		if(strncmp(psSrvHisto->sHistorical.aucDirFileEquipment,WIT_ADR_J,strlen(WIT_ADR_J))==0)
			strcpy(sRecord.aucBlocAddress, WIT_ADR_J);
		else
			strcpy(sRecord.aucBlocAddress, WIT_ADR_EVEN);

		sprintf(achDateHeureTmp,"%s",
				psChamps[WIT_ADR_EVEN_REPONSE_DATE].acField);
		HoroDateSecondes(achDateHeureTmp, &sRecord.sTime.ulTimeT);

		iNumRessource = atoi( psChamps[WIT_ADR_EVEN_REPONSE_RES].acField );
	}

	if ( usErreur == DEVIO_OK )
	{
		sprintf(achAdresseTmp, "%s%c%d", WIT_ADR_STATUT_J, CAR_SLASH, iNumRessource);
		if ( WITRechercheAdrDonneesHisto(psSrvHisto, achAdresseTmp, &usInd) )
		{
			strcpy(sRecord.aucDataAddress, achAdresseTmp);
			sRecord.usObjectType = psSrvHisto->sObject[usInd].usType;

			if ( sRecord.usObjectType == DEVIO_DATA_BOOL )
			{
				if ( psChamps[WIT_ADR_EVEN_REPONSE_CODE].acField[0] == 'A' ||
						psChamps[WIT_ADR_EVEN_REPONSE_CODE].acField[0] == 'P' )
					sRecord.sValue.b = TRUE;
				else
					sRecord.sValue.b = FALSE;
			}
			else
			{
				sRecord.sValue.c = psChamps[WIT_ADR_EVEN_REPONSE_CODE].acField[0];
			}
			//c'est un historique mesure au sens de WIT
			sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;

			usErreur = DevIOSetHistoricalRecord(hHistoricalHandle, sRecord);
		}
	}

	if ( usErreur == DEVIO_OK )
	{
		sprintf(achAdresseTmp, "%s%c%d", WIT_ADR_VALEUR_J, CAR_SLASH, iNumRessource);
		if ( WITRechercheAdrDonneesHisto(psSrvHisto, achAdresseTmp, &usInd) )
		{
			strcpy(sRecord.aucDataAddress, achAdresseTmp);
			sRecord.usObjectType = psSrvHisto->sObject[usInd].usType;

			if ( sRecord.usObjectType == DEVIO_DATA_ARRAY )
			{
				sRecord.sValue.sBuffer.usLengthMax = psSrvHisto->sObject[usInd].sValue.sBuffer.usLengthMax;
				sRecord.sValue.sBuffer.usObjectType = psSrvHisto->sObject[usInd].sValue.sBuffer.usObjectType;
				sRecord.sValue.sBuffer.pvData = DevIOMemAlloc( sRecord.sValue.sBuffer.usLengthMax );
			}

			usErreur = WITExtraitValeurNumerique(
				psChamps[WIT_ADR_EVEN_REPONSE_VAR].acField,
				sRecord.usObjectType,
				&sRecord.sValue );

			if ( usErreur == DEVIO_OK )
			{
				//c'est un historique mesure au sens de WIT
				sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;

				
				usErreur = DevIOSetHistoricalRecord(hHistoricalHandle, sRecord);
			}

			if ( sRecord.usObjectType == DEVIO_DATA_ARRAY )
			{
				DevIOMemFree( sRecord.sValue.sBuffer.pvData );
			}
		}
	}

	if ( usErreur == DEVIO_OK )
	{
		sprintf(achAdresseTmp, "%s%c%d", WIT_ADR_AL_VALEUR_MIN_J, CAR_SLASH, iNumRessource);
		if ( WITRechercheAdrDonneesHisto(psSrvHisto, achAdresseTmp, &usInd) )
		{
			strcpy(sRecord.aucDataAddress, achAdresseTmp);
			sRecord.usObjectType = psSrvHisto->sObject[usInd].usType;

			if ( sRecord.usObjectType == DEVIO_DATA_BOOL )
			{
				if ( psChamps[WIT_ADR_EVEN_REPONSE_CODE].acField[0] == '-' )
					sRecord.sValue.b = TRUE;
				else
					sRecord.sValue.b = FALSE;
			}
			else
			{
				sRecord.sValue.c = psChamps[WIT_ADR_EVEN_REPONSE_CODE].acField[0];
			}
			//c'est un historique mesure au sens de WIT
			sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;

			usErreur = DevIOSetHistoricalRecord(hHistoricalHandle, sRecord);
		}
	}

	if ( usErreur == DEVIO_OK )
	{
		sprintf(achAdresseTmp, "%s%c%d", WIT_ADR_AL_VALEUR_MAX_J, CAR_SLASH, iNumRessource);
		if ( WITRechercheAdrDonneesHisto(psSrvHisto, achAdresseTmp, &usInd) )
		{
			strcpy(sRecord.aucDataAddress, achAdresseTmp);
			sRecord.usObjectType = psSrvHisto->sObject[usInd].usType;

			if ( sRecord.usObjectType == DEVIO_DATA_BOOL )
			{
				if ( psChamps[WIT_ADR_EVEN_REPONSE_CODE].acField[0] == '+' )
					sRecord.sValue.b = TRUE;
				else
					sRecord.sValue.b = FALSE;
			}
			else
			{
				sRecord.sValue.c = psChamps[WIT_ADR_EVEN_REPONSE_CODE].acField[0];
			}
			//c'est un historique mesure au sens de WIT
			sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;

			usErreur = DevIOSetHistoricalRecord(hHistoricalHandle, sRecord);
		}
	}

	if ( hHistoricalHandle )
		DevIOStopHistoricalRecord(hHistoricalHandle, usErreur);

	return usErreur;
}

//----------------------------------------------------------------------------
//    FONCTION :
//       SauvegardeValeurT()
//
//    DESCRIPTION :
//		Sauvegarde des échantillons pour restitution dans l'ordre
//		du plus ancien au plus récent (idem TRACE)
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		USHORT : StatusDevio
//
//----------------------------------------------------------------------------


USHORT SauvegardeValeurT(PWIT_CONTEXT_HISTO psContexhisto, PWIT_SAVE_HISTORICAL_RECORD psHistoricalSave)
{
USHORT  usErreur = DEVIO_OK;

	// affecte l'enreg
	memcpy(&psHistoricalSave->sRecord[psHistoricalSave->usNumberOfRecords], 
								&psContexhisto->sRecord,	sizeof(_DEVIO_HISTO_RECORD));

	psHistoricalSave->usNumberOfRecords++;
	
	
return(usErreur);
}

//----------------------------------------------------------------------------
//    FONCTION :
//       EnvoiValeurT()
//
//    DESCRIPTION :
//		Restitution des échantillons dans l'ordre
//		du plus ancien au plus récent (idem TRACE)
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		USHORT : StatusDevio
//
//----------------------------------------------------------------------------


USHORT EnvoiValeurT(PWIT_CONTEXT_HISTO psContexhisto, PWIT_SAVE_HISTORICAL_RECORD psHistoricalSave,PDEVIO_SRV_HISTORICAL psSrvHisto)
{
USHORT  usErreur = DEVIO_OK;
USHORT  i ; 

	// envoi des enregistrements au serveur Devio 
	// Boucle
	for(i=0;i<psHistoricalSave->usNumberOfRecords;i++)
	{
		//c'est un historique mesure au sens de WIT
		psHistoricalSave->sRecord[psHistoricalSave->usNumberOfRecords-1-i].usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
		// on envoie les enregistrements/échantillons 
		usErreur = DevIOSetHistoricalRecord(psContexhisto->hHistoricalHandle,
													psHistoricalSave->sRecord[psHistoricalSave->usNumberOfRecords-1-i] );

		WITHistoWriteDateUltimeInRequest(psSrvHisto,psHistoricalSave->sRecord[psHistoricalSave->usNumberOfRecords-1-i].sTime.ulTimeT);
	}



return(usErreur);
}

//----------------------------------------------------------------------------
//    FONCTION :
//       AnalyseTrameEnteteT()
//
//    DESCRIPTION :
//		Analyse et sauvegarde les infos de l'entête de la Requete T
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		USHORT : StatusDevio
//
//----------------------------------------------------------------------------
USHORT AnalyseTrameEnteteT(PDEVIO_SRV_HISTORICAL pReqHisto, PWIT_CONTEXT_HISTO psContexhisto,BOOL bSaveTime)

{
USHORT usErreur = DEVIO_BAD_CONFIG;
USHORT usIndChamps,i,y;
BYTE	abyTmp[MAX_PATH];
BYTE	abyValeur[MAX_PATH];
CHAR	achJourTmp[MAX_PATH];
CHAR	achMoisTmp[MAX_PATH];
CHAR	achAnneeTmp[MAX_PATH];
CHAR	achHeureTmp[MAX_PATH];
CHAR	achMinuteTmp[MAX_PATH];
CHAR	achSecondeTmp[MAX_PATH];
CHAR	achDateHeureTmp[MAX_PATH];
CHAR	achTempsPlusRecent[MAX_PATH];
ULONG   ulTime = 0;
//UCHAR   pszRepfileHistoricalT[MAX_PATH];
//FILE	*pFic;
//INT		iAdresse;

	memset(abyTmp,0,MAX_PATH);

	// pour tous les caract de l'entete
	usIndChamps = 0;
	y =0;
	for(i=0; i<psContexhisto->usLenLPDUReceive+1 ; i++)
	{
		// si separateur 
		if(psContexhisto->pszLPDUReceive[i] == sDevioIEWit.bySeparator)
		{
			usIndChamps++;
			y=0;
			strcpy(abyValeur,abyTmp);
			memset(abyTmp,0,MAX_PATH);
		}
		else
		{
			// suivant l indice du champs a traiter
			switch(usIndChamps)
			{
			case 0:
				// on ne fait rien champ "T=" 
				break;
			case 1:
				// on recupere le numero de la trace
				abyTmp[y] = psContexhisto->pszLPDUReceive[i];
				break;
			case 2:
				// si premier passage
				if(y==0)
				{
					int iNumRessource;
					int iNumRessourceInReq;
					// on sauvegarde le numero de la trace
					strcpy(psContexhisto->stEnteteT.aucAddress,abyValeur);
					iNumRessource = atoi(psContexhisto->stEnteteT.aucAddress);
					WITExtractNumRess(pReqHisto->sHistorical.aucDirFileEquipment,"T/",&iNumRessourceInReq);
					if(iNumRessourceInReq != iNumRessource)
					{
						if((iNumRessourceInReq % 100) == iNumRessource)
						{
							sprintf(psContexhisto->stEnteteT.aucAddress,"%d",iNumRessourceInReq);
						}
					}
				}
				// on recupere le type
				abyTmp[y] = psContexhisto->pszLPDUReceive[i];
				break;
			case 3:
				// si premier passage
				if(y==0)
				{
					// on sauvegarde le type
					psContexhisto->stEnteteT.usTypeorNbPas = atoi(abyValeur);
				}
				// on recupere l'etat
				abyTmp[y] = psContexhisto->pszLPDUReceive[i];
				break;
			case 4:
				// si premier passage
				if(y==0)
				{
					// on sauvegarde l'etat
					psContexhisto->stEnteteT.cEtatTrace = abyValeur[y];
				}
				// on recupere la freq d'echantillonage
				abyTmp[y] = psContexhisto->pszLPDUReceive[i];
				break;
			case 5:
				// si premier passage
				if(y==0)
				{
					// on sauvegarde la freq d'echantillonage
					psContexhisto->stEnteteT.ulPas = atol(abyValeur);
				}
				// on recupere la date d'echantillonage la plus recente
				abyTmp[y] = psContexhisto->pszLPDUReceive[i];
				break;
			case 6:
				// si premier passage
				if(y==0)
				{
					// on sauvegarde temporairement 
					// le jour d'echantillonage la plus recente
					strcpy(achJourTmp,abyValeur);
				}
				// on recupere le mois d'echantillonage la plus recente
				abyTmp[y] = psContexhisto->pszLPDUReceive[i];
				break;
			case 7:
				// si premier passage
				if(y==0)
				{
					// on sauvegarde temporairement 
					// le mois d'echantillonage la plus recente
					strcpy(achMoisTmp,abyValeur);
				}
				// on recupere l'annee d'echantillonage la plus recente
				abyTmp[y] = psContexhisto->pszLPDUReceive[i];
				break;
			case 8:
				// si premier passage
				if(y==0)
				{
					// on sauvegarde temporairement 
					// l'annee d'echantillonage la plus recente
					strcpy(achAnneeTmp,abyValeur);
				}
				// on recupere l'heure d'echantillonage la plus recente
				abyTmp[y] = psContexhisto->pszLPDUReceive[i];
				break;
			case 9:
				// si premier passage
				if(y==0)
				{
					// on sauvegarde temporairement 
					// l heure d'echantillonage la plus recente
					strcpy(achHeureTmp,abyValeur);
				}
				// on recupere les minutes d'echantillonage la plus recente
				abyTmp[y] = psContexhisto->pszLPDUReceive[i];
				break;
			case 10:
				// si premier passage
				if(y==0)
				{
					// on sauvegarde temporairement 
					// les minutes d'echantillonage la plus recente
					strcpy(achMinuteTmp,abyValeur);
				}
				// on recupere les seconde d'echantillonage la plus recente
				abyTmp[y] = psContexhisto->pszLPDUReceive[i];
				break;

			case 11:
				// si premier passage
				if(y==0)
				{
					// on sauvegarde temporairement 
					// les secondes d'echantillonage la plus recente
					strcpy(achSecondeTmp,abyValeur);

					// on sauvegarde la date heure du plus récent
					sprintf(achTempsPlusRecent,"%s%s%s%s%s%s"
													,achAnneeTmp  // format aaaa 
													,achMoisTmp
													,achJourTmp
													,achHeureTmp
													,achMinuteTmp
													,achSecondeTmp);

					// sauvegarde de la date
					strcpy(psContexhisto->stEnteteT.achTempsPlusRecent,achTempsPlusRecent);
					if(bSaveTime)
						WITHistoWriteDateInRequest(pReqHisto,psContexhisto->stEnteteT.achTempsPlusRecent);
					//usErreur = WITHistoSaveContext(pReqHisto, WIT_HISTO_INFO_DATET, psContexhisto);
/*					iAdresse = atoi(psContexhisto->stEnteteT.aucAddress);
					// Modif CF 27/09/07 Les fichiers sont sous le rep de la base
					sprintf(pszRepfileHistoricalT,
							"%s\\%s_%ld_%d.txt", 
							pszRepDataBase, 
							WIT_FILE_SAVE_DATE_T,
							psContexhisto->hEquipmentHandle,
							iAdresse);
	
					pFic = fopen(pszRepfileHistoricalT, "w");
					if(pFic)
					{
						fprintf(pFic,"%s",achTempsPlusRecent);
						fclose(pFic);
					}

*/					
					
					// il faut convertir la date heure en seconde depuis le 1/01/70
					sprintf(achDateHeureTmp,"%s/%s/%s %s:%s:%s"
													,achJourTmp
													,achMoisTmp
													,achAnneeTmp
													,achHeureTmp
													,achMinuteTmp
													,achSecondeTmp);

					HoroDateSecondes(achDateHeureTmp, &ulTime);

					psContexhisto->stEnteteT.ulTempsPlusRecent = ulTime;

					if(psContexhisto->stEnteteT.ulTempsPlusRecent > 0)
					{
						usErreur = DEVIO_OK;
					}
				}
				break;
			}
			y++;
		}
	}

return(usErreur);
}


//----------------------------------------------------------------------------
//    FONCTION :
//       EnregistrerValeurT()
//
//    DESCRIPTION :
//		Enregistre les valeurs et calcul l'horodatage des valeurs
//		pour les historiques T
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		USHORT : StatusDevio
//EnregistrerValeurT
//----------------------------------------------------------------------------
USHORT EnregistrerValeurT(PDEVIO_SRV_HISTORICAL psSrvHisto,
						  PWIT_CONTEXT_HISTO psContexhisto,
						  BOOL bStoreAll)
{
USHORT usErreur = DEVIO_OK;
BYTE	abyTmp[MAX_PATH];
CHAR	achJourTmp[MAX_PATH];
CHAR	achMoisTmp[MAX_PATH];
CHAR	achAnneeTmp[MAX_PATH];
CHAR	achHeureTmp[MAX_PATH];
CHAR	achMinuteTmp[MAX_PATH];
CHAR	achSecondeTmp[MAX_PATH];
CHAR	achDateHeureTmp[MAX_PATH];
CHAR	achValueOri[MAX_PATH];
CHAR	achDateOri[MAX_PATH];
PCHAR	pchDateOri;
USHORT  i,usInd;
USHORT	usIndValue = 0,usLenTmp;
USHORT	usCmp = 0;
ULONG   ulTime = 0;
PCHAR	pchRepComplete = NULL;
INT	iTmp = 0;
INT		iAdresse;
DOUBLE	dValeurTmp;
BOOL	bTrouve = FALSE;
//UCHAR   pszRepfileHistoricalTulTime[MAX_PATH];
FILE	*pFic = NULL;
ULONG	ulTimeTLastDate=0;
BOOL	bStoreRecord = FALSE;
//CHAR	pszIndexDate[LEN_DATE_J];

	// init tableau horodatage
	memset(achJourTmp, 0, MAX_PATH);
	memset(achMoisTmp, 0, MAX_PATH);
	memset(achAnneeTmp, 0, MAX_PATH);
	memset(achHeureTmp, 0, MAX_PATH);
	memset(achMinuteTmp, 0, MAX_PATH);
	memset(achSecondeTmp, 0, MAX_PATH);

		
	memset(abyTmp,0,MAX_PATH);

	iAdresse = atoi(psContexhisto->stEnteteT.aucAddress);




	// Ajout CF 05/03/07 pour supprimer les doublons (valeurs déjà remontées)
/*	sprintf(pszRepfileHistoricalTulTime,
			"%s\\%s_%ld_%d.txt", 
			pszRepDataBase, 
			WIT_FILE_SAVE_DATE_T_ULTIME,
			psContexhisto->hEquipmentHandle,
			iAdresse);
*/	
	if (bStoreAll)
	{
		usLenTmp = psContexhisto->usLenLPDUReceive; // pas de caractère séparateur à la fin

	}
	else
	{		
		usLenTmp = psContexhisto->usLenLPDUReceive - 1; // caractère séparateur à la fin

	}

	memcpy(abyTmp,
			psContexhisto->pszLPDUReceive,
			usLenTmp);
	
	
	if (psContexhisto->stEnteteT.ulPas != 0)
	{	
		// Trace non événementielle
		// pszLPDUReceive contient x...xxx , la valeur de chaque pas

		// remplacer la virgule par un point pour etre correctement
		// traduit en double
		RemplaceVirguleParPoint(abyTmp, (USHORT)(usLenTmp));
		dValeurTmp = atof(abyTmp);

		// horodatage
		// secondes
		psContexhisto->sRecord.sTime.ulTimeT = 
			psContexhisto->stEnteteT.ulTempsPlusRecent -
			(psContexhisto->stEnteteT.ulPas * 
			psContexhisto->stEnteteT.ulNbValeur);
		// Ms
		psContexhisto->sRecord.sTime.usMs = 0;

		// Ajout CF 05/03/07 pour tester la date
		// on recupére la date dans le fichier
		WITHistoReadDateUltimeInRequest(psSrvHisto,&ulTimeTLastDate);
		//WITHistoReadContext(psSrvHisto, WIT_HISTO_INFO_DATET_ULTIME, pszIndexDate, &ulTimeTLastDate);

/*		pFic = fopen(pszRepfileHistoricalTulTime,"r");
		if(pFic != NULL)
		{
			fscanf(pFic,"%lu",&ulTimeTLastDate);
			fclose(pFic);
			
		}
*/
		if (psContexhisto->sRecord.sTime.ulTimeT > ulTimeTLastDate)
		{
			// on enregistre
			bStoreRecord = TRUE;

		}
		else
		{
			usErreur = DEVIO_NO_BD_REFRESH;

		}

	}
	else
	{
		// Trace événementielle
		// pszLPDUReceive contient aaaammjjhhmmss = x...xxx , la date et valeur de chaque pas

		// pour tous les caractere de la chaine
		// Récupération de la date/heure et valeur
		while(usCmp < usLenTmp )  
		{
			// si separateur = 
			if(abyTmp[usCmp] == '=') 
			{
				// on est positionne sur la valeur
				bTrouve = TRUE;
				achDateOri[usCmp]=0;
				usCmp ++ ; // on saute ce caractère

			}
			if (bTrouve == FALSE)
			{
				// sauvegarde de l'octet pour la date
				achDateOri[usCmp] = abyTmp[usCmp];
			
			}
			else
			{
				// sauvegarde de l'octet pour la valeur
				achValueOri[usIndValue] = abyTmp[usCmp];
				usIndValue ++;

			}
			usCmp ++ ;
		}
		
		achValueOri[usIndValue] = 0;
		// la valeur
		// remplacer la virgule par un point pour etre correctement
		// traduit en double
		RemplaceVirguleParPoint(achValueOri, (USHORT)(strlen(achValueOri)));
		dValeurTmp = atof(achValueOri);

		// horodatage
		// forme de la date recuperer du protocole 
		// aaaammjjhhmmss ou aammjjhhmmss
		// il faut la transformer sous forme 
		// aaaa/mm/jj hh:mm:ss ou aa/mm/jj hh:mm:ss

		pchDateOri = achDateOri ;
		if(strlen(pchDateOri) == 14)
		{
			// cas de l'annee sur 4 caracteres
			strncpy(achAnneeTmp,pchDateOri , 4);

			// passe au champs suivant de la date
			for(i=0; i< 4; i++)
				pchDateOri++;

		}
		else if(strlen(pchDateOri) == 12)
		{
			// cas de l'annee sur 2 caracteres
			strncpy(achAnneeTmp,pchDateOri , 2);

			// passe au champs suivant de la date
			for(i=0; i< 2; i++)
				pchDateOri++;

		}
		else
		{
			// erreur 
			usErreur = DEVIO_BAD_PARAMETERS;
		}
		if(usErreur == DEVIO_OK)
		{
			// le champs mois sur 2 caracteres
			strncpy(achMoisTmp,pchDateOri , 2);
			// passe au champs suivant de la date
			for(i=0; i< 2; i++)
				pchDateOri++;
			// le champs jours sur 2 caracteres
			strncpy(achJourTmp,pchDateOri, 2);
			// passe au champs suivant de la date
			for(i=0; i< 2; i++)
				pchDateOri++;
			// le champs heure sur 2 caracteres
			strncpy(achHeureTmp,pchDateOri, 2);
			// passe au champs suivant de la date
			for(i=0; i< 2; i++)
				pchDateOri++;
			// le champs minute sur 2 caracteres
			strncpy(achMinuteTmp,pchDateOri, 2);
			// passe au champs suivant de la date
			for(i=0; i< 2; i++)
				pchDateOri++;
			// le champs seconde sur 2 caracteres
			strncpy(achSecondeTmp,pchDateOri, 2);

			// il faut convertir la date heure en seconde depuis le 1/01/70
			sprintf(achDateHeureTmp,"%s/%s/%s %s:%s:%s"
											,achJourTmp
											,achMoisTmp
											,achAnneeTmp
											,achHeureTmp
											,achMinuteTmp
											,achSecondeTmp);

			HoroDateSecondes(achDateHeureTmp, &ulTime);

			//secondes
			psContexhisto->sRecord.sTime.ulTimeT = ulTime;

			if(psContexhisto->sRecord.sTime.ulTimeT == 0)
			{
				usErreur = DEVIO_BAD_PARAMETERS;
			}

			// Ajout CF 05/03/07 pour tester la date
			if(usErreur == DEVIO_OK)
			{
				// on recupére la date dans le fichier
				WITHistoReadDateUltimeInRequest(psSrvHisto,&ulTimeTLastDate);
				//WITHistoReadContext(psSrvHisto, WIT_HISTO_INFO_DATET_ULTIME, pszIndexDate, &ulTimeTLastDate);

/*				pFic = fopen(pszRepfileHistoricalTulTime,"r");
				if(pFic != NULL)
				{
					fscanf(pFic,"%lu",&ulTimeTLastDate);
					fclose(pFic);
					
				}
*/
				if (psContexhisto->sRecord.sTime.ulTimeT > ulTimeTLastDate)
				{
					// on enregistre
					bStoreRecord = TRUE;

				}
				else
				{
					usErreur = DEVIO_NO_BD_REFRESH;

				}

			}
		}

		// Ms
		psContexhisto->sRecord.sTime.usMs = 0;

	}

	// partie commune
	if (bStoreRecord == TRUE)
	{
		
		// la valeur
		if(WITRechercheAdrDonneesHisto(psSrvHisto,WIT_ADR_T_VALEUR,&usInd))
		{
			CHAR	achAdresseBloc[DEVIO_LEN_ADDRESS+1]; 

			AnalyseAdresseLienHisto(psSrvHisto->sObject[usInd].aucAddress,
								achAdresseBloc, psContexhisto->sRecord.aucDataAddress);

			DevIoDouble2Value(psSrvHisto->sObject[usInd].usType,dValeurTmp, 
											&(psContexhisto->sRecord.sValue));
			// le type
			psContexhisto->sRecord.usObjectType = psSrvHisto->sObject[usInd].usType ;

		}
				
		// l'adresse bloc 
		// sRecord.aucBlocAddress = T/N°trace
		sprintf(psContexhisto->sRecord.aucBlocAddress,"%s%c%d",WIT_ADR_T,CAR_SLASH,iAdresse);
		
		

		// Etat specifique
		if(psContexhisto->stEnteteT.cEtatTrace == CAR_MARCHE)
		{
			// 1 pour en marche
			psContexhisto->sRecord.usFreeState = ETAT_TRACE_MARCHE;
		}
		else
		{
			// 0 pour en arret
			psContexhisto->sRecord.usFreeState = ETAT_TRACE_ARRET;
		}

		// Etat Devio
		psContexhisto->sRecord.usState = DEVIO_OK;
	}
	// Ajout CF 05/03/07 
	if (bStoreAll)
	{
		
		// on sauvegarde la date dans le fichier à la fin (tous les échantillons sont remontés)

		//WITHistoWriteDateUltimeInRequest(psSrvHisto,psContexhisto->sRecord.sTime.ulTimeT);
		//usErreur = WITHistoSaveContext(psSrvHisto, WIT_HISTO_INFO_DATET_ULTIME, psContexhisto);
/*		pFic = fopen(pszRepfileHistoricalTulTime, "w");
		if(pFic)
		{
			fprintf(pFic,"%lu",psContexhisto->stEnteteT.ulTempsPlusRecent);
			fclose(pFic);
		}
*/
	}


return(usErreur);
}


USHORT WITDecodePDUEnteteHistoT(	PDEVIO_SRV_HISTORICAL psSrvHisto,
						PSZ pbyBufferHisto,
						USHORT usLngBufferHisto,PDEVIO_EQUIP_WIT pCtxEq)

{
USHORT  usErreur = DEVIO_OK ; 
USHORT	usStatus = DEVIO_OK ; 
USHORT  usCmp ; 
BOOL  bDebut = FALSE;
WIT_CONTEXT_HISTO sContextHisto;
ULONG  ulTimeTLastDate;

	usCmp = 0 ; 

	memset(&sContextHisto,0,sizeof(WIT_CONTEXT_HISTO));
	

	sContextHisto.pszLPDUReceive = DevIOMemAlloc(usLngBufferHisto);

	sContextHisto.hEquipmentHandle = psSrvHisto->hEquipmentHandle;
	sContextHisto.usLenLPDUReceive = 0;

	


	// Ajout CF 23/03/07 pour sécurité
	if(((pbyBufferHisto[0] == 'T') || (pbyBufferHisto[0] == 't')) &&
			(pbyBufferHisto[1] == CAR_EGAL))
	{
		// on continue

		if ((pbyBufferHisto)&&(sContextHisto.pszLPDUReceive))
		{
			// on analyse les caractères reçus
			while((usCmp < usLngBufferHisto ) && (usErreur == DEVIO_OK)) 
			{
				
				// sauvegarde de l'octet
				sContextHisto.pszLPDUReceive[sContextHisto.usLenLPDUReceive] = pbyBufferHisto[usCmp];
				sContextHisto.usLenLPDUReceive++;

				// si separateur de champs et debut Entete
				if((pbyBufferHisto[sContextHisto.usLenLPDUReceive-1] == 
					sDevioIEWit.bySeparator) && 
					(sContextHisto.stEnteteT.bEnteteReq == FALSE))
				{
					// si nb de separateur = 6 cela correspond a la fin de l'entete
					if(sContextHisto.stEnteteT.usNbChpsEntete == WIT_NB_SEP_ENTETE_T)
					{
						// analyser la trame entete reçue
						// et sauvegarde des infos génrales : etat, pas , date plus récent...
						usErreur = AnalyseTrameEnteteT(psSrvHisto, &sContextHisto,FALSE);

						sContextHisto.stEnteteT.bEnteteReq = TRUE;

						pCtxEq->ulNbPas = 0;
						if(sContextHisto.stEnteteT.ulPas != 0)
						{
							// on recupére la date dans le fichier
							WITHistoReadDateUltimeInRequest(psSrvHisto,&ulTimeTLastDate);

							if(ulTimeTLastDate != 0)
							{
								if(sContextHisto.stEnteteT.ulTempsPlusRecent > ulTimeTLastDate)
								{
									pCtxEq->ulNbPas = (sContextHisto.stEnteteT.ulTempsPlusRecent - ulTimeTLastDate)/sContextHisto.stEnteteT.ulPas;
									
									//On ajoute 1 petit plus (1 minute pour temps entre 2 demande Timeout,retry,etc...)   
									pCtxEq->ulNbPas += 60/sContextHisto.stEnteteT.ulPas;
									if(pCtxEq->ulNbPas <= 1) //on en redemande 2 minimum (si un nouveau échantillon s'intercalle)
										pCtxEq->ulNbPas = 2;		
								}	
								else
								{
									//On ajoute 1 petit plus (1 minute pour temps entre 2 demande Timeout,retry,etc...) 
									pCtxEq->ulNbPas += 60/sContextHisto.stEnteteT.ulPas;
									if(pCtxEq->ulNbPas <= 1) //on en redemande 2 minimum (si un nouveau échantillon s'intercalle)
										pCtxEq->ulNbPas = 2;		

								}

							}
							
							
						}


						break;
					}
					else
					{
						// on incremente le nb de separateur de l'entete
						sContextHisto.stEnteteT.usNbChpsEntete++;
					}
				}
				usCmp ++ ;
			}
		}
	}
	return usErreur;
}
//----------------------------------------------------------------------------
//    FONCTION :
//       WITDecodePDUHistoT()
//
//    DESCRIPTION :
//		traite la reponse histo T
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		USHORT : StatusDevio
//
//----------------------------------------------------------------------------
USHORT WITDecodePDUHistoT(	PDEVIO_SRV_HISTORICAL psSrvHisto,
						PSZ pbyBufferHisto,
						USHORT usLngBufferHisto,PDEVIO_EQUIP_WIT pCtxEq)

{
	
USHORT  usErreur = DEVIO_OK ; 
USHORT	usStatus = DEVIO_OK ; 
USHORT  usCmp ; 
BOOL  bDebut = FALSE;
WIT_CONTEXT_HISTO sContextHisto;
PWIT_SAVE_HISTORICAL_RECORD psSaveHistoricalTmp;
ULONG		ulLenRecord, ulNbreAlloc = 1;
INT		iAdresse;
UCHAR	aucNumTrace[DEVIO_LEN_ADDRESS+1]; // Numero trace

	usCmp = 0 ; 

	memset(&sContextHisto,0,sizeof(WIT_CONTEXT_HISTO));
	memset(&psSaveHistoricalTmp,0,sizeof(WIT_SAVE_HISTORICAL_RECORD));

	sContextHisto.pszLPDUReceive = DevIOMemAlloc(usLngBufferHisto);

	sContextHisto.hEquipmentHandle = psSrvHisto->hEquipmentHandle;
	sContextHisto.usLenLPDUReceive = 0;

	ulLenRecord = sizeof(PWIT_SAVE_HISTORICAL_RECORD) +  (ulNbreAlloc*WIT_MAX_HISTO_RECORD * sizeof(_DEVIO_HISTO_RECORD)) ;

	psSaveHistoricalTmp = (PWIT_SAVE_HISTORICAL_RECORD)DevIOMemAlloc(ulLenRecord) ;

	if(psSaveHistoricalTmp)
	{
		// memset(&psSaveHistoricalTmp->usNumberOfRecords,0,sizeof(psSaveHistoricalTmp->usNumberOfRecords));
		psSaveHistoricalTmp->usNumberOfRecords = 0;

		// Ajout CF 23/03/07 pour sécurité
		if(((pbyBufferHisto[0] == 'T') || (pbyBufferHisto[0] == 't')) &&
				(pbyBufferHisto[1] == CAR_EGAL))
		{
			// on continue

			if ((pbyBufferHisto)&&(sContextHisto.pszLPDUReceive))
			{
				// on analyse les caractères reçus
				while((usCmp < usLngBufferHisto ) && (usErreur == DEVIO_OK)) 
				{
					
					// sauvegarde de l'octet
					sContextHisto.pszLPDUReceive[sContextHisto.usLenLPDUReceive] = pbyBufferHisto[usCmp];
					sContextHisto.usLenLPDUReceive++;

					// si separateur de champs et debut Entete
					if((pbyBufferHisto[sContextHisto.usLenLPDUReceive-1] == 
						sDevioIEWit.bySeparator) && 
						(sContextHisto.stEnteteT.bEnteteReq == FALSE))
					{
						// si nb de separateur = 6 cela correspond a la fin de l'entete
						if(sContextHisto.stEnteteT.usNbChpsEntete == WIT_NB_SEP_ENTETE_T)
						{
							// analyser la trame entete reçue
							// et sauvegarde des infos génrales : etat, pas , date plus récent...
							usErreur = AnalyseTrameEnteteT(psSrvHisto, &sContextHisto,TRUE);
					
							if(usErreur == DEVIO_OK)
							{

								// Ajout CF 09/08/07 comparaison des n° de traces
								iAdresse = atoi(sContextHisto.stEnteteT.aucAddress);
								sprintf(aucNumTrace,"%s%c%d",WIT_ADR_T,CAR_SLASH,iAdresse);
								if(strcmp(aucNumTrace,psSrvHisto->sHistorical.aucDirFileEquipment) == 0)
								{
									// on continue
									sContextHisto.stEnteteT.bEnteteReq = TRUE;
									sContextHisto.stEnteteT.ulNbValeur = 0;

									// Demarrer l'historique
									usErreur = DevIOStartHistoricalRecord(psSrvHisto, 
																	&sContextHisto.hHistoricalHandle);

									// si pas d'erreur 
									if(usErreur == DEVIO_OK)
									{
										sContextHisto.usLenLPDUReceive = 0;
									
										bDebut = TRUE;
										
										// placer l'etat de la trace (Marche ou Arret)
										usErreur = WITRenseigneEtatT(psSrvHisto,&sContextHisto);

										if(usErreur == DEVIO_OK)
										{
											DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Record State T" );

										}
										else
										{
											DevIOScreenMsg(DEVIO_SCR_RED,"\n Record failure for State T: %s",DevIOStatus2Text(usErreur));
										}

									}
								}
								else
								{
									// erreur
									usErreur = DEVIO_FRAMING_ERROR;
									DevIOScreenMsg(DEVIO_SCR_RED,"\n Error Num Trace not correct !!!!");
								}


							}
							else
							{
								// erreur
								DevIOScreenMsg(DEVIO_SCR_RED,"\n Error AnalyseTrameEnteteT !!!!");
							}
						}
						else
						{
							// on incremente le nb de separateur de l'entete
							sContextHisto.stEnteteT.usNbChpsEntete++;
						}
					}
					// si caract separateur ET Fin entete
					else if((sContextHisto.pszLPDUReceive[sContextHisto.usLenLPDUReceive-1] == sDevioIEWit.bySeparator) &&
						(sContextHisto.stEnteteT.bEnteteReq ))
					{
						// Traiter la valeur reçue
						usErreur = EnregistrerValeurT(psSrvHisto,&sContextHisto, FALSE);

						sContextHisto.stEnteteT.ulNbValeur++;
						pCtxEq->iNumberSamplingT++;

						if (usErreur == DEVIO_OK)
						{
							
							// envoi de l'enregistrement
							//usErreur = DevIOSetHistoricalRecord(sContextHisto.hHistoricalHandle,
							//									sContextHisto.sRecord );

							// sécurité
							if(sContextHisto.stEnteteT.ulNbValeur > (ulNbreAlloc*(WIT_MAX_HISTO_RECORD - 1)))
							{
								ulNbreAlloc ++;
								ulLenRecord += WIT_MAX_HISTO_RECORD * sizeof(_DEVIO_HISTO_RECORD);

								psSaveHistoricalTmp = (PWIT_SAVE_HISTORICAL_RECORD)DevIOMemReAlloc(psSaveHistoricalTmp, ulLenRecord);
								DevIOScreenMsg(DEVIO_SCR_RED,"\n Realloc");
							}
							
							// Modif CF 07/05/07 pour envoi du plus ancien au plus récent
							// Sauvegarde
							usErreur = SauvegardeValeurT(&sContextHisto, psSaveHistoricalTmp);

							sContextHisto.usLenLPDUReceive = 0;					
							
							
						}
						else if (usErreur == DEVIO_NO_BD_REFRESH)
						{
							// Ajout CF 05/02/07 pour les doublons
							// pas d'envoi de l'enregistrement
							sContextHisto.usLenLPDUReceive = 0;	
							DevIOScreenMsg(DEVIO_SCR_RED,"\n Record already exists : %s",DevIOStatus2Text(usErreur));
							
							usErreur = DEVIO_OK; // pour continuer
						}

						else
						{
							DevIOScreenMsg(DEVIO_SCR_RED,"\n Record failure : %s",DevIOStatus2Text(usErreur));
						}
					}
				usCmp ++ ;
				}
				if(usErreur!= DEVIO_OK)
				{
					//WITComError(psContexhisto, usErreur) ;
					//DevIOStateMachineRun(&(psContexhisto->hStateMachine),EVT_RETRY);
				}
				else
				{
					if(bDebut )  // si on a réussi à Demarrer l'historique
					{
						// Traiter la dernière valeur reçue
						usErreur = EnregistrerValeurT(psSrvHisto,&sContextHisto, TRUE);

						// Ajout CF 12/08/07
						sContextHisto.stEnteteT.ulNbValeur++;

						if (usErreur == DEVIO_OK)
						{
							// envoi de l'enregistrement
							//usErreur = DevIOSetHistoricalRecord(sContextHisto.hHistoricalHandle,
							//									sContextHisto.sRecord );

							// sécurité
							if(sContextHisto.stEnteteT.ulNbValeur > (ulNbreAlloc*(WIT_MAX_HISTO_RECORD - 1)))
							{
								ulLenRecord += 2 * sizeof(_DEVIO_HISTO_RECORD) ;

								psSaveHistoricalTmp = (PWIT_SAVE_HISTORICAL_RECORD)DevIOMemReAlloc(psSaveHistoricalTmp, ulLenRecord);
							}

							// Modif CF 07/05/07 pour sauvegarde du dernier (le plus ancien)
							usErreur = SauvegardeValeurT(&sContextHisto, psSaveHistoricalTmp);

						}
						else if (usErreur == DEVIO_NO_BD_REFRESH)
						{
							// Ajout CF 05/02/07 pour les doublons
							// pas d'envoi de l'enregistrement
							DevIOScreenMsg(DEVIO_SCR_RED,"\n Record already exists : %s",DevIOStatus2Text(usErreur));
							
							usErreur = DEVIO_OK; // pour continuer
						}

						else
						{
							DevIOScreenMsg(DEVIO_SCR_RED,"\n Record failure : %s",DevIOStatus2Text(usErreur));
						}
						
						// Modif CF 07/05/07 envoi du plus ancien au plus récent
						usErreur = EnvoiValeurT(&sContextHisto, psSaveHistoricalTmp,psSrvHisto);
						// STOP_HISTO
						DevIOStopHistoricalRecord(sContextHisto.hHistoricalHandle,usErreur);
					}

					DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Number of records for T : %lu",sContextHisto.stEnteteT.ulNbValeur);
				}
			}
			else
			{
				usErreur = DEVIO_SYSTEM_ERROR;
				DevIOScreenMsg(DEVIO_SCR_RED,"\n Allocation Memory Error, BufferHisto doesn't exist");
			}
		}
		else
		{
			// trame non attendu
			usErreur = DEVIO_FRAMING_ERROR;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Request T= expected");
		}
		
		DevIOMemFree((PCHAR)psSaveHistoricalTmp);

	}
	else
	{
		usErreur = DEVIO_SYSTEM_ERROR;
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Allocation Memory Error");
	}

	if(sContextHisto.pszLPDUReceive)
		DevIOMemFree(sContextHisto.pszLPDUReceive);

return(usErreur);

}

//----------------------------------------------------------------------------
//    FONCTION :
//       WITDecodePDUStatut()
//
//    DESCRIPTION :
//		traite la reponse STATUT
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		USHORT : StatusDevio
//
//----------------------------------------------------------------------------
USHORT WITDecodePDUStatut(PWIT_FIELD_RECEIVE psChamps,
						 USHORT usNbChamps)
{
	
	
USHORT	usErreur = DEVIO_OK, usStateWIT ;
USHORT	i;	
USHORT	usIndReq = 1; // on ignore le champ STATUT
CHAR	achMessageStateWIT[MAX_PATH]; 
	
	// REPONSE : STATUT 000 OK ou STATUT 001 FIN ...

	// code statut WIT
	usStateWIT = atoi(psChamps[usIndReq].acField);

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Response Request Statut : %d",usStateWIT);

	if(usStateWIT == 0)
	{
		// code statut Devio
		usErreur = DEVIO_OK;
	}
	else if(usStateWIT == 1)
	{
		// code statut Devio
		usErreur = DEVIO_NO_DATA;
	}
	else
	{
		// code statut Devio
		usErreur = WITReturnStatusDevio(usStateWIT );
		// passer au champs suivant
		usIndReq++;
		// reconstituer le message Statut du WIT
		memset(achMessageStateWIT,0,sizeof(achMessageStateWIT));
		for(i=usIndReq;i<usNbChamps;i++)
		{
			strcat(achMessageStateWIT, psChamps[i].acField );
			strcat(achMessageStateWIT, " " );
		}
		DevIOScreenMsg(DEVIO_SCR_RED,"\n State Request : %s",
											achMessageStateWIT) ;			

	}


return(usErreur);

}






//----------------------------------------------------------------------------
//    FONCTION :
//       DevioWITDecodeRequest()
//
//    DESCRIPTION :
//		traite toutes les reponses
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		USHORT : StatusDevio
//
//----------------------------------------------------------------------------
USHORT DevioWITDecodeRequest(PVOID pRequest,USHORT usRid,PSZ pszPDUReceive,USHORT usLenPDUReceive,PDEVIO_EQUIP_WIT pCtxEq)

{
USHORT	usErreur = DEVIO_OK ;
CHAR	achAdresse[DEVIO_LEN_ADDRESS_EQUIPMENT+1];
CHAR	achEquipmentParameters[DEVIO_LEN_OBJECT_PARAMETERS+1];
PDEVIO_SRV_READWRITE			psSrvReadWrite = NULL;
PDEVIO_SRV_HISTORICAL	psSrvHisto = NULL;
PDEVIO_SRV_TIME			psSrvTime = NULL;
PBYTE				pbyBuffer = NULL;
USHORT				usLngBuffer;		
BOOL				bResponseStatut = FALSE;
BOOL				bFindField;
USHORT				usNbChps;
PWIT_FIELD_RECEIVE	psChamps = NULL;
CHAR pszCodeRequest[DEVIO_LEN_ADDRESS+1];
USHORT usTypeRequest, usLng;
BOOL			bJSupported = TRUE;


	// retirer le caract checksum,le caract separateur, caract de fin de trame
	if(usLenPDUReceive >3)
	{
		pszPDUReceive[usLenPDUReceive-3]=0 ; 
	}
	else
	{
		// erreur de longueur
		usErreur = DEVIO_FRAMING_ERROR;
		// @@ BG trace pour test
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Frame Error");
	}
	// si pas d'erreur
	if(usErreur == DEVIO_OK)
	{
		// trace
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Start Decoding Response : lng %u",usLenPDUReceive);	

		// si l'adresse de l'equipement a été renseignée au depart
		// donc le champs Requete se trouve decale du nb de chps concernant l'adresse eq
		switch(usRid)
		{
		case DEVIO_RID_READ :
		case DEVIO_RID_WRITE :
			psSrvReadWrite = (PDEVIO_SRV_READWRITE)pRequest ;
			strcpy(achAdresse, psSrvReadWrite->aucEquipmentAddress);
			strcpy(achEquipmentParameters, psSrvReadWrite->aucEquipmentParameters);
			break;
		case DEVIO_RID_UNSOLLICITED_READ :
			psSrvReadWrite = (PDEVIO_SRV_READWRITE)pRequest ;
			strcpy(achAdresse, psSrvReadWrite->aucEquipmentAddress);
			strcpy(achEquipmentParameters, psSrvReadWrite->aucEquipmentParameters);
			break;
		case DEVIO_RID_READ_DAYTIME :
		case DEVIO_RID_WRITE_DAYTIME :
			// Lecture écriture de l'heure équipement.
			psSrvTime = (PDEVIO_SRV_TIME)pRequest ;
			strcpy(achAdresse, psSrvTime->aucEquipmentAddress);
			strcpy(achEquipmentParameters, psSrvTime->aucEquipmentParameters);
			break;
		
		case DEVIO_RID_HISTORICAL:
		case DEVIO_RID_UNSOLLICITED_HISTORICAL:
			psSrvHisto = (PDEVIO_SRV_HISTORICAL)pRequest ;
			strcpy(achAdresse, psSrvHisto->aucEquipmentAddress);
			strcpy(achEquipmentParameters, psSrvHisto->aucEquipmentParameters);
			break;
		default:
			psSrvReadWrite = (PDEVIO_SRV_READWRITE)pRequest ;
			strcpy(achAdresse, psSrvReadWrite->aucEquipmentAddress);
			strcpy(achEquipmentParameters, psSrvReadWrite->aucEquipmentParameters);
			break;

		}
		// Ajout CF 01/08/2007 tenir compte du paramétrage de l'équipement
		if(	(strcmp(achAdresse, CH_INTTEROG)==0)||
			(strstr(achEquipmentParameters,WIT_REQUETE_SANS_IDENTITE))||
			(pCtxEq->bIncoming)	)
		{
			pbyBuffer = pszPDUReceive;
		}
		else
		{
			
			// Modif CF 20/11/07 : on ajoute des "" en début et fin d'adresse 
			usLng = (USHORT)strlen(achAdresse);
			ADDStartAndStopGuillemet(achAdresse,&usLng);
			
			if(sDevioIEWit.bySeparator == CAR_SPACE)
			{
				pbyBuffer = strstr(pszPDUReceive,achAdresse);
				if(pbyBuffer)
				{
					pbyBuffer = strchr(&pbyBuffer[strlen(achAdresse)],sDevioIEWit.bySeparator);
					if(pbyBuffer)
					{
						pbyBuffer++;
					}
					else
					{
						usErreur = DEVIO_FRAMING_ERROR;
						DevIOScreenMsg(DEVIO_SCR_RED,"\nERROR decoding not found first separator");
					}					
				}
				else
				{
					usErreur = DEVIO_FRAMING_ERROR;
					DevIOScreenMsg(DEVIO_SCR_RED,"\nERROR decoding Bad address");
				}

			}
			else
			{
				pbyBuffer = strchr(pszPDUReceive,sDevioIEWit.bySeparator);
				if(pbyBuffer)
				{
					pbyBuffer++;
				}
				else
				{
					usErreur = DEVIO_FRAMING_ERROR;
					DevIOScreenMsg(DEVIO_SCR_RED,"\nERROR decoding not found first separator");
				}				
			}		
		}
	}		
	// si pas d'erreur
	if(usErreur == DEVIO_OK)
	{
	
		// Calcul du nombre de champs
		usNbChps = WITCalculNbChps((PCHAR)pbyBuffer,sDevioIEWit.bySeparator);
		
		if(usNbChps > 0)
		{
			// allocation du nb de champs
			psChamps = (PWIT_FIELD_RECEIVE)DevIOMemAlloc((usNbChps) * sizeof(WIT_FIELD_RECEIVE));

			if(psChamps )
			{
				bFindField = RecupereChamps((PCHAR)pbyBuffer
									,sDevioIEWit.bySeparator, usNbChps, psChamps);
				if (bFindField)
				{
					if(_stricmp(psChamps[0].acField ,WIT_STATUT) == 0) // 1er champ
					{
						bResponseStatut = TRUE;
					}
				}
				else
				{
					// Erreur grave
					DevIOScreenMsg(DEVIO_SCR_RED,"\n Error to find fields in response !!!");
					usErreur = DEVIO_FRAMING_ERROR;
				}

			}
			else
			{
				usErreur = DEVIO_SYSTEM_ERROR;
				DevIOScreenMsg(DEVIO_SCR_RED,"\n Allocation Memory Error");
			}


		}
		else
		{
			// Erreur grave
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Error to count fields in response !!!");
			usErreur = DEVIO_FRAMING_ERROR;
		}


	}	
	
	// si pas d'erreur
	if(usErreur == DEVIO_OK)
	{
		
		// on détermine le type d'échanges fait : lecture , historique...
		usErreur = WITGetTypeRequest(pRequest, usRid, &usTypeRequest, pszCodeRequest);

		if(usErreur == DEVIO_OK)
		{

			if(usTypeRequest == WIT_REQ_R_ACCES)
			{
			
				DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Response Request READ ACCES <%s> <%s>",
									psSrvReadWrite->aucEquipmentAddress,
									psSrvReadWrite->aucEquipmentCallAddress) ;			


				usErreur = WITDecodePDURACCES(psSrvReadWrite, psChamps,usNbChps);
			}
			else if (usTypeRequest == WIT_REQ_R_MEMOIRE)
			{
				DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Response Request READ MEMOIRE <%s> <%s>",
									psSrvReadWrite->aucEquipmentAddress,
									psSrvReadWrite->aucEquipmentCallAddress) ;			


				usErreur = WITDecodePDURMEMOIRE(psSrvReadWrite, psChamps,usNbChps);

			}
			else if (bResponseStatut)
			{
				// Réponse de style Statut
				// Pas de données
				usErreur = WITDecodePDUStatut(psChamps,usNbChps);

				switch(usRid)
				{
				case DEVIO_RID_READ :
					DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Response Request READ <%s> <%s>",
											psSrvReadWrite->aucEquipmentAddress,
											psSrvReadWrite->aucEquipmentCallAddress) ;			
					break;

				case DEVIO_RID_WRITE :
					DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Response Request WRITE <%s> <%s>",
											psSrvReadWrite->aucEquipmentAddress,
											psSrvReadWrite->aucEquipmentCallAddress) ;			
					break;

				case DEVIO_RID_UNSOLLICITED_READ :
					DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Response Request UNSOLLICITED READ <%s> <%s>",
											psSrvReadWrite->aucEquipmentAddress,
											psSrvReadWrite->aucEquipmentCallAddress) ;			
					break;

				case DEVIO_RID_READ_DAYTIME :
					break;

				case DEVIO_RID_WRITE_DAYTIME :
					DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Response Request WRITE DATATION <%s> <%s>",
											psSrvTime->aucEquipmentAddress,
											psSrvTime->aucEquipmentCallAddress) ;			
					break;
				
				case DEVIO_RID_HISTORICAL:
				case DEVIO_RID_UNSOLLICITED_HISTORICAL:
					DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Response Request HISTORICAL <%s> <%s>, Status: %s",
											psSrvHisto->aucEquipmentAddress,
											psSrvHisto->aucEquipmentCallAddress,
											DevIOStatus2Text(usErreur)) ;
					break;
				default:
					break;

				}

			}
			else
			{
				switch(usTypeRequest)
				{

				case WIT_REQ_R_ACTIF:
					DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Response Request READ ACTIF <%s> <%s>",
										psSrvReadWrite->aucEquipmentAddress,
										psSrvReadWrite->aucEquipmentCallAddress) ;			


					usErreur = WITDecodePDURACTIF(psSrvReadWrite, psChamps,usNbChps);

					break;

				case WIT_REQ_R_APPLIC:
					DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Response Request READ APPLIC <%s> <%s>",
										psSrvReadWrite->aucEquipmentAddress,
										psSrvReadWrite->aucEquipmentCallAddress) ;			


					usErreur = WITDecodePDURAPPLIC(psSrvReadWrite, psChamps,usNbChps);

					break;

				case WIT_REQ_R_D:
					DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Response Request READ D <%s> <%s>",
										psSrvReadWrite->aucEquipmentAddress,
										psSrvReadWrite->aucEquipmentCallAddress) ;			


					usErreur = WITDecodePDURD(psSrvReadWrite, psChamps,usNbChps);

					break;

				case WIT_REQ_R_DATE:
					DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Response Request READ DATE <%s> <%s>",
										psSrvReadWrite->aucEquipmentAddress,
										psSrvReadWrite->aucEquipmentCallAddress) ;			


					usErreur = WITDecodePDURDATE(psSrvReadWrite, psChamps,usNbChps);

					break;

				case WIT_REQ_R_E:
					DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Response Request READ E <%s> <%s>",
										psSrvReadWrite->aucEquipmentAddress,
										psSrvReadWrite->aucEquipmentCallAddress) ;			


					usErreur = WITDecodePDURE(psSrvReadWrite, psChamps,usNbChps);

					break;

				case WIT_REQ_R_eRESS:
					DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Response Request READ eRESS <%s> <%s>",
										psSrvReadWrite->aucEquipmentAddress,
										psSrvReadWrite->aucEquipmentCallAddress) ;			


					usErreur = WITDecodePDUReRESS(psSrvReadWrite, psChamps,usNbChps);

					break;

				case WIT_REQ_R_eRESSL:
					DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Response Request READ eRESSL <%s> <%s>",
										psSrvReadWrite->aucEquipmentAddress,
										psSrvReadWrite->aucEquipmentCallAddress) ;			


					usErreur = WITDecodePDUReRESSL(psSrvReadWrite, psChamps,usNbChps);

					break;

				case WIT_REQ_R_eRESSLALL:
					DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Response Request READ eRESSL for all ressources <%s> <%s>",
										psSrvReadWrite->aucEquipmentAddress,
										psSrvReadWrite->aucEquipmentCallAddress) ;			


					usErreur = WITDecodePDUReRESSLAll(psSrvReadWrite, psChamps,usNbChps);

					break;

				case WIT_REQ_R_ETAT:
					DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Response Request READ ETAT <%s> <%s>",
										psSrvReadWrite->aucEquipmentAddress,
										psSrvReadWrite->aucEquipmentCallAddress) ;			


					usErreur = WITDecodePDURETAT(psSrvReadWrite, psChamps,usNbChps);

					break;

				case WIT_REQ_R_ETATN:
					DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Response Request READ ETAT for n ressources <%s> <%s>",
										psSrvReadWrite->aucEquipmentAddress,
										psSrvReadWrite->aucEquipmentCallAddress) ;			


					usErreur = WITDecodePDURETATN(psSrvReadWrite, psChamps,usNbChps);

					break;

				case WIT_REQ_R_EVAL:
					DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Response Request READ EVAL <%s> <%s>",
										psSrvReadWrite->aucEquipmentAddress,
										psSrvReadWrite->aucEquipmentCallAddress) ;			


					usErreur = WITDecodePDUREVAL(psSrvReadWrite, psChamps,usNbChps);

					break;

				case WIT_REQ_R_EXT:
					DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Response Request READ EXT <%s> <%s>",
										psSrvReadWrite->aucEquipmentAddress,
										psSrvReadWrite->aucEquipmentCallAddress) ;			


					usErreur = WITDecodePDUREXT(psSrvReadWrite, psChamps,usNbChps);

					break;

				case WIT_REQ_R_I:
					DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Response Request READ I <%s> <%s>",
										psSrvReadWrite->aucEquipmentAddress,
										psSrvReadWrite->aucEquipmentCallAddress) ;			


					usErreur = WITDecodePDURI(psSrvReadWrite, psChamps,usNbChps);

					break;

				case WIT_REQ_R_IDENT:
					DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Response Request READ IDENT <%s> <%s>",
										psSrvReadWrite->aucEquipmentAddress,
										psSrvReadWrite->aucEquipmentCallAddress) ;			


					usErreur = WITDecodePDURIDENT(psSrvReadWrite, psChamps,usNbChps);

					break;

				case WIT_REQ_R_LVAR:
					DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Response Request READ LVAR <%s> <%s>",
										psSrvReadWrite->aucEquipmentAddress,
										psSrvReadWrite->aucEquipmentCallAddress) ;			


					usErreur = WITDecodePDURLVAR(psSrvReadWrite, psChamps,usNbChps);

					break;
				
				case WIT_REQ_R_MODEM:
					DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Response Request READ MODEM <%s> <%s>",
										psSrvReadWrite->aucEquipmentAddress,
										psSrvReadWrite->aucEquipmentCallAddress) ;			


					usErreur = WITDecodePDURMODEM(psSrvReadWrite, psChamps,usNbChps);

					break;
				
				case WIT_REQ_R_PAR:
					DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Response Request READ PAR <%s> <%s>",
										psSrvReadWrite->aucEquipmentAddress,
										psSrvReadWrite->aucEquipmentCallAddress) ;			


					usErreur = WITDecodePDURPAR(psSrvReadWrite, psChamps,usNbChps);

					break;
				
				case WIT_REQ_R_PB:
					DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Response Request READ PB <%s> <%s>",
										psSrvReadWrite->aucEquipmentAddress,
										psSrvReadWrite->aucEquipmentCallAddress) ;			


					usErreur = WITDecodePDURPB(psSrvReadWrite, psChamps,usNbChps);

					break;
				
				case WIT_REQ_R_PE:
					DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Response Request READ PE <%s> <%s>",
										psSrvReadWrite->aucEquipmentAddress,
										psSrvReadWrite->aucEquipmentCallAddress) ;			


					usErreur = WITDecodePDURPE(psSrvReadWrite, psChamps,usNbChps);

					break;

				case WIT_REQ_R_REF:
					DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Response Request READ REF <%s> <%s>",
										psSrvReadWrite->aucEquipmentAddress,
										psSrvReadWrite->aucEquipmentCallAddress) ;			


					usErreur = WITDecodePDURREF(psSrvReadWrite, psChamps,usNbChps);

					break;

				case WIT_REQ_R_RESS:
					DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Response Request READ RESS <%s> <%s>",
										psSrvReadWrite->aucEquipmentAddress,
										psSrvReadWrite->aucEquipmentCallAddress) ;			


					usErreur = WITDecodePDURRESS(psSrvReadWrite, psChamps,usNbChps);

					break;
				
				case WIT_REQ_R_RESSN:
					DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Response Request READ RESS for n ressources <%s> <%s>",
										psSrvReadWrite->aucEquipmentAddress,
										psSrvReadWrite->aucEquipmentCallAddress) ;			


					usErreur = WITDecodePDURRESSN(psSrvReadWrite, psChamps,usNbChps);

					break;

				case WIT_REQ_R_TEL:
					DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Response Request READ TEL <%s> <%s>",
										psSrvReadWrite->aucEquipmentAddress,
										psSrvReadWrite->aucEquipmentCallAddress) ;			


					usErreur = WITDecodePDURTEL(psSrvReadWrite, psChamps,usNbChps);

					break;

				case WIT_REQ_R_TIME:
					DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Response Request READ TIME <%s> <%s>",
										psSrvReadWrite->aucEquipmentAddress,
										psSrvReadWrite->aucEquipmentCallAddress) ;			


					usErreur = WITDecodePDURTIME(psSrvReadWrite, psChamps,usNbChps);

					break;

				case WIT_REQ_R_TRACED:
					DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Response Request READ TRACE for Discovery <%s> <%s>",
										psSrvReadWrite->aucEquipmentAddress,
										psSrvReadWrite->aucEquipmentCallAddress) ;			


					usErreur = WITDecodePDURTRACED(psSrvReadWrite, psChamps,usNbChps);

					break;

				case WIT_REQ_R_TP:
					DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Response Request READ TP <%s> <%s>",
										psSrvReadWrite->aucEquipmentAddress,
										psSrvReadWrite->aucEquipmentCallAddress) ;			


					usErreur = WITDecodePDURTP(psSrvReadWrite, psChamps,usNbChps);

					break;

				case WIT_REQ_R_VAR:
					DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Response Request READ VAR <%s> <%s>",
										psSrvReadWrite->aucEquipmentAddress,
										psSrvReadWrite->aucEquipmentCallAddress) ;			


					usErreur = WITDecodePDURVAR(psSrvReadWrite, psChamps,usNbChps);

					break;

				case WIT_REQ_D_READ:
					DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Response Request READ Datation <%s> <%s>",
										psSrvTime->aucEquipmentAddress,
										psSrvTime->aucEquipmentCallAddress) ;			


					usErreur = WITDecodePDURDatation(psSrvTime, psChamps,usNbChps);

					break;

				case WIT_REQ_H_J:
					DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Response Request READ Historical J <%s> <%s>",
										psSrvHisto->aucEquipmentAddress,
										psSrvHisto->aucEquipmentCallAddress) ;			

					usLngBuffer = (USHORT)strlen(pbyBuffer);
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
						usErreur = WITDecodePDUHistoJ(psSrvHisto, pbyBuffer,usLngBuffer,pCtxEq);
					else
						usErreur = WITDecodePDUHistoEVEN(psSrvHisto, psChamps, usNbChps);


					break;

				case WIT_REQ_H_EVEN:
					DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Response Request READ Historical EVEN <%s> <%s>",
										psSrvHisto->aucEquipmentAddress,
										psSrvHisto->aucEquipmentCallAddress) ;			

					usLngBuffer = (USHORT)strlen(pbyBuffer);
					usErreur = WITDecodePDUHistoEVEN(psSrvHisto, psChamps, usNbChps);

					break;

				case WIT_REQ_H_T:
					DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Response Request READ Historical T <%s> <%s>",
										psSrvHisto->aucEquipmentAddress,
										psSrvHisto->aucEquipmentCallAddress) ;			

					usLngBuffer = (USHORT)strlen(pbyBuffer);
					if(pCtxEq->bQueryTypeT)
						usErreur = WITDecodePDUEnteteHistoT(psSrvHisto, pbyBuffer,usLngBuffer,pCtxEq);
					else
						usErreur = WITDecodePDUHistoT(psSrvHisto, pbyBuffer,usLngBuffer,pCtxEq);
					
					break;

				case WIT_REQ_H_TRACE:
					DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Response Request READ Historical TRACE <%s> <%s>",
										psSrvHisto->aucEquipmentAddress,
										psSrvHisto->aucEquipmentCallAddress) ;			

					usLngBuffer = (USHORT)strlen(pbyBuffer);
					usErreur = WITDecodePDUHistoTRACE(psSrvHisto, pbyBuffer,usLngBuffer);
					
					break;
				
				default:
					usErreur = DEVIO_NOT_SUPPORTED;
				break;


				}
				// si erreur
				if(usErreur != DEVIO_OK)
				{
					DevIOScreenMsg(DEVIO_SCR_RED,"\n Response received, Unable to Decode : %s", DevIOStatus2Text(usErreur));
				}
			}

		}
		else
		{
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Response received, Bad Config : %s", DevIOStatus2Text(usErreur));
		}

	}	


	if(psChamps )
	{
		DevIOMemFree((PCHAR)psChamps);
	}

return(usErreur);

}

//----------------------------------------------------------------------------
//    FONCTION :
//       DevioWITDecodeRepDate()
//
//    DESCRIPTION :
//		traite la reponse D! après la phase de connexion
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//		USHORT : StatusDevio
//
//----------------------------------------------------------------------------
USHORT DevioWITDecodeRepDate(PVOID pRequest,
						 PSZ pszPDUReceive,
						 USHORT usLenPDUReceive,PDEVIO_EQUIP_WIT pCtxEq)
{


BOOL	bResponseStatut = FALSE;
BOOL	bFindField;
USHORT	usErreur = DEVIO_OK, usStateWIT ;	
USHORT	usIndReq = 0;		
USHORT	usNbChps, usLng;
CHAR	achAdresse[DEVIO_LEN_ADDRESS_EQUIPMENT+1];
PBYTE				pbyBuffer = NULL;			
PBYTE				pbyTmp = NULL;
PWIT_FIELD_RECEIVE	psChamps = NULL;
PDEVIO_SRV_IOCTRL_EQUIPMENT psReqEquipment = NULL;

	
	psReqEquipment = (PDEVIO_SRV_IOCTRL_EQUIPMENT)pRequest ;

	if (psReqEquipment->usNumberOfEquipment ==1)
	{
		
		// retirer le caract checksum,le caract separateur, caract de fin de trame
		if(usLenPDUReceive >3)
		{
			pszPDUReceive[usLenPDUReceive-3]=0 ; 

		}
		else
		{
			// erreur de longueur
			usErreur = DEVIO_FRAMING_ERROR;

			// @@ BG trace pour test
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Frame Error");

		}
		// si pas d'erreur
		if(usErreur == DEVIO_OK)
		{
			// trace
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Start Decoding Response D! after connection : lng %u",usLenPDUReceive);	
			strcpy(achAdresse, psReqEquipment->sEquipment[0].aucAddress);
	
			// si l'adresse de l'equipement a été renseignée au depart
			// donc le champs Requete se trouve decale du nb de chps concernant l'adresse eq
			// et tenir compte du paramétrage de l'équipement
			if(	(strcmp(achAdresse, CH_INTTEROG)==0)||
				(strstr(psReqEquipment->sEquipment[0].aucParameters,WIT_REQUETE_SANS_IDENTITE))||
				(pCtxEq->bIncoming)	)
			{
				pbyBuffer = pszPDUReceive;
			}
			else
			{
				// Modif CF 20/11/07 : on ajoute des "" en début et fin d'adresse 
				usLng = (USHORT)strlen(achAdresse);
				ADDStartAndStopGuillemet(achAdresse,&usLng);
				
				if(sDevioIEWit.bySeparator == CAR_SPACE)
				{
					pbyBuffer = strstr(pszPDUReceive,achAdresse);
					if(pbyBuffer)
					{
						pbyBuffer = strchr(&pbyBuffer[strlen(achAdresse)],sDevioIEWit.bySeparator);
						if(pbyBuffer)
						{
							pbyBuffer++;
						}
						else
						{
							usErreur = DEVIO_FRAMING_ERROR;
							DevIOScreenMsg(DEVIO_SCR_RED,"\nERROR decoding not found first separator");
						}					
					}
					else
					{
						usErreur = DEVIO_FRAMING_ERROR;
						DevIOScreenMsg(DEVIO_SCR_RED,"\nERROR decoding Bad address");
					}

				}
				else
				{
					pbyBuffer = strchr(pszPDUReceive,sDevioIEWit.bySeparator);
					if(pbyBuffer)
					{
						pbyBuffer++;
					}
					else
					{
						usErreur = DEVIO_FRAMING_ERROR;
						DevIOScreenMsg(DEVIO_SCR_RED,"\nERROR decoding not found first separator");
					}				
				}
			
			}
		}	
		
		// si pas d'erreur
		if(usErreur == DEVIO_OK)
		{
		
			// Calcul du nombre de champs
			usNbChps = WITCalculNbChps((PCHAR)pbyBuffer,sDevioIEWit.bySeparator);
			
			if(usNbChps > 0)
			{
				// allocation du nb de champs
				psChamps = (PWIT_FIELD_RECEIVE)DevIOMemAlloc((usNbChps) * sizeof(WIT_FIELD_RECEIVE));

				if(psChamps )
				{
					bFindField = RecupereChamps((PCHAR)pbyBuffer
										,sDevioIEWit.bySeparator, usNbChps, psChamps);
					if (bFindField == FALSE )
					{
						// Erreur grave
						DevIOScreenMsg(DEVIO_SCR_RED,"\n Error to find fields in response D! after connexion !!!");
						usErreur = DEVIO_FRAMING_ERROR;
					}

				}
				else
				{
					usErreur = DEVIO_SYSTEM_ERROR;
					DevIOScreenMsg(DEVIO_SCR_RED,"\n Allocation Memory Error");
				}


			}
			else
			{
				// Erreur grave
				DevIOScreenMsg(DEVIO_SCR_RED,"\n Error to count fields in response D! after connexion !!!");
				usErreur = DEVIO_FRAMING_ERROR;
			}


		}	
		
		// si pas d'erreur
		if(usErreur == DEVIO_OK)
		{

			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n WIT Response Request D! after connection <%s> <%s>",
						psReqEquipment->sEquipment[0].aucAddress,
						psReqEquipment->sEquipment[0].aucEquipmentCallAddress) ;			

			
			// REPONSE : STATUT 000 OK ou STATUT ...
			// suivi du niveau d'acces et des zones associées (pour le clip uniquement)
			if(_stricmp(psChamps[usIndReq].acField ,WIT_STATUT) == 0) // 1er champ
			{
				// on continue et on passe au champs suivant
				usIndReq++;

				// code statut WIT
				usStateWIT = atoi(psChamps[usIndReq].acField);

				DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Statut for D! Response : %d",usStateWIT);

				// code statut Devio
				usErreur = WITReturnStatusDevio(usStateWIT );
			
			}
			else
			{
				// mauvaise réponse ou mauvais décodage
				usErreur = DEVIO_FRAMING_ERROR;
				DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request D! after connection, Unable to find STATUT ");
			}
			
			
		}
	}

	else
	{
		usErreur = DEVIO_FRAMING_ERROR;
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Receive Request D! after connection, Unable to Decode ");
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Number of equipments too big : %u", psReqEquipment->usNumberOfEquipment);
	}

	if(psChamps )
	{
		DevIOMemFree((PCHAR)psChamps);
	}

return(usErreur);

}



