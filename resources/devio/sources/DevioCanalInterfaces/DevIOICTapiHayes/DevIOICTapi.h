/***E0***********************************************************************
 *																			*
 * TECHNILOG  										        PROJET : DEVIO  *
 *																			*
 ****E1**********************************************************************
 *																			*
 *	 Nom du Module				   : Liaison Tapi	 						*
 *	 Nom du Sous Module 		   :										*
 *	 Nom du fichier 			   : DevIOICtapi.h							*
 *	 Numero de version			   : 2.00									*
 *	 Date de derniere modification : 03/06/2003								*
 *																			*
 ****E2**********************************************************************
 *																			*
 *	 Description : Ce fichier comprend définitions du module                *
 *																			*
 ****E3**********************************************************************
 * | Date		  | Ver.Rev | Auteur | Origine							  | *
 * |--------------|---------|--------|------------------------------------| *
 * | 12/06/2006	  |   0.00	|E.DECKE | Creation 						  | *
 * |			  | 		|		 |									  | *
 ****E4**********************************************************************/
#ifndef _TAPILNK_H_
	#define _TAPILNK_H_


/****************************************************************************
 *					Liste des définitions									*
 ****************************************************************************/
#define TAPI_DEFAULT_API_VERSION  0x00020000  // Version 2.0

#define TAPI_LOW_API_VERSION  0x00010003  // Version 1.3
#define	TAPI_HIGH_API_VERSION 0x00030000  // Version 3.0

#define NO_CALL		0xffff						// pas d'appel en cours..
#define ALL_LINES	0xffff						// toutes lignes TAPI MOdems

#define DEVIO_NO_INCOMING_CALL_PARAMETERS	"<SHARED>"
#define DEVIO_CALL_PREFIXE_PARAMETERS		"-PREFIXE"	// -PREFIXE placé dans les paramètres du canal..
#define DEVIO_CALL_7P_PARAMETERS			"-7P"		// -7P placé dans les paramètres du canal..

#define SEM_WAIT_CNX  60000 // temps d'attente maximal de connexion en ms (1 minute)

// structure interne de mémorisation des données globles relatives à l'interface 
// et au différents canaux gérés
typedef struct _DevIOContext{
	BOOL					bOpenError;	
	BOOL					bScreen;	
	BOOL					bAscii;
	BOOL					bLog;
	USHORT					usLastStatus;	// Statut notify sur évolution du status
	UCHAR					aucInternalName[DEVIO_NAME_LAYER+1];		// nom symbolique de l'exécutable
	UCHAR					aucServerName[DEVIO_NAME_LAYER+1];		// nom symbolique du serveur.
	_DEVIO_OBJECT_HANDLE	hHandle;				// handle du canal dans la base.
	USHORT					usNumberOfConnectionSupported; // nombre maximum de connexions supportées
	USHORT					usIdCnx ;				// IdInterne de connexion
	USHORT					usAnalyseurLigne;		// Gestion de l'affichage pour Debug
	DEVIO_SRV_INIT_INTERFACE_CHANNEL sChannelInit;  // mémorisation des paramètres dinitialisation par défaut
	DEVIO_MUTEX				hMutex	;			// sémaphore d'exclusion main / thread tapi / thread recept
	DEVIO_MUTEX				hCnxSynchrone;		// connexion synchrone
	CHAR					pszPrefixeTelephonique[DEVIO_LEN_OBJECT_PARAMETERS+1];// prefixe tééphonique.
	CHAR					achRegistryModemSubKey[DEVIO_MODEM_REGISTRY_MAX_LEN_PARAMETER+1];
	BYTE					abySigJunction[DEVIO_MAX_SIGNAL_JUNCTION]; 
	DWORD					dwSignalState;

	DWORD					dwApiVersion;	// version de TAPI.
	HLINEAPP				hLineApp;       // Handle de l'application TAPI
    HCALL					hCall;			// Handle de l'appel en cours, en tant que "communication"
											// une seule commuication à un instant T (une seule connexion)
											// à un instant T.	
	DWORD					dwThreadReceive;
	DWORD					dwThreadOpenModem;

	HANDLE					hPortCom;		// HANDLE du port virtuel WINDOWS associé à la connexion (CreateFile, WriteFile..)
    OVERLAPPED				osEcriture;		// Ecriture et réception asycnhrone sur le port série
    OVERLAPPED				osLecture;		// Ecriture et réception asycnhrone sur le port série
	BOOL					bRing	;
	BOOL					bCts	;
	BOOL					bDsr	;
	BOOL					bCd		;
	BOOL					bDtr	;
	BOOL					bRts	;
	BOOL					b7pair;

	LINEEXTENSIONID			sLineExtensionID;// Structures ID extensions de l'application TAPI
	DWORD					dwIDTapiDevices;		// Identifiant du pilote TAPI = rang dans la liste des DEVICES TAPI
	DWORD					dwNegoceVersion;		// version de TAPI pour le device.
	HLINE					hLine;					// Handle sur la ligne, en tant que "matériel" 
	USHORT					usStatusConnection;//Statut de la tentative de connexion (cf call back event TAPI
	DEVIO_SRV_CNX			sCnx;			// requête de connexion en cours..(sortante ou entrante)
	BOOL					bDcnxSrvRequest  ; // indique une déconnexion de la part du serveur
	BOOL					bCnxSrvRequest  ; // indique une connexion de la part du serveur
	BOOL					bCnxEtablished  ; // indique une connexion établie
	BOOL					bCallInProcess  ; //  connexion en cours
	BOOL					bConnection2Release; // pour toujour relacher en temps et en heure
	BOOL					bIncomingCall;

	PDEVIO_SRV_INCOMING_CALL_DESTINATION	psIncomingCallDestination;

	DEVIO_MODEM_TAPI_SETUP_REGISTRY sSetupRegistry;
	USHORT					usIndexTimerReStartLineOpen;
	USHORT					usIncomingMode;

}DEVIO_CONTEXT, *PDEVIO_CONTEXT ;


extern DEVIO_CONTEXT sDevIoContext;
extern BOOL bTestEndurance;

extern HANDLE hDevioCnxSynchrone ; // sémaphore de synchronisation sur les connexions

extern DWORD WINAPI TapiThreadHandlerMessage( LPVOID lpParameter );
extern DWORD WINAPI ThreadReceive( LPVOID lpParameter );

extern DWORD WINAPI ThreadOpenModem( LPVOID lpParameter );

extern VOID DevIOTapiNotifyStatus(USHORT usStatusConnection);
extern HANDLE DevIOTapihCall2hPortComm(HCALL hCall);
extern USHORT DevIOTapiSend( USHORT usRid, PDEVIO_SRV_SEND pSend);

extern USHORT DevIOTapiLineOpen(UCHAR aucChannelParameters[],CHAR aucTerminator[],BOOL bCnxOut);

extern USHORT	DevIOTapiDisconnection(USHORT usRid, PDEVIO_SRV_DCNX pDcnx);
extern USHORT	DevIOTapiConnectionDetected(VOID);
extern USHORT	DevIOTapiDisconnectionDetected(VOID);
extern USHORT	DevIOTapiIdleDetected(VOID);

#endif

