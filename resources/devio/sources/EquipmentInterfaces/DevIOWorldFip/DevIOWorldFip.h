/***E0***********************************************************************
/*																			*
/*	TECHNILOG															    *
/*																			*
/***E1***********************************************************************
/*																			*
/*	Nom du Module                 : DevIOWorldFip							*
/*	Nom du Sous Module            : 									    *
/*	Nom du fichier                : DevIOWorlfFip.h							*
/*	Numero de version             : 0.01							        *
/*	Date de derniere modification : /05/2002								*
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
/*	|   /05/2002   |   V.00  |	CT 	  | Creation pour DEVIO	              |	*
/*	|              |         |        |                                   |	*
/****E4**********************************************************************/

#ifndef __DevIOWorldFip_H
#define __DevIOWorldFip_H


/****************************************************************************
/*	DECLARATION DES INCLUDE (COMMUNS)
/****************************************************************************/

// include DevIO
#include "DevIO.h"
#include "DevIOKit.h"

// include FIP
#include "kufdm.h"


/****************************************************************************
/*	DEFINITION DES CONSTANTES
/****************************************************************************/

// Constantes relatives à la configuration FIP
#define NBMAX_BYTES_TRAME		126	// nb max d'octets dans 1 trame
#define NBMAX_ID_FIP_AELE		128	// nb max Identifiant par service AE/LE
#define NBMAX_ID_APERIODIQUES	30	// nb max Identifiants apériodiques 
#define TAILLE_MAX_TRAME_FIP	126	// taille max d'une trame periodique
#define TAILLE_MAX_TRAME_AP		255 // taille max d'1 trame aperiodique
#define FIP_VAR_SYNCHRO_CORRECT	2	// compte rendu synchro correcte
#define FIP_VAR_SYNCHRO_INVALID	3	// compte rendu synchro invalide ou time out		
#define FIP_VAR_SYNCHRO_LOST	4	// compte rendu synchro perdue
#define	NBMAX_CONTEXTE			20	// nb max contextes = nb de cartes (1->20)
#define NBMAX_AELE				10	// nb max service AE/LE par carte (0->9)
#define NBMAX_ID_BA				255	// nb max Id dans un bus arbitreur
#define VAR_SYNCHRO				0	// type variable de synchronisation
#define VAR_PROD				1	// type variable de production
#define VAR_CONSO				2	// type variable de consommation
#define VAR_REMOTE				0	// variable remote
#define VAR_LOCAL				1	// variable locale
#define IMAGE_NR_POSITION		3	// position de la variable en relation avec images AE/LE
#define NO_MPS_RQA				0	// demande MPS aperiodique non autorisée
#define MPS_RQA					1	// demande MPS aperiodique MPS autorisée
#define CHANNEL_NR				0
#define ADDRESS_ID_MAX		0xFFFF	// adresse identifiant la plus haute
#define MAX_VALUE_SUBSCRIBER	255	// nb max d'abonné sur le réseau
#define MAX_VALUE_PRIORITY		1
#define DEF_PERIOD_MPS_MINI		50	// période de scrutation périodique par défaut et mini
#define DEF_ID_SYNCHRO		0x9801	// id de synchro par défaut
#define DEF_SUBSCRIBER			0	// abonné par défaut: n° 0
#define TIME_T_SLOT_62			62
#define TIME_T_SLOT_250			250
#define TIME_T_SLOT_625			625
#define TIME_T_SLOT_2500		2500
#define TIME_T_SLOT_100			100
#define TIME_T_SLOT_400			400
#define TIME_T_SLOT_1000		1000
#define TIME_T_SLOT_4000		4000
#define TIME_T_SLOT_50			50
#define TIME_T_SLOT_200			200
#define TIME_T_SLOT_500			500
#define TIME_T_SLOT_2000		2000
#define VENDOR_NAME				"ALSTOM"
#define MODEL_NAME				"FDM NT Driver "
#define VENDOR_FIELD			"multi cartes"
#define REVISION			0x02
#define RANG_BA					0
#define LABEL_BA			0x300
#define	TIME_OUT_MAX		6000	// attente maxi des var perio ou non, prod et conso
#define TIME_SLEEP			1000	// attente pour fin thread ou fonctions FIP


// ligne de commande
#define NB_CARTES			"-NB_CARTES"	// nb de cartes
#define NB_AELE				"-NB_AELE"		// nb de ser vices AE/LE par carte
#define	ID_SYNCHRO			"-ID_SYNCHRO"	// identifiant de synchronisation
#define PERIODE_MPS			"-PERIODE_MPS"	// période de scrutation
#define SUBSCRIBER			"-SUBSCRIBER"	// n° abonné
#define FIP_MODE			"-FIP_MODE"		// mode de transmission du reseau
#define TIME_T_SLOT			"-TIME_TSLOT"	// unite de temps liee au mode
#define BA					"-BA"			// bus arbitreur
#define ASCII				"-ASCII"		// trame ascii

// comparaison de caractères
#define CH_SEPARATEUR		'/'		// caractère séparateur des parametres
#define	CH_PERIODIQUE_MAJ	'P'		// caractère maj de début d'un message périodique
#define	CH_APERIODIQUE_MAJ	'A'		// caractère maj de début d'un message apériodique
#define	CH_PERIODIQUE_MIN	'p'		// caractère min de début d'un message périodique
#define	CH_APERIODIQUE_MIN	'a'		// caractère min de début d'un message apériodique

// programmation
#define TAILLE_MAX_ADDRESS	6		// taille max d'une adresse (bloc ou donnée seule)
#define	TAILLE_MAX_ID		4		// taille max en octet d'un identificateur
#define TAILLE_RANG_AELE	1		// taille du rang AE/LE
#define	NBMAX_THREAD		2		// nb max Thread (synchro + reception)
#define NBMIN_CONTEXTE		1		// nb mini carte FIP
#define N_RANG_MINI			1		// numéro du rang mini
#define MILLISECONDES *1000			// temps saisis en ms pour transfo en µs
#define COPYRIGHT			"\nCOPYRIGHT TECHNILOG 2002, DevIOFip version %s\n"
#define VERSION				"1.0"	// version du protocole


// Tableau contenant les handles retournés par DevIOCreateThread
HANDLE  ThreadId[NBMAX_THREAD];
DWORD	dwThreadId[NBMAX_THREAD];


/****************************************************************************
/*	DEFINITION DES ERREURS
/****************************************************************************/

enum e_DEVIO_FIP_STATUS
{
	ERR_FIP_0,	// FIP OK !
	ERR_FIP_1,	// Erreur ouverture driver FIP (handle de carte)
	ERR_FIP_2,	// Erreur creation service AE/LE
	ERR_FIP_3,	// Erreur arret service AE/LE
	ERR_FIP_4,	// Erreur suppression service AE/LE
	ERR_FIP_5,	// Erreur creation identifiant dans AE/LE
	ERR_FIP_6,	// Erreur adresse carte
	ERR_FIP_7,	// Erreur demarrage service AE/LE
	ERR_FIP_8,	// Erreur creation variable de synchro
	ERR_FIP_9,	// Erreur creation contexte production non periodique
	ERR_FIP_10,	// Erreur identifiant inconnu
	ERR_FIP_11,	// Erreur adresse identifiant FIP
	ERR_FIP_12,	// Erreur ecriture donnees periodiques
	ERR_FIP_13,	// Erreur configurationn des donnees
	ERR_FIP_14, // Erreur de contexte
	ERR_FIP_15,	// Erreur arret Bus Arbitreur
	ERR_FIP_16,	// Erreur statut Bus Arbitreur
	ERR_FIP_17,	// Erreur allocation memoire
	ERR_FIP_18,	// Erreur creation contexte consommation non periodique
	ERR_FIP_19,	// Erreur suppression contexte production periodique
	ERR_FIP_20,	// Erreur suppression contexte consommation periodique
	ERR_FIP_21,	// Erreur initialisation sur gestion redondance des temps des variables MPS (périodiques)
	ERR_FIP_22,	// Erreur creation thread de synchro
	ERR_FIP_23,	// Erreur fermeture reseau
	ERR_FIP_24,	// Erreur lecture donnees periodiques
	ERR_FIP_25,	// Erreur creation thread de reception des variables periodiques
	ERR_FIP_26,	// Erreur initialisation réseau FIP
	ERR_FIP_27,	// Erreur parametrage Bus Arbitreur
	ERR_FIP_28,	// Erreur creation Bus Arbitreur
	ERR_FIP_29,	// Erreur demarrage Bus Arbitreur
	ERR_FIP_30,	// Erreur emission message apériodique
	ERR_FIP_31,	// Erreur reception message apériodique
	ERR_FIP_32,	// Erreur message apériodique en timeout
	ERR_FIP_33,	// Erreur suppression de thread
	ERR_FIP_34, // Erreur taille de la trame
	ERR_FIP_35	// autre erreur
};


/****************************************************************************
/*	DEFINITION DES STRUCTURES
/****************************************************************************/

// struct de messages en lecture apériodique (consommation)
typedef struct _sConsommation
{
	CHAR	achId[TAILLE_MAX_ID + 1];			// identifiant du msg
	HANDLE	hDevice;							// référence handle sur la carte
	INT		iNoContextMsgFipConso;				// n° de contexte du msg conso FIP
	K_FDM_MSG_RECEIVED k_fdm_msg_received;		// struct réception Apériodique
	FDM_MESSAGING_TO_REC fdm_messaging_to_rec;	// struct contexte Aperiodique
}CONSOMMATION[NBMAX_ID_APERIODIQUES]; 


// struct de messages en écriture apériodique (production)
typedef struct _sProduction
{
	CHAR	achId[TAILLE_MAX_ID + 1];			// identifiant du msg
	HANDLE	hDevice;							// référence handle sur la carte
	INT		iNoContextMsgFipProd;				// n° de contexte du msg prod FIP
	K_FDM_MSG_TO_SEND k_fdm_msg_to_send;		// struct émission Apériodique
	FDM_MESSAGING_TO_SEND fdm_messaging_to_send;// struct contexte Aperiodique
}PRODUCTION[NBMAX_ID_APERIODIQUES];


// struct de messages périodiques (lecture/écriture)
typedef struct _sPeriodique
{
	CHAR	achId[TAILLE_MAX_ID + 1];					// identifiant du msg
	FDM_XAE	ParametresVariable;							// struct contexte périodique
	USHORT	usRangAELE;									// rang AE/LE
	CHAR	achTrameEcriture[TAILLE_MAX_TRAME_FIP + 1];	// trame d'écriture mémorisée
	UCHAR	aucDevioAdressId[DEVIO_LEN_ADDRESS_EQUIPMENT + 1];	// memo de la chaine adresse pour recherche
}PERIODIQUE[NBMAX_ID_FIP_AELE * NBMAX_AELE];


// struct d'info de la carte FIP (sera indicée de 1 à 20)
typedef struct _sCarteFip
{
	HANDLE			hHandleCarteFip;				// handle de la carte
	USHORT			usCptVarConso;					// compteur ID consommés
	USHORT			usCptVarProd;					// compteur ID produits
	USHORT			usCptVarPerio;					// compteur ID périodiques
	CONSOMMATION	sConso;							// struct de msg consommés apériodiques
	PRODUCTION		sProd;							// struct de msg produits apériodiques
	PERIODIQUE		sPerio;							// struct de msg périodiques
	BOOL			bServiceAELE[NBMAX_AELE];			// services AE/LE démarés (TRUE)
}CARTE_FIP,*PCARTE_FIP;


// strut d'informations globales
typedef struct _DevIoContext
{
	USHORT		usNbMaxContexte;					// n° de contexte pour la config des cartes FIP
	USHORT		usNbMaxAELE;						// nb max service AE/LE par carte 
	UCHAR		aucInternalName[DEVIO_NAME_LAYER+1];// nom symbolique configurée pour l'interface
	UCHAR		aucSeverName[DEVIO_NAME_LAYER+1];	// nom symbolique du serveur.
	_DEVIO_OBJECT_HANDLE	hHandle;				// handle de l'interface eqpt dans la base
	PCARTE_FIP	pCarteFip;							// struct de la carte FIP
	USHORT		usCanalNumber;						// index du canal dans la base
	USHORT		usNbThread;							// nombre de thread en cours pour la carte
	HANDLE		hEventVarSynchro;					// Handle event pour synchro thread
	HANDLE		hExitInterfaceFIP;					// Handle sortie de synchro des thread
	BOOL		bBusArbitreur;						// vrai: utilisation d'un Bus Arbitreur
	BOOL		bAscii;								// vrai: trames codées en ascii
	BOOL        bScreen;							// demande de trace écran ou non issue du serveur
	USHORT		usIdSynchro;						// identifiant de synchronisation
	USHORT		usPeriodeMPS;						// période de scrutation variables périodiques
	USHORT		usSubscriber;						// n° abonné
	USHORT		usFipMode;							// mode de fonctionnement du reseau
}DEVIO_CONTEXT,PDEVIO_CONTEXT;


// struct de configuration de fip pour les réseaux
struct
{
	FDM_CONFIGURATION_SOFT	U_soft;		// struct FIP de conf soft
	FDM_CONFIGURATION_HARD	U_hard;		// struct FIP de conf hard
	FDM_IDENTIFICATION		U_ident;	// struct FIP d'identification	
}sConfig;

extern DEVIO_CONTEXT DevIoContext;	// context de la simulation


// pour test et simulation du temps de cycle du thread lecture/ecriture
extern USHORT usAttenteReadWrite;

/****************************************************************************
/*	DECLARATION DES FONCTIONS
/****************************************************************************/

//	DevIOFipRead.c
USHORT DevIOReadData (PDEVIO_SRV_READ pReadData);
USHORT DevIOFipConsommateurAperiodique (PDEVIO_SRV_READ pReadData);
USHORT DevIOFipReadAperiodique (PDEVIO_SRV_READ pReadData);
USHORT DevIOFipConsommateurPeriodique (PDEVIO_SRV_READ pReadData);
USHORT DevIOFipReadPeriodique (PDEVIO_SRV_READ pReadData);
VOID WINAPI DevIOFipCompletionRoutineReadAperiodique (DWORD dwErrorCode, DWORD dwNbOfBytesTransfered, LPOVERLAPPED lpOverlapped);


//	DevIOFipWrite.c
USHORT DevIOWriteData (PDEVIO_SRV_WRITE pWriteData);
USHORT DevIOFipProducteurAperiodique (PDEVIO_SRV_WRITE pWriteData);
USHORT DevIOFipWriteAperiodique (PDEVIO_SRV_WRITE pWriteData);
USHORT DevIOFipProducteurPeriodique (PDEVIO_SRV_WRITE pWriteData);
USHORT DevIOFipWritePeriodique (PDEVIO_SRV_WRITE pWriteData);
VOID WINAPI DevIOFipCompletionRoutineWriteAperiodique (DWORD dwErrorCode, DWORD dwNbOfBytesTransfered, LPOVERLAPPED	lpOverlapped);


//	DevIOFipUtilities.c
VOID DevIOFipAffichage (VOID);
USHORT DevIOTypeLength(USHORT usType);
DWORD WINAPI DevIOThreadFipReception (LPVOID unused);
USHORT DevIOFipReception (USHORT usAdrCarte);
DWORD WINAPI DevIOThreadVarFipSynchro (LPVOID unused);
VOID WINAPI DevIOFipCompletionRoutineSynchro (DWORD	dwErrorCode, DWORD CompteRendu, LPOVERLAPPED lpOverlapped);
USHORT DevIOFipContext (USHORT usAdrEquipement);
USHORT DevIOFipModeList (USHORT usMode, USHORT *usTimeTSlot);
DWORD DevIOFipGetLastError();

#endif