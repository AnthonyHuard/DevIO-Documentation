

#define LEN_BUFFER_LPDU 1024


/*-- Structure CONTEXTE PAR canal ----------------*/
typedef struct _sCtxChannelVisogyr{

	
	UCHAR				aucChannelInterface[DEVIO_NAME_LAYER+1];// nom de la couche inférieure : exe RS232,TAPI
    UCHAR				aucChannelAddress[DEVIO_LEN_ADDRESS+1]; // Channel adress : COM1, COM2 or ...
	UCHAR				aucCurrentEquipmentAddress[DEVIO_LEN_ADDRESS_EQUIPMENT+1];

	BOOL bStartReponse;

	USHORT				usLenLPDUReceive; // taille du PDU associé au DATA reçue
	UCHAR				pszLPDUReceive[LEN_BUFFER_LPDU+1]; // PDU reçue


}DEVIO_CHANNEL_VISOGYR,*PDEVIO_CHANNEL_VISOGYR;

typedef struct _WISOGYRFieldReceive{
	// champs d'une trame
	CHAR				acField[MAX_PATH+1];// nom de la couche inférieure : exe RS232,TAPI
}WISOGYR_FIELD_RECEIVE, *PWISOGYR_FIELD_RECEIVE;


// struture d'informations pour les traps sur les data 
typedef struct _SnmpUnsollContexte
{
	_DEVIO_OBJECT_HANDLE	Handle;
	UCHAR	aucEquipmentAddress[DEVIO_LEN_ADDRESS_EQUIPMENT+1];
	UCHAR	aucObjectAddress[DEVIO_LEN_ADDRESS+1];
	USHORT	usObjectType;
	USHORT  usIOType;
	_DEVIO_VALUE sDefaultValue;
}SNMP_UNSOLL_CONTEXT,*P_SNMP_UNSOLL_CONTEXT;



/*-- Structure CONTEXTE PAR EQUIPEMENTS ----------------*/
typedef struct _sCtxEquipmentVisogyr{
	
	BOOL   bLog;         //False
	_DEVIO_OBJECT_HANDLE	hEquipmentHandle;  // handle de l'objet equipement
	UCHAR					aucEquipmentAddress[DEVIO_LEN_ADDRESS_EQUIPMENT+1];
	UCHAR					aucEquipmentParameters[DEVIO_LEN_PARAMETERS+1];	

	PDEVIO_SRV_IOCTRL_EQUIPMENT pUnsolDcnx;
	BOOL   bLogon;
	//requete en cour
	PVOID  pRequest; 
	USHORT usRid;
	USHORT usLength;
	USHORT usPriority;

	USHORT usEquipmentNumber;

	// sauvegarde de la requete de manière temporaire avant
	// de recopier dans le pointeur de la requete courante
	// ou de la pile
	DEVIO_MUTEX hMutexRequest; // MUTEX de protection 
						 // (pour controle entre requete du serveur/de la pile)


	//PROTOCOLE---------------------------------------------------------------------------

	ULONG	ulTimeOut;	//timeout de l'equipement
	USHORT  usMaxRetry; //nombre de reprise
	USHORT  usCurrentRetry; //nombre de reprise en cour; 
  
	USHORT				usLenLPDUSend; // taille du PDU associé au DATA émise
	UCHAR				abyLPDUSend[LEN_BUFFER_LPDU+1]; // PDU à emettre
	USHORT				usLenLPDUReceive; // taille du PDU associé au DATA reçue
	UCHAR				pszLPDUReceive[LEN_BUFFER_LPDU+1]; // PDU reçue
	USHORT              usNumberTimeout;

	
}DEVIO_EQUIP_VISOGYR,*PDEVIO_EQUIP_VISOGYR;


// structure d'informations globales de méorisation de contexte
typedef struct _sDevIoVISOGYR{
	UCHAR	aucInternalName[DEVIO_NAME_LAYER+1];	// nom symbolique de l'exécutable
	_DEVIO_OBJECT_HANDLE hIEHandle;					// handle de l'IE dans la conf
	UCHAR	aucServerName[DEVIO_NAME_LAYER+1];		// nom symbolique du serveur.
	//
	//
	ULONG	ulDefaultTimeOut;				// issu de la conf		TIME OUT
	USHORT	usDefaultMaxRetry;				// issu de la conf		MAX RETRY
	// 
	BOOL					bScreen;		// trace écran demandées
	BOOL					bLog;			// trace écrans dans fichier
	BOOL					bNapac;
	//

}DEVIO_VISOGYR_GLOBAL_INFOS,PDEVIO_VISOGYR_GLOBAL_INFOS;