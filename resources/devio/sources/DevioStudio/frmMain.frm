VERSION 5.00
Object = "{F9043C88-F6F2-101A-A3C9-08002B2F49FB}#1.2#0"; "ComDlg32.OCX"
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.1#0"; "MSCOMCTL.OCX"
Begin VB.MDIForm frmMain 
   BackColor       =   &H8000000C&
   Caption         =   "DevioStudio"
   ClientHeight    =   4620
   ClientLeft      =   165
   ClientTop       =   450
   ClientWidth     =   10200
   Icon            =   "frmMain.frx":0000
   LinkTopic       =   "MDIForm1"
   StartUpPosition =   1  'CenterOwner
   WindowState     =   2  'Maximized
   Begin VB.Timer TimerSplash 
      Enabled         =   0   'False
      Interval        =   5000
      Left            =   3000
      Top             =   1440
   End
   Begin MSComctlLib.Toolbar tbToolBar 
      Align           =   1  'Align Top
      Height          =   420
      Left            =   0
      TabIndex        =   1
      Top             =   0
      Width           =   10200
      _ExtentX        =   17992
      _ExtentY        =   741
      ButtonWidth     =   609
      ButtonHeight    =   582
      Appearance      =   1
      ImageList       =   "imlToolbarIcons"
      _Version        =   393216
      BeginProperty Buttons {66833FE8-8583-11D1-B16A-00C0F0283628} 
         NumButtons      =   25
         BeginProperty Button1 {66833FEA-8583-11D1-B16A-00C0F0283628} 
            Key             =   "New"
            Object.ToolTipText     =   "1035"
         EndProperty
         BeginProperty Button2 {66833FEA-8583-11D1-B16A-00C0F0283628} 
            Key             =   "Open"
            Object.ToolTipText     =   "1036"
         EndProperty
         BeginProperty Button3 {66833FEA-8583-11D1-B16A-00C0F0283628} 
            Key             =   "Save"
            Object.ToolTipText     =   "1037"
         EndProperty
         BeginProperty Button4 {66833FEA-8583-11D1-B16A-00C0F0283628} 
            Style           =   3
         EndProperty
         BeginProperty Button5 {66833FEA-8583-11D1-B16A-00C0F0283628} 
            Key             =   "Print"
            Object.ToolTipText     =   "1038"
         EndProperty
         BeginProperty Button6 {66833FEA-8583-11D1-B16A-00C0F0283628} 
            Style           =   3
         EndProperty
         BeginProperty Button7 {66833FEA-8583-11D1-B16A-00C0F0283628} 
            Key             =   "Soft"
            Object.ToolTipText     =   "1042"
         EndProperty
         BeginProperty Button8 {66833FEA-8583-11D1-B16A-00C0F0283628} 
            Key             =   "Build"
            Object.ToolTipText     =   "1043"
         EndProperty
         BeginProperty Button9 {66833FEA-8583-11D1-B16A-00C0F0283628} 
            Key             =   "Data"
            Object.ToolTipText     =   "5200"
         EndProperty
         BeginProperty Button10 {66833FEA-8583-11D1-B16A-00C0F0283628} 
            Key             =   "Route"
            Object.ToolTipText     =   "5189"
         EndProperty
         BeginProperty Button11 {66833FEA-8583-11D1-B16A-00C0F0283628} 
            Key             =   "Inhib"
            Object.ToolTipText     =   "5230"
         EndProperty
         BeginProperty Button12 {66833FEA-8583-11D1-B16A-00C0F0283628} 
            Key             =   "Connect"
            Object.ToolTipText     =   "5723"
         EndProperty
         BeginProperty Button13 {66833FEA-8583-11D1-B16A-00C0F0283628} 
            Key             =   "Acq"
            Object.ToolTipText     =   "5647"
         EndProperty
         BeginProperty Button14 {66833FEA-8583-11D1-B16A-00C0F0283628} 
            Key             =   "Export"
            Object.ToolTipText     =   "5209"
         EndProperty
         BeginProperty Button15 {66833FEA-8583-11D1-B16A-00C0F0283628} 
            Key             =   "Import"
            Object.ToolTipText     =   "5210"
         EndProperty
         BeginProperty Button16 {66833FEA-8583-11D1-B16A-00C0F0283628} 
            Key             =   "MultiImport"
            Object.ToolTipText     =   "5692"
         EndProperty
         BeginProperty Button17 {66833FEA-8583-11D1-B16A-00C0F0283628} 
            Key             =   "Evt"
            Object.ToolTipText     =   "5408"
         EndProperty
         BeginProperty Button18 {66833FEA-8583-11D1-B16A-00C0F0283628} 
            Key             =   "Exploit"
            Object.ToolTipText     =   "5657"
         EndProperty
         BeginProperty Button19 {66833FEA-8583-11D1-B16A-00C0F0283628} 
            Style           =   3
         EndProperty
         BeginProperty Button20 {66833FEA-8583-11D1-B16A-00C0F0283628} 
            Enabled         =   0   'False
            Key             =   "Start"
            Object.ToolTipText     =   "5353"
         EndProperty
         BeginProperty Button21 {66833FEA-8583-11D1-B16A-00C0F0283628} 
            Enabled         =   0   'False
            Key             =   "Stop"
            Object.ToolTipText     =   "5352"
         EndProperty
         BeginProperty Button22 {66833FEA-8583-11D1-B16A-00C0F0283628} 
            Enabled         =   0   'False
            Object.Visible         =   0   'False
            Key             =   "Restart"
            Object.ToolTipText     =   "5354"
         EndProperty
         BeginProperty Button23 {66833FEA-8583-11D1-B16A-00C0F0283628} 
            Enabled         =   0   'False
            Key             =   "Scan"
            Object.ToolTipText     =   "5347"
         EndProperty
         BeginProperty Button24 {66833FEA-8583-11D1-B16A-00C0F0283628} 
            Enabled         =   0   'False
            Key             =   "Manual"
            Object.ToolTipText     =   "5403"
         EndProperty
         BeginProperty Button25 {66833FEA-8583-11D1-B16A-00C0F0283628} 
            Enabled         =   0   'False
            Object.Visible         =   0   'False
            Key             =   "OptionExp"
            Object.ToolTipText     =   "1061"
         EndProperty
      EndProperty
      Begin VB.FileListBox FileLanguage 
         Height          =   285
         Left            =   7560
         TabIndex        =   2
         Top             =   0
         Visible         =   0   'False
         Width           =   495
      End
      Begin VB.Data Data1 
         Caption         =   "Data1"
         Connect         =   "Access"
         DatabaseName    =   "F:\DEVIO\Bd_Access\DevioStudio.mdb"
         DefaultCursorType=   0  'DefaultCursor
         DefaultType     =   2  'UseODBC
         Exclusive       =   0   'False
         Height          =   345
         Left            =   8160
         Options         =   0
         ReadOnly        =   0   'False
         RecordsetType   =   1  'Dynaset
         RecordSource    =   ""
         Top             =   0
         Visible         =   0   'False
         Width           =   1140
      End
   End
   Begin MSComctlLib.StatusBar sbStatusBar 
      Align           =   2  'Align Bottom
      Height          =   270
      Left            =   0
      TabIndex        =   0
      Top             =   4350
      Width           =   10200
      _ExtentX        =   17992
      _ExtentY        =   476
      _Version        =   393216
      BeginProperty Panels {8E3867A5-8586-11D1-B16A-00C0F0283628} 
         NumPanels       =   4
         BeginProperty Panel1 {8E3867AB-8586-11D1-B16A-00C0F0283628} 
            Alignment       =   1
            AutoSize        =   2
            Object.Width           =   3519
            MinWidth        =   3528
         EndProperty
         BeginProperty Panel2 {8E3867AB-8586-11D1-B16A-00C0F0283628} 
            Alignment       =   1
            AutoSize        =   2
         EndProperty
         BeginProperty Panel3 {8E3867AB-8586-11D1-B16A-00C0F0283628} 
            Alignment       =   1
         EndProperty
         BeginProperty Panel4 {8E3867AB-8586-11D1-B16A-00C0F0283628} 
            Alignment       =   1
            AutoSize        =   2
            Object.Visible         =   0   'False
            Object.Width           =   0
            MinWidth        =   5292
            Picture         =   "frmMain.frx":0442
            Object.Tag             =   "5242"
         EndProperty
      EndProperty
   End
   Begin MSComDlg.CommonDialog dlgCommonDialog 
      Left            =   960
      Top             =   1350
      _ExtentX        =   847
      _ExtentY        =   847
      _Version        =   393216
   End
   Begin MSComctlLib.ImageList imlToolbarIcons 
      Left            =   3120
      Top             =   2040
      _ExtentX        =   1005
      _ExtentY        =   1005
      BackColor       =   -2147483643
      ImageWidth      =   16
      ImageHeight     =   16
      MaskColor       =   12632256
      _Version        =   393216
      BeginProperty Images {2C247F25-8591-11D1-B16A-00C0F0283628} 
         NumListImages   =   31
         BeginProperty ListImage1 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "frmMain.frx":0894
            Key             =   "New"
         EndProperty
         BeginProperty ListImage2 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "frmMain.frx":09A6
            Key             =   "Open"
         EndProperty
         BeginProperty ListImage3 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "frmMain.frx":0AB8
            Key             =   "Save"
         EndProperty
         BeginProperty ListImage4 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "frmMain.frx":0BCA
            Key             =   "Print"
         EndProperty
         BeginProperty ListImage5 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "frmMain.frx":0CDC
            Key             =   "Cut"
         EndProperty
         BeginProperty ListImage6 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "frmMain.frx":0DEE
            Key             =   "Copy"
         EndProperty
         BeginProperty ListImage7 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "frmMain.frx":0F00
            Key             =   "Paste"
         EndProperty
         BeginProperty ListImage8 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "frmMain.frx":1012
            Key             =   "Bold"
         EndProperty
         BeginProperty ListImage9 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "frmMain.frx":1124
            Key             =   "Italic"
         EndProperty
         BeginProperty ListImage10 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "frmMain.frx":1236
            Key             =   "Underline"
         EndProperty
         BeginProperty ListImage11 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "frmMain.frx":1348
            Key             =   "Left"
         EndProperty
         BeginProperty ListImage12 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "frmMain.frx":145A
            Key             =   "Center"
         EndProperty
         BeginProperty ListImage13 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "frmMain.frx":156C
            Key             =   "Right"
         EndProperty
         BeginProperty ListImage14 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "frmMain.frx":167E
            Key             =   "Build"
         EndProperty
         BeginProperty ListImage15 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "frmMain.frx":1AD0
            Key             =   "Soft"
         EndProperty
         BeginProperty ListImage16 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "frmMain.frx":1DEA
            Key             =   "Data"
         EndProperty
         BeginProperty ListImage17 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "frmMain.frx":1F44
            Key             =   "Route"
         EndProperty
         BeginProperty ListImage18 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "frmMain.frx":2396
            Key             =   "Inhib"
         EndProperty
         BeginProperty ListImage19 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "frmMain.frx":27E8
            Key             =   "Acq"
         EndProperty
         BeginProperty ListImage20 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "frmMain.frx":2B02
            Key             =   "Export"
         EndProperty
         BeginProperty ListImage21 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "frmMain.frx":2F54
            Key             =   "Import"
         EndProperty
         BeginProperty ListImage22 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "frmMain.frx":33A6
            Key             =   "MultiImport"
         EndProperty
         BeginProperty ListImage23 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "frmMain.frx":3C80
            Key             =   "Scan"
         EndProperty
         BeginProperty ListImage24 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "frmMain.frx":3F9A
            Key             =   "Restart"
         EndProperty
         BeginProperty ListImage25 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "frmMain.frx":42B4
            Key             =   "Stop"
         EndProperty
         BeginProperty ListImage26 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "frmMain.frx":45CE
            Key             =   "Start"
         EndProperty
         BeginProperty ListImage27 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "frmMain.frx":48E8
            Key             =   "Exploit"
         EndProperty
         BeginProperty ListImage28 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "frmMain.frx":4C02
            Key             =   "Manual"
         EndProperty
         BeginProperty ListImage29 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "frmMain.frx":4F1C
            Key             =   "Evt"
         EndProperty
         BeginProperty ListImage30 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "frmMain.frx":5236
            Key             =   "OptionExp"
         EndProperty
         BeginProperty ListImage31 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "frmMain.frx":5550
            Key             =   "Connect"
         EndProperty
      EndProperty
   End
   Begin VB.Menu mnuProjet 
      Caption         =   "1000"
      Begin VB.Menu mnuNewProjet 
         Caption         =   "1001"
         Shortcut        =   ^P
      End
      Begin VB.Menu mnuOpenProjet 
         Caption         =   "1002"
         Shortcut        =   ^O
      End
      Begin VB.Menu mnuSaveAsProjet 
         Caption         =   "1037"
         Shortcut        =   ^S
      End
      Begin VB.Menu mnuRestore 
         Caption         =   "5016"
         Shortcut        =   ^R
      End
      Begin VB.Menu mnuFileBar6 
         Caption         =   "-"
      End
      Begin VB.Menu mnuCompiler 
         Caption         =   "1026"
      End
      Begin VB.Menu menuDvoOpen 
         Caption         =   "5768"
         Visible         =   0   'False
      End
      Begin VB.Menu mnuFileBar1 
         Caption         =   "-"
         Visible         =   0   'False
      End
      Begin VB.Menu mnuPrintProjet 
         Caption         =   "1006"
         Visible         =   0   'False
      End
      Begin VB.Menu mnuFileBar3 
         Caption         =   "-"
      End
      Begin VB.Menu menuProject 
         Caption         =   ""
         Index           =   0
         Visible         =   0   'False
      End
      Begin VB.Menu mnuFileBar5 
         Caption         =   "-"
      End
      Begin VB.Menu mnuExitProjet 
         Caption         =   "1007"
         Shortcut        =   ^Q
      End
   End
   Begin VB.Menu mnuEdit 
      Caption         =   "1013"
      Begin VB.Menu MenuEdit 
         Caption         =   "1004"
      End
      Begin VB.Menu MenuExploit 
         Caption         =   "1063"
      End
      Begin VB.Menu MenuAdd 
         Caption         =   "1001"
      End
      Begin VB.Menu menuAlarm 
         Caption         =   "1010"
      End
      Begin VB.Menu MenuDel 
         Caption         =   "1003"
      End
      Begin VB.Menu MenuEditSep 
         Caption         =   "-"
      End
      Begin VB.Menu MenuCopy 
         Caption         =   "1011"
      End
      Begin VB.Menu MenuPaste 
         Caption         =   "1012"
      End
   End
   Begin VB.Menu mnuParam 
      Caption         =   "5459"
      Begin VB.Menu mnuLogiel 
         Caption         =   "1025"
      End
      Begin VB.Menu mnuRoutage 
         Caption         =   "1009"
      End
      Begin VB.Menu MnuInhibe 
         Caption         =   "5230"
      End
      Begin VB.Menu MnuConnection 
         Caption         =   "5723"
      End
      Begin VB.Menu MnuAcquisition 
         Caption         =   "5647"
      End
      Begin VB.Menu MnuAdrBaseSnmp 
         Caption         =   "5414"
         Visible         =   0   'False
      End
      Begin VB.Menu mnuExploit 
         Caption         =   "5660"
      End
   End
   Begin VB.Menu mnuOutils 
      Caption         =   "1024"
      Begin VB.Menu mnuDonnees 
         Caption         =   "5200"
      End
      Begin VB.Menu MnuModele 
         Caption         =   "5208"
         Begin VB.Menu MnuExporter 
            Caption         =   "5209"
         End
         Begin VB.Menu MnuImporter 
            Caption         =   "5210"
         End
         Begin VB.Menu MnuMultiImport 
            Caption         =   "5692"
         End
      End
      Begin VB.Menu MnuAffecteFamille 
         Caption         =   "5408"
      End
      Begin VB.Menu menuToolSep1 
         Caption         =   "-"
      End
      Begin VB.Menu menuDvoImport 
         Caption         =   "5749"
      End
      Begin VB.Menu menuSOClient 
         Caption         =   "5769"
      End
      Begin VB.Menu menuTranslate 
         Caption         =   "5565"
         Begin VB.Menu menuLanguage 
            Caption         =   ""
            Index           =   0
         End
      End
   End
   Begin VB.Menu mnuExploiter 
      Caption         =   "1063"
      Visible         =   0   'False
      Begin VB.Menu mnuOptionExp 
         Caption         =   "1061"
         Enabled         =   0   'False
         Visible         =   0   'False
      End
      Begin VB.Menu mnuStart 
         Caption         =   "5353"
         Enabled         =   0   'False
      End
      Begin VB.Menu mnuStop 
         Caption         =   "5352"
         Enabled         =   0   'False
      End
      Begin VB.Menu mnuRestart 
         Caption         =   "5354"
         Enabled         =   0   'False
      End
      Begin VB.Menu mnuSuivi 
         Caption         =   "5347"
         Enabled         =   0   'False
      End
      Begin VB.Menu mnuActiviteEntite 
         Caption         =   "5403"
         Enabled         =   0   'False
      End
      Begin VB.Menu mnuSuiviEvt 
         Caption         =   "5460"
         Enabled         =   0   'False
         Begin VB.Menu mnucPause2 
            Caption         =   "5382"
         End
         Begin VB.Menu mnucArretEvt2 
            Caption         =   "5383"
         End
         Begin VB.Menu separateur22 
            Caption         =   "-"
         End
         Begin VB.Menu mnucFiltreFamille2 
            Caption         =   "5385"
         End
         Begin VB.Menu mnucFiltreEntite2 
            Caption         =   "5386"
         End
         Begin VB.Menu separateur32 
            Caption         =   "-"
         End
         Begin VB.Menu mnucClearListe2 
            Caption         =   "5395"
         End
      End
      Begin VB.Menu menuAlarms 
         Caption         =   "5818"
         Enabled         =   0   'False
      End
   End
   Begin VB.Menu mnuWindow 
      Caption         =   "1016"
      WindowList      =   -1  'True
      Begin VB.Menu mnuWindowCascade 
         Caption         =   "1018"
      End
      Begin VB.Menu mnuWindowTileHorizontal 
         Caption         =   "1019"
      End
      Begin VB.Menu mnuWindowTileVertical 
         Caption         =   "1020"
      End
      Begin VB.Menu SepWindow 
         Caption         =   "-"
      End
      Begin VB.Menu mnuViewToolbar 
         Caption         =   "1014"
         Checked         =   -1  'True
      End
      Begin VB.Menu mnuViewStatusBar 
         Caption         =   "1015"
         Checked         =   -1  'True
      End
      Begin VB.Menu SepWindow2 
         Caption         =   "-"
      End
      Begin VB.Menu menuWindowClassic 
         Caption         =   "5776"
      End
      Begin VB.Menu menuWindowDedicated 
         Caption         =   "5777"
         Checked         =   -1  'True
      End
   End
   Begin VB.Menu mnuHelp 
      Caption         =   "1021"
      Begin VB.Menu mnuHelpSearchForHelpOn 
         Caption         =   "1022"
      End
      Begin VB.Menu mnuHelpAbout 
         Caption         =   "1023"
      End
   End
   Begin VB.Menu menuDebug 
      Caption         =   "DEBUG"
      Visible         =   0   'False
      Begin VB.Menu menuTestRecovery 
         Caption         =   "Test Recovery"
      End
   End
   Begin VB.Menu mnucPrinc 
      Caption         =   "&ContextPrinc"
      Visible         =   0   'False
      Begin VB.Menu mnucmodifier 
         Caption         =   "1004"
         Shortcut        =   ^M
      End
      Begin VB.Menu mnucexploiter 
         Caption         =   "1063"
         Shortcut        =   ^E
      End
      Begin VB.Menu mnucnouveau 
         Caption         =   "1001"
         Shortcut        =   ^N
      End
      Begin VB.Menu mnucalarm 
         Caption         =   "1010"
         Shortcut        =   ^A
      End
      Begin VB.Menu mnucsupprimer 
         Caption         =   "1003"
         Shortcut        =   +{DEL}
      End
      Begin VB.Menu separateur 
         Caption         =   "-"
      End
      Begin VB.Menu mnuccopier 
         Caption         =   "1011"
         Shortcut        =   ^C
      End
      Begin VB.Menu mnuccoller 
         Caption         =   "1012"
         Shortcut        =   ^V
      End
   End
   Begin VB.Menu mnucEvt 
      Caption         =   "&ContextEvt"
      Visible         =   0   'False
      Begin VB.Menu mnucPause 
         Caption         =   "5382"
      End
      Begin VB.Menu mnucArretEvt 
         Caption         =   "5383"
      End
      Begin VB.Menu separateur2 
         Caption         =   "-"
      End
      Begin VB.Menu mnucFiltreFamille 
         Caption         =   "5385"
      End
      Begin VB.Menu mnucFiltreEntite 
         Caption         =   "5386"
      End
      Begin VB.Menu separateur3 
         Caption         =   "-"
      End
      Begin VB.Menu mnucClearListe 
         Caption         =   "5395"
      End
   End
End
Attribute VB_Name = "frmMain"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Private Declare Function SendMessage Lib "user32" Alias "SendMessageA" (ByVal hWnd As Long, ByVal wMsg As Long, ByVal wParam As Long, ByVal lParam As Any) As Long
Const EM_UNDO = &HC7
Private Declare Function OSWinHelp% Lib "user32" Alias "WinHelpA" (ByVal hWnd&, ByVal HelpFile$, ByVal wCommand%, dwData As Any)

Const MAX_LIST_PROJECT = 5


Private Sub MDIForm_Load()
Dim Retour As Integer
Dim stUnzip As DEVIOEXPUNZIP
Dim ProjetAOuvrir As String
Dim bExiste As Boolean
Dim ChNomProjet  As String
Dim bRetour  As Boolean
Dim iIndex As Integer
Dim m As Menu
Dim rs As Recordset

    DllLoadResStrings Me
    Me.sbStatusBar.Panels(4).Text = DllLoadResString(CLng(5242))
        
    Me.Left = GetSetting(App.Title, "Settings", "MainLeft", 1000)
    Me.Top = GetSetting(App.Title, "Settings", "MainTop", 1000)
    Me.Width = GetSetting(App.Title, "Settings", "MainWidth", 6500)
    Me.Height = GetSetting(App.Title, "Settings", "MainHeight", 6500)
    
    'modification des zones date/heure en dynamique dans la barre de status pour eviter conflits de fusion avec SVN
    Me.sbStatusBar.Panels(2).style = sbrDate
    Me.sbStatusBar.Panels(3).style = sbrTime
    
    '@@CT multilangue
    'If G_szCurrentLanguage <> "" Then
        'creation de la liste des langues
        Me.FileLanguage.Path = App.Path
        Me.FileLanguage.Pattern = App.EXEName & LANGUAGE_FILES & "*" & LANGUAGE_EXT
        If Me.FileLanguage.ListCount > 0 Then
            For iIndex = 0 To Me.FileLanguage.ListCount - 1
                If iIndex <> 0 Then
                    'rajout d'une ligne
                    Load Me.menuLanguage(iIndex)
                End If
                'nom du menu
                Me.menuLanguage(iIndex).Caption = Mid(Me.FileLanguage.List(iIndex), Len(App.EXEName) + Len(LANGUAGE_FILES) + 1, Len(Me.FileLanguage.List(iIndex)) - Len(App.EXEName) - Len(LANGUAGE_FILES) - Len(LANGUAGE_EXT))
                Me.menuLanguage(iIndex).Checked = False
                'coche de la langue chargee
                If Me.menuLanguage(iIndex).Caption = G_szCurrentLanguage Then
                    Me.menuLanguage(iIndex).Checked = True
                End If
            Next iIndex
        Else
            Me.menuTranslate.Enabled = False
        End If
    'Else
    '    Me.menuTranslate.Enabled = False
    'End If
    
    
    If (G_usFctDevioStudio = FCT_EXPLOITATION) Then
        G_lFreqLecture = DEF_FREQ_LECTURE
        mnuExploiter.Visible = True
        G_MaxProjetOuvert = MAX_PROJET_OUV_EXP
    Else
        G_MaxProjetOuvert = MAX_PROJET_OUV_DEV
    End If
   
    G_CheminBaseGen = App.Path & CH_BACKSLASH & CH_BASEGEN
    G_CheminBaseOri = App.Path & CH_BACKSLASH & CH_BASEORI
    G_CheminIconBt = App.Path & CH_BACKSLASH & CH_ICONE
    
    'chargement des icones
    For iIndex = 1 To Me.tbToolBar.Buttons.COUNT
        If Me.tbToolBar.Buttons(iIndex).style <> tbrSeparator Then
            If Me.tbToolBar.Buttons(iIndex).Key <> "" Then
                Me.tbToolBar.Buttons(iIndex).Image = Me.tbToolBar.Buttons(iIndex).Key
            End If
        End If
    Next iIndex
    
    'ouverture de la BD Gen
    On Error GoTo ErreurConnectBD
    Set G_DbDevioStudio = OpenDatabase(G_CheminBaseGen)
    On Error GoTo 0
    
    'lecture de la version de la base
    On Error GoTo ErrorVersion
    Set rs = G_DbDevioStudio.OpenRecordset(TDB_VERSION_DEVIO)
    On Error GoTo 0
    
    If rsCount(rs) = 1 Then
        G_iVersionDB = rs(COL_VERSION)
    Else
        GoTo ErrorVersion
    End If
    
    If G_iVersionDB <> CURRENT_DB_VERSION Then
        GoTo ErrorVersion
    End If
    
    'deplacements des tables de "type" (3): creation
    'CreateTableTypeCard
    'CreateTableTypeData
    'CreateTableTypeLinkIC
    
    'si mode sans logo
    If (G_bNoLogo = True) Then
        'pas d'item a propos
        Me.mnuHelpAbout.Visible = False
    End If

    'si mode RDSSTUDIO
    If (G_bRdsStudio = True) Then
        'Titre de la fen main = Configurateur
        Me.Caption = DllLoadResString(CLng(5468))
    End If
    
    'si titre specifique
    If (G_szApplicationTitle <> "") Then
        Me.Caption = G_szApplicationTitle
    End If
    
    'si mode exploitation
    If (G_usFctDevioStudio = FCT_EXPLOITATION) Then
        'Titre de la fen main = Exploitation
        ' en exploitation
        Me.Caption = Me.Caption & CHAINE_ESPACE & DllLoadResString(CLng(5481))
    End If

    'si lancement sans -ZIP ou sans -FILE
    If (G_CheminFicZip = CHAINE_VIDE) Then
        'charger dans le menu les derniers projets ouverts
        Call ChargeMenuProjet
        Me.Show
        If (G_bNoLogo = False) Then
            frmSplash.Show vbModeless
            frmSplash.Refresh
        End If
    Else
        Me.mnuNewProjet.Enabled = False
        Me.mnuOpenProjet.Enabled = False
        Me.mnuSaveAsProjet.Enabled = False
        Me.mnuFileBar3.Visible = False
        
        'on ouvre le fichier pour savoir si il existe
        On Error GoTo ErreurOuvFic
        Open (G_CheminFicZip) For Input As #1
        On Error GoTo 0
        bExiste = True
        Close #1
        GoTo Suite
        
ErreurOuvFic:
bExiste = False
Suite:
        'calcul du nb de caract pour retirer l'extension
        lngori = Len(G_CheminFicZip)
        lng = lngori
        bTrouve = False
        While ((lng > 0) And (bTrouve = False))
            c = Mid(G_CheminFicZip, lng, 1)
            If (c = CH_POINT) Then
                bTrouve = True
            End If
            lng = lng - 1
        Wend
        lngAretirer = lngori - lng
        'retirer l'ext du chemin fichier
        ChaineTmp = Mid(G_CheminFicZip, 1, (Len(G_CheminFicZip) - lngAretirer))
        
        'extraire le nom du projets
        bTrouve = False
        chTmp2 = ChaineTmp
        usLng = Len(chTmp2)
        usInd = usLng
        While (usInd > 0) And (bTrouve = False)
            c = Mid(chTmp2, usInd, 1)
            If (c = CH_BACKSLASH) Then
                bTrouve = True
            End If
            usInd = usInd - 1
        Wend
        chTmp2 = Mid(G_CheminFicZip, 1, usInd)
        
        ChNomProjet = Mid(G_CheminFicZip, usInd + 2, usLng)
        
        'calcul du nb de caract pour retirer l'extension
        lngori = Len(ChNomProjet)
        lng = lngori
        bTrouve = False
        While ((lng > 0) And (bTrouve = False))
            c = Mid(ChNomProjet, lng, 1)
            If (c = CH_POINT) Then
                bTrouve = True
            End If
            lng = lng - 1
        Wend
        lngAretirer = lngori - lng
        'retirer l'ext du chemin fichier
        ChNomProjet = Mid(ChNomProjet, 1, Len(ChNomProjet) - lngAretirer)
        
        'CT24/01/06: traite l'extension por savoir si c'est un zip ou une base
        'visiblement pour tous les cas, c'est un zip
        If Right(G_CheminFicZip, lngAretirer) = EXT_PRO Then
            G_ExtFicZip = EXT_PRO
        Else
            G_ExtFicZip = EXT_ZIP
        End If
        
        If (bExiste = True) Then
            'si ZIP
            If G_ExtFicZip = EXT_ZIP Then
                'on supprime d'abord le rep unzip
                RepACreer = App.Path & CH_BACKSLASH & CH_REPPROJETUNZIP
                DeleteAFolder (RepACreer)
                
                'creation du rep unzip
                CreateAFolder (RepACreer)
                
                'creation du rep projet
                RepAOuvrir = App.Path & CH_BACKSLASH & CH_REPPROJETUNZIP _
                            & CH_BACKSLASH & ChNomProjet
                
                stUnzip.pszFicCible = CH_ETOILE & CH_POINT & CH_ETOILE
                stUnzip.pszRepCible = RepACreer & CH_BACKSLASH
                stUnzip.pszRepFicZip = G_CheminFicZip
                Retour = DevIOEXPVBUnzip(stUnzip)
                If (Retour = DEVIO_RETOUR_OK) Then
                    ProjetAOuvrir = RepAOuvrir & CH_BACKSLASH & ChNomProjet & EXT_PRO
                    Call OuvProjet(ProjetAOuvrir)
                Else
                    'bRetour = DevIODBVBFinProg()
                    'Unload Me
                    'End
                    GoTo EndDevio
                End If
                
            Else
                'ext .pro
                Call OuvProjet(G_CheminFicZip)
            End If
            
        Else
            'si ZIP
            If G_ExtFicZip = EXT_ZIP Then
                bRetour = CreationNouveauProjetZip(ChNomProjet)
                If (bRetour = False) Then
                    'bRetour = DevIODBVBFinProg()
                    'Unload Me
                    'End
                    GoTo EndDevio
                End If
            Else
                '.pro
                'creation de la base: copy des fichiers .pro et .mdb
                bRetour = fsoCopyFile(G_CheminBaseOri & EXT_PRO, G_CheminFicZip)
                If bRetour = True Then
                    bRetour = fsoCopyFile(G_CheminBaseOri & EXT_MDB, Mid(G_CheminFicZip, 1, Len(G_CheminFicZip) - Len(EXT_PRO)) & EXT_MDB)
                    If bRetour = True Then
                        Call OuvProjet(G_CheminFicZip)
                    Else
                        MsgBox DllLoadResString(5605) & Chr(13) & G_CheminFicZip, vbCritical, App.EXEName
                        bRetour = False
                        'bRetour = DevIODBVBFinProg()
                        'Unload Me
                        'End
                        GoTo EndDevio
                    End If
                Else
                    MsgBox DllLoadResString(5605) & Chr(13) & G_CheminFicZip, vbCritical, App.EXEName
                    bRetour = False
                    'bRetour = DevIODBVBFinProg()
                    'Unload Me
                    'End
                    GoTo EndDevio
                End If
            
            End If
        End If
        
    End If
    
    GoTo Normal:
    
ErreurConnectBD:
'Msg d'erreur Impossible de se connecter à la BD
msg = DllLoadResString(CLng(5003)) & G_CheminBaseGen
titre = "Error"
style = vbOKOnly + vbCritical
reponse = MsgBox(msg, style, titre)
'bRetour = DevIODBVBFinProg()
'Unload Me
'End
GoTo EndDevio

ErrorVersion:
    MsgBox DllLoadResString(5107), vbCritical
    GoTo EndDevio

EndDevio:
    bRetour = DevIODBVBTRFinProg()
    Unload Me
    End


Normal:
End Sub

Private Sub MDIForm_Terminate()
Dim bRetour As Boolean
    'decharge les DLL Proto
    For i = 0 To G_MaxProjetOuvert
        For Y = 0 To 50
            If (G_TabProjets(i).stProto(Y).NomProtoDLL <> CHAINE_VIDE) Then
                Retour = DevIOProtoVBDechargementDLL(G_TabProjets(i).stProto(Y).NomProtoDLL)
            End If
        Next Y
    Next i
    bRetour = DevIODBVBTRFinProg()
    
    'decharge la langue
    FreeDllLanguage G_hLoadedLanguage
    
    Unload frmSplash
    End
End Sub

Private Sub MDIForm_Unload(Cancel As Integer)
    If Me.WindowState <> vbMinimized Then
        SaveSetting App.Title, "Settings", "MainLeft", Me.Left
        SaveSetting App.Title, "Settings", "MainTop", Me.Top
        SaveSetting App.Title, "Settings", "MainWidth", Me.Width
        SaveSetting App.Title, "Settings", "MainHeight", Me.Height
    End If
    Unload frmSplash
End Sub

Private Sub MenuAdd_Click()
    Call mnucnouveau_Click
End Sub

Private Sub MenuAlarm_Click()
    Call mnucalarm_Click
End Sub

Private Sub menuAlarms_Click()
    If (G_ComptProjet > 0) Then
        FormAlarmsExp.Show vbModal
    End If
End Sub

Private Sub MenuCopy_Click()
    Call mnuccopier_Click
End Sub

Private Sub MenuDel_Click()
    Call mnucsupprimer_Click
End Sub

Private Sub menuDvoImport_Click()
    
    If (G_ComptProjet > 0) Then
        sDvoImport.bOpen = False
        sDvoImport.szRepCompile = G_TabProjets(G_IndProjetSelect).szRepCompile
        sDvoImport.NomProjet = G_TabProjets(G_IndProjetSelect).NomProjet
        FormDvoImport.Show vbModal
    Else
        Call menuDvoOpen_Click
    End If
    
End Sub

Private Sub MenuEdit_Click()
    Call mnucmodifier_Click
End Sub

Private Sub MenuExploit_Click()
    Call mnucexploiter_Click
End Sub

'@@CT multilangue
Private Sub menuLanguage_Click(Index As Integer)
Dim bRetour As Boolean
Dim iIndex As Integer

    'si changement de langue
    If Me.menuLanguage(Index).Checked = False Then
        'liberation du precedent language
        FreeDllLanguage G_hLoadedLanguage
        'sauve le langage demande
        bRetour = WriteLanguage(App.Path & "\" & LANGUAGE_INI, Me.menuLanguage(Index).Caption)
        
        'si Ok
        If bRetour = True Then
            'charge la nouvelle langue
            bRetour = LoadLanguage(App.Path, Me.menuLanguage(Index).Caption)
            If bRetour = True Then
                'si la langue a pu etre changee
                If G_szCurrentLanguage = Me.menuLanguage(Index).Caption Then
                    'rechargement de l'aide
                    App.HelpFile = App.Path & CH_BACKSLASH & App.EXEName & CH_HELP & G_szCurrentLanguage & HELP_EXT
                    
                    'verifier si fichier d'aide present
                    If (Not (VerifFichierExiste(App.HelpFile))) Then
                        'fichier d'aide pas present
                        msg = DllLoadResString(CLng(5150)) & Chr(13) & App.HelpFile
                        titre = DllLoadResString(CLng(5001))
                        style = vbOKOnly + vbError
                        reponse = MsgBox(msg, style, titre)
                        
                        App.HelpFile = ""
                    End If
                    
                    'decoches
                    For iIndex = 0 To Me.menuLanguage.COUNT - 1
                        Me.menuLanguage(iIndex).Checked = False
                    Next iIndex
                    
                    'coche
                    Me.menuLanguage(Index).Checked = True
                    
                    'recharge la fenetre principale
                    DllLoadResStrings Me
                    
                    'recharge les projets
                    Call LoadResProjectTree
                    
                    If G_ComptProjet > 0 Then
                        For iIndex = 0 To G_MaxProjetOuvert
                            If G_TabProjets(iIndex).CheminComplet <> CHAINE_VIDE Then
                                'rechargement langue du projet
                                DllLoadResStrings G_TabProjets(iIndex).frmD
                                'maj arbre
                                G_TabProjets(iIndex).frmD.MajArbre (iIndex)
                                'effacement tableau
                                G_TabProjets(iIndex).frmD.ClearListe
                                
                                'tableau d'exploitation
                                If (G_usFctDevioStudio = FCT_EXPLOITATION) Then
                                    G_TabProjets(iIndex).frmD.LanguageListEvt
                                End If
                                
                                'dechargement des activeX (IE) qui seront recharges si necessaire
                                UnloadActiveX CInt(iIndex), True
                                
                                'dechargement des activeX appl ext
                                ApplExtExit (iIndex)
                            End If
                        Next iIndex
                        
                        
                    End If
                End If
            Else
                MsgBox DllLoadResString(5576) & Me.menuLanguage(Index).Caption, vbCritical, App.EXEName
                'menu devient inaccessible
                'Me.menuLanguage(Index).Enabled = False
            End If
        End If
    End If
    
End Sub


Private Sub MenuPaste_Click()
    Call mnuccoller_Click
End Sub

Private Sub menuProject_Click(Index As Integer)
    Call OuvProjet(menuProject(Index).Caption)
End Sub

Private Sub menuSOClient_Click()
    If (G_ComptProjet > 0) Then
        Call FileSOClient
    End If
End Sub

Private Sub menuTestRecovery_Click()
    If (G_ComptProjet > 0) Then
        usRetour = DevIODBVBTRInitConfiguration(G_TabProjets(G_IndProjetSelect).szRepCompile)
        usRetour = DevioDBVBRecoveryIndexes
    End If
End Sub

Private Sub menuWindowClassic_Click()
    
    If Me.menuWindowClassic.Checked = True Then
        Me.menuWindowClassic.Checked = False
        Me.menuWindowDedicated.Checked = True
    Else
        Me.menuWindowClassic.Checked = True
        Me.menuWindowDedicated.Checked = False
    End If
        
    G_bWindowClasic = Me.menuWindowClassic.Checked
    
End Sub

Private Sub menuWindowDedicated_Click()

    If Me.menuWindowDedicated.Checked = True Then
        Me.menuWindowDedicated.Checked = False
        Me.menuWindowClassic.Checked = True
    Else
        Me.menuWindowDedicated.Checked = True
        Me.menuWindowClassic.Checked = False
    End If
        
    G_bWindowClasic = Me.menuWindowClassic.Checked
    
End Sub

Private Sub MnuAcquisition_Click()
    'si au moins un projet d'ouvert
    If (G_ComptProjet > 0) Then
        FrmAcquisition.Show vbModal
    End If
End Sub

Private Sub MnuConnection_Click()
    'si au moins un projet d'ouvert
    If (G_ComptProjet > 0) Then
        FrmConnection.Show vbModal
    End If
End Sub

Private Sub MnuAdrBaseSnmp_Click()
    'si au moins un projet d'ouvert
    If (G_ComptProjet > 0) Then
        FrmAdrSnmp.Show vbModal
    End If
End Sub

Private Sub MnuAffecteFamille_Click()
    'si au moins un projet d'ouvert
    If (G_ComptProjet > 0) Then
        FrmAffecteFamille.Show vbModal
    End If

End Sub

Private Sub mnucArretEvt2_Click()
    'si au moins un projet d'ouvert
    If (G_ComptProjet > 0) Then
        Call mnucArretEvt_Click
    End If

End Sub

Private Sub mnucClearListe2_Click()
    'si au moins un projet d'ouvert
    If (G_ComptProjet > 0) Then
        Call mnucClearListe_Click
    End If
End Sub

Private Sub mnuccoller_Click()
    'si au moins un projet d'ouvert
    If (G_ComptProjet > 0) Then
        G_TabProjets(G_IndProjetSelect).frmD.Coller
    End If

End Sub

Private Sub mnuccopier_Click()
    'si au moins un projet d'ouvert
    If (G_ComptProjet > 0) Then
        G_TabProjets(G_IndProjetSelect).frmD.Copier
    End If

End Sub



Private Sub mnucFiltreEntite2_Click()
    'si au moins un projet d'ouvert
    If (G_ComptProjet > 0) Then
        Call mnucFiltreEntite_Click
    End If

End Sub

Private Sub mnucFiltreFamille2_Click()
    'si au moins un projet d'ouvert
    If (G_ComptProjet > 0) Then
        Call mnucFiltreFamille_Click
    End If

End Sub

Private Sub mnucmodifier_Click()
    'si au moins un projet d'ouvert
    If (G_ComptProjet > 0) Then
        G_TabProjets(G_IndProjetSelect).frmD.Modifier
    End If

End Sub

Private Sub mnucexploiter_Click()
    'si au moins un projet d'ouvert
    If (G_ComptProjet > 0) Then
        G_TabProjets(G_IndProjetSelect).frmD.Exploiter
    End If

End Sub

Private Sub mnucnouveau_Click()
    'si au moins un projet d'ouvert
    If (G_ComptProjet > 0) Then
        G_TabProjets(G_IndProjetSelect).frmD.Nouveau
    End If

End Sub

Private Sub mnucalarm_Click()
    'si au moins un projet d'ouvert
    If (G_ComptProjet > 0) Then
        G_TabProjets(G_IndProjetSelect).frmD.NewAlarm
    End If

End Sub

Private Sub mnuCompiler_Click()
    'si au moins un projet d'ouvert
    If (G_ComptProjet > 0) Then
        FrmConfCompile.Show vbModal
    End If
End Sub

Private Sub mnucPause_Click()
    'si au moins un projet d'ouvert
    If (G_ComptProjet > 0) Then
        If (G_TabProjets(G_IndProjetSelect).frmD.TimerMsgInfo = True) Then
            G_TabProjets(G_IndProjetSelect).frmD.TimerMsgInfo = False
            G_TabProjets(G_IndProjetSelect).frmD.TimerPauseMsgInfo = True
        Else
            G_TabProjets(G_IndProjetSelect).frmD.TimerMsgInfo = True
        End If
    End If
End Sub
Private Sub mnucFiltreFamille_Click()
    'si au moins un projet d'ouvert
    If (G_ComptProjet > 0) Then
        FrmEvtFiltreFamille.Show vbModal
    End If
End Sub

Private Sub mnucFiltreEntite_Click()
    'si au moins un projet d'ouvert
    If (G_ComptProjet > 0) Then
        FrmEvtFiltreEntite.Show vbModal
    End If
End Sub

Private Sub mnucArretEvt_Click()
'@@ BG ne pas definir le type integer car sinon pas pris en compte
' dans la DLL
Dim iAffEvt
    'si au moins un projet d'ouvert
    If (G_ComptProjet > 0) Then
        If (G_bAffEvt) Then
            G_bAffEvt = False
            iAffEvt = 0
        Else
            G_bAffEvt = True
            iAffEvt = 1
        End If
        Retour = DevIOEXPVBAffEvt(iAffEvt)
    End If
End Sub


Private Sub mnucClearListe_Click()
    'si au moins un projet d'ouvert
    If (G_ComptProjet > 0) Then
        G_TabProjets(G_IndProjetSelect).frmD.ListEvt.ListItems.Clear
    End If
End Sub


Private Sub mnucPause2_Click()
    'si au moins un projet d'ouvert
    If (G_ComptProjet > 0) Then
        Call mnucPause_Click
    End If

End Sub

Private Sub mnucsupprimer_Click()
    'si au moins un projet d'ouvert
    If (G_ComptProjet > 0) Then
        G_TabProjets(G_IndProjetSelect).frmD.Supp
    End If

End Sub

Private Sub mnuDonnees_Click()
    'si au moins un projet d'ouvert
    If (G_ComptProjet > 0) Then
        'aucun filtre
        G_TabProjets(G_IndProjetSelect).usCptIDListe = 0
        G_szFiltreSup = CHAINE_VIDE
        G_szDonneesSel = CHAINE_VIDE
        G_usModeListeEntite = MODE_LISTE_ENTITE
        FrmListeEntite.Show vbModal
    End If
End Sub

Private Sub MnuExporter_Click()
    'si au moins un projet d'ouvert
    If (G_ComptProjet > 0) Then
        FrmExportModele.Show vbModal
    End If
End Sub

Private Sub MnuImporter_Click()
    'si au moins un projet d'ouvert
    If (G_ComptProjet > 0) Then
        FrmImportModele.Show vbModal
    End If
End Sub

Private Sub MnuInhibe_Click()
    'si au moins un projet d'ouvert
    If (G_ComptProjet > 0) Then
        FrmInhib.Show vbModal
    End If
End Sub

Private Sub mnuLogiel_Click()
    FrmListeSoft.Show vbModal
End Sub

Private Sub MnuMultiImport_Click()
    'si au moins un projet d'ouvert
    If (G_ComptProjet > 0) Then
        frmMultiImport.Show vbModal
    End If
End Sub

Private Sub mnuRestart_Click()
'
End Sub

Private Sub mnuRestore_Click()
Dim szFolder As String
Dim iAnswer As Integer

    szFolder = App.Path
    
    'retirer le rep bin pour avoir le rep de base
    For iIndex = Len(szFolder) To 1 Step -1
        If Mid(szFolder, iIndex, 1) = CH_BACKSLASH Then
            szFolder = Mid(szFolder, 1, iIndex - 1)
            Exit For
        End If
    Next iIndex
    
    Me.dlgCommonDialog.Flags = cdlOFNFileMustExist
    Me.dlgCommonDialog.DialogTitle = DllLoadResString(CLng(5044))
    Me.dlgCommonDialog.Filter = "Projet DevioStudio (*" & EXT_PRO & ")|*" & EXT_PRO & ""
    Me.dlgCommonDialog.DefaultExt = EXT_PRO
    Me.dlgCommonDialog.CancelError = False
    Me.dlgCommonDialog.FileName = ""
    Me.dlgCommonDialog.InitDir = szFolder
    
    If fsoExistsFolder(Me.dlgCommonDialog.InitDir & CH_BACKSLASH & CH_DEFREPPROJET) = True Then
        Me.dlgCommonDialog.InitDir = Me.dlgCommonDialog.InitDir & CH_BACKSLASH & CH_DEFREPPROJET
    End If
    
    Me.dlgCommonDialog.ShowOpen
    
    If Me.dlgCommonDialog.FileName <> "" Then
        iAnswer = MsgBox(DllLoadResString(5076) & Chr(13) & DllLoadResString(5077), vbQuestion + vbOKCancel)
        If iAnswer = vbOK Then
            G_bRestore = True
            Call OuvProjet(Me.dlgCommonDialog.FileName)
            G_bRestore = False
        End If
    End If

End Sub

Private Sub mnuRoutage_Click()
    'si au moins un projet d'ouvert
    If (G_ComptProjet > 0) Then
        FrmRouteur.Show vbModal
    End If
End Sub

Private Sub mnuExploit_Click()
    'si au moins un projet d'ouvert
    If (G_ComptProjet > 0) Then
        FrmExploit.Show vbModal
    End If
End Sub

Private Sub mnuStart_Click()
    'si au moins un projet d'ouvert
    If (G_ComptProjet > 0) Then
        Call StartServer
    End If
End Sub

Private Sub mnuStop_Click()
    'si au moins un projet d'ouvert
    If (G_ComptProjet > 0) Then
        Call StopServer
    End If
End Sub

Private Sub mnuSuivi_Click()
    'si au moins un projet d'ouvert
    If (G_ComptProjet > 0) Then
        FrmListeSurv.Show vbModal
    End If
End Sub
Private Sub mnuActiviteEntite_Click()
    'si au moins un projet d'ouvert
    If (G_ComptProjet > 0) Then
        FrmActiviteEntite.Show vbModal
    End If
End Sub

Private Sub mnuOptionExp_Click()
    'si au moins un projet d'ouvert
    If (G_ComptProjet > 0) Then
        FrmOptionsExp.Show vbModal
    End If
End Sub

Private Sub mnuSuiviEvt_Click()
    If (G_TabProjets(G_IndProjetSelect).frmD.TimerMsgInfo.Enabled = True) Then
        'pause
        fMainForm.mnucPause2.Caption = DllLoadResString(5382)
    Else
        'lecture
        fMainForm.mnucPause2.Caption = DllLoadResString(5461)
    End If
    
    If (G_bAffEvt = True) Then
        'arret evt
        fMainForm.mnucArretEvt2.Caption = DllLoadResString(5383)
    Else
        'lecture evt
        fMainForm.mnucArretEvt2.Caption = DllLoadResString(5384)
    End If

End Sub

Private Sub mnuEdit_Click()
    If (G_ComptProjet > 0) Then
        Call ParamEditMenu(G_TabProjets(G_IndProjetSelect).frmD.lvListView.ListItems.COUNT)
    Else
        Me.MenuExploit.Enabled = False
        Me.MenuEdit.Enabled = False
        Me.MenuAdd.Enabled = False
        Me.menuAlarm.Enabled = False
        Me.MenuDel.Enabled = False
        Me.MenuCopy.Enabled = False
        Me.MenuPaste.Enabled = False
    End If
End Sub

Private Sub tbToolBar_ButtonClick(ByVal Button As MSComctlLib.Button)

    On Error Resume Next
    
    'Select Case Button.Key
        'Case ICO_NEW
            'mnuNewProjet_Click
        'Case ICO_OPEN
            'mnuOpenProjet_Click
        'Case ICO_SAVE
            'mnuSaveAsProjet_Click
        'Case ICO_PRINT
            'mnuPrintProjet_Click
        'Case ICO_SOFT
            'mnuLogiel_Click
        'Case ICO_BUILD
            'mnuCompiler_Click
        'Case ICO_DATA
            'mnuDonnees_Click
        'Case ICO_ROUTE
            'mnuRoutage_Click
        'Case ICO_INHIB
            'mnuInhibe_Click
        'Case ICO_ACQ
            'mnuAcquisition_Click
        'Case ICO_EXPORT
            'mnuExporter_Click
        'Case ICO_IMPORT
            'mnuImporter_Click
        'Case ICO_EVT
            'mnuAffecteFamille_Click
        'Case ICO_START
            'mnuStart_Click
        'Case ICO_STOP
            'mnuStop_Click
        'Case ICO_RESTART
            'mnuRestart_Click
        'Case ICO_SCAN
            'mnuSuivi_Click
        'Case ICO_MANUAL
            'mnuActiviteEntite_Click
        'Case ICO_EXPLOIT
            'mnuExploit_Click
        'Case ICO_CUT
            'mnuEditCut_Click
        'Case ICO_COPY
            'mnuEditCopy_Click
        'Case ICO_PASTE
            'mnuEditPaste_Click
        'Case ICO_OPTION
            'mnuOptionExp_Click
        'Case Else
    'End Select
    
    Select Case Button.Index
        Case BUTTON_NEW
            mnuNewProjet_Click
        Case BUTTON_OPEN
            mnuOpenProjet_Click
        Case BUTTON_SAVE
            mnuSaveAsProjet_Click
        Case BUTTON_PRINT
            mnuPrintProjet_Click
        Case BUTTON_SOFT
            mnuLogiel_Click
        Case BUTTON_BUILD
            mnuCompiler_Click
        Case BUTTON_DATA
            mnuDonnees_Click
        Case BUTTON_ROUTE
            mnuRoutage_Click
        Case BUTTON_INHIB
            MnuInhibe_Click
        Case BUTTON_CONNECT
            MnuConnection_Click
        Case BUTTON_ACQ
            MnuAcquisition_Click
        Case BUTTON_EXPORT
            MnuExporter_Click
        Case BUTTON_IMPORT
            MnuImporter_Click
        Case BUTTON_MULTIIMPORT
            MnuMultiImport_Click
        Case BUTTON_EVT
            MnuAffecteFamille_Click
        Case BUTTON_START
            mnuStart_Click
        Case BUTTON_STOP
            mnuStop_Click
        Case BUTTON_RESTART
            mnuRestart_Click
        Case BUTTON_SCAN
            mnuSuivi_Click
        Case BUTTON_MANUAL
            mnuActiviteEntite_Click
        Case BUTTON_EXPLOIT
            mnuExploit_Click
        Case BUTTON_CUT
            mnuEditCut_Click
        Case BUTTON_COPY
            mnuEditCopy_Click
        Case BUTTON_PASTE
            mnuEditPaste_Click
        Case BUTTON_OPTION
            mnuOptionExp_Click
        Case Else
    End Select
    
End Sub

Private Sub mnuHelpAbout_Click()
    'frmAbout.Show vbModal, Me
    G_bAbout = True
    On Error Resume Next
    frmSplash.Show vbModal
    
    G_bAbout = False
End Sub

Private Sub mnuHelpSearchForHelpOn_Click()
    Dim nRet As Integer
    Dim objHelp As CHelp

    'S'il n'y a pas de fichier d'aide pour le projet, afficher un message à l'utilisateur
    'afin de définir le fichier d'aide de votre application dans le
    'dialogue des propriétés du projet
    If Len(App.HelpFile) = 0 Then
        'Msg : Impossible d'afficher le sommaire de l'Aide. Aucune Aide n'est associée à ce projet.
        msg = DllLoadResString(CLng(5240))
        titre = DllLoadResString(CLng(5202))
        style = vbOKOnly + vbInformation
        reponse = MsgBox(msg, style, titre)
    Else
        Set objHelp = New CHelp
        Call objHelp.Show(App.HelpFile, "W1")
        Set objHelp = Nothing
'
'        On Error Resume Next
'        nRet = OSWinHelp(Me.hwnd, App.HelpFile, 261, 0)
'        If Err Then
'            MsgBox Err.Description
'        End If
    End If

End Sub

Private Sub mnuHelpContents_Click()
    Dim nRet As Integer


    'S'il n'y a pas de fichier d'aide pour le projet, afficher un message à l'utilisateur
    'afin de définir le fichier d'aide de votre application dans le
    'dialogue des propriétés du projet
    If Len(App.HelpFile) = 0 Then
        MsgBox "Impossible d'afficher le sommaire de l'Aide. Aucune Aide n'est associée à ce projet.", vbInformation, Me.Caption
    Else
        On Error Resume Next
        nRet = OSWinHelp(Me.hWnd, App.HelpFile, 3, 0)
        If Err Then
            MsgBox Err.Description
        End If
    End If

End Sub


Private Sub mnuWindowArrangeIcons_Click()
    Me.Arrange vbArrangeIcons
End Sub

Private Sub mnuWindowTileVertical_Click()
    Me.Arrange vbTileVertical
End Sub

Private Sub mnuWindowTileHorizontal_Click()
    Me.Arrange vbTileHorizontal
End Sub

Private Sub mnuWindowCascade_Click()
    Me.Arrange vbCascade
End Sub




Private Sub mnuViewStatusBar_Click()
    mnuViewStatusBar.Checked = Not mnuViewStatusBar.Checked
    sbStatusBar.Visible = mnuViewStatusBar.Checked
End Sub

Private Sub mnuViewToolbar_Click()
    mnuViewToolbar.Checked = Not mnuViewToolbar.Checked
    tbToolBar.Visible = mnuViewToolbar.Checked
End Sub

Private Sub mnuEditPasteSpecial_Click()
    'À faire: Ajouter le code de 'mnuEditPasteSpecial_Click'.
    MsgBox "Ajouter le code de 'mnuEditPasteSpecial_Click'."
End Sub

Private Sub mnuEditPaste_Click()
    On Error Resume Next
    ActiveForm.rtfText.SelRTF = Clipboard.GetText

End Sub

Private Sub mnuEditCopy_Click()
    On Error Resume Next
    Clipboard.SetText ActiveForm.rtfText.SelRTF

End Sub

Private Sub mnuEditCut_Click()
    On Error Resume Next
    Clipboard.SetText ActiveForm.rtfText.SelRTF
    ActiveForm.rtfText.SelText = vbNullString

End Sub

Private Sub mnuExitProjet_Click()
Dim bRetour  As Boolean
    'decharge les DLL Proto
    For i = 0 To G_MaxProjetOuvert
        For Y = 0 To 50
            If (G_TabProjets(i).stProto(Y).NomProtoDLL <> CHAINE_VIDE) Then
                Retour = DevIOProtoVBDechargementDLL(G_TabProjets(i).stProto(Y).NomProtoDLL)
            End If
        Next Y
    Next i
    Unload frmSplash
    
    If G_ComptProjet > 0 Then
        For i = 0 To G_MaxProjetOuvert
            If G_TabProjets(i).CheminComplet <> CHAINE_VIDE Then
                Unload G_TabProjets(i).frmD
            End If
        Next i
    End If
    
    bRetour = DevIODBVBTRFinProg()
    
    'decharge la langue
    FreeDllLanguage G_hLoadedLanguage
    End

End Sub


Private Sub mnuPrintProjet_Click()
    'Msg : Fct non traitée
    msg = DllLoadResString(CLng(5241))
    titre = DllLoadResString(CLng(5202))
    style = vbOKOnly + vbInformation
    reponse = MsgBox(msg, style, titre)

'@@@@@@@@@ a voir
'    On Error Resume Next
'    If ActiveForm Is Nothing Then Exit Sub
'
'
'    With dlgCommonDialog
'        .DialogTitle = "Imprimer"
'        .CancelError = True
'        .Flags = cdlPDReturnDC + cdlPDNoPageNums
'        If ActiveForm.rtfText.SelLength = 0 Then
'            .Flags = .Flags + cdlPDAllPages
'        Else
'            .Flags = .Flags + cdlPDSelection
'        End If
'        .ShowPrinter
'        If Err <> MSComDlg.cdlCancel Then
'            ActiveForm.rtfText.SelPrint .hDC
'        End If
'    End With

End Sub

Private Sub mnuSaveAsProjet_Click()

    If ActiveForm Is Nothing Then Exit Sub
    
    FrmSaveProjet.Show vbModal


End Sub

Private Sub mnuOpenProjet_Click()
Dim szFolder As String

    szFolder = App.Path
    
    'retirer le rep bin pour avoir le rep de base
    For iIndex = Len(szFolder) To 1 Step -1
        If Mid(szFolder, iIndex, 1) = CH_BACKSLASH Then
            szFolder = Mid(szFolder, 1, iIndex - 1)
            Exit For
        End If
    Next iIndex
    
    Me.dlgCommonDialog.Flags = cdlOFNFileMustExist
    Me.dlgCommonDialog.DialogTitle = DllLoadResString(CLng(5042))
    Me.dlgCommonDialog.Filter = "Projet DevioStudio (*" & EXT_PRO & ")|*" & EXT_PRO & ""
    Me.dlgCommonDialog.DefaultExt = EXT_PRO
    Me.dlgCommonDialog.CancelError = False
    Me.dlgCommonDialog.FileName = ""
    Me.dlgCommonDialog.InitDir = szFolder
    
    If fsoExistsFolder(Me.dlgCommonDialog.InitDir & CH_BACKSLASH & CH_DEFREPPROJET) = True Then
        Me.dlgCommonDialog.InitDir = Me.dlgCommonDialog.InitDir & CH_BACKSLASH & CH_DEFREPPROJET
    End If
    
    Me.dlgCommonDialog.ShowOpen
    
    If Me.dlgCommonDialog.FileName <> "" Then
        Call OuvProjet(Me.dlgCommonDialog.FileName)
    End If
    
End Sub

Private Sub menuDvoOpen_Click()
Dim szFolder As String
Dim iReturn As Integer
Dim szDvoMdb As String
Dim szMdb As String
Dim bOpen As Boolean
Dim iIndex As Integer

    szFolder = App.Path
    
    'retirer le rep bin pour avoir le rep de base
    For iIndex = Len(szFolder) To 1 Step -1
        If Mid(szFolder, iIndex, 1) = CH_BACKSLASH Then
            szFolder = Mid(szFolder, 1, iIndex - 1)
            Exit For
        End If
    Next iIndex
    
    Me.dlgCommonDialog.Flags = cdlOFNFileMustExist
    Me.dlgCommonDialog.DialogTitle = DllLoadResString(CLng(5042))
    Me.dlgCommonDialog.Filter = "Projet DevioStudio (*" & EXT_PRO & ")|*" & EXT_PRO & ""
    Me.dlgCommonDialog.DefaultExt = EXT_PRO
    Me.dlgCommonDialog.CancelError = False
    Me.dlgCommonDialog.FileName = ""
    Me.dlgCommonDialog.InitDir = szFolder
    
    If fsoExistsFolder(Me.dlgCommonDialog.InitDir & CH_BACKSLASH & CH_DEFREPPROJET) = True Then
        Me.dlgCommonDialog.InitDir = Me.dlgCommonDialog.InitDir & CH_BACKSLASH & CH_DEFREPPROJET
    End If
    
    Me.dlgCommonDialog.ShowOpen
    
    If Me.dlgCommonDialog.FileName <> "" Then
        bOpen = False
        
        For iIndex = 0 To G_MaxProjetOuvert
            If (G_TabProjets(iIndex).CheminComplet = Mid(Me.dlgCommonDialog.FileName, 1, (Len(Me.dlgCommonDialog.FileName) - Len(EXT_PRO)))) Then
                FormDvoImport.Show vbModal
                bOpen = True
            End If
        Next iIndex
        
        If bOpen = False Then
            sDvoImport.bOpen = True
            sDvoImport.NomProjet = Mid(Me.dlgCommonDialog.FileTitle, 1, Len(Me.dlgCommonDialog.FileTitle) - Len(EXT_PRO))
            sDvoImport.szRepCompile = Mid(Me.dlgCommonDialog.FileName, 1, Len(Me.dlgCommonDialog.FileName) - Len(Me.dlgCommonDialog.FileTitle)) & sDvoImport.NomProjet & BD
            sDvoImport.szFileImport = sDvoImport.NomProjet & EXT_DVO & EXT_MDB
            
            If (fsoCopyFile(sDvoImport.szRepCompile & CH_BACKSLASH & sDvoImport.NomProjet & EXT_MDB, sDvoImport.szRepCompile & CH_BACKSLASH & sDvoImport.szFileImport) = True) Then
                Me.MousePointer = vbHourglass
                fMainForm.sbStatusBar.Panels(4).Visible = True
                
                iReturn = VBDevioImportDvoMain(sDvoImport.szRepCompile, sDvoImport.szFileImport, True)
                
                Me.MousePointer = vbDefault
                fMainForm.sbStatusBar.Panels(4).Visible = False
                
                If iReturn = 0 Then
                    iAnswer = MsgBox(DllLoadResString(5766) & Chr(13) & Chr(13) & DllLoadResString(5767) & Chr(13) & DllLoadResString(5764), vbQuestion + vbYesNo, DllLoadResString(5750))
                    If iAnswer = vbYes Then
                        szDvoMdb = sDvoImport.szRepCompile & CH_BACKSLASH & sDvoImport.szFileImport
                        szMdb = sDvoImport.szRepCompile & CH_BACKSLASH & sDvoImport.NomProjet & EXT_MDB
                        If fsoCopyFile(szDvoMdb, szMdb) = False Then
                            Call MsgBox(DllLoadResString(5765), vbCritical, DllLoadResString(5750))
                        End If
                    End If
                    
                    Call fsoDeleteFile(sDvoImport.szRepCompile & CH_BACKSLASH & sDvoImport.szFileImport)
                    Call fsoDeleteFile(sDvoImport.szRepCompile & CH_BACKSLASH & CH_FILE_REPORT)
                    
                    Call OuvProjet(Me.dlgCommonDialog.FileName)
                    
                Else
                    Call MsgBox(DllLoadResString(5758), vbExclamation, DllLoadResString(5750))
                    FormDvoImport.Show vbModal
                End If
                
            Else
                Call MsgBox(DllLoadResString(5757), vbCritical, DllLoadResString(5750))
            End If
        End If
    End If
    
End Sub

Private Sub mnuNewProjet_Click()
    'si le nombre max de projet ouvert n'a pas été atteint
    If (G_ComptProjet < G_MaxProjetOuvert) Then
        FrmNewProjet.Show vbModal
        'charger dans le menu les derniers projets ouverts
        Call ChargeMenuProjet
    Else
        'Msg d'erreur Nb Max de projet ouvert
        msg = DllLoadResString(CLng(5004))
        titre = DllLoadResString(CLng(5001))
        style = vbOKOnly + vbCritical
        reponse = MsgBox(msg, style, titre)
    End If
End Sub

Private Sub TimerSplash_Timer()
    Unload frmSplash
    Me.TimerSplash.Enabled = False
    'Me.Show
End Sub
Sub ChargeMenuProjet()
    
    Texte = "SELECT * from " & TABLE_PROJETS & " ORDER BY " & COL_DATEOUV_PROJETS & " DESC "
    Set G_RstDevioStudio = _
    G_DbDevioStudio.OpenRecordset(Texte)
    cpt = G_RstDevioStudio.RecordCount
    If (cpt > 0) Then
        G_RstDevioStudio.MoveLast
        cpt = G_RstDevioStudio.RecordCount
        G_RstDevioStudio.MoveFirst
    End If
    For i = 1 To cpt
        'recupere le mnemo
        VntTempo = G_RstDevioStudio(COL_MNEMO_PROJETS)
        If IsNull(VntTempo) Then
            szMnemo = CHAINE_VIDE
        Else
            szMnemo = CStr(VntTempo)
        End If
        'recupere le path
        VntTempo = G_RstDevioStudio(COL_PATH_PROJETS)
        If IsNull(VntTempo) Then
            szPath = CHAINE_VIDE
        Else
            szPath = CStr(VntTempo)
        End If
        
        Select Case i
            Case 1
                Me.menuProject(i - 1).Visible = True
                Me.menuProject(i - 1).Caption = szPath & CH_BACKSLASH & szMnemo & EXT_PRO
            Case 2 To MAX_LIST_PROJECT
                On Error Resume Next
                Load Me.menuProject(i - 1)
                Me.menuProject(i - 1).Caption = szPath & CH_BACKSLASH & szMnemo & EXT_PRO
            Case Else
        End Select
        
        G_RstDevioStudio.MoveNext
    Next i

End Sub
Sub OuvProjet(chProjet As String)
Dim frmD As frmProjet
Dim bTrouve As Boolean
Dim LigneIDProjet As String
Dim LigneVersion As String
Dim LigneVersionBDBin As String
Dim LigneCheminBDBin As String
Dim szNomProjet As String
Dim szCheminProjet As String
Dim szCheminComplet As String
Dim VersionAPI As Long
Dim RevisionAPI As Long
Dim bContinuer As Boolean
Dim bReturn As Boolean
Dim szLine1 As String
Dim szLine2 As String
Dim szLine3 As String

    'si le nombre max de projet ouvert n'a pas été atteint
    If (G_ComptProjet < G_MaxProjetOuvert) Then

        'recupere l'ID du projet et la version API dans le fichier EXT_PRO
        On Error GoTo ErreurOuvFic
        Open chProjet For Input Shared As #1
        On Error GoTo 0
        
        On Error Resume Next
        Input #1, szLine1
        Input #1, szLine2
        Input #1, szLine3
        
        If szLine3 <> "" Then
            LigneVersionBDBin = szLine3
        Else
            If szLine1 = "" Then
                szLine1 = CH_ZERO
            End If
            LigneVersionBDBin = szLine1
        End If
        
        Close #1
        
        'verifier que la version de l'API correspond à la version du projet
        Retour = DevIODBVBTRGetRevision(RevisionAPI)
        Retour = DevIODBVBTRGetVersion(VersionAPI)
        LigneVersionApi = CStr(VersionAPI) & CH_POINT & CStr(RevisionAPI)
        
        bContinuer = True
        
        If (bContinuer) Then
        
             'retirer l'ext du chemin fichier
             ChaineTmp = Mid(chProjet, 1, (Len(chProjet) - 4))
            
             'verifie que le projet n'est pas deja ouvert
             ' ET trouver un emplacement libre
             bTrouve = False
             For i = 0 To G_MaxProjetOuvert
                 If (G_TabProjets(i).CheminComplet = ChaineTmp) Then
                    MsgBox DllLoadResString(5074) & Chr(13) & chProjet, vbExclamation
                     Exit Sub
                 End If
                 If (G_TabProjets(i).CheminComplet = CHAINE_VIDE) And (bTrouve = False) Then
                     G_IndProjetSelect = i
                     bTrouve = True
                 End If
             Next i
             
             If G_bRestore = True Then
                If fsoFileExists(ChaineTmp & EXT_BAK) = True Then
                    bReturn = fsoCopyFile(ChaineTmp & EXT_BAK, ChaineTmp & EXT_MDB)
                    If bReturn = False Then
                        MsgBox DllLoadResString(5078), vbCritical
                    End If
                Else
                    MsgBox DllLoadResString(5075) & Chr(13) & chProjet, vbExclamation
                End If
             End If
             
             'retirer le nom du projet pour avoir le rep du projet
             bTrouve = False
             chTmp2 = ChaineTmp
             usLng = Len(chTmp2)
             usInd = usLng
             While (usInd > 0) And (bTrouve = False)
                 c = Mid(chTmp2, usInd, 1)
                 If (c = CH_BACKSLASH) Then
                     bTrouve = True
                 End If
                 usInd = usInd - 1
             Wend
             chTmp2 = Mid(chProjet, 1, usInd)
             
             ChNomProjet = Mid(chProjet, usInd + 2, usLng)
             ChNomProjet = Mid(ChNomProjet, 1, Len(ChNomProjet) - 4)
             
             G_TabProjets(G_IndProjetSelect).CheminComplet = ChaineTmp
             G_TabProjets(G_IndProjetSelect).Chemin = chTmp2
             G_TabProjets(G_IndProjetSelect).NomProjet = ChNomProjet
             G_TabProjets(G_IndProjetSelect).szLigneVersionAPI = LigneVersionApi
             G_TabProjets(G_IndProjetSelect).lLigneVersionBDBin = CLng(LigneVersionBDBin)
             G_TabProjets(G_IndProjetSelect).bModif = False
             
             LigneCheminBDBin = G_TabProjets(G_IndProjetSelect).CheminComplet & BD
             
             'si version ZIP (.zip)
             If (G_CheminFicZip <> CHAINE_VIDE And G_ExtFicZip = EXT_ZIP) Then
                G_TabProjets(G_IndProjetSelect).szRepCompileOld = LigneCheminBDBin
                G_TabProjets(G_IndProjetSelect).szRepCompile = _
                                App.Path & CH_BACKSLASH & CH_REPPROJETUNZIP & _
                                CH_BACKSLASH & ChNomProjet & CH_BACKSLASH & ChNomProjet & BD
                G_TabProjets(G_IndProjetSelect).CheminInterv = _
                                App.Path & CH_BACKSLASH & CH_REPPROJETUNZIP & _
                                CH_BACKSLASH & ChNomProjet & CH_BACKSLASH & ChNomProjet & INTERV
                G_TabProjets(G_IndProjetSelect).CheminScript = _
                                App.Path & CH_BACKSLASH & CH_REPPROJETUNZIP & _
                                CH_BACKSLASH & ChNomProjet & CH_BACKSLASH & ChNomProjet & REPSCRIPT
                                
             Else
                G_TabProjets(G_IndProjetSelect).szRepCompileOld = CHAINE_VIDE
                G_TabProjets(G_IndProjetSelect).szRepCompile = LigneCheminBDBin
                
                G_TabProjets(G_IndProjetSelect).CheminInterv = _
                                G_TabProjets(G_IndProjetSelect).Chemin & _
                                CH_BACKSLASH & ChNomProjet & INTERV
                G_TabProjets(G_IndProjetSelect).CheminScript = _
                                G_TabProjets(G_IndProjetSelect).Chemin & _
                                CH_BACKSLASH & ChNomProjet & REPSCRIPT
             End If
             'ouverture de la fenetre
             Set G_TabProjets(G_IndProjetSelect).frmD = New frmProjet
             G_TabProjets(G_IndProjetSelect).frmD.Caption = G_TabProjets(G_IndProjetSelect).CheminComplet
             G_ComptProjet = G_ComptProjet + 1
             G_TabProjets(G_IndProjetSelect).frmD.Show
             
             fMainForm.sbStatusBar.Panels(1).Text = CHAINE_VIDE
             'mettre a jour la date d'ouverture du projet dans la BD DevioStudio
             'enregistrer le projet dans la base deviostudio
             Texte = "SELECT * FROM " & TABLE_PROJETS & " WHERE " _
                     & COL_MNEMO_PROJETS & ISLIKE & ChNomProjet & """" _
                     & " AND " & COL_PATH_PROJETS & ISLIKE & G_TabProjets(G_IndProjetSelect).Chemin & """"
             Set G_RstDevioStudio = _
             G_DbDevioStudio.OpenRecordset(Texte)
             cpt = G_RstDevioStudio.RecordCount
             If (cpt > 0) Then
                 G_RstDevioStudio.MoveLast
                 G_RstDevioStudio.Edit
                 G_RstDevioStudio(COL_DATEOUV_PROJETS) = Date & CHAINE_ESPACE & Time
                 'Maj dans la table
                 G_RstDevioStudio.Update
             Else
                 'enregistrer dans la base deviostudio
                 Set G_RstDevioStudio = _
                 G_DbDevioStudio.OpenRecordset(TABLE_PROJETS)
                 G_RstDevioStudio.AddNew
                 G_RstDevioStudio(COL_MNEMO_PROJETS) = ChNomProjet
                 G_RstDevioStudio(COL_DESCRIPTION_PROJETS) = CHAINE_VIDE
                 G_RstDevioStudio(COL_PATH_PROJETS) = G_TabProjets(G_IndProjetSelect).Chemin
                 G_RstDevioStudio(COL_DATEOUV_PROJETS) = Date & CHAINE_ESPACE & Time
                 G_RstDevioStudio(COL_DATECREATION_PROJETS) = Date & CHAINE_ESPACE & Time
                 'Maj dans la table
                 G_RstDevioStudio.Update
             End If
             If (G_CheminFicZip = CHAINE_VIDE) Then
                'charger dans le menu les derniers projets ouverts
                Call ChargeMenuProjet
             End If
        End If
    Else
        'Msg d'erreur Nb Max de projet ouvert
        msg = DllLoadResString(CLng(5004))
        titre = DllLoadResString(CLng(5001))
        style = vbOKOnly + vbCritical
        reponse = MsgBox(msg, style, titre)
    End If
        
    GoTo fin
    
ErreurOuvFic:
'Emettre un message d'erreur impossible d'ouvrir le fichier
msg = DllLoadResString(CLng(5150)) & chProjet
titre = DllLoadResString(CLng(5001))
style = vbOKOnly + vbCritical
reponse = MsgBox(msg, style, titre)
    
fin:

End Sub

Function CreationNouveauProjetZip(ChNomProjet As String)
    Dim frmD As frmProjet
    Dim bTrouve As Boolean
    Dim usIDProjets As Long
    Dim bContinnuer As Boolean
    Dim chFichierExiste As String
    Dim bProjetOuvert As Boolean
    Dim chRepInterv As String
    Dim chRepScript As String
    Dim VersionAPI As Long
    Dim RevisionAPI As Long
    Dim bRetour As Boolean
    
    bRetour = True
    If (ChNomProjet <> CHAINE_VIDE) Then
        'verifier si le champ mnemo ne comporte pas de carac interdit
        chTmp = ChNomProjet
        lng = Len(chTmp)
        If (VerifCaracMnemo(chTmp, lng)) Then
            'cretion du rep nomprojet
            If G_ExtFicZip = EXT_ZIP Then
                RepNomProjet = App.Path & CH_BACKSLASH & CH_REPPROJETUNZIP _
                        & CH_BACKSLASH & ChNomProjet
            Else
                RepNomProjet = Mid(G_CheminFicZip, 1, Len(G_CheminFicZip) - Len(ChNomProjet) - Len(EXT_PRO) - 1)
            End If
            
            CreateAFolder (RepNomProjet & "\")

            CheminProjet = RepNomProjet & CH_BACKSLASH & ChNomProjet
            
            'enregistrer le projet dans la base deviostudio
            Set G_RstDevioStudio = _
            G_DbDevioStudio.OpenRecordset(TABLE_PROJETS)
            G_RstDevioStudio.AddNew
            G_RstDevioStudio(COL_MNEMO_PROJETS) = ChNomProjet
            G_RstDevioStudio(COL_DESCRIPTION_PROJETS) = CHAINE_VIDE
            G_RstDevioStudio(COL_PATH_PROJETS) = RepNomProjet
            G_RstDevioStudio(COL_DATEOUV_PROJETS) = Date & CHAINE_ESPACE & Time
            G_RstDevioStudio(COL_DATECREATION_PROJETS) = Date & CHAINE_ESPACE & Time
            'Maj dans la table
            G_RstDevioStudio.Update
            
            'enregistrer le projet
            G_TabProjets(G_IndProjetSelect).CheminComplet = CheminProjet
            G_TabProjets(G_IndProjetSelect).NomProjet = ChNomProjet
            G_TabProjets(G_IndProjetSelect).Chemin = RepNomProjet
            
            'Call CopyAFile(G_CheminBaseOri & EXT_MDB, CheminProjet + EXT_MDB)
            Call CopyAFile(G_CheminBaseOri & EXT_PRO, CheminProjet + EXT_PRO)
            
            'enregistrer le numero d'ID du projet dans le fichier EXT_PRO
            Texte = "SELECT " & COL_ID_PROJETS & " FROM " & TABLE_PROJETS _
                    & " WHERE " & COL_MNEMO_PROJETS & ISLIKE & ChNomProjet & """" _
                    & " AND " & COL_PATH_PROJETS & ISLIKE & RepNomProjet & """"
            
            Set G_RstDevioStudio = _
            G_DbDevioStudio.OpenRecordset(Texte)
            cpt = G_RstDevioStudio.RecordCount
            usIDProjets = 0
            If (cpt > 0) Then
                G_RstDevioStudio.MoveLast
                'ID
                VntTempo = G_RstDevioStudio(COL_ID_PROJETS)
                If IsNull(VntTempo) Then
                    usIDProjets = 0
                Else
                    usIDProjets = CLng(VntTempo)
                End If
            End If
            'version + revision API Devio
            Retour = DevIODBVBTRGetRevision(RevisionAPI)
            Retour = DevIODBVBTRGetVersion(VersionAPI)
            LigneVersionApi = CStr(VersionAPI) & CH_POINT & CStr(RevisionAPI)
            
            On Error GoTo ErreurOuvFic
            Open (CheminProjet + EXT_PRO) For Output Shared As #1
            On Error GoTo 0
            'version BD bin
            Print #1, CH_ZERO
            Close #1
            
            G_TabProjets(G_IndProjetSelect).szLigneVersionAPI = LigneVersionApi
            
            'creation du rep db_bin
            RepBin = _
                        G_TabProjets(G_IndProjetSelect).Chemin _
                        & CH_BACKSLASH & ChNomProjet & BD
            CreateAFolder (RepBin)
            Call CopyAFile(G_CheminBaseOri & EXT_MDB, CheminProjet & BD & CH_BACKSLASH & ChNomProjet & EXT_MDB)
            
            'creation du rep pour les intervs
            G_TabProjets(G_IndProjetSelect).CheminInterv = _
                        G_TabProjets(G_IndProjetSelect).Chemin _
                        & CH_BACKSLASH & ChNomProjet & INTERV
            CreateAFolder (G_TabProjets(G_IndProjetSelect).CheminInterv)
            
            'creation du rep pour les scripts
            G_TabProjets(G_IndProjetSelect).CheminScript = _
                        G_TabProjets(G_IndProjetSelect).Chemin _
                        & CH_BACKSLASH & ChNomProjet & REPSCRIPT
            CreateAFolder (G_TabProjets(G_IndProjetSelect).CheminScript)
            
            G_TabProjets(G_IndProjetSelect).szRepCompile = _
                            App.Path & CH_BACKSLASH & CH_REPPROJETUNZIP & _
                            CH_BACKSLASH & ChNomProjet & CH_BACKSLASH & ChNomProjet & BD
            G_TabProjets(G_IndProjetSelect).CheminInterv = _
                            App.Path & CH_BACKSLASH & CH_REPPROJETUNZIP & _
                            CH_BACKSLASH & ChNomProjet & CH_BACKSLASH & ChNomProjet & INTERV
            G_TabProjets(G_IndProjetSelect).CheminScript = _
                            App.Path & CH_BACKSLASH & CH_REPPROJETUNZIP & _
                            CH_BACKSLASH & ChNomProjet & CH_BACKSLASH & ChNomProjet & REPSCRIPT
            
            'ouverture de la fenetre
            Set G_TabProjets(G_IndProjetSelect).frmD = New frmProjet
            G_TabProjets(G_IndProjetSelect).frmD.Caption = CheminProjet
            G_ComptProjet = G_ComptProjet + 1
            G_TabProjets(G_IndProjetSelect).frmD.Show
            
        Else
            'message d'erreur caract autorisés
            msg = DllLoadResString(CLng(5454))
            titre = DllLoadResString(CLng(5001))
            style = vbOKOnly + vbCritical
            reponse = MsgBox(msg, style, titre)
            bRetour = False
        End If

    Else
        'Msg d'erreur Le nom du projet doit etre renseigné
        msg = DllLoadResString(CLng(5455))
        titre = DllLoadResString(CLng(5001))
        style = vbOKOnly + vbCritical
        reponse = MsgBox(msg, style, titre)
        bRetour = False
    End If
    GoTo fin

ErreurOuvFic:
'Emettre un message d'erreur impossible d'ouvrir le fichier
msg = DllLoadResString(CLng(5150)) & (CheminProjet + EXT_PRO)
titre = DllLoadResString(CLng(5001))
style = vbOKOnly + vbCritical
reponse = MsgBox(msg, style, titre)
bRetour = False
fin:
    
CreationNouveauProjetZip = bRetour
End Function


