#define TIMEOUT 6000 /* milliseconds */
#define RETRIES 3
#define MAX_OID_NAME_LENGTH 50
#define FUNCTION_SUCCESS 0
#define FUNCTION_FAILED -1

#define ARG_COMMUNITY  "-COMMUNITY "
#define ARG_TIMEOUT    "-TIMEOUT "
#define ARG_RETRIES	   "-RETRIES "	

// struture d'informations globales
typedef struct _DevIoContext{
	UCHAR aucInternalName[DEVIO_NAME_LAYER+1];	// nom symbolique de l'exécutable
	UCHAR aucServerName[DEVIO_NAME_LAYER+1];	// nom symbolique du serveur.
	_DEVIO_OBJECT_HANDLE	hHandle;			// handle du canal dans la base.
	USHORT usInterfaceNumber;					// indexe dans la base
	BOOL bLog;									// trace dans fichie log
	BOOL bScreen;								// trace ecran
}DEVIO_CONTEXT,*PDEVIO_CONTEXT;

#define		PARAM_AsnInteger32         "AsnInteger32"        
                                 
#define     PARAM_AsnUnsigned32        "AsnUnsigned32"       
#define     PARAM_AsnCounter64         "AsnCounter64"        
#define     PARAM_AsnOctetString       "AsnOctetString"      
#define     PARAM_AsnBits              "AsnBits"             
#define     PARAM_AsnObjectIdentifier  "AsnObjectIdentifier" 
#define     PARAM_AsnSequence          "AsnSequence"         
#define     PARAM_AsnIPAddress         "AsnIPAddress"        
#define     PARAM_AsnCounter32         "AsnCounter32"        
#define     PARAM_AsnGauge32           "AsnGauge32"          
#define     PARAM_AsnTimeticks         "AsnTimeticks"        
#define     PARAM_AsnOpaque            "AsnOpaque"           



// struture d'informations pour les traps sur les data 
typedef struct _SnmptrapContexte
{
	_DEVIO_OBJECT_HANDLE	Handle;
	UCHAR	aucEquipmentAddress[DEVIO_LEN_ADDRESS_EQUIPMENT+1];
	UCHAR	aucBlocAddress[DEVIO_LEN_ADDRESS+1];
	UCHAR	aucObjectAddress[DEVIO_LEN_ADDRESS+1];
	UCHAR   aucOID[(DEVIO_LEN_ADDRESS+1)*2];
	USHORT	usObjectType;
	USHORT  usIOType;
	_DEVIO_VALUE sDefaultValue;
	BOOL	bBlock;
	
}SNMP_TRAP_CONTEXT,*P_SNMP_TRAP_CONTEXT;


typedef struct s_thread_READ_WRITE{
	PDEVIO_SRV_READ pReadWriteData;
	USHORT usRid;							// identifiant de la requête.
	USHORT usLength;						// longueur de la requête
	USHORT usPriority;						// priorité de la requête
	
}DEVIO_THREAD_READ_WRITE,*P_DEVIO_THREAD_READ_WRITE ;




// struture d'informations pour l'agent d'un equipement
typedef struct _SnmpEquipContext
{
	LPSNMP_MGR_SESSION SNMPsession;
	CHAR   SNMPAgentName[DEVIO_LEN_ADDRESS_EQUIPMENT];
	CHAR   SNMPCommunity[DEVIO_LEN_ADDRESS];
	INT	   timeout;
	INT	   retries;
	_DEVIO_OBJECT_HANDLE hHandle;
	BOOL   bConnect;
	USHORT usEquipmentNumber;
	USHORT usLastState;
	DEVIO_SRV_IOCTRL_EQUIPMENT strEqCnxDcnx;
	DEVIO_MUTEX			hDevioSemEventAccesSNMP;//équipment
	

}SNMP_EQUIP_CONTEXT,*P_SNMP_EQUIP_CONTEXT;
