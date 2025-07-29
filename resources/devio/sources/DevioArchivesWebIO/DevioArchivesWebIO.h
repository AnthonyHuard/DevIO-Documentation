/***E0***********************************************************************
*																			*
*	TECHNILOG																*
*																			*
****E1***********************************************************************
*																			*
*	Nom du Module					: XXXX									*
*	Nom du fichier					: X.c									*
*	Numero de version				: 0.00									*
*	Date de derniere modification	: XX/XX/20XX							*
*																			*
****E2***********************************************************************
*																			*
*	Description :															*
*																			*
*																			*
*																			*
*																			*
****E3***********************************************************************
* | Date         | Ver.Rev | Auteur | Origine                             |	*
* |--------------|---------|--------|-------------------------------------|	*
* | XX/XX/20XX   |   0.00  |  CT    | Creation                            |	*
* |              |         |        |                                     |	*
****E4***********************************************************************
*																			*
*	Liste des fonctions du fichier :										*
*																			*
*																			*
*																			*
*																			*
*****E5*********************************************************************/


#ifndef _APIARCH_DLL
	#define _APIARCH_DLL

#if !defined(_APIARCH_)
	#ifdef APIARCH_DLL
		#define APIARCH
	#else
		#define APIARCH __declspec(dllimport) // Fonctions importées
	#endif
#else
    #define 	APIARCH __declspec(dllexport) // Fonctions exportées
#endif


typedef struct archiveWebIO
{
	CHAR		szName[DEVIO_LEN_OBJECT_LONG_NAME+1];
	struct tm*	psAcquHorodate;
	USHORT		usMilliSeconds;
	CHAR		szNumericValue[DEVIO_LEN_ARCHIVE_VALUE_ASCII+1];
	USHORT		usState;
	USHORT		usType;
}DEVIO_ARCHIVE_WEBIO,*PDEVIO_ARCHIVE_WEBIO; 



// taille des messages d'erreur SQL
#define LEN_SQL_ERROR_MESSAGE	4096
// taille d'une requete
#define LEN_REQUEST				1024
// taille dela table
#define LEN_TABLE_NAME			64

// format date/heure
#define	DATE_TIME_FORMAT	"dd/mm/rr hh24:mi:ss"
// requete d'archives
#define ARCHIVE_REQUEST		"insert into %s (%s,%s,%s,%s,%s,%s) values('%s','%s','%s',%s, %s, %d)"
#define UPDATE_REQUEST		"UPDATE %s SET %s=%s, %s=%s, %s=%d WHERE %s='%s' and %s='%s' and %s='%s'"


// separateur de champs
#define FIELD_SEPARATOR		"\t"
#define CH_END_LINE			'\n'
#define	BEGIN_VALUE			'<'		


// connexion
#define CST_DSN	"BaseArchives"
#define	CST_UID	""
#define CST_PWD	""

// base
#define TABLE_HISTO		"Historiques"
#define TABLE_REAL_TIME "TempsReels"
#define COL_SERVEUR_SOURCE	"\"DevIOServerId\""
#define COL_MNEMO_EQ		"\"EquipmentMnemonic\""
#define COL_NOM_VAR			"\"VariableMnemonic\""
#define COL_DATE_ACQU		"\"AcquisitionDate\""
#define COL_VAL_NUMERIC		"\"Value\""
#define COL_STATUT			"\"Status\""

#endif
