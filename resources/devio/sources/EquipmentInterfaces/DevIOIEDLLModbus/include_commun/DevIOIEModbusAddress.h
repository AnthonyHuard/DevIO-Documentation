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
/** FILE NAME: DEVIOIEMODBUSADDRESS.H		V1.0							 **/	
/**																		     **/
/**   COMMENTS:															     **/
/**
/**		Définition des conventions d'adressages des entités (station, E/S, 
/**		blocs.. mis en jeu dans MODBUS APPLICATION LAYER
/**																		     **/
/**   REFERENCES  :														     **/
/**																		     **/
/** (c) Technilog - Gif Sur Yvette -				      2006				 **/
/**--------------------------------------------------------------------------**/																	
/**	Historicals Informations :												 **/
/**	15/05/2006	Création en vue de la laison SOFBUS PL						 **/
/******************************************************************************/
// Prefixes utilisés dans devIo Studio : précision dans les arguments de l'IE
// du libelle <xxxx> associé à la DLL couche liaison MODBUS (master, slaveou autre..)
// exemple -MODBUS slave
// par défaut, "master"
#define MODBUS_PREFIXE_TYPE_LIAISON_RESEAU "-DLL"
#define MODBUS_PREFIXE_DLL_MASTER			"RtuMaster"
#define MODBUS_PREFIXE_DLL_SLAVE			"RtuSlave"
#define MODBUS_PREFIXE_DLL_TCPIP  			"Tcpip"
#define MODBUS_PREFIXE_DLL					"DevIOIEDLLMODBUS"

#define MODBUS_RTU_MAX_CHANNEL		512		// une IE peut géréer jusqu'à 512 voies en parallèle

#define MODBUS_ADR_LIAISON_DIFFUSION	0	// adresse de diffusion

#define MODBUS_MIN_ADR_LIAISON	0		// 0 : adresse de difusion 
										// 1 à 247		: Adresses esclaves individuelles	
										// 248 à 255	: Adresses réservées
#define MODBUS_MAX_ADR_LIAISON	255		// 255 esclaves possible sur un réseau
										// modbus couche liaison

#define MODBUS_DEFAULT_TIME_OUT		500		// 500 milliseconde de time out réponse


// prefixe réservé à l'adressafe standard sans spécification de l'adresse complète de 
// niveau réseau. Prefixe utilisé dans devIo Studio
#define  MODBUS_PREFIXE_CONF_ADR			"MODBUS"	// adresse d'une station quelconque sur le réseau

// prefixes réservés à l'adressage standard avec spécification de l'adresse complète de 

#define MODBUS_PREFIXE_PARAMETER_SERVER	"SERVER" // indique que l'équipement est "interne" à
										// l'interface IE et qu'il est un SERVEUR

// paramètres de DevIO Studio pour un équipement
#define PARAMETER_WAIT			"-WAIT"			// temps d'attente de com après dialogue avec l'équipement

#define PARAMETER_WAIT_SLAVE	"-WSLAVE"		// temps d'attente de com entre dialogue esclave et maître
#define DEFAULT_PARAMETER_WAIT_SLAVE	50		// 50 ms par défaut

#define PARAMETER_TIME_FLOW		"-TFLOW"		// 
#define DEFAULT_PARAMETER_TIME_FLOW		50		// 50 ms par défaut de temps inter-caractère pour détection de fin de trame..

#define DEFAULT_TIME_OUT		1000			// 1 s = 1000 ms

// code d'état des téléchargement de fichiers
#define MODBUS_PREFIXE_ADR_IN_PROCESS				"FILE_PROCESSING"	// BOOL (= TRUE durant le transfert)
#define MODBUS_PREFIXE_ADR_STATE					"FILE_STATE"		// BYTE
#define MODBUS_PREFIXE_ADR_POURCENT_FILE_LOAD		"FILE_%_LOAD"		// DOUBLE
#define MODBUS_PREFIXE_ADR_FILE_SIZE				"FILE_SIZE"			// ULONG	
#define MODBUS_PREFIXE_ADR_CURRENT_LINE				"FILE_LINE"			// ARRAY (max 122)
#define MODBUS_PREFIXE_ADR_CURRENT_SIZE_TRANSMIT	"FILE_SIZE_TRANSFERED"			// ARRAY (max 122)

