/***E0***********************************************************************
/*																			*
/*	TECHNILOG															    *
/*																			*
/***E1***********************************************************************
/*																			*
/*	Nom du Module                 : DevIOIEODBC								*
/*	Nom du Sous Module            : 									    *
/*	Nom du fichier                : DevIOIEODBC.h							*
/*	Numero de version             : 1.1										*
/*	Date de derniere modification : /09/2006								*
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
/*	|   /07/2004   |   V.00  |	ET 	  | Creation pour DEVIO	              |	*
/*	|              |         |        |                                   |	*
/*	|--------------|---------|--------|-----------------------------------|	*
/*	|   /09/2006   |   V1.1  |	MM 	  | Modification                      |	*
/*	|              |         |        |                                   |	*
/****E4**********************************************************************/


#ifndef __DevIOIEODBC_H
#define __DevIOIEODBC_H


/****************************************************************************
/*	DEFINITION DES CONSTANTES
/****************************************************************************/

#define COPYRIGHT			"\nCOPYRIGHT TECHNILOG 1999-2004, DevIOIEODBC version"
#define VERSION				"1.1 \n"	// version du protocole

#define MAX_NB_ODBC_EQUIPMENT 16	// Nombre maxi d'équipements connectés simultanément

enum e_DEVIO_FIP_STATUS
{
	ERR_DevIOIEODBC_0,	// ODBC OK !
	ERR_DevIOIEODBC_1,	// Erreur (re)allocation memoire
	ERR_DevIOIEODBC_2,	// Erreur connexion base de donnees
	ERR_DevIOIEODBC_3,	// Erreur allocation de handle
	ERR_DevIOIEODBC_4,	// Erreur attribution environnement
	ERR_DevIOIEODBC_5,	// Erreur nettoyage handle (statment)
	ERR_DevIOIEODBC_6,	// Erreur execution requette
	ERR_DevIOIEODBC_7,	// Erreur recuperation de donnees
	ERR_DevIOIEODBC_8,	// Erreur adressage de donnees
	ERR_DevIOIEODBC_9,	// Erreur nombre d'enregistrements dans la base
	ERR_DevIOIEODBC_10,	// Erreur Type de donné illégale
	ERR_DevIOIEODBC_11,	// Erreur selection choisit impossible 
	ERR_DevIOIEODBC_12	// Erreur abscence de connection 

};

typedef enum e_DEVIOIEODBC_MODE
{
	DEVIOIEODBC_MODE_ROW,
	DEVIOIEODBC_MODE_COLUMN,
	DEVIOIEODBC_MODE_LAST
}
DEVIOIEODBC_MODE;

// constantes de tailles maxi
#define USER_NAME_LEN		12		// nom de la connexion à la base
#define PASSWORD_LEN		12		// mot de passe de la connexion à la base
#define SQL_REQUEST_LEN		1024	// requette

#define SQL_DATA_LEN		256		// taille max données utiles

// ligne de commande
#define	USER	"-USER"		// utiliisateur
#define PWD		"-PWD"		// mot de passe

#define TABLE_NAME			"-N"	// nom de la table
#define COL_ADDR			"-A"	// nom de la colonne contenant les adresses des variables
#define COL_VAL				"-V"	// nom de la colonne contenant les valeurs des variables
#define ROW_SEL				"-R"	// selection de la ligne contenant les variables
#define ROW_LAST			"-L"	// nom de la colonne pour trier la dernière ligne contenant les variables
#define ROW_LAST_COL		"-LC"	// nom des colonnes à inserer
#define ROW_LAST_VAL		"-LV"	// valeurs des colonnes à inserer
#define COL_TIME			"-T"	// nom de la colonne contenant les dates des variables
#define COL_TIME_FORMAT		"-TF"	// format des dates des variables
#define COL_TIME_READONLY	"-TRO"	// la colonne contenant les dates des variables est en lecture seule
#define COL_TIME_WRITEONLY	"-TWO"	// la colonne contenant les dates des variables est en ecriture seule

#define DEFAULT_TIME_FORMAT "%d/%m/%Y %H:%M:%S" // format par défaut des dates des variables

/****************************************************************************
/*	DEFINITION DES ERREURS
/****************************************************************************/

/****************************************************************************
/*	DEFINITION DES STRUCTURES
/****************************************************************************/

typedef struct s_DevIoContext
{
_DEVIO_OBJECT_HANDLE	hHandle;					// handle de l'interface eqpt dans la base
UCHAR		aucServerName[DEVIO_NAME_LAYER + 1];	// nom symbolique du serveur.
UCHAR		aucInternalName[DEVIO_NAME_LAYER + 1];	// nom symbolique configurée pour l'interface
USHORT		usCanalNumber;							// index du canal dans la base
BOOL        bScreen;								// trace écran ou non issue du serveur
CHAR		pszDataBase[MAX_PATH + 1];				// chemin base DevI/O
}
S_DEVIO_CONTEXT;

typedef struct s_DevIoBase
{
BOOL		connected;								// indicateur de connexion
UCHAR		aucAddressBase[DEVIO_LEN_ADDRESS+1];	// adresse de la base
_DEVIO_OBJECT_HANDLE	hHandle;					// handle de la base de donnés dans la base Devio
//liaison avec ODBC
ULONG		ulTimeOut;								// TimeOut
UCHAR		aucUserName[USER_NAME_LEN + 1];			// user name
UCHAR		aucPassword[PASSWORD_LEN + 1];			// password	
// Handle SQL
SQLHENV		henv;	// environment	
SQLHDBC		hdbc;	// connection
SQLHSTMT	hstmt;	// statement
}
S_DEVIO_BASE, *P_DEVIO_BASE;

typedef struct {
	S_DEVIO_BASE sDevioBase[MAX_NB_ODBC_EQUIPMENT];
}BASE_EQUIPEMENT, *PBASE_EQUIPEMENT;

typedef struct s_DevIoODBCReadWriteInit
{
BOOL				bOk;
_DEVIO_TIME			sTime;
P_DEVIO_BASE		pEquipment;
UCHAR				pcTableName[DEVIO_LEN_PARAMETERS + 1];
UCHAR				pcColumnAddress[DEVIO_LEN_PARAMETERS + 1];
UCHAR				pcColumnValue[DEVIO_LEN_PARAMETERS + 1];
UCHAR				pcRowSelection[DEVIO_LEN_PARAMETERS + 1];
UCHAR				pcRowLastOrder[DEVIO_LEN_PARAMETERS + 1];
UCHAR				pcRowLastColumns[DEVIO_LEN_PARAMETERS + 1];
UCHAR				pcRowLastValues[DEVIO_LEN_PARAMETERS + 1];
UCHAR				pcColumnTime[DEVIO_LEN_PARAMETERS + 1];
UCHAR				pcColumnTimeFormat[DEVIO_LEN_PARAMETERS + 1];
DEVIOIEODBC_MODE	eMode;
BOOL				bUseColumnTimeForWrite;
BOOL				bUseColumnTimeForRead;
}
DEVIOODBC_READ_WRITE_INIT, *PDEVIOODBC_READ_WRITE_INIT;

#endif
