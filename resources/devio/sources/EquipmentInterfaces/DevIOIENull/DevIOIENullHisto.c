//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 01 69 18 73 00				                  |
//                      Fax:   01 69 07 85 53					              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2004					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------
/******************************************************************************/
/**																		     **/
/** FILE NAME: DEVIOIENullHisto.c					V1.O				 **/	
/**																		     **/
/**   COMMENTS:															     **/
/**																		     **/
/**   Interface d'échange de simulation, venant en remplacement de n'importe
/**   quelle interface d'échange donnée. Utilisabledans tout type de 
/**   configuration réelle établie. Nécessite de lancer l'application réelle
/**   avec sa base DEVIO réelle, et  sur la même machine ou une autre machine
/**   DeviO avec la même base lancée avec l'OPTION SIMUL...

/**   Simulation des connexion, déconexion logiques équipements
/**																			 **/
/**		Serveur DevIO 
/**		-------------------------------									     
/**		IE DevIO : DevIOIENull.exe
/**		-------------------------------
/**		IC DevIO : DevIOICRs232.exe ou DevIOICTapi.exe ou DevIOICTcpIP.exe	 
/**																			 **/
/**		WINDOWS :		DEVIOIEUNI_TE.EXE
/**																		     **/
/**   REFERENCES  :														     **/
/**																		     **/
/** (c) Technilog - Gif Sur Yvette -							2005		 **/
/**--------------------------------------------------------------------------**/																	
/**	Historicals Informations :												 **/
/******************************************************************************/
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
#include <sys/timeb.h>

#include "servren.h"
#include "serv.h"

#include "DevIO.h"
#include "DevIOKit.h"
#include "DevIODnc.h"


#include "DevIOIENull.h"

#define CH_PIPE "|"
#define MAX_DATE_CHAINE 19


FLOAT	fLastHistoValue;
DOUBLE	dLastHistoValue;
ULONG	ulLastHistoValue;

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
USHORT      usAn,usBi,usAnnee,usMois,usJour,usHeure,usMinute,usSeconde;
PSZ         pszTmp;
CHAR        szDateHeure[MAX_DATE_CHAINE+1];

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
		//Pour les années comprise entre 1970 et l'année passée.
		for (usAn = 1970 ; usAn < usAnnee ; usAn++)
		{
			// Incrémenter le nombre de jours comptés de 366 pour les années
			// bisextiles ou de 365 sinon.
			ulNbJours += (365UL + (ULONG)HoroEstBisextile(usAn));
		}

		// Incrémenter le nombre de jours comptés du nombre de jours compris
		// entre le 1er janvier et le premier du mois
		usBi = (USHORT)HoroEstBisextile(usAnnee);
		ulNbJours += ReferenceDate[usBi][usMois - 1] ;

		// Incrémenter le nombre de jour comptés du nombre de jours
		// écoulés dans le mois
		ulNbJours += usJour - 1;

		// Etablir le nombre de secondes depuis le 1/1/70

		// Le nombre de secondes écoulées depuis le 1er Janvier 1970 est égal
		// au nombre de jours écoulés fois 86400 (Nb de secondes par jour)
		// plus l'heure fois 3600 plus les minutes fois 60 plus les secondes.
		*pulSecondes    = (ulNbJours * 86400UL     ) 
						+ ((ULONG)usHeure  * 3600UL) 
						+ ((ULONG)usMinute * 60UL  ) 
						+ (ULONG)usSeconde;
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
        // Si on doit appliquer la conversion heure d'été.
        if(HeureEte(lSeconde))
            {
            // Correction DST.
            lSeconde -= 3600;
        }
    }

    return(lSeconde);
}



BOOL ExtChpsLigne(PCHAR pszLigne, _PDEVIO_HISTO_RECORD psRecord)

{
	BOOL		bReturn=TRUE;	// Retour de la fonction
	CHAR		*pszToken;		// Adresse de la donnee extraite

	// Recherche du premier caractère  separateur
	pszToken = strtok( pszLigne, CH_PIPE);

	if (pszToken != NULL)
	{
		// On extrait l'adresse bloc
		strcpy (psRecord->aucBlocAddress ,  pszToken );
		
		if(psRecord->aucBlocAddress[0] == ' ')
		{
			psRecord->aucBlocAddress[0] = 0;
		}
		
		pszToken = strtok(NULL , CH_PIPE);
		if (pszToken != NULL)
		{
			// On extrait l'adresse donnee
			strcpy (psRecord->aucDataAddress ,  pszToken );
			
			pszToken = strtok(NULL , CH_PIPE);
			if (pszToken != NULL)
			{
				// On extrait le code etat
				psRecord->usState = atoi(pszToken);

				pszToken = strtok( NULL, CH_PIPE);
				
				if(pszToken != NULL)
				{
					// on extrait le ultime
					//psRecord->sTime.ulTimeT = atol(pszToken);
					HoroDateSecondes (pszToken, &psRecord->sTime.ulTimeT);
					psRecord->sTime.ulTimeT = AjusterHoro (psRecord->sTime.ulTimeT);

					pszToken = strtok( NULL, CH_PIPE);

					if (pszToken != NULL)
					{
						// on extrait le usMs
						psRecord->sTime.usMs  = atoi(pszToken);

						pszToken = strtok( NULL, CH_PIPE);

						if (pszToken != NULL)
						{
							// on extrait la valeur
							//psRecord->usObjectType = DEVIO_USHORT;
							psRecord->sValue.us  = (USHORT)atof(pszToken);
							bReturn = TRUE;
						}
					}
					else
					{
						bReturn = FALSE;
					}
				}
				else
				{
					// Le champs n'existe pas
					bReturn = FALSE;
				}
			}
			else
			{
				bReturn = FALSE;
			}
		}
		else
		{
			// Le champs n'existe pas
			bReturn = FALSE;
		}
	}
	else                              
	{
		// Le champs n'existe pas
		bReturn = FALSE;
	}

	// la fonction retourne FALSE si au moins un champ n'a pas été
	// trouvé dans la chaîne passé en paramètre
	return bReturn;		
}

/*
USHORT DevIONullHistoricalData(USHORT usRid,PDEVIO_SRV_HISTORICAL pReqHisto)
{
USHORT usErreur = DEVIO_OK;
FILE *pFic;
HANDLE hHistoricalHandle;
CHAR	achLectureLigne[MAX_PATH+1];
USHORT usStatus = DEVIO_OK;
_DEVIO_HISTO_RECORD sRecord;
UCHAR aucFile[MAX_PATH+1];

	// ouverture du fichier histo
	// @@ fichier en dure
	sprintf(aucFile,"%s\\%s\\%s_%s.histo",sNull.aucDataBase,sNull.aucInternalName,
					pReqHisto->aucEquipmentAddress,
					pReqHisto->sHistorical.aucDirFileEquipment);

	pFic = fopen(aucFile,"r");

	if(pFic)
	{
		// start histo
		usErreur = DevIOStartHistoricalRecord(pReqHisto, &hHistoricalHandle);

		// si pas erreur 
		if(usErreur == DEVIO_OK)
		{
			//Pour chaque ligne du fichier
			while (fgets( achLectureLigne, MAX_PATH, pFic ) != NULL)
			{
				// si pas ligne blanche
				if(strlen(achLectureLigne))
				{
					if(ExtChpsLigne(achLectureLigne, &sRecord))
					{
						// envoi de l'enregistrement
						usErreur = DevIOSetHistoricalRecord(hHistoricalHandle,sRecord);
					}
				}
			}
			fclose(pFic);

			// Stop histo
			usErreur = DevIOStopHistoricalRecord(hHistoricalHandle,usStatus);
		}
	}
	else
	{
		usErreur = DEVIO_BAD_CONFIG;
	}
	
return(usErreur);
}
*/

USHORT DevIONullHistoricalData(USHORT usRid,PDEVIO_SRV_HISTORICAL pReqHisto)
{
USHORT usErreur = DEVIO_OK;
HANDLE hHistoricalHandle;
USHORT usStatus = DEVIO_OK;
_DEVIO_HISTO_RECORD sRecord;
USHORT usCmpES;
ULONG ulCmpRecordByES, ulCmpRecord;
ULONG ulTimeStartRecord,ulTimeStartContext,ulTimeStopRecord, ulTimeToWait, ulWaitingTime;
PCHAR pchAdrBloc,pchAdrData,pchAdrFin;
CHAR achAddress[DEVIO_LEN_ADDRESS+1];

	memset(&sRecord,0,sizeof(sRecord));

	if(strlen((PSZ) pReqHisto->sHistorical.achIEContext))
	{
		ulTimeStartRecord = strtoul((PSZ) pReqHisto->sHistorical.achIEContext,NULL,10);
		ulTimeStartContext = ulTimeStartRecord; 
	}
	else
	{
		ulTimeStartRecord = sNull.ulTimeStartRecord;
		ulTimeStartContext = 0;
	}

	time(&ulTimeStopRecord);
	ulTimeToWait = 0;
	ulCmpRecord = 0;
	ulWaitingTime = 0;

	// start histo
	usErreur = DevIOStartHistoricalRecord(pReqHisto, &hHistoricalHandle);

	// si pas erreur 
	if(usErreur == DEVIO_OK)
	{
		//Pour chaquE/S historisée
		for(usCmpES = 0 ; usCmpES <  pReqHisto->usNumberOfData ; usCmpES++)
		{
			// les adresse sont de type [@bloc][@data].. crées à partir des adresse de liens historiques...
			strcpy(achAddress,pReqHisto->sObject[usCmpES].aucAddress);

			pchAdrBloc = strchr(achAddress,'[');

			if(pchAdrBloc)
			{
				pchAdrBloc += 1 ;
				pchAdrFin= strchr(pchAdrBloc,']');

				if(pchAdrFin)
				{
					*pchAdrFin = 0 ;

					pchAdrData = strchr(pchAdrFin+1,'[');

					if(pchAdrData)
					{
						pchAdrData += 1 ;
						pchAdrFin= strchr(pchAdrData,']');

						if(pchAdrFin)
						{
							*pchAdrFin = 0 ;
						}
					}

				}
			}

			strcpy(sRecord.aucDataAddress,pchAdrData);
			strcpy(sRecord.aucBlocAddress,pchAdrBloc);

			sRecord.usObjectType = pReqHisto->sObject[usCmpES].usType;
			sRecord.sValue.d = pReqHisto->sObject[usCmpES].sValue.d;
			sRecord.usFreeState = sRecord.usState = DEVIO_OK;
				

			for(ulCmpRecordByES = ulTimeStartRecord ; ulCmpRecordByES < ulTimeStopRecord ; ulCmpRecordByES += sNull.ulSamplingPeriod)
			{
				sRecord.sTime.ulTimeT = ulCmpRecordByES;
				sRecord.sTime.usMs = 0 ;
				switch(sRecord.usObjectType)
				{
					case DEVIO_DATA_ARRAY:
					case DEVIO_DATA_STRING:
					case DEVIO_DATA_STRUCTURE:
						break;
					case DEVIO_DATA_FLOAT:
						sRecord.sValue.f += (FLOAT)0.1;
						sRecord.usRecordType = 1;
						break;
					case DEVIO_DATA_DOUBLE:
						sRecord.sValue.d += 0.001;
						sRecord.usRecordType = 1;
						break;
					case DEVIO_DATA_BOOL:
						sRecord.sValue.b = ! sRecord.sValue.b ;
						sRecord.usRecordType = 2;
						break;
					default:
						sRecord.sValue.ul += 1 ;
						sRecord.usRecordType = 1;
						break;
				}
				if (ulCmpRecordByES > ulTimeStartContext)
				{
					usErreur = DevIOSetHistoricalRecord(hHistoricalHandle,sRecord);
					if (sNull.ulSpeedFactorB != 0)
					{
						ulCmpRecord += 1;
						ulTimeToWait = ulCmpRecord * sNull.ulSpeedFactorA / sNull.ulSpeedFactorB;
						if (ulTimeToWait >= ulWaitingTime + 500UL)
						{
							ulWaitingTime += 500UL;
							Sleep(500UL);
						}
					}
				}
			}
		}

		if(sRecord.sTime.ulTimeT > ulTimeStartContext)
			sprintf((PSZ) pReqHisto->sHistorical.achIEContext,"%u",sRecord.sTime.ulTimeT);

		// Stop histo
		usErreur = DevIOStopHistoricalRecord(hHistoricalHandle,usStatus);
	}

return(usErreur);
}
