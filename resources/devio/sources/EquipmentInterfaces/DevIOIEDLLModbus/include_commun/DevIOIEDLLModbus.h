//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 01 69 18 73 00				                  |
//                      Fax:   01 69 07 85 53					              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2006					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------
#ifndef _H_DEVIOIEDLLMODBUS_H_
#define _H_DEVIOIEDLLMODBUS_H_

#ifdef __cplusplus
extern "C" {
#endif

#ifdef WIN32
    #if !defined(_DEVIO_MODBUS_DLL_)
		#define 	DEVIO_MODBUS_DLL  _declspec(dllimport) 
    #else
		#define 	DEVIO_MODBUS_DLL  _declspec(dllexport) 
    #endif
#else
	#define 		DEVIO_MODBUS_DLL
#endif

/******************************************************************************/
/**																		     **/
/** FILE NAME: DEVIOIEDLLMODBUS.H		V1.0								 **/	
/**																		     **/
/**   COMMENTS:															     **/
/**																		     **/
/**   Fichier d'interface entre les couches MODBUS (Interface d'échange DEVIO**/
/**   et les couche Liaison / réseau MODBUS (Maître RTU, esclave RTU,		 **/
/**	  TCPIP Client TCPIP Serveur)											 **/
/**																			 **/
/**		Serveur DevIO 
/**		-------------------------------									     
/**		IE DevIO : DevIOIEModbusApplicationClient.exe
/**		-------------------------------
/**		IEDLL :    DevIOIEDLLModbusRtuMaster.dll ou DevIOIEDLLModbusTcpip.dll
/**		-------------------------------
/**		IC DevIO : DevIOICRs232.exe ou DevIOICTapi.exe ou DevIOICTCPIP.exe
/**																		     **/
/**   LIBRAIRY:																 **/
/**																			 **/
/**   Définition des données et fonctions relatives à l'intègration des      **/
/**   DLL	:																 **/
/**																			 **/
/**		WINDOWS :		DEVIOIEDLLMODBUSMaster (.lib)	(.DLL)					 **/
/**																		     **/
/**   REFERENCES  :														     **/
/**																		     **/
/** (c) Technilog - Gif Sur Yvette -				      2006				 **/
/**--------------------------------------------------------------------------**/																	
/**	Historicals Informations :												 **/
/**	23/08/2004	Création en vue de la laison SOFBUS PL						 **/
/******************************************************************************/
#define MODBUS_RTU_LEN_MAX_PDU			256		// ADR (1 byte) FCT (1 byte) Data(0 à 252 byte)  CRC (2 byte)

#define MODBUS_MAX_BYTES_PDU			MODBUS_RTU_LEN_MAX_PDU - 4	// 252 octets de données maximum en MODBUS		
												// adr+fct+CRC16 en moins soit 4
												// mais certain protocole (NAPBUS) permette plus...		

#define MODBUS_MAX_BYTES_EXTENDED_PDU	1024	// Certain protocole (exemple NAPAC) utilise du modbus
												// en permettant des tailles de PDU + grand que 256 caratères...
												// la DLL le supporte donc (PDU jusqu'à 1024)

#define MODBUS_FCT_1_READ_BITS			1
#define MODBUS_FCT_2_READ_BITS			2
#define MODBUS_FCT_3_READ_WORDS			3
#define MODBUS_FCT_4_READ_WORDS			4
#define MODBUS_FCT_5_WRITE_ONE_BIT		5
#define MODBUS_FCT_6_WRITE_ONE_WORD		6
#define MODBUS_FCT_15_WRITE_BITS		15
#define MODBUS_FCT_16_WRITE_WORDS		16
#define MODBUS_FCT_25_EVENT_SOFBUS		25

#define MODBUS_FCT_1_MAX_BITS_PDU		2000 // 2000 bits de données maximum
#define MODBUS_FCT_4_MAX_WORDS_PDU		125	// 125 mots de données maximum	((252 - 1 (nb octets)) / 2 )  	

#define MODBUS_FCT_16_MAX_WORDS_PDU		123	// 123 mots de données maximum	((252 - 2 (starting address) - 2 (quantité de registres) - 1 (nombre d'octets)) / 2   	

#define MODBUS_ERROR_ON_FCT				0x80	// (FCT | 0x80) indique que la FCT est en erreur dans le PLC

#define MODBUS_END_OF_FRAME_ON_TIMEOUT_BYTE	255	// si l'on souhaite définir la fin de trame reçue sur détection
										// du timeout caractère (conforme à MODBUS).

// structure associée aux demandes d'émission de données (PDU) encodées.
// structure associée à la mémorisation des infos associées à une requête issue de la couche supérieure
// application.
// plusieurs requêtes peuvent être en attente sur une même station. On n'emet une requête que
// si l'on a eu réponse à la requête précédente

typedef struct _DevIoIEDLLSendReceive{
	// pour association des requêtes serveur, initialiser par la couche application
	PVOID				pNext;		// réservé au DLL Modbus : les sélecting peuvent être en file..
	//
	// Identifiant (généralement pointeur sur un contexte..) pour la couche application qui utilise 
	// la liaison
	PVOID				pvApplicationId;

	// Information pour piloter l'émission : association de l'émission avec
	// le bon équipement, sur le bon canal..
	//
	UCHAR				aucChannelInterface[DEVIO_LEN_ADDRESS+1];	// Interface canal ciblée
	UCHAR				aucChannelAddress[DEVIO_LEN_ADDRESS+1];		// canal ciblé..

	UCHAR				aucEquipmentCallAddress[DEVIO_LEN_CALL_ADDRESS+1];
	UCHAR				aucEquipmentAddress[DEVIO_LEN_ADDRESS_EQUIPMENT+1];	// adresse complète de l'équipement
																			// contenant l'adresse MODBUS
	UCHAR				aucEquipmentParameters[DEVIO_LEN_PARAMETERS+1];		// paramètres additionnels (non utiles à MDOBUS DLL)


	// données associées à l'échange
	_DEVIO_STATUS		sStatus;			// status en réception (conforme aux status de DEVIO, analysé par les
											// callback de réception...

	BYTE				byPDUResponseSizeWaitFor;	// Si la couche application est capable de déterminer le
													// nombre d'octets attendus pour la partie des DATA (PDU du
													// LPDU, elle peut l'indiquer : la couche liaison détecte
													// alors la fin de trame en réception, en fonction de cette
													// valeur ;
													// si = 0xff => travail en mode "détection de fin de trame sur expiration	
													// du timeout caractère..
	BOOL				bModbusProcessUnsollicitedData; // Supplante le même flag passé à l'INIT pour
													// pilotage dynamique...		
	BOOL				bModbusSlaveReponse;		// Certain protcole (NAPBUS) font du retournement
													// Maître-esclave => Esclave-Maître..
													// l'application peut alors émettre des réponses
													// directement sur un canal, sans reprises, gesion automate...
	BOOL				bSwitchFromVideotext;		// Certain protcole (NAPBUS) peuvent recevoir du videotext
													// lors de la phase de connexion. Ce flag indique qu'en cas
													// de réponse à la trame par un PDU inconnu (videotext), on doit
													// envoyer une trame de fin de videotext avant de ressayer.
	//										 // Bien que la LDPU soit insensible au code fonction, se dernier est
											 // est isolé du PDU pour faciliter le debug / trace...
	BYTE				byModbusAddress;	 // adresse modbus 0 -> 255.., 
	BYTE				byModbusFunction;	 // fonction MODBUS (normée ou non), 
	ULONG				ulControlFlag;
	USHORT				usPDULen;			 // taille du PDU associé au DATA HORS CODE FONCTION, à emettre ou reçu
	BYTE				abyPDU[MODBUS_MAX_BYTES_EXTENDED_PDU]; // PDU à emettre ou recu (PDU + grand que MODBUS standard supportés)
												//  PDU DOIT ETRE A LA FIN
}DEVIOIEDLLSENDRECEIVE, *PDEVIOIEDLLSENDRECEIVE;

// fonction call back (localisée dans l'IE) utile à la réception des PDU (data), 
// issues de la DLL.
typedef USHORT (*CALLBACKDEVIOIERECEIVE) (PDEVIOIEDLLSENDRECEIVE psReceive);


// Donnée d'initialisation de la couche de communication liaison / réseau
typedef struct _DevIoIEDLLInit{
	UCHAR						 aucServerName[DEVIO_LEN_OBJECT_NAME+1 ]; // nom du serveur DevIO
	UCHAR						 aucInternalName[DEVIO_LEN_OBJECT_NAME+1 ];	// nom de l'IE en configuration DevIO Studio						
	BOOL						 bMotorola;			// indique si le PDU est déja en codage MOTOROLA ou NON (=>INTEL)
	PDEVIO_SRV_INIT_INTERFACE_EQ psInitialisation; // initialisation issue du serveur
	CALLBACKDEVIOIERECEIVE		 CallBackReceive;  // fonction de réception de données, localisée dans l'IE
	BOOL						 bModbusProcessUnsollicitedData;
	BOOL						 IeTransmitReceive;
	BOOL						 ServerIsMaster;
}DEVIOIEDLLINIT, *PDEVIOIEDLLINIT;


typedef struct _DevIoIEDLLIoCtrl{
	_PDEVIO_IOCTRL		psIoCtrl;				// IO CTRL issu du serveur DevIO
}DEVIOIEDLLIOCTRL, *PDEVIOIEDLLIOCTRL;


typedef struct _DevIoIEDLLCnxDcnx{
	PDEVIO_SRV_IOCTRL_EQUIPMENT	psEqCnx;	// IO CTRL issu du serveur DevIO
	ULONG ulSocket;
	BYTE		byModbusAddress;			// Adresse modbus 0 -> 255
}DEVIOIEDLLCNX, *PDEVIOIEDLLCNX;

extern UCHAR aucInternalName[DEVIO_LEN_OBJECT_LONG_NAME+1];	// nom de l'interface d'échange (au sens de la configuration DevIO Studio)

extern DEVIO_MODBUS_DLL USHORT DevIOIEDLLInitialisation(PDEVIOIEDLLINIT psRequest);
extern DEVIO_MODBUS_DLL USHORT DevIOIEDLLEquipmentConnectionDeconnexion(USHORT usAction,PDEVIOIEDLLCNX psRequest);
extern DEVIO_MODBUS_DLL USHORT DevIOIEDLLSend(PDEVIOIEDLLSENDRECEIVE psSend);
extern DEVIO_MODBUS_DLL VOID DevIOIEDLLReceive(USHORT usRid,PSZ pszSource,USHORT usLength,PDEVIO_SRV_RECEIVE psRequest);
extern DEVIO_MODBUS_DLL USHORT DevIOIEDLLIoCtrl(PDEVIOIEDLLIOCTRL psRequest);
extern DEVIO_MODBUS_DLL USHORT DevIOIEDLLUpdateEquipmentAddress(PSZ szChannelInterface,
															    PSZ szChannelAddress,
															    PSZ szEquipmentCallAddress,
															    PSZ szCurrentEquipmentAddress,
															    PSZ szNewEquipmentAddress);


typedef USHORT (*CALLBACKDEVIOIEDLLINIT) (PDEVIOIEDLLINIT psRequest);
typedef USHORT (*CALLBACKDEVIOIEDLLCNX) (USHORT usAction,PDEVIOIEDLLCNX psRequest);
typedef USHORT (*CALLBACKDEVIOIEDLLSEND) (PDEVIOIEDLLSENDRECEIVE psSend);
typedef VOID   (*CALLBACKDEVIOIEDLLRECEIVE) (USHORT usRid,PSZ pszSource,USHORT usLength,PDEVIO_SRV_RECEIVE psRequest);
typedef USHORT (*CALLBACKDEVIOIEDLLIOCTRL)(PDEVIOIEDLLIOCTRL psRequest);
typedef USHORT (*CALLBACKDEVIOIEDLLUPDATEEQADD) (PSZ szChannelInterface,
												 PSZ szChannelAddress,
												 PSZ szEquipmentCallAddress,
												 PSZ szCurrentEquipmentAddress,
												 PSZ szNewEquipmentAddress);

#ifdef __cplusplus
}
#endif

#endif /* _H_DEVIOIEDLLMODBUS_H_ */
