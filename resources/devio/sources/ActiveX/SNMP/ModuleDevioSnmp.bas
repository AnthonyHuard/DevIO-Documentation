Attribute VB_Name = "ModuleDevioSnmp"
Option Explicit


'CONSTANTES '''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''

'langue par défaut
Public Const DEF_LANGUAGE = FR_LANGUAGE


' MIB '''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''
Public Const CH_BEGIN_COMMENT = "--"
Public Const CH_MODULE_IDENTITY = "MODULE-IDENTITY"
Public Const CH_OBJECT_IDENTITY = "OBJECT-IDENTITY"
Public Const CH_OBJECT_IDENTIFIER = "OBJECT IDENTIFIER ::="
Public Const CH_OBJECT_TYPE = "OBJECT-TYPE"
Public Const CH_OBJECT_TYPE_FROM = "OBJECT-TYPE FROM"
Public Const CH_TRAP_TYPE = "TRAP-TYPE"
Public Const CH_TEXTUAL_CONVENTION = "TEXTUAL-CONVENTION"
Public Const CH_SYNTAX = "SYNTAX"
Public Const CH_ACCESS = "ACCESS"
Public Const CH_MAX_ACCESS = "MAX-ACCESS"
Public Const CH_STATUS = "STATUS"
Public Const CH_DESCRIPTION = "DESCRIPTION"
Public Const CH_END_BLOC = "::="
Public Const CH_DEFVAL = "DEFVAL"
Public Const CH_INDEX = "INDEX"
'mots cle pour les acces
Public Const CH_ACCESS_READ = "read-only"
Public Const CH_ACCESS_WRITE = "write-only"
Public Const CH_ACCESS_READ_WRITE = "read-write"
Public Const CH_ACCESS_NOT_ACCESSIBLE = "not-accessible"
Public Const CH_ACCESS_READ_CREATE = "read-create"
Public Const CH_ACCESS_ACCESSIBLE_FOR_NOTIFY = "accessible-for-notify"
'mots cle pour les types (SYNTAX)
Public Const CH_TYPE_NULL = "NULL"
Public Const CH_TYPE_COUNTER = "Counter"
Public Const CH_TYPE_GAUGE = "Gauge"
Public Const CH_TYPE_COUNTER32 = "Counter32"
Public Const CH_TYPE_GAUGE32 = "Gauge32"
Public Const CH_TYPE_UNSIGNED32 = "Unsigned32"
Public Const CH_TYPE_INTEGER32 = "Integer32"
Public Const CH_TYPE_COUNTER64 = "Counter64"
Public Const CH_TYPE_TIMETICKS = "TimeTicks"
Public Const CH_TYPE_IPADDRESS = "IpAddress"
Public Const CH_TYPE_OPAQUE = "Opaque"
Public Const CH_TYPE_NETWORKADDRESS = "NetworkAddress"
Public Const CH_TYPE_DATEANDTIME = "DateAndTime"
Public Const CH_TYPE_MACADDRESS = "MacAddress"
Public Const CH_TYPE_PHYSADDRESS = "PhysAddress"
Public Const CH_TYPE_SNMPUDPADDRESS = "SnmpUDPAddress"
Public Const CH_TYPE_SNMPOSIADDRESS = "SnmpOSIAddress"
Public Const CH_TYPE_SNMPIPXADDRESS = "SnmpIPXAddress"
'Public Const CH_TYPE_OBJECTIDENTIFIER = "OBJECTIDENTIFIER"
Public Const CH_TYPE_OBJECT_IDENTIFIER = "OBJECT IDENTIFIER"
'Public Const CH_TYPE_OCTETSTRING = "OCTETSTRING"
Public Const CH_TYPE_OCTET_STRING = "OCTET STRING"
Public Const CH_TYPE_DISPLAYSTRING = "DisplayString"
Public Const CH_TYPE_INTEGER = "INTEGER"
Public Const CH_SIZE = "SIZE"
Public Const CH_SEQUENCE_OF = "SEQUENCE OF"

'nombre d'elements de quelques string (a priori)
Public Const ELEMENT_NULL = 0
Public Const ELEMENT_COUNTER64 = 2
Public Const ELEMENT_IPADDRESS = 4
Public Const ELEMENT_OPAQUE = 0 'non trouve
Public Const ELEMENT_NETWORKADDRESS = ELEMENT_IPADDRESS
Public Const ELEMENT_DATEANDTIME = 11 'SIZE (8 | 11)
Public Const ELEMENT_MACADDRESS = 6
Public Const ELEMENT_PHYADDRESS = 0 'non trouve
Public Const ELEMENT_SNMPUDPADDRESS = 6
Public Const ELEMENT_SNMPOSIADDRESS = 85 'SIZE (1 | 4..85)
Public Const ELEMENT_SNMPIPXADDRESS = 12

'index pour les blocs d'informations
Public Const IDX_MODULE_IDENTITY = 1
Public Const IDX_OBJECT_IDENTITY = 2
Public Const IDX_OBJECT_TYPE = 3
Public Const IDX_OBJECT_IDENTIFIER = 4

'icones pour arbre
Public Const NUM_ICO_FOLDER = -1
Public Const NUM_ICO_NOTACCESSIBLE = 3
Public Const NUM_ICO_UNKNOW = 4
Public Const ICO_READ = CH_ACCESS_READ
Public Const ICO_WRITE = CH_ACCESS_WRITE
Public Const ICO_READ_WRITE = CH_ACCESS_READ_WRITE
Public Const ICO_NOT_ACCESSIBLE = CH_ACCESS_NOT_ACCESSIBLE
Public Const ICO_FOLDER = "folder"
Public Const ICO_UNKNOW = "unknow"

'formats
Public Const IDX_STRING = 0
Public Const IDX_BYTE = 1
Public Const IDX_CHAR = 2
Public Const IDX_UCHAR = 3
Public Const IDX_SHORT = 4
Public Const IDX_USHORT = 5
Public Const IDX_INT = 6
Public Const IDX_UINT = 7
Public Const IDX_LONG = 8
Public Const IDX_ULONG = 9
Public Const IDX_FLOAT = 10
Public Const IDX_DOUBLE = 11
Public Const IDX_BOOL = 12


'Parametres
Public Const MIB_TYPE_OCTET_STRING = "OCTET STRING"
Public Const MIB_TYPE_INTEGER32 = "Integer32"
Public Const MIB_TYPE_UNSIGNED32 = "Unsigned32"
Public Const MIB_TYPE_COUNTER32 = "Counter32"
Public Const MIB_TYPE_COUNTER64 = "Counter64"
Public Const MIB_TYPE_GAUGE32 = "Gauge32"
Public Const MIB_TYPE_IPADDRESS = "IpAddress"
Public Const MIB_TYPE_TIMETICKS = "TimeTicks"
Public Const MIB_TYPE_OPAQUE = "Opaque"
Public Const MIB_TYPE_SEQUENCE = "SEQUENCE"
Public Const MIB_TYPE_BITS = "BITS"
Public Const IDX_OCTET_STRING = 0
Public Const IDX_INTEGER32 = 1
Public Const IDX_UNSIGNED32 = 2
Public Const IDX_COUNTER32 = 3
Public Const IDX_COUNTER64 = 4
Public Const IDX_GAUGE32 = 5
Public Const IDX_IPADDRESS = 6
Public Const IDX_TIMETICKS = 7
Public Const IDX_OPAQUE = 8
Public Const IDX_SEQUENCE = 9
Public Const IDX_BITS = 10
Public Const ASN_OCTET_STRING = "AsnOctetString"
Public Const ASN_INTEGER32 = "AsnInteger32"
Public Const ASN_UNSIGNED32 = "AsnUnsigned32"
Public Const ASN_COUNTER32 = "AsnCounter32"
Public Const ASN_COUNTER64 = "AsnCounter64"
Public Const ASN_GAUGE32 = "AsnGauge32"
Public Const ASN_IPADDRESS = "AsnIPAddress"
Public Const ASN_TIMETICKS = "AsnTimeticks"
Public Const ASN_OPAQUE = "AsnOpaque"
Public Const ASN_SEQUENCE = "AsnSequence"
Public Const ASN_BITS = "AsnBits"


'chaines
Public Const CH_FILE_FILTER = "(*.mib)|*.mib|(*.mi2)|*.mi2|(*.my)|*.my"
Public Const CH_FILE_MIB = "\MibFile.mib"
Public Const CH_BEGIN_RTF_LINE = "\par"

'arguments
Public Const CH_COMMUNITY = "-COMMUNITY"
Public Const CH_TIMEOUT = "-TIMEOUT"
Public Const CH_RETRIES = "-RETRIES"
Public Const DEF_COMMUNITY = "public"
Public Const DEF_TIMEOUT = "6000"
Public Const DEF_RETRIES = "3"
Public Const CH_PHYSICAL_CONNECTION = "-CNX_AUTO"


'VARIABLES ''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''
Public G_sDataSelected As DATA_SELECTED



'STRUCTURES '''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''

Public Type OID_TREE
    szFatherIndex As String
    
    szName As String
    szID As String
    szFatherName As String
    szFatherID As String
    
    szSyntax As String
    iAccess As Integer
    szDescription As String
End Type

Public Type DATA_SELECTED
    bValid As Boolean
    iWaitIO As Integer
    iIO As Integer
    szName As String
    szOID As String
    szDescription As String
    iNumberElement As Integer
    iType As Integer
    iParameters As Integer
End Type

Type DATA_MIB_FILE
    iBloc As Integer
    szName As String
    szDescription As String
    bDescription As Boolean
    szFatherName As String
    szID As String
    szSyntax As String
    bSyntax As Boolean
    szAccess As String
    
    szStatus As String
    szDefval As String
    szIndex As String
    bIndex As Boolean
End Type


'FONCTIONS ''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''

