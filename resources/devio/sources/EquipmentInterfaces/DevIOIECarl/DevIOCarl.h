/***E0***********************************************************************
*																			*
*	TECHNILOG																*
*																			*
****E1***********************************************************************
*																			*
*	Nom du Module					: DevIOIECarl							*
*	Nom du fichier					: DevIOCarl.h							*
*	Numero de version				: 1.00									*
*	Date de derniere modification	: XX/02/2005							*
*																			*
****E2***********************************************************************
*																			*
*	Description :															*
*																			*
*	contient les définitions des structures, des fonctions					*
*	et des constantes utilisées par les fichiers du protocole				*
*																			*
*																			*
****E3***********************************************************************
* | Date         | Ver.Rev | Auteur | Origine                             |	*
* |--------------|---------|--------|-------------------------------------|	*
* | XX/02/2005   |   1.00  |  CT    | Creation                            |	*
* |              |         |        |                                     |	*
****E4***********************************************************************
*																			*
*	Liste des fonctions du fichier :										*
*																			*
*																			*
*																			*
*																			*
*****E5*********************************************************************/

#ifndef __DevIOCarl_H
#define __DevIOCarl_H



// certains define se trouvent egalement dans le code de l'active X !!!



#define VERSION						"Technilog - DevIO / DevioIECarl V1.0"

// noms des fichiers CARL
#define ALARM_FILE					"TRF_ALM"	// fichier de donnees de type alarme
#define MEASURE_FILE				"TRF_MEAS"	// fichier de tonnees de type mesures
#define ASCII_EXTENSION				".EXT"		// extension fichiers de donnees
#define RES_EXTENSION				".RES"		// extension fichiers de reservation d'acces

// fiches description de fichier
#define DESC_MEASURE_FILE			"CARLTRF,MEASURE1.0,"	// debut fiche description du fichier des mesures
#define DESC_ALARM_FILE				"CARLTRF,ALARM1.0,"		// debut fiche description du fichier des alarmes
#define DESC_FILE_END				",DevIO"				// fin de la fiche description

// reservation de fichiers
#define RES_FREE					"FREE" // mot clef fichier de reservation: libre
#define RES_LOCK					"LOCK" // mot clef fichier de reservation: reserve

// constantes de tailles maxi
#define LEN_DATE					8	// date sous la forme YYYYMMDD
#define LEN_TIME					6	// heure sous la forme HHMMSS
#define LEN_INTEGER_PART			9	// chiffres possibles avant la virgule d'une mesure
#define LEN_DECIMAL_PART			9	// chiffres possibles apres la virgule d'une mesure
#define LEN_BUFFER_RES				20	// buffer de reservation dans le fichier .res
#define LEN_BUFFER_RES_APPLICATION	60	// buffer du nom de l'application dans le fichier .res

#define LEN_MEASURE_POINT			20	// taille point de mesure
#define LEN_MEASURE_VALUE			21	// taille mesure en valeur
#define LEN_MEASURE_VARIATION		21	// taille mesure en variation
#define LEN_MEASURE_CORRECTION		1	// taille mouvelent de correction
#define LEN_MEASURE_LINKS			1	// taille mise a jour liens
#define LEN_ALARM_POINT				20	// taille point principal de l'alarme
#define LEN_ALARM_MATRICULE			20	// taille matricule de l'alarme
#define LEN_ALARM_CODE				20	// taille code de l'alarme

#define MAX_MEASURE					999999999.999999999

// taille des buffers de donnees
#define LEN_BUFFER_MEASURE			LEN_MEASURE_POINT + LEN_DATE + LEN_TIME + LEN_MEASURE_VALUE + LEN_MEASURE_VARIATION + LEN_MEASURE_CORRECTION + LEN_MEASURE_LINKS // buffer d'une mesure
#define LEN_BUFFER_ALARM			LEN_ALARM_POINT + LEN_ALARM_MATRICULE + LEN_ALARM_CODE + LEN_DATE + LEN_TIME // buffer d'une alarme


#define CH_EMPTY_BUFFER				' ' // complement des espaces non utilises des buffers
#define CH_DECIMAL_SEP				'.' // virgule d'un reel
#define CH_SEP						'|' // caractere separateur

// mnemoniques (debut)
#define DEF_ALARM_MNEMO				"ALARME_" // mnemo devant l'adresse d'une alarme
#define DEF_MEASURE_MNEMO			"MESURE_" // mnemo devant l'adresse d'une mesure

// type de mesure
#define CH_VALUE_MEASURE			'R' // mesure en valeur
#define CH_VARIATION_MEASURE		'D' // mesure en variation



typedef struct s_DevIOCarlContext
{
_DEVIO_OBJECT_HANDLE	hHandle;				// handle de l'interface eqpt dans la base
UCHAR	aucInternalName[DEVIO_NAME_LAYER + 1];	// nom symbolique configurée pour l'interface
UCHAR	aucSeverName[DEVIO_NAME_LAYER + 1];		// nom symbolique du serveur.
USHORT	usCanalNumber;							// index du canal dans la base
BOOL	bScreen;								// trace écran ou non issue du serveur
CHAR	acDevioDataBase[MAX_PATH + 1];			// chemin de la base devio
UCHAR	aucPathCarlFiles[MAX_PATH + 1];			// chemin des fichiers de CARL
}S_DEVIO_CARL_CONTEXT, *PS_DEVIO_CARL_CONTEXT;



#endif