/*------------------------------------------------------------------------------|
|														Date	XX/XX/XXXX		|
|	Nom du fichier : DevioManagerSNMP.H						 					|
|														Auteur: Julian RITOU	|
--------------------------------------------------------------------------------|
|	Ce fichier contient les definition du projet et les points d'entrées de		|
|	la DLL																		|
|																				|
|																				|
|------------------------------------------------------------------------------*/



#ifdef DEVIOMANAGERSNMP_EXPORTS
#define INTERFAGENTSNMP  __declspec(dllexport)
#else
#define INTERFAGENTSNMP  __declspec(dllimport)
#endif



#define	CLE_OBJECT_OID	"OBJECT_OID"
#define	CLE_OBJECT_TYPE "OBJECT_TYPE"
#define	CLE_OBJECT_VAL	"OBJECT_VAL"

#define CLE_MIB_OID		"MIB_OID"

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


#define TECHNILOG_PREFIX				".1.3.6.1.4.1.70"
#define TECHNILOG_PREFIX_TRAP			"1.3.6.1.4.1.70"
//PCHAR
typedef	 struct	  s_SNMPINFOVAR{	
	

	AsnAny  SnmpValue;
	UCHAR	aucName[MAX_PATH];
	/*
	int		iType ;		    // type d'acces (R,W,RW)
	int		iAcces;			// synchrone assynchrone etc.....
	int		iFormat;		// type de var (bool, int .....;)
	CHAR	aucNomVar[OPCDEVIO_LEN_OBJECT_NAME+1]; // nom de la var Max 50 caract.
	DWORD   dwIntName;		// ID de la var au sens Softing
	ULONG	ulHandle;		// ID de la var fourni par le prog qui utilise ServOPC
    _OPCDEVIO_VALUE  Valeur;			// valeur de la var
	USHORT	usEtat;		// Etat de la var
	FILETIME fTime*/

}SNMPINFOVAR,	FAR *PSNMPINFOVAR;

//PFCTECROPC type pointeur sur la fonction CALLBACK des traps SNMP 
typedef USHORT    (*PFCTECRSNMP)	 (PSNMPINFOVAR pInfoVar); 

//Structure  pour la foction initialision
typedef	 struct	  s_SNMPINIT{			
	CHAR	aucRepBase[MAX_PATH]; // Répertoire de la base
	PFCTECRSNMP	pFctEcrSNMP;			// nom de la fct appele en callback par la DLL 
}SNMPINIT,	FAR *SNMPCINIT;

//Structure pour le fichier DevioAgentMIB.txt
typedef struct s_INI_LECTURE
    {
    CHAR    achRubrique[80]; // Nom de la rubrique trouvée
    DWORD   dwTaille       ; // Taille du fichier.
    DWORD   dwIndexLecture ; // Index de lecture du fichier.
    PCHAR   pchVue         ; // Vue du fichier en mémoire.
    DWORD   dwFinRubrique  ; // Marqueur de fin d'une rubrique
    }INI_LECTURE, *PINI_LECTURE;


//import export
extern INTERFAGENTSNMP BOOL SNMPWriteVar(AsnAny str_SnmpValue, PSZ pszName);
extern INTERFAGENTSNMP BOOL InitAPIDLLSnmp(SNMPINIT strINIT);

