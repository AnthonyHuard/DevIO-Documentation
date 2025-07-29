
#include <windows.h>
#include <mgmtapi.h>
#include <snmp.h>

// MIB Specifics.
#define MIB_PREFIX_LEN            MIB_OidPrefix.idLength
#define MAX_STRING_LEN            255

// MIB function actions.
#define MIB_ACTION_GET            ASN_RFC1157_GETREQUEST
#define MIB_ACTION_SET            ASN_RFC1157_SETREQUEST
#define MIB_ACTION_GETNEXT        ASN_RFC1157_GETNEXTREQUEST

// MIB Variable access privileges.
#define MIB_ACCESS_READ           0
#define MIB_ACCESS_WRITE          1
#define MIB_ACCESS_READWRITE      2

#define PATH_DEVIO_AGENT_MIB	"c:\\DevioAgentMib.txt"

// Macro to determine number of sub-oid's in array.
#define OID_SIZEOF(Oid)           (sizeof (Oid) / sizeof (UINT))

// MIB variable ENTRY definition. This structure defines the format for
// each entry in the MIB.

#define CLE_OBJECT_OID	"OBJECT_OID="
#define CLE_OBJECT_VAL	"OBJECT_VAL="
#define CLE_OBJECT_TYPE "OBJECT_TYPE="

#define CLE_MIB_OID		"MIB_OID="


#define STR_ASN_INTEGER					"ASN_INTEGER"
#define STR_ASN_UNSIGNED32				"ASN_UNSIGNED32"
#define STR_ASN_COUNTER64				"ASN_COUNTER64"
#define STR_ASN_OCTETSTRING				"ASN_OCTETSTRING"
#define STR_ASN_BITS					"ASN_BITS"
#define STR_ASN_OBJECTIDENTIFIER		"ASN_OBJECTIDENTIFIER"
#define STR_ASN_SEQUENCE				"ASN_SEQUENCE"
#define STR_ASN_IPADDRESS				"ASN_IPADDRESS"
#define STR_ASN_COUNTER32				"ASN_COUNTER32"
#define STR_ASN_GAUGE32					"ASN_GAUGE32"
#define STR_ASN_TIMETICKS				"ASN_TIMETICKS"
#define STR_ASN_OPAQUE					"ASN_OPAQUE"


typedef struct mib_entry
{
	AsnObjectIdentifier Oid;
	void* Storage;
	BYTE                Type;
	UINT                Access;
	UINT(*MibFunc) (UINT, struct mib_entry*,
		RFC1157VarBind*);
	struct mib_entry* MibNext;
} MIB_ENTRY;


typedef struct s_INI_LECTURE
{
	CHAR    achRubrique[80]; // Nom de la rubrique trouvée
	DWORD   dwTaille; // Taille du fichier.
	DWORD   dwIndexLecture; // Index de lecture du fichier.
	PCHAR   pchVue; // Vue du fichier en mémoire.
	DWORD   dwFinRubrique; // Marqueur de fin d'une rubrique
}INI_LECTURE, * PINI_LECTURE;

// Internal MIB structure.
extern MIB_ENTRY Mib[];
extern UINT      MIB_num_variables;

// Prefix to every variable in the MIB.
extern AsnObjectIdentifier MIB_OidPrefix;
extern HANDLE hSimulateTrap;
extern int n;
extern RFC1157VarBind TempVarBind;


// Function Prototypes.
UINT ResolveVarBind(
	IN OUT RFC1157VarBind* VarBind,       // Variable Binding to resolve
	IN UINT PduAction                     // Action that is specified in PDU
);

UINT MIB_leaf_func(
	IN UINT Action,
	IN MIB_ENTRY* MibPtr,
	IN RFC1157VarBind* VarBind
);

UINT MIB_Trap(
	IN UINT Action,
	IN MIB_ENTRY* MibPtr,
	IN RFC1157VarBind* VarBind);




VOID SNMP_FUNC_TYPE SnmpExtensionClose();

BOOL SNMP_FUNC_TYPE SnmpExtensionQuery(
	IN BYTE                   requestType,
	IN OUT RFC1157VarBindList* variableBindings,
	OUT AsnInteger* errorStatus,
	OUT AsnInteger* errorIndex);

BOOL SNMP_FUNC_TYPE SnmpExtensionTrap(
	OUT AsnObjectIdentifier* enterprise,
	OUT AsnInteger* genericTrap,
	OUT AsnInteger* specificTrap,
	OUT AsnTimeticks* timeStamp,
	OUT RFC1157VarBindList* variableBindings);

BOOL SNMP_FUNC_TYPE SnmpExtensionInit(
	IN  DWORD               dwTimeZeroReference,
	OUT HANDLE* hPollForTrapEvent,
	OUT AsnObjectIdentifier* supportedView);

BOOL SNMP_FUNC_TYPE DLLEntry(HANDLE hDll, DWORD dwReason, LPVOID lpReserved);

