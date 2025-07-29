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
/******************************************************************************/
/**																		     **/
/** FILE NAME: DEVIOIEUTWADDRESS.H		V1.0								 **/	
/**																		     **/
/**   COMMENTS:															     **/
/**
/**		Définition des conventions d'adressages des entités (station, E/S, 
/**		blocs.. mis en jeu dans UNI-TE , UNITELWAY
/**																		     **/
/**   REFERENCES  :														     **/
/**																		     **/
/** (c) Technilog - Gif Sur Yvette -				      2004				 **/
/**--------------------------------------------------------------------------**/																	
/**	Historicals Informations :												 **/
/**	23/08/2004	Création en vue de la laison Maître	et esclave				 **/
/******************************************************************************/
// Prefixes utilisés dans devIo Studio : précision dans les arguments de l'IE
// du libelle <xxxx> associé à la DLL couche liaison UTW (master, slaveou autre..)
// exemple -UTW slave
// par défaut, "master"
#define UTW_PREFIXE_TYPE_LIAISON_RESEAU "-DLL"
#define UTW_PREFIXE_DLL_MASTER			"master"
#define UTW_PREFIXE_DLL_SLAVE			"slave"
#define UTW_PREFIXE_DLL					"DevIOIEDLLUtw"


// prefixe réservé à l'adressafe standard sans spécification de l'adresse complète de 
// niveau réseau. Prefixe utilisé dans devIo Studio
#define  UTW_PREFIXE_CONF_ADR			"UTW"	// adresse d'une station quelconque sur le réseau

// prefixes réservés à l'adressage standard avec spécification de l'adresse complète de 
// niveau réseau. Prefixes utilisés dans devIo Studio
//Sender
#define  UTW_PREFIXE_CONF_SEND_NET			"S_NET"	
#define  UTW_PREFIXE_CONF_SEND_STAT			"S_STAT"	
#define  UTW_PREFIXE_CONF_SEND_GATE			"S_GATE"
//Desti
#define  UTW_PREFIXE_CONF_DEST_NET			"D_NET"	
#define  UTW_PREFIXE_CONF_DEST_STAT			"D_STAT"	
#define  UTW_PREFIXE_CONF_DEST_GATE			"D_GATE"

#define  UTW_PREFIXE_CONF_GATE			"GATE"

#define	 UTW_PREFIXE_CONF_V2				"V2"

#define  UTW_PREFIXE_CONF_SEND_MODULE		"S_MOD"	
#define  UTW_PREFIXE_CONF_SEND_CHANNEL		"S_CHA"

#define  UTW_PREFIXE_CONF_DEST_MODULE		"D_MOD"	
#define  UTW_PREFIXE_CONF_DEST_CHANNEL		"D_CHA"	

#define UTW_PREFIXE_PARAMETER_SERVER		"SERVER" // indique que l'équipement est "interne" à
										// l'interface IE et qu'il est un SERVEUR UNI-TE.

#define	 VAL_MAX_NETWORK_GATE			 15 

// Code des catégories de requêtes : Un client UNI-TE adresse des requêtes a un serveur UNI-TE
// Ces requêtes font référénce à des "catégories de clients" qui peuvent au non être supportées
// par le serveur (les catégories supportées sont paramétrables dans les paramètres 
// de l'interface IE DevIO).
// par défaut, seule la catégorie APPLICATION_EXTERNE est supportée

#define UTW_PREFIXE_CONF_CATEGORIE		"-CAT"		// <-CAT xx> dans les arguments de l'interfaces IE
enum _UTWCATEGORIE{
	CATEGORIE_TERMINAL_EXPLOITATION_MINI,	//	0
	CATEGORIE_TERMINAL_REGLAGE_MINI,		//	1	 ex T107
	CATEGORIE_TERMINAL_REGLAGE_MAXI,		//	2	 ex T407
	CATEGORIE_TERMINAL_PROGRAMMATION_MINI,	//	3	 ex T307, T407
	CATEGORIE_TERMINAL_PROGRAMMATION_MAXI,	//	4	 
	CATEGORIE_TERMINAL_EXPLOITATION_MAXI,	//	5	
	CATEGORIE_APPLICATION_EXTERNE,			//	6 ex : superviseur, application..
	CATEGORIE_APPLICATION_LOCALE,			//	7 ex : bloc TXT PL7
	UTW_MAX_CATEGORIE
};

#define CATEGORIE_FORCEE	0xff				// catagorie interne permettant tout...

#define UTW_MAX_CODE_REQUETE	0xFC	// dernier code reequête supportée

// paramètres de DevIO Studio pour un équipement
#define PARAMETER_WAIT			"-WAIT"		// temps d'attente de com après dialogue avec l'équipement
#define DEFAULT_PARAMETER_WAIT  5
#define PARAMETER_CYCLE			"-CYCLE"	// nombre de cycle de polling d'attente sur erreur, avant reprise
#define DEFAULT_PARAMETER_CYCLE  10
#define PARAMETER_FIFO			"-FIFO"		// nombre de selecting émissiles sur l'équipement, avant une réponse
#define DEFAULT_PARAMETER_FIFO  3
#define PARAMETER_TIME_IN_FIFO	"-TIMEFIFO"	// temps maximum toléré de présence dans la fifo
#define DEFAULT_PARAMETER_TIME_IN_FIFO	10	// 10 s

// convention d'adressage pour les éléments des blocs
#define UTW_ADR_OBJECT_SEND		"Q"		// question
#define UTW_ADR_OBJECT_RECEIVE	"R"		// response

// pour les objets structurés, mis en Bloc
// 	@bloc = OS/Segment/object/element
//  paramètres du bloc : [QNNNN]
#define UTW_NUMPREFIXE_ADR_SEGMENT		2	// premier paramètre après OS
#define UTW_NUMPREFIXE_ADR_OBJECT		3	// second entre slash
#define UTW_NUMPREFIXE_ADR_ELEMENT		4	// troisième
#define UTW_PREFIXE_PARAM_QUANTITY		"Q"
#define UTW_PREFIXE_PARAM_TYPE			"T"


// téléchargement, télédéchargement
#define UTW_PREFIXE_PARAM_FILE_TYPE_BIN		"-BIN"
#define UTW_PREFIXE_PARAM_FILE_TYPE_ASCII	"-ASC"
#define UTW_PREFIXE_PARAM_FILE_TYPE			"-FT"
#define UTW_PREFIXE_PARAM_MODULE_NUMBER		"-MN"
#define UTW_PREFIXE_PARAM_FILE_SIZE_LINE	"-SL"
#define UTW_PREFIXE_PARAM_FILE_RING_SIZE	"-RS"
#define UTW_PREFIXE_PARAM_TYPE_MODULE		"-MT"
#define UTW_PREFIXE_PARAM_FILE_ADRESS		"@"
#define UTW_PREFIXE_PARAM_GRP_AXE			"-AXE"

#define UTW_PREFIXE_FILE_AXE_CALIBRATION		"AXE"
#define UTW_PREFIXE_FILE_MACROS					"MAC"
#define UTW_PREFIXE_FILE_MACHINE_PARAMETERS		"PRM"
#define UTW_PREFIXE_FILE_BIN_ASM				"ASM"
#define UTW_PREFIXE_FILE_BIN_LADDER				"LAD"
#define UTW_PREFIXE_FILE_C_LANGAGE				"C"	
#define UTW_PREFIXE_FILE_TEXT					"TXT"
#define UTW_PREFIXE_FILE_EEPROM					"EEP"	
#define UTW_PREFIXE_FILE_DNC_PASS				"PAS"
#define UTW_PREFIXE_FILE_UTILITY				"UTL"
#define UTW_PREFIXE_FILE_DNC_MEM				"MEM"

#define UTW_PREFIXE_TYPE_MODULE_TS				"%TS"
#define UTW_PREFIXE_TYPE_MODULE_TF				"%TF"
#define UTW_PREFIXE_TYPE_MODULE_SP				"%SP"
#define UTW_PREFIXE_TYPE_MODULE_TH				"%TH"
#define UTW_PREFIXE_TYPE_MODULE_INI				"%INI"
#define UTW_PREFIXE_TYPE_MODULE_C				"%C"
#define UTW_PREFIXE_TYPE_MODULE_LADDER			"%LADDER"


#define UTW_FILE_TYPE_DEFAULT				UTW_FILE_DNC_MEM
#define UTW_FILE_IDENT_DEFAULT				"%TS1"
#define UTW_FILE_RING_SIZE_DEFAULT			32768
#define UTW_FILE_SIZE_LINE_DEFAULT			122
#define UTW_FILE_GRP_AXE_DEFAULT			10

// code d'état des téléchargement
#define UTW_PREFIXE_ADR_IN_PROCESS				"FILE_PROCESSING"	// BOOL (= TRUE durant le transfert)
#define UTW_PREFIXE_ADR_STATE					"FILE_STATE"		// BYTE
#define UTW_PREFIXE_ADR_POURCENT_FILE_LOAD		"FILE_%_LOAD"		// DOUBLE
#define UTW_PREFIXE_ADR_FILE_SIZE				"FILE_SIZE"			// ULONG	
#define UTW_PREFIXE_ADR_CURRENT_LINE			"FILE_LINE"			// ARRAY (max 122)
#define UTW_PREFIXE_ADR_CURRENT_SIZE_TRANSMIT	"FILE_SIZE_TRANSFERED"			// ARRAY (max 122)

// Bloc STATUS
// Code du status demandé.
#define UTW_PREFIXE_ADR_STATUS_DETAIL_DESIRED		"DETAIL"
#define UTW_PREFIXE_STATUS_DETAIL_DESIRED_DEFAULT	0


// Bloc AUTOTEST
#define UTW_PREFIXE_ADR_TEST_SPECIFIC				"SPECIFIC"	
#define UTW_PREFIXE_ADR_TEST_TYPE					"TYPE"	
#define UTW_PREFIXE_ADR_TEST_DETAIL					"DETAIL"
#define UTW_PREFIXE_ADR_TEST_PASS					"PASS"


#define UTW_PREFIXE_ADR_BIT_INTERNE			"BI"
#define UTW_PREFIXE_ADR_WORD_INTERNE		"WI"

#define UTW_PREFIXE_ADR_FORCAGE_BIT_INTERNE	"FBI" 

#define UTW_PREFIXE_ADR_BIT_SYSTEME		"BS"
#define UTW_PREFIXE_ADR_WORD_SYSTEME	"WS"

#define UTW_PREFIXE_ADR_ARRAY_BYTES_DNS	"DNS"