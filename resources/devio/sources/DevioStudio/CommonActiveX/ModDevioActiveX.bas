Attribute VB_Name = "ModDevioActiveX"
Option Explicit


'CONSTANTES


'pour les DLL Active X: nom du projet doit etre identique au nom de la DLL,
'nom de la classe = chaine non vide (nombre de caracteres impairs avec le '.') + nom DLL
Public Const LEN_CLASS_ACTIVEX = 39 'impose par VB ('nom de la dLL'.'nom de la classe')
Public Const CLASS_NAME_AX_APPLEXT = ".Cl"
Public Const CLASS_NAME_AX_EI = CLASS_NAME_AX_APPLEXT
Public Const CLASS_NAME_AX_IE_DLL = ".ClIE"
Public Const LEN_EXT_ACTIVEX = 4
Public Const CLASS_NAME_DEVIO_ACTIVEX_EXE = ".ClassDevioEI"


Public Const ID_NULL_ENTITY = 1

Public Const MAX_CHANNEL = DEVIO_MAX_CHANNEL_EQ


'constantes de la table des types de liaisons IC
Public Const NO_LINKIC = 0
Public Const POSSIBLE_LINKIC = 1
Public Const MANDATORY_LINKIC = 2

'public Const LINKIC_DIRECT_ID = 1
'public Const LINKIC_ETHERNET_ID = 2
'public Const LINKIC_ISDN_ID = 3
'public Const LINKIC_PSTN_ID = 4
'public Const LINKIC_LC_ID = 5
'public Const LINKIC_NO_INTERFACE_ID = 6
'public Const LINKIC_RAS_ID = 7

'public Const LINKIC_DIRECT_NAME = "DIRECT"
'public Const LINKIC_ETHERNET_NAME = "ETHERNET"
'public Const LINKIC_ISDN_NAME = "ISDN"
'public Const LINKIC_PSTN_NAME = "PSTN"
'public Const LINKIC_LC_NAME = "LC"
'public Const LINKIC_NO_INTERFACE_NAME = "NO_INTERFACE"
'public Const LINKIC_RAS_NAME = "RAS"

'public Const LINKIC_DIRECT_ORDER = 0
'public Const LINKIC_ETHERNET_ORDER = 1
'public Const LINKIC_ISDN_ORDER = 2
'public Const LINKIC_PSTN_ORDER = 3
'public Const LINKIC_LC_ORDER = 5
'public Const LINKIC_NO_INTERFACE_ORDER = 6
'public Const LINKIC_RAS_ORDER = 4

'public Const LINKIC_DIRECT_DESC = 170 'DllLoadResString (170)
'public Const LINKIC_DIRECT_PHONE = NO_LINKIC
'public Const LINKIC_DIRECT_RAS = NO_LINKIC
'public Const LINKIC_DIRECT_IP = NO_LINKIC
'public Const LINKIC_ETHERNET_DESC = 171 'DllLoadResString (171)
'public Const LINKIC_ETHERNET_PHONE = NO_LINKIC
'public Const LINKIC_ETHERNET_RAS = NO_LINKIC
'public Const LINKIC_ETHERNET_IP = MANDATORY_LINKIC
'public Const LINKIC_ISDN_DESC = 172 'DllLoadResString (172)
'public Const LINKIC_ISDN_PHONE = MANDATORY_LINKIC
'public Const LINKIC_ISDN_RAS = NO_LINKIC
'public Const LINKIC_ISDN_IP = NO_LINKIC
'public Const LINKIC_PSTN_DESC = 173 'DllLoadResString (173)
'public Const LINKIC_PSTN_PHONE = MANDATORY_LINKIC
'public Const LINKIC_PSTN_RAS = NO_LINKIC
'public Const LINKIC_PSTN_IP = NO_LINKIC
'public Const LINKIC_LC_DESC = 175 'DllLoadResString (175)
'public Const LINKIC_LC_PHONE = NO_LINKIC
'public Const LINKIC_LC_RAS = NO_LINKIC
'public Const LINKIC_LC_IP = NO_LINKIC
'public Const LINKIC_NO_INTERFACE_DESC = 176 'DllLoadResString (176)
'public Const LINKIC_NO_INTERFACE_PHONE = NO_LINKIC
'public Const LINKIC_NO_INTERFACE_RAS = NO_LINKIC
'public Const LINKIC_NO_INTERFACE_IP = POSSIBLE_LINKIC
'public Const LINKIC_RAS_DESC = 174 'DllLoadResString (174)
'public Const LINKIC_RAS_PHONE = NO_LINKIC
'public Const LINKIC_RAS_RAS = MANDATORY_LINKIC
'public Const LINKIC_RAS_IP = POSSIBLE_LINKIC


'BD
Public Const TDB_IHM_COMMON = "IHM_Common"
Public Const COL_IHM_COMMON_NEW = "bNew"
Public Const COL_IHM_COMMON_CANCEL = "bCancel"
Public Const COL_IHM_COMMON_DOCUMENTATION = "bDocumentation"
Public Const COL_IHM_COMMON_INTERVENTION = "bIntervention"
Public Const COL_IHM_COMMON_START = "bStart"
Public Const COL_IHM_COMMON_ADDRESSEQPT = "szAddressEqpt"
Public Const COL_IHM_COMMON_PARAMETERSEQPT = "szParametersEqpt"
Public Const COL_IHM_COMMON_ARGUMENTSIE = "szArgumentsIE"

Public Const TDB_IHM_ADVANCE = "IHM_Advance"
Public Const COL_IHM_ADVANCE_OPC = "bOPC"
Public Const COL_IHM_ADVANCE_DDE = "bDDE"
Public Const COL_IHM_ADVANCE_ARCHIVE = "bArchive"
Public Const COL_IHM_ADVANCE_SNMP = "bSNMP"
Public Const COL_IHM_ADVANCE_EVT = "usEvt"
Public Const COL_IHM_ADVANCE_DEM = "usDem"
Public Const COL_IHM_ADVANCE_DEMVALINIT = "usDemValInit"
Public Const COL_IHM_ADVANCE_IDINTERV = "usIDInterv"
Public Const COL_IHM_ADVANCE_IDDOC = "usIDDoc"

Public Const TDB_IHM_CHANNEL = "IHM_Channel"
Public Const COL_IHM_CHANNEL_ID = "usIDCanal"
Public Const COL_IHM_CHANNEL_MNEMO = "szNom"
Public Const COL_IHM_CHANNEL_ECRAN = "bEcran"
Public Const COL_IHM_CHANNEL_ARG = "szArguments"
Public Const COL_IHM_CHANNEL_IDCARTE = "usIDCartes"
Public Const COL_IHM_CHANNEL_IDPARAMCANAL = "usIDParamCanal"
Public Const COL_IHM_CHANNEL_PARAMETER = "szParameter"
Public Const COL_IHM_CHANNEL_ADRESSE = "szAdresse"
Public Const COL_IHM_CHANNEL_IDINTERFCANAL = "usIDInterfCanal"
Public Const COL_IHM_CHANNEL_OPC = "bOPC"
Public Const COL_IHM_CHANNEL_DDE = "bDDE"
Public Const COL_IHM_CHANNEL_ARCHIVE = "bArchive"
Public Const COL_IHM_CHANNEL_SNMP = "bSNMP"
Public Const COL_IHM_CHANNEL_EVT = "usEvt"
Public Const COL_IHM_CHANNEL_INTERV = "usIDInterv"
Public Const COL_IHM_CHANNEL_DOC = "usIDDoc"
Public Const COL_IHM_CHANNEL_DESCRIPTION = "szDescription"
Public Const COL_IHM_CHANNEL_IDIE = "usIDIE"
Public Const COL_IHM_CHANNEL_IDIE1 = "usIDIE1"
Public Const COL_IHM_CHANNEL_IDIE2 = "usIDIE2"
Public Const COL_IHM_CHANNEL_IDIE3 = "usIDIE3"
Public Const COL_IHM_CHANNEL_IDIE4 = "usIDIE4"
Public Const COL_IHM_CHANNEL_IDIE5 = "usIDIE5"
Public Const COL_IHM_CHANNEL_IDIE6 = "usIDIE6"
Public Const COL_IHM_CHANNEL_IDIE7 = "usIDIE7"
Public Const COL_IHM_CHANNEL_IDIE8 = "usIDIE8"
Public Const COL_IHM_CHANNEL_PARAMIE = "szParamIE"
Public Const COL_IHM_CHANNEL_PARAMIE1 = "szParamIE1"
Public Const COL_IHM_CHANNEL_PARAMIE2 = "szParamIE2"
Public Const COL_IHM_CHANNEL_PARAMIE3 = "szParamIE3"
Public Const COL_IHM_CHANNEL_PARAMIE4 = "szParamIE4"
Public Const COL_IHM_CHANNEL_PARAMIE5 = "szParamIE5"
Public Const COL_IHM_CHANNEL_PARAMIE6 = "szParamIE6"
Public Const COL_IHM_CHANNEL_PARAMIE7 = "szParamIE7"
Public Const COL_IHM_CHANNEL_PARAMIE8 = "szParamIE8"

Public Const TDB_IHM_PC_OLD = "IHM_PChannel"
Public Const TDB_IHM_PC = "IHM_ChannelParam"
Public Const COL_IHM_PC_ID = "usIDParamCanal"
Public Const COL_IHM_PC_MNEMO = "szNom"
Public Const COL_IHM_PC_PARAM = "szParam"
Public Const COL_IHM_PC_VITESSE = "usSpeed"
Public Const COL_IHM_PC_PARITE = "usParity"
Public Const COL_IHM_PC_STOPBIT = "usStopBit"
Public Const COL_IHM_PC_DATA = "usData"
Public Const COL_IHM_PC_INACTIVITE = "ulInactivite"
Public Const COL_IHM_PC_TIMEOUT = "ulTimeOut"
Public Const COL_IHM_PC_RTSCONTROL = "byRtsControl"
Public Const COL_IHM_PC_CTSFLOWCONTROL = "bCtsFlowControl"
Public Const COL_IHM_PC_DSRFLOWCONTROL = "bDsrFlowControl"
Public Const COL_IHM_PC_DTRFLOWCONTROL = "byDtrFlowControl"
Public Const COL_IHM_PC_DSRSENSITIVITY = "bDsrSensitivity"
Public Const COL_IHM_PC_TXCONTINUEONXOFF = "TXContinueOnXoff"
Public Const COL_IHM_PC_OUTXONXOFF = "bOutXonXoff"
Public Const COL_IHM_PC_INXONXOFF = "bInXonXoff"
Public Const COL_IHM_PC_ERRORCHAR = "bErrorChar"
Public Const COL_IHM_PC_NULL = "bNull"
Public Const COL_IHM_PC_XONLIMIT = "usXonLimit"
Public Const COL_IHM_PC_XOFFLIMIT = "usXoffLimit"
Public Const COL_IHM_PC_XONCHAR = "byXonChar"
Public Const COL_IHM_PC_XOFFCHAR = "byXoffChar"
Public Const COL_IHM_PC_VALERRORCHAR = "byErrorChar"
Public Const COL_IHM_PC_EOFCHAR = "byEofChar"
Public Const COL_IHM_PC_EVTCHAR = "byEvtChar"
Public Const COL_IHM_PC_DESCRIPTION = "szDescription"
Public Const COL_IHM_PC_IDIC = "usIDIC"

Public Const TDB_IHM_EQUIPMENT = "IHM_Equipment"
Public Const COL_IHM_EQUIPMENT_IDEQ = "usIDEq"
Public Const COL_IHM_EQUIPMENT_NOM = "szNom"
Public Const COL_IHM_EQUIPMENT_IDINTERFEQUIPMENTS = "usIDInterfEquipements"
Public Const COL_IHM_EQUIPMENT_TYPELINK = "usTypeLink"
Public Const COL_IHM_EQUIPMENT_PARAMETER = "szParameter"
Public Const COL_IHM_EQUIPMENT_INACTIVITE = "ulInactivite"
Public Const COL_IHM_EQUIPMENT_TIMEOUTSESSION = "ulTimeOutSession"
Public Const COL_IHM_EQUIPMENT_TIMEOUT = "ulTimeOut"
Public Const COL_IHM_EQUIPMENT_MAXTENTATIVES = "usMaxTentatives"
Public Const COL_IHM_EQUIPMENT_ADRESSE = "szAdresse"
Public Const COL_IHM_EQUIPMENT_CONNECTPHYSIQUE = "bConnectPhysique"
Public Const COL_IHM_EQUIPMENT_IDCANAL = "usIDCanal"
Public Const COL_IHM_EQUIPMENT_IDPARAMCANAL = "usIDParamCanal"
Public Const COL_IHM_EQUIPMENT_TELEPHONE_OLD = "szTelephone"
Public Const COL_IHM_EQUIPMENT_CONNECTION = "szConnection"
Public Const COL_IHM_EQUIPMENT_DESCRIPTION = "szDescription"
Public Const COL_IHM_EQUIPMENT_MODEL = "bModel"
Public Const COL_IHM_EQUIPMENT_MODEL_NAME = "szModel"
Public Const COL_IHM_EQUIPMENT_PREFIXE = "szPrefixe"

Public Const TDB_IHM_BLOC_OLD = "IHM_Bloc"
Public Const TDB_IHM_BLOC = "IHM_Block"
Public Const COL_IHM_BLOC_IDBLOC = "usIDBloc"
Public Const COL_IHM_BLOC_NOM = "szNom"
Public Const COL_IHM_BLOC_ADRESSE = "szAdresse"
Public Const COL_IHM_BLOC_PARAMETER = "szParameter"
Public Const COL_IHM_BLOC_PERIODE = "ulPeriode"
Public Const COL_IHM_BLOC_IDEQ = "usIDEq"
Public Const COL_IHM_BLOC_IOTYPE = "usIOType"
Public Const COL_IHM_BLOC_DESCRIPTION = "szDescription"

Public Const TDB_IHM_DATA = "IHM_Data"
Public Const COL_IHM_DATA_IDDONNEES = "usIDDonnees"
Public Const COL_IHM_DATA_NOM = "szNom"
Public Const COL_IHM_DATA_IDBLOC = "usIDBloc"
Public Const COL_IHM_DATA_ADRESSE = "szAdresse"
Public Const COL_IHM_DATA_PARAMETER = "szParameter"
Public Const COL_IHM_DATA_DELTA = "fDelta"
Public Const COL_IHM_DATA_IOTYPE = "usIOType"
Public Const COL_IHM_DATA_PERIODE = "ulPeriode"
Public Const COL_IHM_DATA_PRIORITE = "usPriorite"
Public Const COL_IHM_DATA_TYPEDONNEES = "usTypeDonnees"
Public Const COL_IHM_DATA_NBELT = "usNbElt"
Public Const COL_IHM_DATA_IDEQ = "usIDEq"
Public Const COL_IHM_DATA_DESCRIPTION = "szDescription"
Public Const COL_IHM_DATA_INPUT = "szEquationInput"
Public Const COL_IHM_DATA_OUTPUT = "szEquationOutput"

Public Const TDB_IHM_HISTORY = "IHM_History"
Public Const COL_IHM_HISTORY_IDHISTO = "usIDHisto"
Public Const COL_IHM_HISTORY_NOM = "szNom"
Public Const COL_IHM_HISTORY_ADRESSE = "szAdresse"
Public Const COL_IHM_HISTORY_PARAMETER = "szParameter"
Public Const COL_IHM_HISTORY_DIRFICHIER = "szDirFichier"
Public Const COL_IHM_HISTORY_IOTYPE = "usIOType"
Public Const COL_IHM_HISTORY_IDEQ = "usIDEq"
Public Const COL_IHM_HISTORY_PERIODE = "ulPeriode"
Public Const COL_IHM_HISTORY_PRIORITE = "usPriorite"
Public Const COL_IHM_HISTORY_HEUREFIXE = "szHeureFixe"
Public Const COL_IHM_HISTORY_DESCRIPTION = "szDescription"

Public Const TDB_IHM_DATA_HISTORY_OLD = "IHM_DataHistory"
Public Const TDB_IHM_DATA_HISTORY = "IHM_HistoryData"
Public Const COL_IHM_IDDONNEE_LNKHISTO = "usIDDonnee"
Public Const COL_IHM_TYPEDONNEE_LNKHISTO = "usTypeDonnee"
Public Const COL_IHM_ADRBLOC_LNKHISTO = "szAdrBloc"
Public Const COL_IHM_ADRDONNEE_LNKHISTO = "szAdrDonnee"
Public Const COL_IHM_MNEMODONNEE_LNKHISTO = "szMnemoDonnee"

Public Const TDB_IHM_FILE = "IHM_File"
Public Const COL_IHM_FILE_IDFICHIERS = "usIDFichiers"
Public Const COL_IHM_FILE_NOM = "szNom"
Public Const COL_IHM_FILE_ADRESSE = "szAdresse"
Public Const COL_IHM_FILE_PARAMETER = "szParameter"
Public Const COL_IHM_FILE_DIRSOURCE = "szDirSource"
Public Const COL_IHM_FILE_DIRDESTI = "szDirDesti"
Public Const COL_IHM_FILE_IOTYPE = "usIOType"
Public Const COL_IHM_FILE_IDEQ = "usIDEq"
Public Const COL_IHM_FILE_IDBLOC = "usIDBloc"
Public Const COL_IHM_FILE_PERIODE = "ulPeriode"
Public Const COL_IHM_FILE_PRIORITE = "usPriorite"
Public Const COL_IHM_FILE_DESCRIPTION = "szDescription"

Public Const TDB_IHM_DATE_OLD = "IHM_Date"
Public Const TDB_IHM_DATE = "IHM_DayTime"
Public Const COL_IHM_DATE_IDDATATION = "usIDDatation"
Public Const COL_IHM_DATE_NOM = "szNom"
Public Const COL_IHM_DATE_ADRESSEJOUR = "szAdresseJour"
Public Const COL_IHM_DATE_ADRESSEMOIS = "szAdresseMois"
Public Const COL_IHM_DATE_ADRESSEANNEE = "szAdresseAnnee"
Public Const COL_IHM_DATE_ADRESSEHEURE = "szAdresseHeure"
Public Const COL_IHM_DATE_ADRESSEMINUTE = "szAdresseMinute"
Public Const COL_IHM_DATE_ADRESSESECONDE = "szAdresseSeconde"
Public Const COL_IHM_DATE_ADRESSENUMJOUR = "szAdresseNumJour"
Public Const COL_IHM_DATE_ADRESSENUMSEMAINE = "szAdresseNumSemaine"
Public Const COL_IHM_DATE_PARAMETER = "szParameter"
Public Const COL_IHM_DATE_IOTYPE = "usIOType"
Public Const COL_IHM_DATE_IDEQ = "usIDEq"
Public Const COL_IHM_DATE_IDBLOC = "usIDBloc"
Public Const COL_IHM_DATE_PERIODE = "ulPeriode"
Public Const COL_IHM_DATE_PRIORITE = "usPriorite"
Public Const COL_IHM_DATE_DESCRIPTION = "szDescription"



'STRUCTURES

Public Type S_IHM_SUPPORTED
    bIHMEquipment As Boolean
    bIHMBloc As Boolean
    bIHMData As Boolean
    bIHMFile As Boolean
    bIHMHistory As Boolean
    bIHMDate As Boolean
    bIHMChannel As Boolean
    bIHMChannelParam As Boolean
    bIHMVarLog As Boolean
    bIHMVarAna As Boolean
    bIHMCpt As Boolean
    bIHMChr As Boolean
    bIHMUF As Boolean
End Type

Public Type S_IHM_COMMON
    bNew As Boolean
    bCancel As Boolean
    bDocumentation As Boolean
    bIntervention As Boolean
    bStart As Boolean
    szAddressEqpt As String
    szParametersEqpt As String
    szArgumentsIE As String
End Type

Public Type S_IHM_ADVANCE
    bOpc As Boolean
    bDDE As Boolean
    bArchive As Boolean
    bSnmp As Boolean
    bSnmpEnable As Boolean
    usEvt As Integer
    usDem As Integer
    usDemValInit As Double
    usIDInterv As Integer
    usIDDoc As Integer
End Type

Public Type S_IHM_BLOC_SELECTION
    usID As Integer
    szMnemo As String
    usIOType As Integer
    szAddress As String
    szParameters As String
    ulPeriode As Long
End Type

Public Type S_IHM_SELECTION
    usID As Long
    szMnemo As String
End Type

Public Type S_IHM_CALL_IE
    lIDIE As Long
    szParamIE As String
End Type

Public Type S_IHM_CHANNEL
    usIDCanal As Long
    szNom As String
    bEcran  As Boolean
    szArguments As String
    usIDCartes As Integer
    usIDParamCanal As Integer
    szParameter As String
    szAdresse As String
    usIDInterfCanal As Integer
    szDescription As String
    
    sCallIE(DEVIO_MAX_INCOMING_CALL_DESTINATION - 1) As S_IHM_CALL_IE
    
    usNumberCard As Integer
    sDevioCardIhm() As S_IHM_SELECTION
    usNumberPChanel As Integer
    sDevioPChanelIhm() As S_IHM_SELECTION
    usNumberIEquipment As Integer
    sDevioIEquipmentIhm() As S_IHM_SELECTION
End Type

Public Type S_IHM_PCHANNEL
    usIDParamCanal As Long
    szNom As String
    szParam As String
    usSpeed As Integer
    usParity As Long
    usStopBit As Long
    usData As Long
    ulInactivite As Long
    ulTimeOut As Long
    byRtsControl As Byte
    bCtsFlowControl As Boolean
    bDsrFlowControl As Boolean
    byDtrFlowControl As Byte
    bDsrSensitivity As Boolean
    TXContinueOnXoff As Boolean
    bOutXonXoff As Boolean
    bInXonXoff As Boolean
    bErrorChar As Boolean
    bNull  As Boolean
    usXonLimit As Long
    usXoffLimit As Long
    byXonChar As Byte
    byXoffChar As Byte
    byErrorChar As Byte
    byEofChar As Byte
    byEvtChar As Byte
    szDescription As String
    usIDIC As Long
    
    bParam As Boolean
End Type

Public Type S_IHM_CHANNEL_SELECT
    'usIDCanal As Integer
    'usIDParamCanal As Integer
    usIDCanal As Long
    usIDParamCanal As Long
    szConnection As String
End Type

Public Type S_IHM_CHANNEL_LINK
    iPhone As Boolean
    iRas As Boolean
    iTCP As Boolean
    szDesc As String
End Type

Public Type S_IHM_PC_IC
    sDevioPChanelIhm() As S_IHM_SELECTION
End Type

Public Type S_IHM_EQUIPMENT
    usIDEq As Long
    szNom As String
    usIDInterfEquipements As Integer
    usTypeLink As Integer
    szParameter As String
    ulInactivite As Long
    ulTimeOutSession As Long
    ulTimeOut As Long
    usMaxTentatives As Integer
    szAdresse As String
    bConnectPhysique As Boolean
    sIhmChannelSelect(MAX_CHANNEL - 1) As S_IHM_CHANNEL_SELECT
    szDescription As String
    bModel As Boolean
    szModel As String
    szPrefixe As String
    
    usNumberIChanel As Integer
    sDevioIChanelIhm() As S_IHM_SELECTION
    usDevioChanelParamID() As Long
    usDevioChanneLinkID() As Integer
    
    usNumberPChanel As Integer
    sDevioPChanelIhm() As S_IHM_SELECTION
    
    usNumberPCIC() As Integer
    sDevioPCICIhm() As S_IHM_PC_IC
    
    usNumberChannelLinkIC As Integer
    sDevioChannelLinkIC() As S_IHM_CHANNEL_LINK
End Type

Public Type S_IHM_BLOC
    usIDBloc As Long
    szNom As String
    szAdresse As String
    szParameter As String
    ulPeriode As Long
    usIDEq As Long
    usIOType As Integer
    szDescription As String
End Type

Public Type S_IHM_DATA
    usIDDonnees As Long
    szNom As String
    usIDBloc As Integer
    szAdresse As String
    szParameter As String
    fDelta As Double
    usIOType As Integer
    ulPeriode As Long
    usPriorite As Integer
    usTypeDonnees As Integer
    usNbElt As Integer
    usIDEq As Long
    szDescription As String
    szEquationInput As String
    szEquationOutput As String
    
    usNumberBloc As Integer
    sBlocSelectionIHM() As S_IHM_BLOC_SELECTION
    usMaxBlocId As Long
End Type

Public Type S_IHM_HISTORY
    usIDHisto As Long
    szNom As String
    szAdresse As String
    szParameter As String
    szDirFichier As String
    usIOType As Integer
    usIDEq As Long
    ulPeriode As Long
    usPriorite As Integer
    szHeureFixe As String
    szDescription As String
End Type

Public Type S_IHM_FILE
    usIDFichiers As Long
    szNom As String
    szAdresse As String
    szParameter As String
    szDirSource As String
    szDirDesti As String
    usIOType As Integer
    usIDEq As Long
    usIDBloc As Integer
    ulPeriode As Long
    usPriorite As Integer
    szDescription As String
    
    usNumberBloc As Integer
    sBlocSelectionIHM() As S_IHM_BLOC_SELECTION
    usMaxBlocId As Long
End Type

Public Type S_IHM_DATE
    usIDDatation As Long
    szNom As String
    szAdresseJour As String
    szAdresseMois As String
    szAdresseAnnee As String
    szAdresseHeure As String
    szAdresseMinute As String
    szAdresseSeconde As String
    szAdresseNumJour As String
    szAdresseNumSemaine As String
    szParameter As String
    usIOType As Integer
    usIDEq As Long
    usIDBloc As Integer
    ulPeriode As Long
    usPriorite As Integer
    szDescription As String
    
    usNumberBloc As Integer
    sBlocSelectionIHM() As S_IHM_BLOC_SELECTION
    usMaxBlocId As Long
End Type


'FONCTIONS

Public Function IHMDelTable(dbProject As Database, szTable As String)
Dim rs As Recordset
Dim iCount As Integer
Dim iIndex As Integer

    'selection
    Set rs = dbProject.OpenRecordset(szTable)
    
    If rs.RecordCount > 0 Then
        rs.MoveLast
        iCount = rs.RecordCount
        rs.MoveFirst
    Else
        iCount = 0
    End If
    
    'effacement
    If iCount > 0 Then
        For iIndex = 1 To iCount
            rs.Delete
        Next iIndex
    End If
    
    rs.Close
    
End Function

Public Function IHMReadCommon(sCommonIHM As S_IHM_COMMON, sAdvanceIHM As S_IHM_ADVANCE, dbProject As Database)
Dim rs As Recordset

    'selection
    Set rs = dbProject.OpenRecordset(TDB_IHM_COMMON)
    rs.MoveLast
    
    'lecture
    sCommonIHM.bNew = rs(COL_IHM_COMMON_NEW)
    sCommonIHM.bCancel = rs(COL_IHM_COMMON_CANCEL)
    sCommonIHM.bDocumentation = rs(COL_IHM_COMMON_DOCUMENTATION)
    sCommonIHM.bIntervention = rs(COL_IHM_COMMON_INTERVENTION)
    sCommonIHM.bStart = rs(COL_IHM_COMMON_START)
    sCommonIHM.szAddressEqpt = rs(COL_IHM_COMMON_ADDRESSEQPT)
    sCommonIHM.szParametersEqpt = rs(COL_IHM_COMMON_PARAMETERSEQPT)
    sCommonIHM.szArgumentsIE = rs(COL_IHM_COMMON_ARGUMENTSIE)
    
    rs.Close
    
    'lecture
    Set rs = dbProject.OpenRecordset(TDB_IHM_ADVANCE)
    rs.MoveLast
    
    'lecture
    sAdvanceIHM.bOpc = rs(COL_IHM_ADVANCE_OPC)
    sAdvanceIHM.bDDE = rs(COL_IHM_ADVANCE_DDE)
    sAdvanceIHM.bArchive = rs(COL_IHM_ADVANCE_ARCHIVE)
    sAdvanceIHM.bSnmp = rs(COL_IHM_ADVANCE_SNMP)
    sAdvanceIHM.usEvt = rs(COL_IHM_ADVANCE_EVT)
    sAdvanceIHM.usDem = rs(COL_IHM_ADVANCE_DEM)
    sAdvanceIHM.usDemValInit = rs(COL_IHM_ADVANCE_DEMVALINIT)
    sAdvanceIHM.usIDInterv = rs(COL_IHM_ADVANCE_IDINTERV)
    sAdvanceIHM.usIDDoc = rs(COL_IHM_ADVANCE_IDDOC)

    rs.Close
    
End Function

Public Function IHMWriteCommon(sCommonIHM As S_IHM_COMMON, sAdvanceIHM As S_IHM_ADVANCE, dbProject As Database)
Dim rs As Recordset

    'effacement
    IHMDelTable dbProject, TDB_IHM_COMMON
    
    'selection
    Set rs = dbProject.OpenRecordset(TDB_IHM_COMMON)
    
    'ecriture
    rs.AddNew
    rs(COL_IHM_COMMON_NEW) = sCommonIHM.bNew
    rs(COL_IHM_COMMON_CANCEL) = sCommonIHM.bCancel
    rs(COL_IHM_COMMON_DOCUMENTATION) = sCommonIHM.bDocumentation
    rs(COL_IHM_COMMON_INTERVENTION) = sCommonIHM.bIntervention
    rs(COL_IHM_COMMON_START) = sCommonIHM.bStart
    rs(COL_IHM_COMMON_ADDRESSEQPT) = sCommonIHM.szAddressEqpt
    rs(COL_IHM_COMMON_PARAMETERSEQPT) = sCommonIHM.szParametersEqpt
    rs(COL_IHM_COMMON_ARGUMENTSIE) = sCommonIHM.szArgumentsIE
    rs.Update
    
    rs.Close
    
    'effacement
    IHMDelTable dbProject, TDB_IHM_ADVANCE
    
    'selection
    Set rs = dbProject.OpenRecordset(TDB_IHM_ADVANCE)
    
    'ecriture
    rs.AddNew
    rs(COL_IHM_ADVANCE_OPC) = sAdvanceIHM.bOpc
    rs(COL_IHM_ADVANCE_DDE) = sAdvanceIHM.bDDE
    rs(COL_IHM_ADVANCE_ARCHIVE) = sAdvanceIHM.bArchive
    rs(COL_IHM_ADVANCE_SNMP) = sAdvanceIHM.bSnmp
    rs(COL_IHM_ADVANCE_EVT) = sAdvanceIHM.usEvt
    rs(COL_IHM_ADVANCE_DEM) = sAdvanceIHM.usDem
    rs(COL_IHM_ADVANCE_DEMVALINIT) = sAdvanceIHM.usDemValInit
    rs(COL_IHM_ADVANCE_IDINTERV) = sAdvanceIHM.usIDInterv
    rs(COL_IHM_ADVANCE_IDDOC) = sAdvanceIHM.usIDDoc
    rs.Update

    rs.Close

End Function

Public Function IHMReadChannel(sCommonIHM As S_IHM_COMMON, sChannelIHM As S_IHM_CHANNEL, sAdvanceIHM As S_IHM_ADVANCE, dbProject As Database, bActiveX As Boolean)
Dim rs As Recordset
Dim iIndex As Integer
Dim szReq As String
Dim IDCarte As Long

    IHMReadCommon sCommonIHM, sAdvanceIHM, dbProject
    
    'lecture
    Set rs = dbProject.OpenRecordset(TDB_IHM_CHANNEL)
    rs.MoveLast
    
    'lecture
    sChannelIHM.usIDCanal = rs(COL_IHM_CHANNEL_ID)
    sChannelIHM.szNom = rs(COL_IHM_CHANNEL_MNEMO)
    sChannelIHM.bEcran = rs(COL_IHM_CHANNEL_ECRAN)
    sChannelIHM.szArguments = rs(COL_IHM_CHANNEL_ARG)
    sChannelIHM.usIDCartes = rs(COL_IHM_CHANNEL_IDCARTE)
    sChannelIHM.usIDParamCanal = rs(COL_IHM_CHANNEL_IDPARAMCANAL)
    sChannelIHM.szParameter = rs(COL_IHM_CHANNEL_PARAMETER)
    sChannelIHM.szAdresse = rs(COL_IHM_CHANNEL_ADRESSE)
    sChannelIHM.usIDInterfCanal = rs(COL_IHM_CHANNEL_IDINTERFCANAL)
    sChannelIHM.szDescription = rs(COL_IHM_CHANNEL_DESCRIPTION)
    
    For iIndex = 0 To DEVIO_MAX_INCOMING_CALL_DESTINATION - 1
        sChannelIHM.sCallIE(iIndex).lIDIE = rs(COL_IHM_CHANNEL_IDIE & CStr(iIndex + 1))
        sChannelIHM.sCallIE(iIndex).szParamIE = rs(COL_IHM_CHANNEL_PARAMIE & CStr(iIndex + 1))
    Next iIndex
    
    rs.Close
    
    If bActiveX = True Then
        'recup des PC
        Set rs = dbProject.OpenRecordset(TABLE_PARAMCANAL)
        
        If rs.RecordCount > 0 Then
            rs.MoveLast
            sChannelIHM.usNumberPChanel = rs.RecordCount
            ReDim sChannelIHM.sDevioPChanelIhm(sChannelIHM.usNumberPChanel)
            rs.MoveFirst
        Else
            sChannelIHM.usNumberPChanel = 0
        End If
        
        For iIndex = 0 To sChannelIHM.usNumberPChanel - 1
            'ID
            If IsNull(rs(COL_ID_PARAMCANAL)) Then
                sChannelIHM.sDevioPChanelIhm(iIndex).usID = 0
            Else
                sChannelIHM.sDevioPChanelIhm(iIndex).usID = CLng(rs(COL_ID_PARAMCANAL))
            End If
            
            'mnemo
            If IsNull(rs(COL_MNEMO_PARAMCANAL)) Then
                sChannelIHM.sDevioPChanelIhm(iIndex).szMnemo = ""
            Else
                sChannelIHM.sDevioPChanelIhm(iIndex).szMnemo = rs(COL_MNEMO_PARAMCANAL)
            End If
            
            rs.MoveNext
        Next iIndex
        
        rs.Close
        
        'recup des cartes
        Set rs = dbProject.OpenRecordset(TABLE_CARTES)
        
        If rs.RecordCount > 0 Then
            rs.MoveLast
            sChannelIHM.usNumberCard = rs.RecordCount
            ReDim sChannelIHM.sDevioCardIhm(sChannelIHM.usNumberCard)
            rs.MoveFirst
        Else
            sChannelIHM.usNumberCard = 0
        End If
        
        For iIndex = 0 To sChannelIHM.usNumberCard - 1
            'ID
            If IsNull(rs(COL_ID_CARTES)) Then
                sChannelIHM.sDevioCardIhm(iIndex).usID = 0
            Else
                sChannelIHM.sDevioCardIhm(iIndex).usID = CLng(rs(COL_ID_CARTES))
            End If
            
            'mnemo
            If IsNull(rs(COL_MNEMO_CARTES)) Then
                sChannelIHM.sDevioCardIhm(iIndex).szMnemo = ""
            Else
                sChannelIHM.sDevioCardIhm(iIndex).szMnemo = rs(COL_MNEMO_CARTES)
            End If
            
            rs.MoveNext
        Next iIndex
        
        rs.Close
        
        'recup des IE
        Set rs = dbProject.OpenRecordset(TABLE_INTERFEQ)
        
        If rs.RecordCount > 0 Then
            rs.MoveLast
            sChannelIHM.usNumberIEquipment = rs.RecordCount
            ReDim sChannelIHM.sDevioIEquipmentIhm(sChannelIHM.usNumberIEquipment)
            rs.MoveFirst
        Else
            sChannelIHM.usNumberIEquipment = 0
        End If
        
        For iIndex = 0 To sChannelIHM.usNumberIEquipment - 1
            'ID
            If IsNull(rs(COL_ID_INTERFEQ)) Then
                sChannelIHM.sDevioIEquipmentIhm(iIndex).usID = 0
            Else
                sChannelIHM.sDevioIEquipmentIhm(iIndex).usID = CLng(rs(COL_ID_INTERFEQ))
            End If
            
            'mnemo
            If IsNull(rs(COL_MNEMO_INTERFEQ)) Then
                sChannelIHM.sDevioIEquipmentIhm(iIndex).szMnemo = ""
            Else
                sChannelIHM.sDevioIEquipmentIhm(iIndex).szMnemo = rs(COL_MNEMO_INTERFEQ)
            End If
            
            rs.MoveNext
        Next iIndex
    
        rs.Close
    
    End If

End Function

Public Function IHMWriteChannel(sCommonIHM As S_IHM_COMMON, sChannelIHM As S_IHM_CHANNEL, sAdvanceIHM As S_IHM_ADVANCE, dbProject As Database)
Dim rs As Recordset
Dim iIndex As Integer

    IHMWriteCommon sCommonIHM, sAdvanceIHM, dbProject
    
    'effacement
    IHMDelTable dbProject, TDB_IHM_CHANNEL
    
    'selection
    Set rs = dbProject.OpenRecordset(TDB_IHM_CHANNEL)
    
    'ecriture
    rs.AddNew
    rs(COL_IHM_CHANNEL_ID) = sChannelIHM.usIDCanal
    rs(COL_IHM_CHANNEL_MNEMO) = sChannelIHM.szNom
    rs(COL_IHM_CHANNEL_ECRAN) = sChannelIHM.bEcran
    rs(COL_IHM_CHANNEL_ARG) = sChannelIHM.szArguments
    rs(COL_IHM_CHANNEL_IDCARTE) = sChannelIHM.usIDCartes
    rs(COL_IHM_CHANNEL_IDPARAMCANAL) = sChannelIHM.usIDParamCanal
    rs(COL_IHM_CHANNEL_PARAMETER) = sChannelIHM.szParameter
    rs(COL_IHM_CHANNEL_ADRESSE) = sChannelIHM.szAdresse
    rs(COL_IHM_CHANNEL_IDINTERFCANAL) = sChannelIHM.usIDInterfCanal
    rs(COL_IHM_CHANNEL_DESCRIPTION) = sChannelIHM.szDescription
    
    For iIndex = 0 To DEVIO_MAX_INCOMING_CALL_DESTINATION - 1
        rs(COL_IHM_CHANNEL_IDIE & CStr(iIndex + 1)) = sChannelIHM.sCallIE(iIndex).lIDIE
        rs(COL_IHM_CHANNEL_PARAMIE & CStr(iIndex + 1)) = sChannelIHM.sCallIE(iIndex).szParamIE
    Next iIndex
    
    rs.Update
    
    rs.Close

End Function

Public Function IHMReadPChannel(sCommonIHM As S_IHM_COMMON, sPChannelIHM As S_IHM_PCHANNEL, sAdvanceIHM As S_IHM_ADVANCE, dbProject As Database, bActiveX As Boolean)
Dim rs As Recordset

    IHMReadCommon sCommonIHM, sAdvanceIHM, dbProject
    
    'lecture
    Set rs = dbProject.OpenRecordset(TDB_IHM_PC)
    rs.MoveLast
    
    'lecture
    sPChannelIHM.usIDParamCanal = rs(COL_IHM_PC_ID)
    sPChannelIHM.szNom = rs(COL_IHM_PC_MNEMO)
    sPChannelIHM.szParam = rs(COL_IHM_PC_PARAM)
    sPChannelIHM.usSpeed = rs(COL_IHM_PC_VITESSE)
    sPChannelIHM.usParity = rs(COL_IHM_PC_PARITE)
    sPChannelIHM.usStopBit = rs(COL_IHM_PC_STOPBIT)
    sPChannelIHM.usData = rs(COL_IHM_PC_DATA)
    sPChannelIHM.ulInactivite = rs(COL_IHM_PC_INACTIVITE)
    sPChannelIHM.ulTimeOut = rs(COL_IHM_PC_TIMEOUT)
    sPChannelIHM.byRtsControl = rs(COL_IHM_PC_RTSCONTROL)
    sPChannelIHM.bCtsFlowControl = rs(COL_IHM_PC_CTSFLOWCONTROL)
    sPChannelIHM.bDsrFlowControl = rs(COL_IHM_PC_DSRFLOWCONTROL)
    sPChannelIHM.byDtrFlowControl = rs(COL_IHM_PC_DTRFLOWCONTROL)
    sPChannelIHM.bDsrSensitivity = rs(COL_IHM_PC_DSRSENSITIVITY)
    sPChannelIHM.TXContinueOnXoff = rs(COL_IHM_PC_TXCONTINUEONXOFF)
    sPChannelIHM.bOutXonXoff = rs(COL_IHM_PC_OUTXONXOFF)
    sPChannelIHM.bInXonXoff = rs(COL_IHM_PC_INXONXOFF)
    sPChannelIHM.bErrorChar = rs(COL_IHM_PC_ERRORCHAR)
    sPChannelIHM.bNull = rs(COL_IHM_PC_NULL)
    sPChannelIHM.usXonLimit = rs(COL_IHM_PC_XONLIMIT)
    sPChannelIHM.usXoffLimit = rs(COL_IHM_PC_XOFFLIMIT)
    sPChannelIHM.byXonChar = rs(COL_IHM_PC_XONCHAR)
    sPChannelIHM.byXoffChar = rs(COL_IHM_PC_XOFFCHAR)
    sPChannelIHM.byErrorChar = rs(COL_IHM_PC_VALERRORCHAR)
    sPChannelIHM.byEofChar = rs(COL_IHM_PC_EOFCHAR)
    sPChannelIHM.byEvtChar = rs(COL_IHM_PC_EVTCHAR)
    sPChannelIHM.szDescription = rs(COL_IHM_PC_DESCRIPTION)
    sPChannelIHM.usIDIC = rs(COL_IHM_PC_IDIC)
    
    rs.Close

End Function

Public Function IHMWritePChannel(sCommonIHM As S_IHM_COMMON, sPChannelIHM As S_IHM_PCHANNEL, sAdvanceIHM As S_IHM_ADVANCE, dbProject As Database)
Dim rs As Recordset

    IHMWriteCommon sCommonIHM, sAdvanceIHM, dbProject
    
    'effacement
    IHMDelTable dbProject, TDB_IHM_PC
    
    'selection
    Set rs = dbProject.OpenRecordset(TDB_IHM_PC)
    
    'ecriture
    rs.AddNew
    rs(COL_IHM_PC_ID) = sPChannelIHM.usIDParamCanal
    rs(COL_IHM_PC_MNEMO) = sPChannelIHM.szNom
    rs(COL_IHM_PC_PARAM) = sPChannelIHM.szParam
    rs(COL_IHM_PC_VITESSE) = sPChannelIHM.usSpeed
    rs(COL_IHM_PC_PARITE) = sPChannelIHM.usParity
    rs(COL_IHM_PC_STOPBIT) = sPChannelIHM.usStopBit
    rs(COL_IHM_PC_DATA) = sPChannelIHM.usData
    rs(COL_IHM_PC_INACTIVITE) = sPChannelIHM.ulInactivite
    rs(COL_IHM_PC_TIMEOUT) = sPChannelIHM.ulTimeOut
    rs(COL_IHM_PC_RTSCONTROL) = sPChannelIHM.byRtsControl
    rs(COL_IHM_PC_CTSFLOWCONTROL) = sPChannelIHM.bCtsFlowControl
    rs(COL_IHM_PC_DSRFLOWCONTROL) = sPChannelIHM.bDsrFlowControl
    rs(COL_IHM_PC_DTRFLOWCONTROL) = sPChannelIHM.byDtrFlowControl
    rs(COL_IHM_PC_DSRSENSITIVITY) = sPChannelIHM.bDsrSensitivity
    rs(COL_IHM_PC_TXCONTINUEONXOFF) = sPChannelIHM.TXContinueOnXoff
    rs(COL_IHM_PC_OUTXONXOFF) = sPChannelIHM.bOutXonXoff
    rs(COL_IHM_PC_INXONXOFF) = sPChannelIHM.bInXonXoff
    rs(COL_IHM_PC_ERRORCHAR) = sPChannelIHM.bErrorChar
    rs(COL_IHM_PC_NULL) = sPChannelIHM.bNull
    rs(COL_IHM_PC_XONLIMIT) = sPChannelIHM.usXonLimit
    rs(COL_IHM_PC_XOFFLIMIT) = sPChannelIHM.usXoffLimit
    rs(COL_IHM_PC_XONCHAR) = sPChannelIHM.byXonChar
    rs(COL_IHM_PC_XOFFCHAR) = sPChannelIHM.byXoffChar
    rs(COL_IHM_PC_VALERRORCHAR) = sPChannelIHM.byErrorChar
    rs(COL_IHM_PC_EOFCHAR) = sPChannelIHM.byEofChar
    rs(COL_IHM_PC_EVTCHAR) = sPChannelIHM.byEvtChar
    rs(COL_IHM_PC_DESCRIPTION) = sPChannelIHM.szDescription
    rs(COL_IHM_PC_IDIC) = sPChannelIHM.usIDIC
    
    rs.Update
    
    rs.Close

End Function

Public Function IHMReadChannelLinkId(iIdIc As Integer, dbProject As Database) As Integer
Dim rs As Recordset
Dim szReq As String

    szReq = "SELECT * FROM " & TABLE_INTERFCANAL & " WHERE " & COL_ID_INTERFCANAL & " = " & iIdIc
    Set rs = dbProject.OpenRecordset(szReq)
    
    If rs.RecordCount > 0 Then
        IHMReadChannelLinkId = rs(COL_TYPE_INTERFCANAL)
    Else
        IHMReadChannelLinkId = 0
    End If
    
    rs.Close
    
End Function

Public Function IHMReadEquipment(sCommonIHM As S_IHM_COMMON, sEquipmentIHM As S_IHM_EQUIPMENT, sAdvanceIHM As S_IHM_ADVANCE, dbProject As Database, bActiveX As Boolean)
Dim rs As Recordset
Dim iIndex As Integer
Dim szReq As String
Dim IDCarte As Long
'PC/IC
Dim rsTemp As Recordset
Dim lIndexPC As Long

    IHMReadCommon sCommonIHM, sAdvanceIHM, dbProject
    
    'lecture
    Set rs = dbProject.OpenRecordset(TDB_IHM_EQUIPMENT)
    rs.MoveLast
    
    'lecture
    sEquipmentIHM.usIDEq = rs(COL_IHM_EQUIPMENT_IDEQ)
    sEquipmentIHM.szNom = rs(COL_IHM_EQUIPMENT_NOM)
    sEquipmentIHM.usIDInterfEquipements = rs(COL_IHM_EQUIPMENT_IDINTERFEQUIPMENTS)
    sEquipmentIHM.usTypeLink = rs(COL_IHM_EQUIPMENT_TYPELINK)
    sEquipmentIHM.szParameter = rs(COL_IHM_EQUIPMENT_PARAMETER)
    sEquipmentIHM.ulInactivite = rs(COL_IHM_EQUIPMENT_INACTIVITE)
    sEquipmentIHM.ulTimeOutSession = rs(COL_IHM_EQUIPMENT_TIMEOUTSESSION)
    sEquipmentIHM.ulTimeOut = rs(COL_IHM_EQUIPMENT_TIMEOUT)
    sEquipmentIHM.usMaxTentatives = rs(COL_IHM_EQUIPMENT_MAXTENTATIVES)
    sEquipmentIHM.szAdresse = rs(COL_IHM_EQUIPMENT_ADRESSE)
    sEquipmentIHM.bConnectPhysique = rs(COL_IHM_EQUIPMENT_CONNECTPHYSIQUE)
    sEquipmentIHM.szDescription = rs(COL_IHM_EQUIPMENT_DESCRIPTION)
    sEquipmentIHM.bModel = rs(COL_IHM_EQUIPMENT_MODEL)
    sEquipmentIHM.szModel = rs(COL_IHM_EQUIPMENT_MODEL_NAME)
    sEquipmentIHM.szPrefixe = rs(COL_IHM_EQUIPMENT_PREFIXE)
    For iIndex = 0 To MAX_CHANNEL - 1
        sEquipmentIHM.sIhmChannelSelect(iIndex).usIDCanal = rs(COL_IHM_EQUIPMENT_IDCANAL & CStr(iIndex + 1))
        sEquipmentIHM.sIhmChannelSelect(iIndex).usIDParamCanal = rs(COL_IHM_EQUIPMENT_IDPARAMCANAL & CStr(iIndex + 1))
        sEquipmentIHM.sIhmChannelSelect(iIndex).szConnection = rs(COL_IHM_EQUIPMENT_CONNECTION & CStr(iIndex + 1))
    Next iIndex
    
    rs.Close

    If bActiveX = True Then
        'recup des PC
        Set rs = dbProject.OpenRecordset(TABLE_PARAMCANAL)
        
        If rs.RecordCount > 0 Then
            rs.MoveLast
            sEquipmentIHM.usNumberPChanel = rs.RecordCount
            ReDim sEquipmentIHM.sDevioPChanelIhm(sEquipmentIHM.usNumberPChanel)
            rs.MoveFirst
        Else
            sEquipmentIHM.usNumberPChanel = 0
        End If
        
        For iIndex = 0 To sEquipmentIHM.usNumberPChanel - 1
            'ID
            If IsNull(rs(COL_ID_PARAMCANAL)) Then
                sEquipmentIHM.sDevioPChanelIhm(iIndex).usID = 0
            Else
                sEquipmentIHM.sDevioPChanelIhm(iIndex).usID = CLng(rs(COL_ID_PARAMCANAL))
            End If
            
            'mnemo
            If IsNull(rs(COL_MNEMO_PARAMCANAL)) Then
                sEquipmentIHM.sDevioPChanelIhm(iIndex).szMnemo = ""
            Else
                sEquipmentIHM.sDevioPChanelIhm(iIndex).szMnemo = rs(COL_MNEMO_PARAMCANAL)
            End If
            
            rs.MoveNext
        Next iIndex
        
        rs.Close
        
        'rechercher l'id de la carte utilise pour cette interf eq
        szReq = "SELECT * FROM " & TABLE_INTERFEQ & _
                " WHERE " & COL_ID_INTERFEQ & " = " & sEquipmentIHM.usIDInterfEquipements
        Set rs = dbProject.OpenRecordset(szReq)
        
        If rs.RecordCount > 0 Then
            rs.MoveLast
            
            If IsNull(rs(COL_IDCARTES_INTERFEQ)) Then
                IDCarte = 0
            Else
                IDCarte = CLng(rs(COL_IDCARTES_INTERFEQ))
            End If
        End If
        
        rs.Close
        
        'recup des IC
        szReq = "SELECT * FROM " & TABLE_CANAL & _
                " WHERE " & COL_IDCARTE_CANAL & " = " & IDCarte & _
                " OR " & COL_ID_CANAL & " = 1"
        Set rs = dbProject.OpenRecordset(szReq)
    
        If rs.RecordCount > 0 Then
            rs.MoveLast
            sEquipmentIHM.usNumberIChanel = rs.RecordCount
            ReDim sEquipmentIHM.sDevioIChanelIhm(sEquipmentIHM.usNumberIChanel)
            ReDim sEquipmentIHM.usDevioChanelParamID(sEquipmentIHM.usNumberIChanel)
            ReDim sEquipmentIHM.usDevioChanneLinkID(sEquipmentIHM.usNumberIChanel)
            
            'PC/IC
            ReDim sEquipmentIHM.sDevioPCICIhm(sEquipmentIHM.usNumberIChanel)
            ReDim sEquipmentIHM.usNumberPCIC(sEquipmentIHM.usNumberIChanel)
            
            rs.MoveFirst
        Else
            sEquipmentIHM.usNumberIChanel = 0
        End If
    
        For iIndex = 0 To sEquipmentIHM.usNumberIChanel - 1
            'ID
            If IsNull(rs(COL_ID_CANAL)) Then
                sEquipmentIHM.sDevioIChanelIhm(iIndex).usID = 0
            Else
                sEquipmentIHM.sDevioIChanelIhm(iIndex).usID = CLng(rs(COL_ID_CANAL))
            End If
            
            'mnemo
            If IsNull(rs(COL_MNEMO_CANAL)) Then
                sEquipmentIHM.sDevioIChanelIhm(iIndex).szMnemo = ""
            Else
                sEquipmentIHM.sDevioIChanelIhm(iIndex).szMnemo = rs(COL_MNEMO_CANAL)
            End If
            
            'param id
            If IsNull(rs(COL_IDPARAMCANAL_CANAL)) Then
                sEquipmentIHM.usDevioChanelParamID(iIndex) = 0
            Else
                sEquipmentIHM.usDevioChanelParamID(iIndex) = rs(COL_IDPARAMCANAL_CANAL)
            End If
            
            'Interface/Liaison canal
            If IsNull(rs(COL_IDINTERFCANAL_CANAL)) Then
                sEquipmentIHM.usDevioChanneLinkID(iIndex) = 0
            Else
                sEquipmentIHM.usDevioChanneLinkID(iIndex) = IHMReadChannelLinkId(rs(COL_IDINTERFCANAL_CANAL), dbProject)
            End If
            
            'PC/IC
            szReq = SELECTFROM & TABLE_PARAMCANAL & WHERE & _
                    COL_IDIC_PARAMCANAL & " = " & rs(COL_IDINTERFCANAL_CANAL) & OU & _
                    COL_IDIC_PARAMCANAL & " = " & ID_NULL_ENTITY & _
                    ORDERBY & COL_ID_PARAMCANAL
            Set rsTemp = dbProject.OpenRecordset(szReq)
            
            If rsTemp.RecordCount > 0 Then
                rsTemp.MoveLast
                sEquipmentIHM.usNumberPCIC(iIndex) = rsTemp.RecordCount
                ReDim sEquipmentIHM.sDevioPCICIhm(iIndex).sDevioPChanelIhm(sEquipmentIHM.usNumberPCIC(iIndex))
                rsTemp.MoveFirst
                
                For lIndexPC = 0 To sEquipmentIHM.usNumberPCIC(iIndex) - 1
                    sEquipmentIHM.sDevioPCICIhm(iIndex).sDevioPChanelIhm(lIndexPC).usID = DbNull(rsTemp(COL_ID_PARAMCANAL), 0)
                    sEquipmentIHM.sDevioPCICIhm(iIndex).sDevioPChanelIhm(lIndexPC).szMnemo = DbNull(rsTemp(COL_MNEMO_PARAMCANAL))
                    
                    rsTemp.MoveNext
                Next lIndexPC
            End If
            
            rs.MoveNext
        Next iIndex
        
        rs.Close
        
        'recuperation des caracteristiques des liaisons Canal-IC
        szReq = "SELECT * FROM " & TDB_TYPELINKIC & " ORDER BY " & COL_TYPELINKIC_ID
        Set rs = dbProject.OpenRecordset(szReq)
        
        ReDim sEquipmentIHM.sDevioChannelLinkIC(0)
        sEquipmentIHM.sDevioChannelLinkIC(0).iPhone = 0
        sEquipmentIHM.sDevioChannelLinkIC(0).iRas = 0
        sEquipmentIHM.sDevioChannelLinkIC(0).iTCP = 0
        sEquipmentIHM.sDevioChannelLinkIC(0).szDesc = ""
        
        If rs.RecordCount > 0 Then
            rs.MoveLast
            sEquipmentIHM.usNumberChannelLinkIC = rs.RecordCount
            ReDim Preserve sEquipmentIHM.sDevioChannelLinkIC(sEquipmentIHM.usNumberChannelLinkIC)
            rs.MoveFirst
            
            For iIndex = 1 To sEquipmentIHM.usNumberChannelLinkIC
                sEquipmentIHM.sDevioChannelLinkIC(iIndex).iPhone = rs(COL_TYPELINKIC_PHONE)
                sEquipmentIHM.sDevioChannelLinkIC(iIndex).iRas = rs(COL_TYPELINKIC_RAS)
                sEquipmentIHM.sDevioChannelLinkIC(iIndex).iTCP = rs(COL_TYPELINKIC_TCP)
                sEquipmentIHM.sDevioChannelLinkIC(iIndex).szDesc = DllLoadResString(rs(COL_TYPELINKIC_DESC))
                
                rs.MoveNext
            Next iIndex
        Else
            sEquipmentIHM.usNumberChannelLinkIC = 0
        End If
        
    End If

End Function

Public Function IHMWriteEquipment(sCommonIHM As S_IHM_COMMON, sEquipmentIHM As S_IHM_EQUIPMENT, sAdvanceIHM As S_IHM_ADVANCE, dbProject As Database)
Dim rs As Recordset
Dim iIndex As Integer

    IHMWriteCommon sCommonIHM, sAdvanceIHM, dbProject
    
    'effacement
    IHMDelTable dbProject, TDB_IHM_EQUIPMENT
    
    'selection
    Set rs = dbProject.OpenRecordset(TDB_IHM_EQUIPMENT)
    
    'ecriture
    rs.AddNew
    rs(COL_IHM_EQUIPMENT_IDEQ) = sEquipmentIHM.usIDEq
    rs(COL_IHM_EQUIPMENT_NOM) = sEquipmentIHM.szNom
    rs(COL_IHM_EQUIPMENT_IDINTERFEQUIPMENTS) = sEquipmentIHM.usIDInterfEquipements
    rs(COL_IHM_EQUIPMENT_TYPELINK) = sEquipmentIHM.usTypeLink
    rs(COL_IHM_EQUIPMENT_PARAMETER) = sEquipmentIHM.szParameter
    rs(COL_IHM_EQUIPMENT_INACTIVITE) = sEquipmentIHM.ulInactivite
    rs(COL_IHM_EQUIPMENT_TIMEOUTSESSION) = sEquipmentIHM.ulTimeOutSession
    rs(COL_IHM_EQUIPMENT_TIMEOUT) = sEquipmentIHM.ulTimeOut
    rs(COL_IHM_EQUIPMENT_MAXTENTATIVES) = sEquipmentIHM.usMaxTentatives
    rs(COL_IHM_EQUIPMENT_ADRESSE) = sEquipmentIHM.szAdresse
    rs(COL_IHM_EQUIPMENT_CONNECTPHYSIQUE) = sEquipmentIHM.bConnectPhysique
    rs(COL_IHM_EQUIPMENT_DESCRIPTION) = sEquipmentIHM.szDescription
    rs(COL_IHM_EQUIPMENT_MODEL) = sEquipmentIHM.bModel
    rs(COL_IHM_EQUIPMENT_MODEL_NAME) = sEquipmentIHM.szModel
    rs(COL_IHM_EQUIPMENT_PREFIXE) = sEquipmentIHM.szPrefixe
    For iIndex = 0 To MAX_CHANNEL - 1
        rs(COL_IHM_EQUIPMENT_IDCANAL & CStr(iIndex + 1)) = sEquipmentIHM.sIhmChannelSelect(iIndex).usIDCanal
        rs(COL_IHM_EQUIPMENT_IDPARAMCANAL & CStr(iIndex + 1)) = sEquipmentIHM.sIhmChannelSelect(iIndex).usIDParamCanal
        rs(COL_IHM_EQUIPMENT_CONNECTION & CStr(iIndex + 1)) = sEquipmentIHM.sIhmChannelSelect(iIndex).szConnection
    Next iIndex
    rs.Update
    
    rs.Close
    
End Function

Public Function IHMReadBloc(sCommonIHM As S_IHM_COMMON, sBlocIHM As S_IHM_BLOC, sAdvanceIHM As S_IHM_ADVANCE, dbProject As Database, bActiveX As Boolean)
Dim rs As Recordset

    IHMReadCommon sCommonIHM, sAdvanceIHM, dbProject
    
    'lecture
    Set rs = dbProject.OpenRecordset(TDB_IHM_BLOC)
    rs.MoveLast
    
    'lecture
    sBlocIHM.usIDBloc = rs(COL_IHM_BLOC_IDBLOC)
    sBlocIHM.szNom = rs(COL_IHM_BLOC_NOM)
    sBlocIHM.szAdresse = rs(COL_IHM_BLOC_ADRESSE)
    sBlocIHM.szParameter = rs(COL_IHM_BLOC_PARAMETER)
    sBlocIHM.ulPeriode = rs(COL_IHM_BLOC_PERIODE)
    sBlocIHM.usIDEq = rs(COL_IHM_BLOC_IDEQ)
    sBlocIHM.usIOType = rs(COL_IHM_BLOC_IOTYPE)
    sBlocIHM.szDescription = rs(COL_IHM_BLOC_DESCRIPTION)

    rs.Close
    
End Function

Public Function IHMWriteBloc(sCommonIHM As S_IHM_COMMON, sBlocIHM As S_IHM_BLOC, sAdvanceIHM As S_IHM_ADVANCE, dbProject As Database)
Dim rs As Recordset

    IHMWriteCommon sCommonIHM, sAdvanceIHM, dbProject
    
    'effacement
    IHMDelTable dbProject, TDB_IHM_BLOC
    
    'selection
    Set rs = dbProject.OpenRecordset(TDB_IHM_BLOC)
    
    'ecriture
    rs.AddNew
    rs(COL_IHM_BLOC_IDBLOC) = sBlocIHM.usIDBloc
    rs(COL_IHM_BLOC_NOM) = sBlocIHM.szNom
    rs(COL_IHM_BLOC_ADRESSE) = sBlocIHM.szAdresse
    rs(COL_IHM_BLOC_PARAMETER) = sBlocIHM.szParameter
    rs(COL_IHM_BLOC_PERIODE) = sBlocIHM.ulPeriode
    rs(COL_IHM_BLOC_IDEQ) = sBlocIHM.usIDEq
    rs(COL_IHM_BLOC_IOTYPE) = sBlocIHM.usIOType
    rs(COL_IHM_BLOC_DESCRIPTION) = sBlocIHM.szDescription
    rs.Update
    
    rs.Close
    
End Function

Public Function IHMReadEquipmentBlocs(iTypeIO As Integer, iNbBlocs As Integer, lIdEquipment As Long, lMaxBlocId As Long, sStruct() As S_IHM_BLOC_SELECTION, dbProject As Database)
Dim rs As Recordset
Dim szReq As String
Dim iIndex As Integer

    'init
    lMaxBlocId = 0
    
    'si type IO = E ou S
    If iTypeIO = TYPE_E Or iTypeIO = TYPE_S Then
        'renseigner les blocs suivant le type (E ou S) et ES
        szReq = "SELECT * FROM " & TABLE_BLOCS & _
                " WHERE " & COL_IDEQ_BLOCS & " = " & lIdEquipment & _
                " AND ( " & COL_IOTYPE_BLOCS & " = " & iTypeIO & _
                " OR " & COL_IOTYPE_BLOCS & " = " & 2 & ")"
    Else
        'renseigner tous les blocs de l'eq
        szReq = "SELECT * FROM " & TABLE_BLOCS & _
                " WHERE " & COL_IDEQ_BLOCS & " = " & lIdEquipment
    End If

    Set rs = dbProject.OpenRecordset(szReq)
    
    If (rs.RecordCount > 0) Then
        rs.MoveLast
        iNbBlocs = rs.RecordCount
        ReDim sStruct(iNbBlocs)
        rs.MoveFirst
    Else
        iNbBlocs = 0
    End If
    
    For iIndex = 0 To iNbBlocs - 1
        'id du bloc
        If IsNull(rs(COL_ID_BLOCS)) Then
            sStruct(iIndex).usID = 0
        Else
            sStruct(iIndex).usID = CLng(rs(COL_ID_BLOCS))
            If lMaxBlocId < sStruct(iIndex).usID Then
                lMaxBlocId = sStruct(iIndex).usID
            End If
        End If
        
        'mnemo
        If IsNull(rs(COL_MNEMO_BLOCS)) Then
            sStruct(iIndex).szMnemo = ""
        Else
            sStruct(iIndex).szMnemo = rs(COL_MNEMO_BLOCS)
        End If
        
        'periode
        If IsNull(rs(COL_PERIODE_BLOCS)) Then
            sStruct(iIndex).ulPeriode = 0
        Else
            sStruct(iIndex).ulPeriode = CLng(rs(COL_PERIODE_BLOCS))
        End If
        
        'type de bloc (entree,sortie........)
        If IsNull(rs(COL_IOTYPE_BLOCS)) Then
            sStruct(iIndex).usIOType = 0
        Else
            sStruct(iIndex).usIOType = CInt(rs(COL_IOTYPE_BLOCS))
        End If
        
        'adresse
        If IsNull(rs(COL_ADRESSE_BLOCS)) Then
            sStruct(iIndex).szAddress = ""
        Else
            sStruct(iIndex).szAddress = rs(COL_ADRESSE_BLOCS)
        End If
        
        'param
        If IsNull(rs(COL_PARAMETER_BLOCS)) Then
            sStruct(iIndex).szParameters = ""
        Else
            sStruct(iIndex).szParameters = rs(COL_PARAMETER_BLOCS)
        End If
        
        rs.MoveNext
    Next iIndex

End Function

Public Function IHMReadData(sCommonIHM As S_IHM_COMMON, sDataIHM As S_IHM_DATA, sAdvanceIHM As S_IHM_ADVANCE, dbProject As Database, bActiveX As Boolean)
Dim rs As Recordset
Dim sBlocSelectionIHM() As S_IHM_BLOC_SELECTION
Dim iIndex As Integer

    IHMReadCommon sCommonIHM, sAdvanceIHM, dbProject
    
    'lecture
    Set rs = dbProject.OpenRecordset(TDB_IHM_DATA)
    rs.MoveLast
    
    'lecture
    sDataIHM.usIDDonnees = rs(COL_IHM_DATA_IDDONNEES)
    sDataIHM.szNom = rs(COL_IHM_DATA_NOM)
    sDataIHM.usIDBloc = rs(COL_IHM_DATA_IDBLOC)
    sDataIHM.szAdresse = rs(COL_IHM_DATA_ADRESSE)
    sDataIHM.szParameter = rs(COL_IHM_DATA_PARAMETER)
    sDataIHM.fDelta = rs(COL_IHM_DATA_DELTA)
    sDataIHM.usIOType = rs(COL_IHM_DATA_IOTYPE)
    sDataIHM.ulPeriode = rs(COL_IHM_DATA_PERIODE)
    sDataIHM.usPriorite = rs(COL_IHM_DATA_PRIORITE)
    sDataIHM.usTypeDonnees = rs(COL_IHM_DATA_TYPEDONNEES)
    sDataIHM.usNbElt = rs(COL_IHM_DATA_NBELT)
    sDataIHM.usIDEq = rs(COL_IHM_DATA_IDEQ)
    sDataIHM.szDescription = rs(COL_IHM_DATA_DESCRIPTION)
    sDataIHM.szEquationInput = rs(COL_IHM_DATA_INPUT)
    sDataIHM.szEquationOutput = rs(COL_IHM_DATA_OUTPUT)

    If bActiveX = True Then
        IHMReadEquipmentBlocs sDataIHM.usIOType, sDataIHM.usNumberBloc, sDataIHM.usIDEq, sDataIHM.usMaxBlocId, sBlocSelectionIHM(), dbProject
        
        If sDataIHM.usNumberBloc > 0 Then
            ReDim sDataIHM.sBlocSelectionIHM(sDataIHM.usNumberBloc)
            
            For iIndex = 0 To sDataIHM.usNumberBloc - 1
                sDataIHM.sBlocSelectionIHM(iIndex).szAddress = sBlocSelectionIHM(iIndex).szAddress
                sDataIHM.sBlocSelectionIHM(iIndex).szMnemo = sBlocSelectionIHM(iIndex).szMnemo
                sDataIHM.sBlocSelectionIHM(iIndex).szParameters = sBlocSelectionIHM(iIndex).szParameters
                sDataIHM.sBlocSelectionIHM(iIndex).ulPeriode = sBlocSelectionIHM(iIndex).ulPeriode
                sDataIHM.sBlocSelectionIHM(iIndex).usID = sBlocSelectionIHM(iIndex).usID
                sDataIHM.sBlocSelectionIHM(iIndex).usIOType = sBlocSelectionIHM(iIndex).usIOType
            Next iIndex
        End If
    End If
    
End Function

Public Function IHMWriteData(sCommonIHM As S_IHM_COMMON, sDataIHM As S_IHM_DATA, sAdvanceIHM As S_IHM_ADVANCE, dbProject As Database)
Dim rs As Recordset

    IHMWriteCommon sCommonIHM, sAdvanceIHM, dbProject
    
    'effacement
    IHMDelTable dbProject, TDB_IHM_DATA
    
    'selection
    Set rs = dbProject.OpenRecordset(TDB_IHM_DATA)
    
    'ecriture
    rs.AddNew
    rs(COL_IHM_DATA_IDDONNEES) = sDataIHM.usIDDonnees
    rs(COL_IHM_DATA_NOM) = sDataIHM.szNom
    rs(COL_IHM_DATA_IDBLOC) = sDataIHM.usIDBloc
    rs(COL_IHM_DATA_ADRESSE) = sDataIHM.szAdresse
    rs(COL_IHM_DATA_PARAMETER) = sDataIHM.szParameter
    rs(COL_IHM_DATA_DELTA) = sDataIHM.fDelta
    rs(COL_IHM_DATA_IOTYPE) = sDataIHM.usIOType
    rs(COL_IHM_DATA_PERIODE) = sDataIHM.ulPeriode
    rs(COL_IHM_DATA_PRIORITE) = sDataIHM.usPriorite
    rs(COL_IHM_DATA_TYPEDONNEES) = sDataIHM.usTypeDonnees
    rs(COL_IHM_DATA_NBELT) = sDataIHM.usNbElt
    rs(COL_IHM_DATA_IDEQ) = sDataIHM.usIDEq
    rs(COL_IHM_DATA_DESCRIPTION) = sDataIHM.szDescription
    rs(COL_IHM_DATA_INPUT) = sDataIHM.szEquationInput
    rs(COL_IHM_DATA_OUTPUT) = sDataIHM.szEquationOutput
    rs.Update
    
End Function

Public Function IHMReadDate(sCommonIHM As S_IHM_COMMON, sDateIHM As S_IHM_DATE, sAdvanceIHM As S_IHM_ADVANCE, dbProject As Database, bActiveX As Boolean)
Dim rs As Recordset
Dim sBlocSelectionIHM() As S_IHM_BLOC_SELECTION
Dim iIndex As Integer

    IHMReadCommon sCommonIHM, sAdvanceIHM, dbProject
    
    'lecture
    Set rs = dbProject.OpenRecordset(TDB_IHM_DATE)
    rs.MoveLast
    
    'lecture
    sDateIHM.usIDDatation = rs(COL_IHM_DATE_IDDATATION)
    sDateIHM.szNom = rs(COL_IHM_DATE_NOM)
    sDateIHM.szAdresseJour = rs(COL_IHM_DATE_ADRESSEJOUR)
    sDateIHM.szAdresseMois = rs(COL_IHM_DATE_ADRESSEMOIS)
    sDateIHM.szAdresseAnnee = rs(COL_IHM_DATE_ADRESSEANNEE)
    sDateIHM.szAdresseHeure = rs(COL_IHM_DATE_ADRESSEHEURE)
    sDateIHM.szAdresseMinute = rs(COL_IHM_DATE_ADRESSEMINUTE)
    sDateIHM.szAdresseSeconde = rs(COL_IHM_DATE_ADRESSESECONDE)
    sDateIHM.szAdresseNumJour = rs(COL_IHM_DATE_ADRESSENUMJOUR)
    sDateIHM.szAdresseNumSemaine = rs(COL_IHM_DATE_ADRESSENUMSEMAINE)
    sDateIHM.szParameter = rs(COL_IHM_DATE_PARAMETER)
    sDateIHM.usIOType = rs(COL_IHM_DATE_IOTYPE)
    sDateIHM.usIDEq = rs(COL_IHM_DATE_IDEQ)
    sDateIHM.usIDBloc = rs(COL_IHM_DATE_IDBLOC)
    sDateIHM.ulPeriode = rs(COL_IHM_DATE_PERIODE)
    sDateIHM.usPriorite = rs(COL_IHM_DATE_PRIORITE)
    sDateIHM.szDescription = rs(COL_IHM_DATE_DESCRIPTION)

    If bActiveX = True Then
        IHMReadEquipmentBlocs TYPE_ALL, sDateIHM.usNumberBloc, sDateIHM.usIDEq, sDateIHM.usMaxBlocId, sBlocSelectionIHM(), dbProject
        
        If sDateIHM.usNumberBloc > 0 Then
            ReDim sDateIHM.sBlocSelectionIHM(sDateIHM.usNumberBloc)
            
            For iIndex = 0 To sDateIHM.usNumberBloc - 1
                sDateIHM.sBlocSelectionIHM(iIndex).szAddress = sBlocSelectionIHM(iIndex).szAddress
                sDateIHM.sBlocSelectionIHM(iIndex).szMnemo = sBlocSelectionIHM(iIndex).szMnemo
                sDateIHM.sBlocSelectionIHM(iIndex).szParameters = sBlocSelectionIHM(iIndex).szParameters
                sDateIHM.sBlocSelectionIHM(iIndex).ulPeriode = sBlocSelectionIHM(iIndex).ulPeriode
                sDateIHM.sBlocSelectionIHM(iIndex).usID = sBlocSelectionIHM(iIndex).usID
                sDateIHM.sBlocSelectionIHM(iIndex).usIOType = sBlocSelectionIHM(iIndex).usIOType
            Next iIndex
        End If
    End If

End Function

Public Function IHMWriteDate(sCommonIHM As S_IHM_COMMON, sDateIHM As S_IHM_DATE, sAdvanceIHM As S_IHM_ADVANCE, dbProject As Database)
Dim rs As Recordset

    IHMWriteCommon sCommonIHM, sAdvanceIHM, dbProject
    
    'effacement
    IHMDelTable dbProject, TDB_IHM_DATE
    
    'selection
    Set rs = dbProject.OpenRecordset(TDB_IHM_DATE)
    
    'ecriture
    rs.AddNew
    rs(COL_IHM_DATE_IDDATATION) = sDateIHM.usIDDatation
    rs(COL_IHM_DATE_NOM) = sDateIHM.szNom
    rs(COL_IHM_DATE_ADRESSEJOUR) = sDateIHM.szAdresseJour
    rs(COL_IHM_DATE_ADRESSEMOIS) = sDateIHM.szAdresseMois
    rs(COL_IHM_DATE_ADRESSEANNEE) = sDateIHM.szAdresseAnnee
    rs(COL_IHM_DATE_ADRESSEHEURE) = sDateIHM.szAdresseHeure
    rs(COL_IHM_DATE_ADRESSEMINUTE) = sDateIHM.szAdresseMinute
    rs(COL_IHM_DATE_ADRESSESECONDE) = sDateIHM.szAdresseSeconde
    rs(COL_IHM_DATE_ADRESSENUMJOUR) = sDateIHM.szAdresseNumJour
    rs(COL_IHM_DATE_ADRESSENUMSEMAINE) = sDateIHM.szAdresseNumSemaine
    rs(COL_IHM_DATE_PARAMETER) = sDateIHM.szParameter
    rs(COL_IHM_DATE_IOTYPE) = sDateIHM.usIOType
    rs(COL_IHM_DATE_IDEQ) = sDateIHM.usIDEq
    rs(COL_IHM_DATE_IDBLOC) = sDateIHM.usIDBloc
    rs(COL_IHM_DATE_PERIODE) = sDateIHM.ulPeriode
    rs(COL_IHM_DATE_PRIORITE) = sDateIHM.usPriorite
    rs(COL_IHM_DATE_DESCRIPTION) = sDateIHM.szDescription
    rs.Update
    
End Function

Public Function IHMReadFile(sCommonIHM As S_IHM_COMMON, sFileIHM As S_IHM_FILE, sAdvanceIHM As S_IHM_ADVANCE, dbProject As Database, bActiveX As Boolean)
Dim rs As Recordset
Dim sBlocSelectionIHM() As S_IHM_BLOC_SELECTION
Dim iIndex As Integer

    IHMReadCommon sCommonIHM, sAdvanceIHM, dbProject
    
    'lecture
    Set rs = dbProject.OpenRecordset(TDB_IHM_FILE)
    rs.MoveLast
    
    'lecture
    sFileIHM.usIDFichiers = rs(COL_IHM_FILE_IDFICHIERS)
    sFileIHM.szNom = rs(COL_IHM_FILE_NOM)
    sFileIHM.szAdresse = rs(COL_IHM_FILE_ADRESSE)
    sFileIHM.szParameter = rs(COL_IHM_FILE_PARAMETER)
    sFileIHM.szDirSource = rs(COL_IHM_FILE_DIRSOURCE)
    sFileIHM.szDirDesti = rs(COL_IHM_FILE_DIRDESTI)
    sFileIHM.usIOType = rs(COL_IHM_FILE_IOTYPE)
    sFileIHM.usIDEq = rs(COL_IHM_FILE_IDEQ)
    sFileIHM.usIDBloc = rs(COL_IHM_FILE_IDBLOC)
    sFileIHM.ulPeriode = rs(COL_IHM_FILE_PERIODE)
    sFileIHM.usPriorite = rs(COL_IHM_FILE_PRIORITE)
    sFileIHM.szDescription = rs(COL_IHM_FILE_DESCRIPTION)

    If bActiveX = True Then
        IHMReadEquipmentBlocs TYPE_ALL, sFileIHM.usNumberBloc, sFileIHM.usIDEq, sFileIHM.usMaxBlocId, sBlocSelectionIHM(), dbProject
        
        If sFileIHM.usNumberBloc > 0 Then
            ReDim sFileIHM.sBlocSelectionIHM(sFileIHM.usNumberBloc)
            
            For iIndex = 0 To sFileIHM.usNumberBloc - 1
                sFileIHM.sBlocSelectionIHM(iIndex).szAddress = sBlocSelectionIHM(iIndex).szAddress
                sFileIHM.sBlocSelectionIHM(iIndex).szMnemo = sBlocSelectionIHM(iIndex).szMnemo
                sFileIHM.sBlocSelectionIHM(iIndex).szParameters = sBlocSelectionIHM(iIndex).szParameters
                sFileIHM.sBlocSelectionIHM(iIndex).ulPeriode = sBlocSelectionIHM(iIndex).ulPeriode
                sFileIHM.sBlocSelectionIHM(iIndex).usID = sBlocSelectionIHM(iIndex).usID
                sFileIHM.sBlocSelectionIHM(iIndex).usIOType = sBlocSelectionIHM(iIndex).usIOType
            Next iIndex
        End If
    End If

End Function

Public Function IHMWriteFile(sCommonIHM As S_IHM_COMMON, sFileIHM As S_IHM_FILE, sAdvanceIHM As S_IHM_ADVANCE, dbProject As Database)
Dim rs As Recordset

    IHMWriteCommon sCommonIHM, sAdvanceIHM, dbProject
    
    'effacement
    IHMDelTable dbProject, TDB_IHM_FILE
    
    'selection
    Set rs = dbProject.OpenRecordset(TDB_IHM_FILE)
    
    'ecriture
    rs.AddNew
    rs(COL_IHM_FILE_IDFICHIERS) = sFileIHM.usIDFichiers
    rs(COL_IHM_FILE_NOM) = sFileIHM.szNom
    rs(COL_IHM_FILE_ADRESSE) = sFileIHM.szAdresse
    rs(COL_IHM_FILE_PARAMETER) = sFileIHM.szParameter
    rs(COL_IHM_FILE_DIRSOURCE) = sFileIHM.szDirSource
    rs(COL_IHM_FILE_DIRDESTI) = sFileIHM.szDirDesti
    rs(COL_IHM_FILE_IOTYPE) = sFileIHM.usIOType
    rs(COL_IHM_FILE_IDEQ) = sFileIHM.usIDEq
    rs(COL_IHM_FILE_IDBLOC) = sFileIHM.usIDBloc
    rs(COL_IHM_FILE_PERIODE) = sFileIHM.ulPeriode
    rs(COL_IHM_FILE_PRIORITE) = sFileIHM.usPriorite
    rs(COL_IHM_FILE_DESCRIPTION) = sFileIHM.szDescription
    rs.Update
    
End Function

Public Function IHMReadHistory(sCommonIHM As S_IHM_COMMON, sHistoryIHM As S_IHM_HISTORY, sAdvanceIHM As S_IHM_ADVANCE, dbProject As Database, bActiveX As Boolean)
Dim rs As Recordset

    IHMReadCommon sCommonIHM, sAdvanceIHM, dbProject
    
    'lecture
    Set rs = dbProject.OpenRecordset(TDB_IHM_HISTORY)
    rs.MoveLast
    
    'lecture
    sHistoryIHM.usIDHisto = rs(COL_IHM_HISTORY_IDHISTO)
    sHistoryIHM.szNom = rs(COL_IHM_HISTORY_NOM)
    sHistoryIHM.szAdresse = rs(COL_IHM_HISTORY_ADRESSE)
    sHistoryIHM.szParameter = rs(COL_IHM_HISTORY_PARAMETER)
    sHistoryIHM.szDirFichier = rs(COL_IHM_HISTORY_DIRFICHIER)
    sHistoryIHM.usIOType = rs(COL_IHM_HISTORY_IOTYPE)
    sHistoryIHM.usIDEq = rs(COL_IHM_HISTORY_IDEQ)
    sHistoryIHM.ulPeriode = rs(COL_IHM_HISTORY_PERIODE)
    sHistoryIHM.usPriorite = rs(COL_IHM_HISTORY_PRIORITE)
    sHistoryIHM.szHeureFixe = rs(COL_IHM_HISTORY_HEUREFIXE)
    sHistoryIHM.szDescription = rs(COL_IHM_HISTORY_DESCRIPTION)

End Function

Public Function IHMWriteHistory(sCommonIHM As S_IHM_COMMON, sHistoryIHM As S_IHM_HISTORY, sAdvanceIHM As S_IHM_ADVANCE, dbProject As Database)
Dim rs As Recordset

    IHMWriteCommon sCommonIHM, sAdvanceIHM, dbProject
    
    'effacement
    IHMDelTable dbProject, TDB_IHM_HISTORY
    
    'selection
    Set rs = dbProject.OpenRecordset(TDB_IHM_HISTORY)
    
    'ecriture
    rs.AddNew
    rs(COL_IHM_HISTORY_IDHISTO) = sHistoryIHM.usIDHisto
    rs(COL_IHM_HISTORY_NOM) = sHistoryIHM.szNom
    rs(COL_IHM_HISTORY_ADRESSE) = sHistoryIHM.szAdresse
    rs(COL_IHM_HISTORY_PARAMETER) = sHistoryIHM.szParameter
    rs(COL_IHM_HISTORY_DIRFICHIER) = sHistoryIHM.szDirFichier
    rs(COL_IHM_HISTORY_IOTYPE) = sHistoryIHM.usIOType
    rs(COL_IHM_HISTORY_IDEQ) = sHistoryIHM.usIDEq
    rs(COL_IHM_HISTORY_PERIODE) = sHistoryIHM.ulPeriode
    rs(COL_IHM_HISTORY_PRIORITE) = sHistoryIHM.usPriorite
    rs(COL_IHM_HISTORY_HEUREFIXE) = sHistoryIHM.szHeureFixe
    rs(COL_IHM_HISTORY_DESCRIPTION) = sHistoryIHM.szDescription
    rs.Update
    
End Function

