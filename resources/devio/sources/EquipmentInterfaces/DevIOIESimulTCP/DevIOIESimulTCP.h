/***E0***********************************************************************
 *                                                                          *
 * TECHNILOG															    *
 *                                                                          *
 ****E1**********************************************************************
 *                                                                          *
 *   Nom du Module                 : IE Simul TCP							*
 *   Nom du fichier                : DevIOIESimulTCP.h                      *
 *   Numero de version             : 0.01                                   *
 *   Date de derniere modification : 09/02/04                               *
 *                                                                          *
 ****E2**********************************************************************
 *                                                                          *
 *   Description :														    *
 *				                                                            *
 *                                                                          *
 ****E3**********************************************************************
 * | Date         | Ver.Rev | Auteur | Origine                            | *
 * |--------------|---------|--------|------------------------------------| *
 * | 09/02/04     |   0.00  |  SM    | Creation                           | *
 * |              |         |        |                                    | *
 ****E4**********************************************************************
 * | Date         | Ver.Rev | Verificateur				                  | *
 * |--------------|---------|---------------------------------------------| *
 * | 00/00/00     |   0.00  |  ED                                     	  | *
 * |              |         |                                             | *
 ****E5**********************************************************************
 *                                                                          *
 * Liste des fonctions du fichier :                                         *
 *                                                                          *
 ****E6**********************************************************************/

 /****************************************************************************
 *                    Liste des Declarations globales                       *
 ****************************************************************************/
// VERSION
#define IE_VERSION "IE SIMUL TCP V1.00"
#define NULL_SIGNALS 0, 0, 0, 0, 0, 0

typedef struct _sDevIoContext{
	UCHAR	aucInternalName[DEVIO_NAME_LAYER+1];	// nom symbolique de l'exécutable
	UCHAR	aucServerName[DEVIO_NAME_LAYER+1];	// nom symbolique du serveur.
	_DEVIO_OBJECT_HANDLE hHandle;				// Handle devio de l'interface
	USHORT	usInterfaceNumber;					// indexe dans la base
	BOOL	bScreen;
	USHORT	usTimeoutResponse;					// Délai de réponse avant Timeout
	USHORT	usTimeoutSession;					// Délai de session avant Timeout
	USHORT	usTimeoutInact;						// Délai d'inactivité avant Timeout
	BOOL	bServer;							// True = Interface serveur
	ULONG	ulCnxID;							// Handle de connexion
	USHORT	usPort;								// Port d'écoute pr serveur / de cnx pr client
	BOOL    bAutomCnx;
}DEVIO_CONTEXT,PDEVIO_CONTEXT;

/****************************************************************************
 *                    Code des fonctions                                    *
 ****************************************************************************/
VOID SicamCallbackRecv( S_RECEIVE );
