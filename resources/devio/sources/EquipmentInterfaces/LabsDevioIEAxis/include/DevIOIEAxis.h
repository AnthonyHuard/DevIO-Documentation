//**************************************************************************//
//																			//
// LabsDevioIEAxis.exe														//
//																			//	
//**************************************************************************//
//																			//
// NOM DU FICHIER: LabsDevioIEAxis.c										//
//																			//	
//**************************************************************************//								
//																			//
// COMMENTAIRES:															//
//																			//
// Fichier interfaces API AXIS sous requetes HTTP.							//
//																			//
// Fonction commandes URL par HTTP											//
//																			//
//**************************************************************************//
//																			//
// COMPILATION :															//
//																			//
// LIBRAIRIE   :	Standard Windows										//										
//																			//		
// REFERENCES  :															//
//																			//
//**************************************************************************//
//																			//
// (c) LABS Electronic S.A. - Le Roeuls -    			19/05/2005			//
//	Produit déposé LABS S.A													//
//																			//
// AUTEUR: J.RITOU	(technilog)												//
//																			//
//**************************************************************************//





// struture d'informations globales
typedef struct _sDevioCppHttp{
	UCHAR  aucUser[64];
	UCHAR  aucPwd[64];
	UCHAR  aucCamera[50];
	USHORT usPort;
	USHORT usNumCam;
	UCHAR  aucParamAccess[64];
}DEVIO_CPP_HTTP,*PDEVIO_CPP_HTTP;



// struture d'informations globales
typedef struct _sDevIoContext{
	UCHAR aucInternalName[DEVIO_NAME_LAYER+1];	// nom symbolique de l'exécutable
	UCHAR aucServerName[DEVIO_NAME_LAYER+1];	// nom symbolique du serveur.
	_DEVIO_OBJECT_HANDLE	hHandle;			// handle du canal dans la base.
	USHORT	usInterfaceNumber;					// indexe dans la base
	BOOL	bScreen;
	ULONG	ulPeriodicity;
	BOOL	bSpool;
	UCHAR	auchSpoolSend[MAX_PATH+1];			// pour les réception (configuré dans le SERVER HTTP)
	UCHAR	auchSpoolReceive[MAX_PATH+1];		// pour les réception (configuré dans le SERVER HTTP)
	UINT	uiSizePaket;
	USHORT	usSizeChunk;
	BOOL	bZip;								// si ZIP a faire avant envoie
	USHORT  usPGP;
	BOOL	bArret;
}DEVIO_CONTEXT,*PDEVIO_CONTEXT;

typedef struct _sDevIoURL{
	UCHAR aucUrl[200];	//pointeur sur les URL.
}DEVIO_URL,*PDEVIO_URL;

// struture d'informations globales
typedef struct _sDevIoREPLAY{
	_DEVIO_OBJECT_HANDLE hEquipmentHandle;
	USHORT usNumberURL;     //Nombre d'url enregistrer.
	PDEVIO_URL pDevioUrl;	//pointeur sur les URL.
	USHORT usNumberMaxURL;  //Nombre Maximum d'Url.
	BOOL   bStart;          //Flag qui signifie si on peut sauvegarder
}DEVIO_REPLAY,*PDEVIO_REPLAY;
