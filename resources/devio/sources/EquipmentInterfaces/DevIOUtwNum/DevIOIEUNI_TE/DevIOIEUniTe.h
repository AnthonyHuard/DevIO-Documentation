//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 01 69 18 73 00				                  |
//                      Fax:   01 69 07 85 53					              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2004					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------
/******************************************************************************/
/**																		     **/
/** FILE NAME: DEVIOIEUniTE.h					V1.0						 **/	
/**																		     **/
/**   COMMENTS:															     **/
/**																		     **/
/**   Fichier couches application UNI-TE  
/**																			 **/
/**		Serveur DevIO 
/**		-------------------------------									     
/**		IE DevIO : DevIOIEUNI_TE.exe
/**		-------------------------------
/**		IEDLL :    DevIOIEDLLextern USHORT UTWMaster.dll ou DevIOIEDLLextern USHORT UTWSlave.dll
/**		-------------------------------
/**		IC DevIO : DevIOICRs232.exe ou DevIOICTapi.exe
/**																		     **/
/**																			 **/
/**		WINDOWS :		DEVIOIEUNI_TE.EXE
/**																		     **/
/**   REFERENCES  :														     **/
/**																		     **/
/** (c) Technilog - Gif Sur Yvette -							2004		 **/
/**--------------------------------------------------------------------------**/																	
/**	Historicals Informations :												 **/
/**	23/08/2004	Création en vue de la laison Maître							 **/
/******************************************************************************/


// Format des PDU de niveau APPLICATION : attention ne ps confondre avec NPDU ou LPDU
// des couches inféreiures : les offsets ne sont plus les même vus de ces couches !
#define UTW_PDU_OFFSET_REQUETE				0     // code de la requête
#define UTW_PDU_OFFSET_CATEGORIE			1     // catégorie du demandeur
#define UTW_PDU_OFFSET_CODE_RESPONSE		0     // dans une requête de réponse
#define UTW_PDU_OFFSET_DATA_QUERY			2     // dans une requête émise position des datas
#define UTW_PDU_OFFSET_DATA_RESPONSE		1     // dans une requête réponse position des datas

#define UTW_MAX_SIZE_PDU 126

// requêtes de fichiers 0x3A : !!!! ATTENTION : offsets dans la Zone DATA (et pas par rapport au début du PDU)
#define UTW_PDU_OFFSET_FILE_TYPE			3     // Type de fichier - Renversé par % à la doc
#define UTW_PDU_OFFSET_MODULE_TYPE			2     // Type de module concerné par le fichier - Renversé par % à la doc
#define UTW_PDU_OFFSET_MODULE_NUMBER		1     // numéro du module concerné par le fichier - Renversé par % à la doc
#define UTW_PDU_OFFSET_RING_SIZE			4     // taille du buffer en anneau
#define UTW_PDU_OFFSET_PROGRAM_NUMBER		0     // numéro de programme pièce
#define UTW_PDU_OFFSET_EXTENSION			8     // extension
#define UTW_PDU_OFFSET_FILE_NAME_SIZE		9    // si langage C ou texte 
#define UTW_PDU_OFFSET_FILE_NAME			10    // si langage C ou texte : chemin et nom du fichier a téléharger
#define UTW_PDU_MAX_SIZE_FILE_NAME			116
#define UTW_PDU_FILE_MAX_LINE				122   // taille maxi d'un record transféré

// nom des fichier sur le disque du PC serveur UNI-TE = infos de la requêtes INIT LOAD/UNLOAD/DELETE
#define UTW_PATH_SIMUL_NUM					"\\DEVIO_DNC_SERVER_EQUIPMENTS"
#define UTW_FORMAT_NAME_FILE_SERVER			"%s\\FT%u_MT%u_MN%u_RS%u_PN%lu_EX%u_NS%uFN_%s_"	

#define MAX_TIME_LOAD_IN_PROCESS	10000

extern FILE *pNUMServerFile; // HANDLE sur le fichier en cours d'échange , UNI-TE en fonction SERVER
					  // si != NULL : transfert en cours !!	

extern ULONG ulStartServerFile ; // pour surveillance des transferts simulés en cours

extern USHORT usNUMServerCourantSegment	; // Numéro du segment en cours

// code d'exécution transfert de fichier
// chargement
#define UTW_ERROR_FILE_EXIST			1	//  1 = fichier déjà existant 
#define UTW_ERROR_FILE_INPROCESSLOAD	2	//  2 = autre chargement ou modification de programme en cours
#define UTW_ERROR_FILE_MEM				3	//  3 = place mémoire inférieure à 128 octest
#define UTW_ERROR_FILE_CNRAZ			10	//  10 = la CN n'est pas en état RAZ
#define UTW_ERROR_FILE_PRG_PPP			11	//  ( transfert bloc ) 11 = numéro de programme incohérent ou taille buffer ppp incorrecte
#define UTW_ERROR_FILE_DELETED			11	//  ( fermeture ) 11 = fichier détruit : le dernier bloc chargé ne se termine pas par LF
#define UTW_ERROR_FILE_TYPE				21	//  21 = type de fichier non reconnu
#define UTW_ERROR_FILE_SYSTEM			28	//  28 = erreur système
#define UTW_ERROR_ANNEAU_SATURE			7	//	7 = Anneau saturé

// déchargement
#define UTW_ERROR_FILE_NOFILEINPROCESS  4  // pas de déchargement en cours
#define UTW_ERROR_FILE_NOT_EXISTING		5  //  fichier inexistant (delete)	 	
#define UTW_NOERROR_FILE_ENDED			15 // plus de données, fin de fichier
#define UTW_ERROR_FILE_INPROCESSUNLOAD	20 // autre fichier en cours de déchargement
#define UTW_ERROR_FILE_SEQERROR			25 // erreur de séquencement

// requête 0x3a réponse
#define UTW_PDU_OFFSET_FILE_STATE			1		// etat de l'ouverture d'un fichier

// structure d'informations globales de méorisation de contexte
typedef struct _sDevIoUTW{
	UCHAR	aucInternalName[DEVIO_NAME_LAYER+1];	// nom symbolique de l'exécutable
	_DEVIO_OBJECT_HANDLE hIEHandle;					// handle de l'IE dans la conf
	UCHAR	aucServerName[DEVIO_NAME_LAYER+1];		// nom symbolique du serveur.
	//
	//
	ULONG	ulDefaultTimeOut;				// issu de la conf		TIME OUT
	USHORT	usDefaultMaxRetry;				// issu de la conf		MAX RETRY
	//
	HMODULE hDllLiaisonReseauUTW;			// HANDLE de la DLL couche basse
	CALLBACKDEVIOIEDLLINIT	UTWInit;		// fonctions d'initialisation de la couche basse
	CALLBACKDEVIOIEDLLCNX	UTWCnxDcnx;		// fonctions de connexion equipement de la couche basse
	CALLBACKDEVIOIEDLLSEND	UTWSend;		// fonction d'émission de PDU niveau application
	CALLBACKDEVIOIEDLLIOCTRL UTWIoCtrl;		// Fonction d'IOCTRL couche basse
	// 
	BOOL					bScreen;		// trace écran demandées
	//
	// INFOS de configuration de l'IE
	BYTE	byCategorie;					// catégorie des requêtes au sens UNI-TE,
											// par défaut "superviseur", modifiable par Arguments IE
	UCHAR	pszPrefixeLayerDll[MAX_PATH+1 ];
}DEVIO_GLOBAL_INFOS,PDEVIO_GLOBAL_INFOS;


// type de fichier echangés avec les équipements
#define UTW_FILE_AXE_CALIBRATION		0x02
#define UTW_FILE_MACROS					0x03
#define UTW_FILE_MACHINE_PARAMETERS		0x05
#define UTW_FILE_BIN_ASM				0x06
#define UTW_FILE_BIN_LADDER				0x07
#define UTW_FILE_C_LANGAGE				0x41	
#define UTW_FILE_TEXT					0x61
#define UTW_FILE_EEPROM					0x0B	
#define UTW_FILE_DNC_PASS				0x0C
#define UTW_FILE_UTILITY				0x0D
#define UTW_FILE_DNC_MEM				0x12

#define UTW_FILE_TYPE_MODULE_TS				1
#define UTW_FILE_TYPE_MODULE_TF				2
#define UTW_FILE_TYPE_MODULE_SP				3
#define UTW_FILE_TYPE_MODULE_TH				4
#define UTW_FILE_TYPE_MODULE_INI			5
#define UTW_FILE_TYPE_MODULE_C				16 // C et LADDER identique
#define UTW_FILE_TYPE_MODULE_LADDER			16


typedef enum _UTWReqAcces{
	UTW_REQ_R,		// lecture unitaire vis à vis du serveur DevIO (DEVIO_SRV_READ)
	UTW_REQ_W,		// écriture unitaire 
	UTW_REQ_RW,		// lecture ou écriture unitaire (E/S)
	UTW_REQ_BR,		// lecture bloc (1 à N ) vis à vis du serveur DevIO (DEVIO_SRV_READ)
	UTW_REQ_BW,		// écriture bloc (1 à N )
	UTW_REQ_BRW,	// lecture ou écriture (1 à N ) (E/S)
	UTW_REQ_F,		// Fichier  
	UTW_DEVIO_QUERY,	// Question posée par DEVIO à une station UNI TE
	UTW_DEVIO_RESPONSE,	// Réponse issue de DEVIO à une qustion issue d'une station UNI TE
	UTW_NET_QUERY,		// question posée à DEVIO par une station UNI TE
	UTW_NET_RESPONSE,	// réponse issue d'une station UNI TE suite à une question DEVIO
}UTW_REQ_ACCES;


// table d'association des code requêtes et des fontions associées.
// définition des codes d'erreurs
typedef struct _UTWPDU
{
		PVOID	    pFunction;					// fonction de Traitement de la requête
		BYTE		byCodeRequete;				// Code de la requête
		PSZ			pszAdrDevIO;				// Convention d'adressage DEVIO. 
		UTW_REQ_ACCES	byAcces;				// indique vis à vis du serveur DevIO si READ ou WRITE
		BYTE		byCodeRespAck;				// Code de réponse positif
		BYTE		byCodeRespNack;				// Code de réponse négatif
		BYTE		byMaxLenPDUQuestion;		// Longueur du PDU associé si 0 => dynamique.		
		BYTE		abyRefusCategories[UTW_MAX_CATEGORIE]; // si TRUE , la requête est interdite pour
												// cette catégorie. (par défaut, tout est supportée)	
} UTWPDU, far* PUTWPDU;

// Type des fonction de traitement des requêts (encodage, décodage)
typedef USHORT (*PUTWFCTREQUETE)(PSZ pszEquipmentAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);

#define UTW_UNSIGNIFIANT 0xffff
//%%MODIF
#define UTW_LF			 0x0A
extern	INT G_iSizeSeg;
extern	ULONG	G_UlNumSeg;

// les requêtes de traitement sur les fichiers sont séquencés indépendamment des demandes
// du serveur DEVIO/
#define UTW_REQ_LOAD_START		0x3A
#define UTW_REQ_LOAD_SEG		0x3B
#define UTW_REQ_LOAD_END		0x3C
#define UTW_REQ_UNLOAD_START	0x3D	
#define UTW_REQ_UNLOAD_SEG		0x3E	
#define UTW_REQ_UNLOAD_END		0x3F
#define UTW_REQ_DIR_START		0x48	
#define UTW_REQ_DIR_SEG			0x49
#define UTW_REQ_DIR_END			0x4A

#define UTW_REQ_DEL				0xF5	
#define UTW_REQ_DEL_COMPLEMENT_REQUEST   0x46	
#define UTW_REQ_DEL_COMPLEMENT_RESPONSE  0x76	

// requêtes diverses, de type FLIP FLOP sur valeur BOOLENNE (exemple reserve/libere start/stop
#define UTW_REQ_RESERVE			0x1D
#define UTW_REQ_LIBERE			0x1E

#define UTW_REQ_RUN				0x24
#define UTW_REQ_STOP			0x25

// données non sollicitées !! particulier car pas de réponse UNI-TE
#define UTW_REQ_DNS				0xFC


#define UTW_FILE_MAX_LINE		256	// longeur maxi d'une ligne de fichier

extern DEVIO_GLOBAL_INFOS sUTW;		// context global de fonctionnement
// Table des requêtes STANDARD supportées ou non (cf page 22 doc UNI-TE TELEMECANIQUE)
// Les requêtes SERIE TSX 7 ne sont pas standard et sont incluses ! (cf page 73 doc UNI-TE TELEMECANIQUE)
extern UTWPDU UtwInfoPDU[];

extern HANDLE hSemRequest ;

extern PSZ pszUTWVersion;

// définition de la structure mémoire d'un serveur INTERNE (exemple simulateur d'automates)

typedef struct _UTW_MEMSERVER{
	UCHAR		 auchBlocAddress[DEVIO_LEN_ADDRESS+1];	// adresse du Bloc au sens UNI-TE DEVIO cf (DevIOIEUNITEMain.c PDUInfo)
	UCHAR		 auchAddress[DEVIO_LEN_ADDRESS+1];	// adresse de la "données" au sens UNI-TE DEVIO cf (DevIOIEUNITEMain.c PDUInfo)
	USHORT		 usObjectType;
	_DEVIO_VALUE sValue;							// permet de tout supporter en type de données..
}UTW_MEMSERVER, *PUTW_MEMSERVER;

#define UTW_LEN_STATUS 126

struct _UTWServer{
	BYTE		 byAdrLiaison;
	UCHAR		 auchEquipmentAddress[DEVIO_LEN_ADDRESS_EQUIPMENT+1];
	BYTE		 abyStatus[UTW_LEN_STATUS+1]		 	;
	UTW_MEMSERVER sMem[1];	// 
};

// Traitement des requêtes
extern USHORT UTWLectureBitInterne(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);
extern USHORT UTWLectureBitSysteme(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);						
extern USHORT UTWLectureImageModuleES(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);					
extern USHORT UTWLectureDirecteModuleES(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);					
extern USHORT UTWLectureMot(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);						
extern USHORT UTWLectureMotConstant(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);						
extern USHORT UTWLectureMotSysteme(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);						
extern USHORT UTWLectureMotCommun(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);						
extern USHORT UTWLectureTemporisateur(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);					
extern USHORT UTWLectureMonoStable(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);						
extern USHORT UTWLectureCompteur(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);						
extern USHORT UTWLecturePasCourantProgrammateur(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);			
extern USHORT UTWLecturePasQuelconqueProgrammateur(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);		
extern USHORT UTWLectureRegistre(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);						
extern USHORT UTWIdentification(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);							
extern USHORT UTWEcritureBitInterne(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);						
extern USHORT UTWEcritureBitSysteme(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);						
extern USHORT UTWEcritureImageBitModuleES(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);				
extern USHORT UTWEcritureDirecteModuleES(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);				
extern USHORT UTWEcritureMot(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);						
extern USHORT UTWEcritureMotSysteme(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);						
extern USHORT UTWEcritureMotCommun(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);						
extern USHORT UTWEcriturePreselectionTemporisateur(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);		
extern USHORT UTWEcriturePreselectionMonostable(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);			
extern USHORT UTWEcriturePreselectionCompteur(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);			
extern USHORT UTWEcritureMotEntreeRegistre(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);				
extern USHORT UTWForcageBitInterne(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);						
extern USHORT UTWForcageBitES(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);							
extern USHORT UTWRestartSurPointArret(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);					
extern USHORT UTWArretProgrammateur(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);						
extern USHORT UTWPassagePasSuivantProgrammateur(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);			
extern USHORT UTWMarcheProgrammateur(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);					
extern USHORT UTWPreselectionProgrammateur(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);				
extern USHORT UTWLectureEtapeGraphcet(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);					
extern USHORT UTWArretGraphcet(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);							
extern USHORT UTWDemarrageGraphcet(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);						

extern USHORT UTWReservation(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);							
extern USHORT UTWLiberation(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);							
extern USHORT UTWEcritureFichierRequetes(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);				
extern USHORT UTWLectureFichierRequetes(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);					
extern USHORT UTWExecutionFichierRequetes(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);				
extern USHORT UTWDestructionFichierRequetes(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);				
extern USHORT UTWRun(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);									
extern USHORT UTWStop(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);									
extern USHORT UTWEntretien(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);					
extern USHORT UTWVersionProtocole(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);						
extern USHORT UTWLectureStatus(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);									
extern USHORT UTWAutoTest(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);							
extern USHORT UTWInitStation(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);							
extern USHORT UTWLectureObjetsStructures(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);				
extern USHORT UTWEcritureObjetsStructures(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);				
extern USHORT UTWLectureGeneraleObjets(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);					
extern USHORT UTWEcritureGeneraleObjets(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);					
extern USHORT UTWLectureObjetsNum(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);					
extern USHORT UTWEcritureObjetsNum(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);					
extern USHORT UTWInitSeqChargement(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);						
extern USHORT UTWEcritureSeqChargement(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax, BOOL bRepriseModPassant);					
extern USHORT UTWTerminaisonSeqChargement(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);				
extern USHORT UTWInitSeqDechargement(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);					
extern USHORT UTWEcritureSeqDechargement(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);				
extern USHORT UTWTerminaisonSeqDechargement(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);				
											
extern USHORT UTWLectureDoubleMot(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);						
extern USHORT UTWLectureDoubleMotConstant(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);				
extern USHORT UTWLectureImageRegistreModuleNumerique(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);	
// attention doublon volontaire NUM et TSX 7
extern USHORT UTWNUMSuppressionProgramme(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);				
extern USHORT UTWEcritureDoubleMots(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);						
extern USHORT UTWDeleteProgMemNum(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);						
extern USHORT UTWNUMLecturePlaceDispoMem(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);				
extern USHORT UTWEcritureImageRegistreModuleNumerique(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);	
extern USHORT UTWNUMOuvertureListeProgrammes(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);			
extern USHORT UTWNUMLectureListeProgrammes(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);				
extern USHORT UTWNUMFermetureListeProgrammes(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);			
// attention doublon volontaire NUM et TSX 7
extern USHORT UTWNUMEcritureMessageNumerote(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);				
extern USHORT UTWlectureEtape(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);							
extern USHORT UTWEcritureEtape(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);							
extern USHORT UTWLectureCompteursErreurs(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);				
extern USHORT UTWLectureEtatStation(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);						
extern USHORT UTWRemiseAZeroCompteursErreurs(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);			
extern USHORT UTWChampsReqSpecifiqueAetS(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);				
extern USHORT UTWChampsReqSpecifiqueDiv1(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);				
extern USHORT UTWChampsReqSpecifiqueDiv2(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);				
extern USHORT UTWChampsReqSpecifiqueDiv3(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);				
extern USHORT UTWChampsReqSpecifiqueDiv4(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);				
extern USHORT UTWChampsReqSpecifiqueNumSA(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);				
extern USHORT UTWMirrorTestCommunication(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);						
extern USHORT UTWDonneesNonSollicitees(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);					
extern USHORT UTWLectureEcritureRequeteLibre(PSZ pszEqAdr, UTW_REQ_ACCES byService, USHORT usRid, USHORT uslength, USHORT usPriority, UTWPDU sPDUinfos, PDEVIO_SRV_HEADER psSrvDevIO,PBYTE abyPdu, PUSHORT pusLenPDU,USHORT usAddressObjectMin, USHORT usAddressObjectMax);					


// Autres fonctions
extern USHORT DevIOReqCnxDcnx(USHORT usRid, USHORT usLength, USHORT usPriority,
					   PDEVIO_SRV_IOCTRL_EQUIPMENT psReqEquipment);

extern USHORT UTWDevIoReadData(USHORT usRid, USHORT usLength, USHORT usPriority,
						PDEVIO_SRV_READ psSrvReadData) ;

extern USHORT UTWDevIoWriteData(USHORT usRid, USHORT usLength, USHORT usPriority,
						PDEVIO_SRV_READ psSrvReadData) ;

extern USHORT UTWDevIoFile(USHORT usRid, USHORT usLength, USHORT usPriority,
						PDEVIO_SRV_FILE psSrvFile) ;


extern BYTE UTWGetIdQuestion(PSZ pszEquipmentAddress);
extern USHORT UTWPDUReceive(PDEVIOIEDLLSENDRECEIVE psReceive);
extern USHORT  UTWGetAddressObject(USHORT usService,	PSZ pszAddress, PSZ pszParameters,
							PDEVIO_SRV_READWRITE pSrvReadWrite,PUSHORT pusAddressObjectMin,
							PUSHORT pusAddressObjectMax);

extern USHORT UTWServiceAcqAndFreeDevIO(USHORT usRid, USHORT usLength, USHORT usPriority,
								 PDEVIO_SRV_HEADER psSrvHeader);

extern USHORT UTWServiceAcqAndFreeDevIOAllData(USHORT usRid, USHORT usLength, USHORT usPriority,
								 PDEVIO_SRV_HEADER psSrvHeader, USHORT usState);
extern USHORT UTWServiceDevIOSetStateAllData(USHORT usRid, USHORT usLength, USHORT usPriority,
								 PDEVIO_SRV_HEADER psSrvHeader, USHORT usState);

extern USHORT UTWCodeCategorie2InfosPDU(USHORT usCodeRequete, USHORT usCatagorieRequete, PUTWPDU pPDUInfo);

extern FILE * UTWOpenFileRead(PDEVIO_SRV_FILE psSrvFile,INT iTypeFile);
extern FILE *UTWOpenFileWrite(PDEVIO_SRV_FILE psSrvFile, INT iTypeFile);


extern USHORT UTWRegisterFileInProcess(PSZ pszChannelInterface, PSZ pszChannel, PSZ pszEquipmentAddress,PDEVIO_SRV_FILE psSrvFile);
extern BOOL   UTWFileIsInProcess(PSZ pszChannelInterface,PSZ pszChannel, PSZ pszEquipmentAddress,PDEVIO_SRV_FILE *ppsSrvFile);
extern USHORT UTWUnregisterFileInProcess(PSZ pszChannelInterface,PSZ pszChannel, PSZ pszEquipmentAddress);

extern USHORT UTWFinTransfert(USHORT usLength, USHORT usPriority,
							  PDEVIO_SRV_FILE psSrvFile,USHORT usTransfertState, USHORT usObjectState);



extern USHORT UTWSetValueIntInBloc(PDEVIO_SRV_READWRITE psSrvReadWrite,
	   PSZ pszAdrPrefixe, INT iValue, USHORT usState, PUSHORT pusObjetNumber);			

extern USHORT UTWSetValueDoubleInBloc(PDEVIO_SRV_READWRITE psSrvReadWrite,
		PSZ pszAdrPrefixe, DOUBLE  dValue, USHORT usState, PUSHORT pusObjetNumber);			

extern USHORT UTWSetValueArrayInBloc(PDEVIO_SRV_READWRITE psSrvReadWrite,
	   PSZ pszAdrPrefixe, INT iNumberOfBytes, PBYTE pbyData, USHORT usState, PUSHORT pusObjetNumber);			


extern USHORT UTWSetValueIntInBlocFile(PDEVIO_SRV_FILE psSrvFile,
		PSZ pszAdrPrefixe, INT iValue, USHORT usState, PUSHORT pusObjetNumber);			

extern USHORT UTWSetValueDoubleInBlocFile(PDEVIO_SRV_FILE psSrvFile,
		PSZ pszAdrPrefixe, DOUBLE  dValue, USHORT usState, PUSHORT pusObjetNumber);			

extern USHORT UTWSetValueArrayInBlocFile(PDEVIO_SRV_FILE psSrvFile,
		PSZ pszAdrPrefixe, INT iNumberOfBytes, PBYTE pbyData, USHORT usState, PUSHORT pusObjetNumber);			

extern USHORT UTWServiceSendUnsollicitedDevIOAllFileData(USHORT usLength, 
														 USHORT usPriority,
														 PDEVIO_SRV_FILE psSrvFile,
														 USHORT usState);

extern USHORT UTWServiceSendUnsollicitedDevIOOneFileData(USHORT usPriority, 
														 PDEVIO_SRV_FILE psSrvFile, 
														 PSZ pszAddressLookFor,
														 USHORT usTransfertState,
														 USHORT usObjectNumber);

extern USHORT UTWExtractTypeFile(UCHAR aucFileParameters[],
								 PSZ pszPrefixe, INT  iDefaultType, PINT piFileType);

extern BOOL  UTWFileTypeOk(INT iFileType);

extern USHORT UTWConvertTypeFile(PINT piTypeFile);

extern USHORT UTWExtractObjectFileIdentity(PDEVIO_SRV_FILE psSrvFile,
											 PINT	piModuleType, PINT piModuleNumber);		

extern USHORT UTWExtractParamFileIdentity(CHAR auchParameter[],
										PSZ pszPrefixe,
										PINT	piModuleType, PINT piModuleNumber);		

extern USHORT DevIOStringParameterSlash2Int(PSZ pszAllParameters,USHORT usParameterLookfor,INT iDefaut, PINT piParameter);

extern USHORT UTWGetValueIntInBlocFile(PDEVIO_SRV_FILE psSrvFile,PSZ pszAddressLookFor, PINT piValue, PUSHORT pusState, PUSHORT pusObjetNumber);

extern USHORT UTWGetValueIntInBloc(PDEVIO_SRV_READWRITE psSrvReadWrite,PSZ pszAddressLookFor, PINT piValue, PUSHORT pusState, PUSHORT pusObjetNumber);

extern USHORT UTWPDUSimul(PBYTE abyPdu, PUSHORT pusLenPDU);

extern USHORT DevIOStringNumAddress(PSZ pszAddress, PINT piSegment, PINT piObject, PINT piType );
extern USHORT DevIOStringParameter2Int(PSZ pszAllParameters,PSZ pszParameterLookfor,INT iDefaut, PINT piParameter);
extern USHORT DevIOStringParameter2IntBase(PSZ pszAllParameters,PSZ pszParameterLookfor,INT iDefaut, PINT piParameter, INT iBase);

extern USHORT UTWPDUDump(PBYTE abyPdu, USHORT usLenPDU);

extern VOID UTWTypeCoding(PUSHORT pusTypeCoding,CHAR aucEquipmentParameters[], CHAR aucBlocParameters[], CHAR aucObjectParameters[]);

extern VOID InvertValue(PVOID pvData, USHORT usSize);