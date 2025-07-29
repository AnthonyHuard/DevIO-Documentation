Attribute VB_Name = "Constantes"
Option Explicit



Public Const REG_OPTIONS_NAME = "DevIOOptions"

Public Const DEF_LANGUAGE = FR_LANGUAGE

Public Const DEVIO_UNSIGNIFIANT = 65535
Public Const DEVIO_UNSIGNIFIANT_VBINT = -1


'====================================================
' Constantes
'====================================================

'limite des champs
Public Const MAX_CAR_MNEMO = DEVIO_LEN_OBJECT_NAME
Public Const MAX_CAR_DESCRIPTION = DEVIO_LEN_OBJECT_DESCRIPTION
Public Const MAX_CAR_ADRESSE = DEVIO_LEN_ADDRESS
Public Const MAX_CAR_ADRESSE_EQ = DEVIO_LEN_ADDRESS_EQUIPMENT
Public Const MAX_CAR_PARAM = DEVIO_LEN_PARAMETERS

Public Const MAX_CAR_PARAM_OBJECT = 50
'Public Const MAX_CAR_ARG = 127
Public Const MAX_CAR_ARG = 255
Public Const MAX_CAR_PATH = 255
Public Const MAX_CAR_EQUATION = 2000
Public Const MAX_CAR_PREFIXE = 5
Public Const MAX_CAR_CONNECTION = 60


'CT: vu avec ED le 16/01/2006; taille maxi APIRIC = 64 et taille serveur = 24
'Public Const MAX_CAR_MNEMO_APIRIC = 12
Public Const MAX_CAR_MNEMO_APIRIC = 40
Public Const MAX_CAR_SERVER = 64

'@@ BG voir DEVIO_objets de devio.h


Public Const DEVIO_VARIABLE = 100
Public Const DEVIO_ALGO = 101

'@@ BG Attention ces constantes doivent etre egals
'a l'enum e_DEVIO_IOCTRL de Devio.h
Public Const DEVIO_START = 0
Public Const DEVIO_STOP = 1
Public Const DEVIO_LOAD = 2
Public Const DEVIO_UNLOAD = 3
Public Const DEVIO_STATUS = 4
Public Const DEVIO_DEL = 5
Public Const DEVIO_DIR = 6
Public Const DEVIO_CHGDIR = 7
Public Const DEVIO_CNX = 8
Public Const DEVIO_DISCNX = 9
Public Const DEVIO_INITIALISATION = 10
Public Const DEVIO_RUN = 11
Public Const DEVIO_ABORT = 12

Public Const FORMAT_STRING = "STRING"

'code retour des fct de deviodb
Public Const DEVIO_RETOUR_OK = 0
Public Const DEVIO_RETOUR_ERROPENFLE = 1
Public Const DEVIO_RETOUR_ERRDELETEFILE = 2
Public Const DEVIO_RETOUR_ERRMEM = 3
Public Const DEVIO_RETOUR_ERRELTBLOC = 4
Public Const DEVIO_RETOUR_NO_OK = 5

'code des ID Langue
'voir fichier devioproto.h
Public Const ID_FR = 0
Public Const ID_GB = 1
Public Const ID_D = 2
Public Const ID_I = 3
Public Const ID_SP = 4
Public Const CH_GUILEMET = CH_2COTES
Public Const CHAINE_VIDE = ""
Public Const CHAINE_ESPACE = CH_SPACE
Public Const CH_SEPARATEUR = CH_PIPE
Public Const CH_VIRGULE = ","
Public Const CH_UNDERSCORE = CH_USCORE
Public Const CH_ETOILE = "*"
Public Const CH_POINTVIRGULE = ";"
Public Const CH_ZERO = "0"
Public Const CH_UN = "1"
Public Const EXT_LDB = ".ldb"
Public Const EXT_MOD = ".mod"
Public Const EXT_PRO = ".pro"
Public Const EXT_INT = ".txt"
Public Const EXT_DLL = ".dll"
Public Const EXT_SCR = ".scr"
Public Const EXT_CMP = ".cmp"
Public Const EXT_EXE = ".exe"
Public Const EXT_ZIP = ".zip"
Public Const EXT_BAK = ".bak"
Public Const EXT_DVO = ".dvo"
Public Const EXT_TXT = ".txt"
Public Const EXT_XML = ".xml"
Public Const BD = "_DB_BIN"
Public Const REP_PSEUDO = "Pseudo"
Public Const REP_HISTO = "History"
Public Const REP_CONTEXT = "Context"
Public Const REP_BLOCSINGLE = "Bloc"
Public Const REP_INDEX = "Index"
Public Const ADRESSE_INCONNUE = "??"
Public Const CAR_IMPORT = "&"
Public Const MAX_PROJET_OUV_DEV = 6
Public Const MAX_PROJET_OUV_EXP = 1
Public Const MAX_COL_TAB_PROJECT = 27
Public Const SEPARATEUR_NOMLONG = SEP_LONG_MNEMO
Public Const MNEMO_DICO_SUPPRIME = "##"
Public Const DEVIO_DB_FILE_DICTIONNARY_EQUATION = "DictionnaryEq.dvo"
Public Const DEVIO_DB_FILE_BLOCK_SINGLE = "BlocSingle"
Public Const FILE_DICTIONNARY_TXT = "Dictionnary.txt"


Public Const CH_BASEGEN = "DevioStudio.mdb"
'Public Const CH_BASEORI = "projetori"
Public Const CH_BASEORI = "DevioStudio"
Public Const CH_FILE_MDB = "DBase"

Public Const CH_ICONE = "Arw03up.ico"
Public Const CH_FICINI = "DevioStudio.ini"
Public Const CH_DEFREPPROJET = "Data\Bases"
Public Const CH_DEFREPMODEL = "Data\Models"
Public Const CH_REPPROJETUNZIP = "Unzip"
Public Const CH_IHM = "_IHM"
Public Const CH_ACTIVEX_FILTER = "Active X ("
Public Const CH_REGISTERFILE = "RegSvr32"

Public Const CH_MODIFICATION = "MODIFICATION"
Public Const CH_SUPPRESSION = "SUPPRESSION"
Public Const CH_CREATION = "CREATION"
Public Const CH_VISIBLE = "VISIBLE"


Public Const MAX_EQ_CANAUX = DEVIO_MAX_CHANNEL_EQ
Public Const MAX_INTERFEQ = DEVIO_MAX_INCOMING_CALL_DESTINATION

Public Const MAX_ROUTAGE = 5
Public Const MAX_INHIBE = 5
Public Const MAX_PASSAGE_EVENT = 1000

Public Const DATE_INIT1 = "01/01/80"
Public Const DATE_INIT2 = "01/01/1980"

Public Const MODE_CREATION = 1
Public Const MODE_SUPP = 2
Public Const MODE_MODIF = 3

'icones
Public Const ICO_NEW = "New"
Public Const ICO_OPEN = "Open"
Public Const ICO_SAVE = "Save"
Public Const ICO_PRINT = "Print"
Public Const ICO_SOFT = "Soft"
Public Const ICO_BUILD = "Build"
Public Const ICO_DATA = "Data"
Public Const ICO_ROUTE = "Route"
Public Const ICO_INHIB = "Inhib"
Public Const ICO_ACQ = "Acq"
Public Const ICO_EXPORT = "Export"
Public Const ICO_IMPORT = "Import"
Public Const ICO_EVT = "Evt"
Public Const ICO_START = "Start"
Public Const ICO_STOP = "Stop"
Public Const ICO_RESTART = "Restart"
Public Const ICO_SCAN = "Scan"
Public Const ICO_MANUAL = ""
Public Const ICO_EXPLOIT = "Exploit"
Public Const ICO_CUT = "Cut"
Public Const ICO_COPY = "Copy"
Public Const ICO_PASTE = "Paste"
Public Const ICO_OPTION = "OptionExp"

'public const BUTTON_NEW = 1
'public const BUTTON_OPEN = 2
'public const BUTTON_SAVE = 3
'public const BUTTON_PRINT = 5
'public const BUTTON_SOFT = 7
'public const BUTTON_BUILD = 8
'public const BUTTON_DATA = 9
'public const BUTTON_ROUTE = 10
'public const BUTTON_INHIB = 11
'public const BUTTON_ACQ = 12
'public const BUTTON_EXPORT = 13
'public const BUTTON_IMPORT = 14
'public const BUTTON_MULTIIMPORT = 15
'public const BUTTON_EVT = 16
'public const BUTTON_START = 19
'public const BUTTON_STOP = 20
'public const BUTTON_RESTART = 21
'public const BUTTON_SCAN = 22
'public const BUTTON_MANUAL = 23
'public const BUTTON_EXPLOIT = 17
'public const BUTTON_CUT = 26
'public const BUTTON_COPY = 27
'public const BUTTON_PASTE = 28
'public const BUTTON_OPTION = 24

Public Enum E_TOOLBAR_BUTTON
    BUTTON_NEW = 1
    BUTTON_OPEN
    BUTTON_SAVE
    BUTTON_SEP_1
    BUTTON_PRINT
    BUTTON_SEP_2
    BUTTON_SOFT
    BUTTON_BUILD
    BUTTON_DATA
    BUTTON_ROUTE
    BUTTON_INHIB
    BUTTON_CONNECT
    BUTTON_ACQ
    BUTTON_EXPORT
    BUTTON_IMPORT
    BUTTON_MULTIIMPORT
    BUTTON_EVT
    BUTTON_EXPLOIT
    BUTTON_SEP_3
    BUTTON_START
    BUTTON_STOP
    BUTTON_RESTART
    BUTTON_SCAN
    BUTTON_MANUAL
    BUTTON_OPTION
    BUTTON_SEP_4
    BUTTON_CUT
    BUTTON_COPY
    BUTTON_PASTE
End Enum

'Mode d'affichage combo liste entite
Public Const MODE_LISTE_ENTITE = 1
Public Const MODE_LISTE_ROUTAGE_DONNEES = 2
Public Const MODE_LISTE_ROUTAGE_VARLOG = 3
Public Const MODE_LISTE_ROUTAGE_VARPHY = 4
Public Const MODE_LISTE_ROUTAGE_FICHIERS = 5
Public Const MODE_LISTE_EQUATION = 6
Public Const MODE_LISTE_INHIBITION_SOURCE = 7
Public Const MODE_LISTE_INHIBITION_DESTI = 8
Public Const MODE_LISTE_TRIGGER_SOURCE = 9
Public Const MODE_LISTE_ABAQUE = 10
Public Const MODE_LISTE_LNK_BLOC = 11
Public Const MODE_LISTE_LNK = 12
Public Const MODE_LISTE_EQ_BLOC = 13
Public Const MODE_LISTE_LNK_HISTO = 14
Public Const MODE_LISTE_ACQUISITION_DESTI = 15
Public Const MODE_LISTE_ACQUISITION_SOURCE = 16
Public Const MODE_LISTE_LNK_UF = 17
Public Const MODE_LISTE_LNK_UF_EQ = 18
Public Const MODE_LISTE_CONNECTION_DESTI = 19
Public Const MODE_LISTE_CONNECTION_SOURCE = 20
Public Const MODE_LISTE_ROUTAGE_VARALARM = 21
Public Const MODE_LISTE_MASK = 22
Public Const MODE_LISTE_BOUND_ANA = 23

Public Const INTERV = "_Interv"
Public Const CLE_SYMPTOME = "[SYMPTOME]"
Public Const CLE_ACTION = "[ACTION]"
Public Const CLE_SOLUTION = "[SOLUTION]"
Public Const FICVERIFTMP = "\ficVerifEquation.tmp"
Public Const EXEVERIFEQ = "verifeq.exe"
Public Const EXEVERIFSCRIPT = "verifScript.exe"
Public Const FICETAT = "\ficetat.tmp"
Public Const FIC_VERSION_BD_BIN = "VersionBDBin.txt"
Public Const FIC_VERSION_DB_TIME = "VersionDBTime.txt"

Public Const WAIT_VERIFEQ_MAX_TIME_SEC = 15
Public Const WAIT_VERIFEQ_PERIOD_MS = 100

'valeur param canal avance RTS DTR
Public Const CONTROL_DISABLE = 0
Public Const CONTROL_ENABLE = 1
Public Const CONTROL_HANDSHAKE = 2
Public Const CONTROL_TOGGLE = 3

'Entete de listeview
'Public Const MNEMO = DllLoadResString(clng(5006))
'Public Const DESCRIPTION = DllLoadResString(clng(5007))

'enum jours semaines
Public Enum e_WEEK_DAY
    wd_sunday
    wd_monday
    wd_tuesday
    wd_wednesday
    wd_thursday
    wd_friday
    wd_saturday
    wd_max
End Enum

'echelle date/heure
Public Const MAX_YEAR = 2035
Public Const MIN_DAY = 1
Public Const MAX_DAY = 31
Public Const MIN_MONTH = 1
Public Const MAX_MONTH = 12
Public Const MIN_HOUR = 0
Public Const MAX_HOUR = 23
Public Const MIN_MINUTE = 0
Public Const MAX_MINUTE = 59
Public Const MIN_SECOND = 0
Public Const MAX_SECOND = 59


'====================================================
'BD DEVIO *******************************************
'====================================================
'Constantes pour la table OBJETS
Public Const TABLE_OBJETS = "Devio_Object"
Public Const COL_ID_OBJETS = "usIDObjet"
Public Const COL_MNEMO_OBJETS = "szNom"
Public Const COL_DESCRIPTION_OBJETS = "szDescription"

'Constantes pour la table PROJETS
Public Const TABLE_PROJETS = "Devio_Project"
Public Const COL_ID_PROJETS = "usIDProjets"
Public Const COL_MNEMO_PROJETS = "szNom"
Public Const COL_DATECREATION_PROJETS = "szDateCreation"
Public Const COL_DATEOUV_PROJETS = "szDateOuverture"
Public Const COL_PATH_PROJETS = "szPath"
Public Const COL_DESCRIPTION_PROJETS = "szDescription"

'Constantes pour la table logiciel
Public Const TABLE_LOGICIEL = "Devio_Soft"
Public Const COL_ID_LOGICIEL = "usIDLogiciel"
Public Const COL_MNEMO_LOGICIEL = "szNom"
Public Const COL_PATH_LOGICIEL = "szPath"
Public Const COL_EXT_LOGICIEL = "szExtention"
Public Const COL_DESCRIPTION_LOGICIEL = "szDescription"

'Constantes pour la table INSTRUCTIONS
Public Const TABLE_INSTRUCTIONS = "Devio_Instruction"
Public Const COL_ID_INSTRUCTIONS = "usIDInstruction"
Public Const COL_MNEMO_INSTRUCTIONS = "szInstruction"

Public Const TACHE_ACQUISITION = 4
Public Const TACHE_INHIBITION = 3
Public Const TACHE_PROG = 1
Public Const TACHE_SCRIPT = 2
Public Const TACHE_CONNECTION = 5

Public Const VERSION_BASE = "5.6"
Public Const VERSION_BD_BIN_ORI = "0"
Public Const REPSCRIPT = "_Script"

'constantes pour la table des points
Public Const TABLE_POINT = "Table_Points_"
Public Const COL_VALX_TABLE_POINT = "dblValX"
Public Const COL_VALY_TABLE_POINT = "dblValY"
Public Const MODE_AJOUT_POINT = 1
Public Const MODE_MODIF_SUPP_POINT = 2

Public Const FCT_DEVELLOPPEMENT = 0
Public Const FCT_EXPLOITATION = 1
Public Const FCT_DEVELLOPPEMENT_EXPLOITATION = 2
Public Const ARG_EXPLOITATION = "-EXPLOITATION"
Public Const ARG_ZIP = "-ZIP"
Public Const ARG_NOLOGIN = "-NOLOGIN"
Public Const ARG_LOGO = "-LOGO"
Public Const ARG_NOLOGO = "-NOLOGO"
Public Const ARG_RDSSTUDIO = "-RDSSTUDIO"
Public Const ARG_TITLE = "-TITLE"
Public Const ARG_FILE = "-FILE"
Public Const ARG_DEBUG = "-DEBUG"
Public Const DEVIO_START_HOT = 1
Public Const DEVIO_START_COLD = 2
Public Const DEVIO_START_DEFAULT = 3
Public Const DEVIO_START_CONFIGURATION = 4
Public Const DEVIO_START_FIRST = DEVIO_START_HOT
Public Const MODE_LOCAL = 0
Public Const DEVIO_SYNCHRONE = 2
Public Const DEVIO_ASYNCHRONE = 3
Public Const DEVIO_MEMORY = 4
Public Const DEF_FREQ_LECTURE = 1000
'Public Const MIN_FREQ_LECTURE = 201
Public Const MIN_FREQ_LECTURE = 200
Public Const MAX_FREQ_LECTURE = 99999
Public Const RAPIDE_FREQ_LECTURE = 10

Public Const MAX_CH_VAL_AFF = 512

Public Const DEF_XONLIMIT = 10
Public Const DEF_XOFFLIMIT = 512
Public Const DEF_XONCHAR = 23
Public Const DEF_XOFFCHAR = 24
Public Const DEF_ERRORCHAR = 0
Public Const DEF_EOFCHAR = 0
Public Const DEF_EVTCHAR = 0

Public Const TYPE_AFF_DECIMAL = 0
Public Const TYPE_AFF_HEXA = 1
Public Const TYPE_AFF_BINAIRE = 2
Public Const TYPE_AFF_MEMORY = 3
Public Const TYPE_AFF_CARACT = 4

Public Const ERROR_READ = "ERROR_READ"
Public Const ERROR_READ_VALEUR = "ERROR_READ_VALEUR"
Public Const ERROR_WRITE = "ERROR_WRITE"
Public Const ERROR_READ_FILE = "ERROR_READ_FILE"
Public Const ERROR_CONNECT_EQ = "ERROR_CONNECT_EQUIPMENT"
Public Const ERROR_DECONNECT_EQ = "ERROR_DECONNECT_EQUIPMENT"
Public Const ERROR_READ_DATATION = "ERROR_READ_DATATION"
Public Const ERROR_WRITE_DATATION = "ERROR_WRITE_DATATION"
Public Const MAX_EVT_LISTE = 300
Public Const CH_INIT = "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaabaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaabaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaabaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaabaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaabaaaaaa"

Public Const ADR_BASE_SNMP = ".1.3.6.1.4.1"

'constantes aide
Public Const CH_HELP = "_HELP_"
Public Const HELP_EXT = ".chm"

'====================================================
' Types
'====================================================
Public Type TableProto
    lIDInterfEq As Long
    NomProtoDLL As String
End Type

Public Type TableListe
    lID As Long
    usType As Integer
    usIOType As Integer
    szMnemo As String
    szNomEq As String
End Type

Public Type TableType
    usIdType As Long
    szType As String
End Type

Public Type TableIECanal
    usIdType As Long
    szType As String
    szParam As String
End Type


Public Type S_COLUMN_PROJECT
    iSize(MAX_COL_TAB_PROJECT) As Integer
End Type


Public Type S_ObjectActiveX
    szFichierClasse As String
    oActiveX As Object
End Type

Public Type Projets
    CheminInterv As String
    CheminScript As String
    NomProjet As String
    CheminComplet As String
    Chemin As String
    DbProjet As Database
    RstProjet As Recordset
    frmD As frmProjet
    TypeNoeud As Integer
    bClickTreeView As Boolean
    lIDCartes As Long
    lIDInterfCanal As Long
    lIDParamCanal As Long
    lIDCanal As Long
    lIDInterfEq As Long
    lIDEq As Long
    lIDBloc As Long
    lIDDonnees As Long
    usTypeIO As Integer
    szNomEq As String
    szNomBloc As String
    szNomUF As String
    szNomAbaque As String
    szNomContexte As String
    szNomEqOld As String
    szNomBlocOld As String
    szNomUFOld As String
    szNomContexteOld As String
    szNomAbaqueOld As String
    szNomHisto As String
    szNomHistoOld As String
    szNomInterfEq As String
    szNomInterfEqOld As String
    szNomInterfCanal As String
    szNomInterfCanalOld As String
    szNomApplExt As String
    szNomApplExtOld As String
    szMnemoOld As String
    szMnemoNew As String
    lIDHisto As Long
    lIDFichier As Long
    lIDDatation As Long
    lIDVarLog As Long
    lIDVarAlarm As Long
    lIDVarPhy As Long
    lIDVarCompt As Long
    lIDVarChrono As Long
    usIDEntite As Integer
    usIDXEntite As Long
    lIDScript As Long
    lIDTache As Long
    lIDUF As Long
    lIDContexte As Long
    lIDInterpolation As Long
    lIDAbaque As Long
    lIDAbaqueObjet As Long
    lIDApplExt As Long
    stProto(50) As TableProto
    bAnnulerVariable As Boolean
    usTypeIOBloc As Integer
    usCptIDListe As Integer
    TabIDType() As TableListe
    bStart As Boolean
    lIDEntiteCopier() As Long
    lCptIDEntiteCopier As Long
    szLigneVersionAPI As String
    lLigneVersionBDBin As Long
    szRepCompile As String
    szRepCompileOld As String
    bModif As Boolean
    bPremierCreateTabFicDonnees As Boolean
    TabInterfEq(8) As TableIECanal
    lCptActiveXExecuter As Long
    TabActiveXExecuter() As S_ObjectActiveX
    szRepModel As String
    szPrefixe As String
    
    sColumnProject(MAX_ENTITE) As S_COLUMN_PROJECT
    szNomEqSelectListeEntite As String
    szTypeEntiteSelectListeEntite As String
    iIndTreeView As Integer
    iOldIndTreeView As Integer
    iCountApplExt As Integer
    sListApplExt() As S_ObjectActiveX
    
    bMustCompil As Boolean
End Type

Public Type TableDico
    szNom As String
    lHandle As Long
    usType As Integer
    lNumType As Long
    IDEq As Long
    lNumTypeInterne As Long
    szDescription As String
    bSnmp As Boolean
End Type

Public Type TableLog
    usID As Long
    szLog As String
    szPath As String
    szExt As String
End Type

Public Type TableBloc
    usIdType As Long
    szType As String
    lPeriode As Long
End Type

Public Type TableTypeBloc
    usIdType As Long
    szType As String
    szDescription As String
End Type

Public Type TableCanal
    usID As Long
    szMnemo As String
    bSelect As Boolean
    usParamID As Long
End Type

Public Type TableEq
    usIDEq As Long
    szNom As String
End Type

Public Type TableInterfEq
    usID As Long
    szNom As String
End Type

Public Type TableInterv
    Symptome As String
    Action As String
    Solution As String
End Type

Public Type TableRout
    lSource As Long
    lDesti As Long
End Type

Public Type TableImportIDBloc
    lIdBlocOld As Long
    lIdBlocNew As Long
    ChMnemo As String
End Type

Public Type TableIDType
    lID As Long
    usType As Integer
    usIOType As Integer
    szMnemo As String
End Type

Public Type TableSelCanal
    usIdType As Long
    szType As String
    usInd As Integer
End Type

Public Type TableTrigger
    usIdType As Long
    usType As Integer
    szType As String
    szMnemo As String
    szNomEq As String
End Type

Public Type TableLnkEntite
    usIdType As Long
    usType As Integer
    szMnemo As String
    szNomEq As String
End Type

Public Type TablePoints
    dblX As Double
    dblY As Double
    bSupp As Boolean
End Type

Public Type TableObjetAbaque
    dCoeff As Double
    szNom As String
End Type

Public Type TableListeEntite
    lID As Long
    lIDEq As Long
    usType As Integer
    usIOType As Integer
    szMnemo As String
    szNomEq As String
    szType As String
    szDescription As String
    szValeur As String
    szEtat As String
    bExistant As Boolean
    usNbElt As Integer
    szValeurSignature As String
    
    bEquation As Boolean
End Type

Public Type TableSnmp
    usIdType As Long
    usType As Integer
    szMnemo As String
    szDesc As String
    szAdr As String
    bExiste As Boolean
    usIDEq As Long
    usIDBloc As Long
End Type

Public Type TableParamCanalAvance
    byRtsControl As Byte
    bCtsFlowControl As Boolean
    bDsrFlowControl As Boolean
    byDtrFlowControl As Byte
    bDsrSensitivity As Boolean
    TXContinueOnXoff As Boolean
    bOutXonXoff As Boolean
    bInXonXoff As Boolean
    bErrorChar As Boolean
    bNull As Boolean
    usXonLimit As Long
    usXoffLimit As Long
    byXonChar As Byte
    byXoffChar As Byte
    byErrorChar As Byte
    byEofChar As Byte
    byEvtChar As Byte
End Type

Public Type TableLnkHisto
    szMnemo As String
    lDonnee As Long
    usType As Integer
    szAdrBloc As String
    szAdrDonnee As String
End Type

Public Type TableInit
    bVisible As Boolean
    bModif As Boolean
    bSupp As Boolean
    bCreation As Boolean
End Type

Public Type TableChampsInit
    szCle As String
    szValeur As String
End Type


Public Type TableSrcDesti
    lID As Long
    usType As Integer
    szMnemo As String
    szEqMnemo As String
    lIDEq As Long
End Type

Public Type TableConnectDesti
    sTableDesti As TableSrcDesti
    iTry As Integer
    lInterval As Long
End Type

Public Type s_AlarmSource
    Mnemo As String
    ID As Long
    Type As Integer
    EquipmentID As Long
    Elements As Integer
End Type
Public sAlarmSource As s_AlarmSource

Public Type S_SCHEDULE
    usYearStart As Long
    usYearStop As Long
    usMonthStart As Long
    usMonthStop As Long
    usDayStart As Long
    usDayStop As Long
    usHourStart As Long
    usHourStop As Long
    usMinuteStart As Long
    usMinuteStop As Long
    usSecondStart As Long
    usSecondStop As Long
    usWeekDayStart As Long
    usWeekDayStop As Long
    bPeriodic As Boolean
    iTimeZone As Integer
    bRange As Boolean
End Type

Public Type S_DVO_IMPORT
    szFileImport As String
    bOpen As Boolean
    szRepCompile As String
    NomProjet As String
End Type
Public sDvoImport As S_DVO_IMPORT

Public Enum e_SERVER_ARG_ID
    ARGID_NONE
    argid_NO_DDE = 1
    argid_NO_SNMP
    argid_NO_ARCHIVE
    argid_NO_OPC
    argid_NO_GROUP_OPC
    argid_LONGNAME
    argid_OPCSH
    argid_SIMUL
    argid_wd
    argid_IEFLUX
    argid_dbsave
    argid_no_periodic
    argid_all_periodic
    argid_SINGLEWRITE
    argid_NO_INTERPRETER
    argid_NO_ITPALLMIN
    argid_NO_TOTMIN
    argid_chrono
    argid_CNXALL
    argid_portcmd
    argid_max
End Enum

Public Enum e_FORCED_HANDLE
    FORCED_HANDLE_NULL_IC = 0
    FORCED_HANDLE_NULL_PC = 1
    FORCED_HANDLE_NULL_BOARD = 2
    FORCED_HANDLE_NULL_IE = 3
    FORCED_HANDLE_NULL_CHANNEL = 4
    FORCED_HANDLE_FIRST_FREE = 5
End Enum

Public Const ARGID_FIRST = ARGID_NONE + 1
Public Const ARG_DEF_DBSAVE = 300
Public Const ARG_DEF_PERIOD = 200
Public Const ARG_DEF_CHRONO = 100
Public Const ARG_DEF_FUNCTION = 180
Public Const ARG_DEF_RETRY = 3
Public Const ARG_DEF_PORT = 10000
Public Const ARG_DEF_SERVICE = 0
Public Const ARG_SERVICE_ALL = "-S "
Public Const ARG_SERVICE_IE = "-s "
Public Const SNMP_CHAR_ADDRESS = "0123456789."
Public Const ARG_SERVER_OPC = "-Server "
Public Const ARG_START_HOT = "-DEVIO_START_HOT"
Public Const ARG_START_COLD = "-DEVIO_START_COLD"
Public Const ARG_START_DEFAULT = "-DEVIO_START_DEFAULT"
Public Const ARG_START_CONFIGURATION = "-DEVIO_START_CONFIGURATION"
Public Const FILE_START_ARG = "ServerStartArg.txt"

'======================================================
'enregistrements de tables
'======================================================
Public Const CARD_UC_ID = 1
Public Const CARD_UC_NAME = "CARTE_UC"
Public Const CARD_UC_ORDER = 0
Public Const CARD_RIC_ID = 2
Public Const CARD_RIC_NAME = "CARTE_RIC"
Public Const CARD_RIC_ORDER = 1

Public Const DATA_BOOL_ID = DEVIO_DATA_BOOL
Public Const DATA_BOOL_NAME = "BOOL"
Public Const DATA_BOOL_ORDER = 0
Public Const DATA_BYTE_ID = DEVIO_DATA_BYTE
Public Const DATA_BYTE_NAME = "BYTE"
Public Const DATA_BYTE_ORDER = 1
Public Const DATA_UCHAR_ID = DEVIO_DATA_UCHAR
Public Const DATA_UCHAR_NAME = "UCHAR"
Public Const DATA_UCHAR_ORDER = 2
Public Const DATA_CHAR_ID = DEVIO_DATA_CHAR
Public Const DATA_CHAR_NAME = "CHAR"
Public Const DATA_CHAR_ORDER = 3
Public Const DATA_USHORT_ID = DEVIO_DATA_USHORT
Public Const DATA_USHORT_NAME = "USHORT"
Public Const DATA_USHORT_ORDER = 4
Public Const DATA_SHORT_ID = DEVIO_DATA_SHORT
Public Const DATA_SHORT_NAME = "SHORT"
Public Const DATA_SHORT_ORDER = 5
Public Const DATA_UINT_ID = DEVIO_DATA_UINT
Public Const DATA_UINT_NAME = "UINT"
Public Const DATA_UINT_ORDER = 6
Public Const DATA_INT_ID = DEVIO_DATA_INT
Public Const DATA_INT_NAME = "INT"
Public Const DATA_INT_ORDER = 7
Public Const DATA_ULONG_ID = DEVIO_DATA_ULONG
Public Const DATA_ULONG_NAME = "ULONG"
Public Const DATA_ULONG_ORDER = 8
Public Const DATA_LONG_ID = DEVIO_DATA_LONG
Public Const DATA_LONG_NAME = "LONG"
Public Const DATA_LONG_ORDER = 9
Public Const DATA_FLOAT_ID = DEVIO_DATA_FLOAT
Public Const DATA_FLOAT_NAME = "FLOAT"
Public Const DATA_FLOAT_ORDER = 10
Public Const DATA_DOUBLE_ID = DEVIO_DATA_DOUBLE
Public Const DATA_DOUBLE_NAME = "DOUBLE"
Public Const DATA_DOUBLE_ORDER = 11

'entites automatiques
Public Const AUTO_MNEMO_PREFIXE = "_"

Public Const AUTO_ADR_CNXCMD = "CNX_CMD"
Public Const AUTO_MNEMO_CNXCMD = AUTO_MNEMO_PREFIXE & AUTO_ADR_CNXCMD
Public Const AUTO_DESC_CNXCMD = 5648
Public Const AUTO_IO_CNXCMD = TYPE_ES
Public Const AUTO_TYPE_CNXCMD = DEVIO_DATA_BOOL
Public Const AUTO_INIT_CNXCMD = 0
Public Const AUTO_START_CNXCMD = 2
Public Const AUTO_EVT_CNXCMD = EVT_DATA_INTERNAL_EQUIPMENT
Public Const AUTO_OPC_CNXCMD = True

Public Const AUTO_ADR_CNXIN = "CNX_IN"
Public Const AUTO_MNEMO_CNXIN = AUTO_MNEMO_PREFIXE & AUTO_ADR_CNXIN
Public Const AUTO_DESC_CNXIN = 5649
Public Const AUTO_IO_CNXIN = TYPE_E
Public Const AUTO_TYPE_CNXIN = DEVIO_DATA_BOOL
Public Const AUTO_INIT_CNXIN = 0
Public Const AUTO_START_CNXIN = 2
Public Const AUTO_EVT_CNXIN = EVT_DATA_INTERNAL_EQUIPMENT
Public Const AUTO_OPC_CNXIN = True

Public Const AUTO_ADR_CNXOUT = "CNX_OUT"
Public Const AUTO_MNEMO_CNXOUT = AUTO_MNEMO_PREFIXE & AUTO_ADR_CNXOUT
Public Const AUTO_DESC_CNXOUT = 5650
Public Const AUTO_IO_CNXOUT = TYPE_E
Public Const AUTO_TYPE_CNXOUT = DEVIO_DATA_BOOL
Public Const AUTO_INIT_CNXOUT = 0
Public Const AUTO_START_CNXOUT = 2
Public Const AUTO_EVT_CNXOUT = EVT_DATA_INTERNAL_EQUIPMENT
Public Const AUTO_OPC_CNXOUT = True

Public Const AUTO_ADR_CNXSTATE = "CNX"
Public Const AUTO_MNEMO_CNXSTATE = AUTO_MNEMO_PREFIXE & AUTO_ADR_CNXSTATE
Public Const AUTO_DESC_CNXSTATE = 5651
Public Const AUTO_IO_CNXSTATE = TYPE_E
Public Const AUTO_TYPE_CNXSTATE = DEVIO_DATA_BOOL
Public Const AUTO_INIT_CNXSTATE = 0
Public Const AUTO_START_CNXSTATE = 2
Public Const AUTO_EVT_CNXSTATE = EVT_DATA_INTERNAL_EQUIPMENT
Public Const AUTO_OPC_CNXSTATE = True

Public Const AUTO_ADR_CNX_CHANNEL = "CNX_CHANNEL"
Public Const AUTO_MNEMO_CNX_CHANNEL = AUTO_MNEMO_PREFIXE & AUTO_ADR_CNX_CHANNEL
Public Const AUTO_DESC_CNX_CHANNEL = 5780
Public Const AUTO_IO_CNX_CHANNEL = TYPE_E
Public Const AUTO_TYPE_CNX_CHANNEL = DEVIO_DATA_USHORT
Public Const AUTO_INIT_CNX_CHANNEL = 0
Public Const AUTO_START_CNX_CHANNEL = 2
Public Const AUTO_EVT_CNX_CHANNEL = EVT_DATA_INTERNAL_EQUIPMENT
Public Const AUTO_OPC_CNX_CHANNEL = True

Public Const AUTO_ADR_POLLING = "Polling"
Public Const AUTO_MNEMO_POLLING = AUTO_MNEMO_PREFIXE & AUTO_ADR_POLLING
Public Const AUTO_DESC_POLLING = 5744
Public Const AUTO_IO_POLLING = TYPE_ES
Public Const AUTO_TYPE_POLLING = DEVIO_DATA_BOOL
Public Const AUTO_INIT_POLLING = 0
Public Const AUTO_START_POLLING = 2
Public Const AUTO_EVT_POLLING = EVT_DATA_INTERNAL_EQUIPMENT
Public Const AUTO_OPC_POLLING = True

Public Const AUTO_ADR_IOCTRL_COMMAND = "IOCTRL"
Public Const AUTO_MNEMO_IOCTRL_COMMAND = AUTO_MNEMO_PREFIXE & AUTO_ADR_IOCTRL_COMMAND
Public Const AUTO_DESC_IOCTRL_COMMAND = 5746
Public Const AUTO_IO_IOCTRL_COMMAND = TYPE_ES
Public Const AUTO_TYPE_IOCTRL_COMMAND = DEVIO_DATA_USHORT
Public Const AUTO_INIT_IOCTRL_COMMAND = 0
Public Const AUTO_START_IOCTRL_COMMAND = 2
Public Const AUTO_EVT_IOCTRL_COMMAND = EVT_DATA_INTERNAL_EQUIPMENT
Public Const AUTO_OPC_IOCTRL_COMMAND = True

Public Const AUTO_ADR_IOCTRL_STATE = "IOCTRL_STATE"
Public Const AUTO_MNEMO_IOCTRL_STATE = AUTO_MNEMO_PREFIXE & AUTO_ADR_IOCTRL_STATE
Public Const AUTO_DESC_IOCTRL_STATE = 5745
Public Const AUTO_IO_IOCTRL_STATE = TYPE_E
Public Const AUTO_TYPE_IOCTRL_STATE = DEVIO_DATA_USHORT
Public Const AUTO_INIT_IOCTRL_STATE = 0
Public Const AUTO_START_IOCTRL_STATE = 2
Public Const AUTO_EVT_IOCTRL_STATE = EVT_DATA_INTERNAL_EQUIPMENT
Public Const AUTO_OPC_IOCTRL_STATE = True

Public Const AUTO_ADR_EQPT_BEGIN_DATE = "HistoBDate"
Public Const AUTO_MNEMO_EQPT_BEGIN_DATE = AUTO_MNEMO_PREFIXE & AUTO_ADR_EQPT_BEGIN_DATE
Public Const AUTO_DESC_EQPT_BEGIN_DATE = 5747
Public Const AUTO_IO_EQPT_BEGIN_DATE = TYPE_S
Public Const AUTO_TYPE_EQPT_BEGIN_DATE = DEVIO_DATA_ULONG
Public Const AUTO_INIT_EQPT_BEGIN_DATE = 0
Public Const AUTO_START_EQPT_BEGIN_DATE = 2
Public Const AUTO_EVT_EQPT_BEGIN_DATE = EVT_DATA_INTERNAL_EQUIPMENT
Public Const AUTO_OPC_EQPT_BEGIN_DATE = True

Public Const AUTO_ADR_EQPT_END_DATE = "HistoEDate"
Public Const AUTO_MNEMO_EQPT_END_DATE = AUTO_MNEMO_PREFIXE & AUTO_ADR_EQPT_END_DATE
Public Const AUTO_DESC_EQPT_END_DATE = 5748
Public Const AUTO_IO_EQPT_END_DATE = TYPE_S
Public Const AUTO_TYPE_EQPT_END_DATE = DEVIO_DATA_ULONG
Public Const AUTO_INIT_EQPT_END_DATE = 0
Public Const AUTO_START_EQPT_END_DATE = 2
Public Const AUTO_EVT_EQPT_END_DATE = EVT_DATA_INTERNAL_EQUIPMENT
Public Const AUTO_OPC_EQPT_END_DATE = True

'OPC
Public Const OPC_POINT = "."
Public Const OPC_STATE = "_State"
Public Const OPC_BLOC = "Blocks"
Public Const OPC_VAR = "Variables"
Public Const OPC_ANA = "PhysicalVariables"
Public Const OPC_LOG = "LogicVariables"
Public Const OPC_ALARM = "AlarmVariables"
Public Const OPC_CHRONO = "TimerVariables"
Public Const OPC_COUNT = "CounterVariables"
Public Const OPC_INFINITE = "_IF"
Public Const OPC_IE = "ExchangeInterfaces"
Public Const OPC_CHANNEL = "Channels"
Public Const OPC_SERVER = "Server"
Public Const DEVIO_CLIENT_WATCHDOG = "_CLIENT_WATCHDOG"
Public Const DEVIO_CMD_LINE = "_CMD_LINE_"
Public Const DEVIO_ERROR = "_ERROR_"
Public Const DEVIO_PATH_BASE = "_PATH_BASE"
Public Const DEVIO_REDUNDANCY_IOCTRL = "_REDUNDANCY_IOCTRL_"
Public Const DEVIO_REDUNDANCY_STATE = "_REDUNDANCY_STATE_"
Public Const DEVIO_RESP_LINE = "_RESP_LINE_"
Public Const DEVIO_SERVER_WATCHDOG = "_SERVER_WATCHDOG"
Public Const DEVIO_UNKNOWN_CNX = "_UNKNOW_CNX_"
Public Const DEVIO_VERSION_DB = "_VERSION_DB"
Public Const OPC_SERVER_ITEM = 10

'======================================================
'Prototype de fct de deviodb.dll
Public Declare Function DevIODBVBCreateTabMemDonnees Lib "deviodb" (stDico As DEVIODBDICO, ByVal bPremier As Boolean) As Integer
Public Declare Function DevIODBVBCreateVarFicPseudo Lib "deviodb" (ByVal NomVar As String, _
                                                                    ByVal Equation1 As String, _
                                                                    ByVal Equation2 As String, _
                                                                    ByVal CheminPseudo As String, _
                                                                    ByVal bDeuxEquations As Boolean) As Integer
Public Declare Function DevIODBVBCreateScriptPseudo Lib "deviodb" (ByVal NomFicScript As String) As Integer

Public Declare Function DevIODBVBTRDebutProg Lib "deviodb" (stDem As DEVIODBDEMARRET) As Boolean
Public Declare Function DevIODBVBTRCreateTabFicDonnees Lib "deviodb" (stDico As DEVIODBDICO, ByVal bPremier As Boolean, ByVal Fichier As String) As Integer

Public Declare Function DevIODBVBCreateScript Lib "deviodb" (stScript As DEVIODBSCRIPT) As Integer
Public Declare Function DevIODBVBCreateInterpolation Lib "deviodb" (stInterpolation As DEVIODBINTERPOLATION) As Integer
Public Declare Function DevIODBVBCreateAbaque Lib "deviodb" (stAbaque As DEVIODBABAQUE) As Integer


'======================================================
'Prototype de fct de devioproto.dll
'======================================================
Public Declare Function DevIOProtoVBChargementDLL Lib "devioproto" (ByVal chaine1 As String) As Integer
Public Declare Function DevIOProtoVBDechargementDLL Lib "devioproto" (ByVal chaine1 As String) As Integer
Public Declare Function DevIOProtoVBValideAddress Lib "devioproto" (ByVal chaine1 As String, ByVal usType As Integer, ByVal Adresse As String) As Integer
Public Declare Function DevIOProtoVBHelp Lib "devioproto" (ByVal chaine1 As String, ByVal usType As Integer, ByVal Aide As String) As Integer
Public Declare Function DevIOProtoVBVersion Lib "devioproto" (ByVal chaine1 As String, ByVal Version As String) As Integer
Public Declare Function DevIOProtoVBLangue Lib "devioproto" (ByVal chaine1 As String, ByVal IDLangue As Integer) As Integer

'======================================================
'Prototype de fct de devioexp.dll
'======================================================
Public Declare Function DevIOEXPVBInit Lib "devioexp" (stInit As DEVIOEXPINIT) As Integer
Public Declare Function DevIOEXPVBStart Lib "devioexp" (stStart As DEVIOEXPSTART) As Integer
Public Declare Function DevIOEXPVBStop Lib "devioexp" () As Integer
Public Declare Function DevIOEXPVBRead Lib "devioexp" (stRead As DEVIOEXPREAD) As Integer
Public Declare Function DevIOEXPVBReadPeriodic Lib "devioexp" (stReadPeriodic As DEVIOEXPREADPERIODIC) As Integer
Public Declare Function DevIOEXPVBReadValeur Lib "devioexp" (stReadValeur As DEVIOEXPREADVALEUR) As Integer
Public Declare Function DevIOEXPVBWrite Lib "devioexp" (stWrite As DEVIOEXPWRITE) As Integer
Public Declare Function DevIOEXPVBConnect Lib "devioexp" (stConnect As DEVIOEXPCONNECT) As Integer
Public Declare Function DevIOEXPVBDisconnect Lib "devioexp" (stDisconnect As DEVIOEXPDISCONNECT) As Integer
Public Declare Function DevIOEXPVBFile Lib "devioexp" (stFile As DEVIOEXPFILE) As Integer
Public Declare Function DevIOEXPVBHisto Lib "devioexp" (stHisto As DEVIOEXPHISTO) As Integer
Public Declare Function DevIOEXPVBScruteMsgInfo Lib "devioexp" (ByRef stMessageInfo As DEVIOEXPMESSAGEVB) As Boolean
'Public Declare Function DevIOEXPVBScruteMsgInfo Lib "devioexp" (ByVal chaine As String) As Boolean
Public Declare Function DevIOEXPVBOemToChar Lib "devioexp" (ByVal chaine1 As String, ByVal chaine2 As String) As Boolean
Public Declare Function DevIOEXPVBStartEvent Lib "devioexp" (ByVal iFamillyEvt As Integer) As Integer
Public Declare Function DevIOEXPVBStopEvent Lib "devioexp" (ByVal iFamillyEvt As Integer) As Integer
Public Declare Function DevIOEXPVBDebutMajFiltreEntite Lib "devioexp" (ByVal bActiveFiltre As Boolean) As Integer
Public Declare Function DevIOEXPVBFinMajFiltreEntite Lib "devioexp" () As Integer
Public Declare Function DevIOEXPVBMajFiltreEntite Lib "devioexp" (ByVal chaine1 As String, ByVal iNb As Integer) As Integer
Public Declare Function DevIOEXPVBUnzip Lib "devioexp" (stUnzip As DEVIOEXPUNZIP) As Integer
Public Declare Function DevIOEXPVBZip Lib "devioexp" (stZip As DEVIOEXPZIP) As Integer
Public Declare Function DevIOEXPVBAffEvt Lib "devioexp" (ByVal iAffEvt As Integer) As Integer
Public Declare Function DevIOEXPVBReadDatation Lib "devioexp" (stReadDatation As DEVIOEXPDATATION) As Integer
Public Declare Function DevIOEXPVBWriteDatation Lib "devioexp" (stWriteDatation As DEVIOEXPDATATION) As Integer
Public Declare Sub DevIOEXPVBLibereChaine Lib "devioexp" (ChaineALiberer As String)
Public Declare Function DevIOEXPVBGetEtatActivite Lib "devioexp" (stActiviteEntite As DEVIOEXPACTIVITENTITE) As Integer
Public Declare Function DevIOEXPVBSetEtatActivite Lib "devioexp" (stActiviteEntite As DEVIOEXPACTIVITENTITE) As Integer


'======================================================
'Prototype de fct de nsecure.dll
'======================================================
Public Declare Function SecureVerifyOptionVB Lib "nsecure.dll" (ByVal szProduct As String, ByVal szOption As String, ByRef pulLimite As Long) As Integer

