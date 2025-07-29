Attribute VB_Name = "ModuleTraceView"
Option Explicit


Public Declare Sub Sleep Lib "kernel32.dll" (ByVal dwMilliseconds As Long)


Public Enum FORM_TYPE
    FORM_SERVER
    FORM_CNX
    FORM_RD
    FORM_IE
    FORM_CHANNEL
    FORM_MAX
End Enum

Public frmTrace(FORM_MAX - 1) As New FormTrace


Public Const DEF_SERVER_NAME = "DEVIOSRV"

Public Const PREFIX_FILE_SERVER = "DevioLog"
Public Const PREFIX_FILE_CNX = "DevioLogCNX"
Public Const PREFIX_FILE_RD = "DevioLogRD"
Public Const PREFIX_FILE_IE = DEF_SERVER_NAME
Public Const PREFIX_FILE_CHANNEL = DEF_SERVER_NAME
Public Const SUFFIX_FILE_SERVER = ""
Public Const SUFFIX_FILE_CNX = ""
Public Const SUFFIX_FILE_RD = ""
Public Const SUFFIX_FILE_IE = "_log*"
Public Const SUFFIX_FILE_CHANNEL = "_log*"
Public Const EXT_FILE_SERVER = ".txt"
Public Const EXT_FILE_CNX = ".log"
Public Const EXT_FILE_RD = ".log"
Public Const EXT_FILE_IE = ".txt"
Public Const EXT_FILE_CHANNEL = ".log"


Public gbUnload As Boolean
Public giActiveChannel As Integer

Public Type TRACE_VIEW_CONTEXT
    iActiveForm As String
    szDevio As String
    iHost As Integer
    szPathFileView As String
    szPathSelect As String
    szDBPath As String
    szDBProject As String
    szHostSelect As String
    iChannel As Integer
    bInitNextSearch As Boolean
    
    szYear As String
    szMonth As String
    szDay As String
    szHour As String
    szMinute As String
    szDuration As String
    
    szTimeChannel As String
End Type
Public gContext As TRACE_VIEW_CONTEXT

Public Type TRACE_VIEW_HOST
    szHost As String
    szDB As String
End Type

Public Type TRACE_VIEW_IE
    iID As Integer
    szIE As String
End Type

Public Type TRACE_VIEW_CHANNEL
    szChannel As String
    szFilePrefix As String
    szFileType As String
    vSelStart As Variant
    vSelLength As Variant
End Type
Public gChannel() As TRACE_VIEW_CHANNEL


Public Enum PANEL_FILE
    PANEL_FILE_FIRST
    PANEL_FILE_TYPE
    PANEL_FILE_NAME
End Enum

Public Type TRACE_VIEW_SEARCH
    szSearch As String
    bCasse As Boolean
    bWord As Boolean
End Type
Public gSearch As TRACE_VIEW_SEARCH


Public Function CheckUnicActiveForm()

    'attention: quand il n'y a qu'une feuille affichee, les evenement activate/deactivate de celle-ci ne sont pas appeles
    If frmTrace(FORM_SERVER).Visible = False And frmTrace(FORM_CNX).Visible = False And frmTrace(FORM_RD).Visible = False And frmTrace(FORM_IE).Visible = False And frmTrace(FORM_CHANNEL).Visible = False Then
        gContext.iActiveForm = FORM_MAX
    ElseIf frmTrace(FORM_SERVER).Visible = True And frmTrace(FORM_CNX).Visible = False And frmTrace(FORM_RD).Visible = False And frmTrace(FORM_IE).Visible = False And frmTrace(FORM_CHANNEL).Visible = False Then
        gContext.iActiveForm = FORM_SERVER
    ElseIf frmTrace(FORM_SERVER).Visible = False And frmTrace(FORM_CNX).Visible = True And frmTrace(FORM_RD).Visible = False And frmTrace(FORM_IE).Visible = False And frmTrace(FORM_CHANNEL).Visible = False Then
        gContext.iActiveForm = FORM_CNX
    ElseIf frmTrace(FORM_SERVER).Visible = False And frmTrace(FORM_CNX).Visible = False And frmTrace(FORM_RD).Visible = True And frmTrace(FORM_IE).Visible = False And frmTrace(FORM_CHANNEL).Visible = False Then
        gContext.iActiveForm = FORM_RD
    ElseIf frmTrace(FORM_SERVER).Visible = False And frmTrace(FORM_CNX).Visible = False And frmTrace(FORM_RD).Visible = False And frmTrace(FORM_IE).Visible = True And frmTrace(FORM_CHANNEL).Visible = False Then
        gContext.iActiveForm = FORM_IE
    ElseIf frmTrace(FORM_SERVER).Visible = False And frmTrace(FORM_CNX).Visible = False And frmTrace(FORM_RD).Visible = False And frmTrace(FORM_IE).Visible = False And frmTrace(FORM_CHANNEL).Visible = True Then
        gContext.iActiveForm = FORM_CHANNEL
    End If

End Function
