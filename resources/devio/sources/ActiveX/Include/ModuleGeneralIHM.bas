Attribute VB_Name = "ModuleGeneralIHM"
Option Explicit


Public Const MAX_PATH = 260

Public Const EXECUTION_ARG = "-Embedding"
Public Const TITLE_DEBUG = "DEBUG "

Public Const DEVIO_UNSIGNIFIANT = -1

Public Const SINGLE_WRITE_PARAMETER = "-SINGLEWRITE"

Public Const MAX_CHANNEL_EQUIPMENT = DEVIO_MAX_CHANNEL_EQ
Public Const MAX_CALL_IE = DEVIO_MAX_INCOMING_CALL_DESTINATION

'CONSTANTES DEVIO '''''''''''''''''''''''''''''''''''''''''''''''''''''''''''



Public Const DEVIO_LEN_PERIODE = 6
Public Const DEVIO_LEN_DELTA = 10
Public Const DEVIO_LEN_ELEMENT = 4

Public Const DEVIO_LEN_INACTIVITY = 6
Public Const DEVIO_LEN_TIMEOUT = 6
Public Const DEVIO_LEN_RETRIES = 3
Public Const DEVIO_LEN_RESPONSE = 6

Public Const LEN_UNLIMITED = 0
Public Const LEN_PATH = 255
Public Const LEN_INACTIVITY = DEVIO_LEN_INACTIVITY
Public Const LEN_TIMEOUT = DEVIO_LEN_TIMEOUT
Public Const LEN_RETRIES = DEVIO_LEN_RETRIES
Public Const LEN_RESPONSE = DEVIO_LEN_RESPONSE
Public Const LEN_PREFIX = 5



'Classes
'Public Const DEVIO_FAMILY_NEVER = EVT_NEVER
'Public Const DEVIO_FAMILY_ALWAYS = EVT_ALWAYS

'champ adresse vide
Public Const DEVIO_NO_ADDRESS = "?"
'Element simple
Public Const SIMPLE_ELEMENT = 1
'separateur de noms longs
Public Const CH_SEP_LONG_MNEMO = ":"
'fichier verif eq
Public Const FILE_VERIFEQ = "\VerifEq.exe"
Public Const FILE_FICETAT = "\FicEtat.tmp"
Public Const MAX_LOOP_VERIFEQ = 10
Public Const EQUATION_OK = "0"

Public Const ID_EQUATION_I = 1
Public Const ID_EQUATION_O = 2



'CARACTERES ''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''


Public Const CH_ALL_FILE = "*.*"


'FORMATS '''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''
Public Const FORMAT_BOOL = "BOOL"
Public Const FORMAT_BYTE = "BYTE"
Public Const FORMAT_CHAR = "CHAR"
Public Const FORMAT_UCHAR = "UCHAR"
Public Const FORMAT_SHORT = "SHORT"
Public Const FORMAT_USHORT = "USHORT"
Public Const FORMAT_INT = "INT"
Public Const FORMAT_UINT = "UINT"
Public Const FORMAT_LONG = "LONG"
Public Const FORMAT_ULONG = "ULONG"
Public Const FORMAT_FLOAT = "FLOAT"
Public Const FORMAT_DOUBLE = "DOUBLE"
Public Const FORMAT_STRING = "STRING"

'CHEMINS, REPERTOIRES
'Public Const CH_MODEL_FILTER = "(*.mod)|*.mod"
Public Const CH_REP_BIN = "\Bin"
Public Const CH_REP_DATA = "\Data"
Public Const CH_REP_DATA_MODELS = "\Models"
Public Const CH_REP_MODELS = "\Data\Models"
Public Const CH_EXT_MODELS = ".mod"








'VARIABLES '''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''

'tabulations
Public G_iTab As Integer
'langage
Public G_bLanguageLoaded As Boolean
Public G_szLanguage As String
'arret
Public G_bEnd As Boolean
'selection de repertoire
Public G_szFolderChoose
'autorisation de modifier les adresses des donnees et blocs dans les historiques
Public G_bAddressDataBlockHistoryModify
'debug
Public GbDebug As Boolean
'separateur decimal
Public G_iAsciiDecimalSeparator As Integer

'structures de travail
Public sCommonWork As S_IHM_COMMON
Public sAdvanceWork As S_IHM_ADVANCE
Public sChannelWork As S_IHM_CHANNEL
Public sEquipmentWork As S_IHM_EQUIPMENT
Public sBlocWork As S_IHM_BLOC
Public sDataWork As S_IHM_DATA
Public sHistoryWork As S_IHM_HISTORY
Public sFileWork As S_IHM_FILE
Public sTimeWork As S_IHM_DATE

'BD du projet
Public G_dbProject As Database

'base de donnees
Public Type S_DB_ACTIVEX
    dbActiveX As Database
    bConnect As Boolean
End Type
Public sDBActiveX As S_DB_ACTIVEX



'mots cle d'arguments
Public Type S_ARG_LINE
    szKeyWord As String
    szArg As String
End Type

'arguments commun aux activeX
Public Const ARG_USER = "-USER"
Public Const ARG_PWD = "-PWD"
Public Const ARG_ALARMS = "-ALARMS"


''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''
'FONCTIONS '''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''



'indice non selection dans combo
'Public Const COMBO_NO_SELECTION = -1
Public Const COMBO_NO_BLOC = 0

'valeur initiale nulle
Public Const INIT_NULL_VALUE = "0"

'Public Const CH_DECIMAL_POINT = ","

''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''


Public Function CheckMnemo(szMnemo As String) As Boolean
Dim iIndex As Integer
Dim c As String

    'init
    CheckMnemo = True
    
    If szMnemo = "" Then
        CheckMnemo = False
    Else
        For iIndex = 1 To Len(szMnemo)
            c = Mid(szMnemo, iIndex, 1)
            If ((c >= "A") And (c <= "Z")) Or ((c >= "a") And (c <= "z")) _
            Or ((c >= "0") And (c <= "9")) Or (c = "_") Then
                'ok
            Else
                CheckMnemo = False
                Exit For
            End If
        Next iIndex
    End If

End Function

Public Function LoadTabIndex(iTabulation As Integer, Optional bFirstValue As Boolean) As Integer
'incremente les numeros de tabulations

    If bFirstValue = True Then
        'initialise la tabulation
        iTabulation = 0
    End If
    
    'renvoi la valeur
    LoadTabIndex = iTabulation
    
    'incremente la valeur
    iTabulation = iTabulation + 1
    
End Function

Public Function TabIndex(byTab As Byte) As Byte
'incremente les numeros de tabulations

    'renvoi la valeur
    TabIndex = byTab
    
    'incremente la valeur
    byTab = byTab + 1
    
End Function

Public Function LoadComboIO(ComboIO As ComboBox, Optional iTypeIO As Integer = DEVIO_MAX_IO_TYPE) As Integer

    LoadComboIO = COMBO_NO_SELECTION
    
    ComboIO.Clear
    ComboIO.AddItem DllLoadResString(90), DEVIO_INPUT
    ComboIO.AddItem DllLoadResString(91), DEVIO_OUTPUT
    ComboIO.AddItem DllLoadResString(92), DEVIO_INPUT_OUTPUT

    If iTypeIO = DEVIO_INPUT Or iTypeIO = DEVIO_OUTPUT Or iTypeIO = DEVIO_INPUT_OUTPUT Then
        LoadComboIO = iTypeIO
    End If
    
End Function

Public Function DBConnectActiveX(szDBFile As String) As Boolean

    'init
    DBConnectActiveX = True
    
    'si deja connecte
    If sDBActiveX.bConnect = True Then
        DBConnectActiveX = True
        GoTo EndDBConnectActiveX
    Else
        On Error GoTo ErrorDBConnectActiveX
        'ouverture BDD dont le fichier peut etre en read only
        Set sDBActiveX.dbActiveX = OpenDatabase(szDBFile, True, True)
        On Error GoTo 0
        
        GoTo EndDBConnectActiveX
    End If

ErrorDBConnectActiveX:
    DBConnectActiveX = False
    MsgBox DllLoadResString(1250) & Chr(13) & szDBFile, vbOKOnly + vbCritical, "OpenDatabase"

EndDBConnectActiveX:

End Function

Public Function EquationEnabledIn(iTypeIO As Integer, TextEq As TextBox, OptionEq As OptionButton) As Boolean

    Select Case iTypeIO
    Case TYPE_ES
        TextEq.Enabled = True
        OptionEq.Visible = True
        
        OptionEq.Value = True
        
    Case TYPE_E
        TextEq.Enabled = True
        OptionEq.Value = True
        
    Case TYPE_S
        TextEq.Enabled = False
        TextEq.Text = ""
        
    Case Else
        TextEq.Enabled = False
        TextEq.Text = ""
        
    End Select
    
    EquationEnabledIn = TextEq.Enabled

End Function

Public Function EquationEnabledOut(iTypeIO As Integer, TextEq As TextBox, OptionEq As OptionButton) As Boolean

    Select Case iTypeIO
    Case TYPE_ES
        TextEq.Enabled = True
        OptionEq.Visible = True
        
    Case TYPE_E
        TextEq.Enabled = False
        TextEq.Text = ""
        
    Case TYPE_S
        TextEq.Enabled = True
        OptionEq.Value = True
        
    Case Else
        TextEq.Enabled = False
        TextEq.Text = ""
        
    End Select
    
    EquationEnabledOut = TextEq.Enabled
    
End Function

