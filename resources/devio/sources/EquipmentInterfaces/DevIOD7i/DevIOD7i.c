/****************************************************************************
/*
/*	NOM FICHIER	:	DevIOD7i.C
/*
/*	COMMENTAIRES:	Protocole interface Base de données pour Datastream
/*
/*
/*	COMPILATION	:
/*					
/*	LIBRAIRIE	:
/*
/*	REFERENCES	:	(c)Technilog - Gif Sur Yvette - Produit déposé APP				
/*					C.THOMAS - aout 2002 
/*
/****************************************************************************/

#define _DEVIO_API_

#define INCL_BASE

#include <windows.h>

#include <math.H>			// fonction utilitaire

#include <stdio.H>			// les entrées sorties

#include <io.h>
#include <time.h>			// traitement de la date et de l'heure

#include <Odbcinst.h>
#include <Odbcss.h>
#if (_MSC_VER < 1600)
#include <Odbcver.h>
#endif

#include <sql.h>
#include <sqlext.h>

//#include "nsecure.h"		// pour la licence

#include "servren.h"
#include "serv.h"

#include "DevIO.h"
#include "DevIOKit.h"

#include "DevIOD7i.h"		// entete du protocole



DEVIO_D7I_CONTEXT	DevIoContext;	// contexte

// Handle SQL
SQLHENV		henv = NULL;	// environment	
SQLHDBC		hdbc = NULL;	// connection
SQLHSTMT	hstmt = NULL;	// statement

BOOL		bConnected = FALSE;				// true = connexion base de données OK
UCHAR		szErrorMsg[ERROR_MSG_LEN + 1];	// buffer des messages d'erreur


// enum & table des champs utiles de la table objects (dans le même ordre !)
enum e_UtilObjects // enum des objects utiles
{
	CODE,
	OBTYPE,
	OBRTYPE,
	ORG,
	LOCATION,
	LOCATION_ORG,
	CLASS,
	CLASS_ORG,
	MRC,
	LTYPE,
};

PSZ pszUtilFields[] = // tableau des champs utiles (terminée par une chaine vide !)
{
	OBJ_CODE,
	OBJ_OBTYPE,
	OBJ_OBRTYPE,
	OBJ_ORG,
	OBJ_LOCATION,
	OBJ_LOCATION_ORG,
	OBJ_CLASS,
	OBJ_CLASS_ORG
	OBJ_MRC,
	OBJ_LTYPE,
	EMPTY_STRING
};



/****************************************************************************
*																			*
*	Nom Module/Sous Module	: DevIOD7i										*
*	Nom Fonction			: DevIOD7iGetIndice								*
*																			*
*****************************************************************************
*																			*
*	Description	:															*
*		cherche l'indice d'un champ dans l'enum "e_objects"					*
*																			*
*	Entrées:																*
*		pszFieldName = nom du champ à rechercher							*
*		sNbField = nombre total de champs de la table (débute à 1)			*
*																			*
*	Sortie:																	*
*		indice du champ si info utile (0 à sNbField -1)						*
*		sNbField si info non utile											*
*																			*
*																			*
*****************************************************************************/
USHORT DevIOD7iGetIndice (PSZ pszFieldName, SHORT sNbFields)
{
SHORT	sIdx;
USHORT	usIndice;


	usIndice = sNbFields; // retourné si champ non trouvé

	for (sIdx = 0; sIdx < sNbFields; sIdx++)
	{
		// si non vide
		if (strcmp (pszUtilFields[sIdx], EMPTY_STRING))
		{
			if (!strcmp (pszUtilFields[sIdx], pszFieldName))
			{
				usIndice = sIdx; // renvoie l'indice de l'enum "e_Objects"
				break; // sors de la boucle si trouvé
			}
		}
		else // vide
		{
			// parcours complet des champs utiles
			break;
			// sors et renverra sNbFields
		}
	}


	return (usIndice);
}


/****************************************************************************
*																			*
*	Nom Module/Sous Module	: DevIOD7i										*
*	Nom Fonction			: DevIOD7iRequestReadings						*
*																			*
*****************************************************************************
*																			*
*	Description	:															*
*																			*
*	construction de la requette d'insertion de relevé de compteur	:		*
*																			*
*																			*
*****************************************************************************/
PSZ DevIOD7iRequestReadings (PSZ pszRequestReadings, PDEVIO_DATA psData)
{
UCHAR	aucReadings[FIELD_NAME_LEN + 1];


	memset (aucReadings, 0, FIELD_NAME_LEN + 1);

	// par défaut, relevé d'1 différence
	strcpy (aucReadings, REI_DIFF);

	// cherche si relevé d'une lecture
	if ((psData->aucType[0] == CH_READING_MAJ) || (psData->aucType[0] == CH_READING_MIN))
	{
		strcpy (aucReadings, REI_READING);
	}

	/*
	READINGS_INTERFACE (R5ReadingsInterface)
	REI_DATE <- psData->aucDateTime, "dd/mm/rr hh24:mi:ss" // date/heure + format
	REI_OBJECT <- psData->aucObjects[CODE] // équipement
	REI_OBTYPE <- psData->aucObjects[OBTYPE] // type d'équipement
	REI_UOM <- psData->aucAddress // unités
	aucReadings <- psData->aucBuffer // relevé (lecture ou différence)
	 */

	sprintf (
			pszRequestReadings,						// trame de la requette
			"insert into %s (%s,%s,%s,%s,%s,%s) values(to_date('%s','%s'),'%s','%s','%s','%s','%s')",
			READINGS_INTERFACE,								// table
			// champs obligatoires
			REI_DATE, REI_OBJECT, REI_OBTYPE, REI_OBJECT_ORG, REI_UOM, aucReadings,
			// champs non obligatoires

			// valeurs obligatoires
			psData->aucDateTime, DATE_TIME_FORMAT,	// date/heure + format
			psData->aucObjects[CODE],				// équipement
			psData->aucObjects[OBTYPE],				// type d'équipement
			psData->aucObjects[ORG], // 02/11/05 version 7.9 (object organisation)
			psData->aucAddress,						// unités
			psData->aucBuffer						// relevé (lecture ou différence)
			// valeurs non obligatoires

			);

	if (DevIoContext.bScreen)
		printf ("\n Size=%u Request Readings: %s", strlen(pszRequestReadings), pszRequestReadings);

	return (pszRequestReadings);
}


/****************************************************************************
*																			*
*	Nom Module/Sous Module	: DevIOD7i										*
*	Nom Fonction			: DevIOD7iRequestEvents							*
*																			*
*****************************************************************************
*																			*
*	Description	:															*
*																			*
*	construction de la requette d'insertion de l'apparition d'1 alarme:		*
*																			*
*																			*
*****************************************************************************/
PSZ DevIOD7iRequestEvents (PSZ pszRequestEvents, PDEVIO_DATA psData)
{
	/*
	EVENTS_INTERFACE (R5EventsInterface)
	EVI_TRANSTYPE <- TRANSTYPE = "A" // code action: A=ajout
	EVI_TYPE <- TYPE = "BOUL" // type d'action: job
	EVI_ENTEREDBY <- ENTEREDBY = "PROCESS" // nom du saisisseur
	EVI_STATUS <- STATUS = "DIEM" // statut du travail: DI émise
	EVI_JOBTYPE <- JOBTYPE = "CORD" // type de travail: correctif issu de DEVIO
	EVI_ORG <- psData->aucObjects[ORG] // organisation
	EVI_OBJECT <- psData->aucObjects[CODE] // équipement
	EVI_OBTYPE <- psData->aucObjects[OBTYPE] // type d'équipement
	EVI_DESC <- psData->aucBuffer // description de l'alarme
	EVI_PRIORITY <- PRIORITY = "IMME" // priorité: immediate
	EVI_REQM <- REQM = "SUPE" // code défaut: supervision
	*/

	sprintf (
			pszRequestEvents,						// trame de la requette
			"insert into %s (%s,%s,%s,%s,%s,%s,%s,%s,%s,%s,%s,%s,%s) values('%s','%s','%s','%s','%s','%s','%s','%s','%s','%s','%s','%s','%s')",
			EVENTS_INTERFACE,									// table
			// champs obligatoires
			EVI_TRANSTYPE,
			EVI_TYPE,
			EVI_ENTEREDBY,
			EVI_STATUS,
			EVI_JOBTYPE,
			EVI_ORG,
			EVI_OBJECT_ORG, // 03/11/04 salon
			EVI_OBJECT,
			EVI_OBTYPE,
			EVI_MRC, // 02/11/05 version 7.9
			EVI_DESC,
			// champs non obligatoires
			EVI_PRIORITY,
			EVI_REQM,
			// values obligatoires
			TRANSTYPE,								// code action
			TYPE,									// type d'action: job
			ENTEREDBY,								// nom du saisisseur
			STATUS,									// statut
			JOBTYPE,								// type de travail
			psData->aucObjects[ORG],				// organisation
			psData->aucObjects[ORG], // 03/11/04 salon (object organisation)
			psData->aucObjects[CODE],				// équipement
			psData->aucObjects[OBTYPE],				// type d'équipement
			psData->aucObjects[MRC], // 02/11/05 version 7.9 (service de maintenance)
			psData->aucBuffer,						// description de l'alarme
			// values non obligatoires
			PRIORITY,								// priority
			REQM									// code défaut
			);

	if (DevIoContext.bScreen)
		printf ("\n Size=%u Request Events: %s", strlen (pszRequestEvents), pszRequestEvents);

	return (pszRequestEvents);
}


/****************************************************************************
*																			*
*	Nom Module/Sous Module	: DevIOD7i										*
*	Nom Fonction			: DevIOD7iFormatDateTime						*
*																			*
*****************************************************************************
*																			*
*	Description	:															*
*																			*
*	récupère et formate date et heure locale (dd/mm/rrrr hh:mi:ss)	:		*
*																			*
*																			*
*****************************************************************************/
PSZ DevIOD7iFormatDateTime (PSZ pszDateTime)
{
time_t		TimeT;
struct tm	*psDateTime;
CHAR		achTemp[DATETIME_FIELD_LEN + 1];


	time (&TimeT); // get time as long integer
	psDateTime = localtime (&TimeT); // convert to local time

	// day: dd
	memset (achTemp, 0, DATETIME_FIELD_LEN + 1);
	sprintf (achTemp, "%0d", psDateTime->tm_mday);
	strcat (pszDateTime, achTemp); // dd
	strcat (pszDateTime, "/"); // dd/
				
	// month: mm
	memset (achTemp, 0, DATETIME_FIELD_LEN + 1);
	sprintf (achTemp, "%0d", psDateTime->tm_mon + 1); // compte de 0 à 11
	strcat (pszDateTime, achTemp); // dd/mm
	strcat (pszDateTime, "/"); // dd/mm/

	// year: rr
	memset (achTemp, 0, DATETIME_FIELD_LEN + 1);
	sprintf (achTemp, "%0d", psDateTime->tm_year + 1900); // débute à 1900
	strcat (pszDateTime, achTemp); // dd/mm/rrrr
	strcat (pszDateTime, " "); // dd/mm/rrrr 

	// hour: hh24
	memset (achTemp, 0, DATETIME_FIELD_LEN + 1);
	sprintf (achTemp, "%0d", psDateTime->tm_hour);
	strcat (pszDateTime, achTemp); // dd/mm/rrrr hh
	strcat (pszDateTime, ":"); // dd/mm/rrrr hh:

	// minute: mi
	memset (achTemp, 0, DATETIME_FIELD_LEN + 1);
	sprintf (achTemp, "%0d", psDateTime->tm_min);
	strcat (pszDateTime, achTemp); // dd/mm/rrrr hh:mi
	strcat (pszDateTime, ":"); // dd/mm/rrrr hh:mi:

	// second: ss
	memset (achTemp, 0, DATETIME_FIELD_LEN + 1);
	sprintf (achTemp, "%0d", psDateTime->tm_sec);
	strcat (pszDateTime, achTemp); // dd/mm/rrrr hh:mi:ss


	return (pszDateTime);

}


/****************************************************************************
*																			*
*	Nom Module/Sous Module	: DevIOD7i										*
*	Nom Fonction			: DevIONumberFormat								*
*																			*
*****************************************************************************
*																			*
*	Description	:															*
*																			*
*	transforme une valeur dans le format voulu (séparateur décimal):		*
*		F (français) -> un point (.)										*
*		E (english) -> une virgule (,)										*
*																			*
*																			*
*****************************************************************************/
PSZ DevIONumberFormat (PSZ pszValue, UCHAR Format,PUSHORT pusNbApresVirgule)
{
PCHAR	pSearch;
INT		iPosition;


	switch (Format)
	{
		case CH_FRENCH:
			// le séparateur décimal est un point: cherche si virgule présente
			pSearch = strchr (pszValue, CH_ENGLISH_DECIMAL);
			iPosition = pSearch - pszValue;

			if (pSearch != NULL) // virgule trouvée, remplacée par point
			{
				memcpy (&pszValue[iPosition], INT_FRENCH_DECIMAL, 1); 

			}
			break;

		case CH_ENGLISH:
			// le séparateur décimal est une virgule, cherche si point présent
			pSearch = strchr (pszValue, CH_FRENCH_DECIMAL);
			iPosition = pSearch - pszValue;

			if (pSearch != NULL) // point trouvé, remplacé par virgule
			{
				memcpy (&pszValue[iPosition], INT_ENGLISH_DECIMAL, 1);
				pszValue[iPosition+*pusNbApresVirgule+1] = 0 ; // mettre une fin de chaine après
										// le nombre de chiffre demandé derrière la virgule.

			}
			break;

		default:
			// on ne change pas la donnée
			break;
	}

	return (pszValue);
}

//CF&ED le 5/7/2004
VOID DevIOAjusteValueReelleD7i(PSZ pszAddress,DOUBLE dValRelleIn,DOUBLE *pdValRelleOut,
							   PUSHORT pusNbApresVirgule)
{
DOUBLE dVal;

	// par défaut pas de modification
	*pdValRelleOut  = dValRelleIn; 
	// par défaut = 6 chiffres après virgule
	*pusNbApresVirgule = 6 ;

	// les chronomètres sont en secondes dans DEVI/O :
	// dans les adresses : "Dh:xx"  = Compteur à diviser par 3600 => on compte des heures
	//					   "Dm:xx"	= Compteur à diviser par 60   => on compte des minutes
	//					   "Ds:xx"	= Compteur déjà en secondes   => on compte des secondes
	if ((pszAddress[0] == CH_READING_MAJ) ||
		(pszAddress[0] == CH_READING_MIN) || (pszAddress[0] == CH_DIFF_MAJ) ||
		(pszAddress[0] == CH_DIFF_MIN))
	{
		// c'est un compteur de différence ou de valeur
		if(pszAddress[1] == CH_HR)
		{
			// on passe en heures les secondes
			*pdValRelleOut = dValRelleIn / 3600.0 ;
			if(pszAddress[2] != CH_2POINTS)
			{
				// on arrondit
				dVal = *pdValRelleOut  * pow(10,(DOUBLE)atoi(&pszAddress[2])) ;
				dVal = (DOUBLE)((LONG)dVal);
				//dVal = floor (dVal);
				*pdValRelleOut  = dVal / pow(10,(DOUBLE)atoi(&pszAddress[2])) ;
				// nombre de chiffres demandés après virgule
				*pusNbApresVirgule = atoi(&pszAddress[2]);

			}
		}
		else if(pszAddress[1] == CH_MN)
		{
			// on passe en minutes les secondes
			*pdValRelleOut  = dValRelleIn / 60.0 ;
			
			if(pszAddress[2] != CH_2POINTS)
			{
				// on arrondit
				dVal = *pdValRelleOut  * pow(10,(DOUBLE)atoi(&pszAddress[2])) ;
				dVal = (DOUBLE)((LONG)dVal);
				//dVal = floor (dVal);
				*pdValRelleOut  = dVal / pow(10,(DOUBLE)atoi(&pszAddress[2])) ;
				// nombre de chiffres demandés après virgule
				*pusNbApresVirgule = atoi(&pszAddress[2]);

			}
		}
		else if(pszAddress[1] == CH_SC)
		{
			// on laisse les secondes
			
			if(pszAddress[2] != CH_2POINTS)
			{
				// on arrondit
				dVal = *pdValRelleOut  * pow(10,(DOUBLE)atoi(&pszAddress[2])) ;
				dVal = (DOUBLE)((LONG)dVal);
				//dVal = floor (dVal);
				*pdValRelleOut  = dVal / pow(10,(DOUBLE)atoi(&pszAddress[2])) ;
				// nombre de chiffres demandés après virgule
				*pusNbApresVirgule = atoi(&pszAddress[2]);

			}
		}

	}
}

BOOL DevIOValueNotZero(enum e_DEVIO_Objects usObjectType,_DEVIO_VALUE sValue)
{
BOOL bZero = FALSE ;

	switch(usObjectType)
	{
	case DEVIO_DATA_BOOL:
		if(sValue.b)
			bZero = TRUE;
		break;
	case DEVIO_DATA_BYTE:
		if(sValue.by != 0 )
			bZero = TRUE;
		break;
	case DEVIO_DATA_UCHAR:
		if(sValue.uc!= 0 )
			bZero = TRUE;
		break;
	case DEVIO_DATA_CHAR:
		if(sValue.c!= 0 )
			bZero = TRUE;
		break;
	case DEVIO_DATA_USHORT:
		if(sValue.us!= 0 )
			bZero = TRUE;
		break;
	case DEVIO_DATA_SHORT:
		if(sValue.s!= 0 )
			bZero = TRUE;
		break;
	case DEVIO_DATA_UINT:
		if(sValue.ui!= 0 )
			bZero = TRUE;
		break;
	case DEVIO_DATA_INT:
		if(sValue.i!= 0 )
			bZero = TRUE;
		break;
	case DEVIO_DATA_ULONG:
		if(sValue.ul!= 0 )
			bZero = TRUE;
		break;
	case DEVIO_DATA_LONG:
		if(sValue.l!= 0 )
			bZero = TRUE;
		break;
	case DEVIO_DATA_FLOAT:
		if(sValue.f!= 0 )
			bZero = TRUE;
		break;
	case DEVIO_DATA_DOUBLE:
		if(sValue.d!= 0 )
			bZero = TRUE;
		break;
	default:
		break;
	}

return(bZero);
}

USHORT DevIOAjusteValueD7i(enum e_DEVIO_Objects usObjectType,
						   PSZ pszAddress,
						   _DEVIO_VALUE sValue,
						   _PDEVIO_VALUE psValueAjustee,PUSHORT pusNbApresVirgule)
{
DOUBLE dValRelleIn,dValRelleOut;
USHORT usErreur = DEVIO_OK;
	// raz chaine ;

	switch(usObjectType)
	{
	case DEVIO_DATA_BOOL:
		dValRelleIn = (DOUBLE)sValue.b;
		DevIOAjusteValueReelleD7i(pszAddress,dValRelleIn,&dValRelleOut,pusNbApresVirgule);
		psValueAjustee->b = (BOOL)dValRelleOut;
		break;
	case DEVIO_DATA_BYTE:
		dValRelleIn = (DOUBLE)sValue.by;
		DevIOAjusteValueReelleD7i(pszAddress,dValRelleIn,&dValRelleOut,pusNbApresVirgule);
		psValueAjustee->by = (BYTE)dValRelleOut;
		break;
	case DEVIO_DATA_UCHAR:
		dValRelleIn = (DOUBLE)sValue.uc;
		DevIOAjusteValueReelleD7i(pszAddress,dValRelleIn,&dValRelleOut,pusNbApresVirgule);
		psValueAjustee->by = (BYTE)dValRelleOut;
		break;
	case DEVIO_DATA_CHAR:
		dValRelleIn = (DOUBLE)sValue.c;
		DevIOAjusteValueReelleD7i(pszAddress,dValRelleIn,&dValRelleOut,pusNbApresVirgule);
		psValueAjustee->c = (CHAR)dValRelleOut;
		break;
	case DEVIO_DATA_USHORT:
		dValRelleIn = (DOUBLE)sValue.us;
		DevIOAjusteValueReelleD7i(pszAddress,dValRelleIn,&dValRelleOut,pusNbApresVirgule);
		psValueAjustee->us = (USHORT)dValRelleOut;
		break;
	case DEVIO_DATA_SHORT:
		dValRelleIn = (DOUBLE)sValue.s;
		DevIOAjusteValueReelleD7i(pszAddress,dValRelleIn,&dValRelleOut,pusNbApresVirgule);
		psValueAjustee->s = (SHORT)dValRelleOut;
		break;
	case DEVIO_DATA_UINT:
		dValRelleIn = (DOUBLE)sValue.ui;
		DevIOAjusteValueReelleD7i(pszAddress,dValRelleIn,&dValRelleOut,pusNbApresVirgule);
		psValueAjustee->ui = (UINT)dValRelleOut;
		break;
	case DEVIO_DATA_INT:
		dValRelleIn = (DOUBLE)sValue.i;
		DevIOAjusteValueReelleD7i(pszAddress,dValRelleIn,&dValRelleOut,pusNbApresVirgule);
		psValueAjustee->i = (INT)dValRelleOut;
		break;
	case DEVIO_DATA_ULONG:
		dValRelleIn = (DOUBLE)sValue.ul;
		DevIOAjusteValueReelleD7i(pszAddress,dValRelleIn,&dValRelleOut,pusNbApresVirgule);
		psValueAjustee->ul = (ULONG)dValRelleOut;
		break;
	case DEVIO_DATA_LONG:
		dValRelleIn = (DOUBLE)sValue.l;
		DevIOAjusteValueReelleD7i(pszAddress,dValRelleIn,&dValRelleOut,pusNbApresVirgule);
		psValueAjustee->l = (LONG)dValRelleOut;
		break;
	case DEVIO_DATA_FLOAT:
		dValRelleIn = (DOUBLE)sValue.f;
		DevIOAjusteValueReelleD7i(pszAddress,dValRelleIn,&dValRelleOut,pusNbApresVirgule);
		psValueAjustee->f = (FLOAT)dValRelleOut;
		break;
	case DEVIO_DATA_DOUBLE:
		dValRelleIn = (DOUBLE)sValue.d;
		DevIOAjusteValueReelleD7i(pszAddress,dValRelleIn,&dValRelleOut,pusNbApresVirgule);
		psValueAjustee->d = (DOUBLE)dValRelleOut;
		break;
	case DEVIO_DATA_DAY_TIME:
	case DEVIO_DATA_STRUCTURE:
	case DEVIO_DATA_ARRAY:
	case DEVIO_DATA_STRING:
	case DEVIO_DATA_COUNTER:
	case DEVIO_DATA_CHRONOMETER:
	case DEVIO_DATA_HISTORICAL:
	case DEVIO_DATA_HISTORICALS_RECORDS:	
	case DEVIO_DATA_FILE:
	case DEVIO_DATA_PHYSICAL:
	case DEVIO_DATA_LOGICAL:
	default:
		usErreur = DEVIO_BAD_CONFIG;
		break;
	}

return(usErreur);
}

/****************************************************************************
*																			*
*	Nom Module/Sous Module	: DevIOD7i										*
*	Nom Fonction			: bDevIOD7iExecute								*
*																			*
*****************************************************************************
*																			*
*	Description	:															*
*																			*
*	Verifie si la fonction doit ecrire ou non des données					*
*																			*
*																			*
*****************************************************************************/
BOOL bDevIOD7iExecute (PDEVIO_SRV_WRITE pWriteData)
{
BOOL bReturn = FALSE;

	switch (pWriteData->sObject[0].aucAddress[0])
	{
		case CH_ALARM_MAJ:
		case CH_ALARM_MIN:
			// si c'est une alarme, de type BOOL exclusivement
			if (pWriteData->sObject[0].usType == DEVIO_DATA_BOOL)
			{
				bReturn = TRUE;
			}
			break;

		case CH_READING_MAJ:
		case CH_READING_MIN:
		case CH_DIFF_MAJ :
		case CH_DIFF_MIN:
			// si c'est un compteur, de type UINT, FLOAT exclusivement
			if ((pWriteData->sObject[0].usType == DEVIO_DATA_UINT) || (pWriteData->sObject[0].usType == DEVIO_DATA_FLOAT))
			{
				bReturn = TRUE;
			}
			break;
		
		default:
			bReturn = FALSE;
			break;
	}


	return (bReturn);
}


USHORT DevioD7iConnectSQL ()
{
USHORT usError = DEVIO_NO_OK;
SQLRETURN retcode;

	if (hstmt != NULL)
	{
		SQLFreeHandle (SQL_HANDLE_STMT, hstmt);
		hstmt = NULL;

		if (DevIoContext.bScreen)
			printf ("\n Statement handle free");
	}

	retcode = SQLConnect( hdbc,
						  (SQLCHAR*)DevIoContext.aucHostName,
						  SQL_NTS,
						  (SQLCHAR*)DevIoContext.aucUserName,
						  SQL_NTS,
						  (SQLCHAR*)DevIoContext.aucPassword,
						  SQL_NTS );

	if ((retcode != SQL_SUCCESS) && (retcode != SQL_SUCCESS_WITH_INFO))
	{
		// erreur de connexion à la base de données
		usError = DEVIO_DISCONNECTION;

		if (DevIoContext.bScreen)
		{
			SQLError(henv, hdbc, hstmt, NULL, NULL, szErrorMsg, sizeof(szErrorMsg), NULL);
			printf("\n Error SQLConnect. H=%s, U=%s, P=%s.\n Message: %s", DevIoContext.aucHostName,
																		   DevIoContext.aucUserName,
																		   DevIoContext.aucPassword,
																		   szErrorMsg );
		}
	}
	else
	{
		if (DevIoContext.bScreen)
			printf ("\n Connection SQL OK");

		hstmt = NULL;
		retcode = SQLAllocHandle (SQL_HANDLE_STMT, hdbc, &hstmt);

		if ((retcode != SQL_SUCCESS) && (retcode != SQL_SUCCESS_WITH_INFO))
		{
			// erreur allocation statement handle
			usError = DEVIO_SYSTEM_ERROR;

			if (DevIoContext.bScreen)
			{
				SQLError (henv, hdbc, hstmt, NULL, NULL, szErrorMsg, sizeof(szErrorMsg), NULL);
				printf ("\n Error SQLAllocHandle statement. Message:\n%s", szErrorMsg);
			}

			// Free the stuff we have already allocated.
			SQLDisconnect(hdbc);
		}
		else
		{
			if (DevIoContext.bScreen)
				printf ("\n Statement handle allocated");

			usError = DEVIO_EQUIPMENT_CONNECTION;
			bConnected = TRUE;
		}
	}

return (usError);
}


USHORT DevioD7IDisconnectSQL ()
{
USHORT usError = DEVIO_EQUIPMENT_DISCONNECTION;

	// FREE!! the hstmt
	if (hstmt != NULL)
	{
		SQLFreeHandle (SQL_HANDLE_STMT, hstmt);
		hstmt = NULL;

		if (DevIoContext.bScreen)
			printf ("\n Statement handle free");
	}

	// Disconnect the Connection Handle
	if (hdbc != NULL)
	{
		SQLDisconnect (hdbc);

		if (DevIoContext.bScreen)
			printf ("\n Disconnection SQL");

	}

return (usError);
}


USHORT DevIOD7iGetInfoSQL ()
{
USHORT usError = DEVIO_OK;

SQLCHAR string_val[1024];
SQLSMALLINT string_len;
SQLRETURN ret;

	/* for string values */
	ret = SQLGetInfo(hdbc,
					 SQL_DBMS_NAME, 
					 string_val,
					 sizeof(string_val),
					 &string_len);
	if (SQL_SUCCEEDED(ret))
	{
	   if (ret == SQL_SUCCESS_WITH_INFO)
		   printf("\n buffer too small, string truncated");
	   printf("\n SQLGetInfo Returned value is %s", string_val);
	}
	else
	{
	   printf("\n ERROR SQLGetInfo");
	   usError = DEVIO_NO_OK;
	}

return (usError);
}


/****************************************************************************
*																			*
*	Nom Module/Sous Module	: DevIOD7i										*
*	Nom Fonction			: DevIOD7iInterfaceStop							*
*																			*
*****************************************************************************
*																			*
*	Description	:															*
*																			*
*	écriture de données (compteurs/alarmes) dans les tables Datastream		*
*																			*
*																			*
*****************************************************************************/
USHORT DevIOD7iWriteData (PDEVIO_SRV_WRITE pWriteData)
{
USHORT			usErreur = DEVIO_OK;
USHORT			usIdx;
UCHAR			aucRequest[REQUEST_LEN + 1];
SQLRETURN		retcode;
SQLSMALLINT		sColumnCount;
SHORT			sFieldCount = 0;
SQLLEN			lRowCount;
LONG			lRecordCount = 0;
SQLUSMALLINT	usIdxField;
SQLCHAR			aucColumnName[FIELD_NAME_LEN + 1];
SQLSMALLINT		sNameLength, sDataType, sDecimalDigits, sNullable;
SQLULEN			ulColumnSize;
SQLCHAR			aucTargetValue[OBJ_DATA_LEN + 1];
SQLINTEGER		lStrLenOrInd;
INT				iPosition;
PCHAR			pSearch;
USHORT			usIndice;
PSZ				pszData;
UCHAR			aucDateTime[DATETIME_LEN +1];
UCHAR			szErrorMsg[ERROR_MSG_LEN + 1];
UCHAR			aucDescription[DEVIO_LEN_OBJECT_DESCRIPTION + 1];
PDEVIO_DATA		psDevIoData;		// données
BOOL			bExecute = FALSE;
_DEVIO_VALUE	sValueAjustee;
USHORT			usNbApresVirgule = 0;

	// initialisation des statuts en retour
	pWriteData->sHeader.sStatus.iFreeCodification = ERR_D7I_0;
	pWriteData->sHeader.sStatus.usEquipment = DEVIO_OK;
	pWriteData->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
	pWriteData->sObject[0].usState = usErreur;

	// si on pense qu'on est connecté, on vérifie qu'on l'est toujours.
	if (bConnected)
		usErreur = DevIOD7iGetInfoSQL();

	if (usErreur)
	{
		bConnected = FALSE;
		usErreur = DevioD7iConnectSQL();

		if (usErreur == DEVIO_EQUIPMENT_CONNECTION)
			usErreur = DEVIO_OK;
	}

	if (bConnected)
	{
		if (DevIoContext.bScreen)
		{
			printf ("\n\n Write data <%s>", DevIoContext.aucInternalName);	
			printf ("\n Layer        :  <%s> ", pWriteData->sHeader.aucChannelInterface);
			printf ("\n Acces        :  <%s> ", DevIOAcces2Text(pWriteData->sHeader.usAcces));
			printf ("\n ClientRid    :  <%u> ", pWriteData->sHeader.usClientRid);
			printf ("\n Passport     :  <%s> ", pWriteData->sHeader.sPassport.sId.aucName);
			printf ("\n Equipement   :  <%s> ", pWriteData->aucEquipmentAddress );
			printf ("\n Bloc         :  <%s> ", pWriteData->aucBlocAddress );
			printf ("\n              :  <%s> ", DevIOIoType2Text(pWriteData->usBlocTypeIO) );
			printf ("\n Data Number  :  <%u> ", pWriteData->usNumberOfData);

			for (usIdx = 0; usIdx < pWriteData->usNumberOfData; usIdx++)
			{
				printf ("\n Object %05u  :  <%s> ", usIdx,pWriteData->sObject[usIdx].aucAddress );

				// type d'I/O : DEVIO_INPUT, DEVIO_OUTPUT, ou DEVIO_INPUT_OUTPUT
				printf ("\n      I/O Type     :  <%s> ", DevIOIoType2Text(pWriteData->sObject[usIdx].usTypeIO) );
			
				printf ("\n      Object Type  :  <%s> ", DevIOObjectType2Text(pWriteData->sObject[usIdx].usType) );
			
				printf ("\n      Last State   :  <%s> ", DevIOState2Text(pWriteData->sObject[usIdx].usState) );

				printf ("\n      Last	Value   :  <%s> ",
						DevIOValue2Text(pWriteData->sObject[usIdx].usType,
						pWriteData->sObject[usIdx].sValue) );
			}
		}


		// verification configuration correcte
		bExecute = bDevIOD7iExecute (pWriteData);

		if (bExecute == TRUE)
		{
			// si nécessité d'écrire:
			// valeur compteur non nulle ou alarme générée (booleen = 1)
			if ((pWriteData->sObject[0].sValue.b == 1) || 
							DevIOValueNotZero(pWriteData->sObject[0].usType,
							pWriteData->sObject[0].sValue) )
			{
				// allocation de la struct de donées
				psDevIoData = (PDEVIO_DATA) MemAlloc (sizeof (DEVIO_DATA));
				
				if (psDevIoData)
				{
					memset (aucRequest, 0, REQUEST_LEN + 1);

					// construction requette de sélection des éléments de la table équipement
					sprintf (aucRequest,
							REQ_SELECT_ALL, // avec clause where simple
							OBJECTS,
							OBJ_CODE,
							pWriteData->sObject[0].aucParameters );

					if (DevIoContext.bScreen)
						printf ("\n Clause Select Request: %s", pWriteData->sObject[0].aucParameters);


					// Make sure we have a clean statment handle, but don't free it.
					if (hstmt != NULL)
					{
						retcode = SQLFreeStmt (hstmt, SQL_CLOSE);

						if ((retcode != SQL_SUCCESS) && (retcode != SQL_SUCCESS_WITH_INFO))
						{
							pWriteData->sHeader.sStatus.iFreeCodification = ERR_D7I_5;
							pWriteData->sHeader.sStatus.usEquipment = DEVIO_SYSTEM_ERROR;

							if (DevIoContext.bScreen)
							{
								SQLError (henv, hdbc, hstmt, NULL, NULL, szErrorMsg, sizeof(szErrorMsg), NULL);
								printf ("\n Error SQLFreeStmt request select. Message:\n%s", szErrorMsg);
							}
						}
					}


					// Execute the query
					retcode = SQLExecDirect (hstmt, (SQLCHAR*)aucRequest, SQL_NTS);

					if ((retcode != SQL_SUCCESS) && (retcode != SQL_SUCCESS_WITH_INFO))
					{
						usErreur = DEVIO_SYSTEM_ERROR;
						pWriteData->sHeader.sStatus.iFreeCodification = ERR_D7I_6;
						pWriteData->sHeader.sStatus.usEquipment = DEVIO_NO_OK;
						
						if (DevIoContext.bScreen)
						{
							SQLError (henv, hdbc, hstmt, NULL, NULL, szErrorMsg, sizeof(szErrorMsg), NULL);
							printf ("\n Error SQLExecDirect.\n requette: %s\n message: %s",
									aucRequest,
									szErrorMsg);
						}

					}
					else
					{
						// Make sure we only fetch one row at a time.
#if (_MSC_VER >= 1600)
						retcode = SQLSetStmtAttr(hstmt, SQL_ATTR_ROW_ARRAY_SIZE, (SQLPOINTER)1, 0);

#else
						retcode = SQLSetStmtOption(hstmt, SQL_ROWSET_SIZE, 1);
#endif

						if ((retcode != SQL_SUCCESS) && (retcode != SQL_SUCCESS_WITH_INFO))
						{
							usErreur = DEVIO_ERROR_LOAD; // erreur récup des données future
							pWriteData->sHeader.sStatus.iFreeCodification = ERR_D7I_7;
							pWriteData->sHeader.sStatus.usEquipment = DEVIO_ERROR_LOAD;

							if (DevIoContext.bScreen)
							{
								SQLError (henv, hdbc, hstmt, NULL, NULL, szErrorMsg, sizeof(szErrorMsg), NULL);
								printf ("\n Error SQLSetStmtOption; Message:\n%s", szErrorMsg);
							}
						}

						// Get the query properties (columns)
						retcode = SQLNumResultCols (hstmt, &sColumnCount); // débute à 1

						if ((retcode != SQL_SUCCESS) && (retcode != SQL_SUCCESS_WITH_INFO))
						{
							usErreur = DEVIO_ERROR_LOAD; // erreur récup nombre de champs
							pWriteData->sHeader.sStatus.iFreeCodification = ERR_D7I_7;
							pWriteData->sHeader.sStatus.usEquipment = DEVIO_ERROR_LOAD;

							if (DevIoContext.bScreen)
							{
								SQLError (henv, hdbc, hstmt, NULL, NULL, szErrorMsg, sizeof(szErrorMsg), NULL);
								printf ("\n Error SQLNumResultCols; Message:\n%s", szErrorMsg);
							}
						}
						else
						{
							sFieldCount = sColumnCount;
						}

						// Get the query properties (Records)
						retcode = SQLRowCount (hstmt, &lRowCount);
						
						if ((retcode != SQL_SUCCESS) && (retcode != SQL_SUCCESS_WITH_INFO))
						{
							// erreur récup nombre d'enregistrement
							usErreur = DEVIO_NOT_FOUND;
							pWriteData->sHeader.sStatus.iFreeCodification = ERR_D7I_9;
							pWriteData->sHeader.sStatus.usEquipment = DEVIO_NOT_FOUND;

							if (DevIoContext.bScreen)
							{
								SQLError (henv, hdbc, hstmt, NULL, NULL, szErrorMsg, sizeof(szErrorMsg), NULL);
								printf ("\n Error SQLNumResultCols; Message:\n%s", szErrorMsg);
							}
						}
						else
						{
							lRecordCount = lRowCount; // Not supported by all drivers for SELECT Statments

							if (DevIoContext.bScreen)
								printf ("\n RecordCount: %ld", lRecordCount);

							// prend le 1er enregistrement
							retcode = SQLFetch (hstmt);
							
							if ((retcode != SQL_SUCCESS) && (retcode != SQL_SUCCESS_WITH_INFO))
							{
								usErreur = DEVIO_ERROR_LOAD; // erreur récupération données
								pWriteData->sHeader.sStatus.iFreeCodification = ERR_D7I_7;
								pWriteData->sHeader.sStatus.usEquipment = DEVIO_ERROR_LOAD;

								if (DevIoContext.bScreen)
									printf ("\n Error SQLFetch: no data");
							}
							else // données trouvées: voir differents RecordCount
							{
								switch (lRecordCount)
								{
								case 1:
									// OK: 1 enregistrement !
									break;

								case 0:
									// impossible d'arriver là: retcode en erreur
									break;

								case -1:
									// SQLRowCount n'était pas supporté.
									lRecordCount = 1; // provisoirement !!!
									break;

								default:
									if (lRecordCount > 1)
									{
										usErreur = DEVIO_ILLEGAL; // plusieurs enregistrements trouvés
										pWriteData->sHeader.sStatus.iFreeCodification = ERR_D7I_9;
										pWriteData->sHeader.sStatus.usEquipment = DEVIO_ILLEGAL;
									}

									else // <-1
										usErreur = DEVIO_SYSTEM_ERROR; // problème

										pWriteData->sHeader.sStatus.iFreeCodification = ERR_D7I_9;
										pWriteData->sHeader.sStatus.usEquipment = DEVIO_SYSTEM_ERROR;

									break;
								}

							}
						}
						
						if ((lRecordCount == 1) && (!usErreur))
						{
							//if (DevIoContext.bScreen)
							//	printf ("\n sFieldCount: %d", sFieldCount);

							// récupération des infos, champs par champs
							for (usIdxField = 1; usIdxField <= sFieldCount; usIdxField++)
							{
								// stocke nom du champ dans fName
								memset (aucColumnName, 0, FIELD_NAME_LEN + 1);
								retcode = SQLDescribeCol (	hstmt,
															usIdxField,
															aucColumnName,
															sizeof(aucColumnName),
															&sNameLength,
															&sDataType,
															&ulColumnSize,
															&sDecimalDigits,
															&sNullable);

								//if (DevIoContext.bScreen)
								//	printf ("\n usIdxField= %d aucColumnName=%s", usIdxField, aucColumnName);

								if ((retcode != SQL_SUCCESS) && (retcode != SQL_SUCCESS_WITH_INFO))
								{
									usErreur = DEVIO_NOT_FOUND;
									pWriteData->sHeader.sStatus.iFreeCodification = ERR_D7I_7;
									pWriteData->sHeader.sStatus.usEquipment = DEVIO_NOT_FOUND;
					
									if (DevIoContext.bScreen)
									{
										SQLError (henv, hdbc, hstmt, NULL, NULL, szErrorMsg, sizeof(szErrorMsg), NULL);
										printf ("\n Error SQLDescribeCol. Indice=%hu. Message:\n%s",
												usIdxField,
												szErrorMsg );
									}

									break; // Leave the loop and get no more field values.
								}

								// stocke donnée du champ dans TargetValue
								lStrLenOrInd = 0;
								memset (aucTargetValue, 0, OBJ_DATA_LEN + 1);

								retcode = SQLGetData (	hstmt,
														usIdxField,
														SQL_C_CHAR,
														aucTargetValue,
														OBJ_DATA_LEN,
														&lStrLenOrInd );


								//if (DevIoContext.bScreen)
								//	printf ("\n usIdxField=%d aucTargetValue=%s lStrLenOrInd=%ld", usIdxField, aucTargetValue, lStrLenOrInd);

								if ((retcode != SQL_SUCCESS) && (retcode != SQL_SUCCESS_WITH_INFO))
								{
									usErreur = DEVIO_NOT_FOUND;
									pWriteData->sHeader.sStatus.iFreeCodification = ERR_D7I_7;
									pWriteData->sHeader.sStatus.usEquipment = DEVIO_NOT_FOUND;

									if (DevIoContext.bScreen)
									{
										SQLError (henv, hdbc, hstmt, NULL, NULL, szErrorMsg, sizeof(szErrorMsg), NULL);
										printf ("\n Error SQLGetData. Indice=%hu. Message:\n%s",
												usIdxField,
												szErrorMsg );
									}

									break; // Leave the loop and get no more field values.
								}
								else
								{
									//if (DevIoContext.bScreen)
									//	printf ("\n usIdxField=%d aucColumnName=%s aucTargetValue=%s", usIdxField, aucColumnName, aucTargetValue);

									// recherche de l'indice du champ à renseigner
									usIndice = DevIOD7iGetIndice (aucColumnName, sFieldCount);

									//if (DevIoContext.bScreen)
									//	printf ("\n usIndice: %d", usIndice);

									// indice retourné si champ non utile: sFieldCount
									if (usIndice != sFieldCount)
									{
										// nom du champ = indice dans le tableau des données
										strcpy (psDevIoData->aucObjects[usIndice], aucTargetValue);

										//if (DevIoContext.bScreen)
										//	printf ("\n usIndice=%d strcpy=%s", usIndice, aucTargetValue);

									}
								}

							}

							// si pas sorti de la boucle for par un break
							if (!usErreur) 
							{
								// verifie si effectivement 1 seul enregistrement présent
								retcode = SQLFetch (hstmt);
								if ((retcode == SQL_SUCCESS) || (retcode == SQL_SUCCESS_WITH_INFO))
								{
									// autres données trouvées donc erreur (vient de lRecordCount = -1)
									usErreur = DEVIO_ILLEGAL;
									pWriteData->sHeader.sStatus.iFreeCodification = ERR_D7I_9;
									pWriteData->sHeader.sStatus.usEquipment = DEVIO_ILLEGAL;

								}
							}
						}
					}

					// si pas d'erreur détectée
					if (!usErreur)
					{
						// récupère les infos déjà connues

						// cherche le caractère séparateur qui doit être en 1ere position, 2eme ou 3 eme
						pSearch = strchr (pWriteData->sObject[0].aucAddress, CH_2POINTS);
						iPosition = pSearch - pWriteData->sObject[0].aucAddress;

						if (pSearch != NULL) // si char séparateur 
						{
							//CF&ED : on se permet de préciser les adresses comme suit:
							// D:xxxx
							// Dh:xxxx ou Dm:xxxxx ou Ds:xxxxx,, 
							// Dhp:xxxx ou Dmp:xxxxx , avec "p" précision 

							if ((iPosition >= 1) && ((iPosition <= 3)))// est en 1ere position, 2eme ou 3 eme
							{
								// stocke char du type de donnée: r,d ou a
								strncpy (psDevIoData->aucType, pWriteData->sObject[0].aucAddress, TYPE_LEN);

								++pSearch;
								strcpy(psDevIoData->aucAddress, pSearch);

								if (strlen (pSearch) == 0)
								{
									usErreur = DEVIO_BAD_CONFIG; // erreur adressage
									pWriteData->sHeader.sStatus.iFreeCodification = ERR_D7I_8;
									pWriteData->sObject[0].usState = DEVIO_BAD_CONFIG;

									if (DevIoContext.bScreen)
										printf ("\n Error address () : %s", pWriteData->sObject[0].aucAddress);
								}
							}
							else
							{
								usErreur = DEVIO_BAD_CONFIG; // erreur adressage
								pWriteData->sHeader.sStatus.iFreeCodification = ERR_D7I_8;
								pWriteData->sObject[0].usState = DEVIO_BAD_CONFIG;

								if (DevIoContext.bScreen)
									printf ("\n Error address (separator) : %s", pWriteData->sObject[0].aucAddress);
							}
						}
						else // pas de caractère séparateur
						{
							if (strlen (pWriteData->sObject[0].aucAddress) == 1) // si 1 seul char
							{
								// erreur si le seul char n'est pas a ou A
								if ((pWriteData->sObject[0].aucAddress[0] != CH_ALARM_MAJ) &&
									(pWriteData->sObject[0].aucAddress[0] != CH_ALARM_MIN))
								{
									usErreur = DEVIO_BAD_CONFIG;
									pWriteData->sHeader.sStatus.iFreeCodification = ERR_D7I_8;
									pWriteData->sObject[0].usState = DEVIO_BAD_CONFIG;

									if (DevIoContext.bScreen)
										printf ("\n Error address (a/A) : %s", pWriteData->sObject[0].aucAddress);
								}	
								else // 1er char = a/A
								{
									// on le recopie car description ne peut etre vide !
									strcpy (psDevIoData->aucAddress, pWriteData->sObject[0].aucAddress);
								}
							}
							else
							{
								usErreur = DEVIO_BAD_CONFIG; // pas de caractère séparateur
								pWriteData->sHeader.sStatus.iFreeCodification = ERR_D7I_8;
								pWriteData->sObject[0].usState = DEVIO_BAD_CONFIG;

								if (DevIoContext.bScreen)
									printf ("\n Error address (separator) : %s", pWriteData->sObject[0].aucAddress);

							}
						}

						if (!usErreur)
						{
							// parametres (= code équipement),
							strcpy (psDevIoData->aucParameters, pWriteData->sObject[0].aucParameters);

							// date/heure
							memset (aucDateTime, 0, DATETIME_LEN +1);
							DevIOD7iFormatDateTime (aucDateTime);
							strcpy (psDevIoData->aucDateTime, aucDateTime);

							if (DevIoContext.bScreen)
								printf ("\n Date/Time system: %s", aucDateTime);

							// traitement en fonction du type de demande: 1er char du champ adresse, maj ou min
							// A = Alarme, R = compteur (lecture), D = compteur (différence)

							memset (aucRequest, 0, REQUEST_LEN + 1);

							// cas d'une alarme
							if ((pWriteData->sObject[0].aucAddress[0] == CH_ALARM_MAJ) ||
								(pWriteData->sObject[0].aucAddress[0] == CH_ALARM_MIN))
							{

								// initialise le chemin de la base DevI/O pour la description
								DevIOSetDataBasePath (DevIoContext.pszDataBase);

								// recherche de la description de la donnée dans DEVIO
								DevIOGetDescription (
													DevIoContext.aucInternalName,
													pWriteData->sObject[0].hHandle,
													aucDescription );
								
								// re alloue la bonne taille de aucBuffer
								psDevIoData = (PDEVIO_DATA) MemRealloc (psDevIoData, sizeof(DEVIO_DATA) + EVI_DESC_LEN + 1);

								if (psDevIoData)
								{
									// copie l'éventuel nom donné à l'alarme dans l'adresse
									strcpy (psDevIoData->aucBuffer, psDevIoData->aucAddress);

									// et si la description n'est pas vide
									if (strlen (aucDescription) != 0)
									{
										strcat (psDevIoData->aucBuffer, ": ");

										// récupère la description sans dépasser les EVI_DESC_LEN char 
										strncat (
												psDevIoData->aucBuffer,
												aucDescription,
												EVI_DESC_LEN - (strlen (psDevIoData->aucAddress) +1)
												);
									}
								}
								else
								{
									usErreur = DEVIO_SYSTEM_ERROR; // erreur de ré allocation
									pWriteData->sHeader.sStatus.iFreeCodification = ERR_D7I_1;
									pWriteData->sHeader.sStatus.usEquipmentInterface = DEVIO_SYSTEM_ERROR;

									if (DevIoContext.bScreen)
										printf ("\n Error re allocation memory for Events !");
								}
								
								// construction de la requette d'insertion
								DevIOD7iRequestEvents (aucRequest, psDevIoData);

							}

							// cas d'un relevé de compteur
							if ((pWriteData->sObject[0].aucAddress[0] == CH_READING_MAJ) ||
								(pWriteData->sObject[0].aucAddress[0] == CH_READING_MIN) ||
								(pWriteData->sObject[0].aucAddress[0] == CH_DIFF_MAJ) ||
								(pWriteData->sObject[0].aucAddress[0] == CH_DIFF_MIN))
							{
				
								DevIOAjusteValueD7i(pWriteData->sObject[0].usType, 
													pWriteData->sObject[0].aucAddress,
													pWriteData->sObject[0].sValue,
													&sValueAjustee,&usNbApresVirgule);

								// recherche du relevé (lecture ou différence)
								// CF&ED le 5/7/2004 pszData = DevIODecimalValue2Text (pWriteData->sObject[0].usType, pWriteData->sObject[0].sValue);
								pszData = DevIODecimalValue2Text (pWriteData->sObject[0].usType, sValueAjustee);

								// passage au format décimal anglais : . remplacée par ,
								DevIONumberFormat (pszData, CH_ENGLISH,&usNbApresVirgule);

								// re alloue la bonne taille de aucBuffer
								psDevIoData = (PDEVIO_DATA) MemRealloc (psDevIoData, sizeof(DEVIO_DATA) + strlen(pszData));

								if (psDevIoData)
								{

									strcpy (psDevIoData->aucBuffer, pszData);		   
									
									// construction de la requette d'insertion
									DevIOD7iRequestReadings (aucRequest, psDevIoData);
								}
								else
								{
									usErreur = DEVIO_SYSTEM_ERROR; // erreur de ré allocation
									pWriteData->sHeader.sStatus.iFreeCodification = ERR_D7I_1;
									pWriteData->sHeader.sStatus.usEquipmentInterface = DEVIO_SYSTEM_ERROR;

									if (DevIoContext.bScreen)
										printf ("\n Error re allocation memory for Readings !");
								}
							}
						}


						if (!usErreur && (bExecute == TRUE))
						{
							// Make sure we have a clean statment handle, but don't free it
							if (hstmt != NULL)
							{
								retcode = SQLFreeStmt (hstmt, SQL_CLOSE);

								if ((retcode != SQL_SUCCESS) && (retcode != SQL_SUCCESS_WITH_INFO))
								{
									pWriteData->sHeader.sStatus.iFreeCodification = ERR_D7I_5;
									pWriteData->sHeader.sStatus.usEquipment = DEVIO_SYSTEM_ERROR;

									if (DevIoContext.bScreen)
									{
										SQLError (henv, hdbc, hstmt, NULL, NULL, szErrorMsg, sizeof(szErrorMsg), NULL);
										printf ("\n Error SQLFreeStmt request insert. Message:\n%s", szErrorMsg);
									}
								}
							}


							// Execute the query
							retcode = SQLExecDirect (hstmt, (SQLCHAR*)aucRequest, SQL_NTS);

							if ((retcode != SQL_SUCCESS) && (retcode != SQL_SUCCESS_WITH_INFO))
							{
								usErreur = DEVIO_NO_OK;
								pWriteData->sHeader.sStatus.iFreeCodification = ERR_D7I_6;
								pWriteData->sHeader.sStatus.usEquipment = DEVIO_NO_OK;
								
								
								if (DevIoContext.bScreen)
								{
									SQLError (henv, hdbc, hstmt, NULL, NULL, szErrorMsg, sizeof(szErrorMsg), NULL);
									printf ("\n Error SQLExecDirect: \n requette= %s \n message= %s",
											aucRequest,
											szErrorMsg);
								}
							}
						}
					}

					// désallocation mémoire
					MemFree (psDevIoData);

				}
				else
				{
					usErreur = DEVIO_SYSTEM_ERROR;
					pWriteData->sHeader.sStatus.iFreeCodification = ERR_D7I_1;
					pWriteData->sHeader.sStatus.usEquipmentInterface = DEVIO_SYSTEM_ERROR;

					if (DevIoContext.bScreen)
						printf ("\n Error allocation memory !");

				}
			}
		}
		else
		{
			usErreur = DEVIO_BAD_OBJECT;
			pWriteData->sHeader.sStatus.iFreeCodification = ERR_D7I_8;
			pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
		}
	}
	else
	{
		pWriteData->sHeader.sStatus.iFreeCodification = ERR_D7I_0;
		pWriteData->sHeader.sStatus.usEquipment = DEVIO_DISCONNECTION;
		pWriteData->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
		pWriteData->sObject[0].usState = DEVIO_DISCONNECTION;
	}

	return (usErreur);
}


/****************************************************************************
*																			*
*	Nom Module/Sous Module	: DevIOD7i										*
*	Nom Fonction			: DevIOD7iInterfaceInit							*
*																			*
*****************************************************************************
*																			*
*	Description	:															*
*																			*
*	initialisation de l'interface avec Datastream							*
*																			*
*																			*
*****************************************************************************/
USHORT	DevIOD7iInterfaceInit (PDEVIO_SRV_INIT_INTERFACE_EQ pInit)
{
USHORT		usErreur = DEVIO_OK;
SQLRETURN	retcode;
UCHAR		szErrorMsg[ERROR_MSG_LEN + 1];


	// demande de visu ou non des traces
	DevIoContext.bScreen = pInit->sEquipmentInterface.bScreen;

	if (DevIoContext.bScreen)
	{
		printf ("\n\n Initialisation <%s>",DevIoContext.aucInternalName);	
		printf ("\n Data Base :  <%s> ", pInit->pszDataBase);
		printf ("\n Board     :  <%s> ", pInit->sBoard.sHeader.aucName);
		printf ("\n			 :  <%s> ", pInit->sBoard.aucParameters);				
		printf ("\n			 :  <%s> ", pInit->sBoard.aucAddress);	
		printf ("\n			 :  <%s> ", DevIOBoardType2Text(pInit->sBoard.usType));	
		printf ("\n Interface :  <%s> - H(%lu) - N(%u) ", 
				pInit->sEquipmentInterface.sHeader.aucName,
				pInit->sEquipmentInterface.sHeader.hHandle,
				pInit->usInterfaceNumber );
		printf ("\n           :  <%s> ", pInit->sEquipmentInterface.aucDirFile);
		printf ("\n			 :  <%u> ", pInit->sEquipmentInterface.usNbMaxServices);
		printf ("\n			 :  <%s> ", pInit->sEquipmentInterface.aucSlaves);
		printf ("\n			 :  <%lu> ", pInit->sEquipmentInterface.ulTimeOut);
		printf ("\n			 :  <%u> ", pInit->sEquipmentInterface.usMaxRetry);
		printf ("\n			 :  <%u> ", pInit->sEquipmentInterface.bScreen);
	}


	// initialisation des statuts en retour
	pInit->sHeader.sStatus.iFreeCodification = ERR_D7I_0;
	pInit->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
	pInit->sHeader.sStatus.usEquipment = DEVIO_OK;


	// memo du chemin de la base DevI/O
	strcpy (DevIoContext.pszDataBase, pInit->pszDataBase);

	// Allocate the ODBC environment handle
	if (!usErreur)
	{
		henv = NULL;
		retcode = SQLAllocHandle (SQL_HANDLE_ENV, SQL_NULL_HANDLE, &henv);

		if ((retcode != SQL_SUCCESS) && (retcode != SQL_SUCCESS_WITH_INFO))
		{
			// erreur allocation handle environment
			usErreur = DEVIO_SYSTEM_ERROR;
			pInit->sHeader.sStatus.iFreeCodification = ERR_D7I_3;
			pInit->sHeader.sStatus.usEquipmentInterface = DEVIO_SYSTEM_ERROR;


			if (DevIoContext.bScreen)
			{
				SQLError (henv, hdbc, hstmt, NULL, NULL, szErrorMsg, sizeof(szErrorMsg), NULL);
				printf ("\n Error SQLAllocHandle environment. Message:\n%s", szErrorMsg);
			}
		}
		else
			if (DevIoContext.bScreen)
				printf ("\n Environment handle allocated");

	}

	if (!usErreur)
	{
		retcode = SQLSetEnvAttr (henv, SQL_ATTR_ODBC_VERSION, (void*)SQL_OV_ODBC3, 0);

		if ((retcode != SQL_SUCCESS) && (retcode != SQL_SUCCESS_WITH_INFO))
		{
			// erreur attribution environment
			usErreur = DEVIO_NOT_SUPPORTED;
			pInit->sHeader.sStatus.iFreeCodification = ERR_D7I_4;
			pInit->sHeader.sStatus.usEquipmentInterface = DEVIO_NOT_SUPPORTED;

			if (DevIoContext.bScreen)
			{
				SQLError (henv, hdbc, hstmt, NULL, NULL, szErrorMsg, sizeof(szErrorMsg), NULL);
				printf ("\n Error SQLSetEnvAttr. Message:\n%s", szErrorMsg);
			}
		}
		else
			if (DevIoContext.bScreen)
				printf ("\n Environment handle attributed");
	}

	// Allocate the Connection handle;
	if (!usErreur)
	{
		hdbc = NULL;
		retcode = SQLAllocHandle (SQL_HANDLE_DBC, henv, &hdbc);

		if ((retcode != SQL_SUCCESS) && (retcode != SQL_SUCCESS_WITH_INFO))
		{
			// erreur allocation handle connection
			usErreur = DEVIO_SYSTEM_ERROR;
			pInit->sHeader.sStatus.iFreeCodification = ERR_D7I_3;
			pInit->sHeader.sStatus.usEquipmentInterface = DEVIO_SYSTEM_ERROR;

			if (DevIoContext.bScreen)
			{
				SQLError (henv, hdbc, hstmt, NULL, NULL, szErrorMsg, sizeof(szErrorMsg), NULL);
				printf ("\n Error SQLAllocHandle connection. Message:\n%s", szErrorMsg);
			}
		}
		else
			if (DevIoContext.bScreen)
				printf ("\n Connection handle allocated");
	}

return (usErreur);
}


USHORT DevIOD7iInterfaceConnect(PDEVIO_SRV_IOCTRL_EQUIPMENT psReqEquipment)
{
USHORT usError = DEVIO_OK;

	switch(psReqEquipment->sIoCtrl.usClass)
	{
	case DEVIO_CNX:
		// Make sure we are not already connected.
		if (bConnected)
		{
			usError = DEVIO_EQUIPMENT_CONNECTION;
			psReqEquipment->sHeader.sStatus.iFreeCodification = ERR_D7I_2;
			psReqEquipment->sHeader.sStatus.usEquipment = usError;
			psReqEquipment->sEquipment[0].sStatus.usEquipment = usError;

			if (DevIoContext.bScreen)
			{
				printf("\n Error: Database already connected");
			}
		}
		else
		{
			DevIOD7iGetInfoSQL();

			usError = DevioD7iConnectSQL();
			psReqEquipment->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
			psReqEquipment->sHeader.sStatus.usEquipment = usError;
			psReqEquipment->sEquipment[0].sStatus.usEquipment = usError;

			switch (usError)
			{
			case DEVIO_DISCONNECTION:
				psReqEquipment->sHeader.sStatus.iFreeCodification = ERR_D7I_2;
				break;
			case DEVIO_SYSTEM_ERROR:
				psReqEquipment->sHeader.sStatus.iFreeCodification = ERR_D7I_3;
				break;
			}

			DevIOD7iGetInfoSQL();
		}
		break;

	case DEVIO_DISCNX:
		if (bConnected)
		{
			DevIOD7iGetInfoSQL();

			usError = DevioD7IDisconnectSQL();
			psReqEquipment->sHeader.sStatus.usEquipment = usError;
			psReqEquipment->sEquipment[0].sStatus.usEquipment = usError;
			bConnected = FALSE;

			DevIOD7iGetInfoSQL();
		}
		else
		{
			if (DevIoContext.bScreen)
				printf ("\n Disconnection SQL not connected");

			usError = DEVIO_DISCONNECTION;
			psReqEquipment->sHeader.sStatus.usEquipment = usError;
			psReqEquipment->sEquipment[0].sStatus.usEquipment = usError;
		}
		break;
	}


return (usError);
}

/****************************************************************************
*																			*
*	Nom Module/Sous Module	: DevIOD7i										*
*	Nom Fonction			: DevIOD7iInterfaceStop							*
*																			*
*****************************************************************************
*																			*
*	Description	:															*
*																			*
*	fermeture de l'interface avec Datastream								*
*																			*
*																			*
*****************************************************************************/
USHORT	DevIOD7iInterfaceStop (PDEVIO_SRV_INIT_INTERFACE_EQ pStop)
{
USHORT	usErreur = DEVIO_OK;


	// Only disconnect if we are connected.
	if (!bConnected)
	{
		usErreur = DEVIO_EQUIPMENT_DISCONNECTION;
		pStop->sHeader.sStatus.iFreeCodification = ERR_D7I_2;
		pStop->sHeader.sStatus.usEquipment = usErreur;

		if (DevIoContext.bScreen)
		{
			printf ("\n Error disconnection: database not connected");
		}
	}

	else
	{
		// Free the Connection Handle
		if (hdbc != NULL)
		{
			SQLFreeHandle (SQL_HANDLE_DBC, hdbc); 
			hdbc = NULL;

			if (DevIoContext.bScreen)
				printf ("\n Connection handle free");
		}
    
		// Free the environment handle
		if (henv != NULL)
		{
			SQLFreeHandle (SQL_HANDLE_ENV, henv); 
			henv = NULL;

			if (DevIoContext.bScreen)
				printf ("\n Environment handle free");
		}

		// Ok, we are now disconnected
		bConnected = FALSE;
	}


	return (usErreur);
}

/****************************************************************************
*																			*
*	Nom Module/Sous Module	: DevIOD7i										*
*	Nom Fonction			: main											*
*																			*
*****************************************************************************
*																			*
*	Description	:															*
*																			*
*	fonction MAIN de l'interface avec Datastream							*
*																			*
*																			*
*****************************************************************************/
VOID main (INT Argc,CHAR *Argv[])
{
USHORT usCmp = 0;
USHORT usError = DEVIO_BAD_PARAMETERS;	// par défaut : simul pas d'arguments
UCHAR  pszSource[DEVIO_NAME_LAYER + 1];	// émetteur de la requête
USHORT usRid;							// identifiant de la requête.
USHORT usLength;						// longueur de la requête
USHORT usPriority;						// priorité de la requête
ULONG  ulId	;							// Identifiant unique de la requete.	
PDEVIO_SRV_HEADER pRequest;				// pointeur sur les requêtes reçues.


	// l'interface est lancée par le serveur DevIO, après le DevIOStart du premier client
	// (qui est généralement le serveur OPC/DDE)
	while (usCmp < Argc)
	{
		if (_stricmp (Argv[usCmp], "-SERVER") == 0)
		{
			// les interfaces reçoivent en argument le nom du serveur auquel elles
			// doivent se connecter après obtension de leur nom d'interface -NAME xxx
			// plsuieurs serveurs peuvent être présents sur une même machine et possèdent
			// tous un nom différent
			strcpy (DevIoContext.aucSeverName, Argv[usCmp + 1]);

			usCmp += 1;
		}

		if (_stricmp (Argv[usCmp], "-NAME") == 0)
		{
			// les interfaces reçoivent en argument leur nom 
			// (spécifié dans la DB en configuration par l'utilisateur).
			// Ce nom doit être mémorisé.
			strcpy (DevIoContext.aucInternalName, Argv[usCmp + 1]);

			// il faut s'enregistre dans DEVIO.
			usError = DevIOOpen (DevIoContext.aucInternalName, DevIoContext.aucSeverName);

			usCmp += 1;
		}

		if (_stricmp (Argv[usCmp], "-HANDLE") == 0)
		{
			// les interfaces reçoivent en argument leur handle, pour info (Mémo facultative)
			DevIoContext.hHandle = atoi (Argv[usCmp + 1]);
			usCmp += 1;
		}

		if (_stricmp (Argv[usCmp], "-NUMBER") == 0)
		{
			// les interfaces reçoivent en argument leur indexe dans le type
			// DEVIO_EQUIPMENT_INTERFACE. Pour information: mémorisation facultative
			DevIoContext.usCanalNumber = atoi (Argv[usCmp + 1]);
			usCmp += 1;
		}

		if (_stricmp (Argv[usCmp], DSN) == 0)
		{
			// les interfaces reçoivent en argument le nom du serveur de la base de données
			strcpy (DevIoContext.aucHostName, Argv[usCmp + 1]);
			usCmp += 1;
		}

		if (_stricmp (Argv[usCmp], USER) == 0)
		{
			// les interfaces reçoivent en argument le nom pour la connexion à la base
			strcpy (DevIoContext.aucUserName, Argv[usCmp + 1]);
			usCmp += 1;
		}

		if (_stricmp (Argv[usCmp], PWD) == 0)
		{
			// les interfaces reçoivent en argument le mot de passe pour la connexion à la base
			strcpy (DevIoContext.aucPassword, Argv[usCmp + 1]);
			usCmp += 1;
		}

		if (_stricmp (Argv[usCmp], SERVICE) == 0)
		{
			// les interfaces reçoivent en argument le nom du service de la base
			strcpy (DevIoContext.aucServiceName, Argv[usCmp + 1]);
			usCmp += 1;
		}

	usCmp += 1;	
	}

	printf (COPYRIGHT, VERSION);

 	printf("\n Interface Equipement <%s> - H(%lu) - N(%u) DevIOOpen %s \n",
			DevIoContext.aucInternalName,
			DevIoContext.hHandle,
			DevIoContext.usCanalNumber,
			DevIOStatus2Text(usError) );

	if ((strlen (DevIoContext.aucHostName) ==0) || (strlen (DevIoContext.aucUserName) ==0) ||
		(strlen (DevIoContext.aucPassword) ==0) || (strlen (DevIoContext.aucServiceName) ==0))
	{
		// ces parametres sont obligatoires !
		usError = DEVIO_BAD_PARAMETERS;
		
		printf ("\n %s, %s, %s, %s are necessary", DSN, USER, PWD, SERVICE);
	}

	printf ("\n %s:%s %s:%s %s:%s %s:%s",
			DSN,
			DevIoContext.aucHostName,
			USER,
			DevIoContext.aucUserName,
			PWD,
			DevIoContext.aucPassword,
			SERVICE,
			DevIoContext.aucServiceName );


	if (!usError)
	{
		do {
			// on est déclaré dans le systeme DEVIO
			// on se place à l'écoute de demandes issues du serveur
			usError = DevIOReqWait (DevIoContext.aucInternalName,
									pszSource,
									&usRid,
									&usLength,
									&usPriority,
									&ulId,
									DEVIO_REQUEST_WAIT );

			if (usError == DEVIO_OK)
			{
				// on alloue la taille
				pRequest = (PDEVIO_SRV_HEADER) DevIOMemAlloc ((ULONG)usLength);

				if (pRequest)
				{
					// une requête reçue: on la lit
					usError = DevIOReqReceiveId (DevIoContext.aucInternalName,
												 pszSource,
												 &usRid,
												 pRequest,
												 &usLength,
												 &usPriority,
												 ulId );
				
					if(DevIoContext.bScreen)
					{
						printf ("\n Receive request %u", usRid);
					}

					if (!usError)
					{
						// on traite la demande.
						switch (usRid)
						{
						case DEVIO_RID_INIT_INTERFACE_EQUIPMENT:
							// initialisation de l'interface avec Datastream
							DevIOD7iInterfaceInit ((PDEVIO_SRV_INIT_INTERFACE_EQ)pRequest);
							break;

						case DEVIO_RID_EQUIPMENT:
							DevIOD7iInterfaceConnect((PDEVIO_SRV_IOCTRL_EQUIPMENT)pRequest);
							break;

						case DEVIO_RID_WRITE:
							// demande d'écriture dans une table
							DevIOD7iWriteData ((PDEVIO_SRV_WRITE)pRequest);
							break ;

						case DEVIO_RID_STOP :
							// arret de DevIO
							DevIOD7iInterfaceStop ((PDEVIO_SRV_INIT_INTERFACE_EQ)pRequest);
							break;

						default :
							// la demande est inconnue : on signale l'erreur dans le statut
							break;
						}

						if(DevIoContext.bScreen)
						{
							printf ("\n Statut Interface %u Equipement %u",
									pRequest->sStatus.usEquipmentInterface,
									pRequest->sStatus.usEquipment);

							printf (" D7I:%d", pRequest->sStatus.iFreeCodification);
						}

						// On émet le compte rendu en retournant la requête complète
						DevIOReqSend (pszSource, usRid, pRequest, usLength, usPriority);
					}

					DevIOMemFree ((PVOID)pRequest);
				}
				else
				{
					usError = DEVIO_SYSTEM_ERROR; // erreur allocation mémoire
					pRequest->sStatus.iFreeCodification = ERR_D7I_1;
					pRequest->sStatus.usEquipmentInterface = DEVIO_SYSTEM_ERROR;
				}
			}

		} while ((usError == DEVIO_OK) || (usError == DEVIO_NO_DATA));


		// on se désenregistre de DEVIO.
		DevIOClose();

	}

}
