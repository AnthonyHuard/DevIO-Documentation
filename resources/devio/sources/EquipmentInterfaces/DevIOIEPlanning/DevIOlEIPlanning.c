/******************************************************************************/
//
// NOM DU FICHIER: DevIOEIPlanning.C			
//								
//   COMMENTAIRES:				
//
//	interface de génération d''événements sur "plannification" de date ou 
//  périodicité
//
//   COMPILATION :	
//					
//   LIBRAIRIE   :	
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette -    E.DECKE			31/03/2003
//	Produit déposé APP
//
/******************************************************************************/
#define _DEVIO_API_

#define INCL_BASE

#include <windows.h>	      

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>

#include <sys\types.h>
#include <sys\stat.h>

#include "DevIOCreateThread.h"
#include "DevIO.h"
#include "DevIOKit.h"

#define DEVIO_PLANNING_TOKEN_DATE "-DATE"
#define DEVIO_PLANNING_TOKEN_HOUR "-HR"
#define DEVIO_PLANNING_TOKEN_MINUTE "-MN"

#define DEVIO_PLANNING_MAX_TRIGGER			100	// 100 conditions de déclenchements horaires
#define DEVIO_PLANNING_MAX_CAR_FORMAT_DATE	50	// format jj/mm/aaaa hh:mn:ss

#define DEVIO_PLANNING_19XX			1970 // référence poutr TimeT

enum e_TriggerType{
	DEVIO_PLANNING_NO_TRIGGER,		// pas de trigger
	DEVIO_PLANNING_TRIGGER_DATE,	// a date fixe
	DEVIO_PLANNING_TRIGGER_HOUR	,	// a heure fixe
	DEVIO_PLANNING_TRIGGER_MINUTE		// a minute fixe
	};


// struture d'informations globales
typedef struct s_DevIoContext{
	BOOL bScreen;
	UCHAR aucInternalName[DEVIO_NAME_LAYER+1];	// nom symbolique de l'exécutable
	UCHAR aucServerName[DEVIO_NAME_LAYER+1];	// nom symbolique du serveur.
	_DEVIO_OBJECT_HANDLE hHandle;				// handle de l'interface EI
	USHORT usInterfaceNumber;					// indice de l'interface EI dans la base Devio
	ULONG  ulPeriodicity;						// Periodicite de surveillance des trigger.		
}DEVIO_CONTEXT,PDEVIO_CONTEXT;

typedef struct s_trigger{
	ULONG ulSecondeDepuis19xx;
	USHORT usTypeTrigger;   // déclenchement à date fixe, à heure fixe....	e_TriggerType
	USHORT usTypeObject;	// type objet DEIO (BOOL,BYTE..)
	UCHAR  aucEquipmentAddress[DEVIO_LEN_ADDRESS_EQUIPMENT+1];
	UCHAR aucBlocAddress[DEVIO_LEN_ADDRESS+1];
	UCHAR aucESAddress[DEVIO_LEN_ADDRESS+1];
	}DEVIO_PLANNING_TRIGGER,*PDEVIO_PLANNING_TRIGGER;

typedef struct s_Planning{
	USHORT usNumberOfTrigger;
	DEVIO_PLANNING_TRIGGER sTrigger[DEVIO_PLANNING_MAX_TRIGGER];
	}DEVIO_PLANNING,*PDEVIO_PLANNING ;

DEVIO_CONTEXT sDevIoContext;						// context de la Planningation.
DEVIO_PLANNING sDevIOPlanning;

static USHORT ReferenceDate [][12]=
    {
        {0,31,59,90,120,151,181,212,243,273,304,334},
        {0,31,60,91,121,152,182,213,244,274,305,335}
    };


typedef struct s_PlannigDateTimeAscii{
	UCHAR aucDayMonthYear[DEVIO_PLANNING_MAX_CAR_FORMAT_DATE];
	UCHAR aucHourMinutesSeconds[DEVIO_PLANNING_MAX_CAR_FORMAT_DATE];
	UCHAR aucDay[DEVIO_PLANNING_MAX_CAR_FORMAT_DATE];
	UCHAR aucMonth[DEVIO_PLANNING_MAX_CAR_FORMAT_DATE];
	UCHAR aucYear[DEVIO_PLANNING_MAX_CAR_FORMAT_DATE];
	UCHAR aucHr[DEVIO_PLANNING_MAX_CAR_FORMAT_DATE];
	UCHAR aucMn[DEVIO_PLANNING_MAX_CAR_FORMAT_DATE];
	UCHAR aucSc[DEVIO_PLANNING_MAX_CAR_FORMAT_DATE];
	}DEVIO_PLANNIG_DATETIME_ASCII,*PDEVIO_PLANNIG_DATETIME_ASCII;


CHAR  pszTokenParametersSave[MAX_PATH];


USHORT DevIOPlanningSendUnsollicitedTrigger(USHORT usNumTrigger,_DEVIO_VALUE sValue)
{
USHORT usErreur;
DEVIO_SRV_READ sReadData;
time_t ulTimeT = 0;
	sReadData.sHeader.sStatus.usEquipment = DEVIO_OK;
	sReadData.sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
	sReadData.sHeader.sStatus.usChannelInterface = DEVIO_OK;
	sReadData.sHeader.usAcces  = 0 ;
	sReadData.sHeader.usClientRid = 0 ;
	memset(&sReadData.sHeader.sPassport.sId,0,sizeof(sReadData.sHeader.sPassport.sId) );

	sReadData.hEquipmentHandle = DEVIO_NO_HANDLE;
	// adresse de l'entrée associée au trigger..
	strcpy(sReadData.aucEquipmentAddress,
						sDevIOPlanning.sTrigger[usNumTrigger].aucEquipmentAddress	);
	strcpy(sReadData.aucEquipmentParameters,"");
	sReadData.hBlocHandle = DEVIO_NO_HANDLE;
	strcpy(sReadData.aucBlocAddress,
						sDevIOPlanning.sTrigger[usNumTrigger].aucBlocAddress	);
	strcpy(sReadData.aucBlocParameters,"");

	sReadData.usBlocTypeIO = DEVIO_INPUT ;
	sReadData.usNumberOfData = 1 ;

	// forcément une entree pour l'instant....
	sReadData.sObject[0].usTypeIO = DEVIO_INPUT ;
	// type d'objet au sens de DevIO
	sReadData.sObject[0].usType = sDevIOPlanning.sTrigger[usNumTrigger].usTypeObject;
	
	// valeur du trigger
	sReadData.sObject[0].sValue = sValue;
	
	sReadData.sObject[0].usState = DEVIO_OK;

	time(&ulTimeT);
	sReadData.sObject[0].sTime.ulTimeT = (ULONG)ulTimeT;
	// !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
	
	strcpy(sReadData.sObject[0].aucAddress,sDevIOPlanning.sTrigger[usNumTrigger].aucESAddress);

	usErreur = DevIOReqSend(sDevIoContext.aucServerName,DEVIO_RID_UNSOLLICITED_READ,
					&sReadData,sizeof(sReadData),DEVIO_PRIORITY_MIDLE_HIGHT);

return(usErreur);
}

BOOL DevIOPlanningIsHeureEte(time_t Time)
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

time_t DevIOPlanningEteHiver(time_t lSeconde)
{
    // Ajuster en fonction du fuseau horaire et du DST 
    // (daylight saving time ou heure d'été hiver).
/*	_tzset();

    // Correction fuseau horaire.
    if(_timezone==-3600)
		lSeconde += 3600;
	else
		lSeconde += _timezone;
*/
    // Si DST actif...
    if(_daylight)
        {
        // Si on doit appliquer la conversion heure d'été.
        if(DevIOPlanningIsHeureEte(lSeconde))
            {
            // Correction DST.
            lSeconde -= 3600;
            }
        }

return(lSeconde);
}


VOID DevIOPlanningCourantDateHour2Ascii(PSZ pszDateHour,PSZ pszDate, PSZ pszHour,
										PDEVIO_PLANNIG_DATETIME_ASCII psDateTime)
{
    SYSTEMTIME  stHoroDate;

    // Lire la date et l'heure.
    GetLocalTime(&stHoroDate);

    // Formater.
	if(pszDateHour)
	{
		sprintf(pszDateHour,
				"%02d/%02d/%d %02d:%02d:%02d",
				stHoroDate.wDay,
				stHoroDate.wMonth,
				stHoroDate.wYear,
				stHoroDate.wHour,
				stHoroDate.wMinute,
				stHoroDate.wSecond);
	}

	if(pszDate)
	{
		sprintf(pszDate,
				"%02d/%02d/%d",
				stHoroDate.wDay,
				stHoroDate.wMonth,
				stHoroDate.wYear);
	}

	if(pszHour)
	{
		sprintf(pszHour,
				"%02d:%02d:%02d",
				stHoroDate.wHour,
				stHoroDate.wMinute,
				stHoroDate.wSecond);
	}

	if(psDateTime)
	{
		sprintf(psDateTime->aucDayMonthYear,
				"%02d/%02d/%d",	stHoroDate.wDay,stHoroDate.wMonth,stHoroDate.wYear);

		sprintf(psDateTime->aucHourMinutesSeconds,
				"%02d:%02d:%02d",stHoroDate.wHour,stHoroDate.wMinute,stHoroDate.wSecond);

		sprintf(psDateTime->aucDay,"%02d",stHoroDate.wDay);
		
		sprintf(psDateTime->aucMonth,"%02d",stHoroDate.wMonth);
		
		sprintf(psDateTime->aucYear,"%d",stHoroDate.wYear);

		sprintf(psDateTime->aucHr,"%02d",stHoroDate.wHour);
		
		sprintf(psDateTime->aucMn,"%02d",stHoroDate.wMinute);
		
		sprintf(psDateTime->aucSc,"%02d",stHoroDate.wSecond);

	}

}																		

BOOL DevIOPlanningAnnneeBisextile(USHORT Annee)	
    {
    // Si l'année est divisible par 4 et pas par 100 ou est divisible par 400
    return ((Annee % 4 == 0 && Annee % 100 != 0) || Annee % 400 == 0);
    }


PSZ DevIOPlanningTimeT2Ascii(time_t Time,PSZ pszHoro)
{
struct tm*  pstTime;

	// Lire la date et l'heure.
	pstTime = localtime(&Time);

	if(pstTime)
		{
		// Formater.
		sprintf(pszHoro,
				"%02d/%02d/%d %02d:%02d:%02d",
				pstTime->tm_mday,
				pstTime->tm_mon+1,
				pstTime->tm_year+1900,
				pstTime->tm_hour,
				pstTime->tm_min,
				pstTime->tm_sec);
		}
	else
		{
		// Retourner une chaîne vide.
		strcpy(pszHoro,"");
		}

return(pszHoro);
}


VOID DevIOPlanningDateASCII2Secondes(PSZ pszDateHeure,PULONG pulSecondes)
{
ULONG       ulNbJours = 0UL;
USHORT      usAn,usBi,usAnnee,usMois,usJour,usHeure,usMinute,usSeconde;
PSZ         pszTmp;
CHAR        szDateHeure[DEVIO_PLANNING_MAX_CAR_FORMAT_DATE+1];
time_t		ulSecondes = 0;
	// DATE sous la FORME MM/JJ/AAAA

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
        //Pour les années comprise entre 19xx et l'année passée.
        for (usAn = DEVIO_PLANNING_19XX ; usAn < usAnnee ; usAn++)
            {
            // Incrémenter le nombre de jours comptés de 366 pour les années
            // bisextiles ou de 365 sinon.
            ulNbJours += (365UL + (ULONG)DevIOPlanningAnnneeBisextile(usAn));
            }

        // Incrémenter le nombre de jours comptés du nombre de jours compris
        // entre le 1er janvier et le premier du mois
        usBi = (USHORT)DevIOPlanningAnnneeBisextile(usAnnee);
        ulNbJours += ReferenceDate[usBi][usMois - 1] ;

        // Incrémenter le nombre de jour comptés du nombre de jours
        // écoulés dans le mois
        ulNbJours += usJour - 1;

        // Etablir le nombre de secondes depuis le 1/1/xx

        // Le nombre de secondes écoulées depuis le 1er Janvier 19xx est égal
        // au nombre de jours écoulés fois 86400 (Nb de secondes par jour)
        // plus l'heure fois 3600 plus les minutes fois 60 plus les secondes.
        *pulSecondes    = (ulNbJours * 86400UL     ) 
                        + ((ULONG)usHeure  * 3600UL) 
                        + ((ULONG)usMinute * 60UL  ) 
                        + (ULONG)usSeconde;
		
		// tenir compte de l'été / hiver
		ulSecondes = *pulSecondes;
		*pulSecondes = (ULONG)DevIOPlanningEteHiver(ulSecondes);
		}
    else
        {
        *pulSecondes = 0;
        }

}

PSZ DevIOExtractParameter(PSZ pszTokenParam,PSZ pszToken)
{
PSZ pszParam = NULL;
PCHAR pcEspace;
	strcpy(pszTokenParametersSave,pszTokenParam);

	// recherche d'un TOKEN de type -XXXX
	if(pszParam = strstr(pszTokenParametersSave , pszToken) )
	{
		// se placer derrière la chaine TOKEN : c'est le paramètre associé au token
		pszParam = pszParam + strlen(pszToken) + 1 ;
	}

	if(pszParam)
	{
		// extraire les param entete de la chaine
		pcEspace = strtok( pszParam, " ");

		if(pcEspace)
		{
			// mettre une fin de chaine
			pcEspace = 0 ;
		}
	}

return(pszParam);
}


USHORT	DevIOPlanningSetTrigger(PSZ aucEquipmentAddress,
									PSZ aucEquipmentParameters,
									PSZ aucBlocAddress,
									PSZ aucBlocParameters,
									PSZ aucESAddress,
									PSZ aucESParameters,
									USHORT usTypeObject)
{
PSZ pszParam;
USHORT usErreur = DEVIO_OK;
ULONG ulSecondeDepuis19xx = 0L;
UCHAR aucDateHeure[DEVIO_PLANNING_MAX_CAR_FORMAT_DATE+1];
UCHAR aucDate[DEVIO_PLANNING_MAX_CAR_FORMAT_DATE+1];
UCHAR aucHoro[DEVIO_PLANNING_MAX_CAR_FORMAT_DATE+1];
UCHAR aucHoro2[DEVIO_PLANNING_MAX_CAR_FORMAT_DATE+1];
ULONG ulTimeT;
time_t ulTime = 0;
USHORT usTypeTrigger=DEVIO_PLANNING_NO_TRIGGER;
_DEVIO_VALUE sValue;
DEVIO_PLANNIG_DATETIME_ASCII sDateTimeAscii;

	// les possibilités de configuration sont les suivantes :

	// adresse des BOOL ou données NUMERIQUES (BYTE..DOUBLE)
	// -DATE MM/JJ/AAAA : à la date (minuit) du jour J, positionner le booléen (ou incrémenter 
	//                   la données numérique...
	// -HOUR HH:MM:SS
	// -PERIODIC SS:MS
	// -WEEKDAY MONDAY  (MONDAY,THUESDAY....)
	// 
	if(pszParam = DevIOExtractParameter(aucESParameters,DEVIO_PLANNING_TOKEN_DATE) )
	{
		// l'événement est de type DATE fixe : on extrait la date sous la forme mm/jj/aaaa
		// on y ajoute "00:00:00" pour minuit..
		sprintf(aucDateHeure,"%s 00:00:00",pszParam);
		DevIOPlanningDateASCII2Secondes(aucDateHeure,&ulSecondeDepuis19xx);

		// il faudra générer un non sollicité à la date de "ulSecondeDepuis19xx"
		usTypeTrigger = DEVIO_PLANNING_TRIGGER_DATE ;
	}
	
	if(pszParam = DevIOExtractParameter(aucESParameters,DEVIO_PLANNING_TOKEN_HOUR) )
	{
		// l'événement est de type HEURE fixe :
		// mettre cette heure dans le jour courant et vérifier si l'heure est passée ou non
		DevIOPlanningCourantDateHour2Ascii(NULL,aucDate,NULL,NULL);
		// jour suivi de l'heure
		sprintf(aucDateHeure,"%s %s",aucDate,pszParam);
		// convertrion en TIME T depuis 19xx
		DevIOPlanningDateASCII2Secondes(aucDateHeure,&ulSecondeDepuis19xx);

		// lire le TIME T courant :
		time(&ulTime);
		ulTimeT = (ULONG)ulTime;

		if(sDevIoContext.bScreen)
		{
			printf("\n Programmation de la date %s. Actuelle %s",
				DevIOPlanningTimeT2Ascii(ulSecondeDepuis19xx,aucHoro),
				DevIOPlanningTimeT2Ascii(ulTimeT,aucHoro2));
				
		}

		if(ulSecondeDepuis19xx < ulTimeT)
		{
			// l'heure est déja passée pour ce jour : passer à demain..
			ulSecondeDepuis19xx += 3600 * 24 ; // 24 heures de 3600 secondes en plus
		}

		if(sDevIoContext.bScreen)
		{
			printf("\n Programmation dans %lu secondes soit : %s...",
								ulSecondeDepuis19xx - ulTimeT,
								DevIOPlanningTimeT2Ascii(ulSecondeDepuis19xx,aucHoro));
		}

		usTypeTrigger = DEVIO_PLANNING_TRIGGER_HOUR ;
	}


	if(pszParam = DevIOExtractParameter(aucESParameters,DEVIO_PLANNING_TOKEN_MINUTE) )
	{
		// l'événement est de type MINUTE fixe :
		// mettre cette minute dans l'heure du jour courant et vérifier si l'heure est passée ou non
		DevIOPlanningCourantDateHour2Ascii(NULL,aucDate,NULL,&sDateTimeAscii);
		// jour suivi des heures
		sprintf(aucDateHeure,"%s %s:%s:00",aucDate,sDateTimeAscii.aucHr,pszParam);
		// convertrion en TIME T depuis 19xx
		DevIOPlanningDateASCII2Secondes(aucDateHeure,&ulSecondeDepuis19xx);

		// lire le TIME T courant :
		time(&ulTime);
		ulTimeT = (ULONG)ulTime;

		if(ulSecondeDepuis19xx > ulTimeT)
		{
			// l'heure est déja passée pour ces minutes : passer à l'heure suivante..
			ulSecondeDepuis19xx += 3600 ; //  3600 secondes en plus
		}

		usTypeTrigger = DEVIO_PLANNING_TRIGGER_MINUTE ;
	}

	// on enregistre le TRIGGER dans la table mémoire
	// date de déclenchement
	if(ulSecondeDepuis19xx && (sDevIOPlanning.usNumberOfTrigger < DEVIO_PLANNING_MAX_TRIGGER) )
	{
		// pprochain instant de déclenchement
		sDevIOPlanning.sTrigger[sDevIOPlanning.usNumberOfTrigger].ulSecondeDepuis19xx =
					ulSecondeDepuis19xx ;	
		// type de trigger : à heure fixe, à date fixe...tout les LUNDI...
		sDevIOPlanning.sTrigger[sDevIOPlanning.usNumberOfTrigger].usTypeTrigger = usTypeTrigger ;
		// adresses du trigger
		strcpy(sDevIOPlanning.sTrigger[sDevIOPlanning.usNumberOfTrigger].aucEquipmentAddress,
			aucEquipmentAddress);
		strcpy(sDevIOPlanning.sTrigger[sDevIOPlanning.usNumberOfTrigger].aucBlocAddress,
			aucBlocAddress);
		strcpy(sDevIOPlanning.sTrigger[sDevIOPlanning.usNumberOfTrigger].aucESAddress,aucESAddress);
		// type info associée au trigger.
		sDevIOPlanning.sTrigger[sDevIOPlanning.usNumberOfTrigger].usTypeObject = usTypeObject;
	
		sValue.b = FALSE ;
		// état base pour le serveur
		DevIOPlanningSendUnsollicitedTrigger(sDevIOPlanning.usNumberOfTrigger,sValue);
		// un trigger en plus
		sDevIOPlanning.usNumberOfTrigger += 1 ;
	}
	else
	{
		usErreur = DEVIO_TOO_SMALL ;
	}

return(usErreur);
}

DWORD WINAPI DevIOThreadFctTrigger(LPVOID unused)
{
USHORT usCmp;
ULONG ulCourantTime;
_DEVIO_VALUE sValue;
UCHAR aucHoro[DEVIO_PLANNING_MAX_CAR_FORMAT_DATE+1];
UCHAR aucHoro2[DEVIO_PLANNING_MAX_CAR_FORMAT_DATE+1];
time_t ulTimeT = 0;
	while(TRUE)
	{
		// toutes les X milli
		Sleep(sDevIoContext.ulPeriodicity);

		// heure courante
		time(&ulTimeT);
		ulCourantTime = (ULONG)ulTimeT;
		//tmNewtime = localtime(&ulCourantTime);


		for(usCmp = 0 ; usCmp < sDevIOPlanning.usNumberOfTrigger ; usCmp++)		
		{
			if((sDevIOPlanning.sTrigger[usCmp].usTypeTrigger != DEVIO_PLANNING_NO_TRIGGER) &&
				(ulCourantTime >= sDevIOPlanning.sTrigger[usCmp].ulSecondeDepuis19xx ) )
			{
				// le trigger doit claquer : faire un front
				sValue.b = TRUE ;
				// état haut pour le serveur
				DevIOPlanningSendUnsollicitedTrigger(usCmp,sValue);
				sValue.b = FALSE ;
				// état base pour le serveur
				DevIOPlanningSendUnsollicitedTrigger(usCmp,sValue);
			
				switch(sDevIOPlanning.sTrigger[usCmp].usTypeTrigger)
				{
				case DEVIO_PLANNING_TRIGGER_DATE:
					// trigger à date fixe => one shoot !!
					sDevIOPlanning.sTrigger[usCmp].usTypeTrigger = DEVIO_PLANNING_NO_TRIGGER ;
					break;

				case DEVIO_PLANNING_TRIGGER_HOUR:
					// il faut réarmer le trigger pour la date suivante (demain...même heure)
					sDevIOPlanning.sTrigger[usCmp].ulSecondeDepuis19xx = 
						sDevIOPlanning.sTrigger[usCmp].ulSecondeDepuis19xx + (3600*24) ;

						if(sDevIoContext.bScreen)
						{
							printf("\n Programmation de la date %s. Actuelle %s Trigger %s %s %s",
								DevIOPlanningTimeT2Ascii(
										sDevIOPlanning.sTrigger[usCmp].ulSecondeDepuis19xx,aucHoro),
								DevIOPlanningTimeT2Ascii(ulCourantTime,aucHoro2),
									sDevIOPlanning.sTrigger[usCmp].aucEquipmentAddress,
									sDevIOPlanning.sTrigger[usCmp].aucBlocAddress,
									sDevIOPlanning.sTrigger[usCmp].aucESAddress	);
								
						}

					break;
				case DEVIO_PLANNING_TRIGGER_MINUTE:
					// il faut passer à l'heure suivante
					sDevIOPlanning.sTrigger[usCmp].ulSecondeDepuis19xx = 
							sDevIOPlanning.sTrigger[usCmp].ulSecondeDepuis19xx + (3600) ;
					break;
				}
			}
		}
	}

	return 0;
}

USHORT	DevIOPlanningInterfaceEquipmentInitialisation(PDEVIO_SRV_INIT_INTERFACE_EQ pInit)
{
USHORT usErreur = DEVIO_OK;
DWORD	dwDevIOThreadEvenementID;	// ID du thread d'événements.
HANDLE  hDevIOThreadEvenements;		// Handle du thread d'événements..

	printf("\n\n Initialisation <%s>",sDevIoContext.aucInternalName);	
	printf("\n Data Base :  <%s> ",pInit->pszDataBase);
	
	// mémoriser le chemin pour les descriptions
	DevIOSetDataBasePath(pInit->pszDataBase);

	printf("\n Board     :  <%s> ",pInit->sBoard.sHeader.aucName);
	printf("\n			 :  <%s> ",pInit->sBoard.aucParameters);				
	printf("\n			 :  <%s> ",pInit->sBoard.aucAddress);	
	printf("\n			 :  <%s> ",DevIOBoardType2Text(pInit->sBoard.usType));	
	printf("\n Interface :  <%s> - H(%lu) - N(%u) ",
							pInit->sEquipmentInterface.sHeader.aucName,
							pInit->sEquipmentInterface.sHeader.hHandle,
							pInit->usInterfaceNumber);
	printf("\n           :  <%s> ",pInit->sEquipmentInterface.aucDirFile);
	printf("\n			 :  <%u> ",pInit->sEquipmentInterface.usNbMaxServices);
	printf("\n			 :  <%s> ",pInit->sEquipmentInterface.aucSlaves);
	printf("\n			 :  <%lu> ",pInit->sEquipmentInterface.ulTimeOut);
	printf("\n			 :  <%u> ",pInit->sEquipmentInterface.usMaxRetry);
	printf("\n			 :  <%u> ",pInit->sEquipmentInterface.bScreen);

	sDevIoContext.bScreen = pInit->sEquipmentInterface.bScreen ;

	// initialisation des statuts en retour
	pInit->sHeader.sStatus.usBoard = DEVIO_OK;

	// on lance le thread d'écoute des commandes en lignes
	hDevIOThreadEvenements = DevIOCreateThread(NULL,
					0, 
					DevIOThreadFctTrigger,
					NULL,				// paramètres du thread
					0,	
					&dwDevIOThreadEvenementID);

	if(hDevIOThreadEvenements)
	{
		usErreur = DEVIO_OK ;
	}
	else
	{
		usErreur = DEVIO_SYSTEM_ERROR ;
	}

	printf("\n Initialisation <%s>",DevIOStatus2Text(usErreur));

	pInit->sHeader.sStatus.usEquipmentInterface = usErreur ;


return(usErreur);
}

USHORT DevIOPlanningReadData(USHORT usRid,PDEVIO_SRV_READ pReadData)
{
USHORT usErreur = DEVIO_OK;
USHORT usCmp;
SYSTEMTIME WinSystemTime;		//structure pour lire les millisecondes
UCHAR pszDescription[DEVIO_LEN_OBJECT_DESCRIPTION+1];
time_t ulTimeT = 0;

	printf("\n\n READ DATA <%s> ",sDevIoContext.aucInternalName);	

	printf("\n ChannelInterface        :  <%s> ",pReadData->sHeader.aucChannelInterface);
	printf("\n ChannelInterface adress :  <%s> ",pReadData->sHeader.aucChannelAddress);

	printf("\n Acces        :  <%s> ",DevIOAcces2Text(pReadData->sHeader.usAcces));
	printf("\n 		        :  <%s> ",DevIOFirstNLast2Text(pReadData->sHeader.usFirstLastAcces));
	printf("\n ClientRid    :  <%u> ",pReadData->sHeader.usClientRid);
	printf("\n Passport     :  <%s> ",pReadData->sHeader.sPassport.sId.aucName);
	printf("\n Equipment    :  <%s> (%u)",pReadData->aucEquipmentAddress,
											pReadData->hEquipmentHandle);
	printf("\n Equipment parameters : <%s> ",pReadData->aucEquipmentParameters);

	printf("\n Bloc		    :  <%s> (%u)",pReadData->aucBlocAddress,
											pReadData->hBlocHandle)	;
	printf("\n Bloc	parameters :  <%s> ",pReadData->aucBlocParameters);

	printf("\n 			    :  <%s> ",DevIOIoType2Text(pReadData->usBlocTypeIO));
	printf("\n Data Number  :  <%u> ",pReadData->usNumberOfData);

	
	for(usCmp = 0 ; usCmp < pReadData->usNumberOfData ; usCmp++)
	{
		printf("\n Object adress     :  <%s> ",pReadData->sObject[usCmp].aucAddress);
		printf("\n Object parameters :  <%s> ",pReadData->sObject[usCmp].aucParameters);

		printf("\n      I/O Type     :  <%s> ",
							DevIOIoType2Text(pReadData->sObject[usCmp].usTypeIO));
		printf("\n      Object Type  :  <%s> ",
							DevIOObjectType2Text(pReadData->sObject[usCmp].usType));
		printf("\n      Object Handle  :  <%lu> ",
							pReadData->sObject[usCmp].hHandle);

		printf("\n      Last State   :  <%s> ",
							DevIOState2Text(pReadData->sObject[usCmp].usState));
		printf("\n      Last Value   :  <%s> ",
							DevIOValue2Text(pReadData->sObject[usCmp].usType,
											pReadData->sObject[usCmp].sValue));
		printf("\n      New Value   :  <%s> ",
							DevIOValue2Text(pReadData->sObject[usCmp].usType,
											pReadData->sObject[usCmp].sValue));

		DevIOGetDescription(NULL,pReadData->sObject[usCmp].hHandle, 
											pszDescription);

		printf("\n Description <%s> ",pszDescription);

		// mise à l'heure : seconde depuis le 1/1/1980
		// lire l'heure dans WINDOWS NT: on recupère les millisecondes
		GetSystemTime(&WinSystemTime);

		time(&ulTimeT);
		pReadData->sObject[usCmp].sTime.ulTimeT = (ULONG)ulTimeT;
		// milliseconde dans la seconde 
		pReadData->sObject[usCmp].sTime.usMs = WinSystemTime.wMilliseconds ;
		
		printf("\n      Time %lu (sec) %u (ms)",pReadData->sObject[usCmp].sTime.ulTimeT,
												 pReadData->sObject[usCmp].sTime.usMs) ;
	}

	// initialisation des statuts en retour
	pReadData->sHeader.sStatus.usBoard = DEVIO_OK;
	pReadData->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;

	for(usCmp = 0 ; usCmp < pReadData->usNumberOfData ; usCmp++)
	{
		if(pReadData->sHeader.usFirstLastAcces == DEVIO_ACCES_FIRST)
		{
			// premier accès à la donnée : on l'enregistre comme TRIGGER PANNING
			pReadData->sObject[usCmp].usState = 
						DevIOPlanningSetTrigger(pReadData->aucEquipmentAddress,
									pReadData->aucEquipmentParameters,
									pReadData->aucBlocAddress,
									pReadData->aucBlocParameters,
									pReadData->sObject[usCmp].aucAddress,
									pReadData->sObject[usCmp].aucParameters,
									pReadData->sObject[usCmp].usType);
		}
	}

return(usErreur);
}

USHORT DevIOPlanningWriteData(USHORT usRid,PDEVIO_SRV_WRITE pWriteData)
{
USHORT usErreur = DEVIO_OK;
USHORT usCmp;
UCHAR pszDescription[DEVIO_LEN_OBJECT_DESCRIPTION+1];
SYSTEMTIME WinSystemTime;		//structure pour lire les millisecondes
time_t ulTimeT = 0;

	printf("\n\n WRITE DATA <%s>",sDevIoContext.aucInternalName);	

	printf("\n ChannelInterface        :  <%s> ",pWriteData->sHeader.aucChannelInterface);
	printf("\n ChannelInterface Address :  <%s> ",pWriteData->sHeader.aucChannelAddress);
	printf("\n Acces        :  <%s> ",DevIOAcces2Text(pWriteData->sHeader.usAcces));
	printf("\n 		        :  <%s> ",DevIOFirstNLast2Text(pWriteData->sHeader.usFirstLastAcces));
	printf("\n ClientRid    :  <%u> ",pWriteData->sHeader.usClientRid);
	printf("\n Passport     :  <%s> ",pWriteData->sHeader.sPassport.sId.aucName);
	printf("\n Equipment    :  <%s> (%u)",pWriteData->aucEquipmentAddress,
											pWriteData->hEquipmentHandle);
	printf("\n Equipment parameters : <%s> ",pWriteData->aucEquipmentParameters);

	printf("\n Bloc		    :  <%s> (%u)",pWriteData->aucBlocAddress,
											pWriteData->hBlocHandle)	;
	printf("\n Bloc	parameters :  <%s> ",pWriteData->aucBlocParameters);
	printf("\n 			    :  <%s> ",DevIOIoType2Text(pWriteData->usBlocTypeIO));

	printf("\n Data Number  :  <%u> ",pWriteData->usNumberOfData);

	
	for(usCmp = 0 ; usCmp < pWriteData->usNumberOfData ; usCmp++)
	{
		printf("\n Object address     :  <%s> ",pWriteData->sObject[usCmp].aucAddress);
		printf("\n Object parameters :  <%s> ",pWriteData->sObject[usCmp].aucParameters);

		printf("\n      I/O Type     :  <%s> ",
							DevIOIoType2Text(pWriteData->sObject[usCmp].usTypeIO));
		printf("\n      Object Type  :  <%s> ",
							DevIOObjectType2Text(pWriteData->sObject[usCmp].usType));
		printf("\n      Object Handle  :  <%lu> ",
							pWriteData->sObject[usCmp].hHandle);

		DevIOGetDescription(NULL,pWriteData->sObject[usCmp].hHandle, 
											pszDescription);

		printf("\n Description <%s> ",pszDescription);

		printf("\n      Last State   :  <%s> ",
							DevIOState2Text(pWriteData->sObject[usCmp].usState));
		// on Planninge une réusite d'écriture
		pWriteData->sObject[usCmp].usState = DEVIO_OK;
		printf("\n      New State   :  <%s> ",
							DevIOState2Text(pWriteData->sObject[usCmp].usState));
		printf("\n      New Value   :  <%s> ",
							DevIOValue2Text(pWriteData->sObject[usCmp].usType,
											pWriteData->sObject[usCmp].sValue));
		GetSystemTime(&WinSystemTime);
		time(&ulTimeT);
		pWriteData->sObject[usCmp].sTime.ulTimeT = (ULONG)ulTimeT;
		// milliseconde dans la seconde 
		pWriteData->sObject[usCmp].sTime.usMs = WinSystemTime.wMilliseconds ;
		
		printf("\n      Time %lu (sec) %u (ms)",pWriteData->sObject[usCmp].sTime.ulTimeT,
												 pWriteData->sObject[usCmp].sTime.usMs) ;
	}

	if(pWriteData->sHeader.usFirstLastAcces)
	{
		// premier accès à la donnée : on l'enregistre comme TRIGGER PANNING
	}

return(usErreur);
}


USHORT DevioPlanningEquipment(PDEVIO_SRV_IOCTRL_EQUIPMENT psReqEquipment)
{
USHORT usError = DEVIO_OK;

	switch(psReqEquipment->sIoCtrl.usClass)
	{
	case DEVIO_CNX:
		psReqEquipment->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
		psReqEquipment->sHeader.sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
		psReqEquipment->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
		break;

	case DEVIO_DISCNX:
		psReqEquipment->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
		psReqEquipment->sHeader.sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		psReqEquipment->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		break;
	}

return (usError);
}



VOID main(INT Argc,CHAR *Argv[] )
{
	__try
	{
		USHORT usCmp =0 ;
		USHORT usError = DEVIO_BAD_PARAMETERS;		// par défaut : Planning pas d'arguments
		UCHAR  pszSource[DEVIO_NAME_LAYER+1];	// émetteur de la requête
		USHORT usRid;							// identifiant de la requête.
		USHORT usLength;						// longueur de la requête
		USHORT usPriority;						// priorité de la requête
		ULONG  ulId	;							// Identifiant unique de la requete.	
		PDEVIO_SRV_HEADER  pRequest;						// pointeur sur les requêtes reçues.

		// par défaut
		sDevIoContext.ulPeriodicity = 5000L ; // toutes les 5 secondes

		// l'interface est lancée par le serveur DevIO, après le DevIOStart du premier
		// client (qui est généralement le serveur OPC/DDE).
		while(usCmp < Argc)
		{
			if (_stricmp (Argv[usCmp], "-SERVER") == 0)
			{
				// les interfaces reçoivent en argument le nom du serveur auquel elles
				// doivent se connecter après obtension de leur nom d'interface -NAME xxx
				// plsuieurs serveurs peuvent être présents sur une même machine et possèdent
				// tous un nom différent
				strcpy (sDevIoContext.aucServerName, Argv[usCmp + 1]);

				usCmp += 1;
			}


			if(_stricmp(Argv[usCmp],"-NAME")==0)
			{
				// les interfaces reçoivent en argument leur nom (spécifié dans la DB
				// en configuration par l'utilisateur).
				// Ce nom doit être mémorisé.
				strcpy(sDevIoContext.aucInternalName,Argv[usCmp+1]);

				// il faut s'enregistre dans DEVIO.
				usError = DevIOOpen(sDevIoContext.aucInternalName,sDevIoContext.aucServerName);

				usCmp += 1 ;
			}

			if(_stricmp(Argv[usCmp],"-HANDLE")==0)
			{
				// les interfaces reçoivent en argument leur handle, pour information
				// Mémorisation facultative
				sDevIoContext.hHandle = atoi(Argv[usCmp+1]);
				usCmp += 1 ;
			}

			if(_stricmp(Argv[usCmp],"-NUMBER")==0)
			{
				// les interfaces reçoivent en argument leur indexe dans le type 
				// DEVIO_EQUIPMENT_INTERFACE. Pour information: mémorisation facultative
				sDevIoContext.usInterfaceNumber = atoi(Argv[usCmp+1]);
				usCmp += 1 ;
			}

			if(_stricmp(Argv[usCmp],"-PRDY")==0)
			{
				// les interfaces reçoivent en argument la période de surveillance des triggers
				// Mémorisation facultative
				sDevIoContext.ulPeriodicity = atoi(Argv[usCmp+1]);
				usCmp += 1 ;
			}

		usCmp += 1 ;	
		}

 		printf("\n DevIO Planning <%s> - H(%lu) - N(%u) DevIOOpen %s \n",
					sDevIoContext.aucInternalName,sDevIoContext.hHandle,sDevIoContext.usInterfaceNumber,
					DevIOStatus2Text(usError));


		if(!usError)
		{

			do{
				// on est déclaré dans le système DEVIO
				// on se place à l'écoute de demandes issues du serveur
				usError = DevIOReqWait(sDevIoContext.aucInternalName,
										pszSource,&usRid,&usLength,&usPriority,&ulId,
										DEVIO_REQUEST_WAIT);
				if(usError == DEVIO_OK)
				{
					// on alloue la taille
					pRequest = (PDEVIO_SRV_HEADER)DevIOMemAlloc((ULONG)usLength);

					if(pRequest)
					{
						// une requête reçue: on la lit
						usError = DevIOReqReceiveId(sDevIoContext.aucInternalName,
															pszSource,&usRid,pRequest,
															&usLength,&usPriority,ulId);
					
						if(!usError)
						{
							// on traite la demande.
							switch(usRid)
							{
							case DEVIO_RID_INIT_INTERFACE_EQUIPMENT :
								// initialisation de l'interface equipement
								DevIOPlanningInterfaceEquipmentInitialisation((PDEVIO_SRV_INIT_INTERFACE_EQ)pRequest);
								break;
							case DEVIO_RID_EQUIPMENT:	// commande d'initialisation...
								DevioPlanningEquipment((PDEVIO_SRV_IOCTRL_EQUIPMENT)pRequest);
								break;
							case DEVIO_RID_READ :
								DevIOPlanningReadData(usRid, (PDEVIO_SRV_READ)pRequest);
								break ;
							case DEVIO_RID_WRITE :
								DevIOPlanningWriteData(usRid, (PDEVIO_SRV_WRITE)pRequest);
								break ;
							case DEVIO_RID_READ_DAYTIME:		
							case DEVIO_RID_WRITE_DAYTIME:		
								// positionnement des dates et heures trigger par l'application
								break ;
							case DEVIO_RID_FILE:			
								break ;
							case DEVIO_RID_HISTORICAL:		
								break ;

							case DEVIO_RID_IOCTRL :
								break ;
							
							case DEVIO_RID_STOP :
								// arret de DevIO
								printf("\n\n Bye bye.......");
								usError = DEVIO_NO_OK; 
								break;

							default :
								// la demande est inconnue : on signale l'erreur dans le statut

								break;
							}

							if(sDevIoContext.bScreen)
							{
								printf ("\n Statut Interface %u Equipement %u ",
										pRequest->sStatus.usEquipmentInterface,
										pRequest->sStatus.usEquipment);
							}

							// On émet le compte rendu en retournant la requête complète
							DevIOReqSend(sDevIoContext.aucServerName,
												usRid,pRequest,usLength,usPriority);


						}
						
						DevIOMemFree((PVOID)pRequest);
					}
				}

			}while((usError == DEVIO_OK) || (usError == DEVIO_NO_DATA));


			// on se désenregistre de DEVIO.
			DevIOClose();

		}
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}
}
