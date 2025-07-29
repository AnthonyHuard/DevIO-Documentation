/******************************************************************************/
//
// NOM DU FICHIER: TelyoXmlDiscoverySetupImportDll.h			
//								
//   COMMENTAIRES:				
//
//   Fichier des fonctions des fonctions d'initialisation des Librairies dynamiques 
//   de gestion de l'autodécouverte, l'auto cofiguration et l'import
//	 des équipements pilotés par DEVIO dans le
//   cadre du projet TELYO III (ELYO PARIS sous sous-traitance CGI PARIS).
//
//   COMPILATION :	
//					
//   LIBRAIRIE   :	
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette -    E.DECKE			21/08/2007

// Rq : DevIO est un produit déposé à l'Agence de Pprotection des Programmes.
//
/******************************************************************************/

#include "libxml/tree.h"

#include "devio.h"

#include "DevIODbManagement.h"

#define TELYO_DISCOVERY_DLL_VERSION	"1.0"

#define ARG_PATH_XML	"-PATH_XML" // argument précisant le répertoire racine des échanges XML
#define ARG_DB_MODELS	"-PATH_MODELS"   // arguments précisant la localisation de la base des models d'équipements auto découverts
#define ARG_NO_TIMEZONE	"-NO_TZ"
#define ARG_EXPORT_CSV	"-ACCSV"
#define ARG_NO_DIFF_UPDATE	"-NODIF"

#define MODEL_S10		"S10"		// en accord avec la base de définition des modèles d'équipementgs -PATH_MODELS
#define MODEL_S15		"S15"
#define MODEL_S50		"S50"
#define MODEL_S500		"S500"
#define MODEL_S550		"S550"
#define MODEL_CELLBOX   "CELLBOX"
#define MODEL_TELBOX	"TELBOX"
#define MODEL_LS		"LS"
#define MODEL_LACBUS	"LACBUS"

#define MODEL_CLIP		"CLIP"
#define MODEL_FORCE		"FORCE"
#define MODEL_EASY		"EASY"
#define MODEL_DOMINNO	"DOMINNO"

#define MODEL_TBC		"TBC"
#define MODEL_XFLOW		"XFLOW"
#define MODEL_IQ2		"IQ2"
#define MODEL_IQ3		"IQ3"
#define MODEL_STCTELYO	"STCTELYO"
#define MODEL_BACNET	"BACNET"
#define MODEL_VT		"VT"
#define MODEL_P400XI_TCP	"P400XI_TCP"
#define MODEL_P400XI_RTU	"P400XI_RTU"

#define TELYO_FOLDER_HISTORICAL	"history" // comme sous DevI/O, répertoire sous la Base binaire

#define DIR_IMPORT_XML		"Import"		// répertoires pour l'auto configuration
#define DIR_SETUP_XML		"UpDate"			// l'auto découverte et l'import XML TELYO
#define DIR_DISCOVERY_XML	"Discovery"  
#define DIR_REQUEST_XML		"Request"  
#define DIR_RESPONSE_XML	"Response"  
#define DIR_RESPONSE_CSV	"CSV"  
#define DIR_TIMEZONE_XML	"TimeZone"		// répertoire pour les programmes horaires
#define DIR_DELETE_XML		"Delete"
#define DIR_CONTROL_XML		"Control"
#define DIR_DNC_XML			"DncOperation"
#define DIR_REQUEST_SAP_XML	"SAP"

#define FILE_REQUEST_CSV	".IO.csv"
#define FILE_REQUEST_CSV_EQ	".Device.csv"
#define FILE_REQUEST_XML	".xml"
#define FILE_REQUEST_BUSY	".busy"
#define FILE_REQUEST_DONE	".ended"
#define FILE_REQUEST_BAD	".bad"

#define IMPORT_TOOL_PCTEXT		"PCTEXT"
#define IMPORT_TOOL_SOFTOOLS	"SOFTOOLS"
#define IMPORT_TOOL_PERAXML		"PERAX"
#define IMPORT_TOOL_SMS_SOFREL	"SMS_SOFREL"
#define IMPORT_TOOL_SINCOM		"SCVARSET"
#define IMPORT_TOOL_CSV_IMPORT	"CSVImport"
#define IMPORT_TOOL_IJINUS		"IJINUS"
#define IMPORT_TOOL_VT			"VT"
#define IMPORT_TOOL_TBOX		"TBOX"
#define IMPORT_TOOL_LERNE		"LERNE"
#define IMPORT_TOOL_S7			"S7"
#define IMPORT_TOOL_KEP_FOCAS	"KEP_FOCAS"
#define IMPORT_TOOL_KEP_S7		"KEP_S7"
#define IMPORT_TOOL_OPCUA		"OPCUA"
#define IMPORT_TOOL_BACnet		"BACnet"

#define TELYO_ID_USER_CGI		"-p1"	// Ed 8/11/2007 suite demande CGI
#define TELYO_ID_PASSWORD_CGI	"-p2"
#define TELYO_ID_USER			"-ID1"	
#define TELYO_ID_PASSWORD		"-ID2"

#define TELYO_FORMAT_ENTIER		"1"
#define TELYO_FORMAT_BOOLEEN	"2"
#define TELYO_FORMAT_REEL		"3"
#define TELYO_FORMAT_DATE		"4"
#define TELYO_FORMAT_CHAINE		"5"



// définitions des noeuds et attributs des fichiers XML associés à l'autodécouverte 
/*
<?xml version="1.0" encoding="UTF-8" standalone="yes"?>
<DevioDiscoveryRequest>
	<Device Name ="Ascii Value" Pin ="Ascii Value" Model ="Acsii value">
		<DeviceParameters  Address="Ascii string">
		</ DeviceParameters>
		<DeviceCall> 
			<Call Address= "Ascii String" Parameters="Ascii String" >
			</Call>
		</DeviceCall>
		<Import Tool="Ascii string" PathFile="" >
		</ Import >
	</Device >
< Device>
</ Device>
</ DevioDiscoveryRequest >
*/

#define XML_VERSION							"1.0"

#define XML_ASCII_BOOL_TRUE					"1"
#define XML_ASCII_BOOL_FALSE				"0"
#define XML_ASCII_START_WARM				"0"

#define XML_NODE_IE							"IE"
#define XML_ATTRIBUT_PROGRAM				"Program"
#define XML_ATTRIBUT_ARGUMENTS				"Arguments"
#define XML_ATTRIBUT_TIMEOUT				"Timeout"
#define XML_ATTRIBUT_RETRIES				"Retries"
#define XML_ATTRIBUT_SERVICES				"Services"
#define XML_ATTRIBUT_TRACE					"Trace"
#define XML_NODE_IC							"IC"
#define XML_ATTRIBUT_LINKTYPE				"LinkType"
#define XML_NODE_CHANNEL					"Channel"
#define XML_ATTRIBUT_CHANNELPARAMETERS		"ChannelParameters"
#define XML_NODE_IN							"In"
#define XML_NODE_DEVIO_DISCOVERY_REQUEST	"DiscoveryRequest"
#define XML_NODE_DEVICE						"Device"
#define XML_ATTRIBUT_NAME					"Name"
#define XML_ATTRIBUT_PIN					"Pin"
#define XML_ATTRIBUT_MODEL					"Model"
#define XML_NODE_DEVICE_PARAMETERS			"DeviceParameters"
#define XML_ATTRIBUT_ADDRESS				"Address"
#define XML_ATTRIBUT_KIND					"Kind"
#define XML_ATTRIBUT_NUMCHANNEL				"Number"
#define XML_ATTRIBUT_PARAMETERS				"Parameters"
#define XML_ATTRIBUT_DEVICE_CALL			"DeviceCall"
#define XML_NODE_CALL						"Call"
#define XML_NODE_IMPORT						"Import"
#define XML_ATTRIBUT_TOOL					"Tool"
#define XML_ATTRIBUT_PATHFILE				"PathFile"
#define ATTRIBUT_DEVICE_TIMEOUT "Timeout"
#define ATTRIBUT_DEVICE_RETRIES "Retries"
#define XML_NODE_CHANNEL_PARAMETERS				"ChannelParameters"
#define XML_ATTRIBUT_INACTIVITYDETECTIONDELAY	"InactivityDetectionDelay"
#define XML_ATTRIBUT_TIMEOUTSESSION				"TimeOutSession"
#define XML_ATTRIBUT_SPEED						"Speed"
#define XML_ATTRIBUT_PARITY						"Parity"
#define XML_ATTRIBUT_STOPBITS					"StopBits"
#define XML_ATTRIBUT_DATABITS					"DataBits"
#define XML_ATTRIBUT_RTSFLOWCONTROL				"RtsFlowControl"
#define XML_ATTRIBUT_CTSFLOWCONTROL				"CtsFlowControl"
#define XML_ATTRIBUT_DSRFLOWCONTROL				"DsrFlowControl"
#define XML_ATTRIBUT_DTRFLOWCONTROL				"DtrFlowControl"
#define XML_ATTRIBUT_DSRSENSITIVITY				"DsrSensitivity"
#define XML_ATTRIBUT_OUTXONXOFF					"OutXonXoff"
#define XML_ATTRIBUT_INXONXOFF					"InXonXoff"
#define XML_ATTRIBUT_XONLIMIT					"XonLimit"
#define XML_ATTRIBUT_XOFFLIMIT					"XoffLimit"
#define XML_ATTRIBUT_XONCHAR					"XonChar"
#define XML_ATTRIBUT_XOFFCHAR					"XoffChar"

// définitions des noeuds et attributs suplémentaires des fichiers XML associés à la réponse d'autodécouverte 
//
#define XML_NODE_DEVIO_DB_UPDATE			"DevioDbUpdate"
#define XML_NODE_CONNECTION					"Connection" // </ConnectionX> avec X de 1 à 8
#define XML_ATTRIBUT_CHANNEL				"Channel"

#define XML_NODE_DEVIO_DELETE_REQUEST		"DeleteRequest"

#define XML_NODE_ALL_PARAMETERS				"Parameters"
#define XML_NODE_NOBLOCKS					"NoBlocks"
#define XML_NODE_ALL_BLOCKS					"AllBlocks"
#define XML_NODE_ALL_HISTORICALS			"AllHistoricals"
#define XML_NODE_ALL_FILES					"AllFiles"
#define XML_NODE_ALL_VARIABLES				"AllVariables"

#define XML_NODE_BLOCKS						"Blocks"
#define XML_NODE_IO							"IO"
#define XML_NODE_LOGICAL					"Logical"
#define XML_NODE_PHYSICAL					"Analog"
#define XML_NODE_COUNTER					"Counter"
#define XML_NODE_CHRONOMETER				"Chronometer"
#define XML_NODE_ALARM						"Alarm"
#define XML_ATTRIBUT_MNEMONIC				"Mnemonic"
#define XML_ATTRIBUT_DESCRIPTION			"Description"
#define XML_ATTRIBUT_PERIODICITY			"Periodicity"
#define XML_ATTRIBUT_IOTYPE					"IOType"
#define XML_ATTRIBUT_TYPE					"Type"
#define XML_ATTRIBUT_EVENT					"Event"
#define XML_ATTRIBUT_OPC					"OPC"
#define XML_ATTRIBUT_DDE					"DDE"
#define XML_ATTRIBUT_LOGS					"Logs"
#define XML_ATTRIBUT_SNMP					"SNMP"
#define XML_ATTRIBUT_LAST_VALUE				"LastValue"
#define XML_ATTRIBUT_ARCHIVE				"Archive"
#define XML_ATTRIBUT_INPUTEQUATION			"InputEquation"
#define XML_ATTRIBUT_OUTPUTEQUATION			"OutputEquation"
#define XML_ATTRIBUT_START					"Start"
#define XML_ATTRIBUT_DEFAULTVALUE			"DefaultValue"
#define XML_ATTRIBUT_ELEMENTS				"Elements"
#define XML_ATTRIBUT_FORMAT					"Format"
#define XML_ATTRIBUT_HISTORIC_LINK			"HistoricLink"
#define XML_ATTRIBUT_BLOCHISTOADDR			"AddressBlock"
#define XML_ATTRIBUT_DATAHISTOADDR			"Address"
#define XML_ATTRIBUT_DATALINKADDR			"LinkAddress"
#define XML_ATTRIBUT_DELTA					"Delta"
#define XML_ATTRIBUT_EQUATION				"Equation"
#define XML_ATTRIBUT_SOURCE					"Source"
#define XML_ATTRIBUT_CONDITION				"Condition"
#define XML_ATTRIBUT_LIFECYCLE				"LifeCycle"
#define XML_ATTRIBUT_ACTIVATIONDELAY		"ActivationDelay"
#define XML_ATTRIBUT_DEACTIVATIONDELAY		"DeactivationDelay"
#define XML_ATTRIBUT_ACTIVESTATEMESSAGE		"ActiveStateMessage"
#define XML_ATTRIBUT_UNACTIVESTATEMESSAGE	"UnactiveStateMessage"
#define XML_ATTRIBUT_MASKING				"Masking"
#define XML_ATTRIBUT_BOUND1TYPE				"Bound1Type"
#define XML_ATTRIBUT_BOUND1					"Bound1"
#define XML_ATTRIBUT_COMPARISON1			"Comparison1"
#define XML_ATTRIBUT_BOUND2TYPE				"Bound2Type"
#define XML_ATTRIBUT_BOUND2					"Bound2"
#define XML_ATTRIBUT_COMPARISON2			"Comparison2"

#define XML_ATTRIBUT_FLAGS					"Flags"

#define XML_NODE_FILES						"Files"
#define XML_ATTRIBUT_INPUTFOLDER			"InputFolder"
#define XML_ATTRIBUT_OUTPUTFOLDER			"OutputFolder"

#define XML_NODE_DATETIME					"DateTime"
#define XML_ATTRIBUT_YEAR_ADDRESS			"YearAddress"
#define XML_ATTRIBUT_MONTH_ADDRESS			"MonthAddress"
#define XML_ATTRIBUT_DAY_ADDRESS			"DayAddress"
#define XML_ATTRIBUT_HOUR_ADDRESS			"HourAddress"
#define XML_ATTRIBUT_MINUTE_ADDRESS			"MinuteAddress"
#define XML_ATTRIBUT_SECOND_ADDRESS			"SecondAddress"
#define XML_ATTRIBUT_WEEKDAY_ADDRESS		"WeekDayAddress"
#define XML_ATTRIBUT_WEEKNUMBER_ADDRESS		"WeekNumberAddress"

#define XML_NODE_HISTORICAL					"Historical"
#define XML_ATTRIBUT_STORAGEFOLDER			"StorageFolder"

#define XML_NODE_OTHERS						"Others"
#define XML_NODE_ESLOGIQUES					"ESLogiques"

#define XML_ATTRIBUT_NUMERO					"Numero"
#define XML_ATTRIBUT_LIBELLE				"Libelle"
#define XML_ATTRIBUT_FORMAT					"Format"
#define XML_ATTRIBUT_ITEMOPC				"ItemOPC"
#define XML_ATTRIBUT_HISTORISATION			"Historisation"
#define XML_ATTRIBUT_ITEMOPC_HISTO			"ItemOPCHistorique"
#define XML_ATTRIBUT_ITEMOPC_ALARM			"ItemOPCAlarme"
#define XML_ATTRIBUT_ITEMOPC_SUMMARY		"ItemOPCBilan"
#define XML_ATTRIBUT_SUFFIXE_ETAT0			"SuffixeEtat0"
#define XML_ATTRIBUT_SUFFIXE_ETAT1			"SuffixeEtat1"
#define XML_ATTRIBUT_ETAT_NORMAL			"EtatNormal"

#define XML_NODE_EQUIPEMENT					"Equipement"
#define XML_NODE_ESANALOGIQUES				"ESAnalogiques"
#define XML_ATTRIBUT_MINIMUM_ELEC			"Minimum"
#define XML_ATTRIBUT_MAXIMUM_ELEC			"Maximum"
#define XML_ATTRIBUT_MINIMUM_PHYS			"Minimum" // On part du principe que l'on met le minimum "réel" dans Minimum
#define XML_ATTRIBUT_MAXIMUM_PHYS			"Maximum" // et le maxi...
#define XML_ATTRIBUT_UNITES					"Unites"

#define XML_NODE_HISTORIQUES				"Historiques"

#define XML_NODE_PROGRAMMES_HORAIRES		"ProgrammesHoraires"
#define XML_NODE_PERIODE					"Periode"
#define XML_ATTRIBUT_CODE					"Code"

#define XML_ATTRIBUT_MODELE								"Modele"
#define XML_ATTRIBUT_VERSION_LOGICIELLE					"VersionLogicielle"
#define XML_ATTRIBUT_RESULTAT_DECOUVERTE				"ResultatDecouverte"
#define XML_ATTRIBUT_MSG_RESULTAT_DECOUVERTE			"Message"
#define XML_ATTRIBUT_GESTION_HEURE_ETE_HIVER			"GestionHeureEteHiver"
#define XML_ATTRIBUT_GESTION_HEURE_TEST_CYCLIQUE		"HeureTestCyclique"
#define XML_ATTRIBUT_GESTION_PERIODICITE_TEST_CYCLIQUE	"PeriodiciteTestCyclique"
#define XML_ATTRIBUT_NOMBRE_ES							"NombreES"
#define XML_ATTRIBUT_NUMERO_TELEPHONE					"NumeroTelephone"

#define XML_ATTRIBUT_IE_INTERFACE			"Interface"
#define XML_ATTRIBUT_DEVIO					"DevIO"
#define XML_ATTRIBUT_DLL					"DLL"
#define XML_ATTRIBUT_DATETIME				"DateTime"

//XML CONTROL

#define XML_NODE_DEVIO_CALL					"DevioCall"
#define XML_NODE_IOCTR						"Ioctrl"
	
#define XML_ATTRIBUT_RESULT					"Result"
#define XML_ATTRIBUT_DISCONNECTONEXIT		"DisconnectOnExit"
#define XML_ATTRIBUT_EXITONERROR			"ExitOnError"
#define XML_ATTRIBUT_NUMBER					"Number"
#define XML_ATTRIBUT_CHANNEL_NAME			"ChannelName"	
#define XML_ATTRIBUT_CHANNEL_STATE			"ChannelState"

#define XML_ATTRIBUT_SUBSAMPLING_MIN		"Subsampling"
#define XML_ATTRIBUT_SUBSAMPLING_SEC		"SubsamplingSec"
#define XML_ATTRIBUT_SUBSAMPLING_TIME_OFF	"SubsamplingTimeOffset"

enum e_TelyoDiscoveryErrors{
	TELYO_BAD_MODEL = 0xf001,
	TELYO_FILE_UNCOMPLETE,
	TELYO_FILE_XML_ERROR,
	TELYO_MAX_ERROR
};

typedef enum e_TelyoAction{
	TELYO_DISCOVERY = 1,
	TELYO_IMPORT,
	TELYO_SETUP,
	TELYO_DELETE,
	TELYO_MAX_ACTION
}TELYO_ACTION;

typedef enum e_TelyoCallKind{
	TELYO_UNKNOWN_KIND,
	TELYO_PSTN,
	TELYO_TCPIP_S,
	TELYO_TCPIP_C,
	TELYO_UDPIP,
	TELYO_TLSIP,
	TELYO_NULL_KIND,
	TELYO_MAX_CALL_KIND
}TELYO_CALL_KIND;

typedef struct _TelyoXmlDeviceRequest{
	TELYO_ACTION	usDiscoveryImportSetup;
	TELYO_CALL_KIND usCallKind[DEVIO_MAX_CHANNEL_EQ];
	CHAR achInterfaceEquipment[DEVIO_LEN_OBJECT_NAME+1];
	CHAR achName[DEVIO_LEN_OBJECT_NAME+1];			// nom de l'équipement objet de la demande
	CHAR achPin[DEVIO_LEN_PARAMETERS+1];			// chaîne de code d'accès
	CHAR achModel[DEVIO_LEN_OBJECT_NAME+1];			// Model de l'équipement
	CHAR achProtocolAddress[DEVIO_LEN_ADDRESS+1];	// adresse de l'équipement
	CHAR achProtocolParameters[DEVIO_LEN_PARAMETERS+1];// paramètres de l'équipement
	CHAR achCallAddress[DEVIO_MAX_CHANNEL_EQ][DEVIO_LEN_CALL_ADDRESS+1];		// Numéro de téléphone
	CHAR achCallParameters[DEVIO_MAX_CHANNEL_EQ][DEVIO_LEN_PARAMETERS+1];	// paramètres d'appel
	CHAR achUser[DEVIO_LEN_USER + 1];
	CHAR achPassword[DEVIO_LEN_PASSWORD + 1];
	xmlDocPtr psXMLDocument ;  // Document XML associé à la demande ou réponse dans le cas d'imcompréhension de la demande
	xmlDocPtr psXMLResultDocument ;  // Document XML associé à la réponse par défaut  ou finale
	xmlNodePtr psXMLRootElement;	// noeud racine
	xmlNodePtr psXMLResultRootElement;
	xmlNodePtr psXMLNodeDevIOUpdate; // Noeud XML Sur l'update = root
	xmlNodePtr psXMLNodeDevice;		 // Noeud XML Sur l'équipement
	xmlNodePtr psXMLNodeAllParameters; // Noeud "paramètres équipement"
	xmlNodePtr psXMLNodeOthers;		 // Noeud "autres paramètres"
	xmlNodePtr psXMLNodeOthersEquipement; // Noeud autre "équipement"
	xmlNodePtr psXMLNodeOthersAna;	 // Noeud "autres paramètres" IO analogique
	xmlNodePtr psXMLNodeOthersLog;	 // Noeud "autres paramètres" IO Logique
	xmlNodePtr psXMLNodeOthersHisto;	 // Noeud "autres paramètres" Historiques
	xmlNodePtr psXMLNodeOthersFile;	 // Noeud "autres paramètres" Fichiers
	xmlNodePtr psXMLNodeNoBlock;	 // Noeud pour les E/S hors bloc
	xmlNodePtr psXMLNodeAllBlocks;   // Noeud "de tous les blocs"
	xmlNodePtr psXMLNodeBlock;		 // Noeud sur le bloc courant
	xmlNodePtr psXMLNodeAllVariables;   // Noeud "de toutes les variables"
	xmlNodePtr psXMLNodeAllHistos;	   // Noeud "de tous les Histos"
	xmlNodePtr psXMLNodeHisto;		 // Noeud sur l'historique courant
	xmlNodePtr psXMLNodeAllFiles;	   // Noeud "de tous les fichiers"
	CHAR achFileXmlRequest[MAX_PATH+1];// répertoire et fichier associé à la demande
	CHAR achFileXmlResponse[MAX_PATH+1];// répertoire et fichier associé à la réponse
	FILE  *hFileResponse;
	CHAR achBlockName[DEVIO_LEN_OBJECT_NAME+1];
	CHAR achImportPathFile[MAX_PATH+1];
	CHAR achImportTool[MAX_PATH+1];
	PVOID pvNamesMap;
}TELYO_XML_DEVICE_REQUEST, *PTELYO_XML_DEVICE_REQUEST;

typedef struct _TelyoDiscoveryContext{
	BOOL bDevIOStopRequest;								// demande d'arret de DeVIO
	DEVIO_DISCOVERY_DLL_SETUP_PARAMETERS sParameters;	// paramètres de Setup Fournis par DEVIO
	CHAR								 achRootPathXml[MAX_PATH+1];// répertoire racine des répertoires de demande et réponses d'auto découverte XML
	CHAR								 achDirDbModels[MAX_PATH+1];// répertoire racine des répertoires de demande et réponses d'auto découverte XML
	DWORD	dwThread;		// ID du thread de surveillance des demandes XML
	HANDLE  hThread;		// Handle du thread de surveillance des demandes par fichier XML..
	CHAR achTimeZoneUnloadSave[MAX_PATH+1];// répertoire de sauvegarde des fichiers programmes horaires par transmetteur
	BOOL	bNoTimeZone;
	BOOL	bExportToCSV;
	BOOL	bNoDifferential;
	BOOL	bIsSAP;
	HANDLE  hsemStop;
}TELYO_DISCOVERY_CONTEXT, *PTELYO_DISCOVERY_CONTEXT,
 TELYO_SETUP_CONTEXT, *PTELYO_SETUP_CONTEXT,
 TELYO_CONTROL_CONTEXT, *PTELYO_CONTROL_CONTEXT;


extern TELYO_DISCOVERY_CONTEXT TelyoDiscovery;	// contexte de données globales de la DLL
extern TELYO_DISCOVERY_CONTEXT TelyoSetup;	// contexte de données globales de la DLL
extern TELYO_DISCOVERY_CONTEXT TelyoImport;	// contexte de données globales de la DLL d'importation SOFREL et PCTEXT
extern TELYO_DISCOVERY_CONTEXT TelyoTimeZone;// contexte de données globales de la DLL des programmes horaires
extern TELYO_DISCOVERY_CONTEXT TelyoDnc;	// contexte de données globales de la DLL Dnc.

extern USHORT TelyoNumType2Id(USHORT usObjectType, DEVIO_OBJECT_NUMBER usObjectNumber,_PDEVIO_ID psDevIOId);
extern USHORT TelyoStartSofToolsEquipmentImport(PTELYO_XML_DEVICE_REQUEST psDevice,
										_DEVIO_EQUIPMENT sDevioEquipment,
										CHAR achImportPathFile[],
										BOOL sms);
extern USHORT TelyoStartPCTextEquipmentImport(PTELYO_XML_DEVICE_REQUEST psDevice,
										_DEVIO_EQUIPMENT sDevioEquipment,
										CHAR achImportPathFile[]);
extern USHORT TelyoStartVTEquipmentImport(PTELYO_XML_DEVICE_REQUEST psDevice,
										_PDEVIO_EQUIPMENT psDevioEquipment,
										CHAR achImportPathFile[]);
extern USHORT TelyoStartPeraxEquipmentImport(PTELYO_XML_DEVICE_REQUEST psDevice,
										_DEVIO_EQUIPMENT sDevioEquipment,
										CHAR achImportPathFile[]);

extern USHORT StartLACBUSEquipmentImport(PTELYO_XML_DEVICE_REQUEST psDevice,
										_DEVIO_EQUIPMENT sDevioEquipment,
										CHAR achImportPathFile[]);




#ifdef __cplusplus
extern "C" {
#endif

extern USHORT StartSincomScvarsetEquipmentImport(PTELYO_XML_DEVICE_REQUEST psDevice,
										_DEVIO_EQUIPMENT sDevioEquipment,
										CHAR achImportPathFile[]);
extern USHORT StartFocasEquipmentImport(PTELYO_XML_DEVICE_REQUEST psDevice,
										_DEVIO_EQUIPMENT sDevioEquipment,
										CHAR achImportPathFile[]);

extern USHORT StartIjinusEquipmentImport(PTELYO_XML_DEVICE_REQUEST psDevice,
										_DEVIO_EQUIPMENT sDevioEquipment,
										CHAR achImportPathFile[]);

extern USHORT TelyoStartPeraxCSVEquipmentImport(PTELYO_XML_DEVICE_REQUEST psDevice,
										_DEVIO_EQUIPMENT sDevioEquipment,
										CHAR achImportPathFile[]);
extern USHORT StartTboxEquipmentImport(PTELYO_XML_DEVICE_REQUEST psDevice,
										_DEVIO_EQUIPMENT sDevioEquipment,
										CHAR achImportPathFile[]);
extern USHORT StartLerneEquipmentImport(PTELYO_XML_DEVICE_REQUEST psDevice,
										_DEVIO_EQUIPMENT sDevioEquipment,
										CHAR achImportPathFile[]);

extern USHORT StartKepwareEquipmentImport(PTELYO_XML_DEVICE_REQUEST psDevice,
										_DEVIO_EQUIPMENT sDevioEquipment,
										CHAR achImportPathFile[]);

extern INT TelyoFileRename( PSZ pszFileOld, PSZ pszFileNew );
extern BOOL TelyoCheckFindFile( PSZ pszFile );
extern USHORT TelyoSetAddressAndParameters(PCHAR pchModel, PCHAR pchImportTool, PCHAR pchInterfaceEq, PCHAR pchProtocolAddress, PCHAR pchProtocolParameters, TELYO_CALL_KIND eCallKind, PCHAR pchCallAddress);
extern BOOL TelyoExtractUserPasswordPsz(PSZ pszAllParameters,PSZ pszUser,PSZ pszPassword);
extern TELYO_CALL_KIND TelyoCallKindFromString( const char *prop_val );
extern VOID TelyoSetCallAddress( PTELYO_XML_DEVICE_REQUEST *ppsDevice, _PDEVIO_EQUIPMENT psDevioEquipment );
extern VOID CreateRealName(PSZ pszOut,PSZ pszIn,PSZ pszSuffix,PTELYO_XML_DEVICE_REQUEST psRequest,BOOL bUnic,PSZ pszAddress);
extern VOID CleanName(PSZ pszOut,PSZ pszIn);
extern VOID FreeNamesMap(PTELYO_XML_DEVICE_REQUEST psRequest);

extern void MergeParameters(PUCHAR pucParameters, const char *property);
extern VOID TelyoSetAsciiValue(USHORT usObjectType, _PDEVIO_VALUE psValue, PSZ pszValue);

#ifdef __cplusplus
}
#endif