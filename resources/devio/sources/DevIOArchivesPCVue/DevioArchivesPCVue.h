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



// taille des messages d'erreur SQL
#define LEN_SQL_ERROR_MESSAGE	4096
// taille d'une requete
#define LEN_REQUEST				1024
// taille dela table
#define LEN_TABLE_NAME			64

// format date/heure
#define	DATE_TIME_FORMAT	"dd/mm/rr hh24:mi:ss"
// requete d'archives
#define EVENT_REQUEST		"insert into %s " \
							"(Chrono,LogList,EvtNumber,EvtTitle,Name,Value,ValueT,Quality,AlarmLevel,AlarmState,UserComment,Threshold,NumParam,TextParam) " \
							"values(%I64d,'DEVIO',0,'','%s',%f,'%s',192,0,%d,'',0,0,'')"
#define TREND_REQUEST		"insert into %s " \
							"(Chrono,Name,Value,Quality) " \
							"values(%I64u,'%s',%f,192)"
#define SELECT_REQUEST      "SELECT %s FROM %s WHERE %s = '%s'"
#define UPDATE_REQUEST		"UPDATE %s SET %s = '%02u/%02u/%04u %02u:%s:%s',%s = '%s',%s = '%s',%s = '%s',%s = '%s',%s = '%s',%s = '%s',%s = '%s' WHERE %s = '%s'"


// separateur de champs
#define FIELD_SEPARATOR		"\t"
#define CH_END_LINE			'\n'
#define	BEGIN_VALUE			'<'		


// connexion
#define CST_DSN	"BaseArchives"
#define	CST_UID	""
#define CST_PWD	""

// base
#define TABLE_NAME		"TableArchives"
#define TABLE_REAL_TIME "TableRealTime"

struct ArchPCVue {
	FILETIME Chrono;
	char ValueT[256];
	char Name[41];
	USHORT usTypeRecord;
	float Value;
	int AlarmState;
};

#endif