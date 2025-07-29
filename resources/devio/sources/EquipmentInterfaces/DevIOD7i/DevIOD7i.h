/***E0***********************************************************************
/*																			*
/*	TECHNILOG															    *
/*																			*
/***E1***********************************************************************
/*																			*
/*	Nom du Module                 : DevIOD7i								*
/*	Nom du Sous Module            : 									    *
/*	Nom du fichier                : DevIOD7i.h								*
/*	Numero de version             : 0.01							        *
/*	Date de derniere modification : /08/2002								*
/*																			*
/***E2***********************************************************************
/*	                                                                        *
/*	Description:															*
/*																			*
/*		contient les définitions des structures, des fonctions				*
/*		et des constantes utilisées par les fichiers du protocole			*
/*																			*
/***E3***********************************************************************
/*	| Date         | Ver.Rev | Auteur | Origine                           |	*
/*	|--------------|---------|--------|-----------------------------------|	*
/*	|   /08/2002   |   V.00  |	CT 	  | Creation pour DEVIO	              |	*
/*	|              |         |        |                                   |	*
/****E4**********************************************************************/


#ifndef __DevIOD7i_H
#define __DevIOD7i_H


/****************************************************************************
/*	DEFINITION DES CONSTANTES
/****************************************************************************/

// constantes de tailles maxi
#define SERVICE_NAME_LEN	8		// service de la base de données
#define HOST_NAME_LEN		16		// serveur de la base de données
#define USER_NAME_LEN		12		// nom de la connexion à la base
#define PASSWORD_LEN		12		// mot de passe de la connexion à la base
#define REQUEST_LEN			1024	// requette
#define DATETIME_FIELD_LEN	4		// champ composant la date/heure dans struct "tm"
#define DATETIME_LEN		19		// champs complet date/heure (dd/mm/yyyy hh:mm:ss)
#define INTERFACE_LEN		1		// def de l'interface (1 lettre)
#define FIELD_NAME_LEN		19		// nom de champ des tables utiles
#define EVI_DESC_LEN		80		// taille description events dans base oracle
#define ERROR_MSG_LEN		4096	// messages d'erreurs
#define TYPE_LEN			1		// caractère type de la sortie D7i: r,d ou a

// constantes de programmation
#define CH_ALARM_MAJ		'A'						// alarme A majuscule
#define CH_READING_MAJ		'R'						// lecture R majuscule
#define CH_DIFF_MAJ			'D'						// différence D majuscule
#define CH_ALARM_MIN		'a'						// alarme a minuscule
#define CH_READING_MIN		'r'						// lecture r minuscule
#define CH_DIFF_MIN			'd'						// différence d minuscule
#define CH_2POINTS			':'						// caractère séparateur
#define	DATE_TIME_FORMAT	"dd/mm/rr hh24:mi:ss"	// format date/heure
#define EMPTY_STRING		""						//  vide
//#define NB_FIELDS_OBJECTS	65						// nd de champs dans table objects
#define NB_FIELDS_OBJECTS	123						// nd de champs dans table objects

#define COPYRIGHT			"\nCOPYRIGHT TECHNILOG 2002, DevIOD7i version %s\n"
#define VERSION				"1.0"	// version du protocole

#define CH_HR			'h'						// différence ou lecture en heures
#define CH_MN			'm'						// différence ou lecture en minutes
#define CH_SC			's'						// différence ou lecture en secondes

// requette de sélection: select CHAMPS from TABLE where CHAMP='%s'
#define REQ_SELECT_ALL		"select * from %s where %s='%s'"
#define REQ_SIMPLE_SELECT	"select %s from %s where %s='%s'"


// constantes pour la fonction de transformation du séparateur décimal
#define CH_ENGLISH			'E'
#define CH_FRENCH			'F'
#define CH_ENGLISH_DECIMAL	','
#define CH_FRENCH_DECIMAL	'.'
#define INT_ENGLISH_DECIMAL	","
#define	INT_FRENCH_DECIMAL	"."


// ligne de commande
#define DSN		"-DSN"		// data source name
#define	USER	"-USER"		// utiliisateur
#define PWD		"-PWD"		// mot de passe
#define	SERVICE	"-SERVICE"	// service


// constantes relatives à la table "r5EventsInterface"
#define EVENTS_INTERFACE	"R5EventsInterface"	// nom de la table
#define EVI_TRANSTYPE		"EVI_TRANSTYPE"		// code action (A=ajout, U=mise à jour)
#define EVI_TYPE			"EVI_TYPE"			// type
#define EVI_STATUS			"EVI_STATUS"		// statut de la demande
#define EVI_JOBTYPE			"EVI_JOBTYPE"		// type de travail
#define EVI_ENTEREDBY		"EVI_ENTEREDBY"		// saisi par
#define EVI_ORG				"EVI_ORG"			// organisation
#define EVI_OBJECT			"EVI_OBJECT"		// équipement
#define EVI_OBTYPE			"EVI_OBTYPE"		// type d'équipement
#define EVI_DESC			"EVI_DESC"			// description ordre de travail
#define EVI_PRIORITY		"EVI_PRIORITY"		// priorité
#define EVI_REQM			"EVI_REQM"			// code défaut
#define EVI_TARGET			"EVI_TARGET"		// date/heure cible
#define EVI_SOURCESYSTEM	"EVI_SOURCESYSTEM"	// nom de la source
#define EVI_SOURCECODE		"EVI_SOURCECODE"	// code de la source
#define EVI_DATE			"EVI_DATE"			// date/heure
#define EVI_OBJECT_ORG		"EVI_OBJECT_ORG"	// organisation de l'équipement
#define EVI_LOCATION		"EVI_LOCATION"		// emplacement équipement
#define EVI_LOCATION_ORG	"EVI_LOCATION_ORG"	// organisation de la localisation
#define EVI_MRC				"EVI_MRC"			// département
#define EVI_LTYPE			"EVI_LTYPE"			// type L
#define EVI_ISSTYPE			"EVI_ISSTYPE"		// type iss
#define EVI_FIXED			"EVI_FIXED"			// fixed
#define EVI_REPORTED		"EVI_REPORTED"		// date/heure déclaration
#define EVI_STANDWORK		"EVI_STANDWORK"		// OT standart
#define EVI_CODE			"EVI_CODE"			// code ordre de travail
#define EVI_CLASS			"EVI_CLASS"			// classe de l'équipement
#define EVI_CLASS_ORG		"EVI_CLASS_ORG"		// organisation de la classe
#define EVI_PARENT			"EVI_PARENT"		// OT secondaire
#define EVI_COSTCODE		"EVI_COSTCODE"		// code d'imputation
#define EVI_CAUSE			"EVI_CAUSE"			// code de cause
#define EVI_FAILURE			"EVI_FAILURE"		// code de panne
#define EVI_ACTION			"EVI_ACTION"		// code d'action
#define EVI_ORIGIN			"EVI_ORIGIN"		// demandé par


// constantes relatives à la table "r5ReadingsInterface"
#define READINGS_INTERFACE	"R5ReadingsInterface"	// nom de la table
#define REI_CREATED			"REI_CREATED"			// date/heure de création (système)
#define REI_SOURCESYSTEM	"REI_SOURCESYSTEM"		// nom de la source
#define REI_SOURCECODE		"REI_SOURCECODE"		// code de la source
#define REI_METER			"REI_METER"				// unité du relevé (compteur physique)
#define REI_DATE			"REI_DATE"				// date/heure du relevé *
#define REI_READING			"REI_READING"			// relevé d'1 lecture (ou rei_diff) *
#define REI_OBTYPE			"REI_OBTYPE"			// type de l'objet *
#define REI_OBRTYPE			"REI_OBRTYPE"			// type de l'objet R
#define REI_OBJECT			"REI_OBJECT"			// équipement *
#define REI_DIFF			"REI_DIFF"				// relevé d'1 différence (ou rei_reading) *
#define REI_UOM				"REI_UOM"				// unité du relevé *
#define REI_CALCUOM			"REI_CALCUOM"			// calculé
#define REI_RECORDED		"REI_RECORDED"			// date d'enregistrement
#define REI_OBJECT_ORG		"REI_OBJECT_ORG"		// organisation équipement
#define REI_USER			"REI_USER"				// utilisateur
#define REI_ORG				"REI_ORG"				// organisation

// constantes relatives à la table "r5objects"
#define OBJ_DATA_LEN		30					// taille max données utiles
#define OBJECTS				"R5OBJECTS"			// nom de la table
#define OBJ_CODE			"OBJ_CODE"			// code équipement
#define OBJ_OBTYPE			"OBJ_OBTYPE"		// type d'équipement
#define OBJ_OBRTYPE			"OBJ_OBRTYPE"		// type d'équipement R
#define OBJ_ORG				"OBJ_ORG"			// organisation
#define OBJ_LOCATION		"OBJ_LOCATION"		// localisation de l'équipement
#define OBJ_LOCATION_ORG	"OBJ_LOCATION_ORG"	// organisation de la localisation
#define OBJ_CLASS			"OBJ_CLASS"			// classe de l'équipement
#define OBJ_CLASS_ORG		"OBJ_CLASS_ORG"		// organisation de la classe
#define OBJ_MRC				"OBJ_MRC"			// département
#define OBJ_LTYPE			"OBJ_LTYPE"			// type L


// constantes imposées POUR Datastream
#define ENTEREDBY		"PROCESS"	// nom du saisisseur
#define JOBTYPE			"CORD"		// type de travail: correctif issu de DEVIO
#define STATUS			"DIEM"		// statut du travail: DI émise
#define PRIORITY		"IMME"		// priorité immediate
#define REQM			"SUPE"		// code_defaut: supervision
// constantes imposées PAR Datastream
#define TYPE			"BOUL"	// travail type
#define TRANSTYPE		"A"		// type d'action: A=ajout
#define ISSTYPE			"V"		// type iss
#define FIXED			"V"		// fixed


/****************************************************************************
/*	DEFINITION DES ERREURS
/****************************************************************************/

#define ERROR_1	"\n Error initialisation: database already connected"

enum e_DEVIO_D7I_STATUS
{
	ERR_D7I_0,	// D7I OK !
	ERR_D7I_1,	// Erreur (re)allocation memoire
	ERR_D7I_2,	// Erreur connexion base de donnees
	ERR_D7I_3,	// Erreur allocation de handle
	ERR_D7I_4,	// Erreur attribution environnement
	ERR_D7I_5,	// Erreur nettoyage handle (statment)
	ERR_D7I_6,	// Erreur execution requette
	ERR_D7I_7,	// Erreur recuperation de donnees
	ERR_D7I_8,	// Erreur adressage de donnees
	ERR_D7I_9,	// Erreur nombre d'enregistrements dans la base
	ERR_D7I_10	// Erreur inconnue
};


/****************************************************************************
/*	DEFINITION DES STRUCTURES
/****************************************************************************/

typedef struct s_DevIoContext
{
_DEVIO_OBJECT_HANDLE	hHandle;					// handle de l'interface eqpt dans la base
UCHAR		aucInternalName[DEVIO_NAME_LAYER + 1];	// nom symbolique configurée pour l'interface
UCHAR		aucSeverName[DEVIO_NAME_LAYER + 1];		// nom symbolique du serveur.
USHORT		usCanalNumber;							// index du canal dans la base
UCHAR		aucHostName[HOST_NAME_LEN +1];			// server name
UCHAR		aucUserName[USER_NAME_LEN + 1];			// user name
UCHAR		aucPassword[PASSWORD_LEN + 1];			// password	
UCHAR		aucServiceName[SERVICE_NAME_LEN + 1];	// service name
BOOL        bScreen;								// trace écran ou non issue du serveur
CHAR		pszDataBase[MAX_PATH + 1];				// chemin base DevI/O
}DEVIO_D7I_CONTEXT,*PDEVIO_D7I_CONTEXT;


typedef struct s_devIoData
{
UCHAR	aucType[TYPE_LEN + 1];
UCHAR	aucAddress[DEVIO_LEN_ADDRESS + 1];					// adresse eqpt
UCHAR	aucParameters[DEVIO_LEN_OBJECT_PARAMETERS];			// paramètre eqpt
UCHAR	aucDateTime[DATETIME_LEN + 1];						// date heure
UCHAR	aucObjects[NB_FIELDS_OBJECTS][OBJ_DATA_LEN + 1];	// données extraites
UCHAR	aucBuffer[1];										// relevé (compteur) ou
}															// description (alarme)
DEVIO_DATA,*PDEVIO_DATA;



/****************************************************************************
/*	DECLARATION DES FONCTIONS
/****************************************************************************/



#endif