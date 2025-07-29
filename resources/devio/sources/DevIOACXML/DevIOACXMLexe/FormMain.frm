VERSION 5.00
Object = "{F9043C88-F6F2-101A-A3C9-08002B2F49FB}#1.2#0"; "COMDLG32.OCX"
Begin VB.Form FormMain 
   BorderStyle     =   1  'Fixed Single
   Caption         =   ".Module d'auto-configuration DevI/O"
   ClientHeight    =   9855
   ClientLeft      =   45
   ClientTop       =   345
   ClientWidth     =   7215
   Icon            =   "FormMain.frx":0000
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   ScaleHeight     =   9855
   ScaleWidth      =   7215
   StartUpPosition =   2  'CenterScreen
   Tag             =   "1000"
   Begin VB.CheckBox CheckTZ 
      Caption         =   ".Lecture automatique des programmes horaires lors de l'auto-configuration"
      Enabled         =   0   'False
      Height          =   255
      Left            =   480
      TabIndex        =   39
      Tag             =   "1079"
      Top             =   6240
      Value           =   1  'Checked
      Width           =   6255
   End
   Begin VB.ComboBox ComboConvert 
      Height          =   315
      Left            =   2880
      Style           =   2  'Dropdown List
      TabIndex        =   36
      Top             =   6960
      Width           =   1095
   End
   Begin VB.CheckBox CheckTransformAC 
      Caption         =   ".Transformation du résultat de découverte"
      Height          =   195
      Left            =   480
      TabIndex        =   35
      Tag             =   "1018"
      Top             =   6600
      Width           =   3492
   End
   Begin VB.CommandButton CommandAuto 
      Caption         =   ".Découvrir"
      Enabled         =   0   'False
      Height          =   375
      Left            =   5520
      TabIndex        =   28
      Tag             =   "1020"
      Top             =   6720
      Width           =   1215
   End
   Begin VB.CheckBox CheckConvert 
      Caption         =   ".Conversion dans un format"
      Height          =   195
      Left            =   480
      TabIndex        =   27
      Tag             =   "1019"
      Top             =   6960
      Width           =   2295
   End
   Begin VB.CommandButton CommandConvert 
      Caption         =   "..."
      Enabled         =   0   'False
      Height          =   255
      Left            =   4200
      TabIndex        =   26
      Top             =   6960
      Width           =   495
   End
   Begin VB.Frame FrameAction 
      Caption         =   " .Opérations supplémentaires disponibles "
      Height          =   1815
      Left            =   240
      TabIndex        =   22
      Tag             =   "1021"
      Top             =   7440
      Width           =   6735
      Begin VB.OptionButton OptionWrite 
         Caption         =   ".Ecriture des programmes horaires"
         Height          =   195
         Left            =   240
         TabIndex        =   38
         Tag             =   "1073"
         Top             =   1440
         Width           =   4095
      End
      Begin VB.OptionButton OptionRead 
         Caption         =   ".Lecture des programmes horaires"
         Height          =   195
         Left            =   240
         TabIndex        =   37
         Tag             =   "1072"
         Top             =   1080
         Width           =   4095
      End
      Begin VB.CommandButton CommandDel 
         Caption         =   ".Opération..."
         Enabled         =   0   'False
         Height          =   375
         Left            =   5280
         TabIndex        =   25
         Tag             =   "1024"
         Top             =   1200
         Width           =   1215
      End
      Begin VB.OptionButton OptionConf 
         Caption         =   ".Auto-configuration à partir d'un fichier"
         Height          =   255
         Left            =   240
         TabIndex        =   24
         Tag             =   "1023"
         Top             =   720
         Width           =   4095
      End
      Begin VB.OptionButton OptionDel 
         Caption         =   ".Suppression d'un équipement de la base"
         Height          =   255
         Left            =   240
         TabIndex        =   23
         Tag             =   "1022"
         Top             =   360
         Width           =   4095
      End
   End
   Begin VB.Frame FramePath 
      Caption         =   ".Paramètres actuels de localisation"
      Height          =   2535
      Left            =   240
      TabIndex        =   16
      Tag             =   "1003"
      Top             =   240
      Width           =   6735
      Begin VB.Label LabelDefXML 
         Alignment       =   1  'Right Justify
         Caption         =   ".( paramètre par défaut )"
         Height          =   255
         Left            =   4560
         TabIndex        =   32
         Tag             =   "1007"
         Top             =   1800
         Visible         =   0   'False
         Width           =   1815
      End
      Begin VB.Label LabelDefModel 
         Alignment       =   1  'Right Justify
         Caption         =   ".( paramètre par défaut )"
         Height          =   255
         Left            =   4560
         TabIndex        =   31
         Tag             =   "1007"
         Top             =   1080
         Visible         =   0   'False
         Width           =   1815
      End
      Begin VB.Label LabelXML 
         BorderStyle     =   1  'Fixed Single
         Caption         =   "LabelXML"
         Height          =   285
         Left            =   480
         TabIndex        =   30
         Top             =   2040
         Width           =   6015
      End
      Begin VB.Label Label10 
         Caption         =   ".Répertoires d'échange des fichiers XML : "
         Height          =   255
         Left            =   240
         TabIndex        =   29
         Tag             =   "1006"
         Top             =   1800
         Width           =   6255
      End
      Begin VB.Label Label9 
         Caption         =   ".Base de données DevI/O : "
         Height          =   255
         Left            =   240
         TabIndex        =   20
         Tag             =   "1004"
         Top             =   360
         Width           =   6255
      End
      Begin VB.Label Label8 
         Caption         =   ".Base des équipements modèles"
         Height          =   255
         Left            =   240
         TabIndex        =   19
         Tag             =   "1005"
         Top             =   1080
         Width           =   6255
      End
      Begin VB.Label LabelDb 
         BorderStyle     =   1  'Fixed Single
         Caption         =   "LabelDb"
         Height          =   285
         Left            =   480
         TabIndex        =   18
         Top             =   600
         Width           =   6015
      End
      Begin VB.Label LabelModel 
         BorderStyle     =   1  'Fixed Single
         Caption         =   "LabelModel"
         Height          =   285
         Left            =   480
         TabIndex        =   17
         Top             =   1320
         Width           =   6015
      End
   End
   Begin VB.Frame FrameAuto 
      Caption         =   ".Auto-découverte / import"
      Height          =   3255
      Left            =   240
      TabIndex        =   1
      Tag             =   "1008"
      Top             =   2880
      Width           =   6735
      Begin VB.ComboBox ComboKind 
         Height          =   315
         Left            =   1440
         Style           =   2  'Dropdown List
         TabIndex        =   40
         Top             =   2280
         Width           =   1455
      End
      Begin VB.CheckBox CheckFile 
         Caption         =   ".Horodatage du nom des fichiers d'échanges"
         Height          =   375
         Left            =   3480
         TabIndex        =   21
         Tag             =   "1017"
         Top             =   2760
         Value           =   1  'Checked
         Width           =   3015
      End
      Begin VB.ComboBox ComboTool 
         Height          =   315
         Left            =   1440
         Style           =   2  'Dropdown List
         TabIndex        =   14
         Top             =   2760
         Width           =   1455
      End
      Begin VB.TextBox TextEquipment 
         Height          =   285
         Left            =   1440
         TabIndex        =   7
         Top             =   360
         Width           =   5055
      End
      Begin VB.TextBox TextUser 
         Height          =   285
         Left            =   1440
         TabIndex        =   6
         Top             =   1320
         Width           =   1815
      End
      Begin VB.TextBox TextPassWord 
         Height          =   285
         Left            =   4680
         TabIndex        =   5
         Top             =   1320
         Width           =   1815
      End
      Begin VB.TextBox TextAddress 
         Height          =   285
         Left            =   1440
         TabIndex        =   4
         Top             =   1800
         Width           =   5055
      End
      Begin VB.TextBox TextCall 
         Height          =   285
         Left            =   4320
         TabIndex        =   3
         Top             =   2280
         Width           =   2175
      End
      Begin VB.ComboBox ComboModel 
         Height          =   315
         Left            =   1440
         Sorted          =   -1  'True
         Style           =   2  'Dropdown List
         TabIndex        =   2
         Top             =   840
         Width           =   5055
      End
      Begin VB.Label Label12 
         Caption         =   ".Type :"
         Height          =   255
         Left            =   240
         TabIndex        =   34
         Tag             =   "1014"
         Top             =   2280
         Width           =   495
      End
      Begin VB.Label Label7 
         Caption         =   ".Outil : "
         Height          =   255
         Left            =   240
         TabIndex        =   15
         Tag             =   "1016"
         Top             =   2760
         Width           =   735
      End
      Begin VB.Label Label1 
         Caption         =   ".Equipement : "
         Height          =   255
         Left            =   240
         TabIndex        =   13
         Tag             =   "1009"
         Top             =   360
         Width           =   1095
      End
      Begin VB.Label Label2 
         Caption         =   ".Modèle : "
         Height          =   255
         Left            =   240
         TabIndex        =   12
         Tag             =   "1010"
         Top             =   840
         Width           =   1095
      End
      Begin VB.Label Label3 
         Caption         =   ".Login : "
         Height          =   255
         Left            =   240
         TabIndex        =   11
         Tag             =   "1011"
         Top             =   1320
         Width           =   1095
      End
      Begin VB.Label Label4 
         Alignment       =   1  'Right Justify
         Caption         =   ".Mot de passe : "
         Height          =   255
         Left            =   3480
         TabIndex        =   10
         Tag             =   "1012"
         Top             =   1320
         Width           =   1095
      End
      Begin VB.Label Label5 
         Caption         =   ".Identification : "
         Height          =   255
         Left            =   240
         TabIndex        =   9
         Tag             =   "1013"
         ToolTipText     =   "Adresse DevI/O"
         Top             =   1800
         Width           =   1095
      End
      Begin VB.Label LabelCall 
         Alignment       =   1  'Right Justify
         Caption         =   ".Adresse : "
         Height          =   255
         Left            =   3120
         TabIndex        =   8
         Tag             =   "1026"
         ToolTipText     =   "Addresse d'appel DevI/O"
         Top             =   2280
         Width           =   1095
      End
   End
   Begin VB.Timer TimerAuto 
      Enabled         =   0   'False
      Interval        =   1000
      Left            =   0
      Top             =   0
   End
   Begin VB.CommandButton CommandQuit 
      Caption         =   ".Quitter"
      Height          =   375
      Left            =   5520
      TabIndex        =   0
      Tag             =   "1025"
      Top             =   9360
      Width           =   1215
   End
   Begin MSComDlg.CommonDialog cdSelect 
      Left            =   1200
      Top             =   0
      _ExtentX        =   847
      _ExtentY        =   847
      _Version        =   393216
   End
   Begin VB.Timer TimerWork 
      Enabled         =   0   'False
      Interval        =   1000
      Left            =   600
      Top             =   0
   End
   Begin VB.Label Label11 
      Caption         =   "Mot de passe : "
      Height          =   255
      Left            =   3720
      TabIndex        =   33
      Top             =   5640
      Width           =   1095
   End
End
Attribute VB_Name = "FormMain"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Private Declare Sub Sleep Lib "kernel32" (ByVal dwMilliseconds As Long)

Const PATH_MODELS = "-PATH_MODELS"
Const PATH_XML = "-PATH_XML"
Const ARG_NO_TIMEZONE = "-NO_TZ"

Const FILE_DB_ARG = "ServerStartArg.txt"

Const PATH_REG_KEY_ARG = "SOFTWARE\TECHNILOG\DevIOParameters\DEVIOSRV\Arguments"
Const PATH_REG_KEY_DB = "SOFTWARE\TECHNILOG\DevIOParameters\DEVIOSRV\PATH_BASE"

Const DEF_XML_END_PATH = "_XML"

Const DEVIO_LEN_OBJECT_NAME = 40
Const DEVIO_LEN_ADDRESS_EQUIPMENT = 100
Const LEN_USER = 16
Const LEN_PWD = 16
Const LEN_CALL = 50

Const NULL_CALL_ADDRESS = "null"

Const FILE_LIST_EQUIPMENT = "\DevIOAutoXMLEquipment.txt"

Const ERROR_CHECK_RESPONSE = -1

Const FILE_ORDER_READ = 3
Const FILE_ORDER_WRITE = 2

Dim bLanguageLoaded As Boolean

Dim szPathModels As String
Dim szPathXML As String
Dim szFileListModel As String
Dim szFileAuto As String
Dim szFileRequest As String
Dim szFileResponse As String
Dim szInput As String
Dim szPathSelect As String

Dim iTimerWork As Integer

Enum TIMER_WORK
    TIMER_AUTO
    TIMER_UPDATE
    TIMER_DELETE
    TIMER_READ
    TIMER_WRITE
End Enum


Private Sub ComboConvert_click()

    If Me.ComboConvert.ListIndex = convertid_no Then
        Me.CheckConvert.Value = Unchecked
        Me.CommandConvert.Enabled = False
    Else
        Me.CommandConvert.Enabled = True
    End If
    
End Sub

Private Sub ComboKind_Click()
    
    Select Case Me.ComboKind.ListIndex
    Case kindid_pstn
        Me.TextCall.Visible = True
        Me.TextCall.Enabled = True
        Me.LabelCall.Caption = DllLoadResString(1015)
        Me.LabelCall.Visible = True
        Me.LabelCall.Enabled = True
        
    Case kindid_tcpip
        Me.TextCall.Visible = True
        Me.TextCall.Enabled = True
        Me.LabelCall.Caption = DllLoadResString(1026)
        Me.LabelCall.Visible = True
        Me.LabelCall.Enabled = True
        
    Case kindid_null
        Me.TextCall.Visible = False
        Me.TextCall.Enabled = False
        Me.LabelCall.Caption = ""
        Me.LabelCall.Visible = False
        Me.LabelCall.Enabled = False
        Me.TextCall.Text = ""
        
    Case Else
        Me.TextCall.Visible = False
        Me.TextCall.Enabled = False
        Me.LabelCall.Caption = ""
        Me.LabelCall.Visible = False
        Me.LabelCall.Enabled = False
        Me.TextCall.Text = ""
        
    End Select
    
    If Me.TextCall.Text = NULL_CALL_ADDRESS And Me.ComboKind.ListIndex <> kindid_null Then
        Me.TextCall.Text = ""
    End If
    
End Sub

Private Sub ComboTool_Click()

    If Me.ComboTool.ListIndex = toolid_discovery Then
        Me.CommandAuto.Caption = DllLoadResString(1020)
    Else
        Me.CommandAuto.Caption = DllLoadResString(1030)
    End If
    
End Sub

Private Sub CommandQuit_Click()
    Unload Me
End Sub

Private Sub CommandDel_Click()
Dim iIndex As Integer
Dim bDelete As Boolean
Dim szLine As String
Dim iResult As Integer
Dim bContinu As Boolean

    If Me.OptionDel.Value = True Then
        If szInput = "" Then
            szInput = Me.TextEquipment.Text
        End If
        szInput = InputBox(DllLoadResString(1031), DllLoadResString(1032), szInput)
        
        If szInput <> "" Then
            If (CheckMnemo(szInput) = True) Then
                bDelete = True
                
                If Me.ComboModel.ListCount > 0 Then
                    For iIndex = 0 To Me.ComboModel.ListCount - 1
                        If szInput = Me.ComboModel.List(iIndex) Then
                            bDelete = False
                            Exit For
                        End If
                    Next iIndex
                End If
                
                If bDelete = True Then
                    szFileAuto = "\" & DateTimeFileName & "_" & szInput
                    szFileRequest = szPathXML & FOLDER_DELETE & FOLDER_REQUEST & szFileAuto
                    szFileResponse = szPathXML & FOLDER_DELETE & FOLDER_RESPONSE & szFileAuto & EXT_XML
                
                    'contenu du fichier
                    szLine = _
                            DEL_XML_L01_1 & Chr(10) & _
                            DEL_XML_L02_1 & Chr(10) & _
                            DEL_XML_L03_1 & szInput & DEL_XML_L03_2 & Chr(10) & _
                            DEL_XML_L04_1 & Chr(10) & _
                            DEL_XML_L05_1 & Chr(10)
                    
                    If (WriteFileRequest(szFileRequest & EXT_XML, szLine) = True) Then
                        Call ManageFreeze(False)
                        iTimerWork = TIMER_DELETE
                        Me.TimerWork.Enabled = True
                    End If
                
                Else
                    Call MsgBox(DllLoadResString(1033), vbExclamation, Me.Caption)
                End If
            Else
                Call MsgBox(DllLoadResString(1034), vbExclamation, Me.Caption)
            End If
        End If
        
    ElseIf Me.OptionRead.Value = True Then
        If szInput = "" Then
            szInput = Me.TextEquipment.Text
        End If
        szInput = InputBox(DllLoadResString(1074), DllLoadResString(1075), szInput)
        
        If szInput <> "" Then
            If (CheckMnemo(szInput) = True) Then
                szFileAuto = "\" & DateTimeFileName & "_" & szInput
                szFileRequest = szPathXML & FOLDER_TIMEZONE & FOLDER_REQUEST & szFileAuto
                szFileResponse = szPathXML & FOLDER_TIMEZONE & FOLDER_RESPONSE & szFileAuto & EXT_XML
            
                'contenu du fichier
                szLine = _
                        READ_XML_L01_1 & Chr(10) & _
                        READ_XML_L02_1 & Chr(10) & _
                        READ_XML_L03_1 & szInput & READ_XML_L03_2 & Chr(10) & _
                        READ_XML_L04_1 & Chr(10)
                    
                If (WriteFileRequest(szFileRequest & EXT_XML, szLine) = True) Then
                    Call ManageFreeze(False)
                    iTimerWork = TIMER_READ
                    Me.TimerWork.Enabled = True
                End If
            Else
                Call MsgBox(DllLoadResString(1034), vbExclamation, Me.Caption)
            End If
        End If
        
    
    ElseIf Me.OptionWrite.Value = True Then
        Me.cdSelect.Flags = cdlOFNFileMustExist
        Me.cdSelect.DialogTitle = DllLoadResString(1080)
        Me.cdSelect.DefaultExt = "*" & EXT_XML
        Me.cdSelect.Filter = DllLoadResString(1036) & " (*" & EXT_XML & ")|*" & EXT_XML
        If szPathSelect = "" Then
            Me.cdSelect.InitDir = szPathXML & FOLDER_TIMEZONE & FOLDER_RESPONSE
        Else
            Me.cdSelect.InitDir = szPathSelect
        End If
        Me.cdSelect.FileName = ""
        Me.cdSelect.ShowOpen

        If Me.cdSelect.FileName <> "" Then
            szPathSelect = Mid(Me.cdSelect.FileName, 1, Len(Me.cdSelect.FileName) - Len(Me.cdSelect.FileTitle) - 1)
            iResult = CheckResultResponse(Me.cdSelect.FileName, KEY_FILEORDER, RESULT_FILEIO)
            
            Select Case iResult
            Case ERROR_CHECK_RESPONSE
                Call MsgBox(DllLoadResString(1037), vbError, Me.Caption)
            Case FILE_ORDER_WRITE
                iResult = CheckResultResponse(Me.cdSelect.FileName, KEY_FILEORDER, RESULT_FILESTATUS)
                
                Select Case iResult
                Case ERROR_CHECK_RESPONSE
                    Call MsgBox(DllLoadResString(1037), vbError, Me.Caption)
                Case 0
                    szFileAuto = "\" & Mid(Me.cdSelect.FileTitle, 1, Len(Me.cdSelect.FileTitle) - Len(EXT_XML))
                    szFileRequest = szPathXML & FOLDER_TIMEZONE & FOLDER_REQUEST & szFileAuto
                    szFileResponse = szPathXML & FOLDER_TIMEZONE & FOLDER_RESPONSE & szFileAuto & EXT_XML
                
                    If szFileResponse <> Me.cdSelect.FileName Then
                        If (fsoFileExists(szFileRequest & EXT_END) = True) Then
                            If (fsoDeleteFile(szFileRequest & EXT_END) = True) Then
                                bContinu = True
                            Else
                                Call MsgBox(DllLoadResString(1047), vbError, Me.Caption)
                            End If
                        Else
                            bContinu = True
                        End If
                        
                        If bContinu = True Then
                            If (fsoCopyFile(Me.cdSelect.FileName, szFileRequest & EXT_XML) = True) Then
                                Call ManageFreeze(False)
                                iTimerWork = TIMER_WRITE
                                Me.TimerWork.Enabled = True
                            Else
                                Call MsgBox(DllLoadResString(1038), vbError, Me.Caption)
                            End If
                        End If
                    Else
                        Call MsgBox(DllLoadResString(1039), vbExclamation, Me.Caption)
                    End If
                    
                Case Else
                    Call MsgBox(DllLoadResString(1082) & iResult & Chr(13), vbExclamation, Me.Caption)
                End Select
            
            Case Else
                Call MsgBox(DllLoadResString(1081) & iResult & Chr(13), vbExclamation, Me.Caption)
            End Select
        End If
        
    ElseIf Me.OptionConf.Value = True Then
        Me.cdSelect.Flags = cdlOFNFileMustExist
        Me.cdSelect.DialogTitle = DllLoadResString(1035)
        Me.cdSelect.DefaultExt = "*" & EXT_XML
        Me.cdSelect.Filter = DllLoadResString(1036) & " (*" & EXT_XML & ")|*" & EXT_XML
        If szPathSelect = "" Then
            Me.cdSelect.InitDir = szPathXML & FOLDER_DISCOVERY & FOLDER_RESPONSE
        Else
            Me.cdSelect.InitDir = szPathSelect
        End If
        Me.cdSelect.FileName = ""
        Me.cdSelect.ShowOpen

        If Me.cdSelect.FileName <> "" Then
            szPathSelect = Mid(Me.cdSelect.FileName, 1, Len(Me.cdSelect.FileName) - Len(Me.cdSelect.FileTitle) - 1)
            iResult = CheckResultResponse(Me.cdSelect.FileName, KEY_UPDATE, RESULT_DISCOVERY)
            
            Select Case iResult
            Case ERROR_CHECK_RESPONSE
                Call MsgBox(DllLoadResString(1037), vbError, Me.Caption)
            Case 0
                szFileAuto = "\" & Mid(Me.cdSelect.FileTitle, 1, Len(Me.cdSelect.FileTitle) - Len(EXT_XML))
                szFileRequest = szPathXML & FOLDER_UPDATE & FOLDER_REQUEST & szFileAuto
                szFileResponse = szPathXML & FOLDER_UPDATE & FOLDER_RESPONSE & szFileAuto & EXT_XML
                
                If szFileResponse <> Me.cdSelect.FileName Then
                    If (fsoFileExists(szFileRequest & EXT_END) = True) Then
                        If (fsoDeleteFile(szFileRequest & EXT_END) = True) Then
                            bContinu = True
                        Else
                            Call MsgBox(DllLoadResString(1047), vbError, Me.Caption)
                        End If
                    Else
                        bContinu = True
                    End If
                        
                    If bContinu = True Then
                        If (fsoCopyFile(Me.cdSelect.FileName, szFileRequest & EXT_XML) = True) Then
                            Call ManageFreeze(False)
                            iTimerWork = TIMER_UPDATE
                            Me.TimerWork.Enabled = True
                        Else
                            Call MsgBox(DllLoadResString(1038), vbError, Me.Caption)
                        End If
                    End If
                Else
                    Call MsgBox(DllLoadResString(1039), vbExclamation, Me.Caption)
                End If
                
            Case Else
                Call MsgBox(DllLoadResString(1040) & iResult & Chr(13), vbExclamation, Me.Caption)
            End Select
        End If
        
    Else
        Call MsgBox(DllLoadResString(1041), vbExclamation, Me.Caption)
    End If
    
End Sub

Private Sub CommandConvert_Click()
Dim szPcVue As String
Dim iResult As Integer

    Select Case Me.ComboConvert.ListIndex
    Case convertid_no
        Call MsgBox(DllLoadResString(1071), vbExclamation, Me.Caption)
    Case convertid_pcvue
        Me.cdSelect.Flags = cdlOFNFileMustExist
        Me.cdSelect.DialogTitle = DllLoadResString(1043)
        Me.cdSelect.DefaultExt = "*" & EXT_XML
        Me.cdSelect.Filter = DllLoadResString(1036) & " (*" & EXT_XML & ")|*" & EXT_XML
        If szPathSelect = "" Then
            Me.cdSelect.InitDir = szPathXML & FOLDER_UPDATE & FOLDER_RESPONSE
        Else
            Me.cdSelect.InitDir = szPathSelect
        End If
        Me.cdSelect.FileName = ""
        Me.cdSelect.ShowOpen
        
        If Me.cdSelect.FileName <> "" Then
            szPathSelect = Mid(Me.cdSelect.FileName, 1, Len(Me.cdSelect.FileName) - Len(Me.cdSelect.FileTitle) - 1)
            szPcVue = szPathXML & FOLDER_PCVUE & "\" & Me.cdSelect.FileTitle
            
            If szPcVue <> Me.cdSelect.FileName Then
                iResult = CheckResultResponse(Me.cdSelect.FileName, KEY_UPDATE, RESULT_DISCOVERY)
                
                Select Case iResult
                Case ERROR_CHECK_RESPONSE
                    Call MsgBox(DllLoadResString(1037), vbError, Me.Caption)
                Case 0
                    Call ConvertPcVue(Me.cdSelect.FileName, szPcVue)
                Case Else
                    Call MsgBox(DllLoadResString(1044) & iResult & Chr(13), vbExclamation, Me.Caption)
                End Select
                
            Else
                Call MsgBox(DllLoadResString(1039), vbExclamation, Me.Caption)
            End If
            
        End If
        
    Case Else
        Call MsgBox(DllLoadResString(1070) & Chr(13) & Me.ComboConvert.Text, vbExclamation, Me.Caption)
    End Select
    
End Sub

Private Sub CommandAuto_Click()
Dim szLine As String
Dim szPin As String
Dim bContinu As Boolean
Dim szKind As String
    
    If Me.TextEquipment.Text <> "" And Me.ComboModel.Text <> "" And Me.TextAddress.Text <> "" Then
        If (Me.TextCall.Visible = False Or (Me.TextCall.Visible = True And Me.TextCall.Text <> "")) Then
            If (CheckMnemo(Me.TextEquipment.Text) = True) Then
                If Me.CheckFile.Value = Checked Then
                    szFileAuto = "\" & DateTimeFileName & "_" & Me.TextEquipment.Text
                Else
                    szFileAuto = "\" & Me.TextEquipment.Text
                End If
                
                'construction chaine d'identification
                szPin = PIN1
                If Me.TextUser.Text <> "" Then
                    szPin = szPin & " " & Me.TextUser.Text
                End If
                
                szPin = szPin & PIN2 & " "
                If Me.TextPassWord.Text <> "" Then
                    szPin = szPin & Me.TextPassWord.Text
                End If
                
                If Me.ComboKind.ListIndex = kindid_pstn Then
                    szKind = KIND_PSTN
                ElseIf Me.ComboKind.ListIndex = kindid_tcpip Then
                    szKind = KIND_TCPIP
                Else
                    szKind = KIND_NULL
                End If
    
                'contenu du fichier
                If Me.ComboTool.ListIndex = toolid_discovery Then
                    szFileRequest = szPathXML & FOLDER_DISCOVERY & FOLDER_REQUEST & szFileAuto
                    szFileResponse = szPathXML & FOLDER_DISCOVERY & FOLDER_RESPONSE & szFileAuto & EXT_XML
                    
                    szLine = _
                            DIS_XML_L01_1 & Chr(10) & _
                            DIS_XML_L02_1 & Chr(10) & _
                            DIS_XML_L03_1 & Me.TextEquipment.Text & DIS_XML_L03_2 & szPin & DIS_XML_L03_3 & Me.ComboModel.Text & DIS_XML_L03_4 & Chr(10) & _
                            DIS_XML_L04_1 & Me.TextAddress.Text & DIS_XML_L04_2 & Chr(10) & _
                            DIS_XML_L05_1 & Chr(10) & _
                            DIS_XML_L06_1 & Chr(10) & _
                            DIS_XML_L07_1 & Me.TextCall.Text & DIS_XML_L07_2 & szKind & DIS_XML_L07_3 & Chr(10) & _
                            DIS_XML_L08_1 & Chr(10) & _
                            DIS_XML_L09_1 & Chr(10) & _
                            DIS_XML_L10_1 & Chr(10) & _
                            DIS_XML_L11_1 & Chr(10) & _
                            DIS_XML_L12_1 & Chr(10) & _
                            DIS_XML_L13_1 & Chr(10)
                    
                Else
                    szFileRequest = szPathXML & FOLDER_IMPORT & FOLDER_REQUEST & szFileAuto
                    szFileResponse = szPathXML & FOLDER_IMPORT & FOLDER_RESPONSE & szFileAuto & EXT_XML
                    
                    ' selection d'un fichier de conf
                    Me.cdSelect.Flags = cdlOFNFileMustExist
                    Me.cdSelect.DialogTitle = DllLoadResString(1045)
                    Me.cdSelect.DefaultExt = "*.*"
                    Me.cdSelect.Filter = DllLoadResString(1046) & " (*.*)|*.*"
                    If szPathSelect = "" Then
                        Me.cdSelect.InitDir = App.Path
                    Else
                        Me.cdSelect.InitDir = szPathSelect
                    End If
                    Me.cdSelect.FileName = ""
                    Me.cdSelect.ShowOpen
                    
                    If Me.cdSelect.FileName <> "" Then
                        szPathSelect = Mid(Me.cdSelect.FileName, 1, Len(Me.cdSelect.FileName) - Len(Me.cdSelect.FileTitle) - 1)
                        
                        szLine = _
                                IMP_XML_L01_1 & Chr(10) & _
                                IMP_XML_L02_1 & Chr(10) & _
                                IMP_XML_L03_1 & Me.TextEquipment.Text & IMP_XML_L03_2 & szPin & IMP_XML_L03_3 & Me.ComboModel.Text & IMP_XML_L03_4 & Chr(10) & _
                                IMP_XML_L04_1 & Me.TextAddress.Text & IMP_XML_L04_2 & Chr(10) & _
                                IMP_XML_L05_1 & Chr(10) & _
                                IMP_XML_L06_1 & Chr(10) & _
                                IMP_XML_L07_1 & Me.TextCall.Text & IMP_XML_L07_2 & szKind & IMP_XML_L07_3 & Chr(10) & _
                                IMP_XML_L08_1 & Chr(10) & _
                                IMP_XML_L09_1 & Chr(10) & _
                                IMP_XML_L10_1 & Me.ComboTool.Text & IMP_XML_L10_2 & Me.cdSelect.FileName & IMP_XML_L10_3 & Chr(10) & _
                                IMP_XML_L11_1 & Chr(10) & _
                                IMP_XML_L12_1 & Chr(10) & _
                                IMP_XML_L13_1 & Chr(10)
                    Else
                        szLine = ""
                    End If
                End If
                
                If szLine <> "" Then
                    If (WriteFileRequest(szFileRequest & EXT_XML, szLine) = True) Then
                        If Me.CheckFile.Value = Unchecked Then
                            If (fsoFileExists(szFileRequest & EXT_END) = True) Then
                                If (fsoDeleteFile(szFileRequest & EXT_END) = True) Then
                                    bContinu = True
                                Else
                                    Call MsgBox(DllLoadResString(1047), vbError, Me.Caption)
                                End If
                            Else
                                bContinu = True
                            End If
                        Else
                            bContinu = True
                        End If
                    End If
                    
                    If bContinu = True Then
                        Call ManageFreeze(False)
                        Me.TimerAuto.Enabled = True
                    End If
                    
                End If
            Else
                Call MsgBox(DllLoadResString(1034), vbExclamation, Me.Caption)
            End If
        Else
            Call MsgBox(DllLoadResString(1048), vbExclamation, Me.Caption)
        End If
    Else
        Call MsgBox(DllLoadResString(1049), vbExclamation, Me.Caption)
    End If
    
End Sub

Private Sub Form_Load()
Dim iTab As Integer
Dim szArguments As String
Dim szPathBase As String
Dim szServerStartArg As String
Dim szLanguage As String

    'init
    szFileListModel = App.Path & FILE_LIST_EQUIPMENT
    szInput = ""
    szPathSelect = ""
    
    'tabulations
    iTab = 0
    Me.TextEquipment.TabIndex = IncrementTabulation(iTab)
    Me.ComboModel.TabIndex = IncrementTabulation(iTab)
    Me.TextUser.TabIndex = IncrementTabulation(iTab)
    Me.TextPassWord.TabIndex = IncrementTabulation(iTab)
    Me.TextAddress.TabIndex = IncrementTabulation(iTab)
    Me.ComboKind.TabIndex = IncrementTabulation(iTab)
    Me.TextCall.TabIndex = IncrementTabulation(iTab)
    Me.ComboTool.TabIndex = IncrementTabulation(iTab)
    Me.CheckFile.TabIndex = IncrementTabulation(iTab)
    Me.CheckConvert.TabIndex = IncrementTabulation(iTab)
    Me.CommandAuto.TabIndex = IncrementTabulation(iTab)
    Me.ComboConvert.TabIndex = IncrementTabulation(iTab)
    Me.CommandConvert.TabIndex = IncrementTabulation(iTab)
    Me.OptionDel.TabIndex = IncrementTabulation(iTab)
    Me.OptionConf.TabIndex = IncrementTabulation(iTab)
    Me.OptionRead.TabIndex = IncrementTabulation(iTab)
    Me.OptionWrite.TabIndex = IncrementTabulation(iTab)
    Me.CommandDel.TabIndex = IncrementTabulation(iTab)
    Me.CommandQuit.TabIndex = IncrementTabulation(iTab)
    
    'clear
    Me.TextEquipment.Text = ""
    Me.ComboModel.Clear
    Me.TextUser.Text = ""
    Me.TextPassWord.Text = ""
    Me.TextAddress.Text = ""
    Me.TextCall.Text = ""

    'langue
    bLanguageLoaded = LoadLanguage(App.Path, szLanguage)
    If bLanguageLoaded = False Then
        If szLanguage = "" Then
            Call MsgBox(DllLoadResString(1001) & Chr(13) & DllLoadResString(1002) & DEF_LANGUAGE, vbExclamation, App.EXEName)
        Else
            Call MsgBox(DllLoadResString(1001) & " : " & """" & szLanguage & """" & Chr(13) & DllLoadResString(1002) & DEF_LANGUAGE, vbExclamation, App.EXEName)
        End If
    End If

    Call DllLoadResStrings(Me)
    
    'auto conf ou import
    Me.ComboTool.Clear
    Call Me.ComboTool.AddItem(DllLoadResString(1042), toolid_discovery)
    Call Me.ComboTool.AddItem(TOOL_SOFTOOLS, toolid_softools)
    Call Me.ComboTool.AddItem(TOOL_PCTEXT, toolid_pctext)
    Call Me.ComboTool.AddItem(TOOL_PERAXML, toolid_peraxml)
    Call Me.ComboTool.AddItem(TOOL_VT, toolid_vt)
    Call Me.ComboTool.AddItem(TOOL_SMS_SOFREL, toolid_sms_sofrel)
    Call Me.ComboTool.AddItem(TOOL_TBOX, toolid_tbox)
    Me.ComboTool.ListIndex = toolid_discovery

    'type comm
    Me.ComboKind.Clear
    Call Me.ComboKind.AddItem(DllLoadResString(1027), kindid_pstn)
    Call Me.ComboKind.AddItem(DllLoadResString(1028), kindid_tcpip)
    Call Me.ComboKind.AddItem(DllLoadResString(1029), kindid_null)
    Me.ComboKind.ListIndex = kindid_pstn
    
    'conversion
    Me.ComboConvert.Clear
    Call Me.ComboConvert.AddItem(CONVERT_NO, convertid_no)
    Call Me.ComboConvert.AddItem(CONVERT_PCVUE, convertid_pcvue)
    Me.ComboConvert.ListIndex = convertid_no
    
    'tailles
    Me.TextEquipment.MaxLength = DEVIO_LEN_OBJECT_NAME
    Me.TextUser.MaxLength = LEN_USER
    Me.TextPassWord.MaxLength = LEN_PWD
    Me.TextAddress.MaxLength = DEVIO_LEN_ADDRESS_EQUIPMENT
    Me.TextCall.MaxLength = LEN_CALL

    'recherche des chemins XML
    Call RegistryRead(HKEY_LOCAL_MACHINE, PATH_REG_KEY_DB, szPathBase)
    
    If szPathBase <> "" Then
        szServerStartArg = ReadServerStartArg(szPathBase, FILE_DB_ARG)
    
        Call RegistryRead(HKEY_LOCAL_MACHINE, PATH_REG_KEY_ARG, szArguments)
        
        szPathModels = GetArgXML(szServerStartArg, PATH_MODELS)
        If szPathModels = "" Then
            szPathModels = GetArgXML(szArguments, PATH_MODELS)
            If szPathModels = "" Then
                szPathModels = szPathBase
                Me.LabelDefModel.Visible = True
            End If
        End If
        
        szPathXML = GetArgXML(szServerStartArg, PATH_XML)
        If szPathXML = "" Then
            szPathXML = GetArgXML(szArguments, PATH_XML)
            If szPathXML = "" Then
                szPathXML = szPathBase & DEF_XML_END_PATH
                Me.LabelDefXML.Visible = True
            End If
        End If
            
        If InStr(1, szArguments, ARG_NO_TIMEZONE, vbTextCompare) <> 0 Then
            Me.CheckTZ.Value = Unchecked
        Else
            If InStr(1, szServerStartArg, ARG_NO_TIMEZONE, vbTextCompare) <> 0 Then
                Me.CheckTZ.Value = Unchecked
            End If
        End If
    End If
    
    Me.LabelModel.Caption = szPathModels
    Me.LabelDb.Caption = szPathBase
    Me.LabelXML.Caption = szPathXML
    
    If szPathModels = "" Or szPathXML = "" Then
        Call MsgBox(DllLoadResString(1050), vbExclamation, Me.Caption)
    Else
        Me.CommandDel.Enabled = True
        
        'rapatriement des modeles
        Call fsoDeleteFile(szFileListModel)
        If (DevIOAutoXMLModelsVB(szPathModels, szFileListModel) = 0) Then
            Call LoadComboModel(szFileListModel)
            
            Me.CommandAuto.Enabled = True
        Else
            Call MsgBox(DllLoadResString(1051), vbExclamation, Me.Caption)
        End If
    End If
    
End Sub

Private Sub Form_Unload(Cancel As Integer)
Dim iQuestion As Integer

    If Me.TimerAuto.Enabled = True Or Me.TimerWork.Enabled = True Then
        'arret dans un 1er temps
        Cancel = True
        
        iQuestion = MsgBox(DllLoadResString(1052) & Chr(13) & DllLoadResString(1053), vbQuestion + vbYesNo, Me.Caption)
        If iQuestion = vbYes Then
            If Me.TimerAuto.Enabled = True Then
                Me.TimerAuto.Enabled = False
            End If
            If Me.TimerWork.Enabled = True Then
                Me.TimerWork.Enabled = False
            End If
            Me.MousePointer = vbDefault
            Call ManageFreeze(True)
        End If
    End If
    
    If Cancel = False Then
        Call fsoDeleteFile(szFileListModel)
        
        'langue
        Call FreeDllLanguage(G_hLoadedLanguage)
        bLanguageLoaded = False
        G_szCurrentLanguage = ""
    End If
    
End Sub

Private Sub LoadComboModel(szFile As String)
Dim szLine As String
Dim iCount As Integer
    
    On Error GoTo ErrorOpenFile
    Open szFile For Input Shared As #1
    On Error GoTo 0
    
    While (True)
        On Error GoTo CloseFile
        Line Input #1, szLine
        On Error GoTo 0
        
        If Len(szLine) > 0 Then
            Me.ComboModel.AddItem szLine
        End If
    Wend
    
CloseFile:
    Close #1
    GoTo EndFunction

ErrorOpenFile:
    
EndFunction:


End Sub

Private Function GetArgXML(szString As String, szSearch As String) As String
Dim vPosition As Variant
Dim szArg As String
Dim szCharEnd As String
Dim iIndex As Integer
Dim lposition As Long

    vPosition = InStr(1, szString, szSearch, vbTextCompare)
    
    If (vPosition > 0) And (vPosition < Len(szString)) Then
        szArg = Mid(szString, vPosition + Len(szSearch) + 1)
        
        
        If Left(szArg, 1) = """" Then
            szCharEnd = """"
        Else
            szCharEnd = " "
        End If
        
        For iIndex = 2 To Len(szArg)
            If Mid(szArg, iIndex, 1) = szCharEnd Then
                GetArgXML = Mid(szArg, 2, iIndex - 2)
                Exit For
            End If
        Next iIndex
        
    End If
    

End Function

Private Function ReadServerStartArg(szPath As String, szFileName As String) As String
Dim szFile As String
Dim szLine As String

    szFile = szPath & "\" & szFileName
    
    On Error GoTo ErrorOpenFile
    Open szFile For Input Shared As #1
    On Error GoTo 0
    
    On Error GoTo CloseFile
    Line Input #1, szLine
    On Error GoTo 0
    
    ReadServerStartArg = szLine
    
CloseFile:
    Close #1
    GoTo EndFunction
    
ErrorOpenFile:
    Call MsgBox(DllLoadResString(1054) & Chr(13) & szFile, vbCritical, Me.Caption)
    
EndFunction:
    

End Function

Private Function DateTimeFileName() As String
Dim dateFile As Date
Dim timeFile As Date

    dateFile = Date
    timeFile = Time
    
    DateTimeFileName = ResizeDateField(CStr(Year(dateFile)), 4) & ResizeDateField(CStr(Month(dateFile))) & ResizeDateField(CStr(Day(dateFile))) & ResizeDateField(CStr(Hour(timeFile))) & ResizeDateField(CStr(Minute(timeFile))) & ResizeDateField(CStr(Second(timeFile)))

End Function

Private Function WriteFileRequest(szFile As String, szLine As String) As Boolean
Dim szPin As String
    
    WriteFileRequest = True
    
    On Error GoTo ErrorOpenFile
    Open szFile For Output Shared As #1
    On Error GoTo 0

    Print #1, szLine
    Close #1
    GoTo EndFunction
    
ErrorOpenFile:
    Call MsgBox(DllLoadResString(1055) & Chr(13) & szFile, vbExclamation, Me.Caption)
    WriteFileRequest = False
    
EndFunction:


End Function

Private Function CheckResultResponse(szFile As String, szKey As String, szSearch As String) As Integer
Dim szLine As String
Dim vPosition As Variant
Dim iIndex As Long
Dim bOneLine As Boolean

    CheckResultResponse = ERROR_CHECK_RESPONSE
    
    On Error GoTo ErrorOpenFile
    Open szFile For Input Shared As #1
    On Error GoTo 0
    
    'recup de la 3eme ligne
    On Error GoTo CloseFile
    bOneLine = True
    Line Input #1, szLine '<XML
    If InStr(1, szLine, Chr(10)) = 0 Then
        Line Input #1, szLine
        bOneLine = False
    End If
    On Error GoTo 0
    
    If szLine <> "" Then
        vPosition = InStr(1, szLine, szKey, vbTextCompare)
        If vPosition > 0 And (vPosition < Len(szLine)) Then
            szLine = Mid(szLine, vPosition)

            vPosition = InStr(1, szLine, szSearch, vbTextCompare)
            If (vPosition > 0) And (vPosition <= Len(szLine)) Then
                szLine = Mid(szLine, vPosition + Len(szSearch) + 1)
                
                For iIndex = 1 To Len(szLine)
                    If Mid(szLine, iIndex, 1) = """" Then
                        If IsNumeric(Mid(szLine, 1, iIndex - 1)) = True Then
                            CheckResultResponse = CInt(Mid(szLine, 1, iIndex - 1))
                        End If
                        Exit For
                    End If
                Next iIndex
            End If

            If CheckResultResponse = 0 And szKey = KEY_UPDATE Then
                If Not bOneLine Then
                    Line Input #1, szLine
                End If

                CheckResultResponse = ERROR_CHECK_RESPONSE
                vPosition = InStr(1, szLine, szSearch, vbTextCompare)
                If (vPosition > 0) And (vPosition <= Len(szLine)) Then
                    szLine = Mid(szLine, vPosition + Len(szSearch) + 1)
                    
                    For iIndex = 1 To Len(szLine)
                        If Mid(szLine, iIndex, 1) = """" Then
                            If IsNumeric(Mid(szLine, 1, iIndex - 1)) = True Then
                                CheckResultResponse = CInt(Mid(szLine, 1, iIndex - 1))
                            End If
                            Exit For
                        End If
                    Next iIndex
                End If
            End If
        End If
    End If
        
    
CloseFile:
    Close #1
    GoTo EndFunction
    
ErrorOpenFile:
    Call MsgBox(DllLoadResString(1054) & Chr(13) & szFile, vbCritical, Me.Caption)
    
EndFunction:
    

End Function

Private Function TransformAC(szSource As String, szDesti As String, szExtension As String, szModel As String) As Boolean
Dim szCommand As String
Dim szTransform As String
Dim iErrorShell
Dim nbLoop As Integer

    TransformAC = False
    szTransform = szPathXML & FOLDER_XSLT & "\" & szModel & EXT_XSL
    szCommand = """" & App.Path & "\msxsl" & """" & " " & """" & szSource & """" & " " & """" & szTransform & """" & CMD_OUTFILE & """" & szDesti & EXT_TMP & """"

    On Error GoTo ErrorShell
    iErrorShell = Shell(szCommand, vbHide)
    If (iErrorShell <> 0) Then
        On Error GoTo 0
        nbLoop = 0
        While (nbLoop < 10 And fsoMoveFile(szDesti & EXT_TMP, szDesti & szExtension) = False)
            Sleep (200)
            nbLoop = nbLoop + 1
        Wend
        If nbLoop = 10 Then
            GoTo ErrorShell
        Else
            TransformAC = True
        End If
    Else
        GoTo ErrorShell
    End If

    GoTo EndFunction
    
ErrorShell:
    Call MsgBox(DllLoadResString(1056), vbError, Me.Caption)
    On Error GoTo 0

EndFunction:

End Function

Private Function ConvertPcVue(szSource As String, szPcVue As String)
Dim szCommand As String

    Call fsoCreateFolder(szPathXML & FOLDER_PCVUE)
    szCommand = """" & App.Path & "\msxsl" & """" & " " & """" & szSource & """" & " " & """" & App.Path & CMD_PCVUE & """" & CMD_OUTFILE & """" & szPcVue & """"
    
    On Error GoTo ErrorShell
    If (Shell(szCommand, vbNormalFocus) <> 0) Then
        On Error GoTo 0
        Call MsgBox(DllLoadResString(1057) & Me.ComboConvert.Text & Chr(13) & szPcVue, vbInformation, Me.Caption)
    Else
        GoTo ErrorShell
    End If
    
    GoTo EndFunction
    
ErrorShell:
    Call MsgBox(DllLoadResString(1058) & Me.ComboConvert.Text, vbError, Me.Caption)
    On Error GoTo 0

EndFunction:


End Function

Private Sub TimerAuto_Timer()
Dim iResult As Integer
Dim iQuestion As Integer
Dim bContinu As Boolean
Dim bNoTransform As Boolean

    iQuestion = vbNo
    
    'verif de la presence du fichier de reponse
    If (fsoFileExists(szFileRequest & EXT_END) = True) Then
        Me.TimerAuto.Enabled = False
        
        iResult = CheckResultResponse(szFileResponse, KEY_UPDATE, RESULT_DISCOVERY)
        
        Me.MousePointer = vbDefault
        
        Select Case iResult
        Case ERROR_CHECK_RESPONSE
            Call MsgBox(DllLoadResString(1059), vbError, Me.Caption)
        Case 0
            iQuestion = MsgBox(DllLoadResString(1060) & Chr(13) & DllLoadResString(1061), vbQuestion + vbYesNo, Me.Caption)
            
            If iQuestion = vbYes Then
                szFileRequest = szPathXML & FOLDER_UPDATE & FOLDER_REQUEST & szFileAuto
                If Me.CheckFile.Value = Unchecked Then
                    If (fsoFileExists(szFileRequest & EXT_END) = True) Then
                        If (fsoDeleteFile(szFileRequest & EXT_END) = True) Then
                            bContinu = True
                        Else
                            Call MsgBox(DllLoadResString(1047), vbError, Me.Caption)
                        End If
                    Else
                        bContinu = True
                    End If
                Else
                    bContinu = True
                End If
                
                If bContinu = True Then
                    If Me.CheckTransformAC.Value = Checked Then
                        bNoTransform = False
                    Else
                        bNoTransform = True
                    End If
                    If bNoTransform = False Then
                        If TransformAC(szFileResponse, szFileRequest, EXT_XML, Me.ComboModel.Text) Then
                            szFileResponse = szPathXML & FOLDER_UPDATE & FOLDER_RESPONSE & szFileAuto & EXT_XML
                            Me.MousePointer = vbHourglass
                            iTimerWork = TIMER_UPDATE
                            Me.TimerWork.Enabled = True
                        Else
                            bNoTransform = True
                        End If
                    End If

                    If bNoTransform = True Then
                        If (fsoCopyFile(szFileResponse, szFileRequest & EXT_TMP) = True) Then
                            If (fsoMoveFile(szFileRequest & EXT_TMP, szFileRequest & EXT_XML) = True) Then
                                szFileResponse = szPathXML & FOLDER_UPDATE & FOLDER_RESPONSE & szFileAuto & EXT_XML
                                Me.MousePointer = vbHourglass
                                iTimerWork = TIMER_UPDATE
                                Me.TimerWork.Enabled = True
                            Else
                                Call MsgBox(DllLoadResString(1062), vbError, Me.Caption)
                                iQuestion = vbNo
                            End If
                        Else
                            Call MsgBox(DllLoadResString(1062), vbError, Me.Caption)
                            iQuestion = vbNo
                        End If
                    End If
                Else
                    iQuestion = vbNo
                End If
            End If
            
        Case Else
            Call MsgBox(DllLoadResString(1063) & iResult & Chr(13), vbExclamation, Me.Caption)
            iQuestion = vbNo
        End Select
        
        If iQuestion = vbNo Then
            Call ManageFreeze(True)
        End If
        
    End If
    
End Sub

Private Sub TimerWork_Timer()
Dim iResult As Integer
Dim szCommand As String
Dim szPcVue As String

    'verif de la presence du fichier de reponse
    If (fsoFileExists(szFileRequest & EXT_END) = True) Then
        Me.TimerWork.Enabled = False
        
        Select Case iTimerWork
        Case TIMER_UPDATE
            iResult = CheckResultResponse(szFileResponse, KEY_UPDATE, RESULT_DISCOVERY)
            Me.MousePointer = vbDefault
            
            Select Case iResult
            Case ERROR_CHECK_RESPONSE
                Call MsgBox(DllLoadResString(1064), vbError, Me.Caption)
            
            Case 0
                Call MsgBox(DllLoadResString(1065), vbInformation, Me.Caption)
                If Me.CheckConvert.Value = Checked Then
                    Select Case Me.ComboConvert.ListIndex
                    Case convertid_no
                        Call MsgBox(DllLoadResString(1071), vbExclamation, Me.Caption)
                    Case convertid_pcvue
                        Call fsoCreateFolder(szPathXML & FOLDER_PCVUE)
                        szPcVue = szPathXML & FOLDER_PCVUE & szFileAuto & EXT_XML
                        Call ConvertPcVue(szFileResponse, szPcVue)
                    
                    Case Else
                        Call MsgBox(DllLoadResString(1070) & Chr(13) & Me.ComboConvert.Text, vbExclamation, Me.Caption)
                    End Select
                End If
                
            Case Else
                Call MsgBox(DllLoadResString(1066) & iResult & Chr(13), vbExclamation, Me.Caption)
            End Select
        
        Case TIMER_DELETE
            iResult = CheckResultResponse(szFileResponse, KEY_DELETE, RESULT_DISCOVERY)
            Me.MousePointer = vbDefault
            
            Select Case iResult
            Case ERROR_CHECK_RESPONSE
                Call MsgBox(DllLoadResString(1067), vbError, Me.Caption)
            Case 0
                Call MsgBox(DllLoadResString(1068), vbInformation, Me.Caption)
            Case Else
                Call MsgBox(DllLoadResString(1069) & iResult & Chr(13), vbExclamation, Me.Caption)
            End Select
            
        Case TIMER_READ
            iResult = CheckResultResponse(szFileResponse, KEY_FILEORDER, RESULT_FILESTATUS)
            Me.MousePointer = vbDefault
            
            Select Case iResult
            Case ERROR_CHECK_RESPONSE
                Call MsgBox(DllLoadResString(1076), vbError, Me.Caption)
            Case 0
                Call MsgBox(DllLoadResString(1078), vbInformation, Me.Caption)
            Case Else
                Call MsgBox(DllLoadResString(1077) & iResult & Chr(13), vbExclamation, Me.Caption)
            End Select
            
        Case TIMER_WRITE
            iResult = CheckResultResponse(szFileResponse, KEY_FILEORDER, RESULT_FILESTATUS)
            Me.MousePointer = vbDefault
            
            Select Case iResult
            Case ERROR_CHECK_RESPONSE
                Call MsgBox(DllLoadResString(1083), vbError, Me.Caption)
            Case 0
                Call MsgBox(DllLoadResString(1085), vbInformation, Me.Caption)
            Case Else
                Call MsgBox(DllLoadResString(1084) & iResult & Chr(13), vbExclamation, Me.Caption)
            End Select
            
        Case Else
        End Select
        
        Call ManageFreeze(True)
        
    End If
    
End Sub

Private Sub ManageFreeze(bEnabled As Boolean)

    If bEnabled = False Then
        Me.MousePointer = vbHourglass
        Me.CommandQuit.Caption = DllLoadResString(1086)
    Else
        Me.CommandQuit.Caption = DllLoadResString(1025)
    End If
    
    Me.FrameAuto.Enabled = bEnabled
    Me.CommandAuto.Enabled = bEnabled
    Me.FrameAction.Enabled = bEnabled
    Me.CommandDel.Enabled = bEnabled
    Me.ComboConvert.Enabled = bEnabled
    
    If Me.ComboConvert.ListIndex <> convertid_no Then
        Me.CommandConvert.Enabled = bEnabled
    End If

End Sub
