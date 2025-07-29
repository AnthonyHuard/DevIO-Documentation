#define CSEM_PUBLIC		1

#define TCPIP_SOCKET_CNX_REPLY 5000 // toutes les 5 secondes, reprises de connexion
#define TCPIP_MAX_SOCKET		32	// par défaut 32 sockets et réalloc par paquets de 32
#define DEVIO_HSEM_EVENT		"DVOTCPIP"
// struture d'informations globales
typedef struct _sDevIoContext{
	UCHAR aucInternalName[DEVIO_NAME_LAYER+1];	// nom symbolique de l'exécutable
	UCHAR aucServerName[DEVIO_NAME_LAYER+1];	// nom symbolique du serveur.
	_DEVIO_OBJECT_HANDLE	hHandle;			// handle du canal dans la base.
	USHORT usInterfaceNumber;					// indexe dans la base
	BOOL  bScreen;
	ULONG  ulPeriodicity;
	UCHAR auchSpoolSend[MAX_PATH+1];		// pour les réception (configuré dans le SERVER FTP)
	UCHAR auchSpoolReceive[MAX_PATH+1];	// pour les réception (configuré dans le SERVER FTP)
	UINT	uiSizePaket;
	BOOL	bZip;								// si ZIP a faire avant envoie
	USHORT  usPGP;
	BOOL	bArret;
	USHORT  usMaxEquipement;			//  nombre maximum d''equipement connectés
	USHORT  ulCnxRetry;					//  temps inter reprise de connexion sockets ms
	USHORT  usMaxFtpPut;			//  
}DEVIO_CONTEXT,PDEVIO_CONTEXT;


extern DEVIO_CONTEXT sDevIoContext;				// context du programme
extern HANDLE hDevioSemAcces;

extern PSZ DevIOPathFile2File(PSZ pszPathFileIn,PSZ pszFileOut);
extern PSZ DevIOPathFile2Path(PSZ pszPathFileIn,PSZ pszPathOut);
extern VOID DevIoFilePacketDelete(PSZ pszDirFilePacket);
extern USHORT DevIOFile2Packets(PSZ pszDirFileSource,PSZ pszDirTmp,UINT uiSizePaket,
								PULONG pulStartPacket,
								 PULONG pulNumberOfPackets,PSZ pszDirFilePacket,BOOL bScreen);
extern USHORT DevIOPackets2File(PSZ pszFilePacket,PSZ pszDirTmp,PSZ pszDirFileSource,BOOL bScreen);

extern BOOL DevIONotifyEndOfPackets(PSZ pszDirTmp,PSZ pszDirFilePacket);
extern DWORD WINAPI DevIOTCPIPSpoolFTPGet(LPVOID unused);

extern DWORD WINAPI ThreadDevIOFileIOCtrlSend(PVOID pThreadReqIoCtrl);


extern USHORT DevIoTCPIPIOControl(USHORT usRid,PDEVIO_SRV_IOCTRL pReqIoCtrl,
						  USHORT usLengthReq, USHORT usPriority);

extern USHORT DevIOTCPIPSocketInit(VOID);

extern USHORT DevIOTCPIPSendMsgSocket(USHORT usRid,PDEVIO_SRV_IOCTRL psReqIoCtrl,
						   USHORT usLength,USHORT usPriority);
extern USHORT DevIOTCPIPConnexionEquipment(PDEVIO_SRV_IOCTRL_EQUIPMENT psReqEquipment);

extern USHORT DevIOTCPIPDisConnexionEquipment(PDEVIO_SRV_IOCTRL_EQUIPMENT pReqEquipment);

extern VOID ThreadFreeHandle();

extern USHORT ThreadRegisterActivity(HANDLE hThread,PDEVIO_SRV_IOCTRL psReqIoCtrl,
						   USHORT usLength);

extern VOID	DeleteAllFile(uacDirFile);
