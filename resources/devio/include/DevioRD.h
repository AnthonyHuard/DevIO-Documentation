/***E0***********************************************************************
*																			*
*	TECHNILOG	(c) Technilog - Gif Sur Yvette								*
*																			*
****E1***********************************************************************
*																			*
*	Nom du Module					: XXXX									*
*	Nom du fichier					: DevioRedundancy.h						*
*	Numero de version				: 0.00									*
*	Date de derniere modification	: XX/XX/20XX							*
*																			*
****E2***********************************************************************
*																			*
*	DESCRIPTION :															*
*																			*
*	Fichier d'interface avec le module de redondance						*
*																			*
*																			*
*	COMPILATION :															*
*																			*
*																			*
*																			*
****E3***********************************************************************
* | Date         | Ver.Rev | Auteur | Origine                             |	*
* |--------------|---------|--------|-------------------------------------|	*
* | XX/XX/20XX   |   0.00  |  CT    | Creation                            |	*
* |              |         |        |                                     |	*
****E4***********************************************************************
*																			*
*	Liste des fonctions du fichier :										*
*																			*
*																			*
*																			*
*																			*
*****E5*********************************************************************/



// module de redondance
#define DEVIO_REDUNDANCY_EXE	"DevIORedundancy.exe"

#define DEVIO_HSEM_RD		"DEVIOSEMRD" // pour gestion des transfert de bases

// noms apiric des modules
#define DEVIO_REDUNDANCY_CLIENT	"DEVIORDCLIENT"
#define DEVIO_REDUNDANCY_SERVER	"SERVERDEVIORD"

// caractere de differenciation des modules principauc et secours
#define DEVIO_RD_CHAR_CLIENT_MAIN	'C' // principal / client (TCP)
#define DEVIO_RD_CHAR_SERVER_BACKUP	'S' // secours / serveur (TCP)

// mots cles de la ligne de commande
#define KEYCMD_RD			"-RD"
#define KEYCMD_RD_CLIENT	"-RDC"
#define KEYCMD_RD_SERVER	"-RDS"
#define KEYCMD_RD_IP		"-RDIP"
#define KEYCMD_RD_HOST		"-RDHOST"
#define KEYCMD_RD_DB		"-RDDB"
#define KEYCMD_RD_PORT		"-RDPORT"
#define KEYCMD_RD_WD		"-RDWD"
#define KEYCMD_RD_SNMP		"-RDSNMP"
#define KEYCMD_RD_DBARCHIVE	"-RDDBARCH"
#define KEYCMD_RD_LOG		"-RDLOG"
#define KEYCMD_RD_NOLOG		"-RDNOLOG"
#define KEYCMD_RD_OPTIONS	"-RDOPT"
#define KEYCMD_RD_EXCMDUNZIZ	"-EXCMDUNZ"
#define KEYCMD_RD_EXCMDZIP		"-EXCMDZ"
#define KEYCMD_RD_DEVIOSERVICE	"-SERVICE"

#define DEVIORDFLAG_LOG			0x0001
#define DEVIORDFLAG_SNMP		0x0002
#define DEVIORDFLAG_DBARCHIVE	0x0004


#define DELAY_MESSAGE_LIFE_MSG	10


enum e_DEVIO_REDUNDANCY_TYPE
{
	// annulation du parametre -RD x de la redondance (DEVIO_UNSIGNIFIANT) qu'on trouverait plus loin dans la ligne
	DEVIO_RD_CANCEL = -1,

	DEVIO_RD_NO = 0,		// aucune redondance
	DEVIO_RD_NOCONFANDTR,	// Désactive la redondance config + temps réel (cas du serveur de secours)
	DEVIO_RD_CONFANDTR,		// Active la redondance configuration + temps réel
	DEVIO_RD_NOTR,			// Désactive la redondance temps réel
	DEVIO_RD_TR,			// Active la redondance temps réel
	DEVIO_RD_NOCONF,		// Désactive la redondance configuration
	DEVIO_RD_CONF,			// Active la redondance configuration
	DEVIO_RD_MAX
};


typedef struct s_DevioRedundancyRequest
{
	CHAR						achDescription[DEVIO_LEN_OBJECT_DESCRIPTION + 1];
	_DEVIO_RECORD_DICTIONNARY	sDico;
	SIZE_T						usSizeOfStruct;
	PBYTE						pEntityStruct;
} S_DEVIO_REDUNDANCY_REQUEST, *PS_DEVIO_REDUNDANCY_REQUEST;


// dimensions des arguments en base de registre
// 2 path XML + 1 path base + 1 nom de machine
// + d'autres petits arguments (dimensionnes à MAX_PATH)
#define DEVIOLEN_REGISTRY_ARG 4 * (MAX_PATH + 1) + MAX_COMPUTERNAME_LENGTH + 1

typedef struct s_DevioRedundancyID
{
	LONG	lVersionTime;
	LONG	lTimeLocal;
	LONG	lTimeRemote;
	CHAR	achServerName[DEVIO_NAME_LAYER + 1]; // nom symbolique du serveur.
	CHAR	achHostName[MAX_COMPUTERNAME_LENGTH + 1];
	CHAR	achSharePath[MAX_PATH + 1];
	CHAR	achRDDatabase[MAX_PATH + 1];
	CHAR	achArguments[DEVIOLEN_REGISTRY_ARG + 1];
	ULONG	ulTime;
	USHORT	usMs;
} S_DEVIO_RD_ID, *PS_DEVIO_RD_ID;





extern DEVIO_API BOOL DevioRedundancyGetComputerName (PSZ pszHostName);
