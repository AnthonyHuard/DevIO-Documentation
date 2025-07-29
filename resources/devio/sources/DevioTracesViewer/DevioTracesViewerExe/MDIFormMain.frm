VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
Object = "{86CF1D34-0C5F-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCT2.OCX"
Object = "{F9043C88-F6F2-101A-A3C9-08002B2F49FB}#1.2#0"; "COMDLG32.OCX"
Begin VB.MDIForm MDIFormMain 
   AutoShowChildren=   0   'False
   BackColor       =   &H8000000C&
   Caption         =   "DevI/O Traces View"
   ClientHeight    =   7995
   ClientLeft      =   225
   ClientTop       =   825
   ClientWidth     =   12405
   Icon            =   "MDIFormMain.frx":0000
   LinkTopic       =   "MDIForm1"
   StartUpPosition =   3  'Windows Default
   WindowState     =   2  'Maximized
   Begin VB.PictureBox PictureMain 
      Align           =   2  'Align Bottom
      BorderStyle     =   0  'None
      Height          =   3255
      Left            =   0
      ScaleHeight     =   3255
      ScaleWidth      =   12405
      TabIndex        =   0
      Top             =   4440
      Width           =   12405
      Begin VB.Timer TimerActiveForm 
         Enabled         =   0   'False
         Interval        =   500
         Left            =   2880
         Top             =   360
      End
      Begin VB.OptionButton OptionLog 
         Caption         =   "Traces archivées"
         Height          =   255
         Left            =   120
         TabIndex        =   30
         Top             =   480
         Width           =   1575
      End
      Begin VB.OptionButton OptionServer 
         Caption         =   "Traces en cours"
         Height          =   255
         Left            =   120
         TabIndex        =   29
         Top             =   120
         Value           =   -1  'True
         Width           =   1575
      End
      Begin VB.Frame FrameTrace 
         Caption         =   "Traces"
         Height          =   1215
         Left            =   120
         TabIndex        =   20
         Top             =   1920
         Width           =   6015
         Begin VB.ComboBox ComboIE 
            Enabled         =   0   'False
            Height          =   315
            Left            =   1440
            Style           =   2  'Dropdown List
            TabIndex        =   25
            Top             =   720
            Width           =   4335
         End
         Begin VB.CheckBox CheckIE 
            Caption         =   "Protocole : "
            Enabled         =   0   'False
            Height          =   255
            Left            =   240
            TabIndex        =   24
            Top             =   720
            Width           =   1335
         End
         Begin VB.CheckBox CheckRD 
            Caption         =   "Redondance"
            Height          =   255
            Left            =   4560
            TabIndex        =   23
            Top             =   360
            Width           =   1335
         End
         Begin VB.CheckBox CheckCNX 
            Caption         =   "Connexions"
            Height          =   255
            Left            =   3120
            TabIndex        =   22
            Top             =   360
            Width           =   1335
         End
         Begin VB.CheckBox CheckServer 
            Caption         =   "Serveur"
            Height          =   255
            Left            =   240
            TabIndex        =   21
            Top             =   360
            Value           =   1  'Checked
            Width           =   1335
         End
         Begin VB.CheckBox CheckChannel 
            Caption         =   "Canaux"
            Enabled         =   0   'False
            Height          =   255
            Left            =   1680
            TabIndex        =   28
            Top             =   360
            Width           =   1335
         End
      End
      Begin VB.TextBox TextDB 
         BackColor       =   &H8000000F&
         Height          =   285
         Left            =   720
         Locked          =   -1  'True
         TabIndex        =   26
         Top             =   1560
         Width           =   7095
      End
      Begin MSComDlg.CommonDialog cdDB 
         Left            =   2400
         Top             =   360
         _ExtentX        =   847
         _ExtentY        =   847
         _Version        =   393216
      End
      Begin VB.CommandButton CommandMask 
         Caption         =   "Masquer"
         Height          =   375
         Left            =   6360
         TabIndex        =   18
         Top             =   2040
         Visible         =   0   'False
         Width           =   1455
      End
      Begin MSComCtl2.UpDown UpDownDuration 
         Height          =   285
         Left            =   6841
         TabIndex        =   16
         Top             =   600
         Width           =   255
         _ExtentX        =   450
         _ExtentY        =   503
         _Version        =   393216
         Value           =   30
         BuddyControl    =   "TextDuration"
         BuddyDispid     =   196628
         OrigLeft        =   8160
         OrigTop         =   720
         OrigRight       =   8415
         OrigBottom      =   975
         Increment       =   5
         Max             =   1440
         SyncBuddy       =   -1  'True
         BuddyProperty   =   0
         Enabled         =   -1  'True
      End
      Begin VB.ComboBox ComboHost 
         Height          =   315
         Left            =   720
         Style           =   2  'Dropdown List
         TabIndex        =   9
         Top             =   1080
         Width           =   5175
      End
      Begin VB.ComboBox ComboYear 
         Height          =   315
         Left            =   5160
         Style           =   2  'Dropdown List
         TabIndex        =   8
         Top             =   120
         Width           =   855
      End
      Begin VB.ComboBox ComboMonth 
         Height          =   315
         Left            =   4320
         TabIndex        =   7
         Text            =   "ComboMonth"
         Top             =   120
         Width           =   615
      End
      Begin VB.ComboBox ComboDay 
         Height          =   315
         Left            =   3480
         TabIndex        =   6
         Text            =   "ComboDay"
         Top             =   120
         Width           =   615
      End
      Begin VB.ComboBox ComboHour 
         Height          =   315
         Left            =   6360
         TabIndex        =   5
         Text            =   "ComboHour"
         Top             =   120
         Width           =   615
      End
      Begin VB.ComboBox ComboMinute 
         Height          =   315
         Left            =   7200
         TabIndex        =   4
         Text            =   "ComboMinute"
         Top             =   120
         Width           =   615
      End
      Begin VB.TextBox TextDuration 
         Alignment       =   1  'Right Justify
         Height          =   285
         Left            =   6360
         MaxLength       =   4
         TabIndex        =   3
         Top             =   600
         Width           =   480
      End
      Begin VB.CommandButton CommandGo 
         Caption         =   "Extraire"
         Height          =   375
         Left            =   6360
         TabIndex        =   2
         Top             =   2760
         Width           =   1455
      End
      Begin VB.CommandButton CommandDB 
         Caption         =   "Base..."
         Height          =   375
         Left            =   6360
         TabIndex        =   1
         Top             =   1080
         Width           =   1455
      End
      Begin VB.Label Label7 
         Caption         =   "Base : "
         Height          =   255
         Left            =   120
         TabIndex        =   27
         Top             =   1560
         Width           =   615
      End
      Begin VB.Label Label8 
         Alignment       =   2  'Center
         Caption         =   "_"
         Height          =   255
         Left            =   6000
         TabIndex        =   19
         Top             =   120
         Width           =   375
      End
      Begin VB.Label LabelHost 
         Caption         =   "Poste : "
         Height          =   255
         Left            =   120
         TabIndex        =   15
         Top             =   1080
         Width           =   615
      End
      Begin VB.Label Label2 
         Caption         =   "Date de fin : "
         Height          =   255
         Left            =   2400
         TabIndex        =   14
         Top             =   120
         Width           =   975
      End
      Begin VB.Label Label3 
         Alignment       =   2  'Center
         Caption         =   "/"
         Height          =   255
         Left            =   4080
         TabIndex        =   13
         Top             =   120
         Width           =   255
      End
      Begin VB.Label Label4 
         Alignment       =   2  'Center
         Caption         =   "/"
         Height          =   255
         Left            =   4920
         TabIndex        =   12
         Top             =   120
         Width           =   255
      End
      Begin VB.Label Label5 
         Alignment       =   2  'Center
         Caption         =   ":"
         Height          =   255
         Left            =   6960
         TabIndex        =   11
         Top             =   120
         Width           =   255
      End
      Begin VB.Label Label6 
         Caption         =   "Durée de la visualisation en minutes : "
         Height          =   255
         Left            =   3480
         TabIndex        =   10
         Top             =   600
         Width           =   2775
      End
   End
   Begin MSComctlLib.StatusBar StatusBarMain 
      Align           =   2  'Align Bottom
      Height          =   300
      Left            =   0
      TabIndex        =   17
      Top             =   7695
      Width           =   12405
      _ExtentX        =   21881
      _ExtentY        =   529
      _Version        =   393216
      BeginProperty Panels {8E3867A5-8586-11D1-B16A-00C0F0283628} 
         NumPanels       =   4
         BeginProperty Panel1 {8E3867AB-8586-11D1-B16A-00C0F0283628} 
            Alignment       =   1
            Bevel           =   0
         EndProperty
         BeginProperty Panel2 {8E3867AB-8586-11D1-B16A-00C0F0283628} 
            Alignment       =   1
            Bevel           =   0
         EndProperty
         BeginProperty Panel3 {8E3867AB-8586-11D1-B16A-00C0F0283628} 
            Alignment       =   1
         EndProperty
         BeginProperty Panel4 {8E3867AB-8586-11D1-B16A-00C0F0283628} 
            Alignment       =   1
         EndProperty
      EndProperty
   End
   Begin VB.Menu menuFile 
      Caption         =   "Fichier"
      Begin VB.Menu menuDB 
         Caption         =   "Base..."
         Enabled         =   0   'False
      End
      Begin VB.Menu menuSep11 
         Caption         =   "-"
         Index           =   1
      End
      Begin VB.Menu menuSet 
         Caption         =   "Paramétrer"
      End
      Begin VB.Menu menuGo 
         Caption         =   "Extraire"
      End
      Begin VB.Menu menuSep12 
         Caption         =   "-"
      End
      Begin VB.Menu menuQuit 
         Caption         =   "Quitter"
      End
   End
   Begin VB.Menu menuEdit 
      Caption         =   "Edition"
      Begin VB.Menu menuSearchText 
         Caption         =   "Rechercher..."
         Shortcut        =   ^F
      End
      Begin VB.Menu menuSearchNext 
         Caption         =   "Rechercher le suivant"
         Shortcut        =   {F3}
      End
      Begin VB.Menu menuSearchTime 
         Caption         =   "Rechercher l'heure"
         Begin VB.Menu menuTime 
            Caption         =   "Serveur"
            Index           =   0
         End
         Begin VB.Menu menuTime 
            Caption         =   "Connexions"
            Index           =   1
         End
         Begin VB.Menu menuTime 
            Caption         =   "Redondance"
            Index           =   2
         End
         Begin VB.Menu menuTime 
            Caption         =   "Protocole"
            Index           =   3
         End
         Begin VB.Menu menuTime 
            Caption         =   "Canaux"
            Index           =   4
         End
      End
   End
   Begin VB.Menu menuWindow 
      Caption         =   "Affichage"
      Begin VB.Menu menuTileH 
         Caption         =   "Mosaïque horizontale"
      End
      Begin VB.Menu menuTileV 
         Caption         =   "Mosaïque verticale"
      End
      Begin VB.Menu menuCascade 
         Caption         =   "En cascade"
      End
      Begin VB.Menu menuSep31 
         Caption         =   "-"
      End
      Begin VB.Menu menuView 
         Caption         =   "Paramétrage"
         Checked         =   -1  'True
      End
      Begin VB.Menu menuSep32 
         Caption         =   "-"
      End
      Begin VB.Menu menuTrace 
         Caption         =   "Serveur"
         Enabled         =   0   'False
         Index           =   0
      End
      Begin VB.Menu menuTrace 
         Caption         =   "Connexions"
         Enabled         =   0   'False
         Index           =   1
      End
      Begin VB.Menu menuTrace 
         Caption         =   "Redondance"
         Enabled         =   0   'False
         Index           =   2
      End
      Begin VB.Menu menuTrace 
         Caption         =   "Protocole"
         Enabled         =   0   'False
         Index           =   3
      End
      Begin VB.Menu menuTrace 
         Caption         =   "Canaux"
         Enabled         =   0   'False
         Index           =   4
      End
   End
End
Attribute VB_Name = "MDIFormMain"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit


Const MIN_WIDTH = 9000
Const MIN_HEIGHT = 6000


Const APP_FILE_INI = "DevIOTracesViewer.ini"
Const APP_VIEW_FOLDER = "TracesView"
Const LOG_FOLDER = "\log"
Const LOCAL_HOST = """" & "localhost" & """"

Const EXT_DEVIO_PROJECT = ".pro"
Const DB_BIN_FOLDER = "_DB_BIN"

Const DEVIO_SHARE_NAME = "DevIO"
Const DEVIO_FOLDER_NAME = "DevIO"

Const STR_COMMAND_MASK = "Masquer"
Const STR_COMMAND_SET = "Paramétrer..."

Const MIN_YEAR = 2008
Const MAX_YEAR = 2035
Const MIN_MONTH = 1
Const MAX_MONTH = 12
Const MIN_DAY = 1
Const MAX_DAY = 31
Const MIN_HOUR = 0
Const MAX_HOUR = 23
Const MIN_MINUTE = 0
Const MAX_MINUTE = 59

Const MIN_DURATION = 1
Const MAX_DURATION = 1440

Const DEF_DURATION = 30

Const FILE_LIST_IE = "ListIE.txt"
Const FILE_LIST_CHANNEL = "ListChannel.txt"

Enum SB_PANEL
    PANEL_START
    PANEL_SET
    PANEL_EMPTY_1
    PANEL_DATE
    PANEL_TIME
    PANEL_MAX
End Enum

Const IDX_SB_SHOW = 1
Const IDX_SB_EMPTY = 2


Const DEF_NUMCHAR = "*"
Const DEF_DAY = DEF_NUMCHAR & DEF_NUMCHAR
Const DEF_MONTH = DEF_NUMCHAR & DEF_NUMCHAR
Const DEF_HOUR = DEF_NUMCHAR & DEF_NUMCHAR
Const DEF_MINUTE = DEF_NUMCHAR & DEF_NUMCHAR
Const DEF_SECOND = DEF_NUMCHAR & DEF_NUMCHAR
Const DEF_MILI = DEF_NUMCHAR & DEF_NUMCHAR & DEF_NUMCHAR
Const DEF_SEP_DATE = "/"
Const DEF_SEP_TIME = ":"
Const DEF_SEP_DATE_TIME = " "
Const DEF_SEP_MILI = " "
Const DEF_SEP_TIME_TRACE = "|"
Const END_TIME_SERVER = "| "
Const END_TIME_CNX = vbTab
Const END_TIME_RD = " | "
Const END_TIME_IE = "| "
Const END_TIME_CHANNEL = "|"
Const TIME_FORMAT_SERVER = DEF_DAY & DEF_SEP_DATE & DEF_MONTH & DEF_SEP_DATE_TIME & DEF_HOUR & DEF_SEP_TIME & DEF_MINUTE & DEF_SEP_TIME & DEF_SECOND & DEF_SEP_MILI & DEF_MILI & END_TIME_SERVER '"DD/MM HH:MM:SS mmm| "
Const TIME_FORMAT_CNX = DEF_HOUR & DEF_SEP_TIME & DEF_MINUTE & DEF_SEP_TIME & DEF_SECOND & DEF_SEP_MILI & DEF_MILI & END_TIME_CNX ' "HH:MM:SS mmm<tab>"
Const TIME_FORMAT_RD = DEF_DAY & DEF_SEP_DATE & DEF_MONTH & DEF_SEP_DATE_TIME & DEF_HOUR & DEF_SEP_TIME & DEF_MINUTE & DEF_SEP_TIME & DEF_SECOND & DEF_SEP_MILI & DEF_MILI & END_TIME_RD ' "DD/MM HH:MM:SS mmm | "
Const TIME_FORMAT_IE = DEF_DAY & DEF_SEP_DATE & DEF_MONTH & DEF_SEP_DATE_TIME & DEF_HOUR & DEF_SEP_TIME & DEF_MINUTE & DEF_SEP_TIME & DEF_SECOND & DEF_SEP_MILI & DEF_MILI & END_TIME_IE ' "DD/MM HH:MM:SS mmm| "
Const TIME_FORMAT_CHANNEL = DEF_DAY & DEF_SEP_DATE & DEF_MONTH & DEF_SEP_DATE_TIME & DEF_HOUR & DEF_SEP_TIME & DEF_MINUTE & DEF_SEP_TIME & DEF_SECOND & DEF_SEP_MILI & DEF_MILI & END_TIME_CHANNEL ' "DD/MM HH:MM:SS mmm|"



Dim gHost() As TRACE_VIEW_HOST

Dim iIE As Integer
Dim sComboIE() As TRACE_VIEW_IE


Dim szTextMem As String

Private Sub CheckIE_Click()
    If Me.CheckIE.Value = Checked Then
        Me.ComboIE.Enabled = True
        Me.CheckChannel.Enabled = True
    Else
        Me.ComboIE.Enabled = False
        Me.CheckChannel.Enabled = False
    End If
End Sub

Private Sub ComboDay_Change()
    Call CheckChangeCharCombo(Me.ComboDay, szTextMem)
End Sub

Private Sub ComboDay_KeyPress(KeyAscii As Integer)
    szTextMem = Me.ComboDay.Text
    KeyAscii = CheckInputCharCombo(Me.ComboDay, KeyAscii)
End Sub

Private Sub ComboMonth_Change()
    Call CheckChangeCharCombo(Me.ComboMonth, szTextMem)
End Sub

Private Sub ComboMonth_KeyPress(KeyAscii As Integer)
    szTextMem = Me.ComboMonth.Text
    KeyAscii = CheckInputCharCombo(Me.ComboMonth, KeyAscii)
End Sub

Private Sub ComboHour_Change()
    Call CheckChangeCharCombo(Me.ComboHour, szTextMem)
End Sub

Private Sub ComboHour_KeyPress(KeyAscii As Integer)
    szTextMem = Me.ComboHour.Text
    KeyAscii = CheckInputCharCombo(Me.ComboHour, KeyAscii)
End Sub

Private Sub Combominute_Change()
    Call CheckChangeCharCombo(Me.ComboMinute, szTextMem)
End Sub

Private Sub ComboMinute_KeyPress(KeyAscii As Integer)
    szTextMem = Me.ComboMinute.Text
    KeyAscii = CheckInputCharCombo(Me.ComboMinute, KeyAscii)
End Sub

Private Sub ComboHost_Click()

    If Me.ComboHost.ListIndex <> -1 Then
        If Mid(Me.ComboHost.Text, 1, Len(LOCAL_HOST)) = LOCAL_HOST And (Me.ComboHost.ListIndex = Me.ComboHost.ListCount - 1) And gHost(Me.ComboHost.ListIndex).szDB = "" Then
            Me.CommandDB.Visible = True
        Else
            Me.CommandDB.Visible = False
        End If
        Me.menuDB.Enabled = Me.CommandDB.Visible
    End If
    
    Call DBLocalisation
    
End Sub

Private Sub CommandDB_Click()
    
    Me.cdDB.Flags = cdlOFNFileMustExist
    Me.cdDB.DialogTitle = "Sélection projet DevIO"
    Me.cdDB.DefaultExt = "*" & EXT_DEVIO_PROJECT
    Me.cdDB.Filter = "Projet DevIO (*" & EXT_DEVIO_PROJECT & ")|*" & EXT_DEVIO_PROJECT
    Me.cdDB.InitDir = gContext.szPathSelect
    
    Me.cdDB.ShowOpen
    
    If Me.cdDB.FileName <> "" Then
        gContext.szDBPath = Me.cdDB.FileName
        gContext.szPathSelect = Mid(Me.cdDB.FileName, 1, Len(Me.cdDB.FileName) - Len(Me.cdDB.FileTitle) - 1)
        gContext.szDBPath = gContext.szPathSelect
        gContext.szDBProject = Mid(Me.cdDB.FileTitle, 1, Len(Me.cdDB.FileTitle) - Len(EXT_DEVIO_PROJECT))
        Call DBLocalisation
    End If
    
End Sub

Private Sub CommandGo_Click()
Dim sTrace As VB_TRACE_VIEWER
Dim iIndex As Integer
Dim iChannel As Integer
    
    If CheckDate = True Then
        If Me.TextDuration.Text <> "" Then
            If CLng(Me.TextDuration.Text) <= MAX_DURATION Then
                If (Me.CheckIE.Value = Unchecked Or (Me.CheckIE.Value = Checked And Me.ComboIE.Text <> "")) Then
                    If (Me.OptionServer.Value = True And Me.ComboHost.Text <> "") _
                    Or (Me.OptionLog.Value = True And Me.TextDB.Text <> "") Then
                            gContext.bInitNextSearch = True
                            
                            'memo
                            gContext.szYear = Me.ComboYear.Text
                            gContext.szMonth = Me.ComboMonth.Text
                            gContext.szDay = Me.ComboDay.Text
                            gContext.szHour = Me.ComboHour.Text
                            gContext.szMinute = Me.ComboMinute.Text
                            gContext.szDuration = Me.TextDuration.Text
                        
                            Me.MousePointer = vbHourglass
                            
                            sTrace.svbLocalTimeStop.lYear = Me.ComboYear.Text
                            sTrace.svbLocalTimeStop.lMonth = Me.ComboMonth.Text
                            sTrace.svbLocalTimeStop.lDay = Me.ComboDay.Text
                            sTrace.svbLocalTimeStop.lHour = Me.ComboHour.Text
                            sTrace.svbLocalTimeStop.lMinute = Me.ComboMinute.Text
                            sTrace.svbLocalTimeStop.lSecond = 0
                            sTrace.lDuration = CLng(Me.TextDuration.Text) * 60
                            sTrace.bstrPathOutput = gContext.szPathFileView
                            
                            'fichiers localises au niveau du serveur DevIO
                            'If Me.ComboHost.Text = LOCAL_HOST And Me.ComboHost.ListIndex = (Me.ComboHost.ListCount - 1) Then
                            If Me.OptionServer.Value = True Then
                                If Mid(Me.ComboHost.Text, 1, Len(LOCAL_HOST)) = LOCAL_HOST Then
                                    If gContext.szDevio = "" Then
                                        sTrace.bstrPathInput = GetFatherPath(App.Path) & LOG_FOLDER
                                    Else
                                        sTrace.bstrPathInput = gContext.szDevio & LOG_FOLDER
                                    End If
                                Else
                                    'construction du chemin reseau
                                    sTrace.bstrPathInput = gContext.szHostSelect & "\" & DEVIO_SHARE_NAME & LOG_FOLDER
                                End If
                            Else
                                If Me.CheckServer.Value = Checked Or Me.CheckCNX.Value = Checked Or Me.CheckRD.Value = Checked Then
                                    'recherche du chemin de Devio
                                    sTrace.bstrPathInput = SearchDevioPath(Me.TextDB.Text)
                                    If sTrace.bstrPathInput = "" Then
                                        Call MsgBox("Répertoire " & """" & "DevIO" & """" & " non trouvé par rapport à la base sélectionnée", vbExclamation, Me.Caption)
                                    End If
                                End If
                            End If
                            
                            If sTrace.bstrPathInput <> "" Then
                                'Serveur
                                If Me.CheckServer.Value = Checked Then
                                    sTrace.lTraceType = FORM_SERVER
                                    sTrace.bstrFilePrefix = PREFIX_FILE_SERVER
                                    sTrace.bstrFileSuffix = SUFFIX_FILE_SERVER
                                    sTrace.bstrFileExtension = EXT_FILE_SERVER
                                    sTrace.bOrder = True
                                    
                                    Call DevioTraceViewerVB(sTrace)
                                    Call frmTrace(FORM_SERVER).rtbTrace.LoadFile(gContext.szPathFileView & "\" & sTrace.bstrFilePrefix & EXT_FILE_SERVER, rtfText)
                                    frmTrace(FORM_SERVER).StatusBarFile.Panels(PANEL_FILE_NAME).Text = sTrace.bstrPathInput & "\" & sTrace.bstrFilePrefix & "*" & sTrace.bstrFileSuffix & sTrace.bstrFileExtension
                                    frmTrace(FORM_SERVER).Visible = True
                                    Call frmTrace(FORM_SERVER).InitCursor
                                    gContext.iActiveForm = FORM_SERVER
                                Else
                                    frmTrace(FORM_SERVER).Visible = False
                                End If
                                
                                'CNX
                                If Me.CheckCNX.Value = Checked Then
                                    sTrace.lTraceType = FORM_CNX
                                    sTrace.bstrFilePrefix = PREFIX_FILE_CNX
                                    sTrace.bstrFileSuffix = SUFFIX_FILE_CNX
                                    sTrace.bstrFileExtension = EXT_FILE_CNX
                                    sTrace.bOrder = False
                                    
                                    Call DevioTraceViewerVB(sTrace)
                                    Call frmTrace(FORM_CNX).rtbTrace.LoadFile(gContext.szPathFileView & "\" & sTrace.bstrFilePrefix & EXT_FILE_CNX, rtfText)
                                    frmTrace(FORM_CNX).StatusBarFile.Panels(PANEL_FILE_NAME).Text = sTrace.bstrPathInput & "\" & sTrace.bstrFilePrefix & "*" & sTrace.bstrFileSuffix & sTrace.bstrFileExtension
                                    frmTrace(FORM_CNX).Visible = True
                                    Call frmTrace(FORM_CNX).InitCursor
                                    gContext.iActiveForm = FORM_CNX
                                Else
                                    frmTrace(FORM_CNX).Visible = False
                                End If
                                
                                'RD
                                If Me.CheckRD.Value = Checked Then
                                    sTrace.lTraceType = FORM_RD
                                    sTrace.bstrFilePrefix = PREFIX_FILE_RD
                                    sTrace.bstrFileSuffix = SUFFIX_FILE_RD
                                    sTrace.bstrFileExtension = EXT_FILE_RD
                                    sTrace.bOrder = False
                                    
                                    Call DevioTraceViewerVB(sTrace)
                                    Call frmTrace(FORM_RD).rtbTrace.LoadFile(gContext.szPathFileView & "\" & sTrace.bstrFilePrefix & EXT_FILE_RD, rtfText)
                                    frmTrace(FORM_RD).StatusBarFile.Panels(PANEL_FILE_NAME).Text = sTrace.bstrPathInput & "\" & sTrace.bstrFilePrefix & "*" & sTrace.bstrFileSuffix & sTrace.bstrFileExtension
                                    frmTrace(FORM_RD).Visible = True
                                    Call frmTrace(FORM_RD).InitCursor
                                    gContext.iActiveForm = FORM_RD
                                Else
                                    frmTrace(FORM_RD).Visible = False
                                End If
                            Else
                                frmTrace(FORM_SERVER).Visible = False
                                frmTrace(FORM_CNX).Visible = False
                                frmTrace(FORM_RD).Visible = False
                                gContext.iActiveForm = FORM_MAX
                            End If
                            
                            Me.menuTrace(FORM_SERVER).Checked = frmTrace(FORM_SERVER).Visible
                            Me.menuTrace(FORM_SERVER).Enabled = frmTrace(FORM_SERVER).Visible
                            Me.menuTrace(FORM_CNX).Checked = frmTrace(FORM_CNX).Visible
                            Me.menuTrace(FORM_CNX).Enabled = frmTrace(FORM_CNX).Visible
                            Me.menuTrace(FORM_RD).Checked = frmTrace(FORM_RD).Visible
                            Me.menuTrace(FORM_RD).Enabled = frmTrace(FORM_RD).Visible
                            
                            'fichiers localises au niveau d'une base
                            sTrace.bstrPathInput = GetFatherPath(Me.TextDB.Text) & LOG_FOLDER
                            
                            'IE
                            If Me.CheckIE.Value = Checked Then
                                sTrace.lTraceType = FORM_IE
                                sTrace.bstrFilePrefix = PREFIX_FILE_IE & Me.ComboIE.Text & "_"
                                sTrace.bstrFileSuffix = SUFFIX_FILE_IE
                                sTrace.bstrFileExtension = EXT_FILE_IE
                                sTrace.bOrder = True
                                
                                Call DevioTraceViewerVB(sTrace)
                                Call frmTrace(FORM_IE).rtbTrace.LoadFile(gContext.szPathFileView & "\" & sTrace.bstrFilePrefix & EXT_FILE_IE, rtfText)
                                frmTrace(FORM_IE).StatusBarFile.Panels(2).Text = sTrace.bstrPathInput & "\" & sTrace.bstrFilePrefix & "*" & sTrace.bstrFileSuffix & sTrace.bstrFileExtension
                                frmTrace(FORM_IE).Visible = True
                                Call frmTrace(FORM_IE).InitCursor
                                gContext.iActiveForm = FORM_IE
                            Else
                                frmTrace(FORM_IE).Visible = False
                            End If
                            Me.menuTrace(FORM_IE).Checked = frmTrace(FORM_IE).Visible
                            Me.menuTrace(FORM_IE).Enabled = frmTrace(FORM_IE).Visible
                            
                            'canaux
                            giActiveChannel = 0
                            If Me.CheckChannel.Value = Checked And Me.CheckChannel.Enabled = True Then
                                sTrace.lTraceType = FORM_CHANNEL
                                sTrace.bstrFileSuffix = SUFFIX_FILE_CHANNEL
                                sTrace.bstrFileExtension = EXT_FILE_CHANNEL
                                
                                If Me.ComboIE.Text <> "" Then
                                    'recup de la liste des canaux utilises par les equipements de l'IE selectionnee
                                    Call TraceViewerExtractChannelVB(gContext.szPathFileView, sComboIE(Me.ComboIE.ListIndex).iID)
                                    Call ReadListChannel
                                    
                                    If gContext.iChannel > 0 Then
                                        For iIndex = 0 To gContext.iChannel - 1
                                            sTrace.bstrFilePrefix = PREFIX_FILE_CHANNEL & gChannel(iIndex).szChannel & "_"
                                            gChannel(iIndex).szFilePrefix = sTrace.bstrFilePrefix
                                            gChannel(iIndex).szFileType = sTrace.bstrPathInput & "\" & sTrace.bstrFilePrefix & "*" & sTrace.bstrFileSuffix & sTrace.bstrFileExtension
                                            Call DevioTraceViewerVB(sTrace)
                                        Next iIndex
                                        
                                        Call frmTrace(FORM_CHANNEL).ViewChannelSelect(giActiveChannel)
                                        frmTrace(FORM_CHANNEL).Visible = True
                                        Call frmTrace(FORM_CHANNEL).InitCursor
                                        gContext.iActiveForm = FORM_CHANNEL
                                    Else
                                        frmTrace(FORM_CHANNEL).Visible = False
                                    End If
                                Else
                                    frmTrace(FORM_CHANNEL).Visible = False
                                End If
                            Else
                                frmTrace(FORM_CHANNEL).Visible = False
                            End If
                            Me.menuTrace(FORM_CHANNEL).Checked = frmTrace(FORM_CHANNEL).Visible
                            Me.menuTrace(FORM_CHANNEL).Enabled = frmTrace(FORM_CHANNEL).Visible
                            
                            'affichage en cascade
                            Call menuView_Click
                            Call menuCascade_Click
                            Call CheckUnicActiveForm
                            
                            Me.MousePointer = vbDefault
                            Call MsgBox("Extraction terminée", vbInformation, Me.Caption)
                    Else
                        If Me.OptionServer.Value = True Then
                            Call MsgBox("Poste non sélectionné", vbCritical, Me.Caption)
                        Else
                            Call MsgBox("Base non sélectionnée", vbCritical, Me.Caption)
                        End If
                    End If
                Else
                    Call MsgBox("Protocole non sélectionné", vbCritical, Me.Caption)
                End If
            Else
                Call MsgBox("La durée en minutes ne doit pas dépasser " & MAX_DURATION, vbCritical, Me.Caption)
            End If
        Else
            Call MsgBox("Durée non renseignée", vbCritical, Me.Caption)
        End If
    Else
        Call MsgBox("Date incorrecte", vbCritical, Me.Caption)
    End If
    
End Sub

Private Sub CommandMask_Click()
    Call DisableSet
End Sub

Private Sub MDIForm_QueryUnload(Cancel As Integer, UnloadMode As Integer)
    gbUnload = True
End Sub

Private Sub menuDB_Click()
    Call CommandDB_Click
End Sub

Private Sub menuGo_Click()
    Call EnableSet
    Call CommandGo_Click
End Sub

Private Sub menuQuit_Click()
    Unload Me
End Sub

Private Sub menuSearchNext_Click()
    If gContext.bInitNextSearch = True Then
        Call menuSearchText_Click
    Else
        If frmTrace(gContext.iActiveForm).SearchText = False Then
            Call MsgBox("Texte introuvable", vbInformation, "Rechercher")
        End If
    End If
End Sub

Private Sub menuSearchText_Click()
    If gContext.iActiveForm < FORM_MAX Then
        Call FormSearch.Show(vbModal)
    Else
        Call MsgBox("Il n'y a pas de feuille active", vbInformation, "Rechercher")
    End If
End Sub

Private Sub menuTime_Click(Index As Integer)

    If gContext.iActiveForm < FORM_MAX Then
        If Me.menuTrace(Index).Enabled = True Then
            Call SearchTime(Index)
        Else
            Call MsgBox("La feuille demandée n'est pas utilisée", vbInformation, "Rechercher")
        End If
    Else
        Call MsgBox("Il n'y a pas de feuille active", vbInformation, "Recherche horaire")
    End If
    
End Sub

Private Sub menuTrace_Click(Index As Integer)

    If Me.menuTrace(Index).Checked = True Then
        'passer au 1er plan
        frmTrace(Index).Visible = False
    Else
        Me.menuTrace(Index).Checked = True
        Me.TimerActiveForm.Enabled = True
    End If
    
    frmTrace(Index).Visible = True
    
End Sub

Private Sub menuView_Click()
    If Me.PictureMain.Visible = False Then
        Me.menuView.Checked = True
        Call EnableSet
    Else
        Me.menuView.Checked = False
        Call DisableSet
    End If
End Sub

Private Sub menuTileV_Click()
    Me.Arrange vbTileVertical
End Sub

Private Sub menuTileH_Click()
    Me.Arrange vbTileHorizontal
End Sub

Private Sub menuCascade_Click()
    Me.Arrange vbCascade
End Sub

Private Sub menuSet_Click()
    'If Me.PictureMain.Visible = False Then
        Call EnableSet
        Me.menuView.Checked = True
    'Else
    '    Call DisableSet
    'End If
End Sub

Private Sub OptionLog_Click()
        
    If Me.OptionLog.Value = True Then
        Me.ComboHost.Enabled = False
        Me.CommandDB.Visible = True
    End If
    Me.menuDB.Enabled = Me.CommandDB.Visible
    Me.LabelHost.Enabled = Me.ComboHost.Enabled
    
End Sub

Private Sub OptionServer_Click()
    
    If Me.OptionServer.Value = True Then
        Me.ComboHost.Enabled = True
        'provoquer un clic
        Call ComboHost_Click
    End If
    
    Me.LabelHost.Enabled = Me.ComboHost.Enabled
    
End Sub

Private Sub TextDuration_Change()
    If Me.TextDuration.Text <> "" Then
        If Me.TextDuration.Text > MAX_DURATION Then
            Me.TextDuration.Text = ""
        End If
    End If
End Sub

Private Sub TextDuration_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextDuration, KeyAscii)
End Sub

Private Sub StatusBarMain_PanelClick(ByVal Panel As MSComctlLib.Panel)
    If Panel = STR_COMMAND_SET Then
        Call EnableSet
    ElseIf Panel = STR_COMMAND_MASK Then
        Call DisableSet
    End If
End Sub

Private Sub MDIForm_Load()
Dim iTab As Integer
Dim szArg As String
Dim iIndex As Integer
Dim dateNow As Date
Dim timeNow As Date
Dim iYear As Integer
Dim iMonth As Integer
Dim iDay  As Integer
Dim iHour As Integer
Dim iMinute As Integer

    'barre de status dynamique
    Me.StatusBarMain.Panels(PANEL_DATE).Style = sbrDate
    Me.StatusBarMain.Panels(PANEL_TIME).Style = sbrTime

    Call EnableSet
    
    'tabulations
    iTab = 0
    Me.OptionServer.TabIndex = IncrementTabulation(iTab)
    Me.OptionLog.TabIndex = IncrementTabulation(iTab)
    Me.ComboDay.TabIndex = IncrementTabulation(iTab)
    Me.ComboMonth.TabIndex = IncrementTabulation(iTab)
    Me.ComboYear.TabIndex = IncrementTabulation(iTab)
    Me.ComboHour.TabIndex = IncrementTabulation(iTab)
    Me.ComboMinute.TabIndex = IncrementTabulation(iTab)
    Me.TextDuration.TabIndex = IncrementTabulation(iTab)
    Me.UpDownDuration.TabIndex = IncrementTabulation(iTab)
    Me.ComboHost.TabIndex = IncrementTabulation(iTab)
    Me.CommandDB.TabIndex = IncrementTabulation(iTab)
    Me.CheckServer.TabIndex = IncrementTabulation(iTab)
    Me.CheckChannel.TabIndex = IncrementTabulation(iTab)
    Me.CheckIE.TabIndex = IncrementTabulation(iTab)
    Me.ComboIE.TabIndex = IncrementTabulation(iTab)
    Me.CheckCNX.TabIndex = IncrementTabulation(iTab)
    Me.CheckRD.TabIndex = IncrementTabulation(iTab)
    Me.CommandGo.TabIndex = IncrementTabulation(iTab)
    
    'init du contexte
    gContext.bInitNextSearch = True
    gContext.szPathSelect = App.Path
    gContext.szPathFileView = App.Path & "\" & APP_VIEW_FOLDER
    Call fsoDeleteFile(gContext.szPathFileView & "\*.*")
    
    'ligne de commandes: chemin d'install de DevIO pour du traitement local
    szArg = Command()
    If Len(szArg) > 0 Then
        If Left(szArg, 1) = """" And Len(szArg) > 2 Then
            If Mid(szArg, Len(szArg), 1) = """" Then
                gContext.szDevio = Mid(szArg, 2, Len(szArg) - 2)
            Else
                gContext.szDevio = Mid(szArg, 2, Len(szArg) - 1)
            End If
        Else
            gContext.szDevio = szArg
        End If
    End If
    
    'lecture fichier ini
    gContext.iHost = 0
    ReDim gHost(gContext.iHost)
    Call ReadFileHost
    
    If gContext.iHost = 0 Then
        gHost(0).szHost = LOCAL_HOST
    Else
        If gContext.szDevio <> "" Then
            gHost(gContext.iHost).szHost = LOCAL_HOST
            gHost(gContext.iHost).szDB = ""
        Else
            gContext.iHost = gContext.iHost - 1
        End If
    End If
    
    For iIndex = 0 To gContext.iHost
        Call Me.ComboHost.AddItem(gHost(iIndex).szHost, iIndex)
    Next iIndex
        
    If gContext.iHost = 0 Then
        Me.ComboHost.ListIndex = 0
    Else
        Me.CommandDB.Visible = False
        Me.menuDB.Enabled = Me.CommandDB.Visible
    End If
            
    'init fichiers/repertoires
    Call fsoCreateFolder(gContext.szPathFileView)

    'init des champs
    Me.TextDuration.Text = DEF_DURATION
    
    dateNow = Date
    iYear = Year(dateNow)
    iMonth = Month(dateNow)
    iDay = Day(dateNow)
    timeNow = Time
    iHour = Hour(timeNow)
    iMinute = Minute(timeNow)
    
    Call InitDates(iYear)
    
    Me.ComboYear.Text = iYear
    Me.ComboMonth.Text = iMonth
    Me.ComboDay.Text = iDay
    Me.ComboHour.Text = iHour
    Me.ComboMinute.Text = iMinute

    'chargement des feuilles
    For iIndex = 0 To FORM_MAX - 1
        gContext.iActiveForm = iIndex
        frmTrace(iIndex).Show
        frmTrace(iIndex).Visible = False
    Next iIndex
    
    frmTrace(FORM_SERVER).Caption = "Serveur"
    frmTrace(FORM_CNX).Caption = "Journal des connections"
    frmTrace(FORM_RD).Caption = "Redondance"
    frmTrace(FORM_IE).Caption = "Protocole"
    frmTrace(FORM_CHANNEL).Caption = "Canaux"
    
    'attente que le visible ait termine
    Me.TimerActiveForm.Enabled = True
    
End Sub

Private Sub InitDates(iYear As Integer)
Dim iIndex As Integer

    Me.ComboYear.Clear
    Me.ComboMonth.Clear
    Me.ComboDay.Clear
    Me.ComboHour.Clear
    Me.ComboMinute.Clear

    If iYear >= MIN_YEAR Then
        For iIndex = MIN_YEAR To iYear
            Me.ComboYear.AddItem iIndex
        Next iIndex
    End If
    
    For iIndex = MIN_MONTH To MAX_MONTH
        Me.ComboMonth.AddItem iIndex
    Next iIndex
    For iIndex = MIN_DAY To MAX_DAY
        Me.ComboDay.AddItem iIndex
    Next iIndex
    For iIndex = MIN_HOUR To MAX_HOUR
        Me.ComboHour.AddItem iIndex
    Next iIndex
    For iIndex = MIN_MINUTE To MAX_MINUTE
        Me.ComboMinute.AddItem iIndex
    Next iIndex

End Sub

Private Function CheckDate() As Boolean
Dim iYear As Integer

    CheckDate = True
    
    If Me.ComboYear.Text <> "" And Me.ComboMonth.Text <> "" And Me.ComboDay.Text <> "" And Me.ComboHour.Text <> "" And Me.ComboMinute.Text <> "" Then
        Select Case CInt(Me.ComboDay.Text)
        Case 31
            If Me.ComboMonth.Text = "2" _
            Or Me.ComboMonth.Text = "4" _
            Or Me.ComboMonth.Text = "6" _
            Or Me.ComboMonth.Text = "9" _
            Or Me.ComboMonth.Text = "11" _
            Then
                CheckDate = False
            End If
            
        Case 30
            If Me.ComboMonth.Text = "2" Then
                CheckDate = False
            End If
            
        Case 29
            If Me.ComboMonth.Text = "2" Then
                If Me.ComboYear.Text <> "" Then
                    iYear = (CInt(Me.ComboYear.Text)) Mod 4
                    If iYear <> 0 Then
                        CheckDate = False
                    Else
                        iYear = (CInt(Me.ComboYear.Text)) Mod 400
                        If iYear = 0 Then
                            CheckDate = False
                        End If
                    End If
                End If
            End If
            
        End Select
    Else
        CheckDate = False
    End If

End Function

Private Sub ReadFileHost()
Dim szFile As String
Dim iIndex As Integer
Dim szLine As String

    szFile = App.Path & "\" & APP_FILE_INI

    gContext.iHost = 0
    
    On Error GoTo ErrorOpenFile
    Open szFile For Input Shared As #1
    On Error GoTo 0

    While (True)
        On Error GoTo CloseFile
        Line Input #1, szLine
        On Error GoTo 0
        
        If Len(szLine) > 0 Then
            ReDim Preserve gHost(gContext.iHost + 1)
            gHost(gContext.iHost).szHost = szLine
            
            For iIndex = 1 To Len(szLine)
                If Mid(szLine, iIndex, 1) = Chr(9) Then
                    gHost(gContext.iHost).szHost = Mid(szLine, 1, iIndex - 1)
                    gHost(gContext.iHost).szDB = Mid(szLine, iIndex + 1)
                    Exit For
                End If
            Next iIndex
            gContext.iHost = gContext.iHost + 1
        End If
        
    Wend
    
CloseFile:
    Close #1
    GoTo EndReadFileIni
    
ErrorOpenFile:
    gContext.iHost = 0

EndReadFileIni:
    
    
End Sub

Private Sub EnableSet()
    Me.PictureMain.Visible = True
    'Me.StatusBarMain.Panels(PANEL_SET).Text = ""
    'Me.StatusBarMain.Panels(PANEL_SET).Bevel = sbrNoBevel
    Me.StatusBarMain.Panels(PANEL_SET).Text = STR_COMMAND_MASK
    Me.StatusBarMain.Panels(PANEL_SET).Bevel = sbrRaised
End Sub

Private Sub DisableSet()
    Me.PictureMain.Visible = False
    Me.StatusBarMain.Panels(PANEL_SET).Text = STR_COMMAND_SET
    Me.StatusBarMain.Panels(PANEL_SET).Bevel = sbrRaised
End Sub

Private Sub DBLocalisation()
Dim iIndex As Integer

    If Me.OptionServer.Value = True Then
        If Me.ComboHost.Text <> "" Then
            'construction du nom du poste
            'If Me.ComboHost.Text = LOCAL_HOST And Me.ComboHost.ListIndex = (Me.ComboHost.ListCount - 1) Then
            If Mid(Me.ComboHost.Text, 1, Len(LOCAL_HOST)) = LOCAL_HOST Then
                gContext.szHostSelect = ""
            Else
                For iIndex = 1 To Len(Me.ComboHost.Text)
                    If Mid(Me.ComboHost.Text, iIndex, 1) = " " Then
                        Exit For
                    End If
                Next iIndex
                gContext.szHostSelect = "\\" & Mid(Me.ComboHost.Text, 1, iIndex - 1)
            End If
            
            If Mid(Me.ComboHost.Text, 1, Len(LOCAL_HOST)) = LOCAL_HOST Then
                If Me.ComboHost.ListIndex = (Me.ComboHost.ListCount - 1) Then
                    If gContext.szDBPath <> "" Then
                        Me.TextDB.Text = gContext.szDBPath & "\" & gContext.szDBProject & DB_BIN_FOLDER
                    Else
                        Me.TextDB.Text = gHost(Me.ComboHost.ListIndex).szDB
                    End If
                Else
                    If gHost(Me.ComboHost.ListIndex).szDB <> "" Then
                        If gContext.szDevio = "" Then
                            Me.TextDB.Text = GetFatherPath(App.Path) & gHost(Me.ComboHost.ListIndex).szDB
                        Else
                            Me.TextDB.Text = gHost(Me.ComboHost.ListIndex).szDB
                        End If
                    Else
                        Me.TextDB.Text = ""
                    End If
                End If
            Else
                'si emplacement renseigne (relatif au partage du repertoire Devio)
                If gHost(Me.ComboHost.ListIndex).szDB <> "" Then
                    Me.TextDB.Text = gContext.szHostSelect & gHost(Me.ComboHost.ListIndex).szDB
                Else
                    Me.TextDB.Text = ""
                End If
            End If
            
        Else
            Me.TextDB.Text = ""
        End If
    Else
        Me.TextDB.Text = gContext.szDBPath & "\" & gContext.szDBProject & DB_BIN_FOLDER
    End If
    
    'recup des IE
    Call DBReadIE(Me.TextDB.Text)
    
    Me.TextDB.ToolTipText = Me.TextDB.Text

End Sub

Private Sub DBReadIE(szPathDB As String)
Dim iIndex As Integer

    Me.ComboIE.Clear
    iIE = 0
    ReDim sComboIE(iIE)
    
    If Me.TextDB.Text <> "" Then
        Me.CheckIE.Enabled = True
        
        Call TraceViewerExtractIEVB(gContext.szPathFileView, szPathDB)
        iIE = 0
        LoadComboIE
        
        
        If iIE > 0 Then
            For iIndex = 0 To iIE - 1
                Call Me.ComboIE.AddItem(sComboIE(iIndex).szIE, iIndex)
            Next iIndex
            If iIE = 1 Then
                Me.ComboIE.ListIndex = 0
            End If
        End If
    Else
        Me.CheckIE.Enabled = False
        Me.CheckIE.Value = Unchecked
    End If
    
    'Me.ComboIE.Enabled = Me.CheckIE.Enabled

End Sub

Private Function ReadListChannel() As Integer
Dim szFile As String
Dim szLine As String
Dim iCount As Integer

    'init
    iCount = 0
    ReDim gChannel(iCount)
    
    szFile = gContext.szPathFileView & "\" & FILE_LIST_CHANNEL
    
    On Error GoTo ErrorOpenFile
    Open szFile For Input Shared As #1
    On Error GoTo 0
    
    While (True)
        On Error GoTo CloseFile
        Line Input #1, szLine
        On Error GoTo 0
        
        If Len(szLine) > 0 Then
            ReDim Preserve gChannel(iCount)
            gChannel(iCount).szChannel = szLine
            gChannel(iCount).vSelStart = 0
            gChannel(iCount).vSelLength = 0
            iCount = iCount + 1
        End If
        
    Wend
    
CloseFile:
    Close #1
    GoTo EndReadListChannel

ErrorOpenFile:

EndReadListChannel:
    gContext.iChannel = iCount
    
End Function

Private Sub LoadComboIE()
Dim szFile As String
Dim szLine As String
Dim iIndex As Integer

    szFile = gContext.szPathFileView & "\" & FILE_LIST_IE
    
    On Error GoTo ErrorOpenFile
    Open szFile For Input Shared As #1
    On Error GoTo 0
    
    While (True)
        On Error GoTo CloseFile
        Line Input #1, szLine
        On Error GoTo 0
        
        If Len(szLine) > 0 Then
            ReDim Preserve sComboIE(iIE)
            
            For iIndex = 1 To Len(szLine)
                If Mid(szLine, iIndex, 1) = " " Then
                    sComboIE(iIE).iID = CInt(Mid(szLine, 1, iIndex - 1))
                    sComboIE(iIE).szIE = Mid(szLine, 1, iIndex - 1)
                    sComboIE(iIE).szIE = Mid(szLine, iIndex + 1)
                    Exit For
                End If
            Next iIndex
            iIE = iIE + 1
        End If
        
    Wend
    
CloseFile:
    Close #1
    GoTo EndLoadComboIE

ErrorOpenFile:

EndLoadComboIE:

    
End Sub

Private Function SearchDevioPath(szPath As String) As String
Dim iIndex As Integer
Dim szSearch As String

    SearchDevioPath = ""
    szSearch = LCase("\" & DEVIO_FOLDER_NAME & "\")
    
    For iIndex = Len(szPath) - Len(szSearch) To 1 Step -1
        If LCase(Mid(szPath, iIndex, Len(szSearch))) = szSearch Then
            SearchDevioPath = Mid(szPath, 1, iIndex) & DEVIO_FOLDER_NAME & LOG_FOLDER
            Exit For
        End If
    Next iIndex
    
End Function

Private Sub TimerActiveForm_Timer()
    'gContext.iActiveForm = FORM_MAX
    Call CheckUnicActiveForm
    Me.TimerActiveForm.Enabled = False
End Sub

Private Sub SearchTime(iSearchForm As Integer)
Dim szSet As String
Dim szFormat As String
Dim iIndex As Integer
Dim szTime As String
Dim szTimeSimple As String
Dim szMonth As String
Dim szDay As String
Dim szHour As String
Dim szMinute As String
Dim szSecond As String
Dim szMili As String
Dim iOffset As Integer
Dim lTimeContext As Long
Dim lTimeSearch As Long
Dim bEndWhile As Boolean
Dim bSearch As Boolean

    If (gContext.iActiveForm = FORM_CHANNEL And iSearchForm = FORM_CHANNEL And gContext.szTimeChannel <> "") Then
        If (frmTrace(FORM_CHANNEL).SearchDate(gContext.szTimeChannel) = False) Then
            Call MsgBox("Horodatage non trouvé: " & gContext.szTimeChannel, vbInformation, "Rechercher l'heure")
            bSearch = True
        End If
    Else
        bSearch = True
    End If
    
    If bSearch = True Then
        szSet = vbLf
    
        'recup de l'horodatage du debut de la ligne
        Select Case gContext.iActiveForm
        Case FORM_SERVER
            szFormat = TIME_FORMAT_SERVER
        Case FORM_CNX
            szFormat = TIME_FORMAT_CNX
        Case FORM_RD
            szFormat = TIME_FORMAT_RD
        Case FORM_IE
            szFormat = TIME_FORMAT_IE
        Case FORM_CHANNEL
            szFormat = TIME_FORMAT_CHANNEL
        End Select
        
        bEndWhile = False
        
        While (bEndWhile = False)
            'sortie par defaut
            bEndWhile = True
            
            Call frmTrace(gContext.iActiveForm).rtbTrace.Span(szSet, False, True)
            frmTrace(gContext.iActiveForm).rtbTrace.SelLength = Len(szFormat)
            szTime = frmTrace(gContext.iActiveForm).rtbTrace.SelText
            
            If szTime <> "" And Len(szTime) = Len(szFormat) Then
                'verif de la chaine
                For iIndex = 1 To Len(szFormat)
                    If Mid(szFormat, iIndex, 1) = DEF_NUMCHAR Then
                        If IsNumeric(Mid(szTime, iIndex, 1)) = False Then
                            Exit For
                        End If
                    Else
                        If Mid(szTime, iIndex, 1) <> Mid(szFormat, iIndex, 1) Then
                            Exit For
                        End If
                    End If
                Next iIndex
                
                If iIndex > Len(szFormat) Then
                    If gContext.iActiveForm <> iSearchForm Then
                        Select Case gContext.iActiveForm
                        Case FORM_CNX
                            szDay = gContext.szDay
                            szMonth = gContext.szMonth
                            iOffset = 1
                            szHour = Mid(szTime, iOffset, Len(DEF_HOUR))
                            iOffset = iOffset + Len(DEF_HOUR) + Len(DEF_SEP_TIME)
                            szMinute = Mid(szTime, iOffset, Len(DEF_MINUTE))
                            iOffset = iOffset + Len(DEF_MINUTE) + Len(DEF_SEP_TIME)
                            szSecond = Mid(szTime, iOffset, Len(DEF_SECOND))
                            iOffset = iOffset + Len(DEF_SECOND) + Len(DEF_SEP_MILI)
                            szMili = Mid(szTime, iOffset, Len(DEF_MILI))
                            
                            lTimeContext = ((gContext.szHour * 60) + gContext.szMinute) * 60
                            lTimeSearch = ((CInt(szHour) * 60) + (CInt(szMinute)) * 60) + CInt(szSecond)
                            
                            If lTimeSearch > lTimeContext Then
                                ' retirer 1 journee
                                If szDay = "1" Then
                                    If szMonth = "1" Then
                                        szMonth = "12"
                                    Else
                                        szMonth = CStr(CInt(szMonth) - 1)
                                    End If
                                    
                                    Select Case CInt(szMonth)
                                    Case 1, 2, 4, 6, 8, 9, 11
                                        szDay = "31"
                                    Case 5, 7, 10, 12
                                        szDay = "30"
                                    Case 3
                                        If CInt(gContext.szYear) Mod 4 = 0 Then
                                            If CInt(gContext.szYear) Mod 400 = 0 Then
                                                szDay = "28"
                                            Else
                                                szDay = 29
                                            End If
                                        Else
                                            szDay = 28
                                        End If
                                    End Select
                                End If
                            End If
                            
                            'repasse sur 2 chiffres
                            If Len(szDay) = 1 Then
                                szDay = "0" & szDay
                            End If
                            If Len(szMonth) = 1 Then
                                szMonth = "0" & szMonth
                            End If
                    
                        Case Else
                            iOffset = 1
                            szDay = Mid(szTime, iOffset, Len(DEF_DAY))
                            iOffset = iOffset + Len(DEF_DAY) + Len(DEF_SEP_DATE)
                            szMonth = Mid(szTime, iOffset, Len(DEF_MONTH))
                            iOffset = iOffset + Len(DEF_MONTH) + Len(DEF_SEP_DATE_TIME)
                            szHour = Mid(szTime, iOffset, Len(DEF_HOUR))
                            iOffset = iOffset + Len(DEF_HOUR) + Len(DEF_SEP_TIME)
                            szMinute = Mid(szTime, iOffset, Len(DEF_MINUTE))
                            iOffset = iOffset + Len(DEF_MINUTE) + Len(DEF_SEP_TIME)
                            szSecond = Mid(szTime, iOffset, Len(DEF_SECOND))
                            iOffset = iOffset + Len(DEF_SECOND) + Len(DEF_SEP_MILI)
                            szMili = Mid(szTime, iOffset, Len(DEF_MILI))
                        End Select
                
                        Select Case iSearchForm
                        Case FORM_SERVER
                            szFormat = TIME_FORMAT_SERVER
                        Case FORM_CNX
                            szFormat = TIME_FORMAT_CNX
                        Case FORM_RD
                            szFormat = TIME_FORMAT_RD
                        Case FORM_IE
                            szFormat = TIME_FORMAT_IE
                        Case FORM_CHANNEL
                            szFormat = TIME_FORMAT_CHANNEL
                        End Select
                        
                        Select Case iSearchForm
                        Case FORM_CNX
                            szTime = szHour
                            szTime = szTime & Mid(szFormat, Len(szTime) + 1, 1) & szMinute
                            szTime = szTime & Mid(szFormat, Len(szTime) + 1, 1) & szSecond
                            szTimeSimple = szTime
                            szTime = szTime & Mid(szFormat, Len(szTime) + 1, 1) & szMili
                            szTime = szTime & Mid(szFormat, Len(szTime) + 1)
                           
                        Case Else
                            If gContext.iActiveForm = FORM_CNX Then
                                szTime = szDay
                                szTime = szTime & Mid(szFormat, Len(szTime) + 1, 1) & szMonth
                                szTime = szTime & Mid(szFormat, Len(szTime) + 1, 1) & szHour
                                szTime = szTime & Mid(szFormat, Len(szTime) + 1, 1) & szMinute
                                szTime = szTime & Mid(szFormat, Len(szTime) + 1, 1) & szSecond
                                szTimeSimple = szTime
                                szTime = szTime & Mid(szFormat, Len(szTime) + 1, 1) & szMili
                                szTime = szTime & Mid(szFormat, Len(szTime) + 1)
                            Else
                                szTime = szDay
                                szTime = szTime & Mid(szFormat, Len(szTime) + 1, 1) & szMonth
                                szTime = szTime & Mid(szFormat, Len(szTime) + 1, 1) & szHour
                                szTime = szTime & Mid(szFormat, Len(szTime) + 1, 1) & szMinute
                                szTime = szTime & Mid(szFormat, Len(szTime) + 1, 1) & szSecond
                                szTimeSimple = szTime
                                szTime = szTime & Mid(szFormat, Len(szTime) + 1, 1) & szMili
                                szTime = szTime & Mid(szFormat, Len(szTime) + 1)
                            End If
                        
                        End Select
                        
                        If szTime <> "" Then
                            If (frmTrace(iSearchForm).SearchDate(szTime) = False) Then
                                If szTime <> szTimeSimple Then
                                    If (frmTrace(iSearchForm).SearchDate(szTimeSimple) = False) Then
                                        Call MsgBox("Horodatage non trouvé: " & szTimeSimple, vbInformation, "Rechercher l'heure")
                                        gContext.szTimeChannel = ""
                                    Else
                                        'passage au 1er plan
                                        frmTrace(iSearchForm).Visible = False
                                        frmTrace(iSearchForm).Visible = True
                                        
                                        'memo pour basculement de canaux
                                        If iSearchForm = FORM_CHANNEL Then
                                            gContext.szTimeChannel = szTimeSimple
                                        End If
                                    End If
                                Else
                                    gContext.szTimeChannel = ""
                                    Call MsgBox("Horodatage non trouvé: " & szTime, vbInformation, "Rechercher l'heure")
                                End If
                            Else
                                'passage au 1er plan
                                frmTrace(iSearchForm).Visible = False
                                frmTrace(iSearchForm).Visible = True
                                
                                'memo pour basculement de canaux
                                If iSearchForm = FORM_CHANNEL Then
                                    gContext.szTimeChannel = szTime
                                End If
                            End If
                        Else
                            gContext.szTimeChannel = ""
                        End If
                    End If
                Else
                    'deplace le curseursur sur la ligne precedente (au bout)
                    If frmTrace(gContext.iActiveForm).rtbTrace.SelStart > 0 Then
                        frmTrace(gContext.iActiveForm).rtbTrace.SelStart = frmTrace(gContext.iActiveForm).rtbTrace.SelStart - 1
                        bEndWhile = False
                    End If
                End If
            Else
                'deplace le curseursur sur la ligne precedente (au bout)
                If frmTrace(gContext.iActiveForm).rtbTrace.SelStart > 0 Then
                    frmTrace(gContext.iActiveForm).rtbTrace.SelStart = frmTrace(gContext.iActiveForm).rtbTrace.SelStart - 1
                    bEndWhile = False
                End If
            End If
        Wend
    End If
    
End Sub

