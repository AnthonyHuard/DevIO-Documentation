//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 01 69 18 73 00				                  |
//                      Fax:   01 69 07 85 53					              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2003					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------
#ifndef _H_DEVIOIEDLLUTW_H_
#define _H_DEVIOIEDLLUTW_H_

#ifdef WIN32
    #if !defined(_DEVIO_UTWDLL_)
		#define 	DEVIO_UTWDLL  _declspec(dllimport) 
    #else
		#define 	DEVIO_UTWDLL  _declspec(dllexport) 
    #endif
#else
	#define 		DEVIO_UTWDLL
#endif

/******************************************************************************/
/**																		     **/
/** FILE NAME: DEVIOIEDLLUTW.H		V1.0									 **/	
/**																		     **/
/**   COMMENTS:															     **/
/**																		     **/
/**   Fichier d'interface entre les couches UNI-TE (Interface d'échange DEVIO**/
/**   et les couche Liaison / réseau UNITELWAY (Maître, esclave, ETHERNET)	 **/
/**																			 **/
/**		Serveur DevIO 
/**		-------------------------------									     
/**		IE DevIO : DevIOIEUNI_TE.exe
/**		-------------------------------
/**		IEDLL :    DevIOIEDLLUtwMaster.dll ou DevIOIEDLLUtwSlave.dll
/**		-------------------------------
/**		IC DevIO : DevIOICRs232.exe ou DevIOICTapi.exe
/**																		     **/
/**   LIBRAIRY:																 **/
/**																			 **/
/**   Définition des données et fonctions relatives à l'intègration des      **/
/**   DLL	:																 **/
/**																			 **/
/**		WINDOWS :		DEVIOIEDLLUtwMaster (.lib)	(.DLL)					 **/
/**																		     **/
/**   REFERENCES  :														     **/
/**																		     **/
/** (c) Technilog - Gif Sur Yvette -				      2004-				 **/
/**--------------------------------------------------------------------------**/																	
/**	Historicals Informations :												 **/
/**	23/08/2004	Création en vue de la laison Maître							 **/
/******************************************************************************/
#define MAX_LEN_PDU				512		

// structure associée aux demandes d'émission de données (PDU) encodées.
// structure associée à la mémorisation des infos associées à une requête issue de la couche supérieure
// application (UNI-TE).
// plusieurs requêtes peuvent être en attente sur une même station. On n'emet une requête que
// si l'on a eu réponse à la requête précédente

typedef struct _DevIoIEDLLSend{
	PVOID				pNext;		// réservé au DLl UTW : les sélecting peuvent être en file..
	USHORT				usRid;		// pour interpréter le psServerDevIORequest en retour, pour
									// la couche application. initialiser par l'IE UNI-TE
	USHORT				usLength;	// 
									// 
	USHORT				usPriority;	// 
									// 

	PDEVIO_SRV_HEADER	psServerDevIORequest;	// pour association des requêtes serveur, initialiser par l'IE UNI-TE
	UCHAR				aucEquipmentCallAddress[DEVIO_LEN_CALL_ADDRESS+1];
	UCHAR				aucEquipmentAddress[DEVIO_LEN_ADDRESS_EQUIPMENT+1];
	UCHAR				aucEquipmentParameters[DEVIO_LEN_PARAMETERS+1];
	UCHAR				aucChannelInterface[DEVIO_LEN_ADDRESS+1];
	UCHAR				aucChannelAddress[DEVIO_LEN_ADDRESS+1];
	BOOL				bResponse;
	USHORT				usPDULen; // taille du PDU associé au DATA, initialiser par l'IE UNI-TE
	UCHAR				aucPDU[MAX_LEN_PDU]; // PDU à emettre, initialiser par l'IE UNI-TE
	BYTE				byCodeRequete;		 // si différent de 0 = code de la requête cliente
											 // et le PDU est un PDU de réponse
											 // si 0, le PDU est un PDU de question	
	BYTE				byIdQuestionReponse; // pour association des question réponses
											 // au niveau liaison / réseau	: initialiser par l'IE UNI-TE
	BOOL				bProcess;			 // réservé à la DLL : indique si la trame a été transmise sur la com
	ULONG				ulTimePutInFifo;	 // TimeT au moment du stockage
	BOOL				bDNS;				 // =1 => Données émise sans acquittement UNI-TE en retour
	BOOL				bSlave2Slave;		 // Le PDU est totalement construit car il provient d'un esclave
	USHORT				usRetryCounter;		 // comptage des reprises en cours
	ULONG				ulControlFlag;
}DEVIOIEDLLSENDRECEIVE, *PDEVIOIEDLLSENDRECEIVE;

// fonction call back (localisée dans l'IE) utile à la réception des PDU (data), 
// issues de la DLL.
typedef USHORT (*CALLBACKDEVIOIERECEIVE) (PDEVIOIEDLLSENDRECEIVE psReceive);


// Donnée d'initialisation de la couche de communication liaison / réseau
typedef struct _DevIoIEDLLInit{
	UCHAR						 aucServerName[DEVIO_LEN_OBJECT_NAME+1 ]; // nom du serveur DevIO
	UCHAR						 aucInternalName[DEVIO_LEN_OBJECT_NAME+1 ];	// nom de l'IE en configuration DevIO Studio						
	PDEVIO_SRV_INIT_INTERFACE_EQ psInitialisation; // initialisation issue du serveur
	CALLBACKDEVIOIERECEIVE		 CallBackReceive;  // fonction de réception de données, localisée dans l'IE
}DEVIOIEDLLINIT, *PDEVIOIEDLLINIT;


typedef struct _DevIoIEDLLIoCtrl{
	_PDEVIO_IOCTRL		psIoCtrl;				// IO CTRL issu du serveur DevIO
}DEVIOIEDLLIOCTRL, *PDEVIOIEDLLIOCTRL;


typedef struct _DevIoIEDLLCnxDcnx{
	PDEVIO_SRV_IOCTRL_EQUIPMENT	psEqCnx;	// IO CTRL issu du serveur DevIO
	ULONG ulSocket;
}DEVIOIEDLLCNX, *PDEVIOIEDLLCNX;

extern UCHAR aucInternalName[];

extern DEVIO_UTWDLL USHORT DevIOIEDLLInitialisation(PDEVIOIEDLLINIT psRequest);
extern DEVIO_UTWDLL USHORT DevIOIEDLLEquipmentConnectionDeconnexion(USHORT usAction,PDEVIOIEDLLCNX psRequest);
extern DEVIO_UTWDLL USHORT DevIOIEDLLSend(PDEVIOIEDLLSENDRECEIVE psSend);
extern DEVIO_UTWDLL USHORT DevIOIEDLLIoCtrl(PDEVIOIEDLLIOCTRL psRequest);


typedef USHORT (*CALLBACKDEVIOIEDLLINIT) (PDEVIOIEDLLINIT psRequest);
typedef USHORT (*CALLBACKDEVIOIEDLLCNX) (USHORT usAction,PDEVIOIEDLLCNX psRequest);
typedef USHORT (*CALLBACKDEVIOIEDLLSEND) (PDEVIOIEDLLSENDRECEIVE psSend);
typedef USHORT (*CALLBACKDEVIOIEDLLIOCTRL)(PDEVIOIEDLLIOCTRL psRequest);

#endif /* _H_DEVIOIEDLLUTW_H_ */