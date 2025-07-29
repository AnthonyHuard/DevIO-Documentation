Attribute VB_Name = "ModDevioCommon"
Option Explicit


'declare fonctions C
Public Declare Sub Sleep Lib "kernel32" (ByVal dwMilliseconds As Long)


Public Const DEVIO_UNSIGNIFIANT_L = -1

Public Const DEVIO_MAX_CHANNEL_EQ = 8
Public Const DEVIO_MAX_INCOMING_CALL_DESTINATION = 8

Public Const CH_TCPIP_CLIENT = "-C"
Public Const CH_TCPIP_SERVER = "-S"

Public Const MODBUS_MAX_BYTES_EXTENDED_PDU = 1024

'tallles de champs
Public Const DEVIO_LEN_OBJECT_DESCRIPTION = 255
Public Const DEVIO_LEN_OBJECT_NAME = 40
Public Const DEVIO_LEN_OBJECT_PARAMETERS = 50
Public Const DEVIO_LEN_OBJECT_LONG_NAME = (3 * DEVIO_LEN_OBJECT_NAME) + 2
Public Const DEVIO_LEN_ADDRESS_EQUIPMENT = 100
Public Const DEVIO_LEN_CALL_ADDRESS = 60
Public Const DEVIO_LEN_PARAMETERS = 127
'Public Const DEVIO_LEN_ADDRESS = 25
Public Const DEVIO_LEN_ADDRESS = 100
Public Const DEVIO_LEN_ARGUMENTS = 255


Public Enum e_ID_ENTITY
    ID_ENTITE_PERE
    ID_ENTITE_CARTES
    ID_ENTITE_INTERFCANAL
    ID_ENTITE_CANAL
    ID_ENTITE_PARAMCANAL
    ID_ENTITE_INTERFEQ
    ID_ENTITE_EQ
    ID_ENTITE_BLOC
    ID_ENTITE_DONNEES_E
    ID_ENTITE_DONNEES_S
    ID_ENTITE_DONNEES_ES
    ID_ENTITE_HISTO
    ID_ENTITE_FICHIERS
    ID_ENTITE_VAR_LOG
    ID_ENTITE_VAR_CHRONO
    ID_ENTITE_VAR_COMPT
    ID_ENTITE_VAR_PHYS
    ID_ENTITE_DATATION
    ID_ENTITE_SCRIPT
    ID_ENTITE_TACHE
    ID_ENTITE_UF
    ID_ENTITE_LNK_UF
    ID_ENTITE_CONTEXTE
    ID_ENTITE_LNK_CONTEXTE
    ID_ENTITE_INTERPOLATION
    ID_ENTITE_ABAQUE
    ID_ENTITE_LNK_ABAQUE
    ID_ENTITE_LNK_BLOC
    ID_ENTITE_DONNEES
    ID_ENTITE_VAR
    ID_ENTITE_ALGORITHME
    ID_ENTITE_LNK_HISTO
    ID_ENTITE_VAR_EQ
    ID_ENTITE_UF_eq
    ID_ENTITE_VAR_ALARM
    ID_ENTITE_APPLEXT   'toujours en dernier , avant le link
    ID_ENTITE_LNK_APPLEXT
End Enum
Public Const MAX_ENTITE = ID_ENTITE_LNK_APPLEXT


Public Const DEVIO_DATA_UNSIGNED = 1

'enum des types DevIO
Public Const DEVIO_SERVER = 0
Public Const DEVIO_CHANNEL_INTERFACE = 1
Public Const DEVIO_CHANNEL_PARAMETERS = 2
Public Const DEVIO_BOARD = 3
Public Const DEVIO_CHANNEL = 4
Public Const DEVIO_EQUIPMENT_INTERFACE = 5
Public Const DEVIO_EQUIPMENT = 6
Public Const DEVIO_BLOC = 7
Public Const DEVIO_DATA_BOOL = 8
Public Const DEVIO_DATA_BYTE = 9
Public Const DEVIO_DATA_UCHAR = 10
Public Const DEVIO_DATA_CHAR = DEVIO_DATA_UCHAR + DEVIO_DATA_UNSIGNED
Public Const DEVIO_DATA_USHORT = 12
Public Const DEVIO_DATA_SHORT = DEVIO_DATA_USHORT + DEVIO_DATA_UNSIGNED
Public Const DEVIO_DATA_UINT = 14
Public Const DEVIO_DATA_INT = DEVIO_DATA_UINT + DEVIO_DATA_UNSIGNED
Public Const DEVIO_DATA_ULONG = 16
Public Const DEVIO_DATA_LONG = DEVIO_DATA_ULONG + DEVIO_DATA_UNSIGNED
Public Const DEVIO_DATA_FLOAT = 18
Public Const DEVIO_DATA_DOUBLE = 19
Public Const DEVIO_DATA_ARRAY = 20
Public Const DEVIO_DATA_STRUCTURE = 21
Public Const DEVIO_DATA_STRING = 22
Public Const DEVIO_DATA_DAY_TIME = 23
Public Const DEVIO_DATA_HISTORICAL = 24
Public Const DEVIO_DATA_HISTORICALS_RECORDS = 25
Public Const DEVIO_DATA_FILE = 26
Public Const DEVIO_DATA_PHYSICAL = 27
Public Const DEVIO_DATA_LOGICAL = 28
Public Const DEVIO_DATA_COUNTER = 29
Public Const DEVIO_DATA_CHRONOMETER = 30
Public Const DEVIO_TASK = 31
Public Const DEVIO_GROUP = 32
Public Const DEVIO_SCRIPT = 33
Public Const DEVIO_GROUP_CONTEXT = 34
Public Const DEVIO_DATA_ALARM = 35

Public Const DEVIO_CURVE_XY = 36
Public Const DEVIO_CURVE_XYZ = 37
Public Const DEVIO_LINK_HISTORICAL = 38
Public Const DEVIO_MAX_OBJECTS = 39

Public Const DEVIO_CONTEXT = DEVIO_GROUP_CONTEXT
Public Const DEVIO_INTERPOLATION = DEVIO_CURVE_XY
Public Const DEVIO_ABAQUE = DEVIO_CURVE_XYZ

Public Enum e_DEVIO_Status
    DEVIO_OK                           ' 0
    DEVIO_NO_OK                        ' 1
    
    DEVIO_BUSY                         ' 2
    DEVIO_WAIT_INIT                    ' 3
    DEVIO_ERROR_LOAD                   ' 4
    
    DEVIO_NOT_SUPPORTED                ' 5
    
    DEVIO_SYSTEM_ERROR                 ' 6
    DEVIO_ILLEGAL                      ' 7
    DEVIO_TOO_SMALL                    ' 8
    
    DEVIO_NO_DATA                      ' 9
    DEVIO_NOT_FOUND                    ' 10
    DEVIO_BAD_PARAMETERS               ' 11
    DEVIO_BAD_OBJECT                   ' 12
    DEVIO_BAD_CONFIG                   ' 13
    
    DEVIO_DISCONNECTION                ' 14
    DEVIO_CONNECTION                   ' 15
    DEVIO_MAX_ECHANGES                 ' 16
    DEVIO_TIMEOUT_SESSION              ' 17
    DEVIO_TIMEOUT_ACTIVITY             ' 18
    DEVIO_TIMEOUT_RESPONSE             ' 19
    DEVIO_TIMEOUT_BYTE                 ' 20
    DEVIO_CHECKSUM_ERROR               ' 21
    
    DEVIO_NO_BD_REFRESH                ' 22
    DEVIO_INHIBITION                   ' 23
    DEVIO_INHIBITION_ON                ' 24
    DEVIO_INHIBITION_OFF               ' 25
    
    DEVIO_ALREADY                      ' 26
    
    DEVIO_FIRST_ERROR_CNX              ' 27
    DEVIO_ERROR_OPEN                   ' 28
    DEVIO_HARDWARE_FAILURE             ' 29
    DEVIO_ACCES_DENIED                 ' 30
    DEVIO_NOT_AVAILABLE                ' 31
    DEVIO_NOT_READY                    ' 32
    DEVIO_LINE_BUSY                    ' 33
    DEVIO_VOICE_ANSWER                 ' 34
    DEVIO_NO_ANSWER                    ' 35
    DEVIO_TEMPORIZE                    ' 36
    DEVIO_NO_CARRIER                   ' 37
    DEVIO_NO_DIAL_TONE                 ' 38
    DEVIO_AUTHENTICATION_FAILURE       ' 39
    DEVIO_LAST_ERROR_CNX               ' 40
    
    DEVIO_EQUIPMENT_DISCONNECTION      ' 41
    DEVIO_EQUIPMENT_CONNECTION         ' 42
    DEVIO_PROCESS_EQUIPMENT_CONNECTION ' 43
    
    DEVIO_JUNCTION                     ' 44
    DEVIO_OVERRUN_ERROR                ' 45
    DEVIO_PARITY_ERROR                 ' 46
    DEVIO_FRAMING_ERROR                ' 47
    
    ' these status are not errors
    DEVIO_DIAL_TONE                    ' 48
    DEVIO_DIALING                      ' 49
    DEVIO_RING_INDICATION              ' 50
    DEVIO_PROCEEDING                   ' 51
    DEVIO_INCOMING_CALL                ' 52
    
    DEVIO_TASK_START                   ' 53
    DEVIO_TASK_STOP                    ' 54
    DEVIO_TASK_RUN                     ' 55
    
    DEVIO_TASK_INHIBITION_ON           ' 56
    DEVIO_TASK_INHIBITION_OFF          ' 57
    DEVIO_TRIGGER_INHIBITION_ON        ' 58
    DEVIO_TRIGGER_INHIBITION_OFF       ' 59
    
    DEVIO_GROUP_OBJECT_EXIST           ' 60
    
    DEVIO_OPERAND_INHIBITION           ' 61
    DEVIO_OPERAND_INHIBITION_ON        ' 62
    DEVIO_OPERAND_INHIBITION_OFF       ' 63
    
    DEVIO_DATA_ERROR                   ' 64
    
    DEVIO_DISCOVERY_START              ' 65
    DEVIO_DISCOVERY_STOP               ' 66
    DEVIO_IMPORT_START                 ' 67
    DEVIO_IMPORT_STOP                  ' 68
    DEVIO_DB_UPDATE_START              ' 69
    DEVIO_DB_UPDATE_STOP               ' 70
    
    DEVIO_HISTORICAL_DATA_COMPLETE     ' 71
    DEVIO_HISTORICAL_DATA_UNCOMPLETE   ' 72
    DEVIO_REALTIME_DATA_COMPLETE       ' 73
    DEVIO_REALTIME_DATA_UNCOMPLETE     ' 74
    
    ' This is an error
    DEVIO_DB_FULL                      ' 75
    
    DEVIO_MAX_STATUS
End Enum

'evenements
Public Const EVT_NEVER = 0
Public Const EVT_ALWAYS = 255
Public Const EVT_DATA_INTERNAL_EQUIPMENT = 254
Public Const EVT_DATA_NEW = 100
Public Const EVT_DATA_ALARM = 253

'caracteres
Public Const CH_PIPE = "|"
Public Const CH_SEP = CH_PIPE
Public Const CH_USCORE = "_"
Public Const CH_SPACE = " "
Public Const CH_POINT = "."
Public Const CH_2POINTS = ":"
Public Const CH_MINUS = "-"
Public Const CH_PLUS = "+"
Public Const CH_EGAL = "="
Public Const CH_COTE = "'"
Public Const CH_2COTES = """"
Public Const CH_SLASH = "/"
Public Const CH_BACKSLASH = "\"
Public Const CH_STAR = "*"
Public Const CH_SUP = ">"
Public Const CH_INF = "<"
Public Const CH_QUESTION = "?"
Public Const CH_BRAQUET_ON = "["
Public Const CH_BRAQUET_OFF = "]"
Public Const CH_BRACE_ON = "{"
Public Const CH_BRACE_OFF = "}"
Public Const CH_OPEN = "("
Public Const CH_CLOSE = ")"
Public Const CH_DEC_EQUATION = "."
Public Const CH_ARG_START = "-"
Public Const CH_SEP_TOTAL = "."

Public Const SEP_LONG_MNEMO = CH_2POINTS

Public Const CH_KEY_TV = "_KTV_"
Public Const CH_DEF_SERVER_NAME = "DEVIOSRV"

'enum des types IO
Public Const DEVIO_INPUT = 0
Public Const DEVIO_OUTPUT = 1
Public Const DEVIO_INPUT_OUTPUT = 2
Public Const DEVIO_MAX_IO_TYPE = 3

Public Const TYPE_E = DEVIO_INPUT
Public Const TYPE_S = DEVIO_OUTPUT
Public Const TYPE_ES = DEVIO_INPUT_OUTPUT
Public Const TYPE_ALL = DEVIO_MAX_IO_TYPE


Public Enum e_TIME_ZONE
    TZ_GMT
    TZ_LOCAL
    TZ_MAX
End Enum


'mots cles equation sur les donnees
'Public Const DEF_DATA_VALUE_EQUATION = CH_EGAL & CH_SPACE & VALUE_DATA
'Public Const DEF_LOG_VALUE_EQUATION = CH_EGAL & CH_SPACE & VALUE_LOG
'Public Const DEF_NUM_VALUE_EQUATION = CH_EGAL & CH_SPACE & VALUE_NUM
Public Const WORD_EQUATION_DATA = "this_data"
Public Const WORD_EQUATION_LOG = "LOG_VALUE"
Public Const WORD_EQUATION_ANA = "NUM_VALUE"


'extensions de fichiers
Public Const EXT_MDB = ".mdb"
Public Const EXT_TMP = ".tmp"
Public Const EXT_INI = ".ini"
Public Const EXT_DEBUG = ".debug"
Public Const EXT_PSD = ".psd"
Public Const EXT_ALL = ".*"


Public Function EquationDataTranscription(szEquation As String, iType As Integer, bWrite As Boolean) As String
Dim iIndex As Integer
Dim szWords() As String
Dim iWords As Integer
Dim iPosition As Integer
Dim szKeyWord As String

    'init
    iWords = 0
    iPosition = 1
    EquationDataTranscription = ""
    
    If szEquation <> "" Then
        If iType = DEVIO_DATA_BOOL Then
            szKeyWord = WORD_EQUATION_LOG
        Else
            szKeyWord = WORD_EQUATION_ANA
        End If
        
        If bWrite = True Then
            For iIndex = 1 To Len(szEquation) - Len(WORD_EQUATION_DATA) + 1
                If Mid(szEquation, iIndex, Len(WORD_EQUATION_DATA)) = WORD_EQUATION_DATA Then
                    ReDim Preserve szWords(iWords)
                    szWords(iWords) = Mid(szEquation, iPosition, iIndex - iPosition)
                    iPosition = iIndex + Len(WORD_EQUATION_DATA)
                    iWords = iWords + 1
                End If
            Next iIndex
            
            'recup du dernier mot
            ReDim Preserve szWords(iWords)
            szWords(iWords) = Mid(szEquation, iPosition)
            
            'si le dernier mot est vide, c'est que le dernier mot etait un mot cle
            'If szWords(iWords) = "" Then
            '    szWords(iWords) = szKeyWord
            'End If
            
            iWords = iWords + 1
            
            'le 1er mot: c'est au moins "= " (donc pas de mot cle)
            EquationDataTranscription = szWords(0)
            For iIndex = 1 To iWords - 1
                EquationDataTranscription = EquationDataTranscription & szKeyWord & szWords(iIndex)
            Next iIndex
            
        Else
            For iIndex = 1 To Len(szEquation) - Len(szKeyWord) + 1
                If Mid(szEquation, iIndex, Len(szKeyWord)) = szKeyWord Then
                    ReDim Preserve szWords(iWords)
                    szWords(iWords) = Mid(szEquation, iPosition, iIndex - iPosition)
                    iPosition = iIndex + Len(szKeyWord)
                    iWords = iWords + 1
                End If
            Next iIndex
            
            'recup du dernier mot
            ReDim Preserve szWords(iWords)
            szWords(iWords) = Mid(szEquation, iPosition)
            iWords = iWords + 1

            'le 1er mot: c'est au moins "= " (donc pas de mot cle)
            EquationDataTranscription = szWords(0)
            For iIndex = 1 To iWords - 1
                EquationDataTranscription = EquationDataTranscription & WORD_EQUATION_DATA & szWords(iIndex)
            Next iIndex
            
        End If
    Else
        EquationDataTranscription = ""
    End If
    
End Function

Public Function CheckDecimalText(szText As String, Optional bEmptyOK As Boolean = False) As Boolean
Dim szDecimalSeparator As String
    
    CheckDecimalText = True
    szDecimalSeparator = GetDecimalSeparator
    
    If bEmptyOK = False Then
        If szText = "" Then
            CheckDecimalText = False
        End If
    End If
    
    If szText = CH_MINUS Or szText = szDecimalSeparator _
    Or szText = CH_MINUS & szDecimalSeparator Then
        CheckDecimalText = False
    End If

End Function

Public Function CheckSpace(szText As String, Optional szChar As String = CH_SPACE) As Boolean
Dim iIndex As Integer

    'init
    CheckSpace = True
    
    If szText <> "" Then
        For iIndex = 1 To Len(szText)
            If Mid(szText, iIndex, 1) = szChar Then
                CheckSpace = False
                'sortie
                Exit For
            End If
        Next iIndex
    End If

End Function


