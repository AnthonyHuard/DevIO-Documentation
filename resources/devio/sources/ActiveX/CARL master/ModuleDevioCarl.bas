Attribute VB_Name = "ModuleDevioCarl"
Option Explicit


'CONSTANTES '''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''

'langue par défaut
Public Const DEF_LANGUAGE = FR_LANGUAGE


'mesures
Public Const MEASURE_VALUE = "R"
Public Const MEASURE_VARIATION = "D"
Public Const NO_CORRECTION_AND_NO_LINK = "00"
Public Const NO_CORRECTION_AND_LINK = "01"
Public Const CORRECTION_AND_NO_LINK = "10"
Public Const CORRECTION_AND_LINK = "11"

'complement mnemo
Public Const DEF_MNEMO_ALARM = "ALARME_"
Public Const DEF_MNEMO_MEASURE = "MESURE_"

'parametres = mesure en valeur ou variation (1 caractere) + caractere separateur
Public Const POS_LINK_CORRECTION = 3

'famille par defaut
Public Const DEF_DATA_FAMILY = 1

'tailles maxi
Public Const LEN_POINT = 20
Public Const LEN_MATRICULE = 20
Public Const LEN_CODE_ALARM = 20
Public Const LEN_FILES_PATH = DEVIO_LEN_ADDRESS_EQUIPMENT + DEVIO_LEN_PARAMETERS


'VARIABLES ''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''



'FONCTIONS ''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''

Public Function CheckMnemoCarl(szMnemo As String) As String
'remplacement de tous les caractères non alphanum ou underscore par des underscore
Dim c As String
Dim iIndex As Integer
Dim szReturn As String

    'init
    szReturn = ""
    
    For iIndex = 1 To Len(szMnemo)
        c = Mid(szMnemo, iIndex, 1)
        
        If c = "â" Or c = "ä" Or c = "à" Then
            c = "a"
        ElseIf c = "ê" Or c = "ë" Or c = "é" Or c = "è" Then
            c = "e"
        ElseIf c = "î" Or c = "ï" Then
            c = "i"
        ElseIf c = "ô" Or c = "ö" Then
            c = "o"
        ElseIf c = "û" Or c = "ü" Or c = "ù" Then
            c = "u"
        ElseIf c = "Â" Or c = "Ä" Then
            c = "A"
        ElseIf c = "Ê" Or c = "Ë" Then
            c = "E"
        ElseIf c = "Î" Or c = "Ï" Then
            c = "I"
        ElseIf c = "Ô" Or c = "Ö" Then
            c = "O"
        ElseIf c = "Û" Or c = "Ü" Then
            c = "U"
        ElseIf c < "0" Or (c > "9" And c < "A") Or (c > "Z" And c < "a") Or c > "z" Then
            c = CH_USCORE
        End If
        
        szReturn = szReturn & c

    Next iIndex
    
    CheckMnemoCarl = szReturn
    
End Function
