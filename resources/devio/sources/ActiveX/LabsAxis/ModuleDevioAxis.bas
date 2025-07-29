Attribute VB_Name = "ModuleDevioAxis"
Option Explicit


'CONSTANTES '''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''

'langue par défaut
Public Const DEF_LANGUAGE = UK_LANGUAGE


'n° camera (serveur video)
Public Const COMBO_NO_CAMERA = 0
Public Const MAX_CAMERA_NUMBER = 4

'parametres d'acces
Public Const COMBO_NO_ACCESS = 0
Public Const IDX_VIEWER = 1
Public Const IDX_OPERATOR = 2
Public Const IDX_ADMINISTRATOR = 3
Public Const AP_VIEWER = "Viewer"
Public Const AP_OPERATOR = "Operator"
Public Const AP_ADMINISTRATOR = "Administrator"
Public Const MAX_ACCESS_PARAMETER = AP_ADMINISTRATOR

'arguments
Public Const ARG_CAMERA = "-CAMERA"
Public Const ARG_ACCESS = "-ACCESS"

'formats
Public Const IDX_BOOL = 0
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
Public Const IDX_STRING = 12

'tailles maxi


'VARIABLES ''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''
'Public G_szModel As String


'STRUCTURES '''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''


'FONCTIONS ''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''

