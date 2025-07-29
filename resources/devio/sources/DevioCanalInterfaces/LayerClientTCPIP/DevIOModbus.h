/***E0***********************************************************************
 *																			*
 * DEVIO																	*
 *																			*
 ****E1**********************************************************************
 *																			*
 *	 Nom du Module				   : Protocole Modbus						*
 *	 Nom du Sous Module 		   :										*
 *	 Nom du fichier 			   : modbus.h								*
 *	 Numero de version			   : 0.00									*
 *	 Date de derniere modification : 18/08/2004								*
 *																			*
 ****E2**********************************************************************
 *																			*
 *	 Description : Ce fichier comprend définitions du module                *
 *																			*
 ****E3**********************************************************************
 * | Date		  | Ver.Rev | Auteur | Origine							  | *
 * |--------------|---------|--------|------------------------------------| *
 * | 18/08/2004	  |   0.00	|	BG	 | Creation 						  | *
 * |			  | 		|		 |									  | *
 ****E4**********************************************************************/

#ifndef _MODBUS_H
	#define _MODBUS_H

/****************************************************************************
 *					DECLARATION DES CONSTANTES	 							*
 ****************************************************************************/
#define LAYER "Layer"
#define EXT_DLL ".dll"
#define MASTER "Master"

#define CH_SLASH "/"
#define CAR_SLASH '/'

#define CAR_h 'h'
#define CAR_H 'H'

// code fct
#define READ_DISCRETE_INPUT 2			// E			// DEVIO_DATA_BOOL
#define READ_COILS 1					// ES			// DEVIO_DATA_BOOL
#define WRITE_SINGLE_COIL 5				// ES			// DEVIO_DATA_BOOL
#define WRITE_MULTIPLE_COILS 15			// ES			// DEVIO_DATA_BOOL bloc ou 1
#define READ_INPUT_REGISTER 4			// E			// DEVIO_DATA_USHORT ou DEVIO_DATA_SHORT
#define READ_HOLDING_REGISTERS 3		// ES			// DEVIO_DATA_USHORT ou DEVIO_DATA_SHORT bloc ou 1
#define WRITE_SINGLE_REGISTER 6			// S,ES			// DEVIO_DATA_USHORT ou DEVIO_DATA_SHORT 1 seul
#define WRITE_MULTIPLE_REGISTERS 16		// S,ES			// DEVIO_DATA_USHORT ou DEVIO_DATA_SHORT bloc ou 1
#define READWRITE_MULTIPLE_REGISTERS 23	// pas standard // adresse person
#define MASKWRITE_REGISTER 22
#define READ_FIFO_QUEUE 24
#define READ_FILE_RECORD 20
#define WRITE_FILE_RECORD 21
#define READ_EXCEPTION_STATUS 07
#define DIAGNOSTIC 8
#define GET_COM_EVENT_COUNTER 11
#define GET_COM_EVENT_LOG 12
#define REPORT_SLAVE_ID 17
#define READ_DEVICE_IDENTIFICATION 43
#define ENCAPSULATED_INTERFACE_TRANSPORT 43

#define MIN_ADR	0
#define MAX_ADR 65535
#define MIN_READ_NB_BIT	1
#define MAX_READ_NB_BIT	2000
#define MIN_READ_NB_SINGLE	1
#define MAX_READ_NB_SINGLE	125
#define MIN_WRITE_NB_BIT	1
#define MAX_WRITE_NB_BIT	1968
#define MIN_WRITE_NB_REGISTER	1
#define MAX_WRITE_NB_REGISTER	120

#define MIN_USER_PLAGE1_FCT 65
#define MAX_USER_PLAGE1_FCT 72

#define MIN_USER_PLAGE2_FCT 100
#define MAX_USER_PLAGE2_FCT 110

#define MAX_LEN_PDU 1024

#define FCT_INITLAYER	"InitLayer"
#define FCT_SENDLAYER	"SendLayer"

#define DLL_LAYERMASTER		"LayerMaster.dll"
#define DLL_LAYERSLAVE		"LayerSlave.dll"
#define DLL_LAYERSERVERTCPIP		"LayerServerTCPIP.dll"
#define DLL_LAYERCLIENTTCPIP		"LayerClientTCPIP.dll"

enum e_MODBUS_TypeAdr{
		ADR_TYPE_INCONNUE,
		ADR_TYPE_STANDARD,
		ADR_TYPE_PERSO,
		MAX_TYPE_ADR
};
/****************************************************************************
 *							STRUCTURES			 							*
 ****************************************************************************/

typedef struct _DevIoContext{
	UCHAR aucInternalName[DEVIO_NAME_LAYER+1];	// nom symbolique de l'exécutable
	UCHAR aucServerName[DEVIO_NAME_LAYER+1];		// nom symbolique du serveur.
	_DEVIO_OBJECT_HANDLE	hHandle;			// handle du canal dans la base.
	USHORT usCanalNumber;						// indexe du canal dans la base
	CHAR   acLayerName[MAX_PATH];
}DEVIO_CONTEXTE,*PDEVIO_CONTEXTE;

typedef struct _InfoAdresse{
	USHORT usTypeAdr;	// Type d'adresse
	USHORT usCodeFct;	// code fct
	USHORT usAdr;		// adresse
	USHORT usNbElts;	// nb elts
}INFO_ADR,*PINFO_ADR;


typedef struct _DevIoIEDLLSend{
	PVOID				pNext;		// réservé au DLl UTW : les sélecting peuvent être en file..
	USHORT				usRid;		// pour interpréter le psServerDevIORequest en retour, pour
									// la couche application. initialiser par l'IE UNI-TE
	USHORT				usLength;
	USHORT				usPriority;
	UCHAR				pszSource[DEVIO_NAME_LAYER+1];	

	PDEVIO_SRV_HEADER	psServerDevIORequest;	// pour association des requêtes serveur, initialiser par l'IE UNI-TE
	UCHAR				aucEquipmentAddress[DEVIO_LEN_ADDRESS_EQUIPMENT+1];
	UCHAR				aucEquipmentParameters[DEVIO_LEN_PARAMETERS+1];
	USHORT				usPDLLen; // taille du PDU associé au DATA, initialiser par l'IE UNI-TE
	UCHAR				pucPDU[MAX_LEN_PDU]; // PDU à emettre, initialiser par l'IE UNI-TE
	BYTE				byIdQuestionReponse; // pour association des question réponses
											 // au niveau liaison / réseau	: initialiser par l'IE UNI-TE
	BOOL				bProcess;			 // réservé à la DLL : indique si la trame a été transmise sur la com
}DEVIOIEDLLSENDRECEIVE, *PDEVIOIEDLLSENDRECEIVE;

// fonction call back (localisée dans l'IE) utile à la réception des PDU (data), 
// issues de la DLL.
typedef USHORT (*CALLBACKDEVIOIERECEIVE) (PDEVIOIEDLLSENDRECEIVE psReceive);

// Donnée d'initialisation de la couche de communication liaison / réseau
typedef struct _DevIoIEDLLInit{
	UCHAR						 aucInternalName[DEVIO_LEN_OBJECT_NAME+1 ];	// nom de l'IE en configuration DevIO Studio						
	PDEVIO_SRV_INIT_INTERFACE_EQ psInitialisation; // initialisation issue du serveur
	CALLBACKDEVIOIERECEIVE		 CallBackReceive;  // fonction de réception de données, localisée dans l'IE
	BOOL IeTransmitReceive;
}DEVIOIEDLLINIT, *PDEVIOIEDLLINIT;

/****************************************************************************
 *							 VAR Globals		 							*
 ****************************************************************************/
extern HINSTANCE G_hHandleLayer;
// pointeur sur la fct Send du Layer
extern USHORT (FAR *G_pFctSendLayer)(PDEVIOIEDLLSENDRECEIVE);
// pointeur sur la fct init du layer
extern USHORT (FAR *G_pFctInitLayer)(PDEVIOIEDLLINIT);

extern UCHAR  G_pszSource[DEVIO_NAME_LAYER+1];	// émetteur de la requête
extern USHORT G_usRid;							// identifiant de la requête.
extern USHORT G_usPriority;						// priorité de la requête
extern USHORT G_usLength;						// longueur de la requête


/****************************************************************************
 *							 PROTOTYPES			 							*
 ****************************************************************************/
USHORT TraiteDemandeLecture ( PDEVIO_SRV_WRITE pReadWriteData);
VOID RechercheInfosAdresse(PUCHAR pszAdr, PINFO_ADR psInfoAdr,BOOL bAdrBloc);
USHORT CallBackLayerMaster (PDEVIOIEDLLSENDRECEIVE psReceive);
USHORT CallBackLayerSlave (PDEVIOIEDLLSENDRECEIVE psReceive);
USHORT CallBackLayerServerTCPIP (PDEVIOIEDLLSENDRECEIVE psReceive);
USHORT CallBackLayerClientTCPIP (PDEVIOIEDLLSENDRECEIVE psReceive);

USHORT LoadLayer(PDEVIOIEDLLINIT psInitLayer, DEVIO_CONTEXTE DevIoContext);

#endif