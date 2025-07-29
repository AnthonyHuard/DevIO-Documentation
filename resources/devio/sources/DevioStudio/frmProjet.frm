VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.1#0"; "MSCOMCTL.OCX"
Begin VB.Form frmProjet 
   BackColor       =   &H8000000E&
   Caption         =   "Projet1"
   ClientHeight    =   9630
   ClientLeft      =   165
   ClientTop       =   60
   ClientWidth     =   11010
   Icon            =   "frmProjet.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   MDIChild        =   -1  'True
   ScaleHeight     =   9630
   ScaleWidth      =   11010
   Begin VB.Timer TimerReCompil 
      Enabled         =   0   'False
      Interval        =   1000
      Left            =   2760
      Top             =   2760
   End
   Begin VB.Timer TimerVerifVersionBase 
      Enabled         =   0   'False
      Interval        =   1500
      Left            =   2655
      Top             =   750
   End
   Begin VB.PictureBox picSplitter2 
      BackColor       =   &H00808080&
      BorderStyle     =   0  'None
      FillColor       =   &H00808080&
      Height          =   72
      Left            =   2385
      ScaleHeight     =   32.658
      ScaleMode       =   0  'User
      ScaleWidth      =   16380
      TabIndex        =   5
      Top             =   3300
      Visible         =   0   'False
      Width           =   1575
   End
   Begin VB.Timer TimerPauseMsgInfo 
      Enabled         =   0   'False
      Interval        =   20000
      Left            =   2625
      Top             =   2055
   End
   Begin MSComctlLib.ListView ListEvt 
      Height          =   1770
      Left            =   195
      TabIndex        =   4
      Top             =   4095
      Visible         =   0   'False
      Width           =   7725
      _ExtentX        =   13626
      _ExtentY        =   3122
      LabelEdit       =   1
      LabelWrap       =   -1  'True
      HideSelection   =   0   'False
      FullRowSelect   =   -1  'True
      _Version        =   393217
      ForeColor       =   -2147483640
      BackColor       =   -2147483643
      BorderStyle     =   1
      Appearance      =   1
      NumItems        =   0
   End
   Begin VB.Timer TimerMsgInfo 
      Enabled         =   0   'False
      Interval        =   1000
      Left            =   2715
      Top             =   1305
   End
   Begin VB.PictureBox picSplitter 
      BackColor       =   &H00808080&
      BorderStyle     =   0  'None
      FillColor       =   &H00808080&
      Height          =   4800
      Left            =   7500
      ScaleHeight     =   2090.126
      ScaleMode       =   0  'User
      ScaleWidth      =   780
      TabIndex        =   2
      Top             =   285
      Visible         =   0   'False
      Width           =   72
   End
   Begin MSComctlLib.ListView lvListView 
      Height          =   4785
      Left            =   3840
      TabIndex        =   0
      Top             =   360
      Width           =   3105
      _ExtentX        =   5477
      _ExtentY        =   8440
      View            =   3
      LabelEdit       =   1
      MultiSelect     =   -1  'True
      LabelWrap       =   -1  'True
      HideSelection   =   0   'False
      FullRowSelect   =   -1  'True
      GridLines       =   -1  'True
      _Version        =   393217
      ForeColor       =   -2147483640
      BackColor       =   -2147483643
      BorderStyle     =   1
      Appearance      =   1
      NumItems        =   0
   End
   Begin MSComctlLib.TreeView tvTreeView 
      Height          =   4800
      Left            =   150
      TabIndex        =   1
      Top             =   180
      Width           =   2010
      _ExtentX        =   3545
      _ExtentY        =   8467
      _Version        =   393217
      HideSelection   =   0   'False
      Indentation     =   71
      LabelEdit       =   1
      LineStyle       =   1
      Style           =   7
      ImageList       =   "ImageListTree"
      BorderStyle     =   1
      Appearance      =   1
   End
   Begin MSComctlLib.ImageList ImageListTree 
      Left            =   2955
      Top             =   3300
      _ExtentX        =   1005
      _ExtentY        =   1005
      BackColor       =   -2147483643
      ImageWidth      =   16
      ImageHeight     =   16
      MaskColor       =   12632256
      _Version        =   393216
      BeginProperty Images {2C247F25-8591-11D1-B16A-00C0F0283628} 
         NumListImages   =   27
         BeginProperty ListImage1 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "frmProjet.frx":030A
            Key             =   ""
         EndProperty
         BeginProperty ListImage2 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "frmProjet.frx":075C
            Key             =   ""
         EndProperty
         BeginProperty ListImage3 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "frmProjet.frx":0A76
            Key             =   ""
         EndProperty
         BeginProperty ListImage4 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "frmProjet.frx":0D90
            Key             =   ""
         EndProperty
         BeginProperty ListImage5 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "frmProjet.frx":11E2
            Key             =   ""
         EndProperty
         BeginProperty ListImage6 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "frmProjet.frx":1634
            Key             =   ""
         EndProperty
         BeginProperty ListImage7 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "frmProjet.frx":1A86
            Key             =   ""
         EndProperty
         BeginProperty ListImage8 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "frmProjet.frx":1ED8
            Key             =   ""
         EndProperty
         BeginProperty ListImage9 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "frmProjet.frx":232A
            Key             =   ""
         EndProperty
         BeginProperty ListImage10 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "frmProjet.frx":2484
            Key             =   ""
         EndProperty
         BeginProperty ListImage11 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "frmProjet.frx":28D6
            Key             =   ""
         EndProperty
         BeginProperty ListImage12 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "frmProjet.frx":2D28
            Key             =   ""
         EndProperty
         BeginProperty ListImage13 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "frmProjet.frx":304A
            Key             =   ""
         EndProperty
         BeginProperty ListImage14 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "frmProjet.frx":349C
            Key             =   ""
         EndProperty
         BeginProperty ListImage15 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "frmProjet.frx":38EE
            Key             =   ""
         EndProperty
         BeginProperty ListImage16 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "frmProjet.frx":3D40
            Key             =   ""
         EndProperty
         BeginProperty ListImage17 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "frmProjet.frx":4192
            Key             =   ""
         EndProperty
         BeginProperty ListImage18 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "frmProjet.frx":45E4
            Key             =   ""
         EndProperty
         BeginProperty ListImage19 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "frmProjet.frx":4A36
            Key             =   ""
         EndProperty
         BeginProperty ListImage20 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "frmProjet.frx":4E88
            Key             =   ""
         EndProperty
         BeginProperty ListImage21 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "frmProjet.frx":52DA
            Key             =   ""
         EndProperty
         BeginProperty ListImage22 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "frmProjet.frx":55F4
            Key             =   ""
         EndProperty
         BeginProperty ListImage23 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "frmProjet.frx":590E
            Key             =   ""
         EndProperty
         BeginProperty ListImage24 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "frmProjet.frx":5C28
            Key             =   ""
         EndProperty
         BeginProperty ListImage25 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "frmProjet.frx":5F42
            Key             =   ""
         EndProperty
         BeginProperty ListImage26 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "frmProjet.frx":6D94
            Key             =   ""
         EndProperty
         BeginProperty ListImage27 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "frmProjet.frx":70AE
            Key             =   ""
         EndProperty
      EndProperty
   End
   Begin VB.Image imgSplitter2 
      Height          =   150
      Left            =   2040
      MousePointer    =   7  'Size N S
      Top             =   3930
      Visible         =   0   'False
      Width           =   1845
   End
   Begin VB.Image imgSplitter 
      Height          =   4785
      Left            =   3780
      MousePointer    =   9  'Size W E
      Top             =   -105
      Width           =   150
   End
   Begin VB.Label LabelTmp 
      Caption         =   "Label1"
      Height          =   285
      Left            =   2460
      TabIndex        =   3
      Top             =   240
      Visible         =   0   'False
      Width           =   765
   End
End
Attribute VB_Name = "frmProjet"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Const NAME_COLUMN = 0
Const TYPE_COLUMN = 1
Const SIZE_COLUMN = 2
Const DATE_COLUMN = 3

Const iLabelEditMnemo = lvwAutomatic
'Const iLabelEditMnemo = 0

Private Declare Function OSWinHelp% Lib "user32" Alias "WinHelpA" (ByVal hWnd&, ByVal HelpFile$, ByVal wCommand%, dwData As Any)
  
Dim mbMoving As Boolean
Dim mbMoving2 As Boolean
Const sglSplitLimit = 500
Dim M_bAcendant As Boolean
Dim M_TabLnkUF() As TableLnkEntite
Dim M_CptLnkUF As Long
Dim M_TabLnkContexte() As TableLnkEntite
Dim M_CptLnkContexte As Long
Dim M_TabLnkAbaque() As TableLnkEntite
Dim M_CptLnkAbaque As Long
Dim M_TabLnkHisto() As TableLnkEntite
Dim M_CptLnkHisto As Long


Private Sub Form_Activate()
Dim titre As String
Dim i As Integer

    'verifier si la fenetre acite correspond bien à l'ind du projet select.
    titre = Screen.ActiveForm.Caption
    fMainForm.sbStatusBar.Panels(1).Text = CHAINE_VIDE
    If (G_TabProjets(G_IndProjetSelect).CheminComplet = titre) Then
    Else
        'retrouver l'indice de la fen select.
        For i = 0 To G_MaxProjetOuvert
            'si on trouve le titre dans le tab projet
            If (G_TabProjets(i).CheminComplet = titre) Then
                'nouveau indice
                G_IndProjetSelect = i
                Exit For
            End If
        Next i
    End If
    
End Sub

Private Sub Form_Load()
Dim Texte As String
Dim cpt As Integer
Dim i As Integer
Dim msg As String
Dim reponse As Integer
Dim FichierTmp As String
Dim bRetour As Boolean
Dim MessageInfo As String
Dim iIndex As Integer
Dim szMdb As String
Dim szOldMdb As String
Dim iVersion As Integer
Dim iAnswer As Integer
Dim szDvoMdb As String

    DllLoadResStrings Me
    
    G_TabProjets(G_IndProjetSelect).lCptActiveXExecuter = 0
    G_TabProjets(G_IndProjetSelect).iOldIndTreeView = 1
    G_TabProjets(G_IndProjetSelect).iCountApplExt = 0
    ReDim Preserve G_TabProjets(G_IndProjetSelect).sListApplExt(G_TabProjets(G_IndProjetSelect).iCountApplExt)
    
    M_bAcendant = False
    G_bAffEvt = True
    Set imIcones = ImageListTree.ListImages
    MessageInfo = CH_INIT
    
    szMdb = G_TabProjets(G_IndProjetSelect).CheminComplet & BD & CH_BACKSLASH & G_TabProjets(G_IndProjetSelect).NomProjet + EXT_MDB
    szOldMdb = G_TabProjets(G_IndProjetSelect).CheminComplet & EXT_MDB
    
    If fsoFileExists(szOldMdb) = True Then
        'creation du db_bin au cas ou
        Call fsoCreateFolder(G_TabProjets(G_IndProjetSelect).CheminComplet & BD)
        'deplacement de l'ancien fichier
        Call fsoDeleteFile(szMdb)
        If fsoMoveFile(szOldMdb, szMdb) = True Then
            MsgBox DllLoadResString(5652) & Chr(13) & DllLoadResString(5653), vbInformation
            G_TabProjets(G_IndProjetSelect).bMustCompil = True
        End If
    End If
    
    szDvoMdb = G_TabProjets(G_IndProjetSelect).CheminComplet & BD & CH_BACKSLASH & G_TabProjets(G_IndProjetSelect).NomProjet & EXT_DVO & EXT_MDB
    If fsoFileExists(szDvoMdb) = True Then
        iAnswer = MsgBox(DllLoadResString(5762) & Chr(13) & DllLoadResString(5763) & Chr(13) & DllLoadResString(5764), vbQuestion + vbYesNo)
        If iAnswer = vbYes Then
            If fsoCopyFile(szDvoMdb, szMdb) = False Then
                Call MsgBox(DllLoadResString(5765), vbCritical, DllLoadResString(5750))
            End If
        End If
        
        Call fsoDeleteFile(szDvoMdb)
    End If
    
    On Error GoTo ErreurConnectBD
    'Set G_TabProjets(G_IndProjetSelect).DbProjet = OpenDatabase(G_TabProjets(G_IndProjetSelect).CheminComplet + EXT_MDB)
    Set G_TabProjets(G_IndProjetSelect).DbProjet = OpenDatabase(szMdb)
    On Error GoTo 0
    
    'maj version 5.6 à 5.7
    'Call MajVersion5_6_A_X_X
    
    'Maj de la BD
    iVersion = CheckVersionTableDB
    
    For iIndex = iVersion To CURRENT_DB_VERSION
        Call UpdateTableDB(iIndex, szMdb)
    Next iIndex
    
    If iVersion < CURRENT_DB_VERSION Then
        Call UpdateVersionTableDB(CURRENT_DB_VERSION)
    End If
    
    'maj de la table projet
    Texte = "SELECT * FROM " & TABLE_PROJETS _
            & " WHERE " & COL_MNEMO_PROJETS & ISLIKE & G_TabProjets(G_IndProjetSelect).NomProjet & """" _
            & " AND " & COL_PATH_PROJETS & ISLIKE & G_TabProjets(G_IndProjetSelect).Chemin & """"
    Set G_RstDevioStudio = _
    G_DbDevioStudio.OpenRecordset(Texte)
    cpt = G_RstDevioStudio.RecordCount
    If cpt > 0 Then
        'existant
        G_RstDevioStudio.MoveLast
        G_RstDevioStudio.Edit
        G_RstDevioStudio(COL_DATEOUV_PROJETS) = Date & CHAINE_ESPACE & Time
        G_RstDevioStudio(COL_PATH_PROJETS) = G_TabProjets(G_IndProjetSelect).Chemin
        G_RstDevioStudio.Update
    Else
        'inexistant
        Set G_RstDevioStudio = _
        G_DbDevioStudio.OpenRecordset(TABLE_PROJETS)
        G_RstDevioStudio.AddNew
        G_RstDevioStudio(COL_MNEMO_PROJETS) = CStr(G_TabProjets(G_IndProjetSelect).NomProjet)
        G_RstDevioStudio(COL_PATH_PROJETS) = CStr(G_TabProjets(G_IndProjetSelect).Chemin)
        G_RstDevioStudio(COL_DATEOUV_PROJETS) = Date & CHAINE_ESPACE & Time
    End If
    
    Call MajArbre(G_IndProjetSelect)
    'init du tableau proto
    For i = 0 To 50
        G_TabProjets(G_IndProjetSelect).stProto(i).NomProtoDLL = CHAINE_VIDE
        G_TabProjets(G_IndProjetSelect).stProto(i).lIDInterfEq = 0
    Next i
    Call ChargeDLLProto
    'si version exploitation lancement du server
    If (G_usFctDevioStudio = FCT_EXPLOITATION) Then
        G_bAffListeEvt = True
        ListEvt.Visible = True
        imgSplitter2.Visible = True
        Call InitListeEvt
        fMainForm.mnuStart.Enabled = True
        fMainForm.tbToolBar.Buttons(BUTTON_START).Enabled = True
        fMainForm.mnuOptionExp.Enabled = True
        'fMainForm.tbToolBar.Buttons(BUTTON_OPTION).Enabled = True
        G_bFiltreEntite = False
    End If
    fMainForm.sbStatusBar.Panels(4).Text = DllLoadResString(CLng(5412))
    fMainForm.sbStatusBar.Panels(4).Visible = True
    'destruction du fichier tmp
    FichierTmp = App.Path & CH_BACKSLASH & G_TabProjets(G_IndProjetSelect).NomProjet & EXT_TMP
    DeleteAFile (FichierTmp)
    fMainForm.sbStatusBar.Panels(4).Visible = False
    fMainForm.sbStatusBar.Panels(4).Text = DllLoadResString(CLng(5242))
    
    'creation des colonnes du tableau
    For i = 1 To MAX_COL_TAB_PROJECT
        Me.lvListView.ColumnHeaders.Add , , CHAINE_VIDE
        
        'memo des tailles des colonnes (defaut) en fonction des type d'entite
        For iIndex = 0 To MAX_ENTITE
            G_TabProjets(G_IndProjetSelect).sColumnProject(iIndex).iSize(i) = Me.lvListView.ColumnHeaders.Item(i).Width
        Next iIndex
    Next i
    'si nouveau projet
    If (G_bNouveauProjet = True) Then
        'compiler la nouvelle BD
        G_iCompileFull = Checked
        Call FrmCompile.CreationBDTR
        Unload FrmCompile
        G_iCompileFull = Unchecked
        G_bNouveauProjet = False
    End If
    
    'copie de secours de la base ouverte en mode developpement
    If G_usFctDevioStudio = FCT_DEVELLOPPEMENT Then
        'Call fsoCopyFile(G_TabProjets(G_IndProjetSelect).CheminComplet + EXT_MDB, G_TabProjets(G_IndProjetSelect).CheminComplet + EXT_BAK)
        Call fsoCopyFile(szMdb, G_TabProjets(G_IndProjetSelect).CheminComplet & EXT_BAK)
    End If
    
     TimerReCompil.Enabled = True
    
    GoTo fin:
    
ErreurConnectBD:
'Msg d'erreur Impossible de se connecter à la BD
'msg = DllLoadResString(CLng(5003)) & G_TabProjets(G_IndProjetSelect).CheminComplet + EXT_MDB
msg = DllLoadResString(CLng(5003)) & szMdb
reponse = MsgBox(msg, vbOKOnly + vbCritical, "Error")
Unload Me
'decrementer le compteur de projets ouverts
If (G_ComptProjet > 0) Then
    G_ComptProjet = G_ComptProjet - 1
End If
G_TabProjets(G_IndProjetSelect).CheminComplet = CHAINE_VIDE

fin:

    
End Sub


Private Sub Form_Unload(Cancel As Integer)
Dim i As Integer
Dim Retour  As Integer
Dim stZip As DEVIOEXPZIP
Dim szFicDesti As String
Dim szFicSource As String
Dim objetActiveX As Object
Dim FichierTmp As String
Dim ChaineTmp As String
Dim Y As Integer
Dim lngExt As Long
Dim szFichierClasse As String
Dim szRepUnzip As String

    Unload Me
    'destruction du fichier tmp
    FichierTmp = App.Path & CH_BACKSLASH & G_TabProjets(G_IndProjetSelect).NomProjet & EXT_TMP
    DeleteAFile (FichierTmp)
    
    'decrementer le compteur de projets ouverts
    If (G_ComptProjet > 0) Then
        G_ComptProjet = G_ComptProjet - 1
    End If
    ChaineTmp = Me.Caption
    
    'recherche le titre dans les fenetre ouverte
    For i = 0 To G_MaxProjetOuvert
        If (G_TabProjets(i).CheminComplet = ChaineTmp) Then
            G_TabProjets(i).CheminComplet = CHAINE_VIDE
            'decharge les DLL protos utilisee
            For Y = 0 To 50
                If (G_TabProjets(i).stProto(Y).NomProtoDLL <> CHAINE_VIDE) Then
                    Retour = DevIOProtoVBDechargementDLL(G_TabProjets(i).stProto(Y).NomProtoDLL)
                End If
            Next Y
            Exit For
        End If
    Next i
   
    'si version exploitation arret du serveur
    If (G_usFctDevioStudio = FCT_EXPLOITATION) Then
        Call StopServer
        fMainForm.mnuRestart.Enabled = False
        fMainForm.tbToolBar.Buttons(BUTTON_RESTART).Enabled = False
    End If

    
    'si version ZIP (en .zip)
    If (G_CheminFicZip <> CHAINE_VIDE And G_ExtFicZip = EXT_ZIP) Then
        '@@ BG 16/08/2005
        G_TabProjets(G_IndProjetSelect).DbProjet.Close
    
        stZip.pszRepFicSource = App.Path & CH_BACKSLASH & CH_REPPROJETUNZIP _
                                & CH_BACKSLASH & CH_ETOILE & CH_POINT & CH_ETOILE
        stZip.pszRepTmp = CHAINE_VIDE
        stZip.pszRepFicZip = G_CheminFicZip
        Retour = DevIOEXPVBZip(stZip)
        'si mode RDSSTUDIO
        If (G_bRdsStudio = True) Then
            'copier le fichier mdb sous le rep zip
            'Source
            szFicSource = App.Path & CH_BACKSLASH & CH_REPPROJETUNZIP & CH_BACKSLASH _
                        & G_TabProjets(G_IndProjetSelect).NomProjet & CH_BACKSLASH _
                        & G_TabProjets(G_IndProjetSelect).NomProjet & BD & CH_BACKSLASH _
                        & G_TabProjets(G_IndProjetSelect).NomProjet & EXT_MDB
            'Desti
            szFicDesti = G_CheminFicZip
            'retirer l'extention zip
            lngExt = CalculLngExtention(szFicDesti)
            szFicDesti = Mid(szFicDesti, 1, Len(szFicDesti) - lngExt)
            'ajouter l'ext mdb
            szFicDesti = szFicDesti & EXT_MDB
            Call CopyAFile(szFicSource, szFicDesti)
        End If
        '@@ BG 16/08/2005
        szRepUnzip = App.Path & CH_BACKSLASH & CH_REPPROJETUNZIP _
                    & CH_BACKSLASH & CH_ETOILE & CH_POINT & CH_ETOILE
        DeleteAFolder (szRepUnzip)
    Else
        On Error GoTo SuiteFin
        G_TabProjets(G_IndProjetSelect).DbProjet.Close
        On Error GoTo 0
        
        'Compactage BD
        szFicSource = G_TabProjets(G_IndProjetSelect).szRepCompile & CH_BACKSLASH & G_TabProjets(G_IndProjetSelect).NomProjet & EXT_MDB
        szFicDesti = G_TabProjets(G_IndProjetSelect).szRepCompile & CH_BACKSLASH & G_TabProjets(G_IndProjetSelect).NomProjet & EXT_TMP
        
        On Error GoTo SuiteFin
        Call DBEngine.CompactDatabase(szFicSource, szFicDesti)
        On Error GoTo 0
        If fsoDeleteFile(szFicSource) = True Then
            Call fsoMoveFile(szFicDesti, szFicSource)
        Else
            'tant pis: garde la grosse db
            Call fsoDeleteFile(szFicDesti)
        End If
    End If
    
SuiteFin:
    '@@ BG 03 06 2005 modif arret des activeX
    'arret des activeX
    UnloadActiveX G_IndProjetSelect, False
    
    'arret des appl ext
    ApplExtExit G_IndProjetSelect
  
    If Me.WindowState <> vbMinimized Then
        SaveSetting App.Title, "Settings", "MainLeft", Me.Left
        SaveSetting App.Title, "Settings", "MainTop", Me.Top
        SaveSetting App.Title, "Settings", "MainWidth", Me.Width
        SaveSetting App.Title, "Settings", "MainHeight", Me.Height
    End If
    SaveSetting App.Title, "Settings", "ViewMode", lvListView.View
    
End Sub



Private Sub Form_Resize()
    On Error Resume Next
    If Me.Width < 3000 Then Me.Width = 3000
    SizeControls imgSplitter.Left
    If (G_bAffListeEvt = True) Then
        SizeControls2 imgSplitter2.Top
    End If
End Sub


Private Sub imgSplitter_MouseDown(Button As Integer, Shift As Integer, X As Single, Y As Single)
    With imgSplitter
        picSplitter.Move .Left, .Top, .Width \ 2, .Height - 20
    End With
    picSplitter.Visible = True
    picSplitter.Height = Me.tvTreeView.Height
    mbMoving = True
End Sub


Private Sub imgSplitter_MouseMove(Button As Integer, Shift As Integer, X As Single, Y As Single)
    Dim sglPos As Single
    

    If mbMoving Then
        sglPos = X + imgSplitter.Left
        If sglPos < sglSplitLimit Then
            picSplitter.Left = sglSplitLimit
        ElseIf sglPos > Me.Width - sglSplitLimit Then
            picSplitter.Left = Me.Width - sglSplitLimit
        Else
            picSplitter.Left = sglPos
        End If
    End If
End Sub


Private Sub imgSplitter_MouseUp(Button As Integer, Shift As Integer, X As Single, Y As Single)
    SizeControls picSplitter.Left
    picSplitter.Visible = False
    mbMoving = False
End Sub

Private Sub imgSplitter2_MouseDown(Button As Integer, Shift As Integer, X As Single, Y As Single)
    With imgSplitter2
        picSplitter2.Move .Left, .Top, .Width \ 2, .Height - 20
    End With
    picSplitter2.Visible = True
    picSplitter2.Width = Me.ListEvt.Width
    mbMoving2 = True
End Sub


Private Sub imgSplitter2_MouseMove(Button As Integer, Shift As Integer, X As Single, Y As Single)
    Dim sglPos As Single
    

    If mbMoving2 Then
        sglPos = Y + imgSplitter2.Top
        If sglPos < sglSplitLimit Then
            picSplitter2.Top = sglSplitLimit
        ElseIf sglPos > Me.Height - sglSplitLimit Then
            picSplitter2.Top = Me.Height - sglSplitLimit
        Else
            picSplitter2.Top = sglPos
        End If
    End If
End Sub


Private Sub imgSplitter2_MouseUp(Button As Integer, Shift As Integer, X As Single, Y As Single)
    SizeControls2 picSplitter2.Top
    picSplitter2.Visible = False
    mbMoving2 = False
End Sub

Private Sub TreeView1_DragDrop(Source As Control, X As Single, Y As Single)
    If Source = imgSplitter Then
        SizeControls X
    End If
End Sub


Sub SizeControls(X As Single)
    On Error Resume Next


    'Définit la largeur
    If X < 1500 Then
        X = 1500
    End If

    If X > (Me.Width - 1500) Then
        X = Me.Width - 1500
    End If

    tvTreeView.Width = X
    imgSplitter.Left = X
    lvListView.Left = X + 40
    lvListView.Width = Me.Width - (tvTreeView.Width + 140)
    ListEvt.Width = lvListView.Width + tvTreeView.Width

    'definit les repere x y
    tvTreeView.Top = 0
    tvTreeView.Left = 0
    ListEvt.Left = 0
    lvListView.Top = tvTreeView.Top


    'Définit la hauteur
    'si il faut afficher les evt
    If (G_bAffListeEvt = True) Then
        tvTreeView.Height = Me.Height - (ListEvt.Height + imgSplitter2.Height + 500)
        lvListView.Height = tvTreeView.Height
        imgSplitter.Height = tvTreeView.Height
    Else
        tvTreeView.Height = Me.ScaleHeight
        lvListView.Height = tvTreeView.Height
        imgSplitter.Height = tvTreeView.Height
    End If
    imgSplitter.Top = tvTreeView.Top
    
End Sub

Sub SizeControls2(X As Single)
    On Error Resume Next

    'Définit la largeur
    If X < 1500 Then
        X = 1500
    End If

    '@@@@@@@@ a voir
    If X > (Me.Height - 1500) Then
        X = Me.Height - 1500
    End If

    tvTreeView.Height = X
    lvListView.Height = X
    imgSplitter2.Top = X
    ListEvt.Top = X + 40
    ListEvt.Height = Me.Height - (tvTreeView.Height + 600)
    ListEvt.Width = lvListView.Width + tvTreeView.Width

    'definit les repere x y
    tvTreeView.Top = 0
    lvListView.Top = tvTreeView.Top
    tvTreeView.Left = 0
    ListEvt.Left = 0

    imgSplitter2.Left = 0
    imgSplitter2.Width = ListEvt.Width

End Sub





Private Sub ListEvt_MouseDown(Button As Integer, Shift As Integer, X As Single, Y As Single)
    If Button = 2 Then
        If (G_usFctDevioStudio = FCT_EXPLOITATION) Then
            If (TimerMsgInfo.Enabled = True) Then
                'pause
                fMainForm.mnucPause.Caption = DllLoadResString(5382)
            Else
                'lecture
                fMainForm.mnucPause.Caption = DllLoadResString(5461)
            End If
            
            If (G_bAffEvt = True) Then
                'arret evt
                fMainForm.mnucArretEvt.Caption = DllLoadResString(5383)
            Else
                'lecture evt
                fMainForm.mnucArretEvt.Caption = DllLoadResString(5384)
            End If
            PopupMenu fMainForm.mnucEvt
        End If
    End If

End Sub

Private Sub lvListView_AfterLabelEdit(Cancel As Integer, NewString As String)
Dim szMnemo As String
Dim iSize As Integer
Dim szReq As String
Dim iCount As Integer
Dim szTable As String
Dim szField As String
Dim szID As String
Dim lID As Long
Dim iType As Integer
Dim iIndex As Integer
Dim szField2 As String
Dim FichierTmp As String
Dim szMnemoLongOld, szMnemoLong As String
Dim Texte, rstTmp2, CptEq, VntTempo, NomEq, Retour
Dim InfoDico As INFO_DICO
Dim itmadd

    'si changement de nom
    If (Me.lvListView.SelectedItem.Text <> NewString) Then
        If NewString <> CHAINE_VIDE Then
            szMnemo = NewString
            iSize = Len(szMnemo)
            szField2 = CHAINE_VIDE
            
            If (VerifCaracMnemo(szMnemo, iSize)) = True Then
                If (VerifMnemoUniqueBD(NewString, G_TabProjets(G_IndProjetSelect).usIDEntite, G_TabProjets(G_IndProjetSelect).TypeNoeud)) = True Then
                    szTable = CHAINE_VIDE
                    szField = CHAINE_VIDE
                    szID = CHAINE_VIDE
                    
                    'si type noeud liens UF ou contexte
                    If (G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_LNK_UF) Or _
                    (G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_LNK_CONTEXTE) Then
                        'il faut recuperer l'id eq pour les liens UF et Contexte
                        Set itmadd = lvListView.SelectedItem
                        NomEq = itmadd.SubItems(2)
                        InfoDico.lNumEq = RenseigneIDEq(NomEq)
                    Else
                        InfoDico.lNumEq = G_TabProjets(G_IndProjetSelect).lIDEq
                    End If
                    InfoDico.szMnemo = Me.lvListView.SelectedItem.Text
                    Retour = RechercheInfoDico(InfoDico)
                    InfoDico.szMnemo = NewString
                    Retour = MajInfoDico(InfoDico, False)
                    
                    'selon le type d'entite
                    Select Case G_TabProjets(G_IndProjetSelect).TypeNoeud
                        Case ID_ENTITE_CARTES
                            szTable = TABLE_CARTES
                            szField = COL_MNEMO_CARTES
                            szID = COL_ID_CARTES
                            iType = DEVIO_BOARD
                            
                        Case ID_ENTITE_PARAMCANAL
                            szTable = TABLE_PARAMCANAL
                            szField = COL_MNEMO_PARAMCANAL
                            szID = COL_ID_PARAMCANAL
                            iType = DEVIO_CHANNEL_PARAMETERS
                            
                        Case ID_ENTITE_INTERFCANAL
                            szTable = TABLE_INTERFCANAL
                            szField = COL_MNEMO_INTERFCANAL
                            szID = COL_ID_INTERFCANAL
                            iType = DEVIO_CHANNEL_INTERFACE
                            
                        Case ID_ENTITE_CANAL
                            szTable = TABLE_CANAL
                            szField = COL_MNEMO_CANAL
                            szID = COL_ID_CANAL
                            iType = DEVIO_CHANNEL
                            
                        Case ID_ENTITE_INTERFEQ
                            szTable = TABLE_INTERFEQ
                            szField = COL_MNEMO_INTERFEQ
                            szID = COL_ID_INTERFEQ
                            iType = DEVIO_EQUIPMENT_INTERFACE
                            
                        Case ID_ENTITE_EQ
                            szTable = TABLE_EQ
                            szField = COL_MNEMO_EQ
                            szID = COL_ID_EQ
                            iType = DEVIO_EQUIPMENT
                            
                        Case ID_ENTITE_BLOC
                            szTable = TABLE_BLOCS
                            szField = COL_MNEMO_BLOCS
                            szID = COL_ID_BLOCS
                            iType = DEVIO_BLOC
                            szField2 = COL_IDEQ_BLOCS
                            
                        Case ID_ENTITE_LNK_BLOC
                            'entite d'un equipement sauf historiques
                            'recherche des caracteristiques plus bas
                            
                        Case ID_ENTITE_DONNEES_E, ID_ENTITE_DONNEES_S, ID_ENTITE_DONNEES_ES
                            szTable = TABLE_DONNEES
                            szField = COL_MNEMO_DONNEES
                            szID = COL_ID_DONNEES
                            szField2 = COL_IDEQ_DONNEES
                            'le type sera recupere dans la requete de mise a jour
                            
                        Case ID_ENTITE_HISTO
                            szTable = TABLE_HISTO
                            szField = COL_MNEMO_HISTO
                            szID = COL_ID_HISTO
                            iType = DEVIO_DATA_HISTORICAL
                            szField2 = COL_IDEQ_HISTO
                            
                        Case ID_ENTITE_LNK_HISTO
                            'donnees
                            szTable = TABLE_DONNEES
                            szField = COL_MNEMO_DONNEES
                            szID = COL_ID_DONNEES
                            szField2 = COL_IDEQ_DONNEES
                            
                            'type ????????????????????????????????????????????????
                            
                        Case ID_ENTITE_FICHIERS
                            szTable = TABLE_FICHIERS
                            szField = COL_MNEMO_FICHIERS
                            szID = COL_ID_FICHIERS
                            iType = DEVIO_DATA_FILE
                            szField2 = COL_IDEQ_FICHIERS
                            
                        Case ID_ENTITE_DATATION
                            szTable = TABLE_DATATION
                            szField = COL_MNEMO_DATATION
                            szID = COL_ID_DATATION
                            iType = DEVIO_DATA_DAY_TIME
                            szField2 = COL_IDEQ_DATATION
                            
                        Case ID_ENTITE_VAR_LOG
                            szTable = TABLE_VARLOG
                            szField = COL_MNEMO_VARLOG
                            szID = COL_ID_VARLOG
                            iType = DEVIO_DATA_LOGICAL
                            
                        Case ID_ENTITE_VAR_ALARM
                            szTable = TABLE_VARALARM
                            szField = COL_MNEMO_VARALARM
                            szID = COL_ID_VARALARM
                            iType = DEVIO_DATA_ALARM
                            
                        Case ID_ENTITE_VAR_CHRONO
                            szTable = TABLE_VARCHRONO
                            szField = COL_MNEMO_VARCHRONO
                            szID = COL_ID_VARCHRONO
                            iType = DEVIO_DATA_CHRONOMETER
                            
                        Case ID_ENTITE_VAR_COMPT
                            szTable = TABLE_VARCOMPTEUR
                            szField = COL_MNEMO_VARCOMPTEUR
                            szID = COL_ID_VARCOMPTEUR
                            iType = DEVIO_DATA_COUNTER
                            
                        Case ID_ENTITE_VAR_PHYS
                            szTable = TABLE_VARPHYSI
                            szField = COL_MNEMO_VARPHYSI
                            szID = COL_ID_VARPHYSI
                            iType = DEVIO_DATA_PHYSICAL
                            
                        Case ID_ENTITE_INTERPOLATION
                            szTable = TABLE_INTERPOLATION
                            szField = COL_MNEMO_INTERPOLATION
                            szID = COL_ID_INTERPOLATION
                            iType = DEVIO_INTERPOLATION
                            
                        Case ID_ENTITE_ABAQUE
                            szTable = TABLE_ABAQUE
                            szField = COL_MNEMO_ABAQUE
                            szID = COL_ID_ABAQUE
                            iType = DEVIO_ABAQUE
                            
                        Case ID_ENTITE_LNK_ABAQUE
                            'non modifiable
                            'Cancel = True
                            'interpolation lineaire
                            szTable = TABLE_INTERPOLATION
                            szField = COL_MNEMO_INTERPOLATION
                            szID = COL_ID_INTERPOLATION
                            iType = DEVIO_INTERPOLATION
                            
                        Case ID_ENTITE_SCRIPT
                            szTable = TABLE_SCRIPT
                            szField = COL_MNEMO_SCRIPT
                            szID = COL_ID_SCRIPT
                            iType = DEVIO_SCRIPT
                            
                        Case ID_ENTITE_TACHE
                            szTable = TABLE_TACHES
                            szField = COL_MNEMO_TACHES
                            szID = COL_ID_TACHES
                            iType = DEVIO_TASK
                            
                        Case ID_ENTITE_CONTEXTE
                            szTable = TABLE_CONTEXTE
                            szField = COL_MNEMO_CONTEXTE
                            szID = COL_ID_CONTEXTE
                            iType = DEVIO_CONTEXT
                            
                        Case ID_ENTITE_LNK_CONTEXTE
                            'tous type quasiment
                            'recherche des caracteristiques plus bas
                            
                        Case ID_ENTITE_UF
                            szTable = TABLE_UF
                            szField = COL_MNEMO_UF
                            szID = COL_ID_UF
                            iType = DEVIO_GROUP
                            
                        Case ID_ENTITE_LNK_UF
                            'tous type quasiment
                            'recherche des caracteristiques plus bas
                        
                        Case ID_ENTITE_APPLEXT
                            szTable = TDB_APPLEXT
                            szField = COL_APPL_MNEMO
                            szID = COL_APPL_AUTO
                            iType = DEVIO_MAX_OBJECTS
                            
                        Case Else
                            szTable = CHAINE_VIDE
                            szField = CHAINE_VIDE
                            szID = CHAINE_VIDE
                            
                    End Select
                    
                    'recherche des caracteristiques pour les liens
                    If G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_LNK_BLOC _
                    Or G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_LNK_CONTEXTE _
                    Or G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_LNK_UF _
                    Or G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_LNK_HISTO _
                    Then
                        'szTable = CHAINE_VIDE
                        'szField = CHAINE_VIDE
                        'szId = CHAINE_VIDE
                        
                        For iIndex = 0 To G_TabProjets(G_IndProjetSelect).usCptIDListe - 1
                            If (Me.lvListView.SelectedItem.Text = G_TabProjets(G_IndProjetSelect).TabIDType(iIndex).szMnemo) Then
                                iType = G_TabProjets(G_IndProjetSelect).TabIDType(iIndex).usType
                                
                                'si lnk histo, on connait deja les caracteristiques: donnees
                                If G_TabProjets(G_IndProjetSelect).TypeNoeud <> ID_ENTITE_LNK_HISTO Then
                                    'selon le type DevIO trouve
                                    Select Case iType
                                        Case DEVIO_BOARD
                                            szTable = TABLE_CARTES
                                            szField = COL_MNEMO_CARTES
                                            szID = COL_ID_CARTES
                                            
                                        Case DEVIO_CHANNEL_PARAMETERS
                                            szTable = TABLE_PARAMCANAL
                                            szField = COL_MNEMO_PARAMCANAL
                                            szID = COL_ID_PARAMCANAL
                                            
                                        Case DEVIO_CHANNEL_INTERFACE
                                            szTable = TABLE_INTERFCANAL
                                            szField = COL_MNEMO_INTERFCANAL
                                            szID = COL_ID_INTERFCANAL
                                            
                                        Case DEVIO_CHANNEL
                                            szTable = TABLE_CANAL
                                            szField = COL_MNEMO_CANAL
                                            szID = COL_ID_CANAL
                                            
                                        Case DEVIO_EQUIPMENT_INTERFACE
                                            szTable = TABLE_INTERFEQ
                                            szField = COL_MNEMO_INTERFEQ
                                            szID = COL_ID_INTERFEQ
                                            
                                        Case DEVIO_EQUIPMENT
                                            szTable = TABLE_EQ
                                            szField = COL_MNEMO_EQ
                                            szID = COL_ID_EQ
                                            
                                        Case DEVIO_BLOC
                                            szTable = TABLE_BLOCS
                                            szField = COL_MNEMO_BLOCS
                                            szID = COL_ID_BLOCS
                                            szField2 = COL_IDEQ_BLOCS
                                            
                                        Case DEVIO_DATA_HISTORICAL
                                            szTable = TABLE_HISTO
                                            szField = COL_MNEMO_HISTO
                                            szID = COL_ID_HISTO
                                            szField2 = COL_IDEQ_HISTO
                                            
                                        Case DEVIO_DATA_FILE
                                            szTable = TABLE_FICHIERS
                                            szField = COL_MNEMO_FICHIERS
                                            szID = COL_ID_FICHIERS
                                            szField2 = COL_IDEQ_FICHIERS
                                            
                                        Case DEVIO_DATA_DAY_TIME
                                            szTable = TABLE_DATATION
                                            szField = COL_MNEMO_DATATION
                                            szID = COL_ID_DATATION
                                            szField2 = COL_IDEQ_DATATION
                                            
                                        Case DEVIO_DATA_LOGICAL
                                            szTable = TABLE_VARLOG
                                            szField = COL_MNEMO_VARLOG
                                            szID = COL_ID_VARLOG
                                            
                                        Case DEVIO_DATA_ALARM
                                            szTable = TABLE_VARALARM
                                            szField = COL_MNEMO_VARALARM
                                            szID = COL_ID_VARALARM
                                            
                                        Case DEVIO_DATA_CHRONOMETER
                                            szTable = TABLE_VARCHRONO
                                            szField = COL_MNEMO_VARCHRONO
                                            szID = COL_ID_VARCHRONO
                                            
                                        Case DEVIO_DATA_COUNTER
                                            szTable = TABLE_VARCOMPTEUR
                                            szField = COL_MNEMO_VARCOMPTEUR
                                            szID = COL_ID_VARCOMPTEUR
                                            
                                        Case DEVIO_DATA_PHYSICAL
                                            szTable = TABLE_VARPHYSI
                                            szField = COL_MNEMO_VARPHYSI
                                            szID = COL_ID_VARPHYSI
                                            
                                        Case DEVIO_INTERPOLATION
                                            szTable = TABLE_INTERPOLATION
                                            szField = COL_MNEMO_INTERPOLATION
                                            szID = COL_ID_INTERPOLATION
                                            
                                        Case DEVIO_ABAQUE
                                            szTable = TABLE_ABAQUE
                                            szField = COL_MNEMO_ABAQUE
                                            szID = COL_ID_ABAQUE
                                            
                                        Case DEVIO_SCRIPT
                                            szTable = TABLE_SCRIPT
                                            szField = COL_MNEMO_SCRIPT
                                            szID = COL_ID_SCRIPT
                                            
                                        Case DEVIO_TASK
                                            szTable = TABLE_TACHES
                                            szField = COL_MNEMO_TACHES
                                            szID = COL_ID_TACHES
                                            
                                        Case DEVIO_CONTEXT
                                            szTable = TABLE_CONTEXTE
                                            szField = COL_MNEMO_CONTEXTE
                                            szID = COL_ID_CONTEXTE
                                            
                                        Case DEVIO_GROUP
                                            szTable = TABLE_UF
                                            szField = COL_MNEMO_UF
                                            szID = COL_ID_UF
                                        
                                        Case Else
                                            'donnees
                                            If G_TabProjets(G_IndProjetSelect).TabIDType(iIndex).usType = DEVIO_DATA_BOOL _
                                            Or G_TabProjets(G_IndProjetSelect).TabIDType(iIndex).usType = DEVIO_DATA_BYTE _
                                            Or G_TabProjets(G_IndProjetSelect).TabIDType(iIndex).usType = DEVIO_DATA_UCHAR _
                                            Or G_TabProjets(G_IndProjetSelect).TabIDType(iIndex).usType = DEVIO_DATA_CHAR _
                                            Or G_TabProjets(G_IndProjetSelect).TabIDType(iIndex).usType = DEVIO_DATA_USHORT _
                                            Or G_TabProjets(G_IndProjetSelect).TabIDType(iIndex).usType = DEVIO_DATA_SHORT _
                                            Or G_TabProjets(G_IndProjetSelect).TabIDType(iIndex).usType = DEVIO_DATA_UINT _
                                            Or G_TabProjets(G_IndProjetSelect).TabIDType(iIndex).usType = DEVIO_DATA_INT _
                                            Or G_TabProjets(G_IndProjetSelect).TabIDType(iIndex).usType = DEVIO_DATA_ULONG _
                                            Or G_TabProjets(G_IndProjetSelect).TabIDType(iIndex).usType = DEVIO_DATA_LONG _
                                            Or G_TabProjets(G_IndProjetSelect).TabIDType(iIndex).usType = DEVIO_DATA_FLOAT _
                                            Or G_TabProjets(G_IndProjetSelect).TabIDType(iIndex).usType = DEVIO_DATA_DOUBLE _
                                            Or G_TabProjets(G_IndProjetSelect).TabIDType(iIndex).usType = DEVIO_DATA_ARRAY _
                                            Or G_TabProjets(G_IndProjetSelect).TabIDType(iIndex).usType = DEVIO_DATA_STRUCTURE _
                                            Or G_TabProjets(G_IndProjetSelect).TabIDType(iIndex).usType = DEVIO_DATA_STRING _
                                            Then
                                                szTable = TABLE_DONNEES
                                                szField = COL_MNEMO_DONNEES
                                                szID = COL_ID_DONNEES
                                                szField2 = COL_IDEQ_DONNEES
                                                
                                            Else
                                                szTable = CHAINE_VIDE
                                                szField = CHAINE_VIDE
                                                szID = CHAINE_VIDE
                                            End If
                                        
                                    End Select
                                
                                End If
                                
                                Exit For
                            End If
                        Next iIndex
                    End If
                    
                    If szTable <> CHAINE_VIDE And szField <> CHAINE_VIDE And szID <> CHAINE_VIDE Then
                        'si type entite appartenant a un equipement (donnees, fichiers ....)
                        If (szField2 <> CHAINE_VIDE) Then
                            szReq = "SELECT * FROM " & szTable & " WHERE " & _
                                    szField & " = '" & Me.lvListView.SelectedItem.Text & "'" _
                                    & " AND " & szField2 & "=" & InfoDico.lNumEq
                        Else
                            szReq = "SELECT * FROM " & szTable & " WHERE " & _
                                    szField & " = '" & Me.lvListView.SelectedItem.Text & "'"
                        End If
                        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
                        iCount = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                        
                        If iCount > 0 Then
                            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                            G_TabProjets(G_IndProjetSelect).RstProjet.Edit
                            G_TabProjets(G_IndProjetSelect).RstProjet(szField) = NewString
                            
                            'recup de l'ID
                            lID = G_TabProjets(G_IndProjetSelect).RstProjet(szID)
                            
                            If G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_DONNEES_E _
                            Or G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_DONNEES_S _
                            Or G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_DONNEES_ES _
                            Then
                                'recup du type
                                iType = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_DONNEES)
                                
                            End If
                            
                            'Maj table
                            G_TabProjets(G_IndProjetSelect).RstProjet.Update
                            
                            'Maj des tables liens (sauf param canal)
                            If G_TabProjets(G_IndProjetSelect).TypeNoeud <> ID_ENTITE_PARAMCANAL Then
                                
                                'maj de l'arbre
                                Select Case iType
                                    Case DEVIO_CHANNEL_INTERFACE
                                        G_TabProjets(G_IndProjetSelect).szNomInterfCanal = NewString
                                        G_TabProjets(G_IndProjetSelect).szNomInterfCanalOld = Me.lvListView.SelectedItem.Text
                                        Call MajNoeudInterfCanal(G_TabProjets(G_IndProjetSelect).szNomInterfCanal, MODE_MODIF)
                                        
                                    Case DEVIO_EQUIPMENT_INTERFACE
                                        G_TabProjets(G_IndProjetSelect).szNomInterfEq = NewString
                                        G_TabProjets(G_IndProjetSelect).szNomInterfEqOld = Me.lvListView.SelectedItem.Text
                                        Call MajNoeudInterfEq(G_TabProjets(G_IndProjetSelect).szNomInterfEq, MODE_MODIF)
                                        
                                    Case DEVIO_EQUIPMENT
                                        G_TabProjets(G_IndProjetSelect).szNomEq = NewString
                                        G_TabProjets(G_IndProjetSelect).szNomEqOld = Me.lvListView.SelectedItem.Text
                                        Call UpdateEquation(G_TabProjets(G_IndProjetSelect).szNomEqOld, G_TabProjets(G_IndProjetSelect).szNomEq, True)
                                        Call MajNoeudEq(G_TabProjets(G_IndProjetSelect).szNomEq, MODE_MODIF)
                                        
                                    Case DEVIO_BLOC
                                        G_TabProjets(G_IndProjetSelect).szNomBloc = NewString
                                        G_TabProjets(G_IndProjetSelect).szNomBlocOld = Me.lvListView.SelectedItem.Text
                                        Call MajNoeudBloc(G_TabProjets(G_IndProjetSelect).szNomBloc, MODE_MODIF)
                                    
                                    Case DEVIO_DATA_HISTORICAL
                                        G_TabProjets(G_IndProjetSelect).szNomHisto = NewString
                                        G_TabProjets(G_IndProjetSelect).szNomHistoOld = Me.lvListView.SelectedItem.Text
                                        Call MajNoeudHisto(G_TabProjets(G_IndProjetSelect).szNomHisto, MODE_MODIF)
            
                                    Case DEVIO_ABAQUE
                                        G_TabProjets(G_IndProjetSelect).szNomAbaque = NewString
                                        G_TabProjets(G_IndProjetSelect).szNomAbaqueOld = Me.lvListView.SelectedItem.Text
                                        Call MajNoeudAbaque(G_TabProjets(G_IndProjetSelect).szNomAbaque, MODE_MODIF)
            
                                    Case DEVIO_CONTEXT
                                        G_TabProjets(G_IndProjetSelect).szNomContexte = NewString
                                        G_TabProjets(G_IndProjetSelect).szNomContexteOld = Me.lvListView.SelectedItem.Text
                                        Call MajNoeudContexte(G_TabProjets(G_IndProjetSelect).szNomContexte, MODE_MODIF)
            
                                    Case DEVIO_GROUP
                                        G_TabProjets(G_IndProjetSelect).szNomUF = NewString
                                        G_TabProjets(G_IndProjetSelect).szNomUFOld = Me.lvListView.SelectedItem.Text
                                        Call MajNoeudUF(G_TabProjets(G_IndProjetSelect).szNomUF, MODE_MODIF)
                                    
                                    Case DEVIO_MAX_OBJECTS
                                        If szTable = TDB_APPLEXT Then
                                            G_TabProjets(G_IndProjetSelect).szNomApplExt = NewString
                                            G_TabProjets(G_IndProjetSelect).szNomApplExtOld = Me.lvListView.SelectedItem.Text
                                            G_TabProjets(G_IndProjetSelect).lIDApplExt = lID
                                            Call MajNoeudApplExt(G_TabProjets(G_IndProjetSelect).szNomApplExt, MODE_MODIF)
                                        End If
                                        
                                    Case Else
                                        If szTable = TABLE_DONNEES Or szTable = TABLE_VARLOG Or szTable = TABLE_VARALARM _
                                        Or szTable = TABLE_VARPHYSI Or szTable = TABLE_VARCOMPTEUR Or szTable = TABLE_VARCHRONO Then
                                            G_TabProjets(G_IndProjetSelect).szMnemoNew = NewString
                                            G_TabProjets(G_IndProjetSelect).szMnemoOld = Me.lvListView.SelectedItem.Text
                                            If G_TabProjets(G_IndProjetSelect).szNomEq <> "" Then
                                                G_TabProjets(G_IndProjetSelect).szMnemoNew = G_TabProjets(G_IndProjetSelect).szNomEq & SEPARATEUR_NOMLONG & G_TabProjets(G_IndProjetSelect).szMnemoNew
                                                G_TabProjets(G_IndProjetSelect).szMnemoOld = G_TabProjets(G_IndProjetSelect).szNomEq & SEPARATEUR_NOMLONG & G_TabProjets(G_IndProjetSelect).szMnemoOld
                                            End If
                                            Call UpdateEquation(G_TabProjets(G_IndProjetSelect).szMnemoOld, G_TabProjets(G_IndProjetSelect).szMnemoNew, False)
                                        End If
                                        
                                End Select
                                
                            End If
                            'maj de la bd bin
                            Retour = MajBdBin(InfoDico)
                            
                        Else
                            'ne doit pas arriver
                            Cancel = True
                        End If
                    Else
                        'ne doit pas arriver
                        Cancel = True
                    End If
                    
                Else
                    Cancel = True
                    MsgBox DllLoadResString(CLng(5035)), vbOKOnly + vbCritical, DllLoadResString(CLng(5001))
                End If
            Else
                Cancel = True
                MsgBox DllLoadResString(CLng(5033)), vbOKOnly + vbCritical, DllLoadResString(CLng(5001))
            End If
        Else
            Cancel = True
            MsgBox DllLoadResString(CLng(5032)), vbOKOnly + vbCritical, DllLoadResString(CLng(5001))
        End If
    End If
    
    
    'If (lvListView.SelectedItem <> NewString) Then
    '    'sauvegarde le nouveau mnemo
    '    'maj de la table
    '    Texte = "SELECT * FROM " & TABLE_CARTES & " WHERE " _
    '            & COL_MNEMO_CARTES & "='" & lvListView.SelectedItem & "'"
    '    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    '    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    '    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    '    If cpt > 0 Then
    '        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
    '        G_TabProjets(G_IndProjetSelect).RstProjet.Edit
    '        G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_CARTES) = NewString
    '        G_TabProjets(G_IndProjetSelect).RstProjet.Update
    '    End If
    'End If
    
End Sub


Private Sub lvListView_Click()
    If (G_TabProjets(G_IndProjetSelect).iOldIndTreeView > 0) Then
        If (G_TabProjets(G_IndProjetSelect).iIndTreeView <> _
        G_TabProjets(G_IndProjetSelect).iOldIndTreeView) Then
            'tvTreeView.SelectedItem.Selected = False
            
            'la toute toute 1ere fois, l'indice vaut 0 (n'existe pas dans les arbres)
            If G_TabProjets(G_IndProjetSelect).iIndTreeView = 0 Then
                G_TabProjets(G_IndProjetSelect).iIndTreeView = 1
            End If
            tvTreeView.Nodes.Item(G_TabProjets(G_IndProjetSelect).iIndTreeView).Selected = True
            G_TabProjets(G_IndProjetSelect).iOldIndTreeView = G_TabProjets(G_IndProjetSelect).iIndTreeView
        End If
    Else
        G_TabProjets(G_IndProjetSelect).iOldIndTreeView = G_TabProjets(G_IndProjetSelect).iIndTreeView
    End If
            
End Sub

Private Sub lvListView_ColumnClick(ByVal ColumnHeader As MSComctlLib.ColumnHeader)
    If (lvListView.SortOrder = lvwAscending) Then
        lvListView.SortOrder = lvwDescending
    Else
        lvListView.SortOrder = lvwAscending
    End If
    lvListView.SortKey = ColumnHeader.Index - 1
    lvListView.Sorted = True
End Sub

Private Sub lvListView_DblClick()
    If (G_usFctDevioStudio = FCT_EXPLOITATION) And (G_TabProjets(G_IndProjetSelect).bStart = True) Then
        Call Exploiter
    Else
        Call Modifier
    End If
End Sub
Public Sub Modifier()
Dim szFichierClasse As String
Dim Texte As String
Dim cpt As Integer
Dim VntTempo  As Variant
Dim szTmpEq As String
Dim RstTmpEq As Recordset
Dim vIHMActiveX As Variant
Dim itmadd
Dim iFctDevioStudio As Integer

    If (G_TabProjets(G_IndProjetSelect).bClickTreeView = True) Then
        If (G_TabProjets(G_IndProjetSelect).frmD.lvListView.ListItems.COUNT > 0) Then
        
            'si modification interdite: passage temporaire en mode exploitation,
            'pour pouvoir quand meme visualiser l'entite
            iFctDevioStudio = G_usFctDevioStudio
            If G_TabInit(G_TabProjets(G_IndProjetSelect).TypeNoeud).bModif = False Then
                G_usFctDevioStudio = FCT_EXPLOITATION
            End If
            
            'suivant la select dans l'arbre
            Select Case G_TabProjets(G_IndProjetSelect).TypeNoeud
                Case ID_ENTITE_CARTES
                    'recuperer l'ID de la carte select.
                    Texte = "SELECT " & COL_ID_CARTES & " FROM " & TABLE_CARTES _
                            & " WHERE " & COL_MNEMO_CARTES & " ='" _
                            & G_TabProjets(G_IndProjetSelect).frmD.lvListView.SelectedItem & "'"
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_CARTES)
                        If IsNull(VntTempo) Then
                            G_TabProjets(G_IndProjetSelect).lIDCartes = 0
                        Else
                            G_TabProjets(G_IndProjetSelect).lIDCartes = CLng(VntTempo)
                        End If
                    End If
                    frmCartes.Show vbModal
                
                Case ID_ENTITE_PARAMCANAL
                    'recuperer l'ID du param canal select.
                    Texte = "SELECT " & COL_ID_PARAMCANAL & " FROM " & TABLE_PARAMCANAL _
                            & " WHERE " & COL_MNEMO_PARAMCANAL & " ='" _
                            & G_TabProjets(G_IndProjetSelect).frmD.lvListView.SelectedItem & "'"
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_PARAMCANAL)
                        If IsNull(VntTempo) Then
                            G_TabProjets(G_IndProjetSelect).lIDParamCanal = 0
                        Else
                            G_TabProjets(G_IndProjetSelect).lIDParamCanal = CLng(VntTempo)
                        End If
                    End If
                    
                    'frmParamCanal.Show vbModal
                    
                    'il faut verifier si il existe une ihm eq personalise(sous forme d'ActiveX).
                    If (VerifExisteIhm(G_TabProjets(G_IndProjetSelect).lIDInterfCanal, szFichierClasse, ID_ENTITE_PARAMCANAL, vIHMActiveX, True)) Then
                        'Call TraiteIhmChannelPerso(G_TabProjets(G_IndProjetSelect).lIDCanal, szFichierClasse)
                        If vIHMActiveX <> "" Then
                            szFichierClasse = vIHMActiveX
                        End If
                        Call TraiteIhmPChannelPerso(G_TabProjets(G_IndProjetSelect).lIDParamCanal, szFichierClasse)
                        Call MajListeParamCanal
                    Else
                        'Dans ce cas on utilise l'ihm eq standard
                        frmParamCanal.Show vbModal
                    End If
                    
                Case ID_ENTITE_INTERFCANAL
                    'recuperer l'ID de l'interf canal select.
                    Texte = "SELECT " & COL_ID_INTERFCANAL & " FROM " & TABLE_INTERFCANAL _
                            & " WHERE " & COL_MNEMO_INTERFCANAL & " ='" _
                            & G_TabProjets(G_IndProjetSelect).frmD.lvListView.SelectedItem & "'"
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_INTERFCANAL)
                        If IsNull(VntTempo) Then
                            G_TabProjets(G_IndProjetSelect).lIDInterfCanal = 0
                        Else
                            G_TabProjets(G_IndProjetSelect).lIDInterfCanal = CLng(VntTempo)
                        End If
                    End If
                    G_TabProjets(G_IndProjetSelect).szNomInterfCanalOld = G_TabProjets(G_IndProjetSelect).frmD.lvListView.SelectedItem
                    frmInterfCanal.Show vbModal
                    Call MajNoeudInterfCanal(G_TabProjets(G_IndProjetSelect).szNomInterfCanal, MODE_MODIF)
                    
                Case ID_ENTITE_CANAL
                    'recuperer l'ID du canal select.
                    Texte = "SELECT " & COL_ID_CANAL & " FROM " & TABLE_CANAL _
                            & " WHERE " & COL_MNEMO_PARAMCANAL & " ='" _
                            & G_TabProjets(G_IndProjetSelect).frmD.lvListView.SelectedItem & "'"
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_CANAL)
                        If IsNull(VntTempo) Then
                            G_TabProjets(G_IndProjetSelect).lIDCanal = 0
                        Else
                            G_TabProjets(G_IndProjetSelect).lIDCanal = CLng(VntTempo)
                        End If
                    End If
                    
                    'frmCanal.Show vbModal
                    
                    'il faut verifier si il existe une ihm eq personalise(sous forme d'ActiveX).
                    If (VerifExisteIhm(G_TabProjets(G_IndProjetSelect).lIDInterfCanal, szFichierClasse, ID_ENTITE_CANAL, vIHMActiveX, True)) Then
                        'Call TraiteIhmChannelPerso(G_TabProjets(G_IndProjetSelect).lIDCanal, szFichierClasse)
                        If vIHMActiveX <> "" Then
                            szFichierClasse = vIHMActiveX
                        End If
                        Call TraiteIhmChannelPerso(G_TabProjets(G_IndProjetSelect).lIDCanal, szFichierClasse)
                        Call MajListeCanal
                    Else
                        'Dans ce cas on utilise l'ihm eq standard
                        frmCanal.Show vbModal
                    End If
                    
                Case ID_ENTITE_INTERFEQ
                    'recuperer l'ID de l'interf eq select.
                    Texte = "SELECT " & COL_ID_INTERFEQ & " FROM " & TABLE_INTERFEQ _
                            & " WHERE " & COL_MNEMO_INTERFEQ & " ='" _
                            & G_TabProjets(G_IndProjetSelect).frmD.lvListView.SelectedItem & "'"
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_INTERFEQ)
                        If IsNull(VntTempo) Then
                            G_TabProjets(G_IndProjetSelect).lIDInterfEq = 0
                        Else
                            G_TabProjets(G_IndProjetSelect).lIDInterfEq = CLng(VntTempo)
                        End If
                    End If
                    G_TabProjets(G_IndProjetSelect).szNomInterfEqOld = G_TabProjets(G_IndProjetSelect).frmD.lvListView.SelectedItem
                    frmInterfEq.Show vbModal
                    Call MajListeInterfEq
                    Call MajNoeudInterfEq(G_TabProjets(G_IndProjetSelect).szNomInterfEq, MODE_MODIF)
                
                Case ID_ENTITE_EQ
                    'recuperer l'ID  eq select.
                    Texte = "SELECT " & COL_ID_EQ & " FROM " & TABLE_EQ _
                            & " WHERE " & COL_MNEMO_EQ & " ='" _
                            & G_TabProjets(G_IndProjetSelect).frmD.lvListView.SelectedItem & "'"
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_EQ)
                        If IsNull(VntTempo) Then
                            G_TabProjets(G_IndProjetSelect).lIDEq = 0
                        Else
                            G_TabProjets(G_IndProjetSelect).lIDEq = CLng(VntTempo)
                        End If
                    End If
                    G_TabProjets(G_IndProjetSelect).szNomEqOld = G_TabProjets(G_IndProjetSelect).frmD.lvListView.SelectedItem
                    
                    'il faut verifier si il existe une ihm eq personalise(sous forme d'ActiveX).
                    If (VerifExisteIhm(G_TabProjets(G_IndProjetSelect).lIDInterfEq, szFichierClasse, ID_ENTITE_EQ)) Then
                        Call TraiteIhmEqPerso(G_TabProjets(G_IndProjetSelect).lIDEq, szFichierClasse)
                    Else
                        'Dans ce cas on utilise l'ihm eq standard
                        frmEq.Show vbModal
                    End If
                    
                    Call UpdateEquation(G_TabProjets(G_IndProjetSelect).szNomEqOld, G_TabProjets(G_IndProjetSelect).szNomEq, True)
                    
                    Call MajListeEq
                    Call MajNoeudEq(G_TabProjets(G_IndProjetSelect).szNomEq, MODE_MODIF)
                    
                Case ID_ENTITE_BLOC
                    'recuperer l'ID  bloc select.
                    Texte = "SELECT " & COL_ID_BLOCS & " FROM " & TABLE_BLOCS _
                            & " WHERE " & COL_MNEMO_BLOCS & " ='" _
                            & G_TabProjets(G_IndProjetSelect).frmD.lvListView.SelectedItem & "'" _
                            & " AND " & COL_IDEQ_BLOCS & " = " & G_TabProjets(G_IndProjetSelect).lIDEq
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_BLOCS)
                        If IsNull(VntTempo) Then
                            G_TabProjets(G_IndProjetSelect).lIDBloc = 0
                        Else
                            G_TabProjets(G_IndProjetSelect).lIDBloc = CLng(VntTempo)
                        End If
                    End If
                    G_TabProjets(G_IndProjetSelect).szNomBlocOld = G_TabProjets(G_IndProjetSelect).frmD.lvListView.SelectedItem
                    'recuperer l'id de l'interf eq
                    szTmpEq = "SELECT " & COL_IDINTERFEQ_EQ & " FROM " & TABLE_EQ _
                            & " WHERE " & COL_ID_EQ & " =" _
                            & G_TabProjets(G_IndProjetSelect).lIDEq
                    Set RstTmpEq = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szTmpEq)
                    cpt = RstTmpEq.RecordCount
                    If (cpt > 0) Then
                        RstTmpEq.MoveLast
                        VntTempo = RstTmpEq(COL_IDINTERFEQ_EQ)
                        If IsNull(VntTempo) Then
                            G_TabProjets(G_IndProjetSelect).lIDInterfEq = 0
                        Else
                            G_TabProjets(G_IndProjetSelect).lIDInterfEq = CLng(VntTempo)
                        End If
                    End If
                    
                    'il faut verifier si il existe une ihm personalise(sous forme d'ActiveX).
                    If (VerifExisteIhm(G_TabProjets(G_IndProjetSelect).lIDInterfEq, szFichierClasse, ID_ENTITE_BLOC)) Then
                        Call TraiteIhmBlocPerso(G_TabProjets(G_IndProjetSelect).lIDBloc, szFichierClasse)
                    Else
                        'Dans ce cas on utilise l'ihm bloc standard
                        frmBlocs.Show vbModal
                    End If
                    
                    Call MajListeBloc
                    Call MajNoeudBloc(G_TabProjets(G_IndProjetSelect).szNomBloc, MODE_MODIF)
                    
                Case ID_ENTITE_LNK_BLOC
                    Call SelectFenPropriete(lvListView.SelectedItem, CHAINE_VIDE)
                    Call MajListeLnkBloc
                    
                Case ID_ENTITE_DONNEES_E, ID_ENTITE_DONNEES_S, ID_ENTITE_DONNEES_ES
                    'recuperer l'ID  donnees select.
                    Texte = "SELECT " & COL_ID_DONNEES & " FROM " & TABLE_DONNEES _
                            & " WHERE " & COL_MNEMO_DONNEES & " ='" _
                            & G_TabProjets(G_IndProjetSelect).frmD.lvListView.SelectedItem & "'" _
                            & " AND " & COL_IDEQ_DONNEES & " = " & G_TabProjets(G_IndProjetSelect).lIDEq
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_DONNEES)
                        If IsNull(VntTempo) Then
                            G_TabProjets(G_IndProjetSelect).lIDDonnees = 0
                        Else
                            G_TabProjets(G_IndProjetSelect).lIDDonnees = CLng(VntTempo)
                        End If
                    End If
                    'recuperer l'id de l'interf eq
                    szTmpEq = "SELECT " & COL_IDINTERFEQ_EQ & " FROM " & TABLE_EQ _
                            & " WHERE " & COL_ID_EQ & " =" _
                            & G_TabProjets(G_IndProjetSelect).lIDEq
                    Set RstTmpEq = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szTmpEq)
                    cpt = RstTmpEq.RecordCount
                    If (cpt > 0) Then
                        RstTmpEq.MoveLast
                        VntTempo = RstTmpEq(COL_IDINTERFEQ_EQ)
                        If IsNull(VntTempo) Then
                            G_TabProjets(G_IndProjetSelect).lIDInterfEq = 0
                        Else
                            G_TabProjets(G_IndProjetSelect).lIDInterfEq = CLng(VntTempo)
                        End If
                    End If
                    
                    'il faut verifier si il existe une ihm personalise(sous forme d'ActiveX).
                    If (VerifExisteIhm(G_TabProjets(G_IndProjetSelect).lIDInterfEq, szFichierClasse, ID_ENTITE_DONNEES_ES)) Then
                        'les donnees autom s'editent normalement
                        If G_TabProjets(G_IndProjetSelect).frmD.lvListView.SelectedItem.ListSubItems(2).Text = AUTO_ADR_CNXCMD _
                        Or G_TabProjets(G_IndProjetSelect).frmD.lvListView.SelectedItem.ListSubItems(2).Text = AUTO_ADR_CNXIN _
                        Or G_TabProjets(G_IndProjetSelect).frmD.lvListView.SelectedItem.ListSubItems(2).Text = AUTO_ADR_CNXOUT _
                        Or G_TabProjets(G_IndProjetSelect).frmD.lvListView.SelectedItem.ListSubItems(2).Text = AUTO_ADR_CNXSTATE _
                        Or G_TabProjets(G_IndProjetSelect).frmD.lvListView.SelectedItem.ListSubItems(2).Text = AUTO_ADR_CNX_CHANNEL _
                        Or G_TabProjets(G_IndProjetSelect).frmD.lvListView.SelectedItem.ListSubItems(2).Text = AUTO_ADR_POLLING _
                        Or G_TabProjets(G_IndProjetSelect).frmD.lvListView.SelectedItem.ListSubItems(2).Text = AUTO_ADR_IOCTRL_COMMAND _
                        Or G_TabProjets(G_IndProjetSelect).frmD.lvListView.SelectedItem.ListSubItems(2).Text = AUTO_ADR_IOCTRL_STATE _
                        Or G_TabProjets(G_IndProjetSelect).frmD.lvListView.SelectedItem.ListSubItems(2).Text = AUTO_ADR_EQPT_BEGIN_DATE _
                        Or G_TabProjets(G_IndProjetSelect).frmD.lvListView.SelectedItem.ListSubItems(2).Text = AUTO_ADR_EQPT_END_DATE _
                        Then
                            frmDonnees.Show vbModal
                        Else
                            Call TraiteIhmDonneePerso(G_TabProjets(G_IndProjetSelect).lIDDonnees, szFichierClasse)
                        End If
                    Else
                        'Dans ce cas on utilise l'ihm donnee standard
                        frmDonnees.Show vbModal
                    End If
                    
                    Call UpdateEquation(G_TabProjets(G_IndProjetSelect).szMnemoOld, G_TabProjets(G_IndProjetSelect).szMnemoNew, False)
                    
                Case ID_ENTITE_HISTO
                    'recuperer l'ID  histo select.
                    Texte = "SELECT " & COL_ID_HISTO & " FROM " & TABLE_HISTO _
                            & " WHERE " & COL_MNEMO_HISTO & " ='" _
                            & G_TabProjets(G_IndProjetSelect).frmD.lvListView.SelectedItem & "'" _
                            & " AND " & COL_IDEQ_HISTO & " = " & G_TabProjets(G_IndProjetSelect).lIDEq
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_HISTO)
                        If IsNull(VntTempo) Then
                            G_TabProjets(G_IndProjetSelect).lIDHisto = 0
                        Else
                            G_TabProjets(G_IndProjetSelect).lIDHisto = CLng(VntTempo)
                        End If
                    End If
                    'recuperer l'id de l'interf eq
                    szTmpEq = "SELECT " & COL_IDINTERFEQ_EQ & " FROM " & TABLE_EQ _
                            & " WHERE " & COL_ID_EQ & " =" _
                            & G_TabProjets(G_IndProjetSelect).lIDEq
                    Set RstTmpEq = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szTmpEq)
                    cpt = RstTmpEq.RecordCount
                    If (cpt > 0) Then
                        RstTmpEq.MoveLast
                        VntTempo = RstTmpEq(COL_IDINTERFEQ_EQ)
                        If IsNull(VntTempo) Then
                            G_TabProjets(G_IndProjetSelect).lIDInterfEq = 0
                        Else
                            G_TabProjets(G_IndProjetSelect).lIDInterfEq = CLng(VntTempo)
                        End If
                    End If
                    
                    G_TabProjets(G_IndProjetSelect).szNomHistoOld = G_TabProjets(G_IndProjetSelect).frmD.lvListView.SelectedItem
                    
                    'il faut verifier si il existe une ihm personalise(sous forme d'ActiveX).
                    If (VerifExisteIhm(G_TabProjets(G_IndProjetSelect).lIDInterfEq, szFichierClasse, ID_ENTITE_HISTO)) Then
                        Call TraiteIhmHistoPerso(G_TabProjets(G_IndProjetSelect).lIDHisto, szFichierClasse)
                    Else
                        'Dans ce cas on utilise l'ihm histo standard
                        frmHisto.Show vbModal
                    End If
                    
                    Call MajListeHisto
                    Call MajNoeudHisto(G_TabProjets(G_IndProjetSelect).szNomHisto, MODE_MODIF)
                    
                Case ID_ENTITE_LNK_HISTO
                    Call SelectFenPropriete(lvListView.SelectedItem, CHAINE_VIDE)
                    Call MajListeLnkHisto
                    
                Case ID_ENTITE_FICHIERS
                    'recuperer l'ID  fichier select.
                    Texte = "SELECT " & COL_ID_FICHIERS & " FROM " & TABLE_FICHIERS _
                            & " WHERE " & COL_MNEMO_FICHIERS & " ='" _
                            & G_TabProjets(G_IndProjetSelect).frmD.lvListView.SelectedItem & "'" _
                            & " AND " & COL_IDEQ_FICHIERS & " = " & G_TabProjets(G_IndProjetSelect).lIDEq
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_FICHIERS)
                        If IsNull(VntTempo) Then
                            G_TabProjets(G_IndProjetSelect).lIDFichier = 0
                        Else
                            G_TabProjets(G_IndProjetSelect).lIDFichier = CLng(VntTempo)
                        End If
                    End If
                    'recuperer l'id de l'interf eq
                    szTmpEq = "SELECT " & COL_IDINTERFEQ_EQ & " FROM " & TABLE_EQ _
                            & " WHERE " & COL_ID_EQ & " =" _
                            & G_TabProjets(G_IndProjetSelect).lIDEq
                    Set RstTmpEq = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szTmpEq)
                    cpt = RstTmpEq.RecordCount
                    If (cpt > 0) Then
                        RstTmpEq.MoveLast
                        VntTempo = RstTmpEq(COL_IDINTERFEQ_EQ)
                        If IsNull(VntTempo) Then
                            G_TabProjets(G_IndProjetSelect).lIDInterfEq = 0
                        Else
                            G_TabProjets(G_IndProjetSelect).lIDInterfEq = CLng(VntTempo)
                        End If
                    End If
                    
                    'il faut verifier si il existe une ihm eq personalise(sous forme d'ActiveX).
                    If (VerifExisteIhm(G_TabProjets(G_IndProjetSelect).lIDInterfEq, szFichierClasse, ID_ENTITE_FICHIERS)) Then
                        Call TraiteIhmFichierPerso(G_TabProjets(G_IndProjetSelect).lIDFichier, szFichierClasse)
                    Else
                        'Dans ce cas on utilise l'ihm fichier standard
                        frmFichier.Show vbModal
                    End If
                    
                Case ID_ENTITE_DATATION
                    'recuperer l'ID  datation select.
                    Texte = "SELECT " & COL_ID_DATATION & " FROM " & TABLE_DATATION _
                            & " WHERE " & COL_MNEMO_DATATION & " ='" _
                            & G_TabProjets(G_IndProjetSelect).frmD.lvListView.SelectedItem & "'" _
                            & " AND " & COL_IDEQ_DATATION & " = " & G_TabProjets(G_IndProjetSelect).lIDEq
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_DATATION)
                        If IsNull(VntTempo) Then
                            G_TabProjets(G_IndProjetSelect).lIDDatation = 0
                        Else
                            G_TabProjets(G_IndProjetSelect).lIDDatation = CLng(VntTempo)
                        End If
                    End If
                    'recuperer l'id de l'interf eq
                    szTmpEq = "SELECT " & COL_IDINTERFEQ_EQ & " FROM " & TABLE_EQ _
                            & " WHERE " & COL_ID_EQ & " =" _
                            & G_TabProjets(G_IndProjetSelect).lIDEq
                    Set RstTmpEq = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szTmpEq)
                    cpt = RstTmpEq.RecordCount
                    If (cpt > 0) Then
                        RstTmpEq.MoveLast
                        VntTempo = RstTmpEq(COL_IDINTERFEQ_EQ)
                        If IsNull(VntTempo) Then
                            G_TabProjets(G_IndProjetSelect).lIDInterfEq = 0
                        Else
                            G_TabProjets(G_IndProjetSelect).lIDInterfEq = CLng(VntTempo)
                        End If
                    End If
                    
                    'il faut verifier si il existe une ihm personalise(sous forme d'ActiveX).
                    If (VerifExisteIhm(G_TabProjets(G_IndProjetSelect).lIDInterfEq, szFichierClasse, ID_ENTITE_DATATION)) Then
                        Call TraiteIhmDatationPerso(G_TabProjets(G_IndProjetSelect).lIDDatation, szFichierClasse)
                    Else
                        'Dans ce cas on utilise l'ihm datation standard
                        frmDatation.Show vbModal
                    End If
                    
                Case ID_ENTITE_VAR_LOG
                    'recuperer l'ID de var log select.
                    Texte = "SELECT " & COL_ID_VARLOG & " FROM " & TABLE_VARLOG _
                            & " WHERE " & COL_MNEMO_VARLOG & " ='" _
                            & G_TabProjets(G_IndProjetSelect).frmD.lvListView.SelectedItem & "'" _
                            & " AND " & COL_IDEQ_VARLOG & " = " & G_TabProjets(G_IndProjetSelect).lIDEq
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_VARLOG)
                        If IsNull(VntTempo) Then
                            G_TabProjets(G_IndProjetSelect).lIDVarLog = 0
                        Else
                            G_TabProjets(G_IndProjetSelect).lIDVarLog = CLng(VntTempo)
                        End If
                    End If
                    frmVarLog.Show vbModal
                    Call UpdateEquation(G_TabProjets(G_IndProjetSelect).szMnemoOld, G_TabProjets(G_IndProjetSelect).szMnemoNew, False)
                    
                Case ID_ENTITE_VAR_ALARM
                    'recuperer l'ID de var alarm select.
                    Texte = SELECTFROM & TABLE_VARALARM & WHERE & _
                            COL_MNEMO_VARALARM & " = '" & G_TabProjets(G_IndProjetSelect).frmD.lvListView.SelectedItem & "' " & ET & _
                            COL_IDEQ_VARALARM & " = " & G_TabProjets(G_IndProjetSelect).lIDEq
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    If rsCount(G_TabProjets(G_IndProjetSelect).RstProjet) = 1 Then
                        G_TabProjets(G_IndProjetSelect).lIDVarAlarm = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_VARALARM)
                        sAlarmSource.Mnemo = ""
                        sAlarmSource.ID = 0
                        sAlarmSource.Type = 0
                        sAlarmSource.Elements = 0
                        sAlarmSource.EquipmentID = G_TabProjets(G_IndProjetSelect).lIDEq
                        frmVarAlarm.Show vbModal
                    End If
                    Call UpdateEquation(G_TabProjets(G_IndProjetSelect).szMnemoOld, G_TabProjets(G_IndProjetSelect).szMnemoNew, False)
                    
                Case ID_ENTITE_VAR_PHYS
                    'recuperer l'ID de var physique select.
                    Texte = "SELECT " & COL_ID_VARPHYSI & " FROM " & TABLE_VARPHYSI _
                            & " WHERE " & COL_MNEMO_VARPHYSI & " ='" _
                            & G_TabProjets(G_IndProjetSelect).frmD.lvListView.SelectedItem & "'" _
                            & " AND " & COL_IDEQ_VARPHYSI & " = " & G_TabProjets(G_IndProjetSelect).lIDEq
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_VARPHYSI)
                        If IsNull(VntTempo) Then
                            G_TabProjets(G_IndProjetSelect).lIDVarPhy = 0
                        Else
                            G_TabProjets(G_IndProjetSelect).lIDVarPhy = CLng(VntTempo)
                        End If
                    End If
                    frmVarPhy.Show vbModal
                    Call UpdateEquation(G_TabProjets(G_IndProjetSelect).szMnemoOld, G_TabProjets(G_IndProjetSelect).szMnemoNew, False)
                    
                Case ID_ENTITE_VAR_COMPT
                    'recuperer l'ID de var physique select.
                    Texte = "SELECT " & COL_ID_VARCOMPTEUR & " FROM " & TABLE_VARCOMPTEUR _
                            & " WHERE " & COL_MNEMO_VARCOMPTEUR & " ='" _
                            & G_TabProjets(G_IndProjetSelect).frmD.lvListView.SelectedItem & "'" _
                            & " AND " & COL_IDEQ_VARCOMPTEUR & " = " & G_TabProjets(G_IndProjetSelect).lIDEq
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_VARCOMPTEUR)
                        If IsNull(VntTempo) Then
                            G_TabProjets(G_IndProjetSelect).lIDVarCompt = 0
                        Else
                            G_TabProjets(G_IndProjetSelect).lIDVarCompt = CLng(VntTempo)
                        End If
                    End If
                    frmVarCompt.Show vbModal
                    Call UpdateEquation(G_TabProjets(G_IndProjetSelect).szMnemoOld, G_TabProjets(G_IndProjetSelect).szMnemoNew, False)
                    
                Case ID_ENTITE_VAR_CHRONO
                    'recuperer l'ID de var physique select.
                    Texte = "SELECT " & COL_ID_VARCHRONO & " FROM " & TABLE_VARCHRONO _
                            & " WHERE " & COL_MNEMO_VARCHRONO & " ='" _
                            & G_TabProjets(G_IndProjetSelect).frmD.lvListView.SelectedItem & "'" _
                            & " AND " & COL_IDEQ_VARCHRONO & " = " & G_TabProjets(G_IndProjetSelect).lIDEq
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_VARCHRONO)
                        If IsNull(VntTempo) Then
                            G_TabProjets(G_IndProjetSelect).lIDVarChrono = 0
                        Else
                            G_TabProjets(G_IndProjetSelect).lIDVarChrono = CLng(VntTempo)
                        End If
                    End If
                    frmVarChrono.Show vbModal
                    Call UpdateEquation(G_TabProjets(G_IndProjetSelect).szMnemoOld, G_TabProjets(G_IndProjetSelect).szMnemoNew, False)
                    
                Case ID_ENTITE_INTERPOLATION
                    'recuperer l'ID de var physique select.
                    Texte = "SELECT " & COL_ID_INTERPOLATION & " FROM " & TABLE_INTERPOLATION _
                            & " WHERE " & COL_MNEMO_INTERPOLATION & " ='" _
                            & G_TabProjets(G_IndProjetSelect).frmD.lvListView.SelectedItem & "'"
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_INTERPOLATION)
                        If IsNull(VntTempo) Then
                            G_TabProjets(G_IndProjetSelect).lIDInterpolation = 0
                        Else
                            G_TabProjets(G_IndProjetSelect).lIDInterpolation = CLng(VntTempo)
                        End If
                    End If
                    frmInterpolation.Show vbModal
                    MajListeInterpolation
                Case ID_ENTITE_ABAQUE
                    'recuperer l'ID  eq select.
                    Texte = "SELECT " & COL_ID_UF & " FROM " & TABLE_ABAQUE _
                            & " WHERE " & COL_MNEMO_ABAQUE & " ='" _
                            & G_TabProjets(G_IndProjetSelect).frmD.lvListView.SelectedItem & "'"
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_ABAQUE)
                        If IsNull(VntTempo) Then
                            G_TabProjets(G_IndProjetSelect).lIDAbaque = 0
                        Else
                            G_TabProjets(G_IndProjetSelect).lIDAbaque = CLng(VntTempo)
                        End If
                    End If
                    G_TabProjets(G_IndProjetSelect).szNomAbaqueOld = G_TabProjets(G_IndProjetSelect).frmD.lvListView.SelectedItem
                    frmAbaque.Show vbModal
                    Call MajListeAbaque
                    Call MajNoeudAbaque(G_TabProjets(G_IndProjetSelect).szNomAbaque, MODE_MODIF)
                    
                Case ID_ENTITE_LNK_ABAQUE
                    'recuperer l'ID  select.
                    Texte = "SELECT " & COL_IDDESTI_LNKABAQUE & " FROM " & TABLE_LNKABAQUE _
                            & " WHERE " & COL_MNEMODESTI_LNKABAQUE & " ='" _
                            & G_TabProjets(G_IndProjetSelect).frmD.lvListView.SelectedItem & "'"
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDDESTI_LNKABAQUE)
                        If IsNull(VntTempo) Then
                            G_TabProjets(G_IndProjetSelect).lIDAbaqueObjet = 0
                        Else
                            G_TabProjets(G_IndProjetSelect).lIDAbaqueObjet = CLng(VntTempo)
                        End If
                    End If
                    FrmAbaqueObjets.Show vbModal
                    Call MajListeLnkAbaque
                    
                Case ID_ENTITE_SCRIPT
                    'recuperer l'ID du script .
                    Texte = "SELECT " & COL_ID_SCRIPT & " FROM " & TABLE_SCRIPT _
                            & " WHERE " & COL_MNEMO_SCRIPT & " ='" _
                            & G_TabProjets(G_IndProjetSelect).frmD.lvListView.SelectedItem & "'"
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_SCRIPT)
                        If IsNull(VntTempo) Then
                            G_TabProjets(G_IndProjetSelect).lIDScript = 0
                        Else
                            G_TabProjets(G_IndProjetSelect).lIDScript = CLng(VntTempo)
                        End If
                    End If
                    frmScript.Show vbModal
                    
                Case ID_ENTITE_TACHE
                    'recuperer l'ID du script .
                    Texte = "SELECT " & COL_ID_TACHES & " FROM " & TABLE_TACHES _
                            & " WHERE " & COL_MNEMO_TACHES & " ='" _
                            & G_TabProjets(G_IndProjetSelect).frmD.lvListView.SelectedItem & "'"
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_TACHES)
                        If IsNull(VntTempo) Then
                            G_TabProjets(G_IndProjetSelect).lIDTache = 0
                        Else
                            G_TabProjets(G_IndProjetSelect).lIDTache = CLng(VntTempo)
                        End If
                    End If
                    frmTask.Show vbModal
                    
                Case ID_ENTITE_UF
                    'recuperer l'ID  eq select.
                    Texte = "SELECT " & COL_ID_UF & " FROM " & TABLE_UF _
                            & " WHERE " & COL_MNEMO_UF & " ='" _
                            & G_TabProjets(G_IndProjetSelect).frmD.lvListView.SelectedItem & "'" _
                            & " AND " & COL_IDEQ_UF & " = " & G_TabProjets(G_IndProjetSelect).lIDEq
                            
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_UF)
                        If IsNull(VntTempo) Then
                            G_TabProjets(G_IndProjetSelect).lIDUF = 0
                        Else
                            G_TabProjets(G_IndProjetSelect).lIDUF = CLng(VntTempo)
                        End If
                    End If
                    G_TabProjets(G_IndProjetSelect).szNomUFOld = G_TabProjets(G_IndProjetSelect).frmD.lvListView.SelectedItem
                    frmUF.Show vbModal
                    Call MajListeUF
                    Call MajNoeudUF(G_TabProjets(G_IndProjetSelect).szNomUF, MODE_MODIF)
                    
                Case ID_ENTITE_LNK_UF
                    Set itmadd = lvListView.SelectedItem
                    Call SelectFenPropriete(lvListView.SelectedItem, itmadd.SubItems(2))
                    Call MajListeLnkUF
                    
                Case ID_ENTITE_CONTEXTE
                    'recuperer l'ID  eq select.
                    Texte = "SELECT " & COL_ID_CONTEXTE & " FROM " & TABLE_CONTEXTE _
                            & " WHERE " & COL_MNEMO_CONTEXTE & " ='" _
                            & G_TabProjets(G_IndProjetSelect).frmD.lvListView.SelectedItem & "'"
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_CONTEXTE)
                        If IsNull(VntTempo) Then
                            G_TabProjets(G_IndProjetSelect).lIDContexte = 0
                        Else
                            G_TabProjets(G_IndProjetSelect).lIDContexte = CLng(VntTempo)
                        End If
                    End If
                    G_TabProjets(G_IndProjetSelect).szNomContexteOld = G_TabProjets(G_IndProjetSelect).frmD.lvListView.SelectedItem
                    frmContexte.Show vbModal
                    Call MajListeContexte
                    Call MajNoeudContexte(G_TabProjets(G_IndProjetSelect).szNomContexte, MODE_MODIF)
                Case ID_ENTITE_LNK_CONTEXTE
                    Set itmadd = lvListView.SelectedItem
                    Call SelectFenPropriete(lvListView.SelectedItem, itmadd.SubItems(2))
                    Call MajListeLnkContexte
                    
                Case ID_ENTITE_APPLEXT
                    Texte = "SELECT " & COL_APPL_AUTO & " FROM " & TDB_APPLEXT _
                            & " WHERE " & COL_APPL_MNEMO & " ='" _
                            & G_TabProjets(G_IndProjetSelect).frmD.lvListView.SelectedItem & "'"
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_APPL_AUTO)
                        If IsNull(VntTempo) Then
                            G_TabProjets(G_IndProjetSelect).lIDApplExt = 0
                        Else
                            G_TabProjets(G_IndProjetSelect).lIDApplExt = CLng(VntTempo)
                        End If
                    End If
                    G_TabProjets(G_IndProjetSelect).szNomApplExtOld = G_TabProjets(G_IndProjetSelect).frmD.lvListView.SelectedItem
                    formApplExt.Show vbModal
                    
                    Call MajListeApplExt
                    
                    'si modif du nom
                    Call MajNoeudApplExt(G_TabProjets(G_IndProjetSelect).szNomApplExt, MODE_MODIF)
                
                Case ID_ENTITE_LNK_APPLEXT
                    Call ApplExtLoad(Me.lvListView.SelectedItem)
                
                'CF 06/02/07 Ajout
                 Case ID_ENTITE_UF_eq
                    'recuperer l'ID  eq select.
                    Texte = "SELECT " & COL_ID_UF & " FROM " & TABLE_UF _
                            & " WHERE " & COL_MNEMO_UF & " ='" _
                            & G_TabProjets(G_IndProjetSelect).frmD.lvListView.SelectedItem & "'" _
                            & " AND " & COL_IDEQ_UF & " = " & G_TabProjets(G_IndProjetSelect).lIDEq
                            
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_UF)
                        If IsNull(VntTempo) Then
                            G_TabProjets(G_IndProjetSelect).lIDUF = 0
                        Else
                            G_TabProjets(G_IndProjetSelect).lIDUF = CLng(VntTempo)
                        End If
                    End If
                    G_TabProjets(G_IndProjetSelect).szNomUFOld = G_TabProjets(G_IndProjetSelect).frmD.lvListView.SelectedItem
                    frmUF.Show vbModal
                    Call MajListeUF
                    Call MajNoeudUF(G_TabProjets(G_IndProjetSelect).szNomUF, MODE_MODIF)
               
                Case Else
                
            End Select
            
            'restauration du mode reel
            G_usFctDevioStudio = iFctDevioStudio
        End If
        
    End If

End Sub

Public Sub ModifierTree(szItem As String, szParent As String, iNodeType As Integer)
Dim szFichierClasse As String
Dim Texte As String
Dim cpt As Integer
Dim VntTempo  As Variant
Dim szTmpEq As String
Dim RstTmpEq As Recordset
Dim vIHMActiveX As Variant
Dim itmadd
Dim iNode As Integer
Dim iFctDevioStudio As Integer

    If (G_TabProjets(G_IndProjetSelect).bClickTreeView = True) Then
            
        'memo indice du noeud parent
        iNode = G_TabProjets(G_IndProjetSelect).frmD.tvTreeView.SelectedItem.Parent.Index
        
        'si modification interdite: passage temporaire en mode exploitation,
        'pour pouvoir quand meme visualiser l'entite
        iFctDevioStudio = G_usFctDevioStudio
        If G_TabInit(iNodeType).bModif = False Then
            G_usFctDevioStudio = FCT_EXPLOITATION
        End If
        
        If szParent = EQ Then
            'recuperer l'ID  eq select.
            Texte = "SELECT " & COL_ID_EQ & " FROM " & TABLE_EQ _
                    & " WHERE " & COL_MNEMO_EQ & " ='" _
                    & szItem & "'"
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            If (cpt > 0) Then
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_EQ)
                If IsNull(VntTempo) Then
                    G_TabProjets(G_IndProjetSelect).lIDEq = 0
                Else
                    G_TabProjets(G_IndProjetSelect).lIDEq = CLng(VntTempo)
                End If
            End If
            G_TabProjets(G_IndProjetSelect).szNomEqOld = szItem
            
            'il faut verifier si il existe une ihm eq personalise(sous forme d'ActiveX).
            If (VerifExisteIhm(G_TabProjets(G_IndProjetSelect).lIDInterfEq, szFichierClasse, ID_ENTITE_EQ)) Then
                Call TraiteIhmEqPerso(G_TabProjets(G_IndProjetSelect).lIDEq, szFichierClasse)
            Else
                'Dans ce cas on utilise l'ihm eq standard
                frmEq.Show vbModal
            End If
            
            Call MajNoeudEq(G_TabProjets(G_IndProjetSelect).szNomEq, MODE_MODIF)
            Call InitListeEq
            Call MajListeEq
            G_TabProjets(G_IndProjetSelect).frmD.tvTreeView.Nodes.Item(iNode).Selected = True
             
        ElseIf szParent = INTERFEQ Then
            'recuperer l'ID de l'interf eq select.
            Texte = "SELECT " & COL_ID_INTERFEQ & " FROM " & TABLE_INTERFEQ _
                    & " WHERE " & COL_MNEMO_INTERFEQ & " ='" _
                    & szItem & "'"
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            If (cpt > 0) Then
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_INTERFEQ)
                If IsNull(VntTempo) Then
                    G_TabProjets(G_IndProjetSelect).lIDInterfEq = 0
                Else
                    G_TabProjets(G_IndProjetSelect).lIDInterfEq = CLng(VntTempo)
                End If
            End If
            G_TabProjets(G_IndProjetSelect).szNomInterfEqOld = szItem
            frmInterfEq.Show vbModal
            
            
            Call MajNoeudInterfEq(G_TabProjets(G_IndProjetSelect).szNomInterfEq, MODE_MODIF)
            Call InitListeInterfEq
            Call MajListeInterfEq
            G_TabProjets(G_IndProjetSelect).frmD.tvTreeView.Nodes.Item(iNode).Selected = True
            
        ElseIf szParent = INTERFCANAL Then
            'recuperer l'ID de l'interf canal select.
            Texte = "SELECT " & COL_ID_INTERFCANAL & " FROM " & TABLE_INTERFCANAL _
                    & " WHERE " & COL_MNEMO_INTERFCANAL & " ='" _
                    & szItem & "'"
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            If (cpt > 0) Then
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_INTERFCANAL)
                If IsNull(VntTempo) Then
                    G_TabProjets(G_IndProjetSelect).lIDInterfCanal = 0
                Else
                    G_TabProjets(G_IndProjetSelect).lIDInterfCanal = CLng(VntTempo)
                End If
            End If
            G_TabProjets(G_IndProjetSelect).szNomInterfCanalOld = szItem
            frmInterfCanal.Show vbModal
            
            Call MajNoeudInterfCanal(G_TabProjets(G_IndProjetSelect).szNomInterfCanal, MODE_MODIF)
            Call InitListeInterfCanal
            Call MajListeInterfCanal
            G_TabProjets(G_IndProjetSelect).frmD.tvTreeView.Nodes.Item(iNode).Selected = True
                
        End If
        
        'restauration du mode reel
        G_usFctDevioStudio = iFctDevioStudio
    
    End If

End Sub

Public Sub Exploiter()
Dim Texte As String
Dim cpt As Integer
Dim VntTempo As Variant

    If (G_TabProjets(G_IndProjetSelect).bClickTreeView = True) Then
        If (G_TabProjets(G_IndProjetSelect).frmD.lvListView.ListItems.COUNT > 0) Then
    
        'suivant la select dans l'arbre
        Select Case G_TabProjets(G_IndProjetSelect).TypeNoeud
            Case ID_ENTITE_EQ
                'recuperer l'ID  eq select.
                Texte = "SELECT " & COL_ID_EQ & " FROM " & TABLE_EQ _
                        & " WHERE " & COL_MNEMO_EQ & " ='" _
                        & G_TabProjets(G_IndProjetSelect).frmD.lvListView.SelectedItem & "'"
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_EQ)
                    If IsNull(VntTempo) Then
                        G_TabProjets(G_IndProjetSelect).lIDEq = 0
                    Else
                        G_TabProjets(G_IndProjetSelect).lIDEq = CLng(VntTempo)
                    End If
                End If
                G_TabProjets(G_IndProjetSelect).szNomEqOld = G_TabProjets(G_IndProjetSelect).frmD.lvListView.SelectedItem
                frmEqExpl.Show vbModal
                
            Case ID_ENTITE_BLOC
                'recuperer l'ID  bloc select.
                Texte = "SELECT " & COL_ID_BLOCS & " FROM " & TABLE_BLOCS _
                        & " WHERE " & COL_MNEMO_BLOCS & " ='" _
                        & G_TabProjets(G_IndProjetSelect).frmD.lvListView.SelectedItem & "'"
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_BLOCS)
                    If IsNull(VntTempo) Then
                        G_TabProjets(G_IndProjetSelect).lIDBloc = 0
                    Else
                        G_TabProjets(G_IndProjetSelect).lIDBloc = CLng(VntTempo)
                    End If
                End If
                G_TabProjets(G_IndProjetSelect).szNomBlocOld = G_TabProjets(G_IndProjetSelect).frmD.lvListView.SelectedItem
                frmBlocsExpl.Show vbModal
                
            Case ID_ENTITE_LNK_BLOC
                'recuperer l'ID  donnees select.
                Texte = "SELECT " & COL_ID_DONNEES & " FROM " & TABLE_DONNEES _
                        & " WHERE " & COL_MNEMO_DONNEES & " ='" _
                        & G_TabProjets(G_IndProjetSelect).frmD.lvListView.SelectedItem & "'" _
                        & " AND " & COL_IDEQ_DONNEES & "=" & G_TabProjets(G_IndProjetSelect).lIDEq
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_DONNEES)
                    If IsNull(VntTempo) Then
                        G_TabProjets(G_IndProjetSelect).lIDDonnees = 0
                    Else
                        G_TabProjets(G_IndProjetSelect).lIDDonnees = CLng(VntTempo)
                    End If
                    frmDonneesExpl.Show vbModal
                End If
                
            Case ID_ENTITE_DONNEES_E, ID_ENTITE_DONNEES_S, ID_ENTITE_DONNEES_ES
                'recuperer l'ID  donnees select.
                Texte = "SELECT " & COL_ID_DONNEES & " FROM " & TABLE_DONNEES _
                        & " WHERE " & COL_MNEMO_DONNEES & " ='" _
                        & G_TabProjets(G_IndProjetSelect).frmD.lvListView.SelectedItem & "'" _
                        & " AND " & COL_IDEQ_DONNEES & "=" & G_TabProjets(G_IndProjetSelect).lIDEq
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_DONNEES)
                    If IsNull(VntTempo) Then
                        G_TabProjets(G_IndProjetSelect).lIDDonnees = 0
                    Else
                        G_TabProjets(G_IndProjetSelect).lIDDonnees = CLng(VntTempo)
                    End If
                End If
                frmDonneesExpl.Show vbModal
            
            Case ID_ENTITE_HISTO
                'recuperer l'ID  histo select.
                Texte = "SELECT " & COL_ID_HISTO & " FROM " & TABLE_HISTO _
                        & " WHERE " & COL_MNEMO_HISTO & " ='" _
                        & G_TabProjets(G_IndProjetSelect).frmD.lvListView.SelectedItem & "'" _
                        & " AND " & COL_IDEQ_HISTO & "=" & G_TabProjets(G_IndProjetSelect).lIDEq
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_HISTO)
                    If IsNull(VntTempo) Then
                        G_TabProjets(G_IndProjetSelect).lIDHisto = 0
                    Else
                        G_TabProjets(G_IndProjetSelect).lIDHisto = CLng(VntTempo)
                    End If
                End If
                frmHistoExpl.Show vbModal
                
            Case ID_ENTITE_FICHIERS
                'recuperer l'ID  fichier select.
                Texte = "SELECT " & COL_ID_FICHIERS & " FROM " & TABLE_FICHIERS _
                        & " WHERE " & COL_MNEMO_FICHIERS & " ='" _
                        & G_TabProjets(G_IndProjetSelect).frmD.lvListView.SelectedItem & "'" _
                        & " AND " & COL_IDEQ_FICHIERS & " = " & G_TabProjets(G_IndProjetSelect).lIDEq
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_FICHIERS)
                    If IsNull(VntTempo) Then
                        G_TabProjets(G_IndProjetSelect).lIDFichier = 0
                    Else
                        G_TabProjets(G_IndProjetSelect).lIDFichier = CLng(VntTempo)
                    End If
                End If
                frmFichierExpl.Show vbModal
                
            Case ID_ENTITE_DATATION
                'recuperer l'ID  datation select.
                Texte = "SELECT " & COL_ID_DATATION & " FROM " & TABLE_DATATION _
                        & " WHERE " & COL_MNEMO_DATATION & " ='" _
                        & G_TabProjets(G_IndProjetSelect).frmD.lvListView.SelectedItem & "'" _
                        & " AND " & COL_IDEQ_DATATION & " =" & G_TabProjets(G_IndProjetSelect).lIDEq
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_DATATION)
                    If IsNull(VntTempo) Then
                        G_TabProjets(G_IndProjetSelect).lIDDatation = 0
                    Else
                        G_TabProjets(G_IndProjetSelect).lIDDatation = CLng(VntTempo)
                    End If
                End If
                frmDatationExpl.Show vbModal
                
            Case ID_ENTITE_LNK_APPLEXT
                Call ApplExtLoad(Me.tvTreeView.SelectedItem)
                
            Case Else
            
        End Select
        End If
    End If
End Sub


Private Sub lvListView_KeyDown(KeyCode As Integer, Shift As Integer)

    'si tvTreeView Selected
    If (G_TabProjets(G_IndProjetSelect).bClickTreeView = True) Then
        If (G_usFctDevioStudio = FCT_EXPLOITATION) Then
            'si combi Touche Ctrl E
            If (KeyCode = vbKeyE And Shift = vbCtrlMask) Then
                Call Exploiter
            End If
        Else
            'si combi touches Ctrl C
            If (KeyCode = vbKeyC And Shift = vbCtrlMask) Then
                Call Copier
            End If
            'si combi touches Ctrl V
            If (KeyCode = vbKeyV And Shift = vbCtrlMask) Then
                Call Coller
            End If
        
            'Touche DEL
            If (KeyCode = vbKeyDelete) Then
                Call Supp
            End If
            
            'si combi Touche Ctrl M
            If (KeyCode = vbKeyM And Shift = vbCtrlMask) Then
                Call Modifier
            End If
            
            'si combi Touche Ctrl N
            If (KeyCode = vbKeyN And Shift = vbCtrlMask) Then
                Call Nouveau
            End If
        End If
    End If
End Sub

Public Sub Copier()
Dim CptCopier As Long
Dim i As Integer
Dim Texte As String
Dim cpt As Integer
Dim Ind As Long
Dim VntTempo As Variant

    'on recherche le nb entite a copier
    CptCopier = 0
    For i = 1 To lvListView.ListItems.COUNT
        'si au moins un item de select.
        If (lvListView.ListItems.Item(i).Selected) Then
            CptCopier = CptCopier + 1
        End If
    Next i
    'allocation du buffer copier
    ReDim G_TabProjets(G_IndProjetSelect).lIDEntiteCopier(CptCopier)
    G_TabProjets(G_IndProjetSelect).lCptIDEntiteCopier = CptCopier
    Ind = 0
    For i = 1 To lvListView.ListItems.COUNT
        'si au moins un item de select.
        If (lvListView.ListItems.Item(i).Selected) Then
            'suivant l'entité select
            Select Case G_TabProjets(G_IndProjetSelect).TypeNoeud
                Case ID_ENTITE_CARTES
                Case ID_ENTITE_INTERFCANAL
                Case ID_ENTITE_CANAL
                Case ID_ENTITE_PARAMCANAL
                Case ID_ENTITE_INTERFEQ
                Case ID_ENTITE_EQ
                Case ID_ENTITE_VAR_LOG
                Case ID_ENTITE_VAR_ALARM
                Case ID_ENTITE_VAR_PHYS
                Case ID_ENTITE_VAR_COMPT
                Case ID_ENTITE_VAR_CHRONO
                
                Case ID_ENTITE_DONNEES_E, ID_ENTITE_DONNEES_S, ID_ENTITE_DONNEES_ES
                    If (lvListView.ListItems.COUNT > 0) Then
                        'recupere l'ID
                        Texte = "SELECT " & COL_ID_DONNEES & " FROM " & TABLE_DONNEES _
                                & " WHERE " & COL_MNEMO_DONNEES & " ='" & lvListView.ListItems.Item(i).Text & "'" _
                                & " AND " & COL_IDEQ_DONNEES & "=" & G_TabProjets(G_IndProjetSelect).lIDEq
                        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                        If (cpt > 0) Then
                            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_DONNEES)
                            If IsNull(VntTempo) Then
                                G_TabProjets(G_IndProjetSelect).lIDEntiteCopier(Ind) = 0
                            Else
                                G_TabProjets(G_IndProjetSelect).lIDEntiteCopier(Ind) = CLng(VntTempo)
                            End If
                        End If
                    End If
                
                Case ID_ENTITE_HISTO
                Case ID_ENTITE_FICHIERS
                Case ID_ENTITE_DATATION
                    
            End Select
            Ind = Ind + 1
        End If
    Next i

End Sub

Sub Coller()

    If G_TabInit(G_TabProjets(G_IndProjetSelect).TypeNoeud).bCreation = True Then
        'suivant l'entité select
        Select Case G_TabProjets(G_IndProjetSelect).TypeNoeud
            Case ID_ENTITE_CARTES
            Case ID_ENTITE_INTERFCANAL
            Case ID_ENTITE_CANAL
            Case ID_ENTITE_PARAMCANAL
            Case ID_ENTITE_INTERFEQ
            Case ID_ENTITE_EQ
            Case ID_ENTITE_VAR_LOG
            Case ID_ENTITE_VAR_ALARM
            Case ID_ENTITE_VAR_PHYS
            Case ID_ENTITE_VAR_COMPT
            Case ID_ENTITE_VAR_CHRONO
            Case ID_ENTITE_DONNEES_E, ID_ENTITE_DONNEES_S, ID_ENTITE_DONNEES_ES
                Call CollerDonnees
            Case ID_ENTITE_HISTO
            Case ID_ENTITE_FICHIERS
            Case ID_ENTITE_DATATION
                
        End Select
    Else
        MsgBox DllLoadResString(5638), vbInformation, DllLoadResString(1035)
    End If
    
End Sub

Sub CollerDonnees()
Dim Mnemo As String
Dim TypeDonnees As Integer
Dim lIDSnmp  As Long
Dim szAdrSnmp  As String
Dim lNumType  As Long
Dim i As Integer
Dim cpt As Integer
Dim Texte As String
Dim VntTempo As Variant
Dim IDBloc As Long
Dim Adresse As String
Dim Delta As Double
Dim IOType As Integer
Dim Periode As Long
Dim NbElts As Integer
Dim IDEq As Long
Dim Opc As Boolean
Dim Dde As Boolean
Dim Archive As Boolean
Dim Snmp As Boolean
Dim Evt As Integer
Dim Dem As Integer
Dim DemVal As Double
Dim Description As String
Dim bConstuit As Boolean
Dim szMnemoLong As String
Dim NomEq As String
Dim rstTmp2 As Recordset
Dim CptEq2 As Long
Dim CptEq As Long
Dim InfoDico As INFO_DICO
Dim Retour As Long

    For i = 0 To G_TabProjets(G_IndProjetSelect).lCptIDEntiteCopier - 1
        'recupere le mnemo
        Texte = "SELECT * FROM " & TABLE_DONNEES _
                & " WHERE " & COL_ID_DONNEES & " = " & G_TabProjets(G_IndProjetSelect).lIDEntiteCopier(i)
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If (cpt > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            'mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_DONNEES)
            If IsNull(VntTempo) Then
                Mnemo = CHAINE_VIDE
            Else
                Mnemo = CStr(VntTempo)
            End If
            'ID Bloc
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDBLOC_DONNEES)
            If IsNull(VntTempo) Then
                IDBloc = 0
            Else
                IDBloc = CLng(VntTempo)
            End If
            'Adresse
'            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_DONNEES)
'            If IsNull(VntTempo) Then
'                Adresse = CHAINE_VIDE
'            Else
'                Adresse = CStr(VntTempo)
'            End If
            Adresse = ADRESSE_INCONNUE
            
            'Delta
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DELTA_DONNEES)
            If IsNull(VntTempo) Then
                Delta = 0
            Else
                Delta = CDbl(VntTempo)
            End If
            'iotype
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IOTYPE_DONNEES)
            If IsNull(VntTempo) Then
                IOType = 0
            Else
                IOType = CInt(VntTempo)
            End If
            'Periode
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PERIODE_DONNEES)
            If IsNull(VntTempo) Then
                Periode = 0
            Else
                Periode = CLng(VntTempo)
            End If
            'Type donnees
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_DONNEES)
            If IsNull(VntTempo) Then
                TypeDonnees = 0
            Else
                TypeDonnees = CInt(VntTempo)
            End If
            'nb elts
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_NBELT_DONNEES)
            If IsNull(VntTempo) Then
                NbElts = 0
            Else
                NbElts = CInt(VntTempo)
            End If
            'id eq
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_DONNEES)
            If IsNull(VntTempo) Then
                IDEq = 0
            Else
                IDEq = CLng(VntTempo)
            End If
            'Opc
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_DONNEES)
            If IsNull(VntTempo) Then
                Opc = 0
            Else
                Opc = CBool(VntTempo)
            End If
            'dde
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_DONNEES)
            If IsNull(VntTempo) Then
                Dde = 0
            Else
                Dde = CBool(VntTempo)
            End If
            'Archive
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_DONNEES)
            If IsNull(VntTempo) Then
                Archive = 0
            Else
                Archive = CBool(VntTempo)
            End If
            'snmp
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_DONNEES)
            If IsNull(VntTempo) Then
                Snmp = 0
            Else
                Snmp = CBool(VntTempo)
            End If
            'evt
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_DONNEES)
            If IsNull(VntTempo) Then
                Evt = 0
            Else
                Evt = CInt(VntTempo)
            End If
            'dem
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEM_DONNEES)
            If IsNull(VntTempo) Then
                Dem = 0
            Else
                Dem = CInt(VntTempo)
            End If
            'dem val
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEMVALINIT_DONNEES)
            If IsNull(VntTempo) Then
                DemVal = 0
            Else
                DemVal = CDbl(VntTempo)
            End If
            'Description
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_DONNEES)
            If IsNull(VntTempo) Then
                Description = 0
            Else
                Description = CStr(VntTempo)
            End If
            
            Mnemo = RechercheNouvMnemo(Mnemo, TABLE_DONNEES, COL_MNEMO_DONNEES, COL_ID_DONNEES)
            
            If (Mnemo <> CHAINE_VIDE) Then
                'On enregistre le nouveau
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_DONNEES)
                G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_DONNEES) = Mnemo
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_DONNEES) = Description
                'G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_DONNEES) = Adresse
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_DONNEES) = Mnemo
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_DONNEES) = Opc
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_DONNEES) = Dde
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_DONNEES) = Archive
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_DONNEES) = Snmp
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_DONNEES) = Evt
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEM_DONNEES) = Dem
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEMVALINIT_DONNEES) = DemVal
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDBLOC_DONNEES) = IDBloc
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_DONNEES) = TypeDonnees
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_NBELT_DONNEES) = NbElts
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_DELTA_DONNEES) = Delta
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_PERIODE_DONNEES) = Periode
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_IOTYPE_DONNEES) = IOType
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_DONNEES) = IDEq
                'Maj dans la table cartes
                G_TabProjets(G_IndProjetSelect).RstProjet.Update
                
                '=========================================
                'Maj DICO
                'rechercher un indice dans le fichier dico
            
                'recupere le nouveau id
                Texte = "SELECT " & COL_ID_DONNEES & " FROM " & TABLE_DONNEES & " WHERE " _
                        & COL_MNEMO_DONNEES & "='" & Mnemo & "'" _
                        & " AND " & COL_IDEQ_DONNEES & "=" & IDEq
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_DONNEES)
                    If IsNull(VntTempo) Then
                        lNumType = 0
                    Else
                        lNumType = CLng(VntTempo)
                    End If
                End If
                
                InfoDico.bSnmp = Snmp
                InfoDico.lNumBloc = IDBloc
                InfoDico.lNumTypeInterne = lNumType
                
                InfoDico.szMnemo = Mnemo
                InfoDico.szDescription = Description
                'Modif CF 27/11/07
                'InfoDico.usType = TypeDonnees
                If TypeDonnees <> DEVIO_DATA_STRING Then
                    If NbElts > 1 Then
                        InfoDico.usType = DEVIO_DATA_ARRAY
                    Else
                        InfoDico.usType = TypeDonnees
                    End If
                Else
                    InfoDico.usType = TypeDonnees
                End If

                
                InfoDico.lNumEq = IDEq
                If (RechercheIndiceDico(InfoDico)) Then
                    Retour = MajInfoDico(InfoDico, True)
                Else
                    Retour = MajInfoDico(InfoDico, False)
                End If
                '=========================================
                Retour = MajBDBinDonnees(InfoDico)
                
                'si entite appartient a un bloc
                If (IDBloc > 0) Then
                    Retour = MajBDBinBlocSingle(IDBloc)
                End If
                
            End If
            
            'rechercher dans la table eq le nom de l'eq
            NomEq = RenseigneNomEq(IDEq)
            
            szMnemoLong = NomEq & SEPARATEUR_NOMLONG & Mnemo
            
            'complete le fichier tmp pour verif eq
            bConstuit = ConstruitTabVarDonneesFic(szMnemoLong, TypeDonnees)
            
            'si entite de type SNMP
            If (Snmp) Then
                'recupere le nouveau id
                Texte = "SELECT " & COL_ID_DONNEES & " FROM " & TABLE_DONNEES & " WHERE " _
                        & COL_MNEMO_DONNEES & "='" & Mnemo & "'" _
                        & " AND " & COL_IDEQ_DONNEES & "=" & G_TabProjets(G_IndProjetSelect).lIDEq
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_DONNEES)
                    If IsNull(VntTempo) Then
                        lNumType = 0
                    Else
                        lNumType = CLng(VntTempo)
                    End If
                End If
                ''''''''''''''''''''''''''''''''''''
                'creation d'un nouvelle adresse SNMP
                ''''''''''''''''''''''''''''''''''''
                'recup l ID Snmp
                lIDSnmp = RecupIDSnmp()
                
                'affectation de l'adr snmp
                szAdrSnmp = CStr(lIDSnmp)
                Call MajTableSnmp(lNumType, TypeDonnees, szAdrSnmp)
            End If
        End If
    Next i
    Call MajListeDonnees
End Sub
Sub Supp()

    If G_TabInit(G_TabProjets(G_IndProjetSelect).TypeNoeud).bSupp = True Then
        'suivant l'entité select
        Select Case G_TabProjets(G_IndProjetSelect).TypeNoeud
            Case ID_ENTITE_CARTES
                Call SuppCarte
                Call MajListeCartes
            Case ID_ENTITE_INTERFCANAL
                Call SuppInterfCanal
                Call MajListeInterfCanal
            Case ID_ENTITE_CANAL
                Call SuppCanal
                Call MajListeCanal
            Case ID_ENTITE_PARAMCANAL
                Call SuppParamCanal
                Call MajListeParamCanal
            Case ID_ENTITE_INTERFEQ
                Call SuppInterfEq
                Call MajListeInterfEq
            Case ID_ENTITE_EQ
                Call SuppEq
                Call MajListeEq
            Case ID_ENTITE_BLOC
                Call SuppBloc
                Call MajListeBloc
            Case ID_ENTITE_LNK_BLOC
                Call SuppLnkBloc
                Call MajListeLnkBloc
            Case ID_ENTITE_VAR_LOG
                Call SuppVarLog
                Call MajListeVarLog
            Case ID_ENTITE_VAR_ALARM
                Call SuppVarAlarm
                Call MajListeVarAlarm
            Case ID_ENTITE_VAR_PHYS
                Call SuppVarPhy
                Call MajListeVarPhy
            Case ID_ENTITE_VAR_COMPT
                Call SuppVarCompt
                Call MajListeVarCompt
            Case ID_ENTITE_VAR_CHRONO
                Call SuppVarChrono
                Call MajListeVarChrono
            Case ID_ENTITE_INTERPOLATION
                Call SuppInterpolation
                Call MajListeInterpolation
            Case ID_ENTITE_ABAQUE
                Call SuppAbaque
                Call MajListeAbaque
            Case ID_ENTITE_LNK_ABAQUE
                Call SuppLnkAbaque
                Call MajListeLnkAbaque
            Case ID_ENTITE_DONNEES_E, ID_ENTITE_DONNEES_S, ID_ENTITE_DONNEES_ES
                Call SuppDonnees
                Call MajListeDonnees
            Case ID_ENTITE_HISTO
                Call SuppHisto
                Call MajListeHisto
            Case ID_ENTITE_FICHIERS
                Call SuppFichier
                Call MajListeFichier
            Case ID_ENTITE_DATATION
                Call SuppDatation
                Call MajListeDatation
            Case ID_ENTITE_SCRIPT
                Call SuppScript
                Call MajListeScript
            Case ID_ENTITE_TACHE
                Call SuppTache
                Call MajListeTaches
            Case ID_ENTITE_UF
                Call SuppUF
                Call MajListeUF
            Case ID_ENTITE_LNK_UF
                Call SuppLnkUF
                Call MajListeLnkUF
            Case ID_ENTITE_CONTEXTE
                Call SuppContexte
                Call MajListeContexte
            Case ID_ENTITE_LNK_CONTEXTE
                Call SuppLnkContexte
                Call MajListeLnkContexte
            Case ID_ENTITE_LNK_HISTO
                Call SuppLnkHisto
                Call MajListeLnkHisto
            Case ID_ENTITE_APPLEXT
                Call SuppApplExt
                Call MajListeApplExt
            'CF 6/02/07 ajout
            Case ID_ENTITE_UF_eq
              Call SuppUF
              Call MajListeUF
          
        End Select
    Else
        MsgBox DllLoadResString(5639), vbInformation, DllLoadResString(5037)
    End If
    
End Sub

Private Sub TimerPauseMsgInfo_Timer()
    TimerPauseMsgInfo.Enabled = False
    TimerMsgInfo.Enabled = True
End Sub

Private Sub TimerReCompil_Timer()

    TimerReCompil.Enabled = False
    
    If G_TabProjets(G_IndProjetSelect).bMustCompil = True Then
        FrmConfCompile.Show vbModal
    End If
    
End Sub

Private Sub TimerVerifVersionBase_Timer()
    'si version bd bin Ok
    If (VerifVersionBase()) Then
    Else
        TimerVerifVersionBase.Enabled = False
        'message signalant que la base a été modifier
        MsgBox DllLoadResString(CLng(5467)), vbOKOnly + vbInformation, DllLoadResString(CLng(5202))
    End If
End Sub


Private Sub tvTreeView_Click()
Dim toto, i
    For i = 1 To tvTreeView.Nodes.COUNT
        If (tvTreeView.Nodes.Item(i).Selected = True) Then
            G_TabProjets(G_IndProjetSelect).iIndTreeView = i
            Exit For
        End If
    Next i
End Sub

Private Sub tvTreeView_DblClick()
    If (G_usFctDevioStudio <> FCT_EXPLOITATION) Then
        'attention au triple click !!!
        'Call Nouveau
    End If
End Sub

Public Sub Nouveau()
Dim szFichierClasse As String
Dim szTmpEq As String
Dim RstTmpEq As Recordset
Dim cpt As Integer
Dim VntTempo As Variant
Dim vIHMActiveX As Variant
Dim lIDEqSave As Long

    If G_TabInit(G_TabProjets(G_IndProjetSelect).TypeNoeud).bCreation = True Then
        'selon le noeud select.
        Select Case G_TabProjets(G_IndProjetSelect).TypeNoeud
            Case ID_ENTITE_CARTES
                G_TabProjets(G_IndProjetSelect).lIDCartes = 0
                frmCartes.Show vbModal
                
            Case ID_ENTITE_PARAMCANAL
                G_TabProjets(G_IndProjetSelect).lIDParamCanal = 0
                'frmParamCanal.Show vbModal
                'il faut verifier si il existe une ihm personalise(sous forme d'ActiveX).
                If (VerifExisteIhm(G_TabProjets(G_IndProjetSelect).lIDInterfCanal, szFichierClasse, ID_ENTITE_PARAMCANAL, vIHMActiveX, True)) Then
                    'Call TraiteIhmChannelPerso(G_TabProjets(G_IndProjetSelect).lIDCanal, szFichierClasse)
                    If vIHMActiveX <> "" Then
                        szFichierClasse = vIHMActiveX
                    End If
                    Call TraiteIhmPChannelPerso(G_TabProjets(G_IndProjetSelect).lIDParamCanal, szFichierClasse)
                    Call MajListeParamCanal
                Else
                    'Dans ce cas on utilise l'ihm standard
                    frmParamCanal.Show vbModal
                End If
                
            Case ID_ENTITE_INTERFCANAL
                G_TabProjets(G_IndProjetSelect).lIDInterfCanal = 0
                frmInterfCanal.Show vbModal
                Call MajNoeudInterfCanal(G_TabProjets(G_IndProjetSelect).szNomInterfCanal, MODE_CREATION)
                
            Case ID_ENTITE_CANAL
                G_TabProjets(G_IndProjetSelect).lIDCanal = 0
                'il faut verifier si il existe une ihm personalise(sous forme d'ActiveX).
                If (VerifExisteIhm(G_TabProjets(G_IndProjetSelect).lIDInterfCanal, szFichierClasse, ID_ENTITE_CANAL, vIHMActiveX, True)) Then
                    'Call TraiteIhmChannelPerso(G_TabProjets(G_IndProjetSelect).lIDCanal, szFichierClasse)
                    If vIHMActiveX <> "" Then
                        szFichierClasse = vIHMActiveX
                    End If
                    Call TraiteIhmChannelPerso(G_TabProjets(G_IndProjetSelect).lIDCanal, szFichierClasse)
                    Call MajListeCanal
                Else
                    'Dans ce cas on utilise l'ihm standard
                    frmCanal.Show vbModal
                End If
                
            Case ID_ENTITE_INTERFEQ
                G_TabProjets(G_IndProjetSelect).lIDInterfEq = 0
                frmInterfEq.Show vbModal
                Call MajListeInterfEq
                Call MajNoeudInterfEq(G_TabProjets(G_IndProjetSelect).szNomInterfEq, MODE_CREATION)
                
            Case ID_ENTITE_EQ
                'G_TabProjets(G_IndProjetSelect).lIDEq = 0
                'verifier le nb d'eq configure
                If (VerifNombreEq(G_TabProjets(G_IndProjetSelect).lIDInterfEq)) Then
                    G_TabProjets(G_IndProjetSelect).lIDEq = 0
                    'il faut verifier si il existe une ihm personalise(sous forme d'ActiveX).
                    If (VerifExisteIhm(G_TabProjets(G_IndProjetSelect).lIDInterfEq, szFichierClasse, ID_ENTITE_EQ)) Then
                        Call TraiteIhmEqPerso(G_TabProjets(G_IndProjetSelect).lIDEq, szFichierClasse)
                    Else
                        'Dans ce cas on utilise l'ihm eq standard
                        frmEq.Show vbModal
                    End If
                    
                    Call MajListeEq
                    Call MajNoeudEq(G_TabProjets(G_IndProjetSelect).szNomEq, MODE_CREATION)
                Else
                    'message le nb d'eq est atteind
                    MsgBox DllLoadResString(CLng(5509)), vbOKOnly + vbCritical, DllLoadResString(CLng(5001))
                End If
            
                'Call MajListeEq
                'Call MajNoeudEq(G_TabProjets(G_IndProjetSelect).szNomEq, MODE_CREATION)
                
            Case ID_ENTITE_BLOC
                G_TabProjets(G_IndProjetSelect).lIDBloc = 0
                'recuperer l'id de l'interf eq
                szTmpEq = "SELECT " & COL_IDINTERFEQ_EQ & " FROM " & TABLE_EQ _
                        & " WHERE " & COL_ID_EQ & " =" _
                        & G_TabProjets(G_IndProjetSelect).lIDEq
                Set RstTmpEq = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szTmpEq)
                cpt = RstTmpEq.RecordCount
                If (cpt > 0) Then
                    RstTmpEq.MoveLast
                    VntTempo = RstTmpEq(COL_IDINTERFEQ_EQ)
                    If IsNull(VntTempo) Then
                        G_TabProjets(G_IndProjetSelect).lIDInterfEq = 0
                    Else
                        G_TabProjets(G_IndProjetSelect).lIDInterfEq = CLng(VntTempo)
                    End If
                End If
                'il faut verifier si il existe une ihm personalise(sous forme d'ActiveX).
                If (VerifExisteIhm(G_TabProjets(G_IndProjetSelect).lIDInterfEq, szFichierClasse, ID_ENTITE_BLOC)) Then
                    Call TraiteIhmBlocPerso(G_TabProjets(G_IndProjetSelect).lIDBloc, szFichierClasse)
                Else
                    'Dans ce cas on utilise l'ihm bloc standard
                    frmBlocs.Show vbModal
                End If
                
                Call MajListeBloc
                Call MajNoeudBloc(G_TabProjets(G_IndProjetSelect).szNomBloc, MODE_CREATION)
                
            Case ID_ENTITE_LNK_BLOC
                'recuperer l'id de l'interf eq
                szTmpEq = "SELECT " & COL_IDINTERFEQ_EQ & " FROM " & TABLE_EQ _
                        & " WHERE " & COL_ID_EQ & " =" _
                        & G_TabProjets(G_IndProjetSelect).lIDEq
                Set RstTmpEq = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szTmpEq)
                cpt = RstTmpEq.RecordCount
                If (cpt > 0) Then
                    RstTmpEq.MoveLast
                    VntTempo = RstTmpEq(COL_IDINTERFEQ_EQ)
                    If IsNull(VntTempo) Then
                        G_TabProjets(G_IndProjetSelect).lIDInterfEq = 0
                    Else
                        G_TabProjets(G_IndProjetSelect).lIDInterfEq = CLng(VntTempo)
                    End If
                End If
                
                'il faut verifier si il existe une ihm personalise(sous forme d'ActiveX).
                If (VerifExisteIhm(G_TabProjets(G_IndProjetSelect).lIDInterfEq, szFichierClasse, ID_ENTITE_BLOC)) Then
                    'rien
                Else
                    'si au moins un projet d'ouvert
                    If (G_ComptProjet > 0) Then
                        G_usModeListeEntite = MODE_LISTE_LNK_BLOC
                        'suivant le type de bloc
                        Select Case G_TabProjets(G_IndProjetSelect).usTypeIOBloc
                        Case TYPE_E
                            ' que les donnees de type ES ou E
                            G_szFiltreSup = " AND (" & COL_IOTYPE_DONNEES & " = " & TYPE_E _
                                            & " OR " & COL_IOTYPE_DONNEES & " = " & TYPE_ES & ")"
                        Case TYPE_S
                            ' que les donnees de type ES ou S
                            G_szFiltreSup = " AND (" & COL_IOTYPE_DONNEES & " = " & TYPE_S _
                                            & " OR " & COL_IOTYPE_DONNEES & " = " & TYPE_ES & ")"
                        Case Else
                            G_szFiltreSup = CHAINE_VIDE
                        End Select
                        
                        'exclusion des var interne a l'equipement
                        G_szFiltreSup = G_szFiltreSup & ET & InternalVariableExclusion
                        
                        'recuperer le nom de l'eq
                        G_TabProjets(G_IndProjetSelect).szNomEqSelectListeEntite = _
                            RenseigneNomEq(G_TabProjets(G_IndProjetSelect).lIDEq)
                        G_szDonneesSel = CHAINE_VIDE
                        FrmListeEntite.lvListView.MultiSelect = True
                        FrmListeEntite.Show vbModal
                    End If
                    Call MajTableLnkBloc
                    Call MajListeLnkBloc
                End If
                
            Case ID_ENTITE_DONNEES_E, ID_ENTITE_DONNEES_S, ID_ENTITE_DONNEES_ES
                G_TabProjets(G_IndProjetSelect).lIDDonnees = 0
                
                If G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_DONNEES_E Then
                    G_TabProjets(G_IndProjetSelect).usTypeIO = TYPE_E
                ElseIf G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_DONNEES_S Then
                    G_TabProjets(G_IndProjetSelect).usTypeIO = TYPE_S
                Else
                    G_TabProjets(G_IndProjetSelect).usTypeIO = TYPE_ES
                End If
                
                'recuperer l'id de l'interf eq
                szTmpEq = "SELECT " & COL_IDINTERFEQ_EQ & " FROM " & TABLE_EQ _
                        & " WHERE " & COL_ID_EQ & " =" _
                        & G_TabProjets(G_IndProjetSelect).lIDEq
                Set RstTmpEq = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szTmpEq)
                cpt = RstTmpEq.RecordCount
                If (cpt > 0) Then
                    RstTmpEq.MoveLast
                    VntTempo = RstTmpEq(COL_IDINTERFEQ_EQ)
                    If IsNull(VntTempo) Then
                        G_TabProjets(G_IndProjetSelect).lIDInterfEq = 0
                    Else
                        G_TabProjets(G_IndProjetSelect).lIDInterfEq = CLng(VntTempo)
                    End If
                End If
                'il faut verifier si il existe une ihm personalise(sous forme d'ActiveX).
                If (VerifExisteIhm(G_TabProjets(G_IndProjetSelect).lIDInterfEq, szFichierClasse, ID_ENTITE_DONNEES_ES)) Then
                    Call TraiteIhmDonneePerso(G_TabProjets(G_IndProjetSelect).lIDDonnees, szFichierClasse)
                Else
                    'Dans ce cas on utilise l'ihm donnee standard
                    frmDonnees.Show vbModal
                End If
                
            Case ID_ENTITE_HISTO
                G_TabProjets(G_IndProjetSelect).lIDHisto = 0
                'recuperer l'id de l'interf eq
                szTmpEq = "SELECT " & COL_IDINTERFEQ_EQ & " FROM " & TABLE_EQ _
                        & " WHERE " & COL_ID_EQ & " =" _
                        & G_TabProjets(G_IndProjetSelect).lIDEq
                Set RstTmpEq = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szTmpEq)
                cpt = RstTmpEq.RecordCount
                If (cpt > 0) Then
                    RstTmpEq.MoveLast
                    VntTempo = RstTmpEq(COL_IDINTERFEQ_EQ)
                    If IsNull(VntTempo) Then
                        G_TabProjets(G_IndProjetSelect).lIDInterfEq = 0
                    Else
                        G_TabProjets(G_IndProjetSelect).lIDInterfEq = CLng(VntTempo)
                    End If
                End If
                'il faut verifier si il existe une ihm personalise(sous forme d'ActiveX).
                If (VerifExisteIhm(G_TabProjets(G_IndProjetSelect).lIDInterfEq, szFichierClasse, ID_ENTITE_HISTO)) Then
                    Call TraiteIhmHistoPerso(G_TabProjets(G_IndProjetSelect).lIDHisto, szFichierClasse)
                Else
                    'Dans ce cas on utilise l'ihm histo standard
                    frmHisto.Show vbModal
                End If
                
                Call MajListeHisto
                Call MajNoeudHisto(G_TabProjets(G_IndProjetSelect).szNomHisto, MODE_CREATION)
                
            Case ID_ENTITE_FICHIERS
                G_TabProjets(G_IndProjetSelect).lIDFichier = 0
                'recuperer l'id de l'interf eq
                szTmpEq = "SELECT " & COL_IDINTERFEQ_EQ & " FROM " & TABLE_EQ _
                        & " WHERE " & COL_ID_EQ & " =" _
                        & G_TabProjets(G_IndProjetSelect).lIDEq
                Set RstTmpEq = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szTmpEq)
                cpt = RstTmpEq.RecordCount
                If (cpt > 0) Then
                    RstTmpEq.MoveLast
                    VntTempo = RstTmpEq(COL_IDINTERFEQ_EQ)
                    If IsNull(VntTempo) Then
                        G_TabProjets(G_IndProjetSelect).lIDInterfEq = 0
                    Else
                        G_TabProjets(G_IndProjetSelect).lIDInterfEq = CLng(VntTempo)
                    End If
                End If
                'il faut verifier si il existe une ihm personalise(sous forme d'ActiveX).
                If (VerifExisteIhm(G_TabProjets(G_IndProjetSelect).lIDInterfEq, szFichierClasse, ID_ENTITE_FICHIERS)) Then
                    Call TraiteIhmFichierPerso(G_TabProjets(G_IndProjetSelect).lIDFichier, szFichierClasse)
                Else
                    'Dans ce cas on utilise l'ihm fichier standard
                    frmFichier.Show vbModal
                End If
                
            Case ID_ENTITE_DATATION
                G_TabProjets(G_IndProjetSelect).lIDDatation = 0
                'recuperer l'id de l'interf eq
                szTmpEq = "SELECT " & COL_IDINTERFEQ_EQ & " FROM " & TABLE_EQ _
                        & " WHERE " & COL_ID_EQ & " =" _
                        & G_TabProjets(G_IndProjetSelect).lIDEq
                Set RstTmpEq = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szTmpEq)
                cpt = RstTmpEq.RecordCount
                If (cpt > 0) Then
                    RstTmpEq.MoveLast
                    VntTempo = RstTmpEq(COL_IDINTERFEQ_EQ)
                    If IsNull(VntTempo) Then
                        G_TabProjets(G_IndProjetSelect).lIDInterfEq = 0
                    Else
                        G_TabProjets(G_IndProjetSelect).lIDInterfEq = CLng(VntTempo)
                    End If
                End If
                'il faut verifier si il existe une ihm personalise(sous forme d'ActiveX).
                If (VerifExisteIhm(G_TabProjets(G_IndProjetSelect).lIDInterfEq, szFichierClasse, ID_ENTITE_DATATION)) Then
                    Call TraiteIhmDatationPerso(G_TabProjets(G_IndProjetSelect).lIDDatation, szFichierClasse)
                Else
                    'Dans ce cas on utilise l'ihm datation standard
                    frmDatation.Show vbModal
                End If
                
            Case ID_ENTITE_VAR_LOG
                ' Ajout CF 19/02/07
                ' Mémorisation, si double click sur l'entité lIDEq est changé
                lIDEqSave = G_TabProjets(G_IndProjetSelect).lIDEq
                G_TabProjets(G_IndProjetSelect).lIDVarLog = 0
                frmVarLog.Show vbModal
                'Restauration
                G_TabProjets(G_IndProjetSelect).lIDEq = lIDEqSave
                
            Case ID_ENTITE_VAR_ALARM
                ' Ajout CF 19/02/07
                ' Mémorisation, si double click sur l'entité lIDEq est changé
                lIDEqSave = G_TabProjets(G_IndProjetSelect).lIDEq
                G_TabProjets(G_IndProjetSelect).lIDVarAlarm = 0
                sAlarmSource.Mnemo = ""
                sAlarmSource.ID = 0
                sAlarmSource.Type = 0
                sAlarmSource.Elements = 0
                sAlarmSource.EquipmentID = G_TabProjets(G_IndProjetSelect).lIDEq
                
                frmVarAlarm.Show vbModal
                'Restauration
                G_TabProjets(G_IndProjetSelect).lIDEq = lIDEqSave
                
            Case ID_ENTITE_VAR_CHRONO
                ' Ajout CF 19/02/07
                ' Mémorisation, si double click sur l'entité lIDEq est changé
                lIDEqSave = G_TabProjets(G_IndProjetSelect).lIDEq
                G_TabProjets(G_IndProjetSelect).lIDVarChrono = 0
                frmVarChrono.Show vbModal
                'Restauration
                G_TabProjets(G_IndProjetSelect).lIDEq = lIDEqSave
              
            Case ID_ENTITE_VAR_COMPT
                ' Ajout CF 19/02/07
                ' Mémorisation, si double click sur l'entité lIDEq est changé
                lIDEqSave = G_TabProjets(G_IndProjetSelect).lIDEq
                G_TabProjets(G_IndProjetSelect).lIDVarCompt = 0
                frmVarCompt.Show vbModal
                'Restauration
                G_TabProjets(G_IndProjetSelect).lIDEq = lIDEqSave
               
            Case ID_ENTITE_VAR_PHYS
                ' Ajout CF 19/02/07
                ' Mémorisation, si double click sur l'entité lIDEq est changé
                lIDEqSave = G_TabProjets(G_IndProjetSelect).lIDEq
                G_TabProjets(G_IndProjetSelect).lIDVarPhy = 0
                frmVarPhy.Show vbModal
                'Restauration
                G_TabProjets(G_IndProjetSelect).lIDEq = lIDEqSave
            
            Case ID_ENTITE_INTERPOLATION
                G_TabProjets(G_IndProjetSelect).lIDInterpolation = 0
                frmInterpolation.Show vbModal
                MajListeInterpolation
                
            Case ID_ENTITE_ABAQUE
                G_TabProjets(G_IndProjetSelect).lIDAbaque = 0
                frmAbaque.Show vbModal
                Call MajListeAbaque
                Call MajNoeudAbaque(G_TabProjets(G_IndProjetSelect).szNomAbaque, MODE_CREATION)
                
            Case ID_ENTITE_LNK_ABAQUE
                'si au moins un projet d'ouvert
                If (G_ComptProjet > 0) Then
                    G_TabProjets(G_IndProjetSelect).lIDAbaqueObjet = 0
                    FrmAbaqueObjets.Show vbModal
                End If
                Call MajListeLnkAbaque
                
            Case ID_ENTITE_SCRIPT
                G_TabProjets(G_IndProjetSelect).lIDScript = 0
                frmScript.Show vbModal
                
            Case ID_ENTITE_TACHE
                G_TabProjets(G_IndProjetSelect).lIDTache = 0
                frmTask.Show vbModal
                
            Case ID_ENTITE_UF
                G_TabProjets(G_IndProjetSelect).lIDUF = 0
                frmUF.Show vbModal
                Call MajListeUF
                Call MajNoeudUF(G_TabProjets(G_IndProjetSelect).szNomUF, MODE_CREATION)
                
            Case ID_ENTITE_UF_eq
                G_TabProjets(G_IndProjetSelect).lIDUF = 0
                frmUF.Show vbModal
                Call MajListeUF
                Call MajNoeudUF(G_TabProjets(G_IndProjetSelect).szNomUF, MODE_CREATION)
                
            Case ID_ENTITE_LNK_UF
                'si au moins un projet d'ouvert
                If (G_ComptProjet > 0) Then
                    If G_TabProjets(G_IndProjetSelect).lIDEq > 0 Then
                        G_usModeListeEntite = MODE_LISTE_LNK_UF_EQ
                        'recuperer le nom de l'eq
                        G_TabProjets(G_IndProjetSelect).szNomEqSelectListeEntite = _
                            RenseigneNomEq(G_TabProjets(G_IndProjetSelect).lIDEq)
                        
                        
                    Else
                        G_usModeListeEntite = MODE_LISTE_LNK_UF
                        G_TabProjets(G_IndProjetSelect).szNomEqSelectListeEntite = ""
                    End If
                    
                    'G_usModeListeEntite = MODE_LISTE_LNK_UF
                    G_szFiltreSup = CHAINE_VIDE
                    G_szDonneesSel = CHAINE_VIDE
                    FrmListeEntite.lvListView.MultiSelect = True
                    ' Ajout CF 19/02/07
                    ' Mémorisation, si double click sur l'entité lIDEq est changé
                    lIDEqSave = G_TabProjets(G_IndProjetSelect).lIDEq

                    FrmListeEntite.Show vbModal
                    
                    'Restauration
                    G_TabProjets(G_IndProjetSelect).lIDEq = lIDEqSave

                End If
                Call MajTableLnkUF
                Call MajListeLnkUF
                
            Case ID_ENTITE_CONTEXTE
                G_TabProjets(G_IndProjetSelect).lIDContexte = 0
                frmContexte.Show vbModal
                Call MajListeContexte
                Call MajNoeudContexte(G_TabProjets(G_IndProjetSelect).szNomContexte, MODE_CREATION)
                
            Case ID_ENTITE_LNK_CONTEXTE
                'si au moins un projet d'ouvert
                If (G_ComptProjet > 0) Then
                    G_usModeListeEntite = MODE_LISTE_LNK
                    G_szFiltreSup = CHAINE_VIDE
                    G_szDonneesSel = CHAINE_VIDE
                    FrmListeEntite.lvListView.MultiSelect = True
                    FrmListeEntite.Show vbModal
                End If
                Call MajTableLnkContexte
                Call MajListeLnkContexte
                
            Case ID_ENTITE_LNK_HISTO
                'recuperer l'id de l'interf eq
                szTmpEq = "SELECT " & COL_IDINTERFEQ_EQ & " FROM " & TABLE_EQ _
                        & " WHERE " & COL_ID_EQ & " =" _
                        & G_TabProjets(G_IndProjetSelect).lIDEq
                Set RstTmpEq = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szTmpEq)
                cpt = RstTmpEq.RecordCount
                If (cpt > 0) Then
                    RstTmpEq.MoveLast
                    VntTempo = RstTmpEq(COL_IDINTERFEQ_EQ)
                    If IsNull(VntTempo) Then
                        G_TabProjets(G_IndProjetSelect).lIDInterfEq = 0
                    Else
                        G_TabProjets(G_IndProjetSelect).lIDInterfEq = CLng(VntTempo)
                    End If
                End If
                
                'il faut verifier si il existe une ihm personalise(sous forme d'ActiveX).
                If (VerifExisteIhm(G_TabProjets(G_IndProjetSelect).lIDInterfEq, szFichierClasse, ID_ENTITE_HISTO)) Then
                    'rien
                Else
                    'si au moins un projet d'ouvert
                    If (G_ComptProjet > 0) Then
                        G_usModeListeEntite = MODE_LISTE_LNK_HISTO
                        G_szFiltreSup = " AND (" & COL_IDEQ_DONNEES & " = " & _
                                    G_TabProjets(G_IndProjetSelect).lIDEq & ")"
                        
                        'exclusion des var interne a l'equipement
                        G_szFiltreSup = G_szFiltreSup & ET & InternalVariableExclusion
                        
                        'recuperer le nom de l'eq
                        szTmpEq = "SELECT " & COL_MNEMO_EQ & " FROM " & TABLE_EQ _
                                & " WHERE " & COL_ID_EQ & " =" _
                                & G_TabProjets(G_IndProjetSelect).lIDEq
                        Set RstTmpEq = _
                        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szTmpEq)
                        cpt = RstTmpEq.RecordCount
                        If (cpt > 0) Then
                            RstTmpEq.MoveLast
                            VntTempo = RstTmpEq(COL_MNEMO_EQ)
                            If IsNull(VntTempo) Then
                                G_TabProjets(G_IndProjetSelect).szNomEqSelectListeEntite = CHAINE_VIDE
                            Else
                                G_TabProjets(G_IndProjetSelect).szNomEqSelectListeEntite = CStr(VntTempo)
                            End If
                        End If
                        
                        G_szDonneesSel = CHAINE_VIDE
                        FrmListeEntite.lvListView.MultiSelect = True
                        FrmListeEntite.Show vbModal
                    End If
                    
                    Call MajTableLnkHisto
                    Call MajListeLnkHisto
                End If
                
            Case ID_ENTITE_APPLEXT
                G_TabProjets(G_IndProjetSelect).lIDApplExt = 0
                formApplExt.Show vbModal
                Call MajNoeudApplExt(G_TabProjets(G_IndProjetSelect).szNomApplExt, MODE_CREATION)
                
            Case ID_ENTITE_LNK_APPLEXT
                Call ApplExtLoad(Me.tvTreeView.SelectedItem)
                
            Case Else
                'cas ou le double clic a lieu sur une entite
                On Error GoTo ErrorSwitch 'lors de l'ouverture d'1 projet, aucun noeud selectionne
                If G_TabProjets(G_IndProjetSelect).frmD.tvTreeView.SelectedItem.Index > 1 Then
                    'If (G_usFctDevioStudio <> FCT_EXPLOITATION) Then
                        
                        If G_TabProjets(G_IndProjetSelect).frmD.tvTreeView.SelectedItem.Parent = EQ Then
                            Call ModifierTree(G_TabProjets(G_IndProjetSelect).frmD.tvTreeView.SelectedItem, G_TabProjets(G_IndProjetSelect).frmD.tvTreeView.SelectedItem.Parent, ID_ENTITE_EQ)
                        ElseIf G_TabProjets(G_IndProjetSelect).frmD.tvTreeView.SelectedItem.Parent = INTERFEQ Then
                            Call ModifierTree(G_TabProjets(G_IndProjetSelect).frmD.tvTreeView.SelectedItem, G_TabProjets(G_IndProjetSelect).frmD.tvTreeView.SelectedItem.Parent, ID_ENTITE_INTERFEQ)
                        ElseIf G_TabProjets(G_IndProjetSelect).frmD.tvTreeView.SelectedItem.Parent = INTERFCANAL Then
                            Call ModifierTree(G_TabProjets(G_IndProjetSelect).frmD.tvTreeView.SelectedItem, G_TabProjets(G_IndProjetSelect).frmD.tvTreeView.SelectedItem.Parent, ID_ENTITE_INTERFCANAL)
                        End If
                    'End If
                End If
                On Error GoTo 0
        End Select
    Else
        MsgBox DllLoadResString(5638), vbInformation, DllLoadResString(1035)
    End If
    
ErrorSwitch:
    'rien
    
End Sub

Public Sub NewAlarm()
Dim szReq As String
Dim rs As Recordset
Dim bAlarm As Boolean

    bAlarm = False
    
    If (G_TabProjets(G_IndProjetSelect).bClickTreeView = True) Then
        If (G_TabProjets(G_IndProjetSelect).frmD.lvListView.ListItems.COUNT > 0) Then
            Select Case G_TabProjets(G_IndProjetSelect).TypeNoeud
            Case ID_ENTITE_EQ
                szReq = SELECTFROM & TABLE_EQ & WHERE & _
                        COL_MNEMO_EQ & " = '" & G_TabProjets(G_IndProjetSelect).frmD.lvListView.SelectedItem & "'"
                Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
                If rsCount(rs) = 1 Then
                    sAlarmSource.Mnemo = rs(COL_MNEMO_EQ)
                    sAlarmSource.ID = rs(COL_ID_EQ)
                    sAlarmSource.Type = DEVIO_EQUIPMENT
                    sAlarmSource.Elements = 1
                    sAlarmSource.EquipmentID = rs(COL_ID_EQ)
                    bAlarm = True
                    G_TabProjets(G_IndProjetSelect).lIDEq = rs(COL_ID_EQ)
                End If
                
            Case ID_ENTITE_DONNEES_E, ID_ENTITE_DONNEES_S, ID_ENTITE_DONNEES_ES
                szReq = SELECTFROM & TABLE_DONNEES & WHERE & _
                        COL_MNEMO_DONNEES & " = '" & G_TabProjets(G_IndProjetSelect).frmD.lvListView.SelectedItem & "' " & ET & _
                        COL_IDEQ_DONNEES & " = " & G_TabProjets(G_IndProjetSelect).lIDEq
                Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
                If rsCount(rs) = 1 Then
                    sAlarmSource.Mnemo = rs(COL_MNEMO_DONNEES)
                    sAlarmSource.ID = rs(COL_ID_DONNEES)
                    sAlarmSource.Type = rs(COL_TYPE_DONNEES)
                    sAlarmSource.Elements = rs(COL_NBELT_DONNEES)
                    sAlarmSource.Elements = rs(COL_NBELT_DONNEES)
                    sAlarmSource.EquipmentID = rs(COL_IDEQ_DONNEES)
                    bAlarm = True
                End If
                
            Case ID_ENTITE_VAR_LOG
                szReq = SELECTFROM & TABLE_VARLOG & WHERE & _
                        COL_MNEMO_VARLOG & " = '" & G_TabProjets(G_IndProjetSelect).frmD.lvListView.SelectedItem & "' " & ET & _
                        COL_IDEQ_VARLOG & " = " & G_TabProjets(G_IndProjetSelect).lIDEq
                Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
                If rsCount(rs) = 1 Then
                    sAlarmSource.Mnemo = rs(COL_MNEMO_VARLOG)
                    sAlarmSource.ID = rs(COL_ID_VARLOG)
                    sAlarmSource.Type = DEVIO_DATA_LOGICAL
                    sAlarmSource.Elements = 1
                    sAlarmSource.EquipmentID = rs(COL_IDEQ_VARLOG)
                    bAlarm = True
                End If
                    
            Case ID_ENTITE_VAR_ALARM
                szReq = SELECTFROM & TABLE_VARALARM & WHERE & _
                        COL_MNEMO_VARALARM & " = '" & G_TabProjets(G_IndProjetSelect).frmD.lvListView.SelectedItem & "' " & ET & _
                        COL_IDEQ_VARALARM & " = " & G_TabProjets(G_IndProjetSelect).lIDEq
                Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
                If rsCount(rs) = 1 Then
                    sAlarmSource.Mnemo = rs(COL_MNEMO_VARALARM)
                    sAlarmSource.ID = rs(COL_ID_VARALARM)
                    sAlarmSource.Type = DEVIO_DATA_ALARM
                    sAlarmSource.Elements = 1
                    sAlarmSource.EquipmentID = rs(COL_IDEQ_VARALARM)
                    bAlarm = True
                End If
                
            Case ID_ENTITE_VAR_PHYS
                szReq = SELECTFROM & TABLE_VARPHYSI & " WHERE " & _
                        COL_MNEMO_VARPHYSI & " ='" & G_TabProjets(G_IndProjetSelect).frmD.lvListView.SelectedItem & "' " & ET & _
                        COL_IDEQ_VARPHYSI & " = " & G_TabProjets(G_IndProjetSelect).lIDEq
                Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
                If rsCount(rs) = 1 Then
                    sAlarmSource.Mnemo = rs(COL_MNEMO_VARPHYSI)
                    sAlarmSource.ID = rs(COL_ID_VARPHYSI)
                    sAlarmSource.Type = DEVIO_DATA_PHYSICAL
                    sAlarmSource.Elements = 1
                    sAlarmSource.EquipmentID = rs(COL_IDEQ_VARPHYSI)
                    bAlarm = True
                End If
                
            Case ID_ENTITE_VAR_COMPT
                szReq = SELECTFROM & TABLE_VARCOMPTEUR & " WHERE " & _
                        COL_MNEMO_VARCOMPTEUR & " ='" & G_TabProjets(G_IndProjetSelect).frmD.lvListView.SelectedItem & "' " & ET & _
                        COL_IDEQ_VARCOMPTEUR & " = " & G_TabProjets(G_IndProjetSelect).lIDEq
                Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
                If rsCount(rs) = 1 Then
                    sAlarmSource.Mnemo = rs(COL_MNEMO_VARPHYSI)
                    sAlarmSource.ID = rs(COL_ID_VARCOMPTEUR)
                    sAlarmSource.Type = DEVIO_DATA_COUNTER
                    sAlarmSource.Elements = 1
                    sAlarmSource.EquipmentID = rs(COL_IDEQ_VARPHYSI)
                    bAlarm = True
                End If
                
            Case ID_ENTITE_VAR_CHRONO
                szReq = SELECTFROM & TABLE_VARCHRONO & " WHERE " & _
                        COL_MNEMO_VARCHRONO & " ='" & G_TabProjets(G_IndProjetSelect).frmD.lvListView.SelectedItem & "' " & ET & _
                        COL_IDEQ_VARCHRONO & " = " & G_TabProjets(G_IndProjetSelect).lIDEq
                Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
                If rsCount(rs) = 1 Then
                    sAlarmSource.Mnemo = rs(COL_MNEMO_VARCHRONO)
                    sAlarmSource.ID = rs(COL_ID_VARCHRONO)
                    sAlarmSource.Type = DEVIO_DATA_COUNTER
                    sAlarmSource.Elements = 1
                    sAlarmSource.EquipmentID = rs(COL_IDEQ_VARCHRONO)
                    bAlarm = True
                End If
            
            End Select
        End If
    End If
    
    If bAlarm = True Then
        G_TabProjets(G_IndProjetSelect).lIDVarAlarm = 0
        frmVarAlarm.Show vbModal
    End If
    
End Sub

Private Sub lvListView_MouseDown(Button As Integer, Shift As Integer, X As Single, Y As Single)
    
    If Button = 2 Then
        If (G_TabProjets(G_IndProjetSelect).bClickTreeView = True) Then
            If (G_TabProjets(G_IndProjetSelect).TypeNoeud <> ID_ENTITE_PERE) Then
                Call ParamEditMenu(Me.lvListView.ListItems.COUNT)
                'affichage menu
                PopupMenu fMainForm.mnucPrinc
            End If
        End If
    End If
    
End Sub
Function MajArbre(iProjet As Integer)
Dim nodX As Node
Dim cpt, i As Integer
Dim Retour As Boolean
Dim VntTempo  As Variant
Dim tab_eq() As TableEq
Dim tab_interfeq() As TableInterfEq
Dim rstTmp As Recordset
Dim RstTmpEq, RstTmpCanal As Recordset
Dim CptInterfCanal As Integer
Dim CptInterfEq As Integer
Dim Texte As String
Dim CptEq As Integer
Dim indEq As Integer
Dim Y As Long
Dim Cptbloc As Integer
Dim X As Long
Dim szNomBloc As String
Dim szNomInterfCanal As String
Dim usIDInterfCanal As Long
Dim usTypeIO As Integer
Dim CptAbaque As Integer
Dim cptContexte As Integer
Dim cptuf As Integer
Dim CptHisto As Integer
Dim CptApplExt As Integer
Dim szNomApplExt As String
Dim iApplExt As Integer

    Retour = False
    
    'Init de l'arbre
    tvTreeView.Nodes.Clear
    
    'Noeud DIEU (Nom de la BD )
    Set nodX = tvTreeView.Nodes.Add(, tvwFirst, CH_KEY_TV & SERVER, G_TabProjets(iProjet).NomProjet, 1, 1)
    
    'les noeuds de 1er niveau sont etendus / ouverts (visibles sans clic)
    nodX.EnsureVisible
    
    'Noeud CARTES
    If (G_TabInit(ID_ENTITE_CARTES).bVisible) Then
        Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & SERVER, tvwChild, CH_KEY_TV & CARTES, CARTES, 2, 2)
        'les noeuds de 1er niveau sont etendus / ouverts (visibles sans clic)
        nodX.EnsureVisible
    End If
                                    
    'Noeud Interf Canal
    If (G_TabInit(ID_ENTITE_INTERFCANAL).bVisible) Then
        Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & SERVER, tvwChild, CH_KEY_TV & INTERFCANAL, INTERFCANAL, 3, 3)
                                        
        'les noeuds de 1er niveau sont etendus / ouverts (visibles sans clic)
        nodX.EnsureVisible
        
        'ouvrir la table des interf canal
        Set G_TabProjets(iProjet).RstProjet = _
        G_TabProjets(iProjet).DbProjet.OpenRecordset(TABLE_INTERFCANAL)
        CptInterfCanal = G_TabProjets(iProjet).RstProjet.RecordCount
        If (CptInterfCanal > 0) Then
            G_TabProjets(iProjet).RstProjet.MoveLast
            CptInterfCanal = G_TabProjets(iProjet).RstProjet.RecordCount
            'ReDim tab_interfeq(CptInterfEq)
            G_TabProjets(iProjet).RstProjet.MoveFirst
            For i = 1 To CptInterfCanal
                VntTempo = G_TabProjets(iProjet).RstProjet(COL_MNEMO_INTERFCANAL)
                szNomInterfCanal = VntTempo
                Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & INTERFCANAL, tvwChild, CH_KEY_TV & VntTempo, VntTempo, 3, 3)
                
                VntTempo = G_TabProjets(iProjet).RstProjet(COL_ID_INTERFCANAL)
                usIDInterfCanal = CLng(VntTempo)
                
                'Noeud Param Canal
                If (G_TabInit(ID_ENTITE_PARAMCANAL).bVisible) Then
                    Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & szNomInterfCanal, tvwChild, CH_KEY_TV & PARAMCANAL & CH_USCORE & usIDInterfCanal, PARAMCANAL, 5, 5)
                End If
                
                'canal
                If (G_TabInit(ID_ENTITE_CANAL).bVisible) Then
                    Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & szNomInterfCanal, tvwChild, CH_KEY_TV & CANAL & CH_USCORE & usIDInterfCanal, CANAL, 4, 4)
                End If
                
                G_TabProjets(iProjet).RstProjet.MoveNext
            Next i
        End If
    End If
    
    'Noeud Interf eq
    If (G_TabInit(ID_ENTITE_INTERFEQ).bVisible) Then
        Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & SERVER, tvwChild, CH_KEY_TV & INTERFEQ, INTERFEQ, 6, 6)
        'les noeuds de 1er niveau sont etendus / ouverts (visibles sans clic)
        nodX.EnsureVisible
                                        
        'ouvrir la table des interf eq
        Set G_TabProjets(iProjet).RstProjet = _
        G_TabProjets(iProjet).DbProjet.OpenRecordset(TABLE_INTERFEQ)
        CptInterfEq = G_TabProjets(iProjet).RstProjet.RecordCount
        If (CptInterfEq > 0) Then
            G_TabProjets(iProjet).RstProjet.MoveLast
            CptInterfEq = G_TabProjets(iProjet).RstProjet.RecordCount
            ReDim tab_interfeq(CptInterfEq)
            G_TabProjets(iProjet).RstProjet.MoveFirst
            For i = 1 To CptInterfEq
                VntTempo = G_TabProjets(iProjet).RstProjet(COL_MNEMO_INTERFEQ)
                tab_interfeq(i).szNom = VntTempo
                VntTempo = G_TabProjets(iProjet).RstProjet(COL_ID_INTERFEQ)
                tab_interfeq(i).usID = CLng(VntTempo)
                Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & INTERFEQ, tvwChild, CH_KEY_TV & EQ & CH_USCORE & tab_interfeq(i).usID, tab_interfeq(i).szNom, 6, 6)
                
                'equipement
                If (G_TabInit(ID_ENTITE_EQ).bVisible) Then

                    'recherche des eq appartenant a l'interf eq
                    Texte = "SELECT * FROM " & TABLE_EQ _
                            & " WHERE " & COL_IDINTERFEQ_EQ & " = " & tab_interfeq(i).usID & ORDERBY & COL_MNEMO_EQ
                    Set RstTmpEq = _
                    G_TabProjets(iProjet).DbProjet.OpenRecordset(Texte)
                    CptEq = RstTmpEq.RecordCount
                    If (CptEq > 0) Then
                        RstTmpEq.MoveLast
                        CptEq = RstTmpEq.RecordCount
                        ReDim tab_eq(CptEq)
                        RstTmpEq.MoveFirst
                        For indEq = 1 To CptEq
                            VntTempo = RstTmpEq(COL_MNEMO_EQ)
                            tab_eq(indEq).szNom = VntTempo
                
                            VntTempo = RstTmpEq(COL_ID_EQ)
                            Y = CLng(VntTempo)
                            'nom de l'eq
                            Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & EQ & CH_USCORE & tab_interfeq(i).usID, tvwChild, CH_KEY_TV & tab_eq(indEq).szNom, tab_eq(indEq).szNom, 7, 7)
                            
                            'bloc
                            If (G_TabInit(ID_ENTITE_BLOC).bVisible) Then
                                Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & tab_eq(indEq).szNom, tvwChild, CH_KEY_TV & BLOC & CH_USCORE & Y, BLOC, 8, 8)
                                                                
                                'ouvrir la table des blocs
                                Texte = "SELECT * FROM " & TABLE_BLOCS _
                                        & " WHERE " & COL_IDEQ_BLOCS & " = " & Y & ORDERBY & COL_MNEMO_BLOCS
                                Set rstTmp = _
                                G_TabProjets(iProjet).DbProjet.OpenRecordset(Texte)
                                Cptbloc = rstTmp.RecordCount
                                If (Cptbloc > 0) Then
                                    rstTmp.MoveLast
                                    Cptbloc = rstTmp.RecordCount
                                    rstTmp.MoveFirst
                                    For X = 1 To Cptbloc
                                        VntTempo = rstTmp(COL_MNEMO_BLOCS)
                                        If IsNull(VntTempo) Then
                                            szNomBloc = CHAINE_VIDE
                                        Else
                                            szNomBloc = CStr(VntTempo)
                                        End If
                                        VntTempo = rstTmp(COL_IOTYPE_BLOCS)
                                        If IsNull(VntTempo) Then
                                            usTypeIO = TYPE_E
                                        Else
                                            usTypeIO = CInt(VntTempo)
                                        End If
                                        'suivant le type IO de bloc
                                        Select Case usTypeIO
                                            Case TYPE_E
                                            Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & BLOC & CH_USCORE & Y, tvwChild, CH_KEY_TV & szNomBloc & CH_USCORE & Y, szNomBloc, 22, 22)
                                            Case TYPE_S
                                            Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & BLOC & CH_USCORE & Y, tvwChild, CH_KEY_TV & szNomBloc & CH_USCORE & Y, szNomBloc, 23, 23)
                                            Case TYPE_ES
                                            Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & BLOC & CH_USCORE & Y, tvwChild, CH_KEY_TV & szNomBloc & CH_USCORE & Y, szNomBloc, 21, 21)
                                        End Select
                                        rstTmp.MoveNext
                    
                                    Next X
                                End If
                            End If
                
                            If (G_TabInit(ID_ENTITE_DONNEES).bVisible) Then
                                Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & tab_eq(indEq).szNom, tvwChild, CH_KEY_TV & DONNEES & CH_USCORE & Y, DONNEES, 9, 9)
                                                                
                                If (G_TabInit(ID_ENTITE_DONNEES_E).bVisible) Then
                                    Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & DONNEES & CH_USCORE & Y, tvwChild, CH_KEY_TV & DONNEES_E & CH_USCORE & Y, DONNEES_E, 22, 22)
                                End If
                                
                                If (G_TabInit(ID_ENTITE_DONNEES_S).bVisible) Then
                                    Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & DONNEES & CH_USCORE & Y, tvwChild, CH_KEY_TV & DONNEES_S & CH_USCORE & Y, DONNEES_S, 23, 23)
                                End If
                                
                                If (G_TabInit(ID_ENTITE_DONNEES_ES).bVisible) Then
                                        Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & DONNEES & CH_USCORE & Y, tvwChild, CH_KEY_TV & DONNEES_ES & CH_USCORE & Y, DONNEES_ES, 21, 21)
                                End If
                            End If
                
                            If (G_TabInit(ID_ENTITE_VAR_EQ).bVisible) Then
                                Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & tab_eq(indEq).szNom, tvwChild, CH_KEY_TV & VAR_EQ & CH_USCORE & Y, VAR_EQ, 12, 12)
                    
                                If (G_TabInit(ID_ENTITE_VAR_LOG).bVisible) Then
                                    Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & VAR_EQ & CH_USCORE & Y, tvwChild, CH_KEY_TV & VAR_LOG & CH_USCORE & Y, VAR_LOG, 12, 12)
                                End If
                    
                                If (G_TabInit(ID_ENTITE_VAR_CHRONO).bVisible) Then
                                    Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & VAR_EQ & CH_USCORE & Y, tvwChild, CH_KEY_TV & VAR_CHRONO & CH_USCORE & Y, VAR_CHRONO, 12, 12)
                                End If
                                                                    
                                If (G_TabInit(ID_ENTITE_VAR_COMPT).bVisible) Then
                                    Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & VAR_EQ & CH_USCORE & Y, tvwChild, CH_KEY_TV & VAR_COMPT & CH_USCORE & Y, VAR_COMPT, 12, 12)
                                End If
                        
                                If (G_TabInit(ID_ENTITE_VAR_PHYS).bVisible) Then
                                    Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & VAR_EQ & CH_USCORE & Y, tvwChild, CH_KEY_TV & VAR_PHYS & CH_USCORE & Y, VAR_PHYS, 12, 12)
                                End If
                                
                                If (G_TabInit(ID_ENTITE_VAR_ALARM).bVisible) Then
                                    Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & VAR_EQ & CH_USCORE & Y, tvwChild, CH_KEY_TV & VAR_ALARM & CH_USCORE & Y, VAR_ALARM, 12, 12)
                                End If
                            End If
                
                            'Noeud  uf
                            If (G_TabInit(ID_ENTITE_UF_eq).bVisible) Then
                                Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & tab_eq(indEq).szNom, tvwChild, CH_KEY_TV & UF_EQ & CH_USCORE & Y, UF_EQ, 16, 16)
                                'les noeuds de 1er niveau sont etendus / ouverts (visibles sans clic)
                                'nodX.EnsureVisible
                                
                                'ouvrir la table des uf
                                Texte = SELECTFROM & TABLE_UF & WHERE & COL_IDEQ_UF & " = " & Y & ORDERBY & COL_MNEMO_UF
                                Set rstTmp = G_TabProjets(iProjet).DbProjet.OpenRecordset(Texte)
                                cptuf = rstTmp.RecordCount
                                If (cptuf > 0) Then
                                    rstTmp.MoveLast
                                    cptuf = rstTmp.RecordCount
                                    rstTmp.MoveFirst
                                    For X = 1 To cptuf
                                        VntTempo = rstTmp(COL_MNEMO_UF)
                                        Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & UF_EQ & CH_USCORE & Y, tvwChild, CH_KEY_TV & VntTempo & CH_USCORE & Y, VntTempo, 16, 16)
                                        
                                        rstTmp.MoveNext
                                    Next X
                                End If
                            End If
                            
                            If (G_TabInit(ID_ENTITE_HISTO).bVisible) Then
                                Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & tab_eq(indEq).szNom, tvwChild, CH_KEY_TV & HISTO & CH_USCORE & Y, HISTO, 10, 10)
                            
                                'ouvrir la table des histo
                                Texte = "SELECT * FROM " & TABLE_HISTO _
                                        & " WHERE " & COL_IDEQ_HISTO & " = " & Y & ORDERBY & COL_MNEMO_HISTO
                                Set rstTmp = _
                                G_TabProjets(iProjet).DbProjet.OpenRecordset(Texte)
                                CptHisto = rstTmp.RecordCount
                                If (CptHisto > 0) Then
                                    rstTmp.MoveLast
                                    CptHisto = rstTmp.RecordCount
                                    rstTmp.MoveFirst
                                    For X = 1 To CptHisto
                                        VntTempo = rstTmp(COL_MNEMO_HISTO)
                                        Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & HISTO & CH_USCORE & Y, tvwChild, CH_KEY_TV & VntTempo & CH_USCORE & Y, VntTempo, 10, 10)
                                        rstTmp.MoveNext
                                    Next X
                                End If
                                
                            End If
                            
                            If (G_TabInit(ID_ENTITE_FICHIERS).bVisible) Then
                                Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & tab_eq(indEq).szNom, tvwChild, CH_KEY_TV & FICHIERS & CH_USCORE & Y, FICHIERS, 11, 11)
                            End If
                            
                            If (G_TabInit(ID_ENTITE_DATATION).bVisible) Then
                                Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & tab_eq(indEq).szNom, tvwChild, CH_KEY_TV & DATATION & CH_USCORE & Y, DATATION, 13, 13)
                            End If
                            
                            VntTempo = RstTmpEq(COL_ID_EQ)
                            tab_eq(indEq).usIDEq = CLng(VntTempo)
                            'sauvegarde du nom de l'eq
                            RstTmpEq.MoveNext
                        Next indEq
                    End If
                End If
                G_TabProjets(iProjet).RstProjet.MoveNext
            Next i
        End If
    End If
    
    'Noeud  variables
    If (G_TabInit(ID_ENTITE_VAR).bVisible) Then
        Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & SERVER, tvwChild, CH_KEY_TV & VAR, VAR, 12, 12)
        'les noeuds de 1er niveau sont etendus / ouverts (visibles sans clic)
        nodX.EnsureVisible
   
        'Noeud  variables log
        If (G_TabInit(ID_ENTITE_VAR_LOG).bVisible) Then
            Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & VAR, tvwChild, CH_KEY_TV & VAR_LOG, VAR_LOG, 12, 12)
        End If
    
        'Noeud  variables chrono
        If (G_TabInit(ID_ENTITE_VAR_CHRONO).bVisible) Then
            Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & VAR, tvwChild, CH_KEY_TV & VAR_CHRONO, VAR_CHRONO, 12, 12)
        End If
        'Noeud  variables compteurs
        If (G_TabInit(ID_ENTITE_VAR_COMPT).bVisible) Then
            Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & VAR, tvwChild, CH_KEY_TV & VAR_COMPT, VAR_COMPT, 12, 12)
        End If
    
        'Noeud  variables physiques
        If (G_TabInit(ID_ENTITE_VAR_PHYS).bVisible) Then
            Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & VAR, tvwChild, CH_KEY_TV & VAR_PHYS, VAR_PHYS, 12, 12)
        End If
        
        'Noeud  variables alarm
        If (G_TabInit(ID_ENTITE_VAR_ALARM).bVisible) Then
            Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & VAR, tvwChild, CH_KEY_TV & VAR_ALARM, VAR_ALARM, 12, 12)
        End If
    End If

    'Noeud  uf
    If (G_TabInit(ID_ENTITE_UF).bVisible) Then
        Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & SERVER, tvwChild, CH_KEY_TV & UF & CH_USCORE & CStr(0), UF, 16, 16)
        'les noeuds de 1er niveau sont etendus / ouverts (visibles sans clic)
        nodX.EnsureVisible
        
        'ouvrir la table des uf
        Texte = SELECTFROM & TABLE_UF & WHERE & COL_IDEQ_UF & " = 0" & ORDERBY & COL_MNEMO_UF
        'Set G_TabProjets(iProjet).RstProjet = G_TabProjets(iProjet).DbProjet.OpenRecordset(TABLE_UF)
        Set G_TabProjets(iProjet).RstProjet = G_TabProjets(iProjet).DbProjet.OpenRecordset(Texte)
        cptuf = G_TabProjets(iProjet).RstProjet.RecordCount
        If (cptuf > 0) Then
            G_TabProjets(iProjet).RstProjet.MoveLast
            cptuf = G_TabProjets(iProjet).RstProjet.RecordCount
            G_TabProjets(iProjet).RstProjet.MoveFirst
            For i = 1 To cptuf
                VntTempo = G_TabProjets(iProjet).RstProjet(COL_MNEMO_UF)
                Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & UF & CH_USCORE & CStr(0), tvwChild, CH_KEY_TV & VntTempo & CH_USCORE & CStr(0), VntTempo, 16, 16)
                
                G_TabProjets(iProjet).RstProjet.MoveNext
            Next i
        End If
    End If
    
    'Noeud  Tache
    If (G_TabInit(ID_ENTITE_TACHE).bVisible) Then
        Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & SERVER, tvwChild, CH_KEY_TV & VAR_TACHE, VAR_TACHE, 15, 15)
        'les noeuds de 1er niveau sont etendus / ouverts (visibles sans clic)
        nodX.EnsureVisible
        
        'Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & VAR_TACHE, tvwChild, CH_KEY_TV & TASK_INHIBITION, TASK_INHIBITION, 25, 25)
        'Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & VAR_TACHE, tvwChild, CH_KEY_TV & TASK_PROGRAM, TASK_PROGRAM, 27, 27)
        'If (G_TabInit(ID_ENTITE_SCRIPT).bVisible) Then
        '    Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & VAR_TACHE, tvwChild, CH_KEY_TV & TASK_SCRIPT, TASK_SCRIPT, 14, 14)
        'End If
        'If G_TabInit(ID_ENTITE_EQ).bVisible Then
        '    Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & VAR_TACHE, tvwChild, CH_KEY_TV & TASK_CONNECTION, TASK_CONNECTION, 7, 7)
        'End If
        'Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & VAR_TACHE, tvwChild, CH_KEY_TV & TASK_ACQUISITION, TASK_ACQUISITION, 26, 26)
    End If
    
    'Noeud  Script
    If (G_TabInit(ID_ENTITE_SCRIPT).bVisible) Then
        Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & SERVER, tvwChild, CH_KEY_TV & VAR_SCRIPT, VAR_SCRIPT, 14, 14)
        'les noeuds de 1er niveau sont etendus / ouverts (visibles sans clic)
        nodX.EnsureVisible
    End If
    
    'Noeud  Algorithmes
    If (G_TabInit(ID_ENTITE_ALGORITHME).bVisible) Then
        Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & SERVER, tvwChild, CH_KEY_TV & ALGORITHME, ALGORITHME, 19, 19)
        'les noeuds de 1er niveau sont etendus / ouverts (visibles sans clic)
        nodX.EnsureVisible
    
        'Noeud  interpolation
        If (G_TabInit(ID_ENTITE_INTERPOLATION).bVisible) Then
            Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & ALGORITHME, tvwChild, CH_KEY_TV & INTERPOLATION, INTERPOLATION, 18, 18)
        End If
        
        'Noeud  abaque
        If (G_TabInit(ID_ENTITE_ABAQUE).bVisible) Then
            Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & ALGORITHME, tvwChild, CH_KEY_TV & ABAQUE, ABAQUE, 20, 20)
            'ouvrir la table des abaques
            Set G_TabProjets(iProjet).RstProjet = _
            G_TabProjets(iProjet).DbProjet.OpenRecordset(TABLE_ABAQUE)
            CptAbaque = G_TabProjets(iProjet).RstProjet.RecordCount
            If (CptAbaque > 0) Then
                G_TabProjets(iProjet).RstProjet.MoveLast
                CptAbaque = G_TabProjets(iProjet).RstProjet.RecordCount
                G_TabProjets(iProjet).RstProjet.MoveFirst
                For i = 1 To CptAbaque
                    VntTempo = G_TabProjets(iProjet).RstProjet(COL_MNEMO_ABAQUE)
                    Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & ABAQUE, tvwChild, CH_KEY_TV & VntTempo, VntTempo, 20, 20)
                    
                    G_TabProjets(iProjet).RstProjet.MoveNext
                Next i
            End If
        End If
    End If
    
    'Noeud  contexte
    If (G_TabInit(ID_ENTITE_CONTEXTE).bVisible) Then
        Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & SERVER, tvwChild, CH_KEY_TV & CONTEXTE, CONTEXTE, 17, 17)
        'les noeuds de 1er niveau sont etendus / ouverts (visibles sans clic)
        nodX.EnsureVisible
        
        'ouvrir la table des CONTEXTEs
        Set G_TabProjets(iProjet).RstProjet = _
        G_TabProjets(iProjet).DbProjet.OpenRecordset(TABLE_CONTEXTE)
        cptContexte = G_TabProjets(iProjet).RstProjet.RecordCount
        If (cptContexte > 0) Then
            G_TabProjets(iProjet).RstProjet.MoveLast
            cptuf = G_TabProjets(iProjet).RstProjet.RecordCount
            G_TabProjets(iProjet).RstProjet.MoveFirst
            For i = 1 To cptContexte
                VntTempo = G_TabProjets(iProjet).RstProjet(COL_MNEMO_CONTEXTE)
                Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & CONTEXTE, tvwChild, CH_KEY_TV & VntTempo, VntTempo, 17, 17)
    
                G_TabProjets(iProjet).RstProjet.MoveNext
            Next i
        End If
    End If
    
    If (G_TabInit(ID_ENTITE_APPLEXT).bVisible) Then
        Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & SERVER, tvwChild, CH_KEY_TV & APPLEXT, APPLEXT, 24, 24)
        'les noeuds de 1er niveau sont etendus / ouverts (visibles sans clic)
        nodX.EnsureVisible
    
        'ouvrir la table des appl ext
        Set G_TabProjets(iProjet).RstProjet = _
        G_TabProjets(iProjet).DbProjet.OpenRecordset(TDB_APPLEXT)
        CptApplExt = G_TabProjets(iProjet).RstProjet.RecordCount
        If (CptApplExt > 0) Then
            G_TabProjets(iProjet).RstProjet.MoveLast
            CptApplExt = G_TabProjets(iProjet).RstProjet.RecordCount
            G_TabProjets(iProjet).RstProjet.MoveFirst
            
            For i = 1 To CptApplExt
                szNomApplExt = G_TabProjets(iProjet).RstProjet(COL_APPL_MNEMO)
                iApplExt = G_TabProjets(iProjet).RstProjet(COL_APPL_AUTO)
                Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & APPLEXT, tvwChild, CH_KEY_TV & szNomApplExt & CH_USCORE & iApplExt, szNomApplExt, 24, 24)
                
                G_TabProjets(iProjet).RstProjet.MoveNext
            Next i
        End If
    
    End If
    
    MajArbre = Retour
    
End Function

Sub MajNoeudInterfCanal(NomInterfCanal As String, iMode As Integer)
Dim Texte As String
Dim cpt As Integer
Dim VntTempo As Variant
Dim Y As Long
Dim nodX As Node

    'si pas chaine_vide
    If (NomInterfCanal <> CHAINE_VIDE) Then
        Texte = " SELECT * FROM " & TABLE_INTERFCANAL & " WHERE " _
                & COL_MNEMO_INTERFCANAL & " ='" & NomInterfCanal & "'"
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If (cpt > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_INTERFCANAL)
            Y = CLng(VntTempo)
        End If
        'suivant le mode
        Select Case iMode
            Case MODE_CREATION
                'si l'interf canal n'existe pas
                If (VerifMnemoUniqueBD(NomInterfCanal, Y, ID_ENTITE_INTERFCANAL)) Then
                    Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & INTERFCANAL, tvwChild, CH_KEY_TV & NomInterfCanal, NomInterfCanal, 3, 3)
                    
                    'Noeud Param Canal
                    If (G_TabInit(ID_ENTITE_PARAMCANAL).bVisible) Then
                        Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & NomInterfCanal, tvwChild, CH_KEY_TV & PARAMCANAL & CH_USCORE & Y, PARAMCANAL, 5, 5)
                    End If
                    
                    'canal
                    If (G_TabInit(ID_ENTITE_CANAL).bVisible) Then
                        Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & NomInterfCanal, tvwChild, CH_KEY_TV & CANAL & CH_USCORE & Y, CANAL, 4, 4)
                    End If
                    
                End If
            
            Case MODE_SUPP
                'Mode suppresion
                tvTreeView.Nodes.Remove (CH_KEY_TV & NomInterfCanal)
            
            Case MODE_MODIF
                'mode modification
                'supprime le noeud avec l'ancien nom de l'interf eq
                tvTreeView.Nodes.Remove (CH_KEY_TV & G_TabProjets(G_IndProjetSelect).szNomInterfCanalOld)
                
                'recreer le nom du noeud interf canal avec le nouveau nom
                Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & INTERFCANAL, tvwChild, CH_KEY_TV & NomInterfCanal, NomInterfCanal, 3, 3)
                
                'Noeud Param Canal
                If (G_TabInit(ID_ENTITE_PARAMCANAL).bVisible) Then
                    Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & NomInterfCanal, tvwChild, CH_KEY_TV & PARAMCANAL & CH_USCORE & Y, PARAMCANAL, 5, 5)
                End If
                
                If (G_TabInit(ID_ENTITE_CANAL).bVisible) Then
                    Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & NomInterfCanal, tvwChild, CH_KEY_TV & CANAL & CH_USCORE & Y, CANAL, 4, 4)
                End If
                
        End Select
    End If
End Sub

Sub MajNoeudEq(NomEq As String, iMode As Integer)
Dim Texte As String
Dim cpt As Integer
Dim VntTempo As Variant
Dim Y As Long
Dim nodX As Node
Dim IDInterfEq As Long
Dim Cptbloc As Integer
Dim rstTmp As Recordset
Dim szNomBloc As String
Dim usTypeIO As Integer
Dim X As Long
Dim CptHisto As Long
Dim cptuf As Long

    'si pas chaine_vide
    If (NomEq <> CHAINE_VIDE) Then
        Texte = " SELECT * FROM " & TABLE_EQ & " WHERE " _
                & COL_MNEMO_EQ & " ='" & NomEq & "'"
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If (cpt > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_EQ)
            Y = CLng(VntTempo)
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDINTERFEQ_EQ)
            IDInterfEq = VntTempo
            
        End If
        'suivant le mode
        Select Case iMode
            Case MODE_CREATION
                'si l'eq n'existe pas
                If (VerifMnemoUniqueBD(NomEq, Y, ID_ENTITE_EQ)) Then
                    Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & EQ & CH_USCORE & IDInterfEq, tvwChild, CH_KEY_TV & NomEq, NomEq, 7, 7)
                    
                    If (G_TabInit(ID_ENTITE_BLOC).bVisible) Then
                        Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & NomEq, tvwChild, CH_KEY_TV & BLOC & CH_USCORE & Y, BLOC, 8, 8)
                                                        
                        'ouvrir la table des blocs
                        Texte = "SELECT * FROM " & TABLE_BLOCS _
                                & " WHERE " & COL_IDEQ_BLOCS & " = " & Y
                        Set rstTmp = _
                        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                        Cptbloc = rstTmp.RecordCount
                        If (Cptbloc > 0) Then
                            rstTmp.MoveLast
                            Cptbloc = rstTmp.RecordCount
                            rstTmp.MoveFirst
                            For X = 1 To Cptbloc
                                VntTempo = rstTmp(COL_MNEMO_BLOCS)
                                If IsNull(VntTempo) Then
                                    szNomBloc = CHAINE_VIDE
                                Else
                                    szNomBloc = CStr(VntTempo)
                                End If
                                VntTempo = rstTmp(COL_IOTYPE_BLOCS)
                                If IsNull(VntTempo) Then
                                    usTypeIO = TYPE_E
                                Else
                                    usTypeIO = CInt(VntTempo)
                                End If
                                'suivant le type IO de bloc
                                Select Case usTypeIO
                                    Case TYPE_E
                                    Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & BLOC & CH_USCORE & Y, tvwChild, CH_KEY_TV & szNomBloc & CH_USCORE & Y, szNomBloc, 22, 22)
                                    Case TYPE_S
                                    Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & BLOC & CH_USCORE & Y, tvwChild, CH_KEY_TV & szNomBloc & CH_USCORE & Y, szNomBloc, 23, 23)
                                    Case TYPE_ES
                                    Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & BLOC & CH_USCORE & Y, tvwChild, CH_KEY_TV & szNomBloc & CH_USCORE & Y, szNomBloc, 21, 21)
                                End Select
                                rstTmp.MoveNext
                            
                            Next X
                        End If
                    End If
                    
                    If (G_TabInit(ID_ENTITE_DONNEES).bVisible) Then
                        Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & NomEq, tvwChild, CH_KEY_TV & DONNEES & CH_USCORE & Y, DONNEES, 9, 9)
                    
                        If (G_TabInit(ID_ENTITE_DONNEES_E).bVisible) Then
                            Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & DONNEES & CH_USCORE & Y, tvwChild, CH_KEY_TV & DONNEES_E & CH_USCORE & Y, DONNEES_E, 9, 9)
                        End If
                        
                        If (G_TabInit(ID_ENTITE_DONNEES_S).bVisible) Then
                            Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & DONNEES & CH_USCORE & Y, tvwChild, CH_KEY_TV & DONNEES_S & CH_USCORE & Y, DONNEES_S, 9, 9)
                        End If
                        
                        If (G_TabInit(ID_ENTITE_DONNEES_ES).bVisible) Then
                            Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & DONNEES & CH_USCORE & Y, tvwChild, CH_KEY_TV & DONNEES_ES & CH_USCORE & Y, DONNEES_ES, 9, 9)
                        End If
                    End If
                    
                    If (G_TabInit(ID_ENTITE_VAR_EQ).bVisible) Then
                        Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & NomEq, tvwChild, CH_KEY_TV & VAR_EQ & CH_USCORE & Y, VAR_EQ, 12, 12)
                    
                        If (G_TabInit(ID_ENTITE_VAR_LOG).bVisible) Then
                            Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & VAR_EQ & CH_USCORE & Y, tvwChild, CH_KEY_TV & VAR_LOG & CH_USCORE & Y, VAR_LOG, 12, 12)
                        End If
                        
                        If (G_TabInit(ID_ENTITE_VAR_CHRONO).bVisible) Then
                            Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & VAR_EQ & CH_USCORE & Y, tvwChild, CH_KEY_TV & VAR_CHRONO & CH_USCORE & Y, VAR_CHRONO, 12, 12)
                        End If
                        
                        If (G_TabInit(ID_ENTITE_VAR_COMPT).bVisible) Then
                            Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & VAR_EQ & CH_USCORE & Y, tvwChild, CH_KEY_TV & VAR_COMPT & CH_USCORE & Y, VAR_COMPT, 12, 12)
                        End If
                        
                        If (G_TabInit(ID_ENTITE_VAR_PHYS).bVisible) Then
                            Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & VAR_EQ & CH_USCORE & Y, tvwChild, CH_KEY_TV & VAR_PHYS & CH_USCORE & Y, VAR_PHYS, 12, 12)
                        End If
                        
                        If (G_TabInit(ID_ENTITE_VAR_ALARM).bVisible) Then
                            Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & VAR_EQ & CH_USCORE & Y, tvwChild, CH_KEY_TV & VAR_ALARM & CH_USCORE & Y, VAR_ALARM, 12, 12)
                        End If
                    End If
                    
                    'Ajout CF 07/02/07
                    'Noeud  uf
                    If (G_TabInit(ID_ENTITE_UF_eq).bVisible) Then
                        Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & NomEq, tvwChild, CH_KEY_TV & UF_EQ & CH_USCORE & Y, UF_EQ, 16, 16)
                        'les noeuds de 1er niveau sont etendus / ouverts (visibles sans clic)
                        
                        'ouvrir la table des uf
                        Texte = SELECTFROM & TABLE_UF & WHERE & COL_IDEQ_UF & " = " & Y
                        Set rstTmp = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                        cptuf = rstTmp.RecordCount
                        If (cptuf > 0) Then
                            rstTmp.MoveLast
                            cptuf = rstTmp.RecordCount
                            rstTmp.MoveFirst
                            For X = 1 To cptuf
                                VntTempo = rstTmp(COL_MNEMO_UF)
                                Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & UF_EQ & CH_USCORE & Y, tvwChild, CH_KEY_TV & VntTempo & CH_USCORE & Y, VntTempo, 16, 16)
                                
                                rstTmp.MoveNext
                            Next X
                        End If
                    End If
                    
                    If (G_TabInit(ID_ENTITE_HISTO).bVisible) Then
                        Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & NomEq, tvwChild, CH_KEY_TV & HISTO & CH_USCORE & Y, HISTO, 10, 10)
                        'ouvrir la table des histo
                        Texte = "SELECT * FROM " & TABLE_HISTO _
                                & " WHERE " & COL_IDEQ_HISTO & " = " & Y
                        Set rstTmp = _
                        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                        CptHisto = rstTmp.RecordCount
                        If (CptHisto > 0) Then
                            rstTmp.MoveLast
                            CptHisto = rstTmp.RecordCount
                            rstTmp.MoveFirst
                            For X = 1 To CptHisto
                                VntTempo = rstTmp(COL_MNEMO_HISTO)
                                Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & HISTO & CH_USCORE & Y, tvwChild, CH_KEY_TV & VntTempo & CH_USCORE & Y, VntTempo, 10, 10)
                                rstTmp.MoveNext
                            Next X
                        End If
                    End If
                                                    
                    If (G_TabInit(ID_ENTITE_FICHIERS).bVisible) Then
                        Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & NomEq, tvwChild, CH_KEY_TV & FICHIERS & CH_USCORE & Y, FICHIERS, 11, 11)
                    End If
                    
                    If (G_TabInit(ID_ENTITE_DATATION).bVisible) Then
                        Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & NomEq, tvwChild, CH_KEY_TV & DATATION & CH_USCORE & Y, DATATION, 13, 13)
                    End If
                End If
            
            Case MODE_SUPP
                'Mode suppresion
                tvTreeView.Nodes.Remove (CH_KEY_TV & NomEq)
            
            Case MODE_MODIF
                'mode modification
                'supprime le noeud avec l'ancien nom d'eq
                tvTreeView.Nodes.Remove (CH_KEY_TV & G_TabProjets(G_IndProjetSelect).szNomEqOld)
                
                'recreer le nom du noeud eq avec le nouveau nom Eq
                Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & EQ & CH_USCORE & IDInterfEq, tvwChild, CH_KEY_TV & NomEq, NomEq, 7, 7)
                
                If (G_TabInit(ID_ENTITE_BLOC).bVisible) Then
                    Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & NomEq, tvwChild, CH_KEY_TV & BLOC & CH_USCORE & Y, BLOC, 8, 8)
                                                    
                    'ouvrir la table des blocs
                    Texte = "SELECT * FROM " & TABLE_BLOCS _
                            & " WHERE " & COL_IDEQ_BLOCS & " = " & Y
                    Set rstTmp = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    Cptbloc = rstTmp.RecordCount
                    If (Cptbloc > 0) Then
                        rstTmp.MoveLast
                        Cptbloc = rstTmp.RecordCount
                        rstTmp.MoveFirst
                        For X = 1 To Cptbloc
                            VntTempo = rstTmp(COL_MNEMO_BLOCS)
                            If IsNull(VntTempo) Then
                                szNomBloc = CHAINE_VIDE
                            Else
                                szNomBloc = CStr(VntTempo)
                            End If
                            VntTempo = rstTmp(COL_IOTYPE_BLOCS)
                            If IsNull(VntTempo) Then
                                usTypeIO = TYPE_E
                            Else
                                usTypeIO = CInt(VntTempo)
                            End If
                            'suivant le type IO de bloc
                            Select Case usTypeIO
                                Case TYPE_E
                                Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & BLOC & CH_USCORE & Y, tvwChild, CH_KEY_TV & szNomBloc & CH_USCORE & Y, szNomBloc, 22, 22)
                                Case TYPE_S
                                Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & BLOC & CH_USCORE & Y, tvwChild, CH_KEY_TV & szNomBloc & CH_USCORE & Y, szNomBloc, 23, 23)
                                Case TYPE_ES
                                Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & BLOC & CH_USCORE & Y, tvwChild, CH_KEY_TV & szNomBloc & CH_USCORE & Y, szNomBloc, 21, 21)
                            End Select
                            rstTmp.MoveNext
                        
                        Next X
                    End If
                End If
                
                If (G_TabInit(ID_ENTITE_DONNEES).bVisible) Then
                    Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & NomEq, tvwChild, CH_KEY_TV & DONNEES & CH_USCORE & Y, DONNEES, 9, 9)
                    
                    If (G_TabInit(ID_ENTITE_DONNEES_E).bVisible) Then
                        Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & DONNEES & CH_USCORE & Y, tvwChild, CH_KEY_TV & DONNEES_E & CH_USCORE & Y, DONNEES_E, 9, 9)
                    End If
                    
                    If (G_TabInit(ID_ENTITE_DONNEES_S).bVisible) Then
                        Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & DONNEES & CH_USCORE & Y, tvwChild, CH_KEY_TV & DONNEES_S & CH_USCORE & Y, DONNEES_S, 9, 9)
                    End If
                    
                    If (G_TabInit(ID_ENTITE_DONNEES_ES).bVisible) Then
                        Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & DONNEES & CH_USCORE & Y, tvwChild, CH_KEY_TV & DONNEES_ES & CH_USCORE & Y, DONNEES_ES, 9, 9)
                    End If
                End If
                
                If (G_TabInit(ID_ENTITE_VAR_EQ).bVisible) Then
                    Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & NomEq, tvwChild, CH_KEY_TV & VAR_EQ & CH_USCORE & Y, VAR_EQ, 12, 12)
                    
                    If (G_TabInit(ID_ENTITE_VAR_LOG).bVisible) Then
                        Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & VAR_EQ & CH_USCORE & Y, tvwChild, CH_KEY_TV & VAR_LOG & CH_USCORE & Y, VAR_LOG, 12, 12)
                    End If
                    
                    If (G_TabInit(ID_ENTITE_VAR_CHRONO).bVisible) Then
                        Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & VAR_EQ & CH_USCORE & Y, tvwChild, CH_KEY_TV & VAR_CHRONO & CH_USCORE & Y, VAR_CHRONO, 12, 12)
                    End If
                    
                    If (G_TabInit(ID_ENTITE_VAR_COMPT).bVisible) Then
                        Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & VAR_EQ & CH_USCORE & Y, tvwChild, CH_KEY_TV & VAR_COMPT & CH_USCORE & Y, VAR_COMPT, 12, 12)
                    End If
                    
                    If (G_TabInit(ID_ENTITE_VAR_PHYS).bVisible) Then
                        Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & VAR_EQ & CH_USCORE & Y, tvwChild, CH_KEY_TV & VAR_PHYS & CH_USCORE & Y, VAR_PHYS, 12, 12)
                    End If
                    
                    If (G_TabInit(ID_ENTITE_VAR_ALARM).bVisible) Then
                        Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & VAR_EQ & CH_USCORE & Y, tvwChild, CH_KEY_TV & VAR_ALARM & CH_USCORE & Y, VAR_ALARM, 12, 12)
                    End If
                End If
                
                'Ajout CF 07/02/07
                'Noeud  uf
                If (G_TabInit(ID_ENTITE_UF_eq).bVisible) Then
                    Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & NomEq, tvwChild, CH_KEY_TV & UF_EQ & CH_USCORE & Y, UF_EQ, 16, 16)
                    'les noeuds de 1er niveau sont etendus / ouverts (visibles sans clic)
                    
                    'ouvrir la table des uf
                    Texte = SELECTFROM & TABLE_UF & WHERE & COL_IDEQ_UF & " = " & Y
                    Set rstTmp = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cptuf = rstTmp.RecordCount
                    If (cptuf > 0) Then
                        rstTmp.MoveLast
                        cptuf = rstTmp.RecordCount
                        rstTmp.MoveFirst
                        For X = 1 To cptuf
                            VntTempo = rstTmp(COL_MNEMO_UF)
                            Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & UF_EQ & CH_USCORE & Y, tvwChild, CH_KEY_TV & VntTempo & CH_USCORE & Y, VntTempo, 16, 16)
                            
                            rstTmp.MoveNext
                        Next X
                    End If
                End If
                
                If (G_TabInit(ID_ENTITE_HISTO).bVisible) Then
                    Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & NomEq, tvwChild, CH_KEY_TV & HISTO & CH_USCORE & Y, HISTO, 10, 10)
                                                    
                    'ouvrir la table des histo
                    Texte = "SELECT * FROM " & TABLE_HISTO _
                            & " WHERE " & COL_IDEQ_HISTO & " = " & Y
                    Set rstTmp = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    CptHisto = rstTmp.RecordCount
                    If (CptHisto > 0) Then
                        rstTmp.MoveLast
                        CptHisto = rstTmp.RecordCount
                        rstTmp.MoveFirst
                        For X = 1 To CptHisto
                            VntTempo = rstTmp(COL_MNEMO_HISTO)
                            Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & HISTO & CH_USCORE & Y, tvwChild, CH_KEY_TV & VntTempo & CH_USCORE & Y, VntTempo, 10, 10)
                            rstTmp.MoveNext
                        Next X
                    End If
                End If
                
                If (G_TabInit(ID_ENTITE_FICHIERS).bVisible) Then
                    Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & NomEq, tvwChild, CH_KEY_TV & FICHIERS & CH_USCORE & Y, FICHIERS, 11, 11)
                End If
                
                If (G_TabInit(ID_ENTITE_DATATION).bVisible) Then
                    Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & NomEq, tvwChild, CH_KEY_TV & DATATION & CH_USCORE & Y, DATATION, 13, 13)
                End If
                
        End Select
    End If
End Sub

Sub MajNoeudBloc(NomBloc As String, iMode As Integer)
Dim Texte As String
Dim cpt As Integer
Dim VntTempo As Variant
Dim Y As Long
Dim nodX As Node
Dim usIOType As Long
Dim usIDEq As Long

    'si pas chaine_vide
    If (NomBloc <> CHAINE_VIDE) Then
        Texte = " SELECT * FROM " & TABLE_BLOCS & " WHERE " _
                & COL_MNEMO_BLOCS & " ='" & NomBloc & "'" _
                & " AND " & COL_IDEQ_BLOCS & "= " & G_TabProjets(G_IndProjetSelect).lIDEq
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If (cpt > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_BLOCS)
            Y = CLng(VntTempo)
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IOTYPE_BLOCS)
            usIOType = CLng(VntTempo)
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_BLOCS)
            usIDEq = CLng(VntTempo)
        End If
        'suivant le mode
        Select Case iMode
            Case MODE_CREATION
                'si le bloc n'existe pas
                If (VerifMnemoUniqueBD(NomBloc, Y, ID_ENTITE_BLOC)) Then
                    'suivant le type IO
                    Select Case usIOType
                    Case TYPE_E
                        Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & BLOC & CH_USCORE & usIDEq, tvwChild, CH_KEY_TV & NomBloc & CH_USCORE & G_TabProjets(G_IndProjetSelect).lIDEq, NomBloc, 22, 22)
                    Case TYPE_S
                        Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & BLOC & CH_USCORE & usIDEq, tvwChild, CH_KEY_TV & NomBloc & CH_USCORE & G_TabProjets(G_IndProjetSelect).lIDEq, NomBloc, 23, 23)
                    Case TYPE_ES
                        Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & BLOC & CH_USCORE & usIDEq, tvwChild, CH_KEY_TV & NomBloc & CH_USCORE & G_TabProjets(G_IndProjetSelect).lIDEq, NomBloc, 21, 21)
                    End Select
                                                    
                End If
            
            Case MODE_SUPP
                'Mode suppresion
                tvTreeView.Nodes.Remove (CH_KEY_TV & NomBloc & CH_USCORE & G_TabProjets(G_IndProjetSelect).lIDEq)
            
            Case MODE_MODIF
                'mode modification
                'supprime le noeud avec l'ancien nom d'eq
                tvTreeView.Nodes.Remove (CH_KEY_TV & G_TabProjets(G_IndProjetSelect).szNomBlocOld & CH_USCORE & G_TabProjets(G_IndProjetSelect).lIDEq)
                
                'recreer le nom du noeud bloc avec le nouveau nom bloc
                'suivant le type IO
                Select Case usIOType
                Case TYPE_E
                    Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & BLOC & CH_USCORE & usIDEq, tvwChild, CH_KEY_TV & NomBloc & CH_USCORE & G_TabProjets(G_IndProjetSelect).lIDEq, NomBloc, 22, 22)
                Case TYPE_S
                    Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & BLOC & CH_USCORE & usIDEq, tvwChild, CH_KEY_TV & NomBloc & CH_USCORE & G_TabProjets(G_IndProjetSelect).lIDEq, NomBloc, 23, 23)
                Case TYPE_ES
                    Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & BLOC & CH_USCORE & usIDEq, tvwChild, CH_KEY_TV & NomBloc & CH_USCORE & G_TabProjets(G_IndProjetSelect).lIDEq, NomBloc, 21, 21)
                End Select
            
        End Select
    End If
End Sub

Sub MajNoeudHisto(NomHisto As String, iMode As Integer)
Dim Texte As String
Dim cpt As Integer
Dim VntTempo As Variant
Dim Y As Long
Dim nodX As Node
Dim usIOType As Long
Dim usIDEq As Long

    'si pas chaine_vide
    If (NomHisto <> CHAINE_VIDE) Then
        Texte = " SELECT * FROM " & TABLE_HISTO & " WHERE " _
                & COL_MNEMO_HISTO & " ='" & NomHisto & "'" _
                & " AND " & COL_IDEQ_HISTO & "= " & G_TabProjets(G_IndProjetSelect).lIDEq
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If (cpt > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_HISTO)
            Y = CLng(VntTempo)
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_HISTO)
            usIDEq = CLng(VntTempo)
        End If
        
        'suivant le mode
        Select Case iMode
            Case MODE_CREATION
                'si l'uf n'existe pas
                If (VerifMnemoUniqueBD(NomHisto, Y, ID_ENTITE_HISTO)) Then
                    Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & HISTO & CH_USCORE & usIDEq, tvwChild, CH_KEY_TV & NomHisto & CH_USCORE & G_TabProjets(G_IndProjetSelect).lIDEq, NomHisto, 10, 10)
                End If
            
            Case MODE_SUPP
                'Mode suppresion
                tvTreeView.Nodes.Remove (CH_KEY_TV & NomHisto & CH_USCORE & G_TabProjets(G_IndProjetSelect).lIDEq)
            
            Case MODE_MODIF
                'mode modification
                'supprime le noeud avec l'ancien nom d'uf
                tvTreeView.Nodes.Remove (CH_KEY_TV & G_TabProjets(G_IndProjetSelect).szNomHistoOld & CH_USCORE & G_TabProjets(G_IndProjetSelect).lIDEq)
                
                'recreer le nom du noeud uf avec le nouveau nom uf
                Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & HISTO & CH_USCORE & usIDEq, tvwChild, CH_KEY_TV & NomHisto & CH_USCORE & G_TabProjets(G_IndProjetSelect).lIDEq, NomHisto, 10, 10)
        End Select
        
    End If
End Sub

Sub MajNoeudUF(NomUF As String, iMode As Integer)
Dim szReq As String
Dim cpt As Integer
Dim VntTempo As Variant
Dim Y As Long
Dim nodX As Node
Dim usIDEq As Long
    
    'si pas chaine_vide
    If (NomUF <> CHAINE_VIDE) Then
        szReq = SELECTFROM & TABLE_UF & WHERE & _
                COL_MNEMO_UF & " = '" & NomUF & "'" & " AND " & _
                COL_IDEQ_UF & " = " & G_TabProjets(G_IndProjetSelect).lIDEq
                
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If (cpt > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast

            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_UF)
            Y = CLng(VntTempo)
            
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_UF)
            usIDEq = CLng(VntTempo)
        End If
        'suivant le mode
        Select Case iMode
            Case MODE_CREATION
                'si l'uf n'existe pas
                If (VerifMnemoUniqueBD(NomUF, Y, ID_ENTITE_UF)) Then
                    If G_TabProjets(G_IndProjetSelect).lIDEq > 0 Then
                        Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & UF_EQ & CH_USCORE & usIDEq, tvwChild, CH_KEY_TV & NomUF & CH_USCORE & G_TabProjets(G_IndProjetSelect).lIDEq, NomUF, 16, 16)
                    Else
                        Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & UF & CH_USCORE & CStr(0), tvwChild, CH_KEY_TV & NomUF & CH_USCORE & G_TabProjets(G_IndProjetSelect).lIDEq, NomUF, 16, 16)
                    End If
                End If
            
            Case MODE_SUPP
                'Mode suppresion
                
                'CF 06/02/07 Modif pour traiter les UF_EQ et UF
                If G_TabProjets(G_IndProjetSelect).lIDEq > 0 Then
                    'UF equipement
                    'supprime le noeud
                    tvTreeView.Nodes.Remove (CH_KEY_TV & NomUF & CH_USCORE & G_TabProjets(G_IndProjetSelect).lIDEq)
                Else
                    'UF globale
                    'supprime le noeud
                    tvTreeView.Nodes.Remove (CH_KEY_TV & NomUF & CH_USCORE & CStr(0))
                End If
            
                
            
            Case MODE_MODIF
                'mode modification
                'supprime le noeud avec l'ancien nom d'uf
                
                'recreer le nom du noeud uf avec le nouveau nom uf
                
                'CF 06/02/07 Modif pour traiter les UF_EQ et UF
                If G_TabProjets(G_IndProjetSelect).lIDEq > 0 Then
                    'UF equipement
                    'supprime le noeud avec l'ancien nom d'uf
                    tvTreeView.Nodes.Remove (CH_KEY_TV & G_TabProjets(G_IndProjetSelect).szNomUFOld & CH_USCORE & G_TabProjets(G_IndProjetSelect).lIDEq)
                    
                    'recreer le nom du noeud uf avec le nouveau nom uf
                    Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & UF_EQ & CH_USCORE & usIDEq, tvwChild, CH_KEY_TV & NomUF & CH_USCORE & G_TabProjets(G_IndProjetSelect).lIDEq, NomUF, 16, 16)
                Else
                    'UF globale
                    'supprime le noeud avec l'ancien nom d'uf
                    tvTreeView.Nodes.Remove (CH_KEY_TV & G_TabProjets(G_IndProjetSelect).szNomUFOld & CH_USCORE & CStr(0))
                    
                    'recreer le nom du noeud uf avec le nouveau nom uf
                    Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & UF & CH_USCORE & CStr(0), tvwChild, CH_KEY_TV & NomUF & CH_USCORE & G_TabProjets(G_IndProjetSelect).lIDEq, NomUF, 16, 16)
                End If
        
        End Select
    End If
End Sub

Sub MajNoeudAbaque(NomAbaque As String, iMode As Integer)
Dim Texte As String
Dim cpt As Integer
Dim VntTempo As Variant
Dim Y As Long
Dim nodX As Node
    
    'si pas chaine_vide
    If (NomAbaque <> CHAINE_VIDE) Then
        Texte = " SELECT " & COL_ID_ABAQUE & " FROM " & TABLE_ABAQUE & " WHERE " _
                & COL_MNEMO_ABAQUE & " ='" & NomAbaque & "'"
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If (cpt > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast

            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_ABAQUE)
            Y = CLng(VntTempo)
        End If
        'suivant le mode
        Select Case iMode
            Case MODE_CREATION
                'si l'uf n'existe pas
                If (VerifMnemoUniqueBD(NomAbaque, Y, ID_ENTITE_ABAQUE)) Then
              
                    Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & ABAQUE, tvwChild, CH_KEY_TV & NomAbaque, NomAbaque, 20, 20)
                    
                End If
            
            Case MODE_SUPP
                'Mode suppresion
                tvTreeView.Nodes.Remove (CH_KEY_TV & NomAbaque)
            
            Case MODE_MODIF
                'mode modification
                'supprime le noeud avec l'ancien nom d'Abaque
                tvTreeView.Nodes.Remove (CH_KEY_TV & G_TabProjets(G_IndProjetSelect).szNomAbaqueOld)
                
                'recreer le nom du noeud uf avec le nouveau nom Abaque
                Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & ABAQUE, tvwChild, CH_KEY_TV & NomAbaque, NomAbaque, 20, 20)
        End Select
    End If
End Sub

Sub MajNoeudContexte(NomContexte As String, iMode As Integer)
Dim Texte As String
Dim cpt As Integer
Dim VntTempo As Variant
Dim Y As Long
Dim nodX As Node
    
    'si pas chaine_vide
    If (NomContexte <> CHAINE_VIDE) Then
        Texte = " SELECT " & COL_ID_CONTEXTE & " FROM " & TABLE_CONTEXTE & " WHERE " _
                & COL_MNEMO_CONTEXTE & " ='" & NomContexte & "'"
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If (cpt > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast

            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_CONTEXTE)
            Y = CLng(VntTempo)
        End If
        'suivant le mode
        Select Case iMode
            Case MODE_CREATION
                'si le Contexte n'existe pas
                If (VerifMnemoUniqueBD(NomContexte, Y, ID_ENTITE_CONTEXTE)) Then
              
                    Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & CONTEXTE, tvwChild, CH_KEY_TV & NomContexte, NomContexte, 17, 17)
                    
                End If
            
            Case MODE_SUPP
                'Mode suppresion
                tvTreeView.Nodes.Remove (CH_KEY_TV & NomContexte)
            
            Case MODE_MODIF
                'mode modification
                'supprime le noeud avec l'ancien nom du CONTEXTE
                tvTreeView.Nodes.Remove (CH_KEY_TV & G_TabProjets(G_IndProjetSelect).szNomContexteOld)
                
                'recreer le nom du noeud uf avec le nouveau nom CONTEXTE
                Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & CONTEXTE, tvwChild, CH_KEY_TV & NomContexte, NomContexte, 17, 17)
        End Select
    End If
End Sub

Sub MajNoeudInterfEq(NomInterfEq As String, iMode As Integer)
    Dim nodX As Node
    Dim VntTempo  As Variant
    Dim tab_eq() As TableEq
    Dim tab_interfeq() As TableInterfEq
    Dim rstTmp As Recordset
    Dim RstTmpEq As Recordset
Dim Texte As String
Dim cpt As Integer
Dim Y As Long
Dim CptEq As Integer
Dim indEq As Integer
Dim usIDEq As Long
Dim Cptbloc As Integer
Dim X As Long
Dim szNomBloc As String
Dim usTypeIO As Integer
Dim CptHisto, cptuf As Integer

    'si pas chaine_vide
    If (NomInterfEq <> CHAINE_VIDE) Then
        Texte = " SELECT " & COL_ID_INTERFEQ & " FROM " & TABLE_INTERFEQ & " WHERE " _
                & COL_MNEMO_INTERFEQ & " ='" & NomInterfEq & "'"
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If (cpt > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast

            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_INTERFEQ)
            Y = CLng(VntTempo)
        End If
        
        'suivant le mode
        Select Case iMode
            Case MODE_CREATION
                'si le nom de l'interfeq n'existe pas
                If (VerifMnemoUniqueBD(NomInterfEq, Y, ID_ENTITE_INTERFEQ)) Then
              
                    Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & INTERFEQ, tvwChild, CH_KEY_TV & EQ & CH_USCORE & Y, NomInterfEq, 6, 6)
                    
                    If (G_TabInit(ID_ENTITE_EQ).bVisible) Then
                    End If
                    
                End If
            
            Case MODE_SUPP
                'Mode suppresion
                'exceptionnellement, l'ID a ete passe a la place du nom
                tvTreeView.Nodes.Remove (CH_KEY_TV & EQ & CH_USCORE & NomInterfEq)
            
            Case MODE_MODIF
                'mode modification
                'supprime le noeud avec l'ancien nom d'interfeq
                tvTreeView.Nodes.Remove (CH_KEY_TV & EQ & CH_USCORE & Y)
                
                'recreer le nom du noeud interfeq avec le nouveau NomInterfEq
                Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & INTERFEQ, tvwChild, CH_KEY_TV & EQ & CH_USCORE & Y, NomInterfEq, 6, 6)
                
                If (G_TabInit(ID_ENTITE_EQ).bVisible) Then
                    'recherche des eq appartenant a l'interf eq
                    Texte = "SELECT * FROM " & TABLE_EQ _
                            & " WHERE " & COL_IDINTERFEQ_EQ & " = " & Y
                    Set RstTmpEq = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    CptEq = RstTmpEq.RecordCount
                    If (CptEq > 0) Then
                        RstTmpEq.MoveLast
                        CptEq = RstTmpEq.RecordCount
                        ReDim tab_eq(CptEq)
                        RstTmpEq.MoveFirst
                        For indEq = 1 To CptEq
                            VntTempo = RstTmpEq(COL_MNEMO_EQ)
                            tab_eq(indEq).szNom = VntTempo
                
                            VntTempo = RstTmpEq(COL_ID_EQ)
                            usIDEq = CLng(VntTempo)
                            'nom de l'eq
                            Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & EQ & CH_USCORE & Y, tvwChild, CH_KEY_TV & tab_eq(indEq).szNom, tab_eq(indEq).szNom, 7, 7)
                            'bloc
                            If (G_TabInit(ID_ENTITE_BLOC).bVisible) Then
                                Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & tab_eq(indEq).szNom, tvwChild, CH_KEY_TV & BLOC & CH_USCORE & usIDEq, BLOC, 8, 8)
                                                                
                                'ouvrir la table des blocs
                                Texte = "SELECT * FROM " & TABLE_BLOCS _
                                        & " WHERE " & COL_IDEQ_BLOCS & " = " & usIDEq
                                Set rstTmp = _
                                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                                Cptbloc = rstTmp.RecordCount
                                If (Cptbloc > 0) Then
                                    rstTmp.MoveLast
                                    Cptbloc = rstTmp.RecordCount
                                    rstTmp.MoveFirst
                                    For X = 1 To Cptbloc
                                        VntTempo = rstTmp(COL_MNEMO_BLOCS)
                                        If IsNull(VntTempo) Then
                                            szNomBloc = CHAINE_VIDE
                                        Else
                                            szNomBloc = CStr(VntTempo)
                                        End If
                                        VntTempo = rstTmp(COL_IOTYPE_BLOCS)
                                        If IsNull(VntTempo) Then
                                            usTypeIO = TYPE_E
                                        Else
                                            usTypeIO = CInt(VntTempo)
                                        End If
                                        'suivant le type IO de bloc
                                        Select Case usTypeIO
                                            Case TYPE_E
                                            Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & BLOC & CH_USCORE & usIDEq, tvwChild, CH_KEY_TV & szNomBloc & CH_USCORE & usIDEq, szNomBloc, 22, 22)
                                            Case TYPE_S
                                            Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & BLOC & CH_USCORE & usIDEq, tvwChild, CH_KEY_TV & szNomBloc & CH_USCORE & usIDEq, szNomBloc, 23, 23)
                                            Case TYPE_ES
                                            Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & BLOC & CH_USCORE & usIDEq, tvwChild, CH_KEY_TV & szNomBloc & CH_USCORE & usIDEq, szNomBloc, 21, 21)
                                        End Select
                                        rstTmp.MoveNext
                                        
                                    Next X
                                End If
                            End If
                            
                            If (G_TabInit(ID_ENTITE_DONNEES).bVisible) Then
                                Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & tab_eq(indEq).szNom, tvwChild, CH_KEY_TV & DONNEES & CH_USCORE & usIDEq, DONNEES, 9, 9)
                                
                                If (G_TabInit(ID_ENTITE_DONNEES_E).bVisible) Then
                                    Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & DONNEES & CH_USCORE & usIDEq, tvwChild, CH_KEY_TV & DONNEES_E & CH_USCORE & usIDEq, DONNEES_E, 22, 22)
                                End If
                                
                                If (G_TabInit(ID_ENTITE_DONNEES_S).bVisible) Then
                                    Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & DONNEES & CH_USCORE & usIDEq, tvwChild, CH_KEY_TV & DONNEES_S & CH_USCORE & usIDEq, DONNEES_S, 23, 23)
                                End If
                                
                                If (G_TabInit(ID_ENTITE_DONNEES_ES).bVisible) Then
                                    Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & DONNEES & CH_USCORE & usIDEq, tvwChild, CH_KEY_TV & DONNEES_ES & CH_USCORE & usIDEq, DONNEES_ES, 21, 21)
                                End If
                            End If
                            
                            If (G_TabInit(ID_ENTITE_VAR_EQ).bVisible) Then
                                Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & tab_eq(indEq).szNom, tvwChild, CH_KEY_TV & VAR_EQ & CH_USCORE & usIDEq, VAR_EQ, 12, 12)
                                If (G_TabInit(ID_ENTITE_VAR_LOG).bVisible) Then
                                    Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & VAR_EQ & CH_USCORE & usIDEq, tvwChild, CH_KEY_TV & VAR_LOG & CH_USCORE & usIDEq, VAR_LOG, 12, 12)
                                End If
                                
                                If (G_TabInit(ID_ENTITE_VAR_CHRONO).bVisible) Then
                                    Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & VAR_EQ & CH_USCORE & usIDEq, tvwChild, CH_KEY_TV & VAR_CHRONO & CH_USCORE & usIDEq, VAR_CHRONO, 12, 12)
                                End If
                                
                                If (G_TabInit(ID_ENTITE_VAR_COMPT).bVisible) Then
                                    Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & VAR_EQ & CH_USCORE & usIDEq, tvwChild, CH_KEY_TV & VAR_COMPT & CH_USCORE & usIDEq, VAR_COMPT, 12, 12)
                                End If
                                
                                If (G_TabInit(ID_ENTITE_VAR_PHYS).bVisible) Then
                                    Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & VAR_EQ & CH_USCORE & usIDEq, tvwChild, CH_KEY_TV & VAR_PHYS & CH_USCORE & usIDEq, VAR_PHYS, 12, 12)
                                End If
                                If (G_TabInit(ID_ENTITE_VAR_ALARM).bVisible) Then
                                    Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & VAR_EQ & CH_USCORE & usIDEq, tvwChild, CH_KEY_TV & VAR_ALARM & CH_USCORE & usIDEq, VAR_ALARM, 12, 12)
                                End If
                            End If
                            
                            'Ajout CF 12/02/07
                            'Noeud  uf
                            If (G_TabInit(ID_ENTITE_UF_eq).bVisible) Then
                                Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & tab_eq(indEq).szNom, tvwChild, CH_KEY_TV & UF_EQ & CH_USCORE & usIDEq, UF_EQ, 16, 16)
                                'les noeuds de 1er niveau sont etendus / ouverts (visibles sans clic)
                                
                                'ouvrir la table des uf
                                Texte = SELECTFROM & TABLE_UF & WHERE & COL_IDEQ_UF & " = " & usIDEq
                                Set rstTmp = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                                cptuf = rstTmp.RecordCount
                                If (cptuf > 0) Then
                                    rstTmp.MoveLast
                                    cptuf = rstTmp.RecordCount
                                    rstTmp.MoveFirst
                                    For X = 1 To cptuf
                                        VntTempo = rstTmp(COL_MNEMO_UF)
                                        Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & UF_EQ & CH_USCORE & usIDEq, tvwChild, CH_KEY_TV & VntTempo & CH_USCORE & usIDEq, VntTempo, 16, 16)
                                        
                                        rstTmp.MoveNext
                                    Next X
                                End If
                            End If
        
                            If (G_TabInit(ID_ENTITE_HISTO).bVisible) Then
                                Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & tab_eq(indEq).szNom, tvwChild, CH_KEY_TV & HISTO & CH_USCORE & usIDEq, HISTO, 10, 10)
                                
                                'ouvrir la table des histo
                                Texte = "SELECT * FROM " & TABLE_HISTO _
                                        & " WHERE " & COL_IDEQ_HISTO & " = " & usIDEq
                                Set rstTmp = _
                                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                                CptHisto = rstTmp.RecordCount
                                If (CptHisto > 0) Then
                                    rstTmp.MoveLast
                                    CptHisto = rstTmp.RecordCount
                                    rstTmp.MoveFirst
                                    For X = 1 To CptHisto
                                        VntTempo = rstTmp(COL_MNEMO_HISTO)
                                        Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & HISTO & CH_USCORE & usIDEq, tvwChild, CH_KEY_TV & VntTempo & CH_USCORE & usIDEq, VntTempo, 10, 10)
                                        rstTmp.MoveNext
                                    Next X
                                End If
                            End If
                            
                            If (G_TabInit(ID_ENTITE_FICHIERS).bVisible) Then
                                Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & tab_eq(indEq).szNom, tvwChild, CH_KEY_TV & FICHIERS & CH_USCORE & usIDEq, FICHIERS, 11, 11)
                            End If
                            
                            If (G_TabInit(ID_ENTITE_DATATION).bVisible) Then
                                Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & tab_eq(indEq).szNom, tvwChild, CH_KEY_TV & DATATION & CH_USCORE & usIDEq, DATATION, 13, 13)
                            End If
                            
                            VntTempo = RstTmpEq(COL_ID_EQ)
                            tab_eq(indEq).usIDEq = CLng(usIDEq)
                            'sauvegarde du nom de l'eq
                            RstTmpEq.MoveNext
                        Next indEq
                    End If
                                            
               End If
               
        End Select
    End If
    
End Sub

Sub MajNoeudApplExt(szApplExt As String, iMode As Integer)
Dim szReq As String
Dim iCount As Integer
Dim VntTempo As Variant
Dim Y As Long
Dim nodX As Node
Dim IDInterfEq As Long
Dim iCountbloc As Integer
Dim rstTmp As Recordset
Dim szNomBloc As String
Dim usTypeIO As Integer
Dim X As Long
Dim iCountHisto As Long

    'si pas chaine_vide
    If (szApplExt <> CHAINE_VIDE) Then
        szReq = " SELECT * FROM " & TDB_APPLEXT & " WHERE " _
                & COL_APPL_MNEMO & " ='" & szApplExt & "'"
        Set G_TabProjets(G_IndProjetSelect).RstProjet = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
        iCount = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        
        If (iCount > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_APPL_AUTO)
            Y = CLng(VntTempo)
            
        End If
        
        'suivant le mode
        Select Case iMode
            Case MODE_CREATION
                'si l'appl n'existe pas
                If (VerifMnemoUniqueBD(szApplExt, Y, ID_ENTITE_APPLEXT)) Then
                    Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & APPLEXT, tvwChild, CH_KEY_TV & szApplExt & CH_USCORE & G_TabProjets(G_IndProjetSelect).lIDApplExt, szApplExt, 24, 24)
                End If
            
            Case MODE_SUPP
                'Mode suppresion
                tvTreeView.Nodes.Remove (CH_KEY_TV & szApplExt & CH_USCORE & G_TabProjets(G_IndProjetSelect).lIDApplExt)
            
            Case MODE_MODIF
                'mode modification
                'supprime le noeud avec l'ancien nom d'uf
                tvTreeView.Nodes.Remove (CH_KEY_TV & G_TabProjets(G_IndProjetSelect).szNomApplExtOld & CH_USCORE & G_TabProjets(G_IndProjetSelect).lIDApplExt)
                
                'recreer le nom du noeud uf avec le nouveau nom uf
                Set nodX = tvTreeView.Nodes.Add(CH_KEY_TV & APPLEXT, tvwChild, CH_KEY_TV & szApplExt & CH_USCORE & G_TabProjets(G_IndProjetSelect).lIDApplExt, szApplExt, 24, 24)
        End Select
        
    End If

End Sub

Private Sub tvTreeView_NodeClick(ByVal Node As MSComctlLib.Node)
Dim szReq As String
Dim rs As Recordset

Dim NumEq As Long
Dim cpt As Integer
Dim bCheckLabelEdit As Boolean

    G_TabProjets(G_IndProjetSelect).bClickTreeView = True
    
    'init
    G_TabProjets(G_IndProjetSelect).lIDEq = 0
    
    'sauve les tailles des colonnes
    Call SaveColumnParam(G_TabProjets(G_IndProjetSelect).TypeNoeud)
    
    bCheckLabelEdit = True
    
    'selon le noeud select.
    If Me.tvTreeView.SelectedItem = G_TabProjets(G_IndProjetSelect).NomProjet And Me.tvTreeView.SelectedItem.Key = (CH_KEY_TV & SERVER) Then
        G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_PERE
        Call ClearListe
        bCheckLabelEdit = False
    Else
        If Me.tvTreeView.SelectedItem = CARTES Then
            G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_CARTES
            Call InitListeCartes
            Call MajListeCartes
            
        ElseIf Me.tvTreeView.SelectedItem = INTERFCANAL Then
            G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_INTERFCANAL
            Call InitListeInterfCanal
            Call MajListeInterfCanal
        
        ElseIf Me.tvTreeView.SelectedItem = PARAMCANAL Then
            G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_PARAMCANAL
            
            G_TabProjets(G_IndProjetSelect).szNomInterfCanal = Node.Parent
            G_TabProjets(G_IndProjetSelect).lIDInterfCanal = GetIdByName(G_TabProjets(G_IndProjetSelect).szNomInterfCanal, DEVIO_CHANNEL_INTERFACE)
            If G_TabProjets(G_IndProjetSelect).lIDInterfCanal <> DEVIO_UNSIGNIFIANT Then
                Call InitListeParamCanal
                Call MajListeParamCanal
            End If
            
        ElseIf Me.tvTreeView.SelectedItem = CANAL Then
            G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_CANAL
            
            G_TabProjets(G_IndProjetSelect).szNomInterfCanal = Node.Parent
            G_TabProjets(G_IndProjetSelect).lIDInterfCanal = GetIdByName(G_TabProjets(G_IndProjetSelect).szNomInterfCanal, DEVIO_CHANNEL_INTERFACE)
            If G_TabProjets(G_IndProjetSelect).lIDInterfCanal <> DEVIO_UNSIGNIFIANT Then
                Call InitListeCanal
                Call MajListeCanal
            End If
            
        ElseIf Me.tvTreeView.SelectedItem = INTERFEQ Then
            G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_INTERFEQ
            Call InitListeInterfEq
            Call MajListeInterfEq
            
        ElseIf Me.tvTreeView.SelectedItem = BLOC Then
            G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_BLOC
             
            G_TabProjets(G_IndProjetSelect).szNomEq = Node.Parent
            G_TabProjets(G_IndProjetSelect).lIDEq = GetIdByName(G_TabProjets(G_IndProjetSelect).szNomEq, DEVIO_EQUIPMENT)
            If G_TabProjets(G_IndProjetSelect).lIDEq <> DEVIO_UNSIGNIFIANT Then
                Call InitListeBloc
                Call MajListeBloc
            End If
            
        ElseIf Me.tvTreeView.SelectedItem = DONNEES Then
            G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_DONNEES
            Call ClearListe
            bCheckLabelEdit = False
            
        ElseIf Me.tvTreeView.SelectedItem = HISTO Then
            G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_HISTO
            
            G_TabProjets(G_IndProjetSelect).szNomEq = Node.Parent
            G_TabProjets(G_IndProjetSelect).lIDEq = GetIdByName(G_TabProjets(G_IndProjetSelect).szNomEq, DEVIO_EQUIPMENT)
            If G_TabProjets(G_IndProjetSelect).lIDEq <> DEVIO_UNSIGNIFIANT Then
                Call InitListeHisto
                Call MajListeHisto
            End If
        
        ElseIf Me.tvTreeView.SelectedItem = FICHIERS Then
            G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_FICHIERS
            
            G_TabProjets(G_IndProjetSelect).szNomEq = Node.Parent
            G_TabProjets(G_IndProjetSelect).lIDEq = GetIdByName(G_TabProjets(G_IndProjetSelect).szNomEq, DEVIO_EQUIPMENT)
            If G_TabProjets(G_IndProjetSelect).lIDEq <> DEVIO_UNSIGNIFIANT Then
                Call InitListeFichier
                Call MajListeFichier
            End If
            
        ElseIf Me.tvTreeView.SelectedItem = DATATION Then
            G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_DATATION
            
            G_TabProjets(G_IndProjetSelect).szNomEq = Node.Parent
            G_TabProjets(G_IndProjetSelect).lIDEq = GetIdByName(G_TabProjets(G_IndProjetSelect).szNomEq, DEVIO_EQUIPMENT)
            If G_TabProjets(G_IndProjetSelect).lIDEq <> DEVIO_UNSIGNIFIANT Then
                Call InitListeDatation
                Call MajListeDatation
            End If
        
        ElseIf Me.tvTreeView.SelectedItem = VAR_EQ Then
            G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_VAR
            Call ClearListe
            bCheckLabelEdit = False
        
        ElseIf Me.tvTreeView.SelectedItem = VAR Then
            G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_VAR
            Call ClearListe
            bCheckLabelEdit = False
            
        ElseIf (Me.tvTreeView.SelectedItem = UF Or Me.tvTreeView.SelectedItem = UF_EQ) Then
            If Me.tvTreeView.SelectedItem = UF_EQ Then
                G_TabProjets(G_IndProjetSelect).szNomEq = Node.Parent
                G_TabProjets(G_IndProjetSelect).lIDEq = GetIdByName(G_TabProjets(G_IndProjetSelect).szNomEq, DEVIO_EQUIPMENT)
                G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_UF_eq
            Else
                G_TabProjets(G_IndProjetSelect).szNomEq = ""
                G_TabProjets(G_IndProjetSelect).lIDEq = 0
                G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_UF
            End If
            
            If G_TabProjets(G_IndProjetSelect).lIDEq <> DEVIO_UNSIGNIFIANT Then
                Call InitListeUF
                Call MajListeUF
            End If
            
        ElseIf Me.tvTreeView.SelectedItem = VAR_TACHE Then
            G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_TACHE
            Call InitListeTaches
            Call MajListeTaches
        
        ElseIf Me.tvTreeView.SelectedItem = CONTEXTE Then
            G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_CONTEXTE
            Call InitListeContexte
            Call MajListeContexte
        
        ElseIf Me.tvTreeView.SelectedItem = VAR_SCRIPT Then
            G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_SCRIPT
            Call InitListeScript
            Call MajListeScript
            
        ElseIf Me.tvTreeView.SelectedItem = INTERPOLATION Then
            G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_INTERPOLATION
            Call InitListeInterpolation
            Call MajListeInterpolation
            
        ElseIf Me.tvTreeView.SelectedItem = ABAQUE Then
            G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_ABAQUE
            Call InitListeAbaque
            Call MajListeAbaque
            
        ElseIf Me.tvTreeView.SelectedItem = ALGORITHME Then
            G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_ALGORITHME
            Call ClearListe
            
        ElseIf Me.tvTreeView.SelectedItem = APPLEXT Then
            G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_APPLEXT
            Call InitListeApplExt
            Call MajListeApplExt
            
        
        Else
            'noeud racine deja traite donc les autres possedent un parent
            If tvTreeView.SelectedItem.Parent = INTERFCANAL Then
                G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_INTERFCANAL
                Call ClearListe
                
            ElseIf Me.tvTreeView.SelectedItem.Parent = INTERFEQ Then
                G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_EQ
                
                G_TabProjets(G_IndProjetSelect).szNomInterfEq = Node
                G_TabProjets(G_IndProjetSelect).lIDInterfEq = GetIdByName(G_TabProjets(G_IndProjetSelect).szNomInterfEq, DEVIO_EQUIPMENT_INTERFACE)
                If G_TabProjets(G_IndProjetSelect).lIDInterfEq <> DEVIO_UNSIGNIFIANT Then
                    Call InitListeEq
                    Call MajListeEq
                End If
                
            ElseIf Me.tvTreeView.SelectedItem.Parent = BLOC Then
                G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_LNK_BLOC
                
                G_TabProjets(G_IndProjetSelect).szNomEq = Node.Parent.Parent
                G_TabProjets(G_IndProjetSelect).lIDEq = GetIdByName(G_TabProjets(G_IndProjetSelect).szNomEq, DEVIO_EQUIPMENT)
                If G_TabProjets(G_IndProjetSelect).lIDEq <> DEVIO_UNSIGNIFIANT Then
                    Call InitListeLnkBloc
                    Call MajListeLnkBloc
                End If
                
            ElseIf tvTreeView.SelectedItem.Parent = DONNEES Then
                If Me.tvTreeView.SelectedItem = DONNEES_E Then
                    G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_DONNEES_E
                    G_TabProjets(G_IndProjetSelect).usTypeIO = TYPE_E
                ElseIf Me.tvTreeView.SelectedItem = DONNEES_S Then
                    G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_DONNEES_S
                    G_TabProjets(G_IndProjetSelect).usTypeIO = TYPE_S
                Else
                    G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_DONNEES_ES
                    G_TabProjets(G_IndProjetSelect).usTypeIO = TYPE_ES
                End If
                
                G_TabProjets(G_IndProjetSelect).szNomEq = Node.Parent.Parent
                G_TabProjets(G_IndProjetSelect).lIDEq = GetIdByName(G_TabProjets(G_IndProjetSelect).szNomEq, DEVIO_EQUIPMENT)
                If G_TabProjets(G_IndProjetSelect).lIDEq <> DEVIO_UNSIGNIFIANT Then
                    Call InitListeDonnees
                    Call MajListeDonnees
                End If
                
            ElseIf Me.tvTreeView.SelectedItem.Parent = HISTO Then
                G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_LNK_HISTO
                
                G_TabProjets(G_IndProjetSelect).szNomEq = Node.Parent.Parent
                G_TabProjets(G_IndProjetSelect).lIDEq = GetIdByName(G_TabProjets(G_IndProjetSelect).szNomEq, DEVIO_EQUIPMENT)
                If G_TabProjets(G_IndProjetSelect).lIDEq <> DEVIO_UNSIGNIFIANT Then
                    Call InitListeLnkHisto
                    Call MajListeLnkHisto
                End If
            
            ElseIf Me.tvTreeView.SelectedItem.Parent = VAR Or Me.tvTreeView.SelectedItem.Parent = VAR_EQ Then
                If Node.Parent = VAR_EQ Then
                    G_TabProjets(G_IndProjetSelect).szNomEq = Node.Parent.Parent
                    G_TabProjets(G_IndProjetSelect).lIDEq = GetIdByName(G_TabProjets(G_IndProjetSelect).szNomEq, DEVIO_EQUIPMENT)
                Else
                    G_TabProjets(G_IndProjetSelect).szNomEq = ""
                    G_TabProjets(G_IndProjetSelect).lIDEq = 0
                End If
                
                If G_TabProjets(G_IndProjetSelect).lIDEq <> DEVIO_UNSIGNIFIANT Then
                    If Me.tvTreeView.SelectedItem = VAR_LOG Then
                        G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_VAR_LOG
                        Call InitListeVarLog
                        Call MajListeVarLog
                    ElseIf Me.tvTreeView.SelectedItem = VAR_CHRONO Then
                        G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_VAR_CHRONO
                        Call InitListeVarChrono
                        Call MajListeVarChrono
                    ElseIf Me.tvTreeView.SelectedItem = VAR_COMPT Then
                        G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_VAR_COMPT
                        Call InitListeVarCompt
                        Call MajListeVarCompt
                    ElseIf Me.tvTreeView.SelectedItem = VAR_PHYS Then
                        G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_VAR_PHYS
                        Call InitListeVarPhy
                        Call MajListeVarPhy
                    Else
                        G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_VAR_ALARM
                        Call InitListeVarAlarm
                        Call MajListeVarAlarm
                    End If
                End If
                
            ElseIf Me.tvTreeView.SelectedItem.Parent = UF_EQ Then
                G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_LNK_UF
                
                G_TabProjets(G_IndProjetSelect).szNomEq = Node.Parent.Parent
                G_TabProjets(G_IndProjetSelect).lIDEq = GetIdByName(G_TabProjets(G_IndProjetSelect).szNomEq, DEVIO_EQUIPMENT)
                If G_TabProjets(G_IndProjetSelect).lIDEq <> DEVIO_UNSIGNIFIANT Then
                    Call InitListeLnkUF
                    Call MajListeLnkUF
                End If
                
            ElseIf Me.tvTreeView.SelectedItem.Parent = UF Then
                G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_LNK_UF
                Call InitListeLnkUF
                Call MajListeLnkUF
            
            ElseIf Me.tvTreeView.SelectedItem.Parent = CONTEXTE Then
                G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_LNK_CONTEXTE
                Call InitListeLnkContexte
                Call MajListeLnkContexte
                
            ElseIf Me.tvTreeView.SelectedItem.Parent = ABAQUE Then
                G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_LNK_ABAQUE
                Call InitListeLnkAbaque
                Call MajListeLnkAbaque
                
            ElseIf Me.tvTreeView.SelectedItem.Parent = APPLEXT Then
                G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_LNK_APPLEXT
                Call InitListeApplExt
                Call MajListeLnkApplExt
                
            Else
                G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_PERE
                Call ClearListe
            End If
        End If
    End If
    
    If bCheckLabelEdit = True Then
        If G_usFctDevioStudio = FCT_EXPLOITATION Or G_TabInit(G_TabProjets(G_IndProjetSelect).TypeNoeud).bModif = False Then
            Me.lvListView.LabelEdit = lvwManual
        Else
            Me.lvListView.LabelEdit = iLabelEditMnemo
        End If
    End If
    
    'attention: si modif interdite du type d'entite:
    
End Sub

Sub InitListeCartes()
Dim iIndex As Integer

    'clear des entetes de colonnes
    ClearListe
    
    iIndex = 0
    
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5006))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5007))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5008))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5009))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5010))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5516) 'Evts
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5512) 'SNMP
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5513) 'OPC
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5514) 'DDE
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5515) 'Archives
    
    For iIndex = 1 To MAX_COL_TAB_PROJECT
        Me.lvListView.ColumnHeaders.Item(iIndex).Width = G_TabProjets(G_IndProjetSelect).sColumnProject(G_TabProjets(G_IndProjetSelect).TypeNoeud).iSize(iIndex)
    Next iIndex
    
End Sub

Sub MajListeCartes()
Dim TabType() As TableType
Dim itmadd As ListItem
Dim VntTempo As Variant
Dim cpt As Integer
Dim cptTypeCarte As Integer
Dim i As Integer
Dim Y As Integer
Dim iSubItem As Integer
Dim rs As Recordset

    'recuperer la liste des types de carte
    'Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    'G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_TYPECARTES)
    'cptTypeCarte = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    Set rs = G_DbDevioStudio.OpenRecordset(TDB_TYPECARD)
    cptTypeCarte = rs.RecordCount
    
    If (cptTypeCarte > 0) Then
        'G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        'cptTypeCarte = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        'G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        rs.MoveLast
        cptTypeCarte = rs.RecordCount
        rs.MoveFirst
        ReDim TabType(cptTypeCarte)
    End If
    
    For i = 1 To cptTypeCarte
        'recupere l'id du type carte
        'VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_TYPECARTES)
        VntTempo = rs(COL_TYPECARD_ID)
        If IsNull(VntTempo) Then
            TabType(i).usIdType = 0
        Else
            TabType(i).usIdType = CLng(VntTempo)
        End If
        'recupere le type carte
        'VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_TYPECARTES)
        VntTempo = rs(COL_TYPECARD_NAME)
        If IsNull(VntTempo) Then
            TabType(i).szType = CHAINE_VIDE
        Else
            TabType(i).szType = CStr(VntTempo)
        End If
        'G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        rs.MoveNext
    Next i
    
    'clear des entetes de colonnes
    lvListView.ListItems.Clear
    'ouvrir la table des cartes
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_CARTES)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        For i = 1 To cpt
            iSubItem = 0
            
            'Mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_CARTES)
            If IsNull(VntTempo) Then
                Set itmadd = lvListView.ListItems.Add(Text:=CHAINE_VIDE)
            Else
                Set itmadd = lvListView.ListItems.Add(Text:=CStr(VntTempo))
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Description
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_CARTES)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Adresse
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_CARTES)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Parametre
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_CARTES)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Type
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_CARTES)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                For Y = 0 To cptTypeCarte
                    If (CLng(VntTempo) = TabType(Y).usIdType) Then
                        itmadd.SubItems(iSubItem) = TabType(Y).szType
                        Exit For
                    End If
                Next Y
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Evt
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_CARTES)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'SNMP
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_CARTES)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5512)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'OPC
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_CARTES)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5513)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'DDE
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_CARTES)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5514)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Arch
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_CARTES)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5515)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
    End If
    fMainForm.sbStatusBar.Panels(1).Text = DllLoadResString(CLng(5092)) & CHAINE_ESPACE & cpt
    
End Sub

Sub InitListeInterfCanal()
Dim iIndex As Integer

    'clear des entetes de colonnes
    ClearListe
    
    iIndex = 0
    
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5006))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5007))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5039))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5040))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5604))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5516) 'Evts
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5512) 'SNMP
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5513) 'OPC
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5514) 'DDE
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5515) 'Archives
    
    For iIndex = 1 To MAX_COL_TAB_PROJECT
        Me.lvListView.ColumnHeaders.Item(iIndex).Width = G_TabProjets(G_IndProjetSelect).sColumnProject(G_TabProjets(G_IndProjetSelect).TypeNoeud).iSize(iIndex)
    Next iIndex
    
End Sub

Sub MajListeInterfCanal()
Dim TabType() As TableType
Dim itmadd As ListItem
Dim VntTempo As Variant
Dim cpt As Integer
Dim cptTypeInterfCanal As Integer
Dim i As Integer
Dim Y As Integer
Dim iSubItem As Integer
Dim rs As Recordset

    'recuperer la liste des types d'interf canal
    'Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    'G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_TYPEINTERFCANAL)
    'cptTypeInterfCanal = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    'Set rs = G_DbDevioStudio.OpenRecordset(TDB_TYPELINKIC)
    Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TDB_TYPELINKIC)
    cptTypeInterfCanal = rs.RecordCount
    
    If (cptTypeInterfCanal > 0) Then
        'G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        'cptTypeInterfCanal = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        'G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        rs.MoveLast
        cptTypeInterfCanal = rs.RecordCount
        rs.MoveFirst
        ReDim TabType(cptTypeInterfCanal)
    End If
    
    For i = 1 To cptTypeInterfCanal
        'recupere l'id du type carte
        'VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_TYPEINTERFCANAL)
        VntTempo = rs(COL_TYPELINKIC_ID)
        If IsNull(VntTempo) Then
            TabType(i).usIdType = 0
        Else
            TabType(i).usIdType = CLng(VntTempo)
        End If
        'recupere le type carte
        'VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_TYPEINTERFCANAL)
        VntTempo = rs(COL_TYPELINKIC_NAME)
        If IsNull(VntTempo) Then
            TabType(i).szType = CHAINE_VIDE
        Else
            TabType(i).szType = CStr(VntTempo)
        End If
        'G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        rs.MoveNext
    Next i
    
    'clear des colones
    lvListView.ListItems.Clear
    
    'ouvrir la table des interf canal
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_INTERFCANAL)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        For i = 1 To cpt
            iSubItem = 0
            
            'Mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_INTERFCANAL)
            If IsNull(VntTempo) Then
                Set itmadd = lvListView.ListItems.Add(Text:=CHAINE_VIDE)
            Else
                Set itmadd = lvListView.ListItems.Add(Text:=CStr(VntTempo))
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Description
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_INTERFCANAL)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Executable
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_FICHIER_INTERFCANAL)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'arguments
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARG_INTERFCANAL)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Type
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_INTERFCANAL)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                For Y = 0 To cptTypeInterfCanal
                    If (CLng(VntTempo) = TabType(Y).usIdType) Then
                        itmadd.SubItems(iSubItem) = TabType(Y).szType
                        Exit For
                    End If
                Next Y
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Evt
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_INTERFCANAL)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'SNMP
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_INTERFCANAL)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5512)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'OPC
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_INTERFCANAL)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5513)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'DDE
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_INTERFCANAL)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5514)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Arch
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_INTERFCANAL)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(CLng(5058))
                Else
                    itmadd.SubItems(iSubItem) = DllLoadResString(CLng(5059))
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
        
    End If
    fMainForm.sbStatusBar.Panels(1).Text = DllLoadResString(CLng(5092)) & CHAINE_ESPACE & cpt
    
End Sub

Sub InitListeInterfEq()
Dim iIndex As Integer

    'clear des entetes de colonnes
    ClearListe
    
    iIndex = 0
    
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5006))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5007))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5039))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5040))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5019))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5528)
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5529)
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5530) 'reponse
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5531) 'reprises
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5532) 'traces
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5516) 'Evts
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5512) 'SNMP
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5513) 'OPC
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5514) 'DDE
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5515) 'Archives
    
    For iIndex = 1 To MAX_COL_TAB_PROJECT
        Me.lvListView.ColumnHeaders.Item(iIndex).Width = G_TabProjets(G_IndProjetSelect).sColumnProject(G_TabProjets(G_IndProjetSelect).TypeNoeud).iSize(iIndex)
    Next iIndex
    
End Sub

Sub MajListeInterfEq()
Dim TabType() As TableType
Dim itmadd As ListItem
Dim VntTempo As Variant
Dim cpt As Integer
Dim CptCartes As Integer
Dim i As Integer
Dim Y As Integer
Dim iSubItem As Integer
    
    'recuperer la liste des cartes
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_CARTES)
    CptCartes = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (CptCartes > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        CptCartes = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        ReDim TabType(CptCartes)
    End If
    For i = 1 To CptCartes
        'recupere l'id carte
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_CARTES)
        If IsNull(VntTempo) Then
            TabType(i).usIdType = 0
        Else
            TabType(i).usIdType = CLng(VntTempo)
        End If
        'recupere le mnemo
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_CARTES)
        If IsNull(VntTempo) Then
            TabType(i).szType = CHAINE_VIDE
        Else
            TabType(i).szType = CStr(VntTempo)
        End If
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
    Next i
    
    
    'clear des colones
    lvListView.ListItems.Clear
    
    'ouvrir la table des interf Eq
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_INTERFEQ)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        For i = 1 To cpt
            iSubItem = 0
            
            'Mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_INTERFEQ)
            If IsNull(VntTempo) Then
                Set itmadd = lvListView.ListItems.Add(Text:=CHAINE_VIDE)
            Else
                Set itmadd = lvListView.ListItems.Add(Text:=CStr(VntTempo))
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Description
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_INTERFEQ)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Executable
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_FICHIER_INTERFEQ)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'arguments
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARG_INTERFEQ)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'cartes
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDCARTES_INTERFEQ)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                For Y = 0 To CptCartes
                    If (CLng(VntTempo) = TabType(Y).usIdType) Then
                        itmadd.SubItems(iSubItem) = TabType(Y).szType
                        Exit For
                    End If
                Next Y
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'services empiles
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_NBMAXSERVICE_INTERFEQ)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'adresse esclace
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_INTERFEQ)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'attente reponse
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TIMEOUT_INTERFEQ)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'reprises
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_NBMAXTENTATIVE_INTERFEQ)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'traces
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ECRAN_INTERFEQ)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(CLng(5058))
                Else
                    itmadd.SubItems(iSubItem) = DllLoadResString(CLng(5059))
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Evt
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_INTERFEQ)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'SNMP
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_INTERFEQ)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5512)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'OPC
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_INTERFEQ)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5513)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'DDE
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_INTERFEQ)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5514)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Arch
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_INTERFEQ)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5515)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
        
    End If
    fMainForm.sbStatusBar.Panels(1).Text = DllLoadResString(CLng(5092)) & CHAINE_ESPACE & cpt
    
End Sub

Sub InitListeEq()
Dim iIndex As Integer

    'clear des entetes de colonnes
    ClearListe
    
    iIndex = 0
    
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5006))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5007))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5008))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5524) 'Param
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5530) 'reponse
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5531) 'reprises
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5516) 'Evts
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5512) 'SNMP
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5513) 'OPC
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5514) 'DDE
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5515) 'Archives
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5541) 'canal
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5542) 'canal
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5543) 'canal
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5544) 'canal
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5545) 'canal
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5546) 'canal
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5547) 'canal
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5548) 'canal
    
    For iIndex = 1 To MAX_COL_TAB_PROJECT
        Me.lvListView.ColumnHeaders.Item(iIndex).Width = G_TabProjets(G_IndProjetSelect).sColumnProject(G_TabProjets(G_IndProjetSelect).TypeNoeud).iSize(iIndex)
    Next iIndex
    
End Sub

Sub MajListeEq()
Dim TabCanal() As TableType
Dim CptCanal As Long
Dim usIDCanal As Long
Dim TabParam() As TableType
Dim CptParam As Long
Dim usIDParam As Long
Dim itmadd As ListItem
Dim VntTempo As Variant
Dim cpt As Integer
Dim i As Integer
Dim Y As Integer
Dim Texte As String
Dim iSubItem As Integer
Dim szCanal As String
Dim szParam As String
Dim iIndex As Integer
Dim szConnection As String

    'Charger la liste des canaux
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_CANAL)
    CptCanal = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (CptCanal > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        CptCanal = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        ReDim TabCanal(CptCanal)
    End If
    For i = 1 To CptCanal
        'recupere l'id du type
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_CANAL)
        If IsNull(VntTempo) Then
            TabCanal(i).usIdType = 0
        Else
            TabCanal(i).usIdType = CLng(VntTempo)
        End If
        'recupere le mnemo
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_CANAL)
        If IsNull(VntTempo) Then
            TabCanal(i).szType = CHAINE_VIDE
        Else
            TabCanal(i).szType = CStr(VntTempo)
        End If
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
    Next i
    
    'Charger la liste des param canaux
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_PARAMCANAL)
    CptParam = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (CptParam > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        CptParam = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        ReDim TabParam(CptParam)
    End If
    For i = 1 To CptParam
        'recupere l'id du type
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_PARAMCANAL)
        If IsNull(VntTempo) Then
            TabParam(i).usIdType = 0
        Else
            TabParam(i).usIdType = CLng(VntTempo)
        End If
        'recupere le mnemo
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_PARAMCANAL)
        If IsNull(VntTempo) Then
            TabParam(i).szType = CHAINE_VIDE
        Else
            TabParam(i).szType = CStr(VntTempo)
        End If
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
    Next i
    
    'clear des colones
    lvListView.ListItems.Clear
    
    'ouvrir la table des Eq
    Texte = "SELECT * FROM " & TABLE_EQ _
            & " WHERE " & COL_IDINTERFEQ_EQ & " = " & G_TabProjets(G_IndProjetSelect).lIDInterfEq
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        For i = 1 To cpt
            iSubItem = 0
            
            'Mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_EQ)
            If IsNull(VntTempo) Then
                Set itmadd = lvListView.ListItems.Add(Text:=CHAINE_VIDE)
            Else
                Set itmadd = lvListView.ListItems.Add(Text:=CStr(VntTempo))
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Description
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_EQ)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Adresse
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_EQ)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Param
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_EQ)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Reponse
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TIMEOUT_EQ)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Reprises
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MAXTENTATIVE_EQ)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Evt
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_EQ)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'SNMP
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_EQ)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5512)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'OPC
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_EQ)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5513)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'DDE
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_EQ)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5514)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Arch
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_EQ)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5515)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            For iIndex = 0 To MAX_EQ_CANAUX - 1
                'canal 1 / param / connection
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDCANAL_EQ & CStr(iIndex + 1))
                If IsNull(VntTempo) Then
                    usIDCanal = 0
                Else
                    usIDCanal = CLng(VntTempo)
                End If
                
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDPARAMCANAL_EQ & CStr(iIndex + 1))
                If IsNull(VntTempo) Then
                    usIDParam = 0
                Else
                    usIDParam = CLng(VntTempo)
                End If
                
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_CONNECTION_EQ & CStr(iIndex + 1))
                If IsNull(VntTempo) Then
                    szConnection = ""
                Else
                    szConnection = CStr(VntTempo)
                End If

                If usIDCanal > 0 And usIDParam > 0 Then
                    szCanal = CHAINE_VIDE
                    szParam = CHAINE_VIDE
                    
                    For Y = 1 To CptCanal
                        If (TabCanal(Y).usIdType = usIDCanal) Then
                            'itmadd.SubItems(iSubItem) = TabCanal(Y).szType
                            szCanal = TabCanal(Y).szType
                            Exit For
                        End If
                    Next Y
                    
                    For Y = 1 To CptParam
                        If (TabParam(Y).usIdType = usIDParam) Then
                            szParam = TabParam(Y).szType
                            Exit For
                        End If
                    Next Y
                    
                    itmadd.SubItems(iSubItem) = szCanal & CHAINE_ESPACE & CH_SLASH & CHAINE_ESPACE & szParam & CHAINE_ESPACE & CH_SLASH & CHAINE_ESPACE & szConnection
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
                iSubItem = IncrementInteger(iSubItem)
            Next iIndex
            
            iSubItem = IncrementInteger(iSubItem)
            
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
        
    End If
    fMainForm.sbStatusBar.Panels(1).Text = DllLoadResString(CLng(5092)) & CHAINE_ESPACE & cpt
    
End Sub

Sub InitListeParamCanal()
Dim iIndex As Integer

    'clear des entetes de colonnes
    ClearListe
    
    iIndex = 0
    
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5006))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5007))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5009))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5536)
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5537)
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5047))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5557) 'vitesse
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5558) 'parite
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5559) 'bit stop
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5560) 'format
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5584)
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5585)
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5586)
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5587)
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5588)
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5589)
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5590)
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5591)
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5592)
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5593)
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5594)
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5595)
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5596)
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5597)
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5598)
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5599)
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5600)
    
    For iIndex = 1 To MAX_COL_TAB_PROJECT
        Me.lvListView.ColumnHeaders.Item(iIndex).Width = G_TabProjets(G_IndProjetSelect).sColumnProject(G_TabProjets(G_IndProjetSelect).TypeNoeud).iSize(iIndex)
    Next iIndex
    
End Sub

Sub MajListeParamCanal()
Dim TabType() As TableType
Dim itmadd As ListItem
Dim VntTempo As Variant
Dim cpt As Integer
Dim Vitesse As Long
Dim i As Integer
Dim iSubItem As Integer
Dim Texte As String

    'clear des entetes de colonnes
    lvListView.ListItems.Clear
    'ouvrir la table param canal
    'Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    'G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_PARAMCANAL)
    
    'Texte = "SELECT * FROM " & TABLE_PARAMCANAL & " WHERE " & _
    '        COL_IDIC_PARAMCANAL & " = " & G_TabProjets(G_IndProjetSelect).lIDInterfCanal & OU & _
    '        COL_IDIC_PARAMCANAL & " = " & ID_NULL_ENTITY
    
    If G_TabProjets(G_IndProjetSelect).lIDInterfCanal = ID_NULL_ENTITY Then
        'sous IC Null: affichage de tous les PC attachés à l'IC Null
        'en selection: uniquement PC Null !!
        Texte = SELECTFROM & TABLE_PARAMCANAL & WHERE & COL_IDIC_PARAMCANAL & " = " & ID_NULL_ENTITY
    Else
        'autres IC: affichages des PC attaché a l'IC + PC Null
        'en selection: PC de l'IC + tous les PC de l'IC Null
        Texte = SELECTFROM & TABLE_PARAMCANAL & WHERE & COL_IDIC_PARAMCANAL & " = " & G_TabProjets(G_IndProjetSelect).lIDInterfCanal & OU & COL_ID_PARAMCANAL & " = " & ID_NULL_ENTITY
    End If
            
    Set G_TabProjets(G_IndProjetSelect).RstProjet = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        For i = 1 To cpt
            iSubItem = 0
            
            'Mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_PARAMCANAL)
            If IsNull(VntTempo) Then
                Set itmadd = lvListView.ListItems.Add(Text:=CHAINE_VIDE)
            Else
                Set itmadd = lvListView.ListItems.Add(Text:=CStr(VntTempo))
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Description
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_PARAMCANAL)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Parametre
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAM_PARAMCANAL)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Inactivite
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_INACTIVITE_PARAMCANAL)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Session
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TIMEOUT_PARAMCANAL)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Type serie
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_VITESSE_PARAMCANAL)
            If IsNull(VntTempo) Then
                Vitesse = 0
            Else
                Vitesse = CLng(VntTempo)
            End If
            
            If (Vitesse > 0) Then
                'type serie
                itmadd.SubItems(iSubItem) = DllLoadResString(CLng(5058))
                iSubItem = IncrementInteger(iSubItem)
            
                'vitesse
                itmadd.SubItems(iSubItem) = CStr(Vitesse)
                iSubItem = IncrementInteger(iSubItem)
                
                'parite
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARITE_PARAMCANAL)
                If IsNull(VntTempo) Then
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                Else
                    Select Case CInt(VntTempo)
                        Case 0
                            itmadd.SubItems(iSubItem) = DllLoadResString(CLng(5054))
                        Case 1
                            itmadd.SubItems(iSubItem) = DllLoadResString(CLng(5056))
                        Case 2
                            itmadd.SubItems(iSubItem) = DllLoadResString(CLng(5055))
                        Case 3
                            itmadd.SubItems(iSubItem) = DllLoadResString(CLng(5391))
                        Case 4
                            itmadd.SubItems(iSubItem) = DllLoadResString(CLng(5392))
                        Case Else
                            itmadd.SubItems(iSubItem) = CHAINE_VIDE
                    End Select
                End If
                iSubItem = IncrementInteger(iSubItem)
                
                'bit stop
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_STOPBIT_PARAMCANAL)
                If IsNull(VntTempo) Then
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                Else
                    Select Case CInt(VntTempo)
                        Case 0
                            itmadd.SubItems(iSubItem) = "1"
                        Case 1
                            itmadd.SubItems(iSubItem) = "1.5"
                        Case 2
                            itmadd.SubItems(iSubItem) = "2"
                        Case Else
                            itmadd.SubItems(iSubItem) = CHAINE_VIDE
                    End Select
                End If
                iSubItem = IncrementInteger(iSubItem)
                
                'format
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DATA_PARAMCANAL)
                If IsNull(VntTempo) Then
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                Else
                    itmadd.SubItems(iSubItem) = CStr(VntTempo)
                End If
                iSubItem = IncrementInteger(iSubItem)
                
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_RTSCONTROL_PARAMCANAL)
                If IsNull(VntTempo) Then
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                Else
                    Select Case CByte(VntTempo)
                        Case CONTROL_DISABLE
                            itmadd.SubItems(iSubItem) = DllLoadResString(5417)
                        Case CONTROL_ENABLE
                            itmadd.SubItems(iSubItem) = DllLoadResString(5418)
                        Case CONTROL_HANDSHAKE
                            itmadd.SubItems(iSubItem) = DllLoadResString(5419)
                        Case CONTROL_TOGGLE
                            itmadd.SubItems(iSubItem) = DllLoadResString(5420)
                        Case Else
                             itmadd.SubItems(iSubItem) = CHAINE_VIDE
                    End Select
                End If
                iSubItem = IncrementInteger(iSubItem)
                
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DTRFLOWCONTROL_PARAMCANAL)
                If IsNull(VntTempo) Then
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                Else
                    Select Case CByte(VntTempo)
                        Case CONTROL_DISABLE
                            itmadd.SubItems(iSubItem) = DllLoadResString(5417)
                        Case CONTROL_ENABLE
                            itmadd.SubItems(iSubItem) = DllLoadResString(5418)
                        Case CONTROL_HANDSHAKE
                            itmadd.SubItems(iSubItem) = DllLoadResString(5419)
                        Case Else
                             itmadd.SubItems(iSubItem) = CHAINE_VIDE
                    End Select
                End If
                iSubItem = IncrementInteger(iSubItem)
    
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_CTSFLOWCONTROL_PARAMCANAL)
                If IsNull(VntTempo) Then
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                Else
                    If CBool(VntTempo) = True Then
                        itmadd.SubItems(iSubItem) = DllLoadResString(CLng(5058))
                    Else
                        itmadd.SubItems(iSubItem) = DllLoadResString(CLng(5059))
                    End If
                End If
                iSubItem = IncrementInteger(iSubItem)
                
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_XONLIMIT_PARAMCANAL)
                If IsNull(VntTempo) Then
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                Else
                    itmadd.SubItems(iSubItem) = CStr(VntTempo)
                End If
                iSubItem = IncrementInteger(iSubItem)
                
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_XOFFLIMIT_PARAMCANAL)
                If IsNull(VntTempo) Then
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                Else
                    itmadd.SubItems(iSubItem) = CStr(VntTempo)
                End If
                iSubItem = IncrementInteger(iSubItem)
                
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DSRFLOWCONTROL_PARAMCANAL)
                If IsNull(VntTempo) Then
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                Else
                    If CBool(VntTempo) = True Then
                        itmadd.SubItems(iSubItem) = DllLoadResString(CLng(5058))
                    Else
                        itmadd.SubItems(iSubItem) = DllLoadResString(CLng(5059))
                    End If
                End If
                iSubItem = IncrementInteger(iSubItem)
                
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DSRSENSITIVITY_PARAMCANAL)
                If IsNull(VntTempo) Then
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                Else
                    If CBool(VntTempo) = True Then
                        itmadd.SubItems(iSubItem) = DllLoadResString(CLng(5058))
                    Else
                        itmadd.SubItems(iSubItem) = DllLoadResString(CLng(5059))
                    End If
                End If
                iSubItem = IncrementInteger(iSubItem)
                
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TXCONTINUEONXOFF_PARAMCANAL)
                If IsNull(VntTempo) Then
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                Else
                    If CBool(VntTempo) = True Then
                        itmadd.SubItems(iSubItem) = DllLoadResString(CLng(5058))
                    Else
                        itmadd.SubItems(iSubItem) = DllLoadResString(CLng(5059))
                    End If
                End If
                iSubItem = IncrementInteger(iSubItem)
                
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_OUTXONXOFF_PARAMCANAL)
                If IsNull(VntTempo) Then
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                Else
                    If CBool(VntTempo) = True Then
                        itmadd.SubItems(iSubItem) = DllLoadResString(CLng(5058))
                    Else
                        itmadd.SubItems(iSubItem) = DllLoadResString(CLng(5059))
                    End If
                End If
                iSubItem = IncrementInteger(iSubItem)
                
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_XONCHAR_PARAMCANAL)
                If IsNull(VntTempo) Then
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                Else
                    itmadd.SubItems(iSubItem) = CStr(VntTempo)
                End If
                iSubItem = IncrementInteger(iSubItem)
                
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_XOFFCHAR_PARAMCANAL)
                If IsNull(VntTempo) Then
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                Else
                    itmadd.SubItems(iSubItem) = CStr(VntTempo)
                End If
                iSubItem = IncrementInteger(iSubItem)
                
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_INXONXOFF_PARAMCANAL)
                If IsNull(VntTempo) Then
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                Else
                    If CBool(VntTempo) = True Then
                        itmadd.SubItems(iSubItem) = DllLoadResString(CLng(5058))
                    Else
                        itmadd.SubItems(iSubItem) = DllLoadResString(CLng(5059))
                    End If
                End If
                iSubItem = IncrementInteger(iSubItem)
                
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ERRORCHAR_PARAMCANAL)
                If IsNull(VntTempo) Then
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                Else
                    If CBool(VntTempo) = True Then
                        itmadd.SubItems(iSubItem) = DllLoadResString(CLng(5058))
                    Else
                        itmadd.SubItems(iSubItem) = DllLoadResString(CLng(5059))
                    End If
                End If
                iSubItem = IncrementInteger(iSubItem)
                
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_VALERRORCHAR_PARAMCANAL)
                If IsNull(VntTempo) Then
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                Else
                    itmadd.SubItems(iSubItem) = CStr(VntTempo)
                End If
                iSubItem = IncrementInteger(iSubItem)
                
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EOFCHAR_PARAMCANAL)
                If IsNull(VntTempo) Then
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                Else
                    itmadd.SubItems(iSubItem) = CStr(VntTempo)
                End If
                iSubItem = IncrementInteger(iSubItem)
                
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVTCHAR_PARAMCANAL)
                If IsNull(VntTempo) Then
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                Else
                    itmadd.SubItems(iSubItem) = CStr(VntTempo)
                End If
                iSubItem = IncrementInteger(iSubItem)
                
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_NULL_PARAMCANAL)
                If IsNull(VntTempo) Then
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                Else
                    If CBool(VntTempo) = True Then
                        itmadd.SubItems(iSubItem) = DllLoadResString(CLng(5058))
                    Else
                        itmadd.SubItems(iSubItem) = DllLoadResString(CLng(5059))
                    End If
                End If
                iSubItem = IncrementInteger(iSubItem)
                
            Else
                'pas type serie
                itmadd.SubItems(iSubItem) = DllLoadResString(CLng(5059))
                iSubItem = IncrementInteger(iSubItem)
            End If
                
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
        
    End If
    fMainForm.sbStatusBar.Panels(1).Text = DllLoadResString(CLng(5092)) & CHAINE_ESPACE & cpt
    
End Sub
Sub InitListeCanal()
Dim iIndex As Integer

    'clear des entetes de colonnes
    ClearListe
    
    iIndex = 0
    
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5006))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5007))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5008))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5040))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5019))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5053))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5533)
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5532) 'traces
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5516) 'Evts
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5512) 'SNMP
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5513) 'OPC
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5514) 'DDE
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5515) 'Archives
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5549) 'appel entrant
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5550) 'appel entrant
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5551) 'appel entrant
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5552) 'appel entrant
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5553) 'appel entrant
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5554) 'appel entrant
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5555) 'appel entrant
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5556) 'appel entrant
    
    For iIndex = 1 To MAX_COL_TAB_PROJECT
        Me.lvListView.ColumnHeaders.Item(iIndex).Width = G_TabProjets(G_IndProjetSelect).sColumnProject(G_TabProjets(G_IndProjetSelect).TypeNoeud).iSize(iIndex)
    Next iIndex
    
End Sub

Sub MajListeCanal()
Dim TabInterf() As TableType
Dim TabCartes() As TableType
Dim TabParam() As TableType
Dim TabIE() As TableType
Dim CptInterf As Long
Dim CptCartes As Long
Dim CptParam As Long
Dim CptIE As Long
Dim usIDInterfEq As Long
Dim itmadd As ListItem
Dim VntTempo As Variant
Dim cpt As Integer
Dim i As Integer
Dim Y As Long
Dim Texte As String
Dim iSubItem As Integer
Dim szParam As String

    'Charger la combo interf canal
    Texte = "SELECT * FROM " & TABLE_INTERFCANAL _
            & " WHERE " & COL_ID_INTERFCANAL & " = " & G_TabProjets(G_IndProjetSelect).lIDInterfCanal
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    CptInterf = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (CptInterf > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        CptInterf = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        ReDim TabInterf(CptInterf)
    End If
    For i = 1 To CptInterf
        'recupere l'ID
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_INTERFCANAL)
        If IsNull(VntTempo) Then
            TabInterf(i).usIdType = 0
        Else
            TabInterf(i).usIdType = CLng(VntTempo)
        End If
        'recupere le mnemo
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_INTERFCANAL)
        If IsNull(VntTempo) Then
            TabInterf(i).szType = CHAINE_VIDE
        Else
            TabInterf(i).szType = CStr(VntTempo)
        End If
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
    Next i
    
    'Charger la combo carte
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_CARTES)
    CptCartes = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (CptCartes > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        CptCartes = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        ReDim TabCartes(CptCartes)
    End If
    For i = 1 To CptCartes
        'recupere l'ID
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_CARTES)
        If IsNull(VntTempo) Then
            TabCartes(i).usIdType = 0
        Else
            TabCartes(i).usIdType = CLng(VntTempo)
        End If
        'recupere le mnemo
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_CARTES)
        If IsNull(VntTempo) Then
            TabCartes(i).szType = CHAINE_VIDE
        Else
            TabCartes(i).szType = CStr(VntTempo)
        End If
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
    Next i
    
    'Charger la combo param canal
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_PARAMCANAL)
    CptParam = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (CptParam > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        CptParam = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        ReDim TabParam(CptParam)
    End If
    For i = 1 To CptParam
        'recupere l'ID
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_PARAMCANAL)
        If IsNull(VntTempo) Then
            TabParam(i).usIdType = 0
        Else
            TabParam(i).usIdType = CLng(VntTempo)
        End If
        'recupere le mnemo
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_PARAMCANAL)
        If IsNull(VntTempo) Then
            TabParam(i).szType = CHAINE_VIDE
        Else
            TabParam(i).szType = CStr(VntTempo)
        End If
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
    Next i
    
    'Charger la combo IE
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_INTERFEQ)
    CptIE = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (CptIE > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        CptIE = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        ReDim TabIE(CptIE)
    End If
    For i = 1 To CptIE
        'recupere l'ID
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_INTERFEQ)
        If IsNull(VntTempo) Then
            TabIE(i).usIdType = 0
        Else
            TabIE(i).usIdType = CLng(VntTempo)
        End If
        'recupere le mnemo
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_INTERFEQ)
        If IsNull(VntTempo) Then
            TabIE(i).szType = CHAINE_VIDE
        Else
            TabIE(i).szType = CStr(VntTempo)
        End If
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
    Next i
    
    'clear des entetes de colonnes
    lvListView.ListItems.Clear
    
    'ouvrir la table canal
    Texte = "SELECT * FROM " & TABLE_CANAL _
            & " WHERE " & COL_IDINTERFCANAL_CANAL & " = " & G_TabProjets(G_IndProjetSelect).lIDInterfCanal
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        For i = 1 To cpt
            iSubItem = 0
            
            'Mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_CANAL)
            If IsNull(VntTempo) Then
                Set itmadd = lvListView.ListItems.Add(Text:=CHAINE_VIDE)
            Else
                Set itmadd = lvListView.ListItems.Add(Text:=CStr(VntTempo))
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Description
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_CANAL)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Adresse
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_CANAL)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'arguments
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARG_CANAL)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'carte
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDCARTE_CANAL)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                For Y = 0 To CptCartes
                    If (TabCartes(Y).usIdType = CLng(VntTempo)) Then
                        itmadd.SubItems(iSubItem) = TabCartes(Y).szType
                    End If
                Next Y
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'param canal
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDPARAMCANAL_CANAL)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                For Y = 0 To CptParam
                    If (TabParam(Y).usIdType = CLng(VntTempo)) Then
                        itmadd.SubItems(iSubItem) = TabParam(Y).szType
                    End If
                Next Y
            End If
            iSubItem = IncrementInteger(iSubItem)

            'param public
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_CANAL)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'traces
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ECRAN_CANAL)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(CLng(5058))
                Else
                    itmadd.SubItems(iSubItem) = DllLoadResString(CLng(5059))
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Evt
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_CANAL)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'SNMP
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_CANAL)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5512)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'OPC
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_CANAL)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5513)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'DDE
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_CANAL)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5514)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Arch
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_CANAL)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5515)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'appel entrant 1
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDIE1_CANAL)
            If IsNull(VntTempo) Then
                usIDInterfEq = 0
            Else
                usIDInterfEq = CLng(VntTempo)
            End If
            
            If usIDInterfEq > 0 Then
                For Y = 1 To CptIE
                    If (TabIE(Y).usIdType = usIDInterfEq) Then
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMIE1_CANAL)
                        If IsNull(VntTempo) Then
                            szParam = CHAINE_VIDE
                        Else
                            szParam = CStr(VntTempo)
                        End If

                        If szParam = CHAINE_VIDE Then
                            itmadd.SubItems(iSubItem) = TabIE(Y).szType
                        Else
                            itmadd.SubItems(iSubItem) = TabIE(Y).szType & CHAINE_ESPACE & CH_SLASH & CHAINE_ESPACE & szParam
                        End If
                        
                        Exit For
                    End If
                Next Y
            Else
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'appel entrant 2
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDIE2_CANAL)
            If IsNull(VntTempo) Then
                usIDInterfEq = 0
            Else
                usIDInterfEq = CLng(VntTempo)
            End If
            
            If usIDInterfEq > 0 Then
                For Y = 1 To CptIE
                    If (TabIE(Y).usIdType = usIDInterfEq) Then
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMIE2_CANAL)
                        If IsNull(VntTempo) Then
                            szParam = CHAINE_VIDE
                        Else
                            szParam = CStr(VntTempo)
                        End If

                        If szParam = CHAINE_VIDE Then
                            itmadd.SubItems(iSubItem) = TabIE(Y).szType
                        Else
                            itmadd.SubItems(iSubItem) = TabIE(Y).szType & CHAINE_ESPACE & CH_SLASH & CHAINE_ESPACE & szParam
                        End If
                        
                        Exit For
                    End If
                Next Y
            Else
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'appel entrant 3
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDIE3_CANAL)
            If IsNull(VntTempo) Then
                usIDInterfEq = 0
            Else
                usIDInterfEq = CLng(VntTempo)
            End If
            
            If usIDInterfEq > 0 Then
                For Y = 1 To CptIE
                    If (TabIE(Y).usIdType = usIDInterfEq) Then
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMIE3_CANAL)
                        If IsNull(VntTempo) Then
                            szParam = CHAINE_VIDE
                        Else
                            szParam = CStr(VntTempo)
                        End If

                        If szParam = CHAINE_VIDE Then
                            itmadd.SubItems(iSubItem) = TabIE(Y).szType
                        Else
                            itmadd.SubItems(iSubItem) = TabIE(Y).szType & CHAINE_ESPACE & CH_SLASH & CHAINE_ESPACE & szParam
                        End If
                        
                        Exit For
                    End If
                Next Y
            Else
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'appel entrant 4
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDIE4_CANAL)
            If IsNull(VntTempo) Then
                usIDInterfEq = 0
            Else
                usIDInterfEq = CLng(VntTempo)
            End If
            
            If usIDInterfEq > 0 Then
                For Y = 1 To CptIE
                    If (TabIE(Y).usIdType = usIDInterfEq) Then
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMIE4_CANAL)
                        If IsNull(VntTempo) Then
                            szParam = CHAINE_VIDE
                        Else
                            szParam = CStr(VntTempo)
                        End If

                        If szParam = CHAINE_VIDE Then
                            itmadd.SubItems(iSubItem) = TabIE(Y).szType
                        Else
                            itmadd.SubItems(iSubItem) = TabIE(Y).szType & CHAINE_ESPACE & CH_SLASH & CHAINE_ESPACE & szParam
                        End If
                        
                        Exit For
                    End If
                Next Y
            Else
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'appel entrant 5
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDIE5_CANAL)
            If IsNull(VntTempo) Then
                usIDInterfEq = 0
            Else
                usIDInterfEq = CLng(VntTempo)
            End If
            
            If usIDInterfEq > 0 Then
                For Y = 1 To CptIE
                    If (TabIE(Y).usIdType = usIDInterfEq) Then
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMIE5_CANAL)
                        If IsNull(VntTempo) Then
                            szParam = CHAINE_VIDE
                        Else
                            szParam = CStr(VntTempo)
                        End If

                        If szParam = CHAINE_VIDE Then
                            itmadd.SubItems(iSubItem) = TabIE(Y).szType
                        Else
                            itmadd.SubItems(iSubItem) = TabIE(Y).szType & CHAINE_ESPACE & CH_SLASH & CHAINE_ESPACE & szParam
                        End If
                        
                        Exit For
                    End If
                Next Y
            Else
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'appel entrant 6
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDIE6_CANAL)
            If IsNull(VntTempo) Then
                usIDInterfEq = 0
            Else
                usIDInterfEq = CLng(VntTempo)
            End If
            
            If usIDInterfEq > 0 Then
                For Y = 1 To CptIE
                    If (TabIE(Y).usIdType = usIDInterfEq) Then
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMIE6_CANAL)
                        If IsNull(VntTempo) Then
                            szParam = CHAINE_VIDE
                        Else
                            szParam = CStr(VntTempo)
                        End If

                        If szParam = CHAINE_VIDE Then
                            itmadd.SubItems(iSubItem) = TabIE(Y).szType
                        Else
                            itmadd.SubItems(iSubItem) = TabIE(Y).szType & CHAINE_ESPACE & CH_SLASH & CHAINE_ESPACE & szParam
                        End If
                        
                        Exit For
                    End If
                Next Y
            Else
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'appel entrant 7
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDIE7_CANAL)
            If IsNull(VntTempo) Then
                usIDInterfEq = 0
            Else
                usIDInterfEq = CLng(VntTempo)
            End If
            
            If usIDInterfEq > 0 Then
                For Y = 1 To CptIE
                    If (TabIE(Y).usIdType = usIDInterfEq) Then
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMIE7_CANAL)
                        If IsNull(VntTempo) Then
                            szParam = CHAINE_VIDE
                        Else
                            szParam = CStr(VntTempo)
                        End If

                        If szParam = CHAINE_VIDE Then
                            itmadd.SubItems(iSubItem) = TabIE(Y).szType
                        Else
                            itmadd.SubItems(iSubItem) = TabIE(Y).szType & CHAINE_ESPACE & CH_SLASH & CHAINE_ESPACE & szParam
                        End If
                        
                        Exit For
                    End If
                Next Y
            Else
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'appel entrant 8
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDIE8_CANAL)
            If IsNull(VntTempo) Then
                usIDInterfEq = 0
            Else
                usIDInterfEq = CLng(VntTempo)
            End If
            
            If usIDInterfEq > 0 Then
                For Y = 1 To CptIE
                    If (TabIE(Y).usIdType = usIDInterfEq) Then
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMIE8_CANAL)
                        If IsNull(VntTempo) Then
                            szParam = CHAINE_VIDE
                        Else
                            szParam = CStr(VntTempo)
                        End If

                        If szParam = CHAINE_VIDE Then
                            itmadd.SubItems(iSubItem) = TabIE(Y).szType
                        Else
                            itmadd.SubItems(iSubItem) = TabIE(Y).szType & CHAINE_ESPACE & CH_SLASH & CHAINE_ESPACE & szParam
                        End If
                        
                        Exit For
                    End If
                Next Y
            Else
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
        
    End If
    fMainForm.sbStatusBar.Panels(1).Text = DllLoadResString(CLng(5092)) & CHAINE_ESPACE & cpt
    
End Sub

Sub InitListeBloc()
Dim iIndex As Integer

    'clear des entetes de colonnes
    ClearListe
    
    iIndex = 0
    
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5006))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5007))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5008))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5524) 'Param
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5525) 'Période
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5085))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5516) 'Evts
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5512) 'SNMP
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5513) 'OPC
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5514) 'DDE
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5515) 'Archives
    
    For iIndex = 1 To MAX_COL_TAB_PROJECT
        Me.lvListView.ColumnHeaders.Item(iIndex).Width = G_TabProjets(G_IndProjetSelect).sColumnProject(G_TabProjets(G_IndProjetSelect).TypeNoeud).iSize(iIndex)
    Next iIndex
    
End Sub

Sub MajListeBloc()
Dim Texte As String
Dim itmadd As ListItem
Dim VntTempo As Variant
Dim cpt As Integer
Dim usIOType As Integer
Dim i As Integer
Dim iSubItem As Integer
    
    'clear des entetes de colonnes
    lvListView.ListItems.Clear
    'ouvrir la table des blocs
    Texte = "SELECT * FROM " & TABLE_BLOCS _
            & " WHERE " & COL_IDEQ_BLOCS & " = " & G_TabProjets(G_IndProjetSelect).lIDEq
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        For i = 1 To cpt
            iSubItem = 0
            
            'Mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_BLOCS)
            If IsNull(VntTempo) Then
                Set itmadd = lvListView.ListItems.Add(Text:=CHAINE_VIDE)
            Else
                Set itmadd = lvListView.ListItems.Add(Text:=CStr(VntTempo))
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Description
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_BLOCS)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Adresse
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_BLOCS)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Param
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_BLOCS)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'periode
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PERIODE_BLOCS)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'type IO
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IOTYPE_BLOCS)
            If IsNull(VntTempo) Then
                usIOType = TYPE_ES
            Else
                usIOType = CStr(VntTempo)
            End If
            'suivant la valeur du type IO
            Select Case usIOType
                Case TYPE_E
                    itmadd.SubItems(iSubItem) = DllLoadResString(CLng(5081))
                Case TYPE_S
                    itmadd.SubItems(iSubItem) = DllLoadResString(CLng(5082))
                Case TYPE_ES
                    itmadd.SubItems(iSubItem) = DllLoadResString(CLng(5083))
            End Select
            iSubItem = IncrementInteger(iSubItem)
            
            'Evt
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_BLOCS)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'SNMP
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_BLOCS)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5512)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'OPC
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_BLOCS)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5513)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'DDE
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_BLOCS)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5514)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Arch
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_BLOCS)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5515)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
        
    End If
    fMainForm.sbStatusBar.Panels(1).Text = DllLoadResString(CLng(5092)) & CHAINE_ESPACE & cpt
    
End Sub

Sub InitListeDonnees()
Dim iIndex As Integer

    'clear des entetes de colonnes
    ClearListe
    
    iIndex = 0
    
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5006))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5007))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5008))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5524) 'Param
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5084))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5093))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5092))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5525) 'Période
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5582))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5583))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5521) 'Delta
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5516) 'Evts
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5512) 'SNMP
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5513) 'OPC
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5514) 'DDE
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5515) 'Archives
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5517) 'Demarrage
    
    For iIndex = 1 To MAX_COL_TAB_PROJECT
        Me.lvListView.ColumnHeaders.Item(iIndex).Width = G_TabProjets(G_IndProjetSelect).sColumnProject(G_TabProjets(G_IndProjetSelect).TypeNoeud).iSize(iIndex)
    Next iIndex
    
End Sub

Sub MajListeDonnees()
Dim Texte As String
Dim CptFormat As Long
Dim TabFormat() As TableType
Dim Cptbloc As Long
Dim TabBloc() As TableType
Dim usIDBloc As Long
Dim usIDFormat As Long
Dim itmadd As ListItem
Dim VntTempo As Variant
Dim cpt As Integer
Dim i As Integer
Dim Y As Long
Dim iSubItem As Integer
Dim rs As Recordset

    'clear des entetes de colonnes
    lvListView.ListItems.Clear

    'renseigner les formats de données
    'Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    'G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_TYPEDONNEES)
    'CptFormat = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    Set rs = G_DbDevioStudio.OpenRecordset(TDB_TYPEDATA)
    CptFormat = rs.RecordCount
    
    If (CptFormat > 0) Then
        'G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        'CptFormat = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        'G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        rs.MoveLast
        CptFormat = rs.RecordCount
        rs.MoveFirst
        ReDim TabFormat(CptFormat)
    End If
    
    For i = 1 To CptFormat
        'recupere l'id du type
        'VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_TYPEDONNEES)
        VntTempo = rs(COL_TYPEDATA_ID)
        If IsNull(VntTempo) Then
            TabFormat(i).usIdType = 0
        Else
            TabFormat(i).usIdType = CLng(VntTempo)
        End If
        'recupere le type
        'VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_TYPEDONNEES)
        VntTempo = rs(COL_TYPEDATA_NAME)
        If IsNull(VntTempo) Then
            TabFormat(i).szType = CHAINE_VIDE
        Else
            TabFormat(i).szType = CStr(VntTempo)
        End If
        'G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        rs.MoveNext
    Next i
    
    'renseigner les blocs
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_BLOCS)
    Cptbloc = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (Cptbloc > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        Cptbloc = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        ReDim TabBloc(Cptbloc)
    End If
    For i = 1 To Cptbloc
        'recupere l'id du type
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_BLOCS)
        If IsNull(VntTempo) Then
            TabBloc(i).usIdType = 0
        Else
            TabBloc(i).usIdType = CLng(VntTempo)
        End If
        'recupere le type
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_BLOCS)
        If IsNull(VntTempo) Then
            TabBloc(i).szType = CHAINE_VIDE
        Else
            TabBloc(i).szType = CStr(VntTempo)
        End If
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
    Next i

    'ouvrir la table des donnees de l'eq select et du type (entree,sortie..)
    Texte = "SELECT * " & " FROM " & TABLE_DONNEES _
            & " WHERE " & COL_IDEQ_DONNEES & " = " & G_TabProjets(G_IndProjetSelect).lIDEq & " AND " _
            & COL_IOTYPE_DONNEES & " = " & G_TabProjets(G_IndProjetSelect).usTypeIO
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        For i = 1 To cpt
            iSubItem = 0
            
            'Mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_DONNEES)
            If IsNull(VntTempo) Then
                Set itmadd = lvListView.ListItems.Add(Text:=CHAINE_VIDE)
            Else
                Set itmadd = lvListView.ListItems.Add(Text:=CStr(VntTempo))
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Description
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_DONNEES)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Adresse
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_DONNEES)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'param
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_DONNEES)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'bloc
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDBLOC_DONNEES)
            If IsNull(VntTempo) Then
                usIDBloc = 0
            Else
                usIDBloc = CLng(VntTempo)
            End If
            
            If (usIDBloc > 0) Then
                For Y = 1 To Cptbloc
                    If (TabBloc(Y).usIdType = usIDBloc) Then
                        itmadd.SubItems(iSubItem) = TabBloc(Y).szType
                        Exit For
                    End If
                Next Y
            Else
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'format
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_DONNEES)
            If IsNull(VntTempo) Then
                usIDFormat = 0
            Else
                usIDFormat = CLng(VntTempo)
            End If
            
            If (usIDFormat > 0) Then
                'si type string
                If (usIDFormat = DEVIO_DATA_STRING) Then
                    itmadd.SubItems(iSubItem) = FORMAT_STRING
                Else
                    For Y = 1 To CptFormat
                        If (TabFormat(Y).usIdType = usIDFormat) Then
                            itmadd.SubItems(iSubItem) = TabFormat(Y).szType
                            Exit For
                        End If
                    Next Y
                End If
            Else
                itmadd.SubItems(4) = CHAINE_VIDE
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'nbelt
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_NBELT_DONNEES)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'periode
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PERIODE_DONNEES)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'equations
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EQ_INPUT_DONNEES)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EQ_OUTPUT_DONNEES)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Delta
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DELTA_DONNEES)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Evt
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_DONNEES)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'SNMP
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_DONNEES)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5512)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'OPC
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_DONNEES)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5513)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'DDE
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_DONNEES)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5514)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Arch
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_DONNEES)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5515)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Demarrage
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEM_DONNEES)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                Select Case VntTempo
                Case 0
                    'chaud
                    itmadd.SubItems(iSubItem) = DllLoadResString(5518)
                Case 1
                    'froid
                    itmadd.SubItems(iSubItem) = DllLoadResString(5519)
                Case 2
                    'valeur initiale
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEMVALINIT_DONNEES)
                    If IsNull(VntTempo) Then
                        itmadd.SubItems(iSubItem) = DllLoadResString(5520)
                    Else
                        itmadd.SubItems(iSubItem) = DllLoadResString(5520) & CStr(VntTempo)
                    End If
                    
                Case Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End Select
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
        
    End If
    fMainForm.sbStatusBar.Panels(1).Text = DllLoadResString(CLng(5092)) & CHAINE_ESPACE & cpt

End Sub

Sub InitListeHisto()
Dim iIndex As Integer

    'clear des entetes de colonnes
    ClearListe
    
    iIndex = 0
    
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5006))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5007))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5008))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5524) 'Param
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5095))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5525) 'Période
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5516) 'Evts
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5512) 'SNMP
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5513) 'OPC
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5514) 'DDE
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5515) 'Archives
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5517) 'Demarrage
    
    For iIndex = 1 To MAX_COL_TAB_PROJECT
        Me.lvListView.ColumnHeaders.Item(iIndex).Width = G_TabProjets(G_IndProjetSelect).sColumnProject(G_TabProjets(G_IndProjetSelect).TypeNoeud).iSize(iIndex)
    Next iIndex
    
End Sub

Sub MajListeHisto()
Dim Texte As String
Dim itmadd As ListItem
Dim VntTempo As Variant
Dim cpt As Integer
Dim i As Integer
Dim iSubItem As Integer

    'clear des colonnes
    lvListView.ListItems.Clear

    'ouvrir la table des histo de l'eq select
    Texte = "SELECT * " & " FROM " & TABLE_HISTO _
            & " WHERE " & COL_IDEQ_HISTO & " = " & G_TabProjets(G_IndProjetSelect).lIDEq
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        For i = 1 To cpt
            iSubItem = 0
            
            'Mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_HISTO)
            If IsNull(VntTempo) Then
                Set itmadd = lvListView.ListItems.Add(Text:=CHAINE_VIDE)
            Else
                Set itmadd = lvListView.ListItems.Add(Text:=CStr(VntTempo))
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Description
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_HISTO)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Adresse
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_HISTO)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Param
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_HISTO)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'rep de stock
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DIRFICHIER_HISTO)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'periode
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PERIODE_HISTO)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Evt
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_HISTO)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'SNMP
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_HISTO)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5512)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'OPC
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_HISTO)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5513)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'DDE
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_HISTO)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5514)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Arch
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_HISTO)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5515)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Demarrage
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEM_HISTO)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                Select Case VntTempo
                Case 0
                    'chaud
                    itmadd.SubItems(iSubItem) = DllLoadResString(5518)
                Case 1
                    'froid
                    itmadd.SubItems(iSubItem) = DllLoadResString(5519)
                Case 2
                    'valeur initiale
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEMVALINIT_HISTO)
                    If IsNull(VntTempo) Then
                        itmadd.SubItems(iSubItem) = DllLoadResString(5520)
                    Else
                        itmadd.SubItems(iSubItem) = DllLoadResString(5520) & CStr(VntTempo)
                    End If
                    
                Case Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End Select
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
        
    End If
    fMainForm.sbStatusBar.Panels(1).Text = DllLoadResString(CLng(5092)) & CHAINE_ESPACE & cpt

End Sub

Sub InitListeFichier()
Dim iIndex As Integer

    'clear des entetes de colonnes
    ClearListe
    
    iIndex = 0
    
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5006))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5007))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5008))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5524) 'Param
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5526) 'rep S
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5527) 'rep D
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5084) 'bloc
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5525) 'Période
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5085))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5516) 'Evts
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5512) 'SNMP
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5513) 'OPC
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5514) 'DDE
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5515) 'Archives
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5517) 'Demarrage
    
    For iIndex = 1 To MAX_COL_TAB_PROJECT
        Me.lvListView.ColumnHeaders.Item(iIndex).Width = G_TabProjets(G_IndProjetSelect).sColumnProject(G_TabProjets(G_IndProjetSelect).TypeNoeud).iSize(iIndex)
    Next iIndex
    
End Sub

Sub MajListeFichier()
Dim Texte As String
Dim Cptbloc As Long
Dim TabBloc() As TableType
Dim usIDBloc As Long
Dim itmadd As ListItem
Dim VntTempo As Variant
Dim cpt As Integer
Dim i As Integer
Dim usIOType As Integer
Dim iSubItem As Integer
Dim Y As Long

    'clear des entetes de colonnes
    lvListView.ListItems.Clear
    
    'renseigner les blocs
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_BLOCS)
    Cptbloc = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (Cptbloc > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        Cptbloc = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        ReDim TabBloc(Cptbloc)
    End If
    For i = 1 To Cptbloc
        'recupere l'id du type
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_BLOCS)
        If IsNull(VntTempo) Then
            TabBloc(i).usIdType = 0
        Else
            TabBloc(i).usIdType = CLng(VntTempo)
        End If
        'recupere le type
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_BLOCS)
        If IsNull(VntTempo) Then
            TabBloc(i).szType = CHAINE_VIDE
        Else
            TabBloc(i).szType = CStr(VntTempo)
        End If
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
    Next i
    
    'ouvrir la table des fichiers
    Texte = "SELECT * FROM " & TABLE_FICHIERS _
            & " WHERE " & COL_IDEQ_FICHIERS & " = " & G_TabProjets(G_IndProjetSelect).lIDEq
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        For i = 1 To cpt
            iSubItem = 0
            
            'Mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_FICHIERS)
            If IsNull(VntTempo) Then
                Set itmadd = lvListView.ListItems.Add(Text:=CHAINE_VIDE)
            Else
                Set itmadd = lvListView.ListItems.Add(Text:=CStr(VntTempo))
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Description
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_FICHIERS)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Adresse
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_FICHIERS)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Param
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_FICHIERS)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'rep S
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DIRSOURCE_FICHIERS)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'rep D
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DIRDESTI_FICHIERS)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'bloc
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDBLOC_FICHIERS)
            If IsNull(VntTempo) Then
                usIDBloc = 0
            Else
                usIDBloc = CLng(VntTempo)
            End If
            
            If (usIDBloc > 0) Then
                For Y = 1 To Cptbloc
                    If (TabBloc(Y).usIdType = usIDBloc) Then
                        itmadd.SubItems(iSubItem) = TabBloc(Y).szType
                        Exit For
                    End If
                Next Y
            Else
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'periode
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PERIODE_FICHIERS)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'type IO
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IOTYPE_FICHIERS)
            If IsNull(VntTempo) Then
                usIOType = TYPE_ES
            Else
                usIOType = CStr(VntTempo)
            End If
            'suivant la valeur du type IO
            Select Case usIOType
                Case TYPE_E
                    itmadd.SubItems(iSubItem) = DllLoadResString(CLng(5081))
                Case TYPE_S
                    itmadd.SubItems(iSubItem) = DllLoadResString(CLng(5082))
                Case TYPE_ES
                    itmadd.SubItems(iSubItem) = DllLoadResString(CLng(5083))
            End Select
            iSubItem = IncrementInteger(iSubItem)
            
            'Evt
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_FICHIERS)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'SNMP
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_FICHIERS)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5512)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'OPC
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_FICHIERS)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5513)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'DDE
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_FICHIERS)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5514)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Arch
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_FICHIERS)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5515)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Demarrage
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEM_FICHIERS)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                Select Case VntTempo
                Case 0
                    'chaud
                    itmadd.SubItems(iSubItem) = DllLoadResString(5518)
                Case 1
                    'froid
                    itmadd.SubItems(iSubItem) = DllLoadResString(5519)
                Case 2
                    'valeur initiale
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEMVALINIT_FICHIERS)
                    If IsNull(VntTempo) Then
                        itmadd.SubItems(iSubItem) = DllLoadResString(5520)
                    Else
                        itmadd.SubItems(iSubItem) = DllLoadResString(5520) & CStr(VntTempo)
                    End If
                    
                Case Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End Select
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
        
    End If
    fMainForm.sbStatusBar.Panels(1).Text = DllLoadResString(CLng(5092)) & CHAINE_ESPACE & cpt

End Sub

Sub InitListeDatation()
Dim iIndex As Integer

    'clear des entetes de colonnes
    ClearListe
    
    iIndex = 0
    
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5006))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5007))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5245))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5246))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5247))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5248))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5249))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5250))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5251))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5252))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5524) 'Param
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5084) 'bloc
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5525) 'Période
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5085))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5516) 'Evts
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5512) 'SNMP
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5513) 'OPC
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5514) 'DDE
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5515) 'Archives
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5517) 'Demarrage
    
    For iIndex = 1 To MAX_COL_TAB_PROJECT
        Me.lvListView.ColumnHeaders.Item(iIndex).Width = G_TabProjets(G_IndProjetSelect).sColumnProject(G_TabProjets(G_IndProjetSelect).TypeNoeud).iSize(iIndex)
    Next iIndex
    
End Sub

Sub MajListeDatation()
Dim Texte As String
Dim Cptbloc As Long
Dim TabBloc() As TableType
Dim usIDBloc As Long
Dim itmadd As ListItem
Dim VntTempo As Variant
Dim cpt As Integer
Dim i As Integer
Dim usIOType As Integer
Dim iSubItem As Integer
Dim Y As Long

    'clear des entetes de colonnes
    lvListView.ListItems.Clear
    
    'renseigner les blocs
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_BLOCS)
    Cptbloc = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (Cptbloc > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        Cptbloc = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        ReDim TabBloc(Cptbloc)
    End If
    For i = 1 To Cptbloc
        'recupere l'id du type
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_BLOCS)
        If IsNull(VntTempo) Then
            TabBloc(i).usIdType = 0
        Else
            TabBloc(i).usIdType = CLng(VntTempo)
        End If
        'recupere le type
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_BLOCS)
        If IsNull(VntTempo) Then
            TabBloc(i).szType = CHAINE_VIDE
        Else
            TabBloc(i).szType = CStr(VntTempo)
        End If
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
    Next i
    
    'ouvrir la table
    Texte = "SELECT * FROM " & TABLE_DATATION _
            & " WHERE " & COL_IDEQ_DATATION & " = " & G_TabProjets(G_IndProjetSelect).lIDEq
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        For i = 1 To cpt
            iSubItem = 0
            
            'Mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_DATATION)
            If IsNull(VntTempo) Then
                Set itmadd = lvListView.ListItems.Add(Text:=CHAINE_VIDE)
            Else
                Set itmadd = lvListView.ListItems.Add(Text:=CStr(VntTempo))
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Description
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_DATATION)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Adresse jour
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRJOUR_DATATION)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Adresse mois
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRMOIS_DATATION)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Adresse annee
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRANNEE_DATATION)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Adresse heure
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRHEURE_DATATION)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Adresse minute
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRMINUTE_DATATION)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Adresse seconde
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRSECONDE_DATATION)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Adresse num jour
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRNUMJOUR_DATATION)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Adresse num semaine
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRNUMSEMAINE_DATATION)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Param
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_DATATION)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'bloc
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDBLOC_DATATION)
            If IsNull(VntTempo) Then
                usIDBloc = 0
            Else
                usIDBloc = CLng(VntTempo)
            End If
            
            If (usIDBloc > 0) Then
                For Y = 1 To Cptbloc
                    If (TabBloc(Y).usIdType = usIDBloc) Then
                        itmadd.SubItems(iSubItem) = TabBloc(Y).szType
                        Exit For
                    End If
                Next Y
            Else
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'periode
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PERIODE_DATATION)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'type IO
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IOTYPE_DATATION)
            If IsNull(VntTempo) Then
                usIOType = TYPE_ES
            Else
                usIOType = CStr(VntTempo)
            End If
            'suivant la valeur du type IO
            Select Case usIOType
                Case TYPE_E
                    itmadd.SubItems(iSubItem) = DllLoadResString(CLng(5081))
                Case TYPE_S
                    itmadd.SubItems(iSubItem) = DllLoadResString(CLng(5082))
                Case TYPE_ES
                    itmadd.SubItems(iSubItem) = DllLoadResString(CLng(5083))
            End Select
            iSubItem = IncrementInteger(iSubItem)
            
            'Evt
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_DATATION)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'SNMP
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_DATATION)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5512)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'OPC
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_DATATION)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5513)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'DDE
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_DATATION)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5514)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Arch
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_DATATION)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5515)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Demarrage
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEM_DATATION)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                Select Case VntTempo
                Case 0
                    'chaud
                    itmadd.SubItems(iSubItem) = DllLoadResString(5518)
                Case 1
                    'froid
                    itmadd.SubItems(iSubItem) = DllLoadResString(5519)
                Case 2
                    'valeur initiale
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEMVALINIT_DATATION)
                    If IsNull(VntTempo) Then
                        itmadd.SubItems(iSubItem) = DllLoadResString(5520)
                    Else
                        itmadd.SubItems(iSubItem) = DllLoadResString(5520) & CStr(VntTempo)
                    End If
                    
                Case Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End Select
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
        
    End If
    fMainForm.sbStatusBar.Panels(1).Text = DllLoadResString(CLng(5092)) & CHAINE_ESPACE & cpt

End Sub

Sub InitListeVarLog()
Dim iIndex As Integer

    'clear des entetes de colonnes
    ClearListe
    
    iIndex = 0
    
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5006))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5007))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5099))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5516) 'Evts
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5512) 'SNMP
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5513) 'OPC
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5514) 'DDE
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5515) 'Archives
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5517) 'Demarrage
    
    
    For iIndex = 1 To MAX_COL_TAB_PROJECT
        Me.lvListView.ColumnHeaders.Item(iIndex).Width = G_TabProjets(G_IndProjetSelect).sColumnProject(G_TabProjets(G_IndProjetSelect).TypeNoeud).iSize(iIndex)
    Next iIndex
    
End Sub

Sub MajListeVarLog()
Dim itmadd As ListItem
Dim VntTempo As Variant
Dim cpt As Integer
Dim i As Integer
Dim iSubItem As Integer
Dim Texte As String
    'clear des entetes de colonnes
    lvListView.ListItems.Clear
    'ouvrir la table des VAR LOG
    Texte = "SELECT * FROM " & TABLE_VARLOG & " WHERE " & COL_IDEQ_VARLOG _
            & " = " & G_TabProjets(G_IndProjetSelect).lIDEq
    
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        For i = 1 To cpt
            iSubItem = 0
            
            'Mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_VARLOG)
            If IsNull(VntTempo) Then
                Set itmadd = lvListView.ListItems.Add(Text:=CHAINE_VIDE)
            Else
                Set itmadd = lvListView.ListItems.Add(Text:=CStr(VntTempo))
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Description
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_VARLOG)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'equation
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EQUATION_VARLOG)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Evt
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_VARLOG)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'SNMP
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_VARLOG)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5512)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'OPC
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_VARLOG)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5513)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'DDE
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_VARLOG)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5514)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Arch
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_VARLOG)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5515)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Demarrage
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEM_VARLOG)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                Select Case VntTempo
                Case 0
                    'chaud
                    itmadd.SubItems(iSubItem) = DllLoadResString(5518)
                Case 1
                    'froid
                    itmadd.SubItems(iSubItem) = DllLoadResString(5519)
                Case 2
                    'valeur initiale
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEMVALINIT_VARLOG)
                    If IsNull(VntTempo) Then
                        itmadd.SubItems(iSubItem) = DllLoadResString(5520)
                    Else
                        itmadd.SubItems(iSubItem) = DllLoadResString(5520) & CStr(VntTempo)
                    End If
                    
                Case Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End Select
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
        
    End If
    fMainForm.sbStatusBar.Panels(1).Text = DllLoadResString(CLng(5092)) & CHAINE_ESPACE & cpt

End Sub

Sub InitListeVarAlarm()
Dim iIndex As Integer

    'clear des entetes de colonnes
    ClearListe
    
    iIndex = 0
    
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5006))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5007))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5099))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5516) 'Evts
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5512) 'SNMP
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5513) 'OPC
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5514) 'DDE
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5515) 'Archives
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5517) 'Demarrage
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5813)
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5814)
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5815)
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5816)
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5817)

    
    
    For iIndex = 1 To MAX_COL_TAB_PROJECT
        Me.lvListView.ColumnHeaders.Item(iIndex).Width = G_TabProjets(G_IndProjetSelect).sColumnProject(G_TabProjets(G_IndProjetSelect).TypeNoeud).iSize(iIndex)
    Next iIndex
    
End Sub

Sub MajListeVarAlarm()
Dim itmadd As ListItem
Dim VntTempo As Variant
Dim cpt As Integer
Dim i As Integer
Dim iSubItem As Integer
Dim Texte As String
Dim iState As Integer, iAck As Integer, iEnd As Integer
Dim szAlarm As String, szAck As String, szEnd As String

    'clear des entetes de colonnes
    lvListView.ListItems.Clear
    'ouvrir la table des VAR alarm
    Texte = "SELECT * FROM " & TABLE_VARALARM & " WHERE " & COL_IDEQ_VARALARM _
            & " = " & G_TabProjets(G_IndProjetSelect).lIDEq
    
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        For i = 1 To cpt
            iSubItem = 0
            
            'Mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_VARALARM)
            If IsNull(VntTempo) Then
                Set itmadd = lvListView.ListItems.Add(Text:=CHAINE_VIDE)
            Else
                Set itmadd = lvListView.ListItems.Add(Text:=CStr(VntTempo))
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Description
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_VARALARM)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'equation
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EQUATION_VARALARM)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Evt
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_VARALARM)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'SNMP
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_VARALARM)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5512)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'OPC
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_VARALARM)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5513)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'DDE
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_VARALARM)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5514)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Arch
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_VARALARM)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5515)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Demarrage
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEM_VARALARM)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                Select Case VntTempo
                Case 0
                    'chaud
                    itmadd.SubItems(iSubItem) = DllLoadResString(5518)
                Case 1
                    'froid
                    itmadd.SubItems(iSubItem) = DllLoadResString(5519)
                Case 2
                    'valeur initiale
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEMVALINIT_VARALARM)
                    If IsNull(VntTempo) Then
                        itmadd.SubItems(iSubItem) = DllLoadResString(5520)
                    Else
                        itmadd.SubItems(iSubItem) = DllLoadResString(5520) & CStr(VntTempo)
                    End If
                    
                Case Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End Select
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Condition, Ack, FI
            iState = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ONSTATE_VARALARM)
            iAck = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ACK_VARALARM)
            iEnd = G_TabProjets(G_IndProjetSelect).RstProjet(COL_END_VARALARM)
            If iState = 0 Or iState = 1 Then
                szAlarm = DllLoadResString(5810) & iState
            ElseIf (G_TabProjets(G_IndProjetSelect).RstProjet(COL_PULSEFRONT_VARALARM) <> False _
            Or G_TabProjets(G_IndProjetSelect).RstProjet(COL_PULSEBACK_VARALARM) <> False) Then
                If (G_TabProjets(G_IndProjetSelect).RstProjet(COL_PULSEFRONT_VARALARM) = True _
                And G_TabProjets(G_IndProjetSelect).RstProjet(COL_PULSEBACK_VARALARM) = True) Then
                    szAlarm = DllLoadResString(5811)
                ElseIf (G_TabProjets(G_IndProjetSelect).RstProjet(COL_PULSEFRONT_VARALARM) = True _
                And G_TabProjets(G_IndProjetSelect).RstProjet(COL_PULSEBACK_VARALARM) = False) Then
                    szAlarm = DllLoadResString(5812) & DllLoadResString(5787)
                ElseIf (G_TabProjets(G_IndProjetSelect).RstProjet(COL_PULSEFRONT_VARALARM) = False _
                And G_TabProjets(G_IndProjetSelect).RstProjet(COL_PULSEBACK_VARALARM) = True) Then
                    szAlarm = DllLoadResString(5812) & DllLoadResString(5788)
                End If
            End If
            
            Select Case iAck
            Case 0
                szAck = DllLoadResString(5808)
            Case 1
                szAck = DllLoadResString(5809)
            Case Else
                szAck = ""
            End Select
            
            Select Case iEnd
            Case 0
                szEnd = DllLoadResString(5808)
            Case 1
                szEnd = DllLoadResString(5809)
            Case Else
                szEnd = ""
            End Select
            
            itmadd.SubItems(iSubItem) = szAlarm
            iSubItem = IncrementInteger(iSubItem)
            itmadd.SubItems(iSubItem) = szAck
            iSubItem = IncrementInteger(iSubItem)
            itmadd.SubItems(iSubItem) = szEnd
            iSubItem = IncrementInteger(iSubItem)
            
            'retards
            itmadd.SubItems(iSubItem) = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DELAYON_VARALARM)
            iSubItem = IncrementInteger(iSubItem)
            itmadd.SubItems(iSubItem) = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DELAYOFF_VARALARM)
            iSubItem = IncrementInteger(iSubItem)
            
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
        
    End If
    fMainForm.sbStatusBar.Panels(1).Text = DllLoadResString(CLng(5092)) & CHAINE_ESPACE & cpt

End Sub

Sub InitListeVarPhy()
Dim iIndex As Integer

    'clear des entetes de colonnes
    ClearListe
    
    iIndex = 0
    
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5006))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5007))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5099))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5521) 'Delta
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5516) 'Evts
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5512) 'SNMP
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5513) 'OPC
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5514) 'DDE
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5515) 'Archives
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5517) 'Demarrage
    
    For iIndex = 1 To MAX_COL_TAB_PROJECT
        Me.lvListView.ColumnHeaders.Item(iIndex).Width = G_TabProjets(G_IndProjetSelect).sColumnProject(G_TabProjets(G_IndProjetSelect).TypeNoeud).iSize(iIndex)
    Next iIndex
    
End Sub

Sub MajListeVarPhy()
Dim itmadd As ListItem
Dim VntTempo As Variant
Dim cpt As Integer
Dim i As Integer
Dim iSubItem As Integer
Dim Texte As String

    'clear des entetes de colonnes
    lvListView.ListItems.Clear
    'ouvrir la table des VAR PHYSIQUE
    Texte = "SELECT * FROM " & TABLE_VARPHYSI & " WHERE " & COL_IDEQ_VARPHYSI _
            & " = " & G_TabProjets(G_IndProjetSelect).lIDEq
   
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        For i = 1 To cpt
            iSubItem = 0
            
            'Mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_VARPHYSI)
            If IsNull(VntTempo) Then
                Set itmadd = lvListView.ListItems.Add(Text:=CHAINE_VIDE)
            Else
                Set itmadd = lvListView.ListItems.Add(Text:=CStr(VntTempo))
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Description
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_VARPHYSI)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'equation
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EQUATION_VARPHYSI)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Delta
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DELTA_VARPHYSI)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Evt
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_VARPHYSI)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'SNMP
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_VARPHYSI)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5512)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'OPC
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_VARPHYSI)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5513)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'DDE
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_VARPHYSI)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5514)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Arch
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_VARPHYSI)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5515)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Demarrage
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEM_VARPHYSI)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                Select Case VntTempo
                Case 0
                    'chaud
                    itmadd.SubItems(iSubItem) = DllLoadResString(5518)
                Case 1
                    'froid
                    itmadd.SubItems(iSubItem) = DllLoadResString(5519)
                Case 2
                    'valeur initiale
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEMVALINIT_VARPHYSI)
                    If IsNull(VntTempo) Then
                        itmadd.SubItems(iSubItem) = DllLoadResString(5520)
                    Else
                        itmadd.SubItems(iSubItem) = DllLoadResString(5520) & CStr(VntTempo)
                    End If
                    
                Case Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End Select
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
        
    End If
    fMainForm.sbStatusBar.Panels(1).Text = DllLoadResString(CLng(5092)) & CHAINE_ESPACE & cpt

End Sub

Sub InitListeVarCompt()
Dim iIndex As Integer

    'clear des entetes de colonnes
    ClearListe
    
    iIndex = 0
    
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5006))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5007))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5099))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5521) 'Delta
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5516) 'Evts
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5512) 'SNMP
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5513) 'OPC
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5514) 'DDE
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5515) 'Archives
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5517) 'Demarrage
    
    For iIndex = 1 To MAX_COL_TAB_PROJECT
        Me.lvListView.ColumnHeaders.Item(iIndex).Width = G_TabProjets(G_IndProjetSelect).sColumnProject(G_TabProjets(G_IndProjetSelect).TypeNoeud).iSize(iIndex)
    Next iIndex
    
End Sub

Sub MajListeVarCompt()
Dim itmadd As ListItem
Dim VntTempo As Variant
Dim cpt As Integer
Dim i As Integer
Dim iSubItem As Integer
Dim Texte As String

    'clear des entetes de colonnes
    lvListView.ListItems.Clear
    'ouvrir la table des VAR compteur
    Texte = "SELECT * FROM " & TABLE_VARCOMPTEUR & " WHERE " & COL_IDEQ_VARCOMPTEUR _
            & " = " & G_TabProjets(G_IndProjetSelect).lIDEq
    
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        For i = 1 To cpt
            iSubItem = 0
            
            'Mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_VARCOMPTEUR)
            If IsNull(VntTempo) Then
                Set itmadd = lvListView.ListItems.Add(Text:=CHAINE_VIDE)
            Else
                Set itmadd = lvListView.ListItems.Add(Text:=CStr(VntTempo))
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Description
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_VARCOMPTEUR)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'equation
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EQUATION_VARCOMPTEUR)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Delta
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DELTA_VARCOMPTEUR)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Evt
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_VARCOMPTEUR)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'SNMP
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_VARCOMPTEUR)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5512)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'OPC
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_VARCOMPTEUR)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5513)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'DDE
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_VARCOMPTEUR)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5514)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Arch
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_VARCOMPTEUR)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5515)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Demarrage
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEM_VARCOMPTEUR)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                Select Case VntTempo
                Case 0
                    'chaud
                    itmadd.SubItems(iSubItem) = DllLoadResString(5518)
                Case 1
                    'froid
                    itmadd.SubItems(iSubItem) = DllLoadResString(5519)
                Case 2
                    'valeur initiale
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEMVALINIT_VARCOMPTEUR)
                    If IsNull(VntTempo) Then
                        itmadd.SubItems(iSubItem) = DllLoadResString(5520)
                    Else
                        itmadd.SubItems(iSubItem) = DllLoadResString(5520) & CStr(VntTempo)
                    End If
                    
                Case Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End Select
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
        'fMainForm.sbStatusBar.Panels(1).Text = DllLoadResString(clng(5092)) & CHAINE_ESPACE & cpt
    End If
    fMainForm.sbStatusBar.Panels(1).Text = DllLoadResString(CLng(5092)) & CHAINE_ESPACE & cpt

End Sub

Sub InitListeVarChrono()
Dim iIndex As Integer

    'clear des entetes de colonnes
    ClearListe
    
    iIndex = 0
    
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5006))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5007))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5104))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5105))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5521) 'Delta
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5516) 'Evts
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5512) 'SNMP
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5513) 'OPC
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5514) 'DDE
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5515) 'Archives
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5517) 'Demarrage
    
    For iIndex = 1 To MAX_COL_TAB_PROJECT
        Me.lvListView.ColumnHeaders.Item(iIndex).Width = G_TabProjets(G_IndProjetSelect).sColumnProject(G_TabProjets(G_IndProjetSelect).TypeNoeud).iSize(iIndex)
    Next iIndex
    
End Sub

Sub MajListeVarChrono()
Dim itmadd As ListItem
Dim VntTempo As Variant
Dim cpt As Integer
Dim i As Integer
Dim iSubItem As Integer
Dim Texte As String

    'clear des entetes de colonnes
    lvListView.ListItems.Clear
    'ouvrir la table des VAR chrono
    Texte = "SELECT * FROM " & TABLE_VARCHRONO & " WHERE " & COL_IDEQ_VARCHRONO _
            & " = " & G_TabProjets(G_IndProjetSelect).lIDEq
    
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        For i = 1 To cpt
            iSubItem = 0
            
            'Mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_VARCHRONO)
            If IsNull(VntTempo) Then
                Set itmadd = lvListView.ListItems.Add(Text:=CHAINE_VIDE)
            Else
                Set itmadd = lvListView.ListItems.Add(Text:=CStr(VntTempo))
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Description
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_VARCHRONO)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'equation start
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_STARTEQUATION_VARCHRONO)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'equation stop
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_STOPEQUATION_VARCHRONO)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Delta
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DELTA_VARCHRONO)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Evt
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_VARCHRONO)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'SNMP
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_VARCHRONO)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5512)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'OPC
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_VARCHRONO)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5513)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'DDE
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_VARCHRONO)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5514)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Arch
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_VARCHRONO)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5515)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Demarrage
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEM_VARCHRONO)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                Select Case VntTempo
                Case 0
                    'chaud
                    itmadd.SubItems(iSubItem) = DllLoadResString(5518)
                Case 1
                    'froid
                    itmadd.SubItems(iSubItem) = DllLoadResString(5519)
                Case 2
                    'valeur initiale
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEMVALINIT_VARCHRONO)
                    If IsNull(VntTempo) Then
                        itmadd.SubItems(iSubItem) = DllLoadResString(5520)
                    Else
                        itmadd.SubItems(iSubItem) = DllLoadResString(5520) & CStr(VntTempo)
                    End If
                    
                Case Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End Select
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
        'fMainForm.sbStatusBar.Panels(1).Text = DllLoadResString(clng(5092)) & CHAINE_ESPACE & cpt
    End If
    fMainForm.sbStatusBar.Panels(1).Text = DllLoadResString(CLng(5092)) & CHAINE_ESPACE & cpt

End Sub

Sub InitListeInterpolation()
Dim iIndex As Integer

    'clear des entetes de colonnes
    ClearListe
    
    iIndex = 0
    
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5006))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5007))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5522))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5523))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5516) 'Evts
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5512) 'SNMP
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5513) 'OPC
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5514) 'DDE
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5515) 'Archives
    
    For iIndex = 1 To MAX_COL_TAB_PROJECT
        Me.lvListView.ColumnHeaders.Item(iIndex).Width = G_TabProjets(G_IndProjetSelect).sColumnProject(G_TabProjets(G_IndProjetSelect).TypeNoeud).iSize(iIndex)
    Next iIndex
    
End Sub

Sub MajListeInterpolation()
Dim itmadd As ListItem
Dim VntTempo As Variant
Dim cpt As Integer
Dim i As Integer
Dim iSubItem As Integer

    'clear des colones
    lvListView.ListItems.Clear
    'ouvrir la table des Interpolations
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_INTERPOLATION)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        For i = 1 To cpt
            iSubItem = 0
            
            'Mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_INTERPOLATION)
            If IsNull(VntTempo) Then
                Set itmadd = lvListView.ListItems.Add(Text:=CHAINE_VIDE)
            Else
                Set itmadd = lvListView.ListItems.Add(Text:=CStr(VntTempo))
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Description
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_INTERPOLATION)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'libelle X
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_LIBELLEX_INTERPOLATION)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'libelle Y
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_LIBELLEY_INTERPOLATION)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Evt
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_INTERPOLATION)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'SNMP
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_INTERPOLATION)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5512)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'OPC
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_INTERPOLATION)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5513)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'DDE
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_INTERPOLATION)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5514)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Arch
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_INTERPOLATION)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5515)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
        
    End If
    fMainForm.sbStatusBar.Panels(1).Text = DllLoadResString(CLng(5092)) & CHAINE_ESPACE & cpt

End Sub

Sub InitListeAbaque()
Dim iIndex As Integer

    'clear des entetes de colonnes
    ClearListe
    
    iIndex = 0
    
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5006))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5007))
    
    For iIndex = 1 To MAX_COL_TAB_PROJECT
        Me.lvListView.ColumnHeaders.Item(iIndex).Width = G_TabProjets(G_IndProjetSelect).sColumnProject(G_TabProjets(G_IndProjetSelect).TypeNoeud).iSize(iIndex)
    Next iIndex
    
End Sub

Sub MajListeAbaque()
Dim itmadd As ListItem
Dim VntTempo As Variant
Dim cpt As Integer
Dim i As Integer
Dim iSubItem As Integer

    'clear des colones
    lvListView.ListItems.Clear
    'ouvrir la table des ufs
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_ABAQUE)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        For i = 1 To cpt
            iSubItem = 0
            
            'Mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_ABAQUE)
            If IsNull(VntTempo) Then
                Set itmadd = lvListView.ListItems.Add(Text:=CHAINE_VIDE)
            Else
                Set itmadd = lvListView.ListItems.Add(Text:=CStr(VntTempo))
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Description
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_ABAQUE)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
        
    End If
    fMainForm.sbStatusBar.Panels(1).Text = DllLoadResString(CLng(5092)) & CHAINE_ESPACE & cpt

End Sub

Sub InitListeScript()
Dim iIndex As Integer

    'clear des entetes de colonnes
    ClearListe
    
    iIndex = 0
    
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5006))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5007))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5516) 'Evts
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5512) 'SNMP
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5513) 'OPC
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5514) 'DDE
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5515) 'Archives
    
    For iIndex = 1 To MAX_COL_TAB_PROJECT
        Me.lvListView.ColumnHeaders.Item(iIndex).Width = G_TabProjets(G_IndProjetSelect).sColumnProject(G_TabProjets(G_IndProjetSelect).TypeNoeud).iSize(iIndex)
    Next iIndex
    
End Sub

Sub MajListeScript()
Dim itmadd As ListItem
Dim VntTempo As Variant
Dim cpt As Integer
Dim i As Integer
Dim iSubItem As Integer

    'clear des entetes de colonnes
    lvListView.ListItems.Clear
    'ouvrir la table des SCRIPT
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_SCRIPT)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        For i = 1 To cpt
            iSubItem = 0
            
            'Mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_SCRIPT)
            If IsNull(VntTempo) Then
                Set itmadd = lvListView.ListItems.Add(Text:=CHAINE_VIDE)
            Else
                Set itmadd = lvListView.ListItems.Add(Text:=CStr(VntTempo))
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Description
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_SCRIPT)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Evt
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_SCRIPT)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'SNMP
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_SCRIPT)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5512)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'OPC
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_SCRIPT)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5513)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'DDE
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_SCRIPT)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5514)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Arch
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_SCRIPT)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5515)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
        
    End If
    fMainForm.sbStatusBar.Panels(1).Text = DllLoadResString(CLng(5092)) & CHAINE_ESPACE & cpt

End Sub

Sub InitListeTaches()
Dim iIndex As Integer

    'clear des entetes de colonnes
    ClearListe
    
    iIndex = 0
    
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5006))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5007))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5010))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5516) 'Evts
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5512) 'SNMP
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5513) 'OPC
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5514) 'DDE
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5515) 'Archives
    
    For iIndex = 1 To MAX_COL_TAB_PROJECT
        Me.lvListView.ColumnHeaders.Item(iIndex).Width = G_TabProjets(G_IndProjetSelect).sColumnProject(G_TabProjets(G_IndProjetSelect).TypeNoeud).iSize(iIndex)
    Next iIndex
    
End Sub

Sub MajListeTaches()
Dim itmadd As ListItem
Dim VntTempo As Variant
Dim cpt As Integer
Dim i As Integer
Dim iSubItem As Integer

    'clear des entetes de colonnes
    lvListView.ListItems.Clear
    'ouvrir la table des taches
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_TACHES)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        For i = 1 To cpt
            iSubItem = 0
            
            'Mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_TACHES)
            If IsNull(VntTempo) Then
                Set itmadd = lvListView.ListItems.Add(Text:=CHAINE_VIDE)
            Else
                Set itmadd = lvListView.ListItems.Add(Text:=CStr(VntTempo))
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Description
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_TACHES)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'type
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_TACHES)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                Select Case VntTempo
                Case TACHE_INHIBITION
                    itmadd.SubItems(iSubItem) = CStr(DllLoadResString(CLng(5230)))
                Case TACHE_PROG
                    itmadd.SubItems(iSubItem) = CStr(DllLoadResString(CLng(5253)))
                Case TACHE_SCRIPT
                    itmadd.SubItems(iSubItem) = CStr(DllLoadResString(CLng(5254)))
                Case TACHE_ACQUISITION
                    itmadd.SubItems(iSubItem) = CStr(DllLoadResString(CLng(5640)))
                Case TACHE_CONNECTION
                    itmadd.SubItems(iSubItem) = CStr(DllLoadResString(CLng(5718)))
                Case Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End Select
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Evt
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_TACHES)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'SNMP
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_TACHES)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5512)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'OPC
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_TACHES)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5513)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'DDE
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_TACHES)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5514)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Arch
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_TACHES)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5515)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
        
    End If
    fMainForm.sbStatusBar.Panels(1).Text = DllLoadResString(CLng(5092)) & CHAINE_ESPACE & cpt

End Sub

Sub InitListeUF()
Dim iIndex As Integer

    'clear des entetes de colonnes
    ClearListe
    
    iIndex = 0
    
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5006))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5007))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5516) 'Evts
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5512) 'SNMP
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5513) 'OPC
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5514) 'DDE
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5515) 'Archives
    
    For iIndex = 1 To MAX_COL_TAB_PROJECT
        Me.lvListView.ColumnHeaders.Item(iIndex).Width = G_TabProjets(G_IndProjetSelect).sColumnProject(G_TabProjets(G_IndProjetSelect).TypeNoeud).iSize(iIndex)
    Next iIndex
    
End Sub

Sub MajListeUF()
Dim itmadd As ListItem
Dim VntTempo As Variant
Dim cpt As Integer
Dim i As Integer
Dim iSubItem As Integer
Dim szReq As String

    'clear des colones
    lvListView.ListItems.Clear
    'ouvrir la table des ufs
    szReq = SELECTFROM & TABLE_UF & WHERE & _
            COL_IDEQ_UF & " = " & G_TabProjets(G_IndProjetSelect).lIDEq
   
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
    
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        For i = 1 To cpt
            iSubItem = 0
            
            'Mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_UF)
            If IsNull(VntTempo) Then
                Set itmadd = lvListView.ListItems.Add(Text:=CHAINE_VIDE)
            Else
                Set itmadd = lvListView.ListItems.Add(Text:=CStr(VntTempo))
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Description
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_UF)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Evt
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_UF)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'SNMP
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_UF)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5512)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'OPC
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_UF)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5513)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'DDE
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_UF)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5514)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Arch
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_UF)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5515)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
        
    End If
    fMainForm.sbStatusBar.Panels(1).Text = DllLoadResString(CLng(5092)) & CHAINE_ESPACE & cpt

End Sub

Sub InitListeContexte()
Dim iIndex As Integer

    'clear des entetes de colonnes
    ClearListe
    
    iIndex = 0
    
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5006))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5007))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5534)
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5535)
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5540)
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5516) 'Evts
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5512) 'SNMP
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5513) 'OPC
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5514) 'DDE
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5515) 'Archives
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5517) 'Demarrage
    
    For iIndex = 1 To MAX_COL_TAB_PROJECT
        Me.lvListView.ColumnHeaders.Item(iIndex).Width = G_TabProjets(G_IndProjetSelect).sColumnProject(G_TabProjets(G_IndProjetSelect).TypeNoeud).iSize(iIndex)
    Next iIndex
    
End Sub

Sub MajListeContexte()
Dim itmadd As ListItem
Dim VntTempo As Variant
Dim cpt As Integer
Dim i As Integer
Dim iSubItem As Integer
Dim TabVarLog() As TableType
Dim CptVarLog As Long
Dim TabVarAlarm() As TableType
Dim CptVarAlarm As Long
Dim TabData() As TableType
Dim CptData As Long
Dim usIDTrigger As Long
Dim usTypeTrigger As Integer
Dim Y As Long

    'renseigner les declencheurs
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_VARLOG)
    CptVarLog = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (CptVarLog > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        CptVarLog = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        ReDim TabVarLog(CptVarLog)
    End If
    For i = 1 To CptVarLog
        'recupere l'id du type
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_VARLOG)
        If IsNull(VntTempo) Then
            TabVarLog(i).usIdType = 0
        Else
            TabVarLog(i).usIdType = CLng(VntTempo)
        End If
        'recupere le type
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_VARLOG)
        If IsNull(VntTempo) Then
            TabVarLog(i).szType = CHAINE_VIDE
        Else
            TabVarLog(i).szType = CStr(VntTempo)
        End If
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
    Next i
    
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_VARALARM)
    CptVarAlarm = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (CptVarAlarm > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        CptVarAlarm = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        ReDim TabVarAlarm(CptVarAlarm)
    End If
    For i = 1 To CptVarAlarm
        'recupere l'id du type
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_VARALARM)
        If IsNull(VntTempo) Then
            TabVarAlarm(i).usIdType = 0
        Else
            TabVarAlarm(i).usIdType = CLng(VntTempo)
        End If
        'recupere le type
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_VARALARM)
        If IsNull(VntTempo) Then
            TabVarAlarm(i).szType = CHAINE_VIDE
        Else
            TabVarAlarm(i).szType = CStr(VntTempo)
        End If
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
    Next i
    
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset("SELECT * FROM " & TABLE_DONNEES & " WHERE " & COL_TYPE_DONNEES & " = " & DEVIO_DATA_BOOL)
    CptData = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (CptData > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        CptData = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        ReDim TabData(CptData)
    End If
    For i = 1 To CptData
        'recupere l'id du type
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_DONNEES)
        If IsNull(VntTempo) Then
            TabData(i).usIdType = 0
        Else
            TabData(i).usIdType = CLng(VntTempo)
        End If
        'recupere le type
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_VARLOG)
        If IsNull(VntTempo) Then
            TabData(i).szType = CHAINE_VIDE
        Else
            TabData(i).szType = CStr(VntTempo)
        End If
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
    Next i
   
    'clear des colones
    lvListView.ListItems.Clear
    
    'ouvrir la table des contextes
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_CONTEXTE)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        For i = 1 To cpt
            iSubItem = 0
            
            'Mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_CONTEXTE)
            If IsNull(VntTempo) Then
                Set itmadd = lvListView.ListItems.Add(Text:=CHAINE_VIDE)
            Else
                Set itmadd = lvListView.ListItems.Add(Text:=CStr(VntTempo))
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Description
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_CONTEXTE)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'temps amont
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TPSAMONT_CONTEXTE)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'temps aval
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TPSAVAL_CONTEXTE)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'declencheur
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDTRIGGER_CONTEXTE)
            If IsNull(VntTempo) Then
                usIDTrigger = 0
            Else
                usIDTrigger = CLng(VntTempo)
                
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPETRIGGER_CONTEXTE)
                If IsNull(VntTempo) Then
                    usTypeTrigger = 0
                Else
                    usTypeTrigger = CInt(VntTempo)
                End If
            End If
            
            itmadd.SubItems(iSubItem) = CHAINE_VIDE
            If (usIDTrigger > 0) Then
                If usTypeTrigger = DEVIO_DATA_LOGICAL Then
                    For Y = 1 To CptVarLog
                        If (TabVarLog(Y).usIdType = usIDTrigger) Then
                            itmadd.SubItems(iSubItem) = TabVarLog(Y).szType
                            Exit For
                        End If
                    Next Y
                ElseIf usTypeTrigger = DEVIO_DATA_ALARM Then
                    For Y = 1 To CptVarAlarm
                        If (TabVarAlarm(Y).usIdType = usIDTrigger) Then
                            itmadd.SubItems(iSubItem) = TabVarAlarm(Y).szType
                            Exit For
                        End If
                    Next Y
                Else
                    For Y = 1 To CptData
                        If (TabData(Y).usIdType = usIDTrigger) Then
                            itmadd.SubItems(iSubItem) = TabData(Y).szType
                            Exit For
                        End If
                    Next Y
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Evt
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_CONTEXTE)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                itmadd.SubItems(iSubItem) = CStr(VntTempo)
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'SNMP
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_CONTEXTE)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5512)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'OPC
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_CONTEXTE)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5513)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'DDE
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_CONTEXTE)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5514)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Arch
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_CONTEXTE)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    itmadd.SubItems(iSubItem) = DllLoadResString(5515)
                Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End If
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            'Demarrage
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEM_CONTEXTE)
            If IsNull(VntTempo) Then
                itmadd.SubItems(iSubItem) = CHAINE_VIDE
            Else
                Select Case VntTempo
                Case 0
                    'chaud
                    itmadd.SubItems(iSubItem) = DllLoadResString(5518)
                Case 1
                    'froid
                    itmadd.SubItems(iSubItem) = DllLoadResString(5519)
                Case 2
                    'valeur initiale
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEMVALINIT_CONTEXTE)
                    If IsNull(VntTempo) Then
                        itmadd.SubItems(iSubItem) = DllLoadResString(5520)
                    Else
                        itmadd.SubItems(iSubItem) = DllLoadResString(5520) & CStr(VntTempo)
                    End If
                    
                Case Else
                    itmadd.SubItems(iSubItem) = CHAINE_VIDE
                End Select
            End If
            iSubItem = IncrementInteger(iSubItem)
            
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
        
    End If
    fMainForm.sbStatusBar.Panels(1).Text = DllLoadResString(CLng(5092)) & CHAINE_ESPACE & cpt

End Sub

Sub InitListeLnkUF()
Dim iIndex As Integer

    'clear des entetes de colonnes
    ClearListe
    
    iIndex = 0
    
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5006))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5007))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5072))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5228))
    
    For iIndex = 1 To MAX_COL_TAB_PROJECT
        Me.lvListView.ColumnHeaders.Item(iIndex).Width = G_TabProjets(G_IndProjetSelect).sColumnProject(G_TabProjets(G_IndProjetSelect).TypeNoeud).iSize(iIndex)
    Next iIndex
    
End Sub

Sub MajListeLnkUF()
Dim Texte As String
Dim itmadd As ListItem
Dim VntTempo As Variant
Dim cpt As Integer
Dim i As Integer
Dim IDUF As Long
Dim cptTotal As Integer
Dim IDLNKUF As Long
Dim TypeLnkUF As Integer
Dim szMnemoLnkUF As String
Dim szDescriptionLnkUF As String
Dim szTypeLnkUF As String
Dim usTypeDonneeLnkUF As Integer
Dim rstTmp As Recordset
Dim iSubItem As Integer
Dim szNomEq As String
Dim lIDEq As Long

    'recuperer l'id de l'UF select.
    Texte = "SELECT * FROM " & TABLE_UF & " WHERE " & _
            COL_MNEMO_UF & "='" & tvTreeView.SelectedItem & "'" & _
            " AND " & COL_IDEQ_UF & " = " & G_TabProjets(G_IndProjetSelect).lIDEq
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    IDUF = 0
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        IDUF = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_UF)
        G_TabProjets(G_IndProjetSelect).lIDUF = IDUF
    End If
    
    'clear des colones
    lvListView.ListItems.Clear
    G_TabProjets(G_IndProjetSelect).usCptIDListe = 0
    'Selectionner dans la table LNKUF les lnk appartenant à l'UF Select.
    Texte = "SELECT * FROM " & TABLE_LNKUF & " WHERE " _
            & COL_IDSOURCE_LNKUF & "=" & IDUF
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cptTotal = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cptTotal > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        cptTotal = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        ReDim M_TabLnkUF(cptTotal)
        ReDim G_TabProjets(G_IndProjetSelect).TabIDType(cptTotal + 1)
        M_CptLnkUF = cptTotal
        G_TabProjets(G_IndProjetSelect).usCptIDListe = cptTotal + 1
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        For i = 1 To cptTotal
            'id lnk
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDDESTI_LNKUF)
            If IsNull(VntTempo) Then
                IDLNKUF = 0
            Else
                IDLNKUF = CLng(VntTempo)
            End If
            M_TabLnkUF(i).usIdType = IDLNKUF
            G_TabProjets(G_IndProjetSelect).TabIDType(i - 1).lID = IDLNKUF
            'type lnk
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPEDESTI_LNKUF)
            If IsNull(VntTempo) Then
                TypeLnkUF = 0
            Else
                TypeLnkUF = CInt(VntTempo)
            End If
            M_TabLnkUF(i).usType = TypeLnkUF
            G_TabProjets(G_IndProjetSelect).TabIDType(i - 1).usType = TypeLnkUF
            szNomEq = CHAINE_VIDE
            lIDEq = 0
            
            'suivant le type de lnk
            Select Case TypeLnkUF
                Case DEVIO_CHANNEL_INTERFACE
                    Texte = "SELECT * FROM " & TABLE_INTERFCANAL & " WHERE " _
                            & COL_ID_INTERFCANAL & "=" & IDLNKUF
                    Set rstTmp = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = rstTmp.RecordCount
                    If (cpt > 0) Then
                        rstTmp.MoveLast
                        'Mnemo
                        VntTempo = rstTmp(COL_MNEMO_INTERFCANAL)
                        If IsNull(VntTempo) Then
                            szMnemoLnkUF = CHAINE_VIDE
                        Else
                            szMnemoLnkUF = CStr(VntTempo)
                        End If
                        G_TabProjets(G_IndProjetSelect).TabIDType(i - 1).szMnemo = szMnemoLnkUF
                        'Description
                        VntTempo = rstTmp(COL_DESCRIPTION_INTERFCANAL)
                        If IsNull(VntTempo) Then
                            szDescriptionLnkUF = CHAINE_VIDE
                        Else
                            szDescriptionLnkUF = CStr(VntTempo)
                        End If
                        'type d'entite
                        szTypeLnkUF = DllLoadResString(CLng(5043))
                    End If
                Case DEVIO_CHANNEL_PARAMETERS
                    Texte = "SELECT * FROM " & TABLE_PARAMCANAL & " WHERE " _
                            & COL_ID_PARAMCANAL & "=" & IDLNKUF
                    Set rstTmp = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = rstTmp.RecordCount
                    If (cpt > 0) Then
                        rstTmp.MoveLast
                        'Mnemo
                        VntTempo = rstTmp(COL_MNEMO_PARAMCANAL)
                        If IsNull(VntTempo) Then
                            szMnemoLnkUF = CHAINE_VIDE
                        Else
                            szMnemoLnkUF = CStr(VntTempo)
                        End If
                        G_TabProjets(G_IndProjetSelect).TabIDType(i - 1).szMnemo = szMnemoLnkUF
                        'Description
                        VntTempo = rstTmp(COL_DESCRIPTION_PARAMCANAL)
                        If IsNull(VntTempo) Then
                            szDescriptionLnkUF = CHAINE_VIDE
                        Else
                            szDescriptionLnkUF = CStr(VntTempo)
                        End If
                        'type d'entite
                        szTypeLnkUF = DllLoadResString(CLng(5053))
                    End If
                Case DEVIO_BOARD
                    Texte = "SELECT * FROM " & TABLE_CARTES & " WHERE " _
                            & COL_ID_CARTES & "=" & IDLNKUF
                    Set rstTmp = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = rstTmp.RecordCount
                    If (cpt > 0) Then
                        rstTmp.MoveLast
                        'Mnemo
                        VntTempo = rstTmp(COL_MNEMO_CARTES)
                        If IsNull(VntTempo) Then
                            szMnemoLnkUF = CHAINE_VIDE
                        Else
                            szMnemoLnkUF = CStr(VntTempo)
                        End If
                        G_TabProjets(G_IndProjetSelect).TabIDType(i - 1).szMnemo = szMnemoLnkUF
                        'Description
                        VntTempo = rstTmp(COL_DESCRIPTION_CARTES)
                        If IsNull(VntTempo) Then
                            szDescriptionLnkUF = CHAINE_VIDE
                        Else
                            szDescriptionLnkUF = CStr(VntTempo)
                        End If
                        'type d'entite
                        szTypeLnkUF = DllLoadResString(CLng(5019))
                    End If
                Case DEVIO_CHANNEL
                    Texte = "SELECT * FROM " & TABLE_CANAL & " WHERE " _
                            & COL_ID_CANAL & "=" & IDLNKUF
                    Set rstTmp = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = rstTmp.RecordCount
                    If (cpt > 0) Then
                        rstTmp.MoveLast
                        'Mnemo
                        VntTempo = rstTmp(COL_MNEMO_CANAL)
                        If IsNull(VntTempo) Then
                            szMnemoLnkUF = CHAINE_VIDE
                        Else
                            szMnemoLnkUF = CStr(VntTempo)
                        End If
                        G_TabProjets(G_IndProjetSelect).TabIDType(i - 1).szMnemo = szMnemoLnkUF
                        'Description
                        VntTempo = rstTmp(COL_DESCRIPTION_CANAL)
                        If IsNull(VntTempo) Then
                            szDescriptionLnkUF = CHAINE_VIDE
                        Else
                            szDescriptionLnkUF = CStr(VntTempo)
                        End If
                        'type d'entite
                        szTypeLnkUF = DllLoadResString(CLng(5062))
                    End If
                Case DEVIO_EQUIPMENT_INTERFACE
                    Texte = "SELECT * FROM " & TABLE_INTERFEQ & " WHERE " _
                            & COL_ID_INTERFEQ & "=" & IDLNKUF
                    Set rstTmp = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = rstTmp.RecordCount
                    If (cpt > 0) Then
                        rstTmp.MoveLast
                        'Mnemo
                        VntTempo = rstTmp(COL_MNEMO_INTERFEQ)
                        If IsNull(VntTempo) Then
                            szMnemoLnkUF = CHAINE_VIDE
                        Else
                            szMnemoLnkUF = CStr(VntTempo)
                        End If
                        G_TabProjets(G_IndProjetSelect).TabIDType(i - 1).szMnemo = szMnemoLnkUF
                        'Description
                        VntTempo = rstTmp(COL_DESCRIPTION_INTERFEQ)
                        If IsNull(VntTempo) Then
                            szDescriptionLnkUF = CHAINE_VIDE
                        Else
                            szDescriptionLnkUF = CStr(VntTempo)
                        End If
                        'type d'entite
                        szTypeLnkUF = DllLoadResString(CLng(5071))
                    End If
                    
                Case DEVIO_EQUIPMENT
                    Texte = "SELECT * FROM " & TABLE_EQ & " WHERE " _
                            & COL_ID_EQ & "=" & IDLNKUF
                    Set rstTmp = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = rstTmp.RecordCount
                    If (cpt > 0) Then
                        rstTmp.MoveLast
                        'Mnemo
                        VntTempo = rstTmp(COL_MNEMO_EQ)
                        If IsNull(VntTempo) Then
                            szMnemoLnkUF = CHAINE_VIDE
                        Else
                            szMnemoLnkUF = CStr(VntTempo)
                        End If
                        G_TabProjets(G_IndProjetSelect).TabIDType(i - 1).szMnemo = szMnemoLnkUF
                        'Description
                        VntTempo = rstTmp(COL_DESCRIPTION_EQ)
                        If IsNull(VntTempo) Then
                            szDescriptionLnkUF = CHAINE_VIDE
                        Else
                            szDescriptionLnkUF = CStr(VntTempo)
                        End If
                        'type d'entite
                        szTypeLnkUF = DllLoadResString(CLng(5072))
                    End If
                    
                Case DEVIO_BLOC
                    Texte = "SELECT * FROM " & TABLE_BLOCS & " WHERE " _
                            & COL_ID_BLOCS & "=" & IDLNKUF
                    Set rstTmp = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = rstTmp.RecordCount
                    If (cpt > 0) Then
                        rstTmp.MoveLast
                        'Mnemo
                        VntTempo = rstTmp(COL_MNEMO_BLOCS)
                        If IsNull(VntTempo) Then
                            szMnemoLnkUF = CHAINE_VIDE
                        Else
                            szMnemoLnkUF = CStr(VntTempo)
                        End If
                        G_TabProjets(G_IndProjetSelect).TabIDType(i - 1).szMnemo = szMnemoLnkUF
                        'Description
                        VntTempo = rstTmp(COL_DESCRIPTION_BLOCS)
                        If IsNull(VntTempo) Then
                            szDescriptionLnkUF = CHAINE_VIDE
                        Else
                            szDescriptionLnkUF = CStr(VntTempo)
                        End If
                        'ID Eq
                        VntTempo = rstTmp(COL_IDEQ_BLOCS)
                        If IsNull(VntTempo) Then
                            lIDEq = 0
                        Else
                            lIDEq = CLng(VntTempo)
                        End If
                        'type d'entite
                        szTypeLnkUF = DllLoadResString(CLng(5084))
                    End If
                    
                Case DEVIO_DATA_DAY_TIME
                    Texte = "SELECT * FROM " & TABLE_DATATION & " WHERE " _
                            & COL_ID_DATATION & "=" & IDLNKUF
                    Set rstTmp = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = rstTmp.RecordCount
                    If (cpt > 0) Then
                        rstTmp.MoveLast
                        'Mnemo
                        VntTempo = rstTmp(COL_MNEMO_DATATION)
                        If IsNull(VntTempo) Then
                            szMnemoLnkUF = CHAINE_VIDE
                        Else
                            szMnemoLnkUF = CStr(VntTempo)
                        End If
                        G_TabProjets(G_IndProjetSelect).TabIDType(i - 1).szMnemo = szMnemoLnkUF
                        'Description
                        VntTempo = rstTmp(COL_DESCRIPTION_DATATION)
                        If IsNull(VntTempo) Then
                            szDescriptionLnkUF = CHAINE_VIDE
                        Else
                            szDescriptionLnkUF = CStr(VntTempo)
                        End If
                        'ID Eq
                        VntTempo = rstTmp(COL_IDEQ_DATATION)
                        If IsNull(VntTempo) Then
                            lIDEq = 0
                        Else
                            lIDEq = CLng(VntTempo)
                        End If
                        'type d'entite
                        szTypeLnkUF = DllLoadResString(CLng(5244))
                    End If
                    
                Case DEVIO_DATA_HISTORICAL
                    Texte = "SELECT * FROM " & TABLE_HISTO & " WHERE " _
                            & COL_ID_HISTO & "=" & IDLNKUF
                    Set rstTmp = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = rstTmp.RecordCount
                    If (cpt > 0) Then
                        rstTmp.MoveLast
                        'Mnemo
                        VntTempo = rstTmp(COL_MNEMO_HISTO)
                        If IsNull(VntTempo) Then
                            szMnemoLnkUF = CHAINE_VIDE
                        Else
                            szMnemoLnkUF = CStr(VntTempo)
                        End If
                        G_TabProjets(G_IndProjetSelect).TabIDType(i - 1).szMnemo = szMnemoLnkUF
                        'Description
                        VntTempo = rstTmp(COL_DESCRIPTION_HISTO)
                        If IsNull(VntTempo) Then
                            szDescriptionLnkUF = CHAINE_VIDE
                        Else
                            szDescriptionLnkUF = CStr(VntTempo)
                        End If
                        'ID Eq
                        VntTempo = rstTmp(COL_IDEQ_HISTO)
                        If IsNull(VntTempo) Then
                            lIDEq = 0
                        Else
                            lIDEq = CLng(VntTempo)
                        End If
                        'type d'entite
                        szTypeLnkUF = DllLoadResString(CLng(5096))
                    End If
                    
                Case DEVIO_DATA_FILE
                    Texte = "SELECT * FROM " & TABLE_FICHIERS & " WHERE " _
                            & COL_ID_FICHIERS & "=" & IDLNKUF
                    Set rstTmp = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = rstTmp.RecordCount
                    If (cpt > 0) Then
                        rstTmp.MoveLast
                        'Mnemo
                        VntTempo = rstTmp(COL_MNEMO_FICHIERS)
                        If IsNull(VntTempo) Then
                            szMnemoLnkUF = CHAINE_VIDE
                        Else
                            szMnemoLnkUF = CStr(VntTempo)
                        End If
                        G_TabProjets(G_IndProjetSelect).TabIDType(i - 1).szMnemo = szMnemoLnkUF
                        'Description
                        VntTempo = rstTmp(COL_DESCRIPTION_FICHIERS)
                        If IsNull(VntTempo) Then
                            szDescriptionLnkUF = CHAINE_VIDE
                        Else
                            szDescriptionLnkUF = CStr(VntTempo)
                        End If
                        'ID Eq
                        VntTempo = rstTmp(COL_IDEQ_FICHIERS)
                        If IsNull(VntTempo) Then
                            lIDEq = 0
                        Else
                            lIDEq = CLng(VntTempo)
                        End If
                        'type d'entite
                        szTypeLnkUF = DllLoadResString(CLng(5097))
                    End If
                Case DEVIO_DATA_PHYSICAL
                    Texte = "SELECT * FROM " & TABLE_VARPHYSI & " WHERE " _
                            & COL_ID_VARPHYSI & "=" & IDLNKUF
                    Set rstTmp = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = rstTmp.RecordCount
                    If (cpt > 0) Then
                        rstTmp.MoveLast
                        'Mnemo
                        VntTempo = rstTmp(COL_MNEMO_VARPHYSI)
                        If IsNull(VntTempo) Then
                            szMnemoLnkUF = CHAINE_VIDE
                        Else
                            szMnemoLnkUF = CStr(VntTempo)
                        End If
                        G_TabProjets(G_IndProjetSelect).TabIDType(i - 1).szMnemo = szMnemoLnkUF
                        'Description
                        VntTempo = rstTmp(COL_DESCRIPTION_VARPHYSI)
                        If IsNull(VntTempo) Then
                            szDescriptionLnkUF = CHAINE_VIDE
                        Else
                            szDescriptionLnkUF = CStr(VntTempo)
                        End If
                        'ID Eq
                        VntTempo = rstTmp(COL_IDEQ_VARPHYSI)
                        If IsNull(VntTempo) Then
                            lIDEq = 0
                        Else
                            lIDEq = CLng(VntTempo)
                        End If
                        'type d'entite
                        szTypeLnkUF = DllLoadResString(CLng(5101))
                    End If
                Case DEVIO_DATA_LOGICAL
                    Texte = "SELECT * FROM " & TABLE_VARLOG & " WHERE " _
                            & COL_ID_VARLOG & "=" & IDLNKUF
                    Set rstTmp = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = rstTmp.RecordCount
                    If (cpt > 0) Then
                        rstTmp.MoveLast
                        'Mnemo
                        VntTempo = rstTmp(COL_MNEMO_VARLOG)
                        If IsNull(VntTempo) Then
                            szMnemoLnkUF = CHAINE_VIDE
                        Else
                            szMnemoLnkUF = CStr(VntTempo)
                        End If
                        G_TabProjets(G_IndProjetSelect).TabIDType(i - 1).szMnemo = szMnemoLnkUF
                        'Description
                        VntTempo = rstTmp(COL_DESCRIPTION_VARLOG)
                        If IsNull(VntTempo) Then
                            szDescriptionLnkUF = CHAINE_VIDE
                        Else
                            szDescriptionLnkUF = CStr(VntTempo)
                        End If
                        'ID Eq
                        VntTempo = rstTmp(COL_IDEQ_VARLOG)
                        If IsNull(VntTempo) Then
                            lIDEq = 0
                        Else
                            lIDEq = CLng(VntTempo)
                        End If
                        'type d'entite
                        szTypeLnkUF = DllLoadResString(CLng(5100))
                    End If
                    
                Case DEVIO_DATA_ALARM
                    Texte = "SELECT * FROM " & TABLE_VARALARM & " WHERE " _
                            & COL_ID_VARALARM & "=" & IDLNKUF
                    Set rstTmp = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = rstTmp.RecordCount
                    If (cpt > 0) Then
                        rstTmp.MoveLast
                        'Mnemo
                        VntTempo = rstTmp(COL_MNEMO_VARALARM)
                        If IsNull(VntTempo) Then
                            szMnemoLnkUF = CHAINE_VIDE
                        Else
                            szMnemoLnkUF = CStr(VntTempo)
                        End If
                        G_TabProjets(G_IndProjetSelect).TabIDType(i - 1).szMnemo = szMnemoLnkUF
                        'Description
                        VntTempo = rstTmp(COL_DESCRIPTION_VARALARM)
                        If IsNull(VntTempo) Then
                            szDescriptionLnkUF = CHAINE_VIDE
                        Else
                            szDescriptionLnkUF = CStr(VntTempo)
                        End If
                        'ID Eq
                        VntTempo = rstTmp(COL_IDEQ_VARALARM)
                        If IsNull(VntTempo) Then
                            lIDEq = 0
                        Else
                            lIDEq = CLng(VntTempo)
                        End If
                        'type d'entite
                        szTypeLnkUF = DllLoadResString(CLng(5112))
                    End If
                    
                Case DEVIO_DATA_COUNTER
                    Texte = "SELECT * FROM " & TABLE_VARCOMPTEUR & " WHERE " _
                            & COL_ID_VARCOMPTEUR & "=" & IDLNKUF
                    Set rstTmp = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = rstTmp.RecordCount
                    If (cpt > 0) Then
                        rstTmp.MoveLast
                        'Mnemo
                        VntTempo = rstTmp(COL_MNEMO_VARCOMPTEUR)
                        If IsNull(VntTempo) Then
                            szMnemoLnkUF = CHAINE_VIDE
                        Else
                            szMnemoLnkUF = CStr(VntTempo)
                        End If
                        G_TabProjets(G_IndProjetSelect).TabIDType(i - 1).szMnemo = szMnemoLnkUF
                        'Description
                        VntTempo = rstTmp(COL_DESCRIPTION_VARCOMPTEUR)
                        If IsNull(VntTempo) Then
                            szDescriptionLnkUF = CHAINE_VIDE
                        Else
                            szDescriptionLnkUF = CStr(VntTempo)
                        End If
                        'ID Eq
                        VntTempo = rstTmp(COL_IDEQ_VARCOMPTEUR)
                        If IsNull(VntTempo) Then
                            lIDEq = 0
                        Else
                            lIDEq = CLng(VntTempo)
                        End If
                        'type d'entite
                        szTypeLnkUF = DllLoadResString(CLng(5102))
                    End If
                    
                Case DEVIO_INTERPOLATION
                    Texte = "SELECT * FROM " & TABLE_INTERPOLATION & " WHERE " _
                            & COL_ID_INTERPOLATION & "=" & IDLNKUF
                    Set rstTmp = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = rstTmp.RecordCount
                    If (cpt > 0) Then
                        rstTmp.MoveLast
                        'Mnemo
                        VntTempo = rstTmp(COL_MNEMO_INTERPOLATION)
                        If IsNull(VntTempo) Then
                            szMnemoLnkUF = CHAINE_VIDE
                        Else
                            szMnemoLnkUF = CStr(VntTempo)
                        End If
                        G_TabProjets(G_IndProjetSelect).TabIDType(i - 1).szMnemo = szMnemoLnkUF
                        'Description
                        VntTempo = rstTmp(COL_DESCRIPTION_INTERPOLATION)
                        If IsNull(VntTempo) Then
                            szDescriptionLnkUF = CHAINE_VIDE
                        Else
                            szDescriptionLnkUF = CStr(VntTempo)
                        End If
                        'type d'entite
                        szTypeLnkUF = DllLoadResString(CLng(5304))
                    End If
                    
                Case DEVIO_ABAQUE
                    Texte = "SELECT * FROM " & TABLE_ABAQUE & " WHERE " _
                            & COL_ID_ABAQUE & "=" & IDLNKUF
                    Set rstTmp = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = rstTmp.RecordCount
                    If (cpt > 0) Then
                        rstTmp.MoveLast
                        'Mnemo
                        VntTempo = rstTmp(COL_MNEMO_ABAQUE)
                        If IsNull(VntTempo) Then
                            szMnemoLnkUF = CHAINE_VIDE
                        Else
                            szMnemoLnkUF = CStr(VntTempo)
                        End If
                        G_TabProjets(G_IndProjetSelect).TabIDType(i - 1).szMnemo = szMnemoLnkUF
                        'Description
                        VntTempo = rstTmp(COL_DESCRIPTION_ABAQUE)
                        If IsNull(VntTempo) Then
                            szDescriptionLnkUF = CHAINE_VIDE
                        Else
                            szDescriptionLnkUF = CStr(VntTempo)
                        End If
                        'type d'entite
                        szTypeLnkUF = DllLoadResString(CLng(5312))
                    End If
                    
                Case DEVIO_DATA_CHRONOMETER
                    Texte = "SELECT * FROM " & TABLE_VARCHRONO & " WHERE " _
                            & COL_ID_VARCHRONO & "=" & IDLNKUF
                    Set rstTmp = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = rstTmp.RecordCount
                    If (cpt > 0) Then
                        rstTmp.MoveLast
                        'Mnemo
                        VntTempo = rstTmp(COL_MNEMO_VARCHRONO)
                        If IsNull(VntTempo) Then
                            szMnemoLnkUF = CHAINE_VIDE
                        Else
                            szMnemoLnkUF = CStr(VntTempo)
                        End If
                        G_TabProjets(G_IndProjetSelect).TabIDType(i - 1).szMnemo = szMnemoLnkUF
                        'Description
                        VntTempo = rstTmp(COL_DESCRIPTION_VARCHRONO)
                        If IsNull(VntTempo) Then
                            szDescriptionLnkUF = CHAINE_VIDE
                        Else
                            szDescriptionLnkUF = CStr(VntTempo)
                        End If
                        'ID Eq
                        VntTempo = rstTmp(COL_IDEQ_VARCHRONO)
                        If IsNull(VntTempo) Then
                            lIDEq = 0
                        Else
                            lIDEq = CLng(VntTempo)
                        End If
                        'type d'entite
                        szTypeLnkUF = DllLoadResString(CLng(5103))
                    End If
                Case DEVIO_TASK
                    Texte = "SELECT * FROM " & TABLE_TACHES & " WHERE " _
                            & COL_ID_TACHES & "=" & IDLNKUF
                    Set rstTmp = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = rstTmp.RecordCount
                    If (cpt > 0) Then
                        rstTmp.MoveLast
                        'Mnemo
                        VntTempo = rstTmp(COL_MNEMO_TACHES)
                        If IsNull(VntTempo) Then
                            szMnemoLnkUF = CHAINE_VIDE
                        Else
                            szMnemoLnkUF = CStr(VntTempo)
                        End If
                        G_TabProjets(G_IndProjetSelect).TabIDType(i - 1).szMnemo = szMnemoLnkUF
                        'Description
                        VntTempo = rstTmp(COL_DESCRIPTION_TACHES)
                        If IsNull(VntTempo) Then
                            szDescriptionLnkUF = CHAINE_VIDE
                        Else
                            szDescriptionLnkUF = CStr(VntTempo)
                        End If
                        'type d'entite
                        szTypeLnkUF = DllLoadResString(CLng(5259))
                    End If
                Case DEVIO_GROUP
                    Texte = "SELECT * FROM " & TABLE_UF & " WHERE " _
                            & COL_ID_UF & "=" & IDLNKUF
                    Set rstTmp = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = rstTmp.RecordCount
                    If (cpt > 0) Then
                        rstTmp.MoveLast
                        'Mnemo
                        VntTempo = rstTmp(COL_MNEMO_UF)
                        If IsNull(VntTempo) Then
                            szMnemoLnkUF = CHAINE_VIDE
                        Else
                            szMnemoLnkUF = CStr(VntTempo)
                        End If
                        G_TabProjets(G_IndProjetSelect).TabIDType(i - 1).szMnemo = szMnemoLnkUF
                        'Description
                        VntTempo = rstTmp(COL_DESCRIPTION_UF)
                        If IsNull(VntTempo) Then
                            szDescriptionLnkUF = CHAINE_VIDE
                        Else
                            szDescriptionLnkUF = CStr(VntTempo)
                        End If
                        'type d'entite
                        szTypeLnkUF = DllLoadResString(CLng(5273))
                    End If
                Case DEVIO_CONTEXT
                    Texte = "SELECT * FROM " & TABLE_CONTEXTE & " WHERE " _
                            & COL_ID_CONTEXTE & "=" & IDLNKUF
                    Set rstTmp = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = rstTmp.RecordCount
                    If (cpt > 0) Then
                        rstTmp.MoveLast
                        'Mnemo
                        VntTempo = rstTmp(COL_MNEMO_CONTEXTE)
                        If IsNull(VntTempo) Then
                            szMnemoLnkUF = CHAINE_VIDE
                        Else
                            szMnemoLnkUF = CStr(VntTempo)
                        End If
                        G_TabProjets(G_IndProjetSelect).TabIDType(i - 1).szMnemo = szMnemoLnkUF
                        'Description
                        VntTempo = rstTmp(COL_DESCRIPTION_CONTEXTE)
                        If IsNull(VntTempo) Then
                            szDescriptionLnkUF = CHAINE_VIDE
                        Else
                            szDescriptionLnkUF = CStr(VntTempo)
                        End If
                        'type d'entite
                        szTypeLnkUF = DllLoadResString(CLng(5294))
                    End If
                    
                Case DEVIO_SCRIPT
                    Texte = "SELECT * FROM " & TABLE_SCRIPT & " WHERE " _
                            & COL_ID_SCRIPT & "=" & IDLNKUF
                    Set rstTmp = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = rstTmp.RecordCount
                    If (cpt > 0) Then
                        rstTmp.MoveLast
                        'Mnemo
                        VntTempo = rstTmp(COL_MNEMO_SCRIPT)
                        If IsNull(VntTempo) Then
                            szMnemoLnkUF = CHAINE_VIDE
                        Else
                            szMnemoLnkUF = CStr(VntTempo)
                        End If
                        G_TabProjets(G_IndProjetSelect).TabIDType(i - 1).szMnemo = szMnemoLnkUF
                        'Description
                        VntTempo = rstTmp(COL_DESCRIPTION_SCRIPT)
                        If IsNull(VntTempo) Then
                            szDescriptionLnkUF = CHAINE_VIDE
                        Else
                            szDescriptionLnkUF = CStr(VntTempo)
                        End If
                        'type d'entite
                        szTypeLnkUF = DllLoadResString(CLng(5254))
                    End If
                    
                Case Else
                    'type donnees
                    Texte = "SELECT * FROM " & TABLE_DONNEES & " WHERE " _
                            & COL_ID_DONNEES & "=" & IDLNKUF
                    Set rstTmp = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = rstTmp.RecordCount
                    If (cpt > 0) Then
                        rstTmp.MoveLast
                        'Mnemo
                        VntTempo = rstTmp(COL_MNEMO_DONNEES)
                        If IsNull(VntTempo) Then
                            szMnemoLnkUF = CHAINE_VIDE
                        Else
                            szMnemoLnkUF = CStr(VntTempo)
                        End If
                        G_TabProjets(G_IndProjetSelect).TabIDType(i - 1).szMnemo = szMnemoLnkUF
                        'type de donnée
                        VntTempo = rstTmp(COL_TYPE_DONNEES)
                        If IsNull(VntTempo) Then
                            usTypeDonneeLnkUF = 0
                        Else
                            usTypeDonneeLnkUF = CInt(VntTempo)
                        End If
                        M_TabLnkUF(i).usType = usTypeDonneeLnkUF
                        'Description
                        VntTempo = rstTmp(COL_DESCRIPTION_DONNEES)
                        If IsNull(VntTempo) Then
                            szDescriptionLnkUF = CHAINE_VIDE
                        Else
                            szDescriptionLnkUF = CStr(VntTempo)
                        End If
                        'ID Eq
                        VntTempo = rstTmp(COL_IDEQ_DONNEES)
                        If IsNull(VntTempo) Then
                            lIDEq = 0
                        Else
                            lIDEq = CLng(VntTempo)
                        End If
                        'suivant le type de donnees
                        Select Case usTypeDonneeLnkUF
                            Case DEVIO_DATA_BOOL
                                szTypeLnkUF = DllLoadResString(CLng(5275))
                            Case DEVIO_DATA_BYTE
                                szTypeLnkUF = DllLoadResString(CLng(5286))
                            Case DEVIO_DATA_CHAR
                                szTypeLnkUF = DllLoadResString(CLng(5276))
                            Case DEVIO_DATA_UCHAR
                                szTypeLnkUF = DllLoadResString(CLng(5277))
                            Case DEVIO_DATA_SHORT
                                szTypeLnkUF = DllLoadResString(CLng(5278))
                            Case DEVIO_DATA_USHORT
                                szTypeLnkUF = DllLoadResString(CLng(5279))
                            Case DEVIO_DATA_INT
                                szTypeLnkUF = DllLoadResString(CLng(5280))
                            Case DEVIO_DATA_UINT
                                szTypeLnkUF = DllLoadResString(CLng(5281))
                            Case DEVIO_DATA_LONG
                                szTypeLnkUF = DllLoadResString(CLng(5282))
                            Case DEVIO_DATA_ULONG
                                szTypeLnkUF = DllLoadResString(CLng(5283))
                            Case DEVIO_DATA_FLOAT
                                szTypeLnkUF = DllLoadResString(CLng(5284))
                            Case DEVIO_DATA_DOUBLE
                                szTypeLnkUF = DllLoadResString(CLng(5285))
                            Case DEVIO_DATA_ARRAY
                                szTypeLnkUF = DllLoadResString(CLng(5288))
                            Case DEVIO_DATA_STRUCTURE
                                szTypeLnkUF = DllLoadResString(CLng(5289))
                            Case DEVIO_DATA_STRING
                                szTypeLnkUF = DllLoadResString(CLng(5290))
                                
                        End Select
                               
                    End If
                
            End Select
            'renseigne la ligne
            If (szMnemoLnkUF <> CHAINE_VIDE) Then
                iSubItem = 0
                
                'Mnemo
                Set itmadd = lvListView.ListItems.Add(Text:=CStr(szMnemoLnkUF))
                iSubItem = IncrementInteger(iSubItem)
                
                M_TabLnkUF(i).szMnemo = szMnemoLnkUF
                
                'description
                itmadd.SubItems(iSubItem) = szDescriptionLnkUF
                iSubItem = IncrementInteger(iSubItem)
                
                'nom eq
                If (lIDEq > 0) Then
                    szNomEq = RenseigneNomEq(lIDEq)
                End If
                G_TabProjets(G_IndProjetSelect).TabIDType(i - 1).szNomEq = szNomEq
                M_TabLnkUF(i).szNomEq = szNomEq
                itmadd.SubItems(iSubItem) = szNomEq
                iSubItem = IncrementInteger(iSubItem)
                
                ' type entite
                itmadd.SubItems(iSubItem) = szTypeLnkUF
                iSubItem = IncrementInteger(iSubItem)
            End If
            
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
        '@@ BG 28 07 2005
        'on met l'uf en cours de traitement dans le tableau TabIDType
        'pour ne pas l'afficher dans la fenetre selection entite
        G_TabProjets(G_IndProjetSelect).TabIDType(cptTotal).lID = IDUF
        G_TabProjets(G_IndProjetSelect).TabIDType(cptTotal).usType = DEVIO_GROUP
    Else
        'allocation pour l'uf en cours de traitement
        ReDim G_TabProjets(G_IndProjetSelect).TabIDType(1)
        G_TabProjets(G_IndProjetSelect).usCptIDListe = 1
    
        'on met l'uf en cours de traitement dans le tableau TabIDType
        'pour ne pas l'afficher dans la fenetre selection entite
        G_TabProjets(G_IndProjetSelect).TabIDType(0).lID = IDUF
        G_TabProjets(G_IndProjetSelect).TabIDType(0).usType = DEVIO_GROUP
    End If
    fMainForm.sbStatusBar.Panels(1).Text = DllLoadResString(CLng(5092)) & CHAINE_ESPACE & cptTotal

End Sub

Sub InitListeLnkAbaque()
Dim iIndex As Integer

    'clear des entetes de colonnes
    ClearListe
    
    iIndex = 0
    
    'Me.lvListView.ColumnHeaders.Item(IncrementInteger(iindex)).Text = DllLoadResString(CLng(5006))
    'Me.lvListView.ColumnHeaders.Item(IncrementInteger(iindex)).Text = DllLoadResString(CLng(5007))
    'Me.lvListView.ColumnHeaders.Item(IncrementInteger(iindex)).Text = DllLoadResString(CLng(5228))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5562))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5007))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5561))
    
    For iIndex = 1 To MAX_COL_TAB_PROJECT
        Me.lvListView.ColumnHeaders.Item(iIndex).Width = G_TabProjets(G_IndProjetSelect).sColumnProject(G_TabProjets(G_IndProjetSelect).TypeNoeud).iSize(iIndex)
    Next iIndex
    
End Sub

Sub MajListeLnkAbaque()
Dim Texte As String
Dim itmadd As ListItem
Dim VntTempo As Variant
Dim cpt As Integer
Dim i As Integer
Dim IDAbaque As Long
Dim IDLNKAbaque As Long
Dim TypeLnkAbaque As Integer
Dim rstTmp As Recordset
Dim szMnemoLnkAbaque As String
Dim szDescriptionLnkAbaque As String
Dim szTypeLnkAbaque As String
Dim usCoef As Integer
Dim iSubItem As Integer

    'recuperer l'id de l'abaque select.
    Texte = "SELECT * FROM " & TABLE_ABAQUE & " WHERE " & _
            COL_MNEMO_ABAQUE & "='" & tvTreeView.SelectedItem & "'"
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    IDAbaque = 0
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        IDAbaque = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_ABAQUE)
    End If
    
    'clear des colones
    lvListView.ListItems.Clear
    'Selectionner dans la table LNKUF les lnk appartenant à l'UF Select.
    Texte = "SELECT * FROM " & TABLE_LNKABAQUE & " WHERE " _
            & COL_IDSOURCE_LNKABAQUE & "=" & IDAbaque
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        ReDim M_TabLnkAbaque(cpt)
        ReDim G_TabProjets(G_IndProjetSelect).TabIDType(cpt)
        M_CptLnkAbaque = cpt
        G_TabProjets(G_IndProjetSelect).usCptIDListe = cpt
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        For i = 1 To cpt
            'id lnk
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDDESTI_LNKABAQUE)
            If IsNull(VntTempo) Then
                IDLNKAbaque = 0
            Else
                IDLNKAbaque = CLng(VntTempo)
            End If
            M_TabLnkAbaque(i).usIdType = IDLNKAbaque
            G_TabProjets(G_IndProjetSelect).TabIDType(i - 1).lID = IDLNKAbaque
            
            'type lnk
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPEDESTI_LNKABAQUE)
            If IsNull(VntTempo) Then
                TypeLnkAbaque = 0
            Else
                TypeLnkAbaque = CInt(VntTempo)
            End If
            M_TabLnkAbaque(i).usType = TypeLnkAbaque
            G_TabProjets(G_IndProjetSelect).TabIDType(i - 1).usType = TypeLnkAbaque
            
            'coef
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_COEFF_LNKABAQUE)
            If IsNull(VntTempo) Then
                usCoef = 0
            Else
                usCoef = CInt(VntTempo)
            End If
            
            'suivant le type de lnk
            Select Case TypeLnkAbaque
            
                Case DEVIO_INTERPOLATION
    
                    Texte = "SELECT * FROM " & TABLE_INTERPOLATION & " WHERE " _
                            & COL_ID_INTERPOLATION & "=" & IDLNKAbaque
                    Set rstTmp = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = rstTmp.RecordCount
                    If (cpt > 0) Then
                        rstTmp.MoveLast
                        'Mnemo
                        VntTempo = rstTmp(COL_MNEMO_INTERPOLATION)
                        If IsNull(VntTempo) Then
                            szMnemoLnkAbaque = CHAINE_VIDE
                        Else
                            szMnemoLnkAbaque = CStr(VntTempo)
                        End If
                        
                        'Description
                        VntTempo = rstTmp(COL_DESCRIPTION_INTERPOLATION)
                        If IsNull(VntTempo) Then
                            szDescriptionLnkAbaque = CHAINE_VIDE
                        Else
                            szDescriptionLnkAbaque = CStr(VntTempo)
                        End If
                        
                        'type d'entite
                        'szTypeLnkAbaque = DllLoadResString(CLng(5304))
                    End If
                
            End Select
            'renseigne la ligne
            If (szMnemoLnkAbaque <> CHAINE_VIDE) Then
                iSubItem = 0
                
                'Mnemo
                Set itmadd = lvListView.ListItems.Add(Text:=CStr(szMnemoLnkAbaque))
                iSubItem = IncrementInteger(iSubItem)
                
                M_TabLnkAbaque(i).szMnemo = szMnemoLnkAbaque
                
                'description
                itmadd.SubItems(iSubItem) = szDescriptionLnkAbaque
                iSubItem = IncrementInteger(iSubItem)
                
                ' type entite
                'itmadd.SubItems(iSubItem) = szTypeLnkAbaque
                'iSubItem = IncrementInteger(iSubItem)
                
                'coef
                itmadd.SubItems(iSubItem) = usCoef
                iSubItem = IncrementInteger(iSubItem)
            End If
            
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
        
    End If
    fMainForm.sbStatusBar.Panels(1).Text = DllLoadResString(CLng(5092)) & CHAINE_ESPACE & cpt

End Sub

Sub InitListeLnkContexte()
Dim iIndex As Integer

    'clear des entetes de colonnes
    'lvListView.ColumnHeaders.Clear
    ClearListe
    
    iIndex = 0
    
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5006))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5007))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5072))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5228))
    
    For iIndex = 1 To MAX_COL_TAB_PROJECT
        Me.lvListView.ColumnHeaders.Item(iIndex).Width = G_TabProjets(G_IndProjetSelect).sColumnProject(G_TabProjets(G_IndProjetSelect).TypeNoeud).iSize(iIndex)
    Next iIndex
    
End Sub

Sub MajListeLnkContexte()
Dim Texte As String
Dim itmadd As ListItem
Dim VntTempo As Variant
Dim cpt As Integer
Dim i As Integer
Dim IDContexte As Long
Dim cptTotal As Integer
Dim IDLNKContexte As Long
Dim TypeLnkContexte As Integer
Dim rstTmp As Recordset
Dim szMnemoLnkContexte As String
Dim szDescriptionLnkContexte As String
Dim szTypeLnkContexte As String
Dim usTypeDonneeLnkContexte As Integer
Dim iSubItem As Integer
Dim szNomEq As String
Dim lIDEq As Long

    'recuperer l'id de l'UF select.
    Texte = "SELECT * FROM " & TABLE_CONTEXTE & " WHERE " & _
            COL_MNEMO_CONTEXTE & "='" & tvTreeView.SelectedItem & "'"
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    IDContexte = 0
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        IDContexte = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_CONTEXTE)
    End If
    
    'clear des colones
    lvListView.ListItems.Clear
    G_TabProjets(G_IndProjetSelect).usCptIDListe = 0
    
    'Selectionner dans la table LNKContexte les lnk appartenant au Contexte Select.
    Texte = "SELECT * FROM " & TABLE_LNKCONTEXTE & " WHERE " _
            & COL_IDSOURCE_LNKCONTEXTE & "=" & IDContexte
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cptTotal = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cptTotal > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        cptTotal = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        ReDim M_TabLnkContexte(cptTotal)
        ReDim G_TabProjets(G_IndProjetSelect).TabIDType(cptTotal + 1)
        M_CptLnkContexte = cptTotal
        G_TabProjets(G_IndProjetSelect).usCptIDListe = cptTotal + 1
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        For i = 1 To cptTotal
            'id lnk
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDDESTI_LNKCONTEXTE)
            If IsNull(VntTempo) Then
                IDLNKContexte = 0
            Else
                IDLNKContexte = CLng(VntTempo)
            End If
            M_TabLnkContexte(i).usIdType = IDLNKContexte
            G_TabProjets(G_IndProjetSelect).TabIDType(i - 1).lID = IDLNKContexte
            'type lnk
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPEDESTI_LNKCONTEXTE)
            If IsNull(VntTempo) Then
                TypeLnkContexte = 0
            Else
                TypeLnkContexte = CInt(VntTempo)
            End If
            M_TabLnkContexte(i).usType = TypeLnkContexte
            G_TabProjets(G_IndProjetSelect).TabIDType(i - 1).usType = TypeLnkContexte
            szNomEq = CHAINE_VIDE
            lIDEq = 0
            
            'suivant le type de lnk
            Select Case TypeLnkContexte
                Case DEVIO_CHANNEL_INTERFACE
                    Texte = "SELECT * FROM " & TABLE_INTERFCANAL & " WHERE " _
                            & COL_ID_INTERFCANAL & "=" & IDLNKContexte
                    Set rstTmp = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = rstTmp.RecordCount
                    If (cpt > 0) Then
                        rstTmp.MoveLast
                        'Mnemo
                        VntTempo = rstTmp(COL_MNEMO_INTERFCANAL)
                        If IsNull(VntTempo) Then
                            szMnemoLnkContexte = CHAINE_VIDE
                        Else
                            szMnemoLnkContexte = CStr(VntTempo)
                        End If
                        G_TabProjets(G_IndProjetSelect).TabIDType(i - 1).szMnemo = szMnemoLnkContexte
                        'Description
                        VntTempo = rstTmp(COL_DESCRIPTION_INTERFCANAL)
                        If IsNull(VntTempo) Then
                            szDescriptionLnkContexte = CHAINE_VIDE
                        Else
                            szDescriptionLnkContexte = CStr(VntTempo)
                        End If
                        'type d'entite
                        szTypeLnkContexte = DllLoadResString(CLng(5043))
                    End If
                Case DEVIO_CHANNEL_PARAMETERS
                    Texte = "SELECT * FROM " & TABLE_PARAMCANAL & " WHERE " _
                            & COL_ID_PARAMCANAL & "=" & IDLNKContexte
                    Set rstTmp = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = rstTmp.RecordCount
                    If (cpt > 0) Then
                        rstTmp.MoveLast
                        'Mnemo
                        VntTempo = rstTmp(COL_MNEMO_PARAMCANAL)
                        If IsNull(VntTempo) Then
                            szMnemoLnkContexte = CHAINE_VIDE
                        Else
                            szMnemoLnkContexte = CStr(VntTempo)
                        End If
                        G_TabProjets(G_IndProjetSelect).TabIDType(i - 1).szMnemo = szMnemoLnkContexte
                        'Description
                        VntTempo = rstTmp(COL_DESCRIPTION_PARAMCANAL)
                        If IsNull(VntTempo) Then
                            szDescriptionLnkContexte = CHAINE_VIDE
                        Else
                            szDescriptionLnkContexte = CStr(VntTempo)
                        End If
                        'type d'entite
                        szTypeLnkContexte = DllLoadResString(CLng(5053))
                    End If
                Case DEVIO_BOARD
                    Texte = "SELECT * FROM " & TABLE_CARTES & " WHERE " _
                            & COL_ID_CARTES & "=" & IDLNKContexte
                    Set rstTmp = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = rstTmp.RecordCount
                    If (cpt > 0) Then
                        rstTmp.MoveLast
                        'Mnemo
                        VntTempo = rstTmp(COL_MNEMO_CARTES)
                        If IsNull(VntTempo) Then
                            szMnemoLnkContexte = CHAINE_VIDE
                        Else
                            szMnemoLnkContexte = CStr(VntTempo)
                        End If
                        G_TabProjets(G_IndProjetSelect).TabIDType(i - 1).szMnemo = szMnemoLnkContexte
                        'Description
                        VntTempo = rstTmp(COL_DESCRIPTION_CARTES)
                        If IsNull(VntTempo) Then
                            szDescriptionLnkContexte = CHAINE_VIDE
                        Else
                            szDescriptionLnkContexte = CStr(VntTempo)
                        End If
                        'type d'entite
                        szTypeLnkContexte = DllLoadResString(CLng(5019))
                    End If
                Case DEVIO_CHANNEL
                    Texte = "SELECT * FROM " & TABLE_CANAL & " WHERE " _
                            & COL_ID_CANAL & "=" & IDLNKContexte
                    Set rstTmp = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = rstTmp.RecordCount
                    If (cpt > 0) Then
                        rstTmp.MoveLast
                        'Mnemo
                        VntTempo = rstTmp(COL_MNEMO_CANAL)
                        If IsNull(VntTempo) Then
                            szMnemoLnkContexte = CHAINE_VIDE
                        Else
                            szMnemoLnkContexte = CStr(VntTempo)
                        End If
                        G_TabProjets(G_IndProjetSelect).TabIDType(i - 1).szMnemo = szMnemoLnkContexte
                        'Description
                        VntTempo = rstTmp(COL_DESCRIPTION_CANAL)
                        If IsNull(VntTempo) Then
                            szDescriptionLnkContexte = CHAINE_VIDE
                        Else
                            szDescriptionLnkContexte = CStr(VntTempo)
                        End If
                        'type d'entite
                        szTypeLnkContexte = DllLoadResString(CLng(5062))
                    End If
                Case DEVIO_EQUIPMENT_INTERFACE
                    Texte = "SELECT * FROM " & TABLE_INTERFEQ & " WHERE " _
                            & COL_ID_INTERFEQ & "=" & IDLNKContexte
                    Set rstTmp = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = rstTmp.RecordCount
                    If (cpt > 0) Then
                        rstTmp.MoveLast
                        'Mnemo
                        VntTempo = rstTmp(COL_MNEMO_INTERFEQ)
                        If IsNull(VntTempo) Then
                            szMnemoLnkContexte = CHAINE_VIDE
                        Else
                            szMnemoLnkContexte = CStr(VntTempo)
                        End If
                        G_TabProjets(G_IndProjetSelect).TabIDType(i - 1).szMnemo = szMnemoLnkContexte
                        'Description
                        VntTempo = rstTmp(COL_DESCRIPTION_INTERFEQ)
                        If IsNull(VntTempo) Then
                            szDescriptionLnkContexte = CHAINE_VIDE
                        Else
                            szDescriptionLnkContexte = CStr(VntTempo)
                        End If
                        'type d'entite
                        szTypeLnkContexte = DllLoadResString(CLng(5071))
                    End If
                    
                Case DEVIO_EQUIPMENT
                    Texte = "SELECT * FROM " & TABLE_EQ & " WHERE " _
                            & COL_ID_EQ & "=" & IDLNKContexte
                    Set rstTmp = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = rstTmp.RecordCount
                    If (cpt > 0) Then
                        rstTmp.MoveLast
                        'Mnemo
                        VntTempo = rstTmp(COL_MNEMO_EQ)
                        If IsNull(VntTempo) Then
                            szMnemoLnkContexte = CHAINE_VIDE
                        Else
                            szMnemoLnkContexte = CStr(VntTempo)
                        End If
                        G_TabProjets(G_IndProjetSelect).TabIDType(i - 1).szMnemo = szMnemoLnkContexte
                        'Description
                        VntTempo = rstTmp(COL_DESCRIPTION_EQ)
                        If IsNull(VntTempo) Then
                            szDescriptionLnkContexte = CHAINE_VIDE
                        Else
                            szDescriptionLnkContexte = CStr(VntTempo)
                        End If
                        'type d'entite
                        szTypeLnkContexte = DllLoadResString(CLng(5072))
                    End If
                    
                Case DEVIO_BLOC
                    Texte = "SELECT * FROM " & TABLE_BLOCS & " WHERE " _
                            & COL_ID_BLOCS & "=" & IDLNKContexte
                    Set rstTmp = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = rstTmp.RecordCount
                    If (cpt > 0) Then
                        rstTmp.MoveLast
                        'Mnemo
                        VntTempo = rstTmp(COL_MNEMO_BLOCS)
                        If IsNull(VntTempo) Then
                            szMnemoLnkContexte = CHAINE_VIDE
                        Else
                            szMnemoLnkContexte = CStr(VntTempo)
                        End If
                        G_TabProjets(G_IndProjetSelect).TabIDType(i - 1).szMnemo = szMnemoLnkContexte
                        'Description
                        VntTempo = rstTmp(COL_DESCRIPTION_BLOCS)
                        If IsNull(VntTempo) Then
                            szDescriptionLnkContexte = CHAINE_VIDE
                        Else
                            szDescriptionLnkContexte = CStr(VntTempo)
                        End If
                        'ID Eq
                        VntTempo = rstTmp(COL_IDEQ_BLOCS)
                        If IsNull(VntTempo) Then
                            lIDEq = 0
                        Else
                            lIDEq = CLng(VntTempo)
                        End If
                        'type d'entite
                        szTypeLnkContexte = DllLoadResString(CLng(5084))
                    End If
                    
                Case DEVIO_DATA_DAY_TIME
                    Texte = "SELECT * FROM " & TABLE_DATATION & " WHERE " _
                            & COL_ID_DATATION & "=" & IDLNKContexte
                    Set rstTmp = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = rstTmp.RecordCount
                    If (cpt > 0) Then
                        rstTmp.MoveLast
                        'Mnemo
                        VntTempo = rstTmp(COL_MNEMO_DATATION)
                        If IsNull(VntTempo) Then
                            szMnemoLnkContexte = CHAINE_VIDE
                        Else
                            szMnemoLnkContexte = CStr(VntTempo)
                        End If
                        G_TabProjets(G_IndProjetSelect).TabIDType(i - 1).szMnemo = szMnemoLnkContexte
                        'Description
                        VntTempo = rstTmp(COL_DESCRIPTION_DATATION)
                        If IsNull(VntTempo) Then
                            szDescriptionLnkContexte = CHAINE_VIDE
                        Else
                            szDescriptionLnkContexte = CStr(VntTempo)
                        End If
                        'ID Eq
                        VntTempo = rstTmp(COL_IDEQ_DATATION)
                        If IsNull(VntTempo) Then
                            lIDEq = 0
                        Else
                            lIDEq = CLng(VntTempo)
                        End If
                        'type d'entite
                        szTypeLnkContexte = DllLoadResString(CLng(5244))
                    End If
                    
                Case DEVIO_DATA_HISTORICAL
                    Texte = "SELECT * FROM " & TABLE_HISTO & " WHERE " _
                            & COL_ID_HISTO & "=" & IDLNKContexte
                    Set rstTmp = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = rstTmp.RecordCount
                    If (cpt > 0) Then
                        rstTmp.MoveLast
                        'Mnemo
                        VntTempo = rstTmp(COL_MNEMO_HISTO)
                        If IsNull(VntTempo) Then
                            szMnemoLnkContexte = CHAINE_VIDE
                        Else
                            szMnemoLnkContexte = CStr(VntTempo)
                        End If
                        G_TabProjets(G_IndProjetSelect).TabIDType(i - 1).szMnemo = szMnemoLnkContexte
                        'Description
                        VntTempo = rstTmp(COL_DESCRIPTION_HISTO)
                        If IsNull(VntTempo) Then
                            szDescriptionLnkContexte = CHAINE_VIDE
                        Else
                            szDescriptionLnkContexte = CStr(VntTempo)
                        End If
                        'ID Eq
                        VntTempo = rstTmp(COL_IDEQ_HISTO)
                        If IsNull(VntTempo) Then
                            lIDEq = 0
                        Else
                            lIDEq = CLng(VntTempo)
                        End If
                        'type d'entite
                        szTypeLnkContexte = DllLoadResString(CLng(5096))
                    End If
                    
                Case DEVIO_DATA_FILE
                    Texte = "SELECT * FROM " & TABLE_FICHIERS & " WHERE " _
                            & COL_ID_FICHIERS & "=" & IDLNKContexte
                    Set rstTmp = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = rstTmp.RecordCount
                    If (cpt > 0) Then
                        rstTmp.MoveLast
                        'Mnemo
                        VntTempo = rstTmp(COL_MNEMO_FICHIERS)
                        If IsNull(VntTempo) Then
                            szMnemoLnkContexte = CHAINE_VIDE
                        Else
                            szMnemoLnkContexte = CStr(VntTempo)
                        End If
                        G_TabProjets(G_IndProjetSelect).TabIDType(i - 1).szMnemo = szMnemoLnkContexte
                        'Description
                        VntTempo = rstTmp(COL_DESCRIPTION_FICHIERS)
                        If IsNull(VntTempo) Then
                            szDescriptionLnkContexte = CHAINE_VIDE
                        Else
                            szDescriptionLnkContexte = CStr(VntTempo)
                        End If
                        'ID Eq
                        VntTempo = rstTmp(COL_IDEQ_FICHIERS)
                        If IsNull(VntTempo) Then
                            lIDEq = 0
                        Else
                            lIDEq = CLng(VntTempo)
                        End If
                        'type d'entite
                        szTypeLnkContexte = DllLoadResString(CLng(5097))
                    End If
                Case DEVIO_DATA_PHYSICAL
                    Texte = "SELECT * FROM " & TABLE_VARPHYSI & " WHERE " _
                            & COL_ID_VARPHYSI & "=" & IDLNKContexte
                    Set rstTmp = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = rstTmp.RecordCount
                    If (cpt > 0) Then
                        rstTmp.MoveLast
                        'Mnemo
                        VntTempo = rstTmp(COL_MNEMO_VARPHYSI)
                        If IsNull(VntTempo) Then
                            szMnemoLnkContexte = CHAINE_VIDE
                        Else
                            szMnemoLnkContexte = CStr(VntTempo)
                        End If
                        G_TabProjets(G_IndProjetSelect).TabIDType(i - 1).szMnemo = szMnemoLnkContexte
                        'Description
                        VntTempo = rstTmp(COL_DESCRIPTION_VARPHYSI)
                        If IsNull(VntTempo) Then
                            szDescriptionLnkContexte = CHAINE_VIDE
                        Else
                            szDescriptionLnkContexte = CStr(VntTempo)
                        End If
                        'ID Eq
                        VntTempo = rstTmp(COL_IDEQ_VARPHYSI)
                        If IsNull(VntTempo) Then
                            lIDEq = 0
                        Else
                            lIDEq = CLng(VntTempo)
                        End If
                        'type d'entite
                        szTypeLnkContexte = DllLoadResString(CLng(5101))
                    End If
                Case DEVIO_DATA_LOGICAL
                    Texte = "SELECT * FROM " & TABLE_VARLOG & " WHERE " _
                            & COL_ID_VARLOG & "=" & IDLNKContexte
                    Set rstTmp = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = rstTmp.RecordCount
                    If (cpt > 0) Then
                        rstTmp.MoveLast
                        'Mnemo
                        VntTempo = rstTmp(COL_MNEMO_VARLOG)
                        If IsNull(VntTempo) Then
                            szMnemoLnkContexte = CHAINE_VIDE
                        Else
                            szMnemoLnkContexte = CStr(VntTempo)
                        End If
                        G_TabProjets(G_IndProjetSelect).TabIDType(i - 1).szMnemo = szMnemoLnkContexte
                        'Description
                        VntTempo = rstTmp(COL_DESCRIPTION_VARLOG)
                        If IsNull(VntTempo) Then
                            szDescriptionLnkContexte = CHAINE_VIDE
                        Else
                            szDescriptionLnkContexte = CStr(VntTempo)
                        End If
                        'ID Eq
                        VntTempo = rstTmp(COL_IDEQ_VARLOG)
                        If IsNull(VntTempo) Then
                            lIDEq = 0
                        Else
                            lIDEq = CLng(VntTempo)
                        End If
                        'type d'entite
                        szTypeLnkContexte = DllLoadResString(CLng(5100))
                    End If
                
                Case DEVIO_DATA_ALARM
                    Texte = "SELECT * FROM " & TABLE_VARALARM & " WHERE " _
                            & COL_ID_VARALARM & "=" & IDLNKContexte
                    Set rstTmp = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = rstTmp.RecordCount
                    If (cpt > 0) Then
                        rstTmp.MoveLast
                        'Mnemo
                        VntTempo = rstTmp(COL_MNEMO_VARALARM)
                        If IsNull(VntTempo) Then
                            szMnemoLnkContexte = CHAINE_VIDE
                        Else
                            szMnemoLnkContexte = CStr(VntTempo)
                        End If
                        G_TabProjets(G_IndProjetSelect).TabIDType(i - 1).szMnemo = szMnemoLnkContexte
                        'Description
                        VntTempo = rstTmp(COL_DESCRIPTION_VARALARM)
                        If IsNull(VntTempo) Then
                            szDescriptionLnkContexte = CHAINE_VIDE
                        Else
                            szDescriptionLnkContexte = CStr(VntTempo)
                        End If
                        'ID Eq
                        VntTempo = rstTmp(COL_IDEQ_VARALARM)
                        If IsNull(VntTempo) Then
                            lIDEq = 0
                        Else
                            lIDEq = CLng(VntTempo)
                        End If
                        'type d'entite
                        szTypeLnkContexte = DllLoadResString(CLng(5112))
                    End If
    
                Case DEVIO_DATA_COUNTER
                    Texte = "SELECT * FROM " & TABLE_VARCOMPTEUR & " WHERE " _
                            & COL_ID_VARCOMPTEUR & "=" & IDLNKContexte
                    Set rstTmp = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = rstTmp.RecordCount
                    If (cpt > 0) Then
                        rstTmp.MoveLast
                        'Mnemo
                        VntTempo = rstTmp(COL_MNEMO_VARCOMPTEUR)
                        If IsNull(VntTempo) Then
                            szMnemoLnkContexte = CHAINE_VIDE
                        Else
                            szMnemoLnkContexte = CStr(VntTempo)
                        End If
                        G_TabProjets(G_IndProjetSelect).TabIDType(i - 1).szMnemo = szMnemoLnkContexte
                        'Description
                        VntTempo = rstTmp(COL_DESCRIPTION_VARCOMPTEUR)
                        If IsNull(VntTempo) Then
                            szDescriptionLnkContexte = CHAINE_VIDE
                        Else
                            szDescriptionLnkContexte = CStr(VntTempo)
                        End If
                        'ID Eq
                        VntTempo = rstTmp(COL_IDEQ_VARCOMPTEUR)
                        If IsNull(VntTempo) Then
                            lIDEq = 0
                        Else
                            lIDEq = CLng(VntTempo)
                        End If
                        'type d'entite
                        szTypeLnkContexte = DllLoadResString(CLng(5102))
                    End If
                Case DEVIO_DATA_CHRONOMETER
                    Texte = "SELECT * FROM " & TABLE_VARCHRONO & " WHERE " _
                            & COL_ID_VARCHRONO & "=" & IDLNKContexte
                    Set rstTmp = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = rstTmp.RecordCount
                    If (cpt > 0) Then
                        rstTmp.MoveLast
                        'Mnemo
                        VntTempo = rstTmp(COL_MNEMO_VARCHRONO)
                        If IsNull(VntTempo) Then
                            szMnemoLnkContexte = CHAINE_VIDE
                        Else
                            szMnemoLnkContexte = CStr(VntTempo)
                        End If
                        G_TabProjets(G_IndProjetSelect).TabIDType(i - 1).szMnemo = szMnemoLnkContexte
                        'Description
                        VntTempo = rstTmp(COL_DESCRIPTION_VARCHRONO)
                        If IsNull(VntTempo) Then
                            szDescriptionLnkContexte = CHAINE_VIDE
                        Else
                            szDescriptionLnkContexte = CStr(VntTempo)
                        End If
                        'ID Eq
                        VntTempo = rstTmp(COL_IDEQ_VARCHRONO)
                        If IsNull(VntTempo) Then
                            lIDEq = 0
                        Else
                            lIDEq = CLng(VntTempo)
                        End If
                        'type d'entite
                        szTypeLnkContexte = DllLoadResString(CLng(5103))
                    End If
                Case DEVIO_INTERPOLATION
                    Texte = "SELECT * FROM " & TABLE_INTERPOLATION & " WHERE " _
                            & COL_ID_INTERPOLATION & "=" & IDLNKContexte
                    Set rstTmp = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = rstTmp.RecordCount
                    If (cpt > 0) Then
                        rstTmp.MoveLast
                        'Mnemo
                        VntTempo = rstTmp(COL_MNEMO_INTERPOLATION)
                        If IsNull(VntTempo) Then
                            szMnemoLnkContexte = CHAINE_VIDE
                        Else
                            szMnemoLnkContexte = CStr(VntTempo)
                        End If
                        G_TabProjets(G_IndProjetSelect).TabIDType(i - 1).szMnemo = szMnemoLnkContexte
                        'Description
                        VntTempo = rstTmp(COL_DESCRIPTION_INTERPOLATION)
                        If IsNull(VntTempo) Then
                            szDescriptionLnkContexte = CHAINE_VIDE
                        Else
                            szDescriptionLnkContexte = CStr(VntTempo)
                        End If
                        'type d'entite
                        szTypeLnkContexte = DllLoadResString(CLng(5304))
                    End If
                    
                Case DEVIO_ABAQUE
                    Texte = "SELECT * FROM " & TABLE_ABAQUE & " WHERE " _
                            & COL_ID_ABAQUE & "=" & IDLNKContexte
                    Set rstTmp = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = rstTmp.RecordCount
                    If (cpt > 0) Then
                        rstTmp.MoveLast
                        'Mnemo
                        VntTempo = rstTmp(COL_MNEMO_ABAQUE)
                        If IsNull(VntTempo) Then
                            szMnemoLnkContexte = CHAINE_VIDE
                        Else
                            szMnemoLnkContexte = CStr(VntTempo)
                        End If
                        G_TabProjets(G_IndProjetSelect).TabIDType(i - 1).szMnemo = szMnemoLnkContexte
                        'Description
                        VntTempo = rstTmp(COL_DESCRIPTION_ABAQUE)
                        If IsNull(VntTempo) Then
                            szDescriptionLnkContexte = CHAINE_VIDE
                        Else
                            szDescriptionLnkContexte = CStr(VntTempo)
                        End If
                        'type d'entite
                        szTypeLnkContexte = DllLoadResString(CLng(5312))
                    End If
                    
                Case DEVIO_TASK
                    Texte = "SELECT * FROM " & TABLE_TACHES & " WHERE " _
                            & COL_ID_TACHES & "=" & IDLNKContexte
                    Set rstTmp = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = rstTmp.RecordCount
                    If (cpt > 0) Then
                        rstTmp.MoveLast
                        'Mnemo
                        VntTempo = rstTmp(COL_MNEMO_TACHES)
                        If IsNull(VntTempo) Then
                            szMnemoLnkContexte = CHAINE_VIDE
                        Else
                            szMnemoLnkContexte = CStr(VntTempo)
                        End If
                        G_TabProjets(G_IndProjetSelect).TabIDType(i - 1).szMnemo = szMnemoLnkContexte
                        'Description
                        VntTempo = rstTmp(COL_DESCRIPTION_TACHES)
                        If IsNull(VntTempo) Then
                            szDescriptionLnkContexte = CHAINE_VIDE
                        Else
                            szDescriptionLnkContexte = CStr(VntTempo)
                        End If
                        'type d'entite
                        szTypeLnkContexte = DllLoadResString(CLng(5259))
                    End If
                Case DEVIO_GROUP
                    Texte = "SELECT * FROM " & TABLE_UF & " WHERE " _
                            & COL_ID_UF & "=" & IDLNKContexte
                    Set rstTmp = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = rstTmp.RecordCount
                    If (cpt > 0) Then
                        rstTmp.MoveLast
                        'Mnemo
                        VntTempo = rstTmp(COL_MNEMO_UF)
                        If IsNull(VntTempo) Then
                            szMnemoLnkContexte = CHAINE_VIDE
                        Else
                            szMnemoLnkContexte = CStr(VntTempo)
                        End If
                        G_TabProjets(G_IndProjetSelect).TabIDType(i - 1).szMnemo = szMnemoLnkContexte
                        'Description
                        VntTempo = rstTmp(COL_DESCRIPTION_UF)
                        If IsNull(VntTempo) Then
                            szDescriptionLnkContexte = CHAINE_VIDE
                        Else
                            szDescriptionLnkContexte = CStr(VntTempo)
                        End If
                        'type d'entite
                        szTypeLnkContexte = DllLoadResString(CLng(5273))
                    End If
                Case DEVIO_CONTEXT
                    Texte = "SELECT * FROM " & TABLE_CONTEXTE & " WHERE " _
                            & COL_ID_CONTEXTE & "=" & IDLNKContexte
                    Set rstTmp = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = rstTmp.RecordCount
                    If (cpt > 0) Then
                        rstTmp.MoveLast
                        'Mnemo
                        VntTempo = rstTmp(COL_MNEMO_CONTEXTE)
                        If IsNull(VntTempo) Then
                            szMnemoLnkContexte = CHAINE_VIDE
                        Else
                            szMnemoLnkContexte = CStr(VntTempo)
                        End If
                        G_TabProjets(G_IndProjetSelect).TabIDType(i - 1).szMnemo = szMnemoLnkContexte
                        'Description
                        VntTempo = rstTmp(COL_DESCRIPTION_CONTEXTE)
                        If IsNull(VntTempo) Then
                            szDescriptionLnkContexte = CHAINE_VIDE
                        Else
                            szDescriptionLnkContexte = CStr(VntTempo)
                        End If
                        'type d'entite
                        szTypeLnkContexte = DllLoadResString(CLng(5294))
                    End If
                    
                Case DEVIO_SCRIPT
                    Texte = "SELECT * FROM " & TABLE_SCRIPT & " WHERE " _
                            & COL_ID_SCRIPT & "=" & IDLNKContexte
                    Set rstTmp = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = rstTmp.RecordCount
                    If (cpt > 0) Then
                        rstTmp.MoveLast
                        'Mnemo
                        VntTempo = rstTmp(COL_MNEMO_SCRIPT)
                        If IsNull(VntTempo) Then
                            szMnemoLnkContexte = CHAINE_VIDE
                        Else
                            szMnemoLnkContexte = CStr(VntTempo)
                        End If
                        G_TabProjets(G_IndProjetSelect).TabIDType(i - 1).szMnemo = szMnemoLnkContexte
                        'Description
                        VntTempo = rstTmp(COL_DESCRIPTION_SCRIPT)
                        If IsNull(VntTempo) Then
                            szDescriptionLnkContexte = CHAINE_VIDE
                        Else
                            szDescriptionLnkContexte = CStr(VntTempo)
                        End If
                        'type d'entite
                        szTypeLnkContexte = DllLoadResString(CLng(5254))
                    End If
                    
                Case Else
                    'type donnees
                    Texte = "SELECT * FROM " & TABLE_DONNEES & " WHERE " _
                            & COL_ID_DONNEES & "=" & IDLNKContexte
                    Set rstTmp = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = rstTmp.RecordCount
                    If (cpt > 0) Then
                        rstTmp.MoveLast
                        'Mnemo
                        VntTempo = rstTmp(COL_MNEMO_DONNEES)
                        If IsNull(VntTempo) Then
                            szMnemoLnkContexte = CHAINE_VIDE
                        Else
                            szMnemoLnkContexte = CStr(VntTempo)
                        End If
                        G_TabProjets(G_IndProjetSelect).TabIDType(i - 1).szMnemo = szMnemoLnkContexte
                        'type de donnée
                        VntTempo = rstTmp(COL_TYPE_DONNEES)
                        If IsNull(VntTempo) Then
                            usTypeDonneeLnkContexte = 0
                        Else
                            usTypeDonneeLnkContexte = CInt(VntTempo)
                        End If
                        M_TabLnkContexte(i).usType = usTypeDonneeLnkContexte
                        'Description
                        VntTempo = rstTmp(COL_DESCRIPTION_DONNEES)
                        If IsNull(VntTempo) Then
                            szDescriptionLnkContexte = CHAINE_VIDE
                        Else
                            szDescriptionLnkContexte = CStr(VntTempo)
                        End If
                        'ID Eq
                        VntTempo = rstTmp(COL_IDEQ_DONNEES)
                        If IsNull(VntTempo) Then
                            lIDEq = 0
                        Else
                            lIDEq = CLng(VntTempo)
                        End If
                        'suivant le type de donnees
                        Select Case usTypeDonneeLnkContexte
                            Case DEVIO_DATA_BOOL
                                szTypeLnkContexte = DllLoadResString(CLng(5275))
                            Case DEVIO_DATA_BYTE
                                szTypeLnkContexte = DllLoadResString(CLng(5286))
                            Case DEVIO_DATA_CHAR
                                szTypeLnkContexte = DllLoadResString(CLng(5276))
                            Case DEVIO_DATA_UCHAR
                                szTypeLnkContexte = DllLoadResString(CLng(5277))
                            Case DEVIO_DATA_SHORT
                                szTypeLnkContexte = DllLoadResString(CLng(5278))
                            Case DEVIO_DATA_USHORT
                                szTypeLnkContexte = DllLoadResString(CLng(5279))
                            Case DEVIO_DATA_INT
                                szTypeLnkContexte = DllLoadResString(CLng(5280))
                            Case DEVIO_DATA_UINT
                                szTypeLnkContexte = DllLoadResString(CLng(5281))
                            Case DEVIO_DATA_LONG
                                szTypeLnkContexte = DllLoadResString(CLng(5282))
                            Case DEVIO_DATA_ULONG
                                szTypeLnkContexte = DllLoadResString(CLng(5283))
                            Case DEVIO_DATA_FLOAT
                                szTypeLnkContexte = DllLoadResString(CLng(5284))
                            Case DEVIO_DATA_DOUBLE
                                szTypeLnkContexte = DllLoadResString(CLng(5285))
                            Case DEVIO_DATA_ARRAY
                                szTypeLnkContexte = DllLoadResString(CLng(5288))
                            Case DEVIO_DATA_STRUCTURE
                                szTypeLnkContexte = DllLoadResString(CLng(5289))
                            Case DEVIO_DATA_STRING
                                szTypeLnkContexte = DllLoadResString(CLng(5290))
                                
                        End Select
                               
                    End If
                
            End Select
            'renseigne la ligne
            If (szMnemoLnkContexte <> CHAINE_VIDE) Then
                iSubItem = 0
                
                'Mnemo
                Set itmadd = lvListView.ListItems.Add(Text:=CStr(szMnemoLnkContexte))
                iSubItem = IncrementInteger(iSubItem)
                
                M_TabLnkContexte(i).szMnemo = szMnemoLnkContexte
                
                'description
                itmadd.SubItems(iSubItem) = szDescriptionLnkContexte
                iSubItem = IncrementInteger(iSubItem)
                
                'nom eq
                If (lIDEq > 0) Then
                    szNomEq = RenseigneNomEq(lIDEq)
                End If
                M_TabLnkContexte(i).szNomEq = szNomEq
                G_TabProjets(G_IndProjetSelect).TabIDType(i - 1).szNomEq = szNomEq
                itmadd.SubItems(iSubItem) = szNomEq
                iSubItem = IncrementInteger(iSubItem)
                
                ' type entite
                itmadd.SubItems(iSubItem) = szTypeLnkContexte
                iSubItem = IncrementInteger(iSubItem)
            End If
            
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
        '@@ BG 28 07 2005
        'on met le ctx en cours de traitement dans le tableau TabIDType
        'pour ne pas l'afficher dans la fenetre selection entite
        G_TabProjets(G_IndProjetSelect).TabIDType(cptTotal).lID = IDContexte
        G_TabProjets(G_IndProjetSelect).TabIDType(cptTotal).usType = DEVIO_CONTEXT
    Else
        'allocation pour le contexte en cours de traitement
        ReDim G_TabProjets(G_IndProjetSelect).TabIDType(1)
        G_TabProjets(G_IndProjetSelect).usCptIDListe = 1
    
        'on met le ctx en cours de traitement dans le tableau TabIDType
        'pour ne pas l'afficher dans la fenetre selection entite
        G_TabProjets(G_IndProjetSelect).TabIDType(0).lID = IDContexte
        G_TabProjets(G_IndProjetSelect).TabIDType(0).usType = DEVIO_CONTEXT
    End If
    fMainForm.sbStatusBar.Panels(1).Text = DllLoadResString(CLng(5092)) & CHAINE_ESPACE & cptTotal

End Sub

Sub InitListeLnkBloc()
Dim iIndex As Integer

    'clear des entetes de colonnes
    ClearListe
    
    iIndex = 0
    
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5006))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5007))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5008))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5524) 'Param
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5085))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5228))
    'Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5525) 'Période
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5516) 'Evts
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5512) 'SNMP
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5513) 'OPC
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5514) 'DDE
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5515) 'Archives
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5517) 'Demarrage
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5245))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5246))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5247))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5248))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5249))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5250))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5251))
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(CLng(5252))
    
    For iIndex = 1 To MAX_COL_TAB_PROJECT
        Me.lvListView.ColumnHeaders.Item(iIndex).Width = G_TabProjets(G_IndProjetSelect).sColumnProject(G_TabProjets(G_IndProjetSelect).TypeNoeud).iSize(iIndex)
    Next iIndex
    
End Sub

Sub MajListeLnkBloc()
Dim szDescriptionLnkBloc As String
Dim szAdresseLnkBloc(8) As String
Dim szParametersLnkBloc As String
Dim szPeriodeLnkBloc As String
Dim szTypeIOLnkBloc As String
Dim szTypeLnkBloc As String
Dim szMnemoLnkBloc  As String
Dim szEvt As String
Dim szSnmp As String
Dim szOpc As String
Dim szDde As String
Dim szArchive As String
Dim szStart As String
Dim CptDonnees As Long
Dim CptFichier As Long
Dim CptDatation As Long
Dim Texte As String
Dim itmadd As ListItem
Dim VntTempo As Variant
Dim cpt As Integer
Dim i As Integer
Dim IDBloc As Long
Dim lIDDonnees As Long
Dim lIDFichier As Long
Dim lIDDatation As Long
Dim usTypeIOLnkBloc As Integer
Dim usTypeLnkBloc As Integer
Dim iSubItem As Integer

    CptDonnees = 0
    CptFichier = 0
    CptDatation = 0
    G_TabProjets(G_IndProjetSelect).usCptIDListe = 0
    'recuperer l'id du bloc select.
    Texte = "SELECT * FROM " & TABLE_BLOCS & " WHERE " & _
            COL_MNEMO_BLOCS & "='" & tvTreeView.SelectedItem & "'" _
            & " AND " & COL_IDEQ_BLOCS & "=" & G_TabProjets(G_IndProjetSelect).lIDEq
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    IDBloc = 0
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        IDBloc = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_BLOCS)
        G_TabProjets(G_IndProjetSelect).lIDBloc = IDBloc
        G_TabProjets(G_IndProjetSelect).usTypeIOBloc = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IOTYPE_BLOCS)
    End If
    
    'recupere le mnemo de l'eq
    Texte = "SELECT * FROM " & TABLE_EQ & " WHERE " & _
            COL_ID_EQ & "=" & G_TabProjets(G_IndProjetSelect).lIDEq
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).szNomEq = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_EQ)
    End If
    
    'clear des colones
    lvListView.ListItems.Clear
    
    'Recuperer dans la table donnees les donnees appartenant au bloc Select.
    Texte = "SELECT * FROM " & TABLE_DONNEES & " WHERE " _
            & COL_IDBLOC_DONNEES & "=" & IDBloc
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    CptDonnees = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (CptDonnees > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        CptDonnees = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        ReDim G_TabProjets(G_IndProjetSelect).TabIDType(CptDonnees)
        G_TabProjets(G_IndProjetSelect).usCptIDListe = CptDonnees
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        For i = 1 To CptDonnees
            'ID
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_DONNEES)
            If IsNull(VntTempo) Then
                lIDDonnees = 0
            Else
                lIDDonnees = CLng(VntTempo)
            End If
            G_TabProjets(G_IndProjetSelect).TabIDType(i - 1).lID = lIDDonnees
            
            'Mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_DONNEES)
            If IsNull(VntTempo) Then
                szMnemoLnkBloc = CHAINE_VIDE
            Else
                szMnemoLnkBloc = CStr(VntTempo)
            End If
            G_TabProjets(G_IndProjetSelect).TabIDType(i - 1).szMnemo = szMnemoLnkBloc
            
            'Description
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_DONNEES)
            If IsNull(VntTempo) Then
                szDescriptionLnkBloc = CHAINE_VIDE
            Else
                szDescriptionLnkBloc = CStr(VntTempo)
            End If
            
            'adresse
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_DONNEES)
            If IsNull(VntTempo) Then
                szAdresseLnkBloc(0) = CHAINE_VIDE
            Else
                szAdresseLnkBloc(0) = CStr(VntTempo)
            End If
            
            'param
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_DONNEES)
            If IsNull(VntTempo) Then
                szParametersLnkBloc = CHAINE_VIDE
            Else
                szParametersLnkBloc = CStr(VntTempo)
            End If
            
            'type IO
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IOTYPE_DONNEES)
            If IsNull(VntTempo) Then
                usTypeIOLnkBloc = 0
            Else
                usTypeIOLnkBloc = CInt(VntTempo)
            End If
            G_TabProjets(G_IndProjetSelect).TabIDType(i - 1).usIOType = usTypeIOLnkBloc
            
            'suivant le type IO
            Select Case usTypeIOLnkBloc
                Case TYPE_E
                    szTypeIOLnkBloc = DllLoadResString(CLng(5081))
                Case TYPE_S
                    szTypeIOLnkBloc = DllLoadResString(CLng(5082))
                Case TYPE_ES
                    szTypeIOLnkBloc = DllLoadResString(CLng(5083))
            End Select
            
            'type de donnée
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_DONNEES)
            If IsNull(VntTempo) Then
                usTypeLnkBloc = 0
            Else
                usTypeLnkBloc = CInt(VntTempo)
            End If
            G_TabProjets(G_IndProjetSelect).TabIDType(i - 1).usType = usTypeLnkBloc
            
            'suivant le type de donnees
            Select Case usTypeLnkBloc
                Case DEVIO_DATA_BOOL
                    szTypeLnkBloc = DllLoadResString(CLng(5275))
                Case DEVIO_DATA_BYTE
                    szTypeLnkBloc = DllLoadResString(CLng(5286))
                Case DEVIO_DATA_CHAR
                    szTypeLnkBloc = DllLoadResString(CLng(5276))
                Case DEVIO_DATA_UCHAR
                    szTypeLnkBloc = DllLoadResString(CLng(5277))
                Case DEVIO_DATA_SHORT
                    szTypeLnkBloc = DllLoadResString(CLng(5278))
                Case DEVIO_DATA_USHORT
                    szTypeLnkBloc = DllLoadResString(CLng(5279))
                Case DEVIO_DATA_INT
                    szTypeLnkBloc = DllLoadResString(CLng(5280))
                Case DEVIO_DATA_UINT
                    szTypeLnkBloc = DllLoadResString(CLng(5281))
                Case DEVIO_DATA_LONG
                    szTypeLnkBloc = DllLoadResString(CLng(5282))
                Case DEVIO_DATA_ULONG
                    szTypeLnkBloc = DllLoadResString(CLng(5283))
                Case DEVIO_DATA_FLOAT
                    szTypeLnkBloc = DllLoadResString(CLng(5284))
                Case DEVIO_DATA_DOUBLE
                    szTypeLnkBloc = DllLoadResString(CLng(5285))
                Case DEVIO_DATA_ARRAY
                    szTypeLnkBloc = DllLoadResString(CLng(5288))
                Case DEVIO_DATA_STRUCTURE
                    szTypeLnkBloc = DllLoadResString(CLng(5289))
                Case DEVIO_DATA_STRING
                    szTypeLnkBloc = DllLoadResString(CLng(5290))
                    
            End Select
            
            'periode
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PERIODE_DONNEES)
            If IsNull(VntTempo) Then
                szPeriodeLnkBloc = CHAINE_VIDE
            Else
                szPeriodeLnkBloc = CStr(VntTempo)
            End If
            
            'Evt
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_DONNEES)
            If IsNull(VntTempo) Then
                szEvt = CHAINE_VIDE
            Else
                szEvt = CStr(VntTempo)
            End If
            
            'SNMP
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_DONNEES)
            If IsNull(VntTempo) Then
                szSnmp = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    szSnmp = DllLoadResString(5512)
                Else
                    szSnmp = CHAINE_VIDE
                End If
            End If
            
            'OPC
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_DONNEES)
            If IsNull(VntTempo) Then
                szOpc = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    szOpc = DllLoadResString(5513)
                Else
                    szOpc = CHAINE_VIDE
                End If
            End If
            
            'DDE
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_DONNEES)
            If IsNull(VntTempo) Then
                szDde = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    szDde = DllLoadResString(5514)
                Else
                    szDde = CHAINE_VIDE
                End If
            End If
            
            'Arch
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_DONNEES)
            If IsNull(VntTempo) Then
                szArchive = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    szArchive = DllLoadResString(5515)
                Else
                    szArchive = CHAINE_VIDE
                End If
            End If
            
            'Demarrage
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEM_DONNEES)
            If IsNull(VntTempo) Then
                szStart = CHAINE_VIDE
            Else
                Select Case VntTempo
                Case 0
                    'chaud
                    szStart = DllLoadResString(5518)
                Case 1
                    'froid
                    szStart = DllLoadResString(5519)
                Case 2
                    'valeur initiale
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEMVALINIT_DONNEES)
                    If IsNull(VntTempo) Then
                        szStart = DllLoadResString(5520)
                    Else
                        szStart = DllLoadResString(5520) & CStr(VntTempo)
                    End If
                    
                Case Else
                    szStart = CHAINE_VIDE
                End Select
            End If
            
            'renseigne la ligne
            If (szMnemoLnkBloc <> CHAINE_VIDE) Then
                'Mnemo
                'Set itmadd = lvListView.ListItems.Add(Text:=CStr(szMnemoLnkBloc))
                'description
                'itmadd.SubItems(1) = szDescriptionLnkBloc
                'adresse
                'itmadd.SubItems(2) = szAdresseLnkBloc
                'type IO
                'itmadd.SubItems(3) = szTypeIOLnkBloc
                ' type entite
                'itmadd.SubItems(4) = szTypeLnkBloc
                
                iSubItem = 0
                
                'Mnemo
                Set itmadd = lvListView.ListItems.Add(Text:=CStr(szMnemoLnkBloc))
                iSubItem = IncrementInteger(iSubItem)
                
                'description
                itmadd.SubItems(iSubItem) = szDescriptionLnkBloc
                iSubItem = IncrementInteger(iSubItem)
                
                'adresse
                itmadd.SubItems(iSubItem) = szAdresseLnkBloc(0)
                iSubItem = IncrementInteger(iSubItem)
                
                'param
                itmadd.SubItems(iSubItem) = szParametersLnkBloc
                iSubItem = IncrementInteger(iSubItem)
                
                'type IO
                itmadd.SubItems(iSubItem) = szTypeIOLnkBloc
                iSubItem = IncrementInteger(iSubItem)
                
                ' type entite
                itmadd.SubItems(iSubItem) = szTypeLnkBloc
                iSubItem = IncrementInteger(iSubItem)
                
                'periode
                'itmadd.SubItems(iSubItem) = szPeriodeLnkBloc
                'iSubItem = IncrementInteger(iSubItem)
                
                'Evt
                itmadd.SubItems(iSubItem) = szEvt
                iSubItem = IncrementInteger(iSubItem)
                
                'SNMP
                itmadd.SubItems(iSubItem) = szSnmp
                iSubItem = IncrementInteger(iSubItem)
                
                'OPC
                itmadd.SubItems(iSubItem) = szOpc
                iSubItem = IncrementInteger(iSubItem)
                
                'DDE
                itmadd.SubItems(iSubItem) = szDde
                iSubItem = IncrementInteger(iSubItem)
                
                'Arch
                itmadd.SubItems(iSubItem) = szArchive
                iSubItem = IncrementInteger(iSubItem)
                
                'Demarrage
                itmadd.SubItems(iSubItem) = szStart
                iSubItem = IncrementInteger(iSubItem)
                
            End If
            
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
    End If
    
    'Recuperer dans la table fichier les elts appartenant au bloc Select.
    Texte = "SELECT * FROM " & TABLE_FICHIERS & " WHERE " _
            & COL_IDBLOC_FICHIERS & "=" & IDBloc
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    CptFichier = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (CptFichier > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        CptFichier = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).usCptIDListe = G_TabProjets(G_IndProjetSelect).usCptIDListe + CptFichier
        ReDim Preserve G_TabProjets(G_IndProjetSelect).TabIDType(G_TabProjets(G_IndProjetSelect).usCptIDListe)
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        For i = 1 To CptFichier
            'ID
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_FICHIERS)
            If IsNull(VntTempo) Then
                lIDFichier = 0
            Else
                lIDFichier = CLng(VntTempo)
            End If
            G_TabProjets(G_IndProjetSelect).TabIDType((i - 1) + CptDonnees).lID = lIDFichier
            G_TabProjets(G_IndProjetSelect).TabIDType((i - 1) + CptDonnees).usType = DEVIO_DATA_FILE
            
            'Mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_FICHIERS)
            If IsNull(VntTempo) Then
                szMnemoLnkBloc = CHAINE_VIDE
            Else
                szMnemoLnkBloc = CStr(VntTempo)
            End If
            G_TabProjets(G_IndProjetSelect).TabIDType((i - 1) + CptDonnees).szMnemo = szMnemoLnkBloc
            
            'Description
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_FICHIERS)
            If IsNull(VntTempo) Then
                szDescriptionLnkBloc = CHAINE_VIDE
            Else
                szDescriptionLnkBloc = CStr(VntTempo)
            End If
            
            'type IO
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IOTYPE_FICHIERS)
            If IsNull(VntTempo) Then
                usTypeIOLnkBloc = 0
            Else
                usTypeIOLnkBloc = CInt(VntTempo)
            End If
            G_TabProjets(G_IndProjetSelect).TabIDType((i - 1) + CptDonnees).usIOType = usTypeIOLnkBloc
            
            'suivant le type IO
            Select Case usTypeIOLnkBloc
                Case TYPE_E
                    szTypeIOLnkBloc = DllLoadResString(CLng(5081))
                Case TYPE_S
                    szTypeIOLnkBloc = DllLoadResString(CLng(5082))
                Case TYPE_ES
                    szTypeIOLnkBloc = DllLoadResString(CLng(5083))
            End Select
            
            'type d'entite
            szTypeLnkBloc = DllLoadResString(CLng(5097))
            
            'adresse
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_FICHIERS)
            If IsNull(VntTempo) Then
                szAdresseLnkBloc(0) = CHAINE_VIDE
            Else
                szAdresseLnkBloc(0) = CStr(VntTempo)
            End If
            
            'param
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_FICHIERS)
            If IsNull(VntTempo) Then
                szParametersLnkBloc = CHAINE_VIDE
            Else
                szParametersLnkBloc = CStr(VntTempo)
            End If
            
            'periode
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PERIODE_FICHIERS)
            If IsNull(VntTempo) Then
                szPeriodeLnkBloc = CHAINE_VIDE
            Else
                szPeriodeLnkBloc = CStr(VntTempo)
            End If
            
            'Evt
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_FICHIERS)
            If IsNull(VntTempo) Then
                szEvt = CHAINE_VIDE
            Else
                szEvt = CStr(VntTempo)
            End If
            
            'SNMP
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_FICHIERS)
            If IsNull(VntTempo) Then
                szSnmp = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    szSnmp = DllLoadResString(5512)
                Else
                    szSnmp = CHAINE_VIDE
                End If
            End If
            
            'OPC
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_FICHIERS)
            If IsNull(VntTempo) Then
                szOpc = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    szOpc = DllLoadResString(5513)
                Else
                    szOpc = CHAINE_VIDE
                End If
            End If
            
            'DDE
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_FICHIERS)
            If IsNull(VntTempo) Then
                szDde = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    szDde = DllLoadResString(5514)
                Else
                    szDde = CHAINE_VIDE
                End If
            End If
            
            'Arch
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_FICHIERS)
            If IsNull(VntTempo) Then
                szArchive = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    szArchive = DllLoadResString(5515)
                Else
                    szArchive = CHAINE_VIDE
                End If
            End If
            
            'Demarrage
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEM_FICHIERS)
            If IsNull(VntTempo) Then
                szStart = CHAINE_VIDE
            Else
                Select Case VntTempo
                Case 0
                    'chaud
                    szStart = DllLoadResString(5518)
                Case 1
                    'froid
                    szStart = DllLoadResString(5519)
                Case 2
                    'valeur initiale
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEMVALINIT_FICHIERS)
                    If IsNull(VntTempo) Then
                        szStart = DllLoadResString(5520)
                    Else
                        szStart = DllLoadResString(5520) & CStr(VntTempo)
                    End If
                    
                Case Else
                    szStart = CHAINE_VIDE
                End Select
            End If
            
            'renseigne la ligne
            If (szMnemoLnkBloc <> CHAINE_VIDE) Then
                'Mnemo
                'Set itmadd = lvListView.ListItems.Add(Text:=CStr(szMnemoLnkBloc))
                'M_TabLnkContexte(i).szMnemo = szMnemoLnkBloc
                'description
                'itmadd.SubItems(1) = szDescriptionLnkBloc
                'adresse
                'itmadd.SubItems(2) = szAdresseLnkBloc
                'type IO
                'itmadd.SubItems(3) = szTypeIOLnkBloc
                ' type entite
                'itmadd.SubItems(4) = szTypeLnkBloc
                
                iSubItem = 0
                
                'Mnemo
                Set itmadd = lvListView.ListItems.Add(Text:=CStr(szMnemoLnkBloc))
                iSubItem = IncrementInteger(iSubItem)
                
                'description
                itmadd.SubItems(iSubItem) = szDescriptionLnkBloc
                iSubItem = IncrementInteger(iSubItem)
                
                'type IO
                itmadd.SubItems(iSubItem) = szTypeIOLnkBloc
                iSubItem = IncrementInteger(iSubItem)
                
                ' type entite
                itmadd.SubItems(iSubItem) = szTypeLnkBloc
                iSubItem = IncrementInteger(iSubItem)
                
                'adresse
                itmadd.SubItems(iSubItem) = szAdresseLnkBloc(0)
                iSubItem = IncrementInteger(iSubItem)
                
                'param
                itmadd.SubItems(iSubItem) = szParametersLnkBloc
                iSubItem = IncrementInteger(iSubItem)
                
                'periode
                itmadd.SubItems(iSubItem) = szPeriodeLnkBloc
                iSubItem = IncrementInteger(iSubItem)
                
                'Evt
                itmadd.SubItems(iSubItem) = szEvt
                iSubItem = IncrementInteger(iSubItem)
                
                'SNMP
                itmadd.SubItems(iSubItem) = szSnmp
                iSubItem = IncrementInteger(iSubItem)
                
                'OPC
                itmadd.SubItems(iSubItem) = szOpc
                iSubItem = IncrementInteger(iSubItem)
                
                'DDE
                itmadd.SubItems(iSubItem) = szDde
                iSubItem = IncrementInteger(iSubItem)
                
                'Arch
                itmadd.SubItems(iSubItem) = szArchive
                iSubItem = IncrementInteger(iSubItem)
                
                'Demarrage
                itmadd.SubItems(iSubItem) = szStart
                iSubItem = IncrementInteger(iSubItem)
                
            End If
            
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
    End If
    
    'Recuperer dans la table datation les elts appartenant au bloc Select.
    Texte = "SELECT * FROM " & TABLE_DATATION & " WHERE " _
            & COL_IDBLOC_DATATION & "=" & IDBloc
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    CptDatation = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (CptDatation > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        CptDatation = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).usCptIDListe = G_TabProjets(G_IndProjetSelect).usCptIDListe + CptDatation
        ReDim Preserve G_TabProjets(G_IndProjetSelect).TabIDType(G_TabProjets(G_IndProjetSelect).usCptIDListe)
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        For i = 1 To CptDatation
            'ID
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_DATATION)
            If IsNull(VntTempo) Then
                lIDDatation = 0
            Else
                lIDDatation = CLng(VntTempo)
            End If
            G_TabProjets(G_IndProjetSelect).TabIDType((i - 1) + CptDonnees + CptFichier).lID = lIDDatation
            G_TabProjets(G_IndProjetSelect).TabIDType((i - 1) + CptDonnees + CptFichier).usType = DEVIO_DATA_DAY_TIME
            
            'Mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_DATATION)
            If IsNull(VntTempo) Then
                szMnemoLnkBloc = CHAINE_VIDE
            Else
                szMnemoLnkBloc = CStr(VntTempo)
            End If
            G_TabProjets(G_IndProjetSelect).TabIDType((i - 1) + CptDonnees + CptFichier).szMnemo = szMnemoLnkBloc
            
            'Description
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_DATATION)
            If IsNull(VntTempo) Then
                szDescriptionLnkBloc = CHAINE_VIDE
            Else
                szDescriptionLnkBloc = CStr(VntTempo)
            End If
            
            'type IO
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IOTYPE_DATATION)
            If IsNull(VntTempo) Then
                usTypeIOLnkBloc = 0
            Else
                usTypeIOLnkBloc = CInt(VntTempo)
            End If
            G_TabProjets(G_IndProjetSelect).TabIDType((i - 1) + CptDonnees + CptFichier).usIOType = usTypeIOLnkBloc
            
            'suivant le type IO
            Select Case usTypeIOLnkBloc
                Case TYPE_E
                    szTypeIOLnkBloc = DllLoadResString(CLng(5081))
                Case TYPE_S
                    szTypeIOLnkBloc = DllLoadResString(CLng(5082))
                Case TYPE_ES
                    szTypeIOLnkBloc = DllLoadResString(CLng(5083))
            End Select
            
            'type d'entite
            szTypeLnkBloc = DllLoadResString(CLng(5244))
            
            'adresse
            szAdresseLnkBloc(0) = CHAINE_VIDE

            'Adresse jour
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRJOUR_DATATION)
            If IsNull(VntTempo) Then
                szAdresseLnkBloc(1) = CHAINE_VIDE
            Else
                szAdresseLnkBloc(1) = CStr(VntTempo)
            End If
            
            'Adresse mois
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRMOIS_DATATION)
            If IsNull(VntTempo) Then
                szAdresseLnkBloc(2) = CHAINE_VIDE
            Else
                szAdresseLnkBloc(2) = CStr(VntTempo)
            End If
            
            'Adresse annee
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRANNEE_DATATION)
            If IsNull(VntTempo) Then
                szAdresseLnkBloc(3) = CHAINE_VIDE
            Else
                szAdresseLnkBloc(3) = CStr(VntTempo)
            End If
            
            'Adresse heure
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRHEURE_DATATION)
            If IsNull(VntTempo) Then
                szAdresseLnkBloc(4) = CHAINE_VIDE
            Else
                szAdresseLnkBloc(4) = CStr(VntTempo)
            End If
            
            'Adresse minute
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRMINUTE_DATATION)
            If IsNull(VntTempo) Then
                szAdresseLnkBloc(5) = CHAINE_VIDE
            Else
                szAdresseLnkBloc(5) = CStr(VntTempo)
            End If
            
            'Adresse seconde
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRSECONDE_DATATION)
            If IsNull(VntTempo) Then
                szAdresseLnkBloc(6) = CHAINE_VIDE
            Else
                szAdresseLnkBloc(6) = CStr(VntTempo)
            End If
            
            'Adresse num jour
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRNUMJOUR_DATATION)
            If IsNull(VntTempo) Then
                szAdresseLnkBloc(7) = CHAINE_VIDE
            Else
                szAdresseLnkBloc(7) = CStr(VntTempo)
            End If
            
            'Adresse num semaine
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRNUMSEMAINE_DATATION)
            If IsNull(VntTempo) Then
                szAdresseLnkBloc(8) = CHAINE_VIDE
            Else
                szAdresseLnkBloc(8) = CStr(VntTempo)
            End If
            
            'param
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_DATATION)
            If IsNull(VntTempo) Then
                szParametersLnkBloc = CHAINE_VIDE
            Else
                szParametersLnkBloc = CStr(VntTempo)
            End If
            
            'periode
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PERIODE_DATATION)
            If IsNull(VntTempo) Then
                szPeriodeLnkBloc = CHAINE_VIDE
            Else
                szPeriodeLnkBloc = CStr(VntTempo)
            End If
            
            'Evt
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_DATATION)
            If IsNull(VntTempo) Then
                szEvt = CHAINE_VIDE
            Else
                szEvt = CStr(VntTempo)
            End If
            
            'SNMP
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_DATATION)
            If IsNull(VntTempo) Then
                szSnmp = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    szSnmp = DllLoadResString(5512)
                Else
                    szSnmp = CHAINE_VIDE
                End If
            End If
            
            'OPC
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_DATATION)
            If IsNull(VntTempo) Then
                szOpc = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    szOpc = DllLoadResString(5513)
                Else
                    szOpc = CHAINE_VIDE
                End If
            End If
            
            'DDE
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_DATATION)
            If IsNull(VntTempo) Then
                szDde = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    szDde = DllLoadResString(5514)
                Else
                    szDde = CHAINE_VIDE
                End If
            End If
            
            'Arch
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_DATATION)
            If IsNull(VntTempo) Then
                szArchive = CHAINE_VIDE
            Else
                If CBool(VntTempo) = True Then
                    szArchive = DllLoadResString(5515)
                Else
                    szArchive = CHAINE_VIDE
                End If
            End If
            
            'Demarrage
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEM_DATATION)
            If IsNull(VntTempo) Then
                szStart = CHAINE_VIDE
            Else
                Select Case VntTempo
                Case 0
                    'chaud
                    szStart = DllLoadResString(5518)
                Case 1
                    'froid
                    szStart = DllLoadResString(5519)
                Case 2
                    'valeur initiale
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEMVALINIT_DATATION)
                    If IsNull(VntTempo) Then
                        szStart = DllLoadResString(5520)
                    Else
                        szStart = DllLoadResString(5520) & CStr(VntTempo)
                    End If
                    
                Case Else
                    szStart = CHAINE_VIDE
                End Select
            End If
            
            'renseigne la ligne
            If (szMnemoLnkBloc <> CHAINE_VIDE) Then
                'Mnemo
                'Set itmadd = lvListView.ListItems.Add(Text:=CStr(szMnemoLnkBloc))
                'description
                'itmadd.SubItems(1) = szDescriptionLnkBloc
                'adresse
                'itmadd.SubItems(2) = szAdresseLnkBloc
                'type IO
                'itmadd.SubItems(3) = szTypeIOLnkBloc
                ' type entite
                'itmadd.SubItems(4) = szTypeLnkBloc
                
                iSubItem = 0
                
                'Mnemo
                Set itmadd = lvListView.ListItems.Add(Text:=CStr(szMnemoLnkBloc))
                iSubItem = IncrementInteger(iSubItem)
                
                'description
                itmadd.SubItems(iSubItem) = szDescriptionLnkBloc
                iSubItem = IncrementInteger(iSubItem)
                
                'type IO
                itmadd.SubItems(iSubItem) = szTypeIOLnkBloc
                iSubItem = IncrementInteger(iSubItem)
                
                ' type entite
                itmadd.SubItems(iSubItem) = szTypeLnkBloc
                iSubItem = IncrementInteger(iSubItem)
                
                'adresse
                itmadd.SubItems(iSubItem) = szAdresseLnkBloc(0)
                iSubItem = IncrementInteger(iSubItem)
                
                'param
                itmadd.SubItems(iSubItem) = szParametersLnkBloc
                iSubItem = IncrementInteger(iSubItem)
                
                'periode
                itmadd.SubItems(iSubItem) = szPeriodeLnkBloc
                iSubItem = IncrementInteger(iSubItem)
                
                'Evt
                itmadd.SubItems(iSubItem) = szEvt
                iSubItem = IncrementInteger(iSubItem)
                
                'SNMP
                itmadd.SubItems(iSubItem) = szSnmp
                iSubItem = IncrementInteger(iSubItem)
                
                'OPC
                itmadd.SubItems(iSubItem) = szOpc
                iSubItem = IncrementInteger(iSubItem)
                
                'DDE
                itmadd.SubItems(iSubItem) = szDde
                iSubItem = IncrementInteger(iSubItem)
                
                'Arch
                itmadd.SubItems(iSubItem) = szArchive
                iSubItem = IncrementInteger(iSubItem)
                
                'Demarrage
                itmadd.SubItems(iSubItem) = szStart
                iSubItem = IncrementInteger(iSubItem)
                
                'adresses
                itmadd.SubItems(iSubItem) = szAdresseLnkBloc(1)
                iSubItem = IncrementInteger(iSubItem)
                itmadd.SubItems(iSubItem) = szAdresseLnkBloc(2)
                iSubItem = IncrementInteger(iSubItem)
                itmadd.SubItems(iSubItem) = szAdresseLnkBloc(3)
                iSubItem = IncrementInteger(iSubItem)
                itmadd.SubItems(iSubItem) = szAdresseLnkBloc(4)
                iSubItem = IncrementInteger(iSubItem)
                itmadd.SubItems(iSubItem) = szAdresseLnkBloc(5)
                iSubItem = IncrementInteger(iSubItem)
                itmadd.SubItems(iSubItem) = szAdresseLnkBloc(6)
                iSubItem = IncrementInteger(iSubItem)
                itmadd.SubItems(iSubItem) = szAdresseLnkBloc(7)
                iSubItem = IncrementInteger(iSubItem)
                itmadd.SubItems(iSubItem) = szAdresseLnkBloc(8)
                iSubItem = IncrementInteger(iSubItem)
                
            End If
            
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
    End If
    
    fMainForm.sbStatusBar.Panels(1).Text = DllLoadResString(CLng(5092)) & CHAINE_ESPACE & (CptDonnees + CptFichier)

End Sub

Sub InitListeLnkHisto()
Dim iIndex As Integer

    'clear des entetes de colonnes
    ClearListe
    
    iIndex = 0
    
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5006) 'mnemo
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5007) 'desc
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5568) 'adr data histo
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5569) 'adr bloc histo
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5570) 'adr data
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5571) 'adr bloc
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5093)
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5092)
    
    For iIndex = 1 To MAX_COL_TAB_PROJECT
        Me.lvListView.ColumnHeaders.Item(iIndex).Width = G_TabProjets(G_IndProjetSelect).sColumnProject(G_TabProjets(G_IndProjetSelect).TypeNoeud).iSize(iIndex)
    Next iIndex
    

End Sub

Sub MajListeLnkHisto()
Dim Texte As String
Dim itmadd As ListItem
Dim VntTempo As Variant
Dim cpt As Integer
Dim i As Integer
Dim IDHisto As Long
Dim cptTotal As Integer
Dim IDLNKHisto As Long
Dim TypeLnkHisto As Integer
Dim szDataAddressLnkHisto As String
Dim szBlocAddressLnkHisto As String
Dim szDataAddressHisto As String
Dim szBlocAddressHisto As String
Dim szNbEltLnkHisto As String
Dim rstTmp As Recordset
Dim szMnemoLnkHisto As String
Dim szDescriptionLnkHisto As String
Dim szTypeLnkHisto As String
Dim usTypeDonneeLnkHisto As Integer
Dim iSubItem As Integer
Dim IDBloc As Long

    'recuperer l'id de l'histo select.
    Texte = "SELECT * FROM " & TABLE_HISTO & " WHERE " & _
            COL_MNEMO_HISTO & "='" & tvTreeView.SelectedItem & "'" _
            & " AND " & COL_IDEQ_HISTO & "=" & G_TabProjets(G_IndProjetSelect).lIDEq
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    IDHisto = 0
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        IDHisto = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_HISTO)
        G_TabProjets(G_IndProjetSelect).lIDHisto = IDHisto
        G_TabProjets(G_IndProjetSelect).lIDEq = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_HISTO)
    End If
    
    'recupere le mnemo de l'eq
    Texte = "SELECT * FROM " & TABLE_EQ & " WHERE " & _
            COL_ID_EQ & "=" & G_TabProjets(G_IndProjetSelect).lIDEq
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).szNomEq = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_EQ)
    End If
    
    'clear des colones
    lvListView.ListItems.Clear
    G_TabProjets(G_IndProjetSelect).usCptIDListe = 0
    
    'Selectionner dans la table LNKHisto les lnk appartenant a l'histo Select.
    Texte = "SELECT * FROM " & TABLE_LNKHISTO & " WHERE " _
            & COL_IDHISTO_LNKHISTO & "=" & IDHisto
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cptTotal = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cptTotal > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        cptTotal = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        ReDim M_TabLnkHisto(cptTotal)
        ReDim G_TabProjets(G_IndProjetSelect).TabIDType(cptTotal)
        M_CptLnkHisto = cptTotal
        G_TabProjets(G_IndProjetSelect).usCptIDListe = cptTotal
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        
        For i = 1 To cptTotal
            'id lnk
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDDONNEE_LNKHISTO)
            If IsNull(VntTempo) Then
                IDLNKHisto = 0
            Else
                IDLNKHisto = CLng(VntTempo)
            End If
            M_TabLnkHisto(i).usIdType = IDLNKHisto
            G_TabProjets(G_IndProjetSelect).TabIDType(i - 1).lID = IDLNKHisto
            
            'mnemo
'            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMODONNEE_LNKHISTO)
'            If IsNull(VntTempo) Then
'                szMnemoLnkHisto = CHAINE_VIDE
'            Else
'                szMnemoLnkHisto = CStr(VntTempo)
'            End If
'
'            G_TabProjets(G_IndProjetSelect).TabIDType(i - 1).szMnemo = szMnemoLnkHisto
            
            'adr donnee histo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRDONNEE_LNKHISTO)
            If IsNull(VntTempo) Then
                szDataAddressLnkHisto = CHAINE_VIDE
            Else
                szDataAddressLnkHisto = CStr(VntTempo)
            End If
            
            'adr bloc histo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRBLOC_LNKHISTO)
            If IsNull(VntTempo) Then
                szBlocAddressLnkHisto = CHAINE_VIDE
            Else
                szBlocAddressLnkHisto = CStr(VntTempo)
            End If
            
            'type lnk
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPEDONNEE_LNKHISTO)
            If IsNull(VntTempo) Then
                TypeLnkHisto = 0
            Else
                TypeLnkHisto = CInt(VntTempo)
            End If
            M_TabLnkHisto(i).usType = TypeLnkHisto
            G_TabProjets(G_IndProjetSelect).TabIDType(i - 1).usType = TypeLnkHisto
            
            'suivant le type de donnees
            Select Case TypeLnkHisto
                Case DEVIO_DATA_BOOL
                    szTypeLnkHisto = DllLoadResString(CLng(5275))
                Case DEVIO_DATA_BYTE
                    szTypeLnkHisto = DllLoadResString(CLng(5286))
                Case DEVIO_DATA_CHAR
                    szTypeLnkHisto = DllLoadResString(CLng(5276))
                Case DEVIO_DATA_UCHAR
                    szTypeLnkHisto = DllLoadResString(CLng(5277))
                Case DEVIO_DATA_SHORT
                    szTypeLnkHisto = DllLoadResString(CLng(5278))
                Case DEVIO_DATA_USHORT
                    szTypeLnkHisto = DllLoadResString(CLng(5279))
                Case DEVIO_DATA_INT
                    szTypeLnkHisto = DllLoadResString(CLng(5280))
                Case DEVIO_DATA_UINT
                    szTypeLnkHisto = DllLoadResString(CLng(5281))
                Case DEVIO_DATA_LONG
                    szTypeLnkHisto = DllLoadResString(CLng(5282))
                Case DEVIO_DATA_ULONG
                    szTypeLnkHisto = DllLoadResString(CLng(5283))
                Case DEVIO_DATA_FLOAT
                    szTypeLnkHisto = DllLoadResString(CLng(5284))
                Case DEVIO_DATA_DOUBLE
                    szTypeLnkHisto = DllLoadResString(CLng(5285))
                Case DEVIO_DATA_ARRAY
                    szTypeLnkHisto = DllLoadResString(CLng(5288))
                Case DEVIO_DATA_STRUCTURE
                    szTypeLnkHisto = DllLoadResString(CLng(5289))
                Case DEVIO_DATA_STRING
                    szTypeLnkHisto = DllLoadResString(CLng(5290))
                Case Else
                    szTypeLnkHisto = CHAINE_VIDE
            End Select
            
            'donnee
            Texte = "SELECT * FROM " & TABLE_DONNEES & " WHERE " _
                    & COL_ID_DONNEES & "=" & IDLNKHisto
            Set rstTmp = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = rstTmp.RecordCount
            If (cpt > 0) Then
                rstTmp.MoveLast
                
                'Mnemo
                VntTempo = rstTmp(COL_MNEMO_DONNEES)
                If IsNull(VntTempo) Then
                    szMnemoLnkHisto = CHAINE_VIDE
                Else
                    szMnemoLnkHisto = CStr(VntTempo)
                End If
                
                G_TabProjets(G_IndProjetSelect).TabIDType(i - 1).szMnemo = szMnemoLnkHisto
                
                'Description
                VntTempo = rstTmp(COL_DESCRIPTION_DONNEES)
                If IsNull(VntTempo) Then
                    szDescriptionLnkHisto = CHAINE_VIDE
                Else
                    szDescriptionLnkHisto = CStr(VntTempo)
                End If
                
                'type de donnée
                'VntTempo = rstTmp(COL_TYPE_DONNEES)
                'If IsNull(VntTempo) Then
                '    usTypeDonneeLnkHisto = 0
                'Else
                '    usTypeDonneeLnkHisto = CInt(VntTempo)
                'End If
                'M_TabLnkHisto(i).usType = usTypeDonneeLnkHisto
                
                'suivant le type de donnees
                'Select Case usTypeDonneeLnkHisto
                '    Case DEVIO_DATA_BOOL
                '        szTypeLnkHisto = DllLoadResString(CLng(5275))
                '    Case DEVIO_DATA_BYTE
                '        szTypeLnkHisto = DllLoadResString(CLng(5286))
                '    Case DEVIO_DATA_CHAR
                '        szTypeLnkHisto = DllLoadResString(CLng(5276))
                '    Case DEVIO_DATA_UCHAR
                '        szTypeLnkHisto = DllLoadResString(CLng(5277))
                '    Case DEVIO_DATA_SHORT
                '        szTypeLnkHisto = DllLoadResString(CLng(5278))
                '    Case DEVIO_DATA_USHORT
                '        szTypeLnkHisto = DllLoadResString(CLng(5279))
                '    Case DEVIO_DATA_INT
                '        szTypeLnkHisto = DllLoadResString(CLng(5280))
                '    Case DEVIO_DATA_UINT
                '        szTypeLnkHisto = DllLoadResString(CLng(5281))
                '    Case DEVIO_DATA_LONG
                '        szTypeLnkHisto = DllLoadResString(CLng(5282))
                '    Case DEVIO_DATA_ULONG
                '        szTypeLnkHisto = DllLoadResString(CLng(5283))
                '    Case DEVIO_DATA_FLOAT
                '        szTypeLnkHisto = DllLoadResString(CLng(5284))
                '    Case DEVIO_DATA_DOUBLE
                '        szTypeLnkHisto = DllLoadResString(CLng(5285))
                '    Case DEVIO_DATA_ARRAY
                '        szTypeLnkHisto = DllLoadResString(CLng(5288))
                '    Case DEVIO_DATA_STRUCTURE
                '        szTypeLnkHisto = DllLoadResString(CLng(5289))
                '    Case DEVIO_DATA_STRING
                '        szTypeLnkHisto = DllLoadResString(CLng(5290))
                '    Case Else
                '        szTypeLnkHisto = CHAINE_VIDE
                'End Select
                       
                'adresse
                VntTempo = rstTmp(COL_ADRESSE_DONNEES)
                If IsNull(VntTempo) Then
                    szDataAddressHisto = CHAINE_VIDE
                Else
                    szDataAddressHisto = CStr(VntTempo)
                End If
                
                'nombre d'element
                VntTempo = rstTmp(COL_NBELT_DONNEES)
                If IsNull(VntTempo) Then
                    szNbEltLnkHisto = CHAINE_VIDE
                Else
                    szNbEltLnkHisto = CStr(VntTempo)
                End If
                
                'adresse du bloc
                VntTempo = rstTmp(COL_IDBLOC_DONNEES)
                If IsNull(VntTempo) Then
                    IDBloc = 0
                    szBlocAddressHisto = CHAINE_VIDE
                Else
                    IDBloc = CLng(VntTempo)
                    szBlocAddressHisto = CHAINE_VIDE
                    
                    If IDBloc <> 0 Then
                        Texte = "SELECT * FROM " & TABLE_BLOCS _
                        & " WHERE " & COL_ID_BLOCS & " = " & IDBloc
                    
                        Set rstTmp = _
                        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                        cpt = rstTmp.RecordCount
                        If (cpt > 0) Then
                            rstTmp.MoveLast
                            
                            VntTempo = rstTmp(COL_ADRESSE_DONNEES)
                            If IsNull(VntTempo) Then
                                szBlocAddressHisto = CHAINE_VIDE
                            Else
                                szBlocAddressHisto = CStr(VntTempo)
                            End If
                        End If
                    End If
                    
                End If
                
            End If
                
            'renseigne la ligne
            If (szMnemoLnkHisto <> CHAINE_VIDE) Then
                'Mnemo
                iSubItem = 0
                
                Set itmadd = lvListView.ListItems.Add(Text:=CStr(szMnemoLnkHisto))
                iSubItem = IncrementInteger(iSubItem)
                
                M_TabLnkHisto(i).szMnemo = szMnemoLnkHisto
                
                'description
                itmadd.SubItems(iSubItem) = szDescriptionLnkHisto
                iSubItem = IncrementInteger(iSubItem)
                
                'adr donnee histo
                itmadd.SubItems(iSubItem) = szDataAddressLnkHisto
                iSubItem = IncrementInteger(iSubItem)
                
                'adr bloc histo
                itmadd.SubItems(iSubItem) = szBlocAddressLnkHisto
                iSubItem = IncrementInteger(iSubItem)
                
                'adr donnee
                itmadd.SubItems(iSubItem) = szDataAddressHisto
                iSubItem = IncrementInteger(iSubItem)
                
                'adr bloc
                itmadd.SubItems(iSubItem) = szBlocAddressHisto
                iSubItem = IncrementInteger(iSubItem)
                
                'nom bloc
                
                'type entite
                itmadd.SubItems(iSubItem) = szTypeLnkHisto
                iSubItem = IncrementInteger(iSubItem)
                
                'nbElt
                itmadd.SubItems(iSubItem) = szNbEltLnkHisto
                iSubItem = IncrementInteger(iSubItem)
                
            End If
            
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
        
    End If
    fMainForm.sbStatusBar.Panels(1).Text = DllLoadResString(CLng(5092)) & CHAINE_ESPACE & cptTotal

End Sub

Sub InitListeApplExt()
Dim iIndex As Integer

    'clear des entetes de colonnes
    ClearListe
    
    iIndex = 0
    
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5614) 'nom
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5007) 'desc
    Me.lvListView.ColumnHeaders.Item(IncrementInteger(iIndex)).Text = DllLoadResString(5615)
    
    For iIndex = 1 To MAX_COL_TAB_PROJECT
        Me.lvListView.ColumnHeaders.Item(iIndex).Width = G_TabProjets(G_IndProjetSelect).sColumnProject(G_TabProjets(G_IndProjetSelect).TypeNoeud).iSize(iIndex)
    Next iIndex
    

End Sub

Sub MajListeApplExt()
Dim itmadd As ListItem
Dim iCount As Integer
Dim iIndex As Integer
Dim iSubItem As Integer

    'clear des colones
    lvListView.ListItems.Clear
    
    'ouvrir la table des appl ext
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TDB_APPLEXT)
    iCount = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    
    If (iCount > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        iCount = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        
        For iIndex = 1 To iCount
            iSubItem = 0
            
            'Mnemo
            Set itmadd = lvListView.ListItems.Add(Text:=CStr(G_TabProjets(G_IndProjetSelect).RstProjet(COL_APPL_MNEMO)))
            iSubItem = IncrementInteger(iSubItem)
            
            'Description
            itmadd.SubItems(iSubItem) = CStr(G_TabProjets(G_IndProjetSelect).RstProjet(COL_APPL_DESC))
            iSubItem = IncrementInteger(iSubItem)
            
            'Active X
            itmadd.SubItems(iSubItem) = CStr(G_TabProjets(G_IndProjetSelect).RstProjet(COL_APPL_ACTIVEX))
            iSubItem = IncrementInteger(iSubItem)
            
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next iIndex
        
    End If
    fMainForm.sbStatusBar.Panels(1).Text = DllLoadResString(CLng(5092)) & CHAINE_ESPACE & iCount

End Sub

Sub MajListeLnkApplExt()
Dim itmadd As ListItem
Dim iCount As Integer
Dim iSubItem As Integer
Dim szReq As String

    'clear des colones
    lvListView.ListItems.Clear
    
    'ouvrir la table des appl ext
    szReq = "SELECT * FROM " & TDB_APPLEXT & " WHERE " & COL_APPL_MNEMO & " = '" & Me.tvTreeView.SelectedItem & "'"
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
    iCount = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    
    If iCount = 1 Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        iCount = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        
        iSubItem = 0
        
        'Mnemo
        Set itmadd = lvListView.ListItems.Add(Text:=CStr(G_TabProjets(G_IndProjetSelect).RstProjet(COL_APPL_MNEMO)))
        iSubItem = IncrementInteger(iSubItem)
        
        'Description
        itmadd.SubItems(iSubItem) = CStr(G_TabProjets(G_IndProjetSelect).RstProjet(COL_APPL_DESC))
        iSubItem = IncrementInteger(iSubItem)
        
        'Active X
        itmadd.SubItems(iSubItem) = CStr(G_TabProjets(G_IndProjetSelect).RstProjet(COL_APPL_ACTIVEX))
        iSubItem = IncrementInteger(iSubItem)
        
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        
    End If
    fMainForm.sbStatusBar.Panels(1).Text = DllLoadResString(CLng(5092)) & CHAINE_ESPACE & iCount

End Sub

Sub ClearListe()
Dim iIndex As Integer
'Dim clmAdd As ColumnHeader
    
    'clear des entetes de colonnes
    'lvListView.ColumnHeaders.Clear
    'Add les entetes de colonnes
    'chaine vide
    'Set clmAdd = lvListView.ColumnHeaders.Add(Text:=CHAINE_VIDE)
    
    'effacement des entetes de colonne sans suppression
    For iIndex = 1 To MAX_COL_TAB_PROJECT
        Me.lvListView.ColumnHeaders.Item(iIndex).Text = CHAINE_VIDE
    Next iIndex
    
    'Set the view property of the Listview control to Report view
    'lvListView.View = lvwReport

    'clear des entetes de colonnes
    lvListView.ListItems.Clear
    
    fMainForm.sbStatusBar.Panels(1).Text = CHAINE_VIDE
    
End Sub

Sub SuppCarte()
Dim usIDCartes  As Long
Dim bUtilise As Boolean
Dim CptSelect As Integer
Dim bPremierPassage As Boolean
Dim z As Integer
Dim msg As String
Dim reponse As Integer
Dim Texte As String
Dim cpt As Integer
Dim VntTempo As Variant

    'rechercher le nb d'entites select.
    CptSelect = 0
    For z = 1 To lvListView.ListItems.COUNT
        'si au moins un item de select.
        If (lvListView.ListItems.Item(z).Selected) Then
            CptSelect = CptSelect + 1
        End If
    Next z
    
    bPremierPassage = True
    For z = 1 To lvListView.ListItems.COUNT
        'si au moins un item de select.
        If (lvListView.ListItems.Item(z).Selected) Then
            'si premier passage
            If (bPremierPassage = True) Then
                'message de confirmation de suppression
                If (CptSelect > 1) Then
                    msg = DllLoadResString(CLng(5430)) & CHAINE_ESPACE & _
                            CStr(CptSelect) & CHAINE_ESPACE & _
                            DllLoadResString(CLng(5431))
                Else
                    msg = DllLoadResString(CLng(5036)) & lvListView.ListItems.Item(z).Text
                End If
                reponse = MsgBox(msg, vbYesNo + vbQuestion, DllLoadResString(CLng(5037)))
                bPremierPassage = False
            End If
            'si on valide, reponse=oui
            If reponse = vbYes Then
                'recupere l'ID de la carte a delete
                Texte = "SELECT " & COL_ID_CARTES & " FROM " & TABLE_CARTES _
                        & " WHERE " & COL_MNEMO_CARTES & " ='" & lvListView.ListItems.Item(z).Text & "'"
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_CARTES)
                    If IsNull(VntTempo) Then
                        usIDCartes = 0
                    Else
                        usIDCartes = CLng(VntTempo)
                    End If
                End If
                
                'attention impossible detruire la premier carte (carte UC)
                If (usIDCartes > 1) Then
                    'verifier que cette carte n'est pas utilisée
                    ' table canal
                    bUtilise = False
                    Texte = "SELECT " & COL_ID_CANAL & " FROM " & TABLE_CANAL _
                            & " WHERE " & COL_IDCARTE_CANAL & " =" & usIDCartes
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt = 0) Then
                        'table interf eq
                        Texte = "SELECT " & COL_ID_INTERFEQ & " FROM " & TABLE_INTERFEQ _
                                & " WHERE " & COL_IDCARTES_INTERFEQ & " =" & usIDCartes
                        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                        If (cpt > 0) Then
                            bUtilise = True
                        End If
                    Else
                        bUtilise = True
                    End If
                    If (bUtilise = False) Then
                        'detruire tous l enreg de la table
                         Texte = "DELETE * FROM " & TABLE_CARTES & " WHERE " _
                                 & COL_ID_CARTES & "=" & usIDCartes
                         G_TabProjets(G_IndProjetSelect).DbProjet.Execute (Texte)
                                 
                        Call SupprimeAdrSnmp(usIDCartes, DEVIO_BOARD)
                        
                        Call MajTableLink(usIDCartes, DEVIO_BOARD, COL_TYPEDESTI_INHIBE, COL_IDDESTI_INHIBE, TABLE_INHIBE, DEVIO_UNSIGNIFIANT_VBINT)
                        
                        Call MajTableLink(usIDCartes, DEVIO_BOARD, COL_TYPEDESTI_LNKUF, COL_IDDESTI_LNKUF, TABLE_LNKUF, DEVIO_UNSIGNIFIANT_VBINT)
                        
                        Call MajTableLink(usIDCartes, DEVIO_BOARD, COL_TYPEDESTI_LNKCONTEXTE, COL_IDDESTI_LNKCONTEXTE, TABLE_LNKCONTEXTE, DEVIO_UNSIGNIFIANT_VBINT)
                                    
                        '===========================================
                        'maj DICO
                        Call SupprimeInfoDico(lvListView.ListItems.Item(z).Text, 0)
                        '===========================================
                                    
                         
                     Else
                        'message d'erreur impossibler de supp carte car utilisée
                        reponse = MsgBox(DllLoadResString(CLng(5106)), vbOKOnly + vbCritical, DllLoadResString(CLng(5001)))
                        
                     End If
                     
                 Else
                    'Msg d'erreur Impossible de detruire la premiere carte
                    reponse = MsgBox(DllLoadResString(CLng(5038)), vbOKOnly + vbCritical, DllLoadResString(CLng(5001)))
                 End If
            Else
                Exit For
            End If
        End If
    Next z
End Sub
Sub SuppInterfCanal()
Dim bUtilise As Boolean
Dim usID As Long
Dim CptSelect As Integer
Dim bPremierPassage As Boolean
Dim z As Integer
Dim msg As String
Dim reponse As Integer
Dim Texte As String
Dim VntTempo As Variant
Dim rsTemp As Recordset
Dim cpt As Long
Dim lIndex As Long
Dim lIDCanal As Long
Dim szMnemoCanal  As String
Dim rsEqpt As Recordset
    
    bUtilise = False
    
    'rechercher le nb d'entites select.
    CptSelect = 0
    For z = 1 To lvListView.ListItems.COUNT
        'si au moins un item de select.
        If (lvListView.ListItems.Item(z).Selected) Then
            CptSelect = CptSelect + 1
        End If
    Next z

    bPremierPassage = True
    For z = 1 To lvListView.ListItems.COUNT
        'si au moins un item de select.
        If (lvListView.ListItems.Item(z).Selected) Then
            'si premier passage
            If (bPremierPassage = True) Then
                'message de confirmation de suppression
                If (CptSelect > 1) Then
                    msg = DllLoadResString(CLng(5479))
                Else
                    msg = DllLoadResString(CLng(5480)) & lvListView.ListItems.Item(z).Text
                End If
                reponse = MsgBox(msg, vbYesNo + vbQuestion, DllLoadResString(CLng(5037)))
                bPremierPassage = False
            End If
            G_TabProjets(G_IndProjetSelect).szNomInterfCanal = CHAINE_VIDE
            'si on valide, reponse=oui
            If reponse = vbYes Then
                G_TabProjets(G_IndProjetSelect).szNomInterfCanal = lvListView.ListItems.Item(z).Text
                'recupere l'ID de l'interf canal a delete
                Texte = "SELECT " & COL_ID_INTERFCANAL & " FROM " & TABLE_INTERFCANAL _
                        & " WHERE " & COL_MNEMO_INTERFCANAL & " ='" & lvListView.ListItems.Item(z).Text & "'"
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_INTERFCANAL)
                    If IsNull(VntTempo) Then
                        usID = 0
                    Else
                        usID = CLng(VntTempo)
                    End If
                End If
                
                If DeleteIC(usID) = True Then
                    Call MajNoeudInterfCanal(G_TabProjets(G_IndProjetSelect).szNomInterfCanal, MODE_SUPP)
                End If
            End If
        End If
    Next z
    
    If bUtilise = True Then
        'message d'erreur impossibler de supp le canal car utilisée
        reponse = MsgBox(DllLoadResString(CLng(5109)), vbOKOnly + vbCritical, DllLoadResString(CLng(5001)))
    End If
    
End Sub
Sub SuppCanal()
Dim bUtilise As Boolean
Dim usID As Long
Dim CptSelect As Integer
Dim bPremierPassage As Boolean
Dim z As Integer
Dim msg As String
Dim reponse As Integer
Dim Texte As String
Dim cpt As Integer
Dim VntTempo As Variant

    'rechercher le nb d'entites select.
    CptSelect = 0
    For z = 1 To lvListView.ListItems.COUNT
        'si au moins un item de select.
        If (lvListView.ListItems.Item(z).Selected) Then
            CptSelect = CptSelect + 1
        End If
    Next z

    bPremierPassage = True
    For z = 1 To lvListView.ListItems.COUNT
        'si au moins un item de select.
        If (lvListView.ListItems.Item(z).Selected) Then
            'si premier passage
            If (bPremierPassage = True) Then
                'message de confirmation de suppression
                If (CptSelect > 1) Then
                    msg = DllLoadResString(CLng(5430)) & CHAINE_ESPACE & _
                            CStr(CptSelect) & CHAINE_ESPACE & _
                            DllLoadResString(CLng(5431))
                Else
                    msg = DllLoadResString(CLng(5108)) & lvListView.ListItems.Item(z).Text
                End If
                reponse = MsgBox(msg, vbYesNo + vbQuestion, DllLoadResString(CLng(5037)))
                bPremierPassage = False
            End If
            'si on valide, reponse=oui
            If reponse = vbYes Then
                'recupere l'ID du canal a delete
                Texte = "SELECT " & COL_ID_CANAL & " FROM " & TABLE_CANAL _
                        & " WHERE " & COL_MNEMO_CANAL & " ='" & lvListView.ListItems.Item(z).Text & "'"
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_CANAL)
                    If IsNull(VntTempo) Then
                        usID = 0
                    Else
                        usID = CLng(VntTempo)
                    End If
                End If
                
                Call DeleteChannel(usID, True, lvListView.ListItems.Item(z).Text)
            End If
        End If
    Next z
End Sub
Sub SuppParamCanal()
Dim bUtilise As Boolean
Dim CptSelect As Integer
Dim bPremierPassage As Boolean
Dim z As Integer
Dim msg As String
Dim reponse As Integer
Dim Texte As String
Dim cpt As Integer
Dim VntTempo As Variant
Dim usID As Long

    'rechercher le nb d'entites select.
    CptSelect = 0
    For z = 1 To lvListView.ListItems.COUNT
        'si au moins un item de select.
        If (lvListView.ListItems.Item(z).Selected) Then
            CptSelect = CptSelect + 1
        End If
    Next z

    bPremierPassage = True
    For z = 1 To lvListView.ListItems.COUNT
        'si au moins un item de select.
        If (lvListView.ListItems.Item(z).Selected) Then
            'si premier passage
            If (bPremierPassage = True) Then
                'message de confirmation de suppression
                If (CptSelect > 1) Then
                    msg = DllLoadResString(CLng(5430)) & CHAINE_ESPACE & _
                            CStr(CptSelect) & CHAINE_ESPACE & _
                            DllLoadResString(CLng(5431))
                Else
                    msg = DllLoadResString(CLng(5110)) & lvListView.ListItems.Item(z).Text
                End If
                reponse = MsgBox(msg, vbYesNo + vbQuestion, DllLoadResString(CLng(5037)))
                bPremierPassage = False
            End If
        
            If reponse = vbYes Then
                'recupere l'ID du param canal a delete
                Texte = "SELECT " & COL_ID_PARAMCANAL & " FROM " & TABLE_PARAMCANAL _
                        & " WHERE " & COL_MNEMO_PARAMCANAL & " ='" & lvListView.ListItems.Item(z).Text & "'"
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_PARAMCANAL)
                    If IsNull(VntTempo) Then
                        usID = 0
                    Else
                        usID = CLng(VntTempo)
                    End If
                End If
                
                Call DeletePC(usID, True, lvListView.ListItems.Item(z).Text)
            End If
        End If
    Next z
End Sub
Sub SuppInterfEq()
Dim bUtilise As Boolean
Dim usID As Long
Dim CptSelect As Integer
Dim bPremierPassage As Boolean
Dim TabIDDonnees() As Long
Dim TabIDEq() As Long
Dim TabMnemoEq() As String
Dim TabTypeDonnees() As Integer
Dim TabMnemoDonnees() As String
Dim CptDonnees, CptEq As Long
Dim z As Integer
Dim msg As String
Dim reponse As Integer
Dim Texte As String
Dim cpt As Integer
Dim VntTempo As Variant
Dim i As Integer
Dim indEq As Integer
Dim Y As Integer
Dim FichierTmp As String
Dim Retour As Integer
Dim szMnemoLongOld As String
Dim NomEq As String
Dim rstTmp2 As Recordset
Dim CptEq2 As Long
Dim lNbEltBloc As Long

    'rechercher le nb d'entites select.
    CptSelect = 0
    For z = 1 To lvListView.ListItems.COUNT
        'si au moins un item de select.
        If (lvListView.ListItems.Item(z).Selected) Then
            CptSelect = CptSelect + 1
        End If
    Next z

    bPremierPassage = True
    For z = 1 To lvListView.ListItems.COUNT
        'si au moins un item de select.
        If (lvListView.ListItems.Item(z).Selected) Then
            'si premier passage
            If (bPremierPassage = True) Then
                'message de confirmation de suppression
                If (CptSelect > 1) Then
                    msg = DllLoadResString(CLng(5456))
                Else
                    msg = DllLoadResString(CLng(5457)) & lvListView.ListItems.Item(z).Text
                End If
                reponse = MsgBox(msg, vbYesNo + vbQuestion, DllLoadResString(CLng(5037)))
                bPremierPassage = False
            End If
            G_TabProjets(G_IndProjetSelect).szNomInterfEq = CHAINE_VIDE
            'si on valide, reponse=oui
            If reponse = vbYes Then
                G_TabProjets(G_IndProjetSelect).szNomInterfEq = lvListView.ListItems.Item(z).Text
                'recupere l'ID de l'interf eq a delete
                Texte = "SELECT " & COL_ID_INTERFEQ & " FROM " & TABLE_INTERFEQ _
                        & " WHERE " & COL_MNEMO_INTERFEQ & " ='" & lvListView.ListItems.Item(z).Text & "'"
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_INTERFEQ)
                    If IsNull(VntTempo) Then
                        usID = 0
                    Else
                        usID = CLng(VntTempo)
                    End If
                End If
                
                Call DeleteIE(usID)
                'exceptionnellement, on passe l'ID a la place du nom
                'Call MajNoeudInterfEq(G_TabProjets(G_IndProjetSelect).szNomInterfEq, MODE_SUPP)
                Call MajNoeudInterfEq(CStr(usID), MODE_SUPP)
                
                'decharge les DLL protos utilisee
                For Y = 0 To 50
                    If (G_TabProjets(G_IndProjetSelect).stProto(Y).NomProtoDLL <> CHAINE_VIDE) Then
                        Retour = DevIOProtoVBDechargementDLL(G_TabProjets(i).stProto(Y).NomProtoDLL)
                    End If
                Next Y
                'init du tableau proto
                For i = 0 To 50
                    G_TabProjets(G_IndProjetSelect).stProto(i).NomProtoDLL = CHAINE_VIDE
                    G_TabProjets(G_IndProjetSelect).stProto(i).lIDInterfEq = 0
                Next i

                'recharge a nouveau les dlls proto
                Call ChargeDLLProto
                
            End If
        End If
    Next z
End Sub
Sub SuppEq()
Dim TabIDDonnees() As Long
Dim TabTypeDonnees() As Integer
Dim TabMnemoDonnees() As String
Dim CptDonnees As Long
Dim usID As Long
Dim CptSelect As Integer
Dim bPremierPassage As Boolean
Dim z As Integer
Dim msg As String
Dim reponse As Integer
Dim Texte As String
Dim cpt As Integer
Dim VntTempo As Variant
Dim i As Integer
Dim FichierTmp As String
Dim Retour As Integer
Dim szMnemoLongOld As String
Dim NomEq As String
Dim rstTmp2 As Recordset
Dim CptEq2 As Long
Dim lNbEltBloc As Long

    'rechercher le nb d'entites select.
    CptSelect = 0
    For z = 1 To lvListView.ListItems.COUNT
        'si au moins un item de select.
        If (lvListView.ListItems.Item(z).Selected) Then
            CptSelect = CptSelect + 1
        End If
    Next z

    bPremierPassage = True
    For z = 1 To lvListView.ListItems.COUNT
        'si au moins un item de select.
        If (lvListView.ListItems.Item(z).Selected) Then
            'si premier passage
            If (bPremierPassage = True) Then
                'message de confirmation de suppression
                If (CptSelect > 1) Then
                    msg = DllLoadResString(CLng(5435))
                Else
                    msg = DllLoadResString(CLng(5114)) & lvListView.ListItems.Item(z).Text
                End If
                reponse = MsgBox(msg, vbYesNo + vbQuestion, DllLoadResString(CLng(5037)))
                bPremierPassage = False
            End If
        
            G_TabProjets(G_IndProjetSelect).szNomEq = CHAINE_VIDE
            'si on valide, reponse=oui
            If reponse = vbYes Then
                'sauvegarde le nom de l'eq
                G_TabProjets(G_IndProjetSelect).szNomEq = lvListView.ListItems.Item(z).Text
                If (G_TabProjets(G_IndProjetSelect).szNomEqSelectListeEntite = G_TabProjets(G_IndProjetSelect).szNomEq) Then
                    G_TabProjets(G_IndProjetSelect).szNomEqSelectListeEntite = CHAINE_VIDE
                End If
                'recupere l'ID de l'eq a delete
                Texte = "SELECT " & COL_ID_EQ & " FROM " & TABLE_EQ _
                        & " WHERE " & COL_MNEMO_EQ & " ='" & lvListView.ListItems.Item(z).Text & "'"
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_EQ)
                    If IsNull(VntTempo) Then
                        usID = 0
                    Else
                        usID = CLng(VntTempo)
                    End If
                End If
                
                Call DeleteEquipment(usID)
                Call MajNoeudEq(G_TabProjets(G_IndProjetSelect).szNomEq, MODE_SUPP)
            End If
        End If
    Next z
End Sub
Sub SuppVarLog()
Dim usID As Long
Dim CptSelect As Integer
Dim bPremierPassage As Boolean
Dim z As Integer
Dim msg As String
Dim reponse As Integer
Dim Texte As String
Dim cpt As Integer
Dim VntTempo As Variant
Dim i As Integer
Dim FichierTmp As String
Dim Retour As Integer
Dim NomEq  As String
Dim szMnemoLongOld As String

    'rechercher le nb d'entites select.
    CptSelect = 0
    For z = 1 To lvListView.ListItems.COUNT
        'si au moins un item de select.
        If (lvListView.ListItems.Item(z).Selected) Then
            CptSelect = CptSelect + 1
        End If
    Next z

    bPremierPassage = True
    For z = 1 To lvListView.ListItems.COUNT
        'si au moins un item de select.
        If (lvListView.ListItems.Item(z).Selected) Then
            'si premier passage
            If (bPremierPassage = True) Then
                'message de confirmation de suppression
                If (CptSelect > 1) Then
                    msg = DllLoadResString(CLng(5430)) & CHAINE_ESPACE & _
                            CStr(CptSelect) & CHAINE_ESPACE & _
                            DllLoadResString(CLng(5431))
                Else
                    msg = DllLoadResString(CLng(5115)) & lvListView.ListItems.Item(z).Text
                End If
                reponse = MsgBox(msg, vbYesNo + vbQuestion, DllLoadResString(CLng(5037)))
                bPremierPassage = False
            End If
            'si on valide, reponse=oui
            If reponse = vbYes Then
                'recupere l'ID de la var log
                Texte = "SELECT " & COL_ID_VARLOG & " FROM " & TABLE_VARLOG _
                        & " WHERE " & COL_MNEMO_VARLOG & " ='" & lvListView.ListItems.Item(z).Text & "'" _
                        & " AND " & COL_IDEQ_VARLOG & " = " & G_TabProjets(G_IndProjetSelect).lIDEq
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_VARLOG)
                    If IsNull(VntTempo) Then
                        usID = 0
                    Else
                        usID = CLng(VntTempo)
                    End If
                End If
                
                Call DeleteVarLog(usID)
            End If
        End If
    Next z
End Sub

Sub SuppVarAlarm()
Dim usID As Long
Dim CptSelect As Integer
Dim bPremierPassage As Boolean
Dim z As Integer
Dim msg As String
Dim reponse As Integer
Dim Texte As String
Dim cpt As Integer
Dim VntTempo As Variant
Dim i As Integer
Dim FichierTmp As String
Dim Retour As Integer
Dim NomEq  As String
Dim szMnemoLongOld As String

    'rechercher le nb d'entites select.
    CptSelect = 0
    For z = 1 To lvListView.ListItems.COUNT
        'si au moins un item de select.
        If (lvListView.ListItems.Item(z).Selected) Then
            CptSelect = CptSelect + 1
        End If
    Next z

    bPremierPassage = True
    For z = 1 To lvListView.ListItems.COUNT
        'si au moins un item de select.
        If (lvListView.ListItems.Item(z).Selected) Then
            'si premier passage
            If (bPremierPassage = True) Then
                'message de confirmation de suppression
                If (CptSelect > 1) Then
                    msg = DllLoadResString(CLng(5430)) & CHAINE_ESPACE & _
                            CStr(CptSelect) & CHAINE_ESPACE & _
                            DllLoadResString(CLng(5431))
                Else
                    msg = DllLoadResString(CLng(5127)) & lvListView.ListItems.Item(z).Text
                End If
                reponse = MsgBox(msg, vbYesNo + vbQuestion, DllLoadResString(CLng(5037)))
                bPremierPassage = False
            End If
            'si on valide, reponse=oui
            If reponse = vbYes Then
                'recupere l'ID de la var alarm
                Texte = "SELECT " & COL_ID_VARALARM & " FROM " & TABLE_VARALARM _
                        & " WHERE " & COL_MNEMO_VARALARM & " ='" & lvListView.ListItems.Item(z).Text & "'" _
                        & " AND " & COL_IDEQ_VARALARM & " = " & G_TabProjets(G_IndProjetSelect).lIDEq
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_VARALARM)
                    If IsNull(VntTempo) Then
                        usID = 0
                    Else
                        usID = CLng(VntTempo)
                    End If
                End If
                
                Call DeleteVarAlarm(usID)
            End If
        End If
    Next z
End Sub

Sub SuppVarPhy()
Dim usID As Long
Dim CptSelect As Integer
Dim bPremierPassage As Boolean
Dim z As Integer
Dim msg As String
Dim reponse As Integer
Dim Texte As String
Dim cpt As Integer
Dim VntTempo As Variant
Dim i As Integer
Dim FichierTmp As String
Dim Retour As Integer
Dim NomEq As String
Dim szMnemoLongOld  As String

    'rechercher le nb d'entites select.
    CptSelect = 0
    For z = 1 To lvListView.ListItems.COUNT
        'si au moins un item de select.
        If (lvListView.ListItems.Item(z).Selected) Then
            CptSelect = CptSelect + 1
        End If
    Next z

    bPremierPassage = True
    For z = 1 To lvListView.ListItems.COUNT
        'si au moins un item de select.
        If (lvListView.ListItems.Item(z).Selected) Then
            'si premier passage
            If (bPremierPassage = True) Then
                'message de confirmation de suppression
                If (CptSelect > 1) Then
                    msg = DllLoadResString(CLng(5430)) & CHAINE_ESPACE & _
                            CStr(CptSelect) & CHAINE_ESPACE & _
                            DllLoadResString(CLng(5431))
                Else
                    msg = DllLoadResString(CLng(5116)) & lvListView.ListItems.Item(z).Text
                End If
                reponse = MsgBox(msg, vbYesNo + vbQuestion, DllLoadResString(CLng(5037)))
                bPremierPassage = False
            End If
        
            'si on valide, reponse=oui
            If reponse = vbYes Then
                'recupere l'ID de la var physique
                Texte = "SELECT " & COL_ID_VARPHYSI & " FROM " & TABLE_VARPHYSI _
                        & " WHERE " & COL_MNEMO_VARPHYSI & " ='" & lvListView.ListItems.Item(z).Text & "'" _
                        & " AND " & COL_IDEQ_VARPHYSI & " = " & G_TabProjets(G_IndProjetSelect).lIDEq
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_VARPHYSI)
                    If IsNull(VntTempo) Then
                        usID = 0
                    Else
                        usID = CLng(VntTempo)
                    End If
                End If
                
                Call DeleteVarAna(usID)
            End If
        End If
    Next z
End Sub
Sub SuppVarCompt()
Dim usID As Long
Dim CptSelect As Integer
Dim bPremierPassage As Boolean
Dim z As Integer
Dim msg As String
Dim reponse As Integer
Dim Texte As String
Dim cpt As Integer
Dim VntTempo As Variant
Dim i As Integer
Dim FichierTmp As String
Dim Retour As Integer
Dim NomEq As String
Dim szMnemoLongOld  As String

    'rechercher le nb d'entites select.
    CptSelect = 0
    For z = 1 To lvListView.ListItems.COUNT
        'si au moins un item de select.
        If (lvListView.ListItems.Item(z).Selected) Then
            CptSelect = CptSelect + 1
        End If
    Next z

    bPremierPassage = True
    For z = 1 To lvListView.ListItems.COUNT
        'si au moins un item de select.
        If (lvListView.ListItems.Item(z).Selected) Then
            'si premier passage
            If (bPremierPassage = True) Then
                'message de confirmation de suppression
                If (CptSelect > 1) Then
                    msg = DllLoadResString(CLng(5430)) & CHAINE_ESPACE & _
                            CStr(CptSelect) & CHAINE_ESPACE & _
                            DllLoadResString(CLng(5431))
                Else
                    msg = DllLoadResString(CLng(5117)) & lvListView.ListItems.Item(z).Text
                End If
                reponse = MsgBox(msg, vbYesNo + vbQuestion, DllLoadResString(CLng(5037)))
                bPremierPassage = False
            End If
        
            'si on valide, reponse=oui
            If reponse = vbYes Then
                'recupere l'ID de la var physique
                Texte = "SELECT " & COL_ID_VARCOMPTEUR & " FROM " & TABLE_VARCOMPTEUR _
                        & " WHERE " & COL_MNEMO_VARCOMPTEUR & " ='" & lvListView.ListItems.Item(z).Text & "'" _
                        & " AND " & COL_IDEQ_VARCOMPTEUR & " = " & G_TabProjets(G_IndProjetSelect).lIDEq
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_VARCOMPTEUR)
                    If IsNull(VntTempo) Then
                        usID = 0
                    Else
                        usID = CLng(VntTempo)
                    End If
                End If
                
                Call DeleteVarCpt(usID)
            End If
        End If
    Next z
End Sub
Sub SuppVarChrono()
Dim usID As Long
Dim CptSelect As Integer
Dim bPremierPassage As Boolean
Dim z As Integer
Dim msg As String
Dim reponse As Integer
Dim Texte As String
Dim cpt As Integer
Dim VntTempo As Variant
Dim i As Integer
Dim FichierTmp As String
Dim Retour As Integer
Dim NomEq As String
Dim szMnemoLongOld  As String

    'rechercher le nb d'entites select.
    CptSelect = 0
    For z = 1 To lvListView.ListItems.COUNT
        'si au moins un item de select.
        If (lvListView.ListItems.Item(z).Selected) Then
            CptSelect = CptSelect + 1
        End If
    Next z

    bPremierPassage = True
    For z = 1 To lvListView.ListItems.COUNT
        'si au moins un item de select.
        If (lvListView.ListItems.Item(z).Selected) Then
            'si premier passage
            If (bPremierPassage = True) Then
                'message de confirmation de suppression
                If (CptSelect > 1) Then
                    msg = DllLoadResString(CLng(5430)) & CHAINE_ESPACE & _
                            CStr(CptSelect) & CHAINE_ESPACE & _
                            DllLoadResString(CLng(5431))
                Else
                    msg = DllLoadResString(CLng(5118)) & lvListView.ListItems.Item(z).Text
                End If
                reponse = MsgBox(msg, vbYesNo + vbQuestion, DllLoadResString(CLng(5037)))
                bPremierPassage = False
            End If
        
            'si on valide, reponse=oui
            If reponse = vbYes Then
                'recupere l'ID de la var physique
                Texte = "SELECT " & COL_ID_VARCHRONO & " FROM " & TABLE_VARCHRONO _
                        & " WHERE " & COL_MNEMO_VARCHRONO & " ='" & lvListView.ListItems.Item(z).Text & "'" _
                        & " AND " & COL_IDEQ_VARCHRONO & " = " & G_TabProjets(G_IndProjetSelect).lIDEq
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_VARCHRONO)
                    If IsNull(VntTempo) Then
                        usID = 0
                    Else
                        usID = CLng(VntTempo)
                    End If
                End If
                
                Call DeleteVarChr(usID)
            End If
        End If
    Next z
End Sub
Sub SuppBloc()
Dim usID As Long
Dim TabIDDonnees() As Long
Dim TabTypeDonnees() As Integer
Dim TabMnemoDonnees() As String
Dim CptDonnees As Long
Dim bSuppDonnees As Boolean
Dim CptSelect As Integer
Dim bPremierPassage As Boolean
Dim z As Integer
Dim msg As String
Dim reponse As Integer
Dim Texte As String
Dim cpt As Integer
Dim VntTempo As Variant
Dim i As Integer
Dim FichierTmp As String
Dim Retour As Integer
Dim szMnemoLongOld As String
Dim NomEq As String
Dim rstTmp2 As Recordset
Dim CptEq2 As Long
Dim bUnElt As Boolean

    'rechercher le nb d'entites select.
    CptSelect = 0
    For z = 1 To lvListView.ListItems.COUNT
        'si au moins un item de select.
        If (lvListView.ListItems.Item(z).Selected) Then
            CptSelect = CptSelect + 1
        End If
    Next z

    bPremierPassage = True
    For z = 1 To lvListView.ListItems.COUNT
        'si au moins un item de select.
        If (lvListView.ListItems.Item(z).Selected) Then
            'si premier passage
            If (bPremierPassage = True) Then
                'message de confirmation de suppression
                If (CptSelect > 1) Then
                    msg = DllLoadResString(CLng(5430)) & CHAINE_ESPACE & _
                            CStr(CptSelect) & CHAINE_ESPACE & _
                            DllLoadResString(CLng(5431))
                Else
                    msg = DllLoadResString(CLng(5186)) & lvListView.ListItems.Item(z).Text
                End If
                reponse = MsgBox(msg, vbYesNo + vbQuestion, DllLoadResString(CLng(5037)))
                bPremierPassage = False
            End If
        
            'si on valide, reponse=oui
            G_TabProjets(G_IndProjetSelect).szNomBloc = CHAINE_VIDE
            If reponse = vbYes Then
                'sauvegarde le nom du bloc
                G_TabProjets(G_IndProjetSelect).szNomBloc = lvListView.ListItems.Item(z).Text
                
                'recupere l'ID Bloc
                Texte = "SELECT " & COL_ID_BLOCS & " FROM " & TABLE_BLOCS _
                        & " WHERE " & COL_MNEMO_BLOCS & " ='" & lvListView.ListItems.Item(z).Text & "'" _
                        & " AND " & COL_IDEQ_BLOCS & " = " & G_TabProjets(G_IndProjetSelect).lIDEq
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_BLOCS)
                    If IsNull(VntTempo) Then
                        usID = 0
                    Else
                        usID = CLng(VntTempo)
                    End If
                End If
                
                Call DeleteBloc(usID, True)
                Call MajNoeudBloc(G_TabProjets(G_IndProjetSelect).szNomBloc, MODE_SUPP)
            End If
        End If
    Next z
End Sub

Sub SuppLnkBloc()
Dim CptSelect As Integer
Dim bPremierPassage As Boolean
Dim z As Integer
Dim msg As String
Dim reponse As Integer
Dim Texte As String
Dim cpt As Integer
Dim lIDBloc As Long
Dim VntTempo As Variant
Dim Retour As Long
Dim InfoDico As INFO_DICO
Dim iType As Integer

    'rechercher le nb d'entites select.
    CptSelect = 0
    For z = 1 To lvListView.ListItems.COUNT
        'si au moins un item de select.
        If (lvListView.ListItems.Item(z).Selected) Then
            CptSelect = CptSelect + 1
        End If
    Next z

    bPremierPassage = True
    For z = 1 To lvListView.ListItems.COUNT
        'si au moins un item de select.
        If (lvListView.ListItems.Item(z).Selected) Then
            'si premier passage
            If (bPremierPassage = True) Then
                'message de confirmation de suppression
                If (CptSelect > 1) Then
                    msg = DllLoadResString(CLng(5436))
                Else
                    msg = DllLoadResString(CLng(5317)) & lvListView.ListItems.Item(z).Text
                End If
                reponse = MsgBox(msg, vbYesNo + vbQuestion, DllLoadResString(CLng(5037)))
                bPremierPassage = False
                'recuperer l'id bloc
                lIDBloc = 0
                'dans la table donnee
                Texte = "SELECT * FROM " & TABLE_DONNEES _
                        & " WHERE " & COL_MNEMO_DONNEES & " ='" & lvListView.ListItems.Item(z).Text & "'" _
                        & " AND " & COL_IDEQ_DONNEES & " =" & G_TabProjets(G_IndProjetSelect).lIDEq
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If cpt > 0 Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDBLOC_DONNEES)
                    If IsNull(VntTempo) Then
                        lIDBloc = 0
                    Else
                        lIDBloc = CLng(VntTempo)
                    End If
                    iType = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_DONNEES)
                End If
                'si pas trouve
                If (lIDBloc = 0) Then
                    'rechercher dans la table fichier
                    Texte = "SELECT * FROM " & TABLE_FICHIERS _
                            & " WHERE " & COL_MNEMO_FICHIERS & " ='" & lvListView.ListItems.Item(z).Text & "'" _
                            & " AND " & COL_IDEQ_FICHIERS & " =" & G_TabProjets(G_IndProjetSelect).lIDEq
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If cpt > 0 Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDBLOC_FICHIERS)
                        If IsNull(VntTempo) Then
                            lIDBloc = 0
                        Else
                            lIDBloc = CLng(VntTempo)
                        End If
                    End If
                    iType = DEVIO_DATA_FILE
                End If
                'si pas trouve
                If (lIDBloc = 0) Then
                    'rechercher dans la table datation
                    Texte = "SELECT * FROM " & TABLE_DATATION _
                            & " WHERE " & COL_MNEMO_DATATION & " ='" & lvListView.ListItems.Item(z).Text & "'" _
                            & " AND " & COL_IDEQ_DATATION & " =" & G_TabProjets(G_IndProjetSelect).lIDEq
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If cpt > 0 Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDBLOC_DATATION)
                        If IsNull(VntTempo) Then
                            lIDBloc = 0
                        Else
                            lIDBloc = CLng(VntTempo)
                        End If
                        iType = DEVIO_DATA_DAY_TIME
                    End If
                End If
            End If
        
            'si on valide, reponse=oui
            If reponse = vbYes Then
                InfoDico.szMnemo = lvListView.ListItems.Item(z).Text
                InfoDico.lNumEq = G_TabProjets(G_IndProjetSelect).lIDEq
                Retour = RechercheInfoDico(InfoDico)
                InfoDico.lNumBloc = 0
                Retour = MajInfoDico(InfoDico, False)
                
                Select Case iType
                Case DEVIO_DATA_FILE
                    'modification de la table fichier
                    Texte = "SELECT * FROM " & TABLE_FICHIERS _
                            & " WHERE " & COL_MNEMO_FICHIERS & " ='" & lvListView.ListItems.Item(z).Text & "'" _
                            & " AND " & COL_IDEQ_FICHIERS & " =" & G_TabProjets(G_IndProjetSelect).lIDEq
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If cpt > 0 Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        G_TabProjets(G_IndProjetSelect).RstProjet.Edit
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDBLOC_FICHIERS) = 0
                        G_TabProjets(G_IndProjetSelect).RstProjet.Update
                    End If
                    Retour = MajBDBinFichier(InfoDico)
                    
                Case DEVIO_DATA_DAY_TIME
                    'modification de la table datation
                    Texte = "SELECT * FROM " & TABLE_DATATION _
                            & " WHERE " & COL_MNEMO_DATATION & " ='" & lvListView.ListItems.Item(z).Text & "'" _
                            & " AND " & COL_IDEQ_DATATION & " =" & G_TabProjets(G_IndProjetSelect).lIDEq
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If cpt > 0 Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        G_TabProjets(G_IndProjetSelect).RstProjet.Edit
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDBLOC_DATATION) = 0
                        G_TabProjets(G_IndProjetSelect).RstProjet.Update
                    End If
                    
                    Retour = MajBDBinDatation(InfoDico)
                    
                Case Else
                    'modification de la table donnees
                    Texte = "SELECT * FROM " & TABLE_DONNEES _
                            & " WHERE " & COL_MNEMO_DONNEES & " ='" & lvListView.ListItems.Item(z).Text & "'" _
                            & " AND " & COL_IDEQ_DONNEES & " =" & G_TabProjets(G_IndProjetSelect).lIDEq
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If cpt > 0 Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        G_TabProjets(G_IndProjetSelect).RstProjet.Edit
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDBLOC_DONNEES) = 0
                        G_TabProjets(G_IndProjetSelect).RstProjet.Update
                    End If
                    
                    Retour = MajBDBinDonnees(InfoDico)
                End Select
                
                'maj fichier bin bloc
                Retour = MajBDBinBlocSingle(lIDBloc)
                
             End If
        End If
    Next z
End Sub

Sub SuppDonnees()
Dim usTypeID  As Integer
Dim usID As Long
Dim CptSelect As Integer
Dim bPremierPassage As Boolean
Dim z As Integer
Dim msg As String
Dim reponse As Integer
Dim Texte As String
Dim cpt As Integer
Dim VntTempo As Variant
Dim i As Integer
Dim FichierTmp As String
Dim Retour As Integer
Dim szMnemoLongOld As String
Dim NomEq As String
Dim rstTmp2 As Recordset
Dim CptEq2 As Long
Dim usIDBloc As Long

    'rechercher le nb d'entites select.
    CptSelect = 0
    For z = 1 To lvListView.ListItems.COUNT
        'si au moins un item de select.
        If (lvListView.ListItems.Item(z).Selected) Then
            CptSelect = CptSelect + 1
        End If
    Next z

    bPremierPassage = True
    For i = 1 To lvListView.ListItems.COUNT
        'si au moins un item de select.
        If (lvListView.ListItems.Item(i).Selected) Then
            'si premier passage
            If (bPremierPassage = True) Then
                'message de confirmation de suppression
                If (CptSelect > 1) Then
                    msg = DllLoadResString(CLng(5430)) & CHAINE_ESPACE & _
                            CStr(CptSelect) & CHAINE_ESPACE & _
                            DllLoadResString(CLng(5431))
                Else
                    msg = DllLoadResString(CLng(5119)) & lvListView.ListItems.Item(i).Text
                End If
                reponse = MsgBox(msg, vbYesNo + vbQuestion, DllLoadResString(CLng(5037)))
                bPremierPassage = False
            End If
        
            'si on valide, reponse=oui
            If reponse = vbYes Then
                'recupere l'ID de la donnees
                 Texte = "SELECT * FROM " & TABLE_DONNEES _
                         & " WHERE " & COL_MNEMO_DONNEES & " ='" & lvListView.ListItems.Item(i).Text & "'" _
                         & " AND " & COL_IDEQ_DONNEES & " = " & G_TabProjets(G_IndProjetSelect).lIDEq
                 Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                 G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                 cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                 If (cpt > 0) Then
                     G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                     VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_DONNEES)
                     If IsNull(VntTempo) Then
                         usID = 0
                     Else
                         usID = CLng(VntTempo)
                     End If
                     VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_DONNEES)
                     If IsNull(VntTempo) Then
                         usTypeID = 0
                     Else
                         usTypeID = CInt(VntTempo)
                     End If
                     VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDBLOC_DONNEES)
                     If IsNull(VntTempo) Then
                         usIDBloc = 0
                     Else
                         usIDBloc = CLng(VntTempo)
                     End If
                 End If
                    
                Call DeleteData(usID, True)
                
            End If
        End If
    Next i

End Sub
Sub SuppHisto()
Dim usID As Long
Dim CptSelect As Integer
Dim bPremierPassage As Boolean
Dim z As Integer
Dim msg As String
Dim reponse As Integer
Dim Texte As String
Dim cpt As Integer
Dim VntTempo As Variant
Dim i As Integer
    
    'rechercher le nb d'entites select.
    CptSelect = 0
    For z = 1 To lvListView.ListItems.COUNT
        'si au moins un item de select.
        If (lvListView.ListItems.Item(z).Selected) Then
            CptSelect = CptSelect + 1
        End If
    Next z

    bPremierPassage = True
    For i = 1 To lvListView.ListItems.COUNT
        'si au moins un item de select.
        If (lvListView.ListItems.Item(i).Selected) Then
            'si premier passage
            If (bPremierPassage = True) Then
                'message de confirmation de suppression
                If (CptSelect > 1) Then
                    msg = DllLoadResString(CLng(5430)) & CHAINE_ESPACE & _
                            CStr(CptSelect) & CHAINE_ESPACE & _
                            DllLoadResString(CLng(5431))
                Else
                    msg = DllLoadResString(CLng(5120)) & lvListView.ListItems.Item(i).Text
                End If
                reponse = MsgBox(msg, vbYesNo + vbQuestion, DllLoadResString(CLng(5037)))
                bPremierPassage = False
            End If

            'si on valide, reponse=oui
            If reponse = vbYes Then
                'sauvegarde le nom de l'histo
                G_TabProjets(G_IndProjetSelect).szNomHisto = lvListView.ListItems.Item(i).Text
                'recupere l'ID histo
                Texte = "SELECT " & COL_ID_HISTO & " FROM " & TABLE_HISTO _
                        & " WHERE " & COL_MNEMO_HISTO & " ='" & lvListView.ListItems.Item(i).Text & "'" _
                        & " AND " & COL_IDEQ_HISTO & " = " & G_TabProjets(G_IndProjetSelect).lIDEq
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_HISTO)
                    If IsNull(VntTempo) Then
                        usID = 0
                    Else
                        usID = CLng(VntTempo)
                    End If
                End If
                
                Call DeleteHistorical(usID)
                
                Call MajNoeudHisto(G_TabProjets(G_IndProjetSelect).szNomHisto, MODE_SUPP)
            End If
        End If
    Next i
End Sub
Sub SuppFichier()
Dim usID As Long
Dim CptSelect As Integer
Dim bPremierPassage As Boolean
Dim z As Integer
Dim msg As String
Dim reponse As Integer
Dim Texte As String
Dim cpt As Integer
Dim VntTempo As Variant
Dim i As Integer
Dim usIDBloc As Long
Dim szMnemo As String
Dim Retour As Long

    'rechercher le nb d'entites select.
    CptSelect = 0
    For z = 1 To lvListView.ListItems.COUNT
        'si au moins un item de select.
        If (lvListView.ListItems.Item(z).Selected) Then
            CptSelect = CptSelect + 1
        End If
    Next z

    bPremierPassage = True

    For i = 1 To lvListView.ListItems.COUNT
        'si au moins un item de select.
        If (lvListView.ListItems.Item(i).Selected) Then
            'si premier passage
            If (bPremierPassage = True) Then
                'message de confirmation de suppression
                If (CptSelect > 1) Then
                    msg = DllLoadResString(CLng(5430)) & CHAINE_ESPACE & _
                            CStr(CptSelect) & CHAINE_ESPACE & _
                            DllLoadResString(CLng(5431))
                Else
                    msg = DllLoadResString(CLng(5121)) & lvListView.ListItems.Item(i).Text
                End If
                reponse = MsgBox(msg, vbYesNo + vbQuestion, DllLoadResString(CLng(5037)))
                bPremierPassage = False
            End If

            'si on valide, reponse=oui
            If reponse = vbYes Then
                'recupere l'ID fichier
                Texte = SELECTFROM & TABLE_FICHIERS _
                        & " WHERE " & COL_MNEMO_FICHIERS & " ='" & lvListView.ListItems.Item(i).Text & "'" _
                        & " AND " & COL_IDEQ_FICHIERS & " = " & G_TabProjets(G_IndProjetSelect).lIDEq
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_FICHIERS)
                    If IsNull(VntTempo) Then
                        usID = 0
                    Else
                        usID = CLng(VntTempo)
                    End If
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_FICHIERS)
                    If IsNull(VntTempo) Then
                        szMnemo = CHAINE_VIDE
                    Else
                        szMnemo = CStr(VntTempo)
                    End If
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDBLOC_FICHIERS)
                    If IsNull(VntTempo) Then
                        usIDBloc = 0
                    Else
                        usIDBloc = CLng(VntTempo)
                    End If
                End If
                
                Call DeleteFile(usID, True)
                
            End If
        End If
    Next i
End Sub

Sub SuppDatation()
Dim usID As Long
Dim CptSelect As Integer
Dim bPremierPassage As Boolean
Dim z As Integer
Dim msg As String
Dim reponse As Integer
Dim Texte As String
Dim cpt As Integer
Dim VntTempo As Variant
Dim i As Integer
Dim usIDBloc As Long
Dim szMnemo As String
Dim Retour As Long

    'rechercher le nb d'entites select.
    CptSelect = 0
    For z = 1 To lvListView.ListItems.COUNT
        'si au moins un item de select.
        If (lvListView.ListItems.Item(z).Selected) Then
            CptSelect = CptSelect + 1
        End If
    Next z

    bPremierPassage = True
    For i = 1 To lvListView.ListItems.COUNT
        'si au moins un item de select.
        If (lvListView.ListItems.Item(i).Selected) Then
            'si premier passage
            If (bPremierPassage = True) Then
                'message de confirmation de suppression
                If (CptSelect > 1) Then
                    msg = DllLoadResString(CLng(5430)) & CHAINE_ESPACE & _
                            CStr(CptSelect) & CHAINE_ESPACE & _
                            DllLoadResString(CLng(5431))
                Else
                    msg = DllLoadResString(CLng(5432)) & lvListView.ListItems.Item(i).Text
                End If
                reponse = MsgBox(msg, vbYesNo + vbQuestion, DllLoadResString(CLng(5037)))
                bPremierPassage = False
            End If

            'si on valide, reponse=oui
            If reponse = vbYes Then
                'recupere l'ID datation
                Texte = SELECTFROM & TABLE_DATATION _
                        & " WHERE " & COL_MNEMO_DATATION & " ='" & lvListView.ListItems.Item(i).Text & "'" _
                        & " AND " & COL_IDEQ_DATATION & " = " & G_TabProjets(G_IndProjetSelect).lIDEq
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_DATATION)
                    If IsNull(VntTempo) Then
                        usID = 0
                    Else
                        usID = CLng(VntTempo)
                    End If
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_DATATION)
                    If IsNull(VntTempo) Then
                        szMnemo = CHAINE_VIDE
                    Else
                        szMnemo = CStr(VntTempo)
                    End If
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDBLOC_DATATION)
                    If IsNull(VntTempo) Then
                        usIDBloc = 0
                    Else
                        usIDBloc = CLng(VntTempo)
                    End If
                End If
                
                Call DeleteDateTime(usID, True)
                
            End If
        End If
    Next i
End Sub
Sub SuppInterpolation()
Dim usID As Long
Dim CptSelect As Integer
Dim bPremierPassage As Boolean
Dim z As Integer
Dim msg As String
Dim reponse As Integer
Dim Texte As String
Dim cpt As Integer
Dim VntTempo As Variant

    'rechercher le nb d'entites select.
    CptSelect = 0
    For z = 1 To lvListView.ListItems.COUNT
        'si au moins un item de select.
        If (lvListView.ListItems.Item(z).Selected) Then
            CptSelect = CptSelect + 1
        End If
    Next z

    bPremierPassage = True
    For z = 1 To lvListView.ListItems.COUNT
        'si au moins un item de select.
        If (lvListView.ListItems.Item(z).Selected) Then
            'si premier passage
            If (bPremierPassage = True) Then
                'message de confirmation de suppression
                If (CptSelect > 1) Then
                    msg = DllLoadResString(CLng(5430)) & CHAINE_ESPACE & _
                            CStr(CptSelect) & CHAINE_ESPACE & _
                            DllLoadResString(CLng(5431))
                Else
                    msg = DllLoadResString(CLng(5305)) & lvListView.ListItems.Item(z).Text
                End If
                reponse = MsgBox(msg, vbYesNo + vbQuestion, DllLoadResString(CLng(5037)))
                bPremierPassage = False
            End If
        
            'si on valide, reponse=oui
            If reponse = vbYes Then
                'recupere l'ID de la var physique
                Texte = "SELECT " & COL_ID_INTERPOLATION & " FROM " & TABLE_INTERPOLATION _
                        & " WHERE " & COL_MNEMO_INTERPOLATION & " ='" & lvListView.ListItems.Item(z).Text & "'"
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_INTERPOLATION)
                    If IsNull(VntTempo) Then
                        usID = 0
                    Else
                        usID = CLng(VntTempo)
                    End If
                End If
                'suppression de la table des points
                Texte = "DROP TABLE " & TABLE_POINT & CStr(usID)
            
                G_TabProjets(G_IndProjetSelect).DbProjet.Execute (Texte)
                
                'detruire la variable
                Texte = "DELETE * FROM " & TABLE_INTERPOLATION & " WHERE " _
                        & COL_ID_INTERPOLATION & "=" & usID
                G_TabProjets(G_IndProjetSelect).DbProjet.Execute (Texte)
                Call SupprimeAdrSnmp(usID, DEVIO_INTERPOLATION)
                
                Call MajTableLink(usID, DEVIO_INTERPOLATION, COL_TYPEDESTI_INHIBE, COL_IDDESTI_INHIBE, TABLE_INHIBE, DEVIO_UNSIGNIFIANT_VBINT)
                
                Call MajTableLink(usID, DEVIO_INTERPOLATION, COL_TYPEDESTI_LNKUF, COL_IDDESTI_LNKUF, TABLE_LNKUF, DEVIO_UNSIGNIFIANT_VBINT)
                
                Call MajTableLink(usID, DEVIO_INTERPOLATION, COL_TYPEDESTI_LNKCONTEXTE, COL_IDDESTI_LNKCONTEXTE, TABLE_LNKCONTEXTE, DEVIO_UNSIGNIFIANT_VBINT)
                
                Call MajTableLink(usID, DEVIO_INTERPOLATION, COL_TYPEDESTI_LNKABAQUE, COL_IDDESTI_LNKABAQUE, TABLE_LNKABAQUE, DEVIO_UNSIGNIFIANT_VBINT)
            End If
        End If
    Next z
End Sub

Sub SuppAbaque()
Dim usID As Long
Dim CptSelect As Integer
Dim bPremierPassage As Boolean
Dim z As Integer
Dim msg As String
Dim reponse As Integer
Dim Texte As String
Dim cpt As Integer
Dim VntTempo As Variant

    'rechercher le nb d'entites select.
    CptSelect = 0
    For z = 1 To lvListView.ListItems.COUNT
        'si au moins un item de select.
        If (lvListView.ListItems.Item(z).Selected) Then
            CptSelect = CptSelect + 1
        End If
    Next z

    bPremierPassage = True
    For z = 1 To lvListView.ListItems.COUNT
        'si au moins un item de select.
        If (lvListView.ListItems.Item(z).Selected) Then
            'si premier passage
            If (bPremierPassage = True) Then
                'message de confirmation de suppression
                If (CptSelect > 1) Then
                    msg = DllLoadResString(CLng(5430)) & CHAINE_ESPACE & _
                            CStr(CptSelect) & CHAINE_ESPACE & _
                            DllLoadResString(CLng(5431))
                Else
                    msg = DllLoadResString(CLng(5313)) & lvListView.ListItems.Item(z).Text
                End If
                reponse = MsgBox(msg, vbYesNo + vbQuestion, DllLoadResString(CLng(5037)))
                bPremierPassage = False
            End If
        
            G_TabProjets(G_IndProjetSelect).szNomAbaque = CHAINE_VIDE
            'si on valide, reponse=oui
            If reponse = vbYes Then
                'sauvegarde le nom de l'uf
                G_TabProjets(G_IndProjetSelect).szNomAbaque = lvListView.ListItems.Item(z).Text
                'recupere l'ID de l'uf a delete
                Texte = "SELECT " & COL_ID_ABAQUE & " FROM " & TABLE_ABAQUE _
                        & " WHERE " & COL_MNEMO_ABAQUE & " ='" & lvListView.ListItems.Item(z).Text & "'"
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_ABAQUE)
                    If IsNull(VntTempo) Then
                        usID = 0
                    Else
                        usID = CLng(VntTempo)
                    End If
                End If
                'detruire toutes les liens dans la table lnk abaque
                Texte = "DELETE * FROM " & TABLE_LNKABAQUE & " WHERE " _
                        & COL_IDSOURCE_LNKABAQUE & "=" & usID
                G_TabProjets(G_IndProjetSelect).DbProjet.Execute (Texte)
                'detruire toutes l'abaque
                Texte = "DELETE * FROM " & TABLE_ABAQUE & " WHERE " _
                        & COL_ID_ABAQUE & "=" & usID
                G_TabProjets(G_IndProjetSelect).DbProjet.Execute (Texte)
                Call SupprimeAdrSnmp(usID, DEVIO_ABAQUE)
                Call MajTableLink(usID, DEVIO_ABAQUE, COL_TYPEDESTI_INHIBE, COL_IDDESTI_INHIBE, TABLE_INHIBE, DEVIO_UNSIGNIFIANT_VBINT)
                Call MajTableLink(usID, DEVIO_ABAQUE, COL_TYPEDESTI_LNKUF, COL_IDDESTI_LNKUF, TABLE_LNKUF, DEVIO_UNSIGNIFIANT_VBINT)
                Call MajTableLink(usID, DEVIO_ABAQUE, COL_TYPEDESTI_LNKCONTEXTE, COL_IDDESTI_LNKCONTEXTE, TABLE_LNKCONTEXTE, DEVIO_UNSIGNIFIANT_VBINT)
                            
                Call MajNoeudAbaque(G_TabProjets(G_IndProjetSelect).szNomAbaque, MODE_SUPP)
            
            End If
        End If
    Next z
End Sub

Sub SuppScript()
Dim usID As Long
Dim CptSelect As Integer
Dim bPremierPassage As Boolean
Dim z As Integer
Dim msg As String
Dim reponse As Integer
Dim Texte As String
Dim cpt As Integer
Dim VntTempo As Variant
Dim szFichier As String

    'rechercher le nb d'entites select.
    CptSelect = 0
    For z = 1 To lvListView.ListItems.COUNT
        'si au moins un item de select.
        If (lvListView.ListItems.Item(z).Selected) Then
            CptSelect = CptSelect + 1
        End If
    Next z

    bPremierPassage = True
    For z = 1 To lvListView.ListItems.COUNT
        'si au moins un item de select.
        If (lvListView.ListItems.Item(z).Selected) Then
            'si premier passage
            If (bPremierPassage = True) Then
                'message de confirmation de suppression
                If (CptSelect > 1) Then
                    msg = DllLoadResString(CLng(5430)) & CHAINE_ESPACE & _
                            CStr(CptSelect) & CHAINE_ESPACE & _
                            DllLoadResString(CLng(5431))
                Else
                    msg = DllLoadResString(CLng(5433)) & lvListView.ListItems.Item(z).Text
                End If
                reponse = MsgBox(msg, vbYesNo + vbQuestion, DllLoadResString(CLng(5037)))
                bPremierPassage = False
            End If
        
            'si on valide, reponse=oui
            If reponse = vbYes Then
                'recupere l'ID datation
                Texte = "SELECT " & COL_ID_SCRIPT & " FROM " & TABLE_SCRIPT _
                        & " WHERE " & COL_MNEMO_SCRIPT & " ='" & lvListView.ListItems.Item(z).Text & "'"
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_SCRIPT)
                    If IsNull(VntTempo) Then
                        usID = 0
                    Else
                        usID = CLng(VntTempo)
                    End If
                End If
                'detruire la variable
                Texte = "DELETE * FROM " & TABLE_SCRIPT & " WHERE " _
                        & COL_ID_SCRIPT & "=" & usID
                G_TabProjets(G_IndProjetSelect).DbProjet.Execute (Texte)
                Call SupprimeAdrSnmp(usID, DEVIO_SCRIPT)
                'delete les fichiers
                szFichier = G_TabProjets(G_IndProjetSelect).CheminScript _
                            & CH_BACKSLASH & lvListView.SelectedItem & CH_ETOILE
                DeleteAFile (szFichier)
                
                Call MajTableLink(usID, DEVIO_SCRIPT, COL_TYPEDESTI_INHIBE, COL_IDDESTI_INHIBE, TABLE_INHIBE, DEVIO_UNSIGNIFIANT_VBINT)
                
                Call MajTableLink(usID, DEVIO_SCRIPT, COL_TYPEDESTI_LNKUF, COL_IDDESTI_LNKUF, TABLE_LNKUF, DEVIO_UNSIGNIFIANT_VBINT)
                
                Call MajTableLink(usID, DEVIO_SCRIPT, COL_TYPEDESTI_LNKCONTEXTE, COL_IDDESTI_LNKCONTEXTE, TABLE_LNKCONTEXTE, DEVIO_UNSIGNIFIANT_VBINT)
                
            End If
        End If
    Next z
End Sub

Sub SuppTache()
Dim usID As Long
Dim CptSelect As Integer
Dim bPremierPassage As Boolean
Dim z As Integer
Dim msg As String
Dim reponse As Integer
Dim Texte As String
Dim cpt As Integer
Dim VntTempo As Variant

    'rechercher le nb d'entites select.
    CptSelect = 0
    For z = 1 To lvListView.ListItems.COUNT
        'si au moins un item de select.
        If (lvListView.ListItems.Item(z).Selected) Then
            CptSelect = CptSelect + 1
        End If
    Next z

    bPremierPassage = True
    For z = 1 To lvListView.ListItems.COUNT
        'si au moins un item de select.
        If (lvListView.ListItems.Item(z).Selected) Then
            'si premier passage
            If (bPremierPassage = True) Then
                'message de confirmation de suppression
                If (CptSelect > 1) Then
                    msg = DllLoadResString(CLng(5430)) & CHAINE_ESPACE & _
                            CStr(CptSelect) & CHAINE_ESPACE & _
                            DllLoadResString(CLng(5431))
                Else
                    msg = DllLoadResString(CLng(5434)) & lvListView.ListItems.Item(z).Text
                End If
                reponse = MsgBox(msg, vbYesNo + vbQuestion, DllLoadResString(CLng(5037)))
                bPremierPassage = False
            End If
        
            'si on valide, reponse=oui
            If reponse = vbYes Then
                'recupere l'ID
                Texte = "SELECT " & COL_ID_TACHES & " FROM " & TABLE_TACHES _
                        & " WHERE " & COL_MNEMO_TACHES & " ='" & lvListView.ListItems.Item(z).Text & "'"
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_TACHES)
                    If IsNull(VntTempo) Then
                        usID = 0
                    Else
                        usID = CLng(VntTempo)
                    End If
                End If
                'detruire la variable
                Texte = "DELETE * FROM " & TABLE_TACHES & " WHERE " _
                        & COL_ID_TACHES & "=" & usID
                G_TabProjets(G_IndProjetSelect).DbProjet.Execute (Texte)
                Call SupprimeAdrSnmp(usID, DEVIO_TASK)
                
                Call MajTableLink(usID, DEVIO_TASK, COL_TYPEDESTI_INHIBE, COL_IDDESTI_INHIBE, TABLE_INHIBE, DEVIO_UNSIGNIFIANT_VBINT)
                
                Call MajTableLink(usID, DEVIO_TASK, COL_TYPESOURCE_INHIBE, COL_IDSOURCE_INHIBE, TABLE_INHIBE, DEVIO_UNSIGNIFIANT_VBINT)
                            
                Call MajTableLink(usID, DEVIO_TASK, COL_TYPEDESTI_LNKUF, COL_IDDESTI_LNKUF, TABLE_LNKUF, DEVIO_UNSIGNIFIANT_VBINT)
                
                Call MajTableLink(usID, DEVIO_TASK, COL_TYPEDESTI_LNKCONTEXTE, COL_IDDESTI_LNKCONTEXTE, TABLE_LNKCONTEXTE, DEVIO_UNSIGNIFIANT_VBINT)
                
                Call MajTableLink(usID, DEVIO_TASK, COL_TYPESOURCE_ACQUISITION, COL_IDSOURCE_ACQUISITION, TABLE_ACQUISITION, DEVIO_UNSIGNIFIANT_VBINT)
                            
                Call MajTableLink(usID, DEVIO_TASK, COL_TYPESOURCE_CONNECTION, COL_IDSOURCE_CONNECTION, TABLE_CONNECTION, DEVIO_UNSIGNIFIANT_VBINT)
                            
                ' Ajout CF 20/02/07
                '===========================================
                'maj DICO
                Call SupprimeInfoDico(lvListView.ListItems.Item(z).Text, 0)
                '===========================================

                
            End If
        End If
    Next z
End Sub

Sub SuppUF()
Dim usID As Long
Dim CptSelect As Integer
Dim bPremierPassage As Boolean
Dim z As Integer
Dim msg As String
Dim reponse As Integer
Dim Texte As String
Dim cpt As Integer
Dim VntTempo As Variant

    'rechercher le nb d'entites select.
    CptSelect = 0
    For z = 1 To lvListView.ListItems.COUNT
        'si au moins un item de select.
        If (lvListView.ListItems.Item(z).Selected) Then
            CptSelect = CptSelect + 1
        End If
    Next z

    bPremierPassage = True
    For z = 1 To lvListView.ListItems.COUNT
        'si au moins un item de select.
        If (lvListView.ListItems.Item(z).Selected) Then
            'si premier passage
            If (bPremierPassage = True) Then
                'message de confirmation de suppression
                If (CptSelect > 1) Then
                    msg = DllLoadResString(CLng(5430)) & CHAINE_ESPACE & _
                            CStr(CptSelect) & CHAINE_ESPACE & _
                            DllLoadResString(CLng(5431))
                Else
                    msg = DllLoadResString(CLng(5274)) & lvListView.ListItems.Item(z).Text
                End If
                reponse = MsgBox(msg, vbYesNo + vbQuestion, DllLoadResString(CLng(5037)))
                bPremierPassage = False
            End If
        
            G_TabProjets(G_IndProjetSelect).szNomUF = CHAINE_VIDE
            'si on valide, reponse=oui
            If reponse = vbYes Then
                'sauvegarde le nom de l'uf
                G_TabProjets(G_IndProjetSelect).szNomUF = lvListView.ListItems.Item(z).Text
                
                 'recupere l'ID de l'uf a delete
                ' Ajout CF 20/02/07 critère equipement
                Texte = "SELECT " & COL_ID_UF & " FROM " & TABLE_UF _
                        & " WHERE " & COL_MNEMO_UF & " ='" & lvListView.ListItems.Item(z).Text & "'" _
                        & " AND " & COL_IDEQ_UF & " = " & G_TabProjets(G_IndProjetSelect).lIDEq
                        
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_UF)
                    If IsNull(VntTempo) Then
                        usID = 0
                    Else
                        usID = CLng(VntTempo)
                    End If
                End If
                
                Call DeleteUF(usID)
                
                Call MajNoeudUF(G_TabProjets(G_IndProjetSelect).szNomUF, MODE_SUPP)
            End If
        End If
    Next z
End Sub

Sub SuppLnkUF()
Dim usID As Long
Dim CptSelect As Integer
Dim bPremierPassage As Boolean
Dim z As Integer
Dim msg As String
Dim reponse As Integer
Dim Texte As String
Dim cpt As Integer
Dim VntTempo As Variant
Dim i As Integer
Dim itmadd

    'rechercher le nb d'entites select.
    CptSelect = 0
    For z = 1 To lvListView.ListItems.COUNT
        'si au moins un item de select.
        If (lvListView.ListItems.Item(z).Selected) Then
            CptSelect = CptSelect + 1
        End If
    Next z

    bPremierPassage = True
    For z = 1 To lvListView.ListItems.COUNT
        'si au moins un item de select.
        If (lvListView.ListItems.Item(z).Selected) Then
            'si premier passage
            If (bPremierPassage = True) Then
                'message de confirmation de suppression
                If (CptSelect > 1) Then
                    msg = DllLoadResString(CLng(5438))
                Else
                    msg = DllLoadResString(CLng(5287)) & lvListView.ListItems.Item(z).Text
                End If
                reponse = MsgBox(msg, vbYesNo + vbQuestion, DllLoadResString(CLng(5037)))
                bPremierPassage = False
            End If
        
            'si on valide, reponse=oui
            If reponse = vbYes Then
                'recupere l'ID de l'uf
                ' Ajout CF 20/02/07 critère equipement
                Texte = "SELECT " & COL_ID_UF & " FROM " & TABLE_UF _
                        & " WHERE " & COL_MNEMO_UF & " ='" & tvTreeView.SelectedItem & "'" _
                        & " AND " & COL_IDEQ_UF & " =" & G_TabProjets(G_IndProjetSelect).lIDEq
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_UF)
                    If IsNull(VntTempo) Then
                        usID = 0
                    Else
                        usID = CLng(VntTempo)
                    End If
                End If
                'recupere l'ID et le type de l'entite liee
                For i = 1 To M_CptLnkUF
                    Set itmadd = lvListView.ListItems.Item(z)
                    If (M_TabLnkUF(i).szMnemo = lvListView.ListItems.Item(z).Text) And _
                        (M_TabLnkUF(i).szNomEq = itmadd.SubItems(2)) Then   ' Modif CF 07/02/07 itmadd.SubItems(2) remplace itmadd.SubItems(1)
                        Exit For
                    End If
                Next i
                
                'detruire toutes les liens dans la table lnkuf
                Texte = "DELETE * FROM " & TABLE_LNKUF & " WHERE " _
                        & COL_IDSOURCE_LNKUF & "=" & usID & _
                        " AND " & COL_IDDESTI_LNKUF & "=" & M_TabLnkUF(i).usIdType & _
                        " AND " & COL_TYPEDESTI_LNKUF & "=" & M_TabLnkUF(i).usType
                G_TabProjets(G_IndProjetSelect).DbProjet.Execute (Texte)
             End If
        End If
    Next z
End Sub

Sub SuppLnkHisto()
Dim usID As Long
Dim CptSelect As Integer
Dim bPremierPassage As Boolean
Dim z As Integer
Dim msg As String
Dim reponse As Integer
Dim Texte As String
Dim cpt As Integer
Dim VntTempo As Variant
Dim i As Integer

    'rechercher le nb d'entites select.
    CptSelect = 0
    For z = 1 To lvListView.ListItems.COUNT
        'si au moins un item de select.
        If (lvListView.ListItems.Item(z).Selected) Then
            CptSelect = CptSelect + 1
        End If
    Next z

    bPremierPassage = True
    For z = 1 To lvListView.ListItems.COUNT
        'si au moins un item de select.
        If (lvListView.ListItems.Item(z).Selected) Then
            'si premier passage
            If (bPremierPassage = True) Then
                'message de confirmation de suppression
                If (CptSelect > 1) Then
                    msg = DllLoadResString(CLng(5572))
                Else
                    msg = DllLoadResString(CLng(5573)) & lvListView.ListItems.Item(z).Text
                End If
                reponse = MsgBox(msg, vbYesNo + vbQuestion, DllLoadResString(CLng(5037)))
                bPremierPassage = False
            End If
        
            'si on valide, reponse=oui
            If reponse = vbYes Then
                'recupere l'ID de l'histo
                Texte = "SELECT " & COL_ID_HISTO & " FROM " & TABLE_HISTO _
                        & " WHERE " & COL_MNEMO_HISTO & " ='" & tvTreeView.SelectedItem & "'" _
                        & " AND " & COL_IDEQ_HISTO & " =" & G_TabProjets(G_IndProjetSelect).lIDEq
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_HISTO)
                    If IsNull(VntTempo) Then
                        usID = 0
                    Else
                        usID = CLng(VntTempo)
                    End If
                End If
                'recupere l'ID et le type de l'entite liee
                For i = 1 To M_CptLnkHisto
                    If (M_TabLnkHisto(i).szMnemo = lvListView.ListItems.Item(z).Text) Then
                        Exit For
                    End If
                Next i
                
                'detruire toutes les liens dans la table lnkhisto
                Texte = "DELETE * FROM " & TABLE_LNKHISTO & " WHERE " _
                        & COL_ID_HISTO & "=" & usID & _
                        " AND " & COL_IDDONNEE_LNKHISTO & "=" & M_TabLnkHisto(i).usIdType & _
                        " AND " & COL_TYPEDONNEE_LNKHISTO & "=" & M_TabLnkHisto(i).usType
                G_TabProjets(G_IndProjetSelect).DbProjet.Execute (Texte)
             End If
        End If
    Next z
End Sub

Sub SuppLnkAbaque()
Dim usID As Long
Dim CptSelect As Integer
Dim bPremierPassage As Boolean
Dim z As Integer
Dim msg As String
Dim reponse As Integer
Dim Texte As String
Dim cpt As Integer
Dim VntTempo As Variant
Dim i As Integer

    'rechercher le nb d'entites select.
    CptSelect = 0
    For z = 1 To lvListView.ListItems.COUNT
        'si au moins un item de select.
        If (lvListView.ListItems.Item(z).Selected) Then
            CptSelect = CptSelect + 1
        End If
    Next z

    bPremierPassage = True
    For z = 1 To lvListView.ListItems.COUNT
        'si au moins un item de select.
        If (lvListView.ListItems.Item(z).Selected) Then
            'si premier passage
            If (bPremierPassage = True) Then
                'message de confirmation de suppression
                If (CptSelect > 1) Then
                    msg = DllLoadResString(CLng(5439))
                Else
                    msg = DllLoadResString(CLng(5314)) & lvListView.ListItems.Item(z).Text
                End If
                reponse = MsgBox(msg, vbYesNo + vbQuestion, DllLoadResString(CLng(5037)))
                bPremierPassage = False
            End If
        
            'si on valide, reponse=oui
            If reponse = vbYes Then
                'recupere l'ID de l'Abaque
                Texte = "SELECT " & COL_ID_ABAQUE & " FROM " & TABLE_ABAQUE _
                        & " WHERE " & COL_MNEMO_ABAQUE & " ='" & tvTreeView.SelectedItem & "'"
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_ABAQUE)
                    If IsNull(VntTempo) Then
                        usID = 0
                    Else
                        usID = CLng(VntTempo)
                    End If
                End If
                'recupere l'ID et le type de l'entite liee
                For i = 1 To M_CptLnkAbaque
                    If (M_TabLnkAbaque(i).szMnemo = lvListView.ListItems.Item(z).Text) Then
                        Exit For
                    End If
                Next i
                
                'detruire toutes les liens dans la table lnkAbaque
                Texte = "DELETE * FROM " & TABLE_LNKABAQUE & " WHERE " _
                        & COL_IDSOURCE_LNKABAQUE & "=" & usID & _
                        " AND " & COL_IDDESTI_LNKABAQUE & "=" & M_TabLnkAbaque(i).usIdType & _
                        " AND " & COL_TYPEDESTI_LNKABAQUE & "=" & M_TabLnkAbaque(i).usType
                G_TabProjets(G_IndProjetSelect).DbProjet.Execute (Texte)
             End If
        End If
    Next z
End Sub

Sub SuppLnkContexte()
Dim usID As Long
Dim CptSelect As Integer
Dim bPremierPassage As Boolean
Dim z As Integer
Dim msg As String
Dim reponse As Integer
Dim Texte As String
Dim cpt As Integer
Dim VntTempo As Variant
Dim i As Integer
Dim itmadd

    'rechercher le nb d'entites select.
    CptSelect = 0
    For z = 1 To lvListView.ListItems.COUNT
        'si au moins un item de select.
        If (lvListView.ListItems.Item(z).Selected) Then
            CptSelect = CptSelect + 1
        End If
    Next z

    bPremierPassage = True
    For z = 1 To lvListView.ListItems.COUNT
        'si au moins un item de select.
        If (lvListView.ListItems.Item(z).Selected) Then
            'si premier passage
            If (bPremierPassage = True) Then
                'message de confirmation de suppression
                If (CptSelect > 1) Then
                    msg = DllLoadResString(CLng(5437))
                Else
                    msg = DllLoadResString(CLng(5299)) & lvListView.ListItems.Item(z).Text
                End If
                reponse = MsgBox(msg, vbYesNo + vbQuestion, DllLoadResString(CLng(5037)))
                bPremierPassage = False
            End If
        
            'si on valide, reponse=oui
            If reponse = vbYes Then
                'recupere l'ID de l'uf
                Texte = "SELECT " & COL_ID_CONTEXTE & " FROM " & TABLE_CONTEXTE _
                        & " WHERE " & COL_MNEMO_CONTEXTE & " ='" & tvTreeView.SelectedItem & "'"
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_CONTEXTE)
                    If IsNull(VntTempo) Then
                        usID = 0
                    Else
                        usID = CLng(VntTempo)
                    End If
                End If
                'recupere l'ID et le type de l'entite liee
                For i = 1 To M_CptLnkContexte
                    Set itmadd = lvListView.ListItems.Item(z)
                    If (M_TabLnkContexte(i).szMnemo = lvListView.ListItems.Item(z).Text) And _
                        (M_TabLnkContexte(i).szNomEq = itmadd.SubItems(1)) Then
                        '@@ voir si M_TabLnkContexte(i).szNomEq maj pour chrono .....
                        Exit For
                    End If
                Next i
                
                'detruire toutes les liens dans la table lnkuf
                Texte = "DELETE * FROM " & TABLE_LNKCONTEXTE & " WHERE " _
                        & COL_IDSOURCE_LNKCONTEXTE & "=" & usID & _
                        " AND " & COL_IDDESTI_LNKCONTEXTE & "=" & M_TabLnkContexte(i).usIdType & _
                        " AND " & COL_TYPEDESTI_LNKCONTEXTE & "=" & M_TabLnkContexte(i).usType
                G_TabProjets(G_IndProjetSelect).DbProjet.Execute (Texte)
             End If
        End If
    Next z
End Sub

Sub SuppContexte()
Dim usID As Long
Dim CptSelect As Integer
Dim bPremierPassage As Boolean
Dim z As Integer
Dim msg As String
Dim reponse As Integer
Dim Texte As String
Dim cpt As Integer
Dim VntTempo As Variant
Dim i As Integer

    'rechercher le nb d'entites select.
    CptSelect = 0
    For z = 1 To lvListView.ListItems.COUNT
        'si au moins un item de select.
        If (lvListView.ListItems.Item(z).Selected) Then
            CptSelect = CptSelect + 1
        End If
    Next z

    bPremierPassage = True
    For z = 1 To lvListView.ListItems.COUNT
        'si au moins un item de select.
        If (lvListView.ListItems.Item(z).Selected) Then
            'si premier passage
            If (bPremierPassage = True) Then
                'message de confirmation de suppression
                If (CptSelect > 1) Then
                    msg = DllLoadResString(CLng(5430)) & CHAINE_ESPACE & _
                            CStr(CptSelect) & CHAINE_ESPACE & _
                            DllLoadResString(CLng(5431))
                Else
                    msg = DllLoadResString(CLng(5298)) & lvListView.ListItems.Item(z).Text
                End If
                reponse = MsgBox(msg, vbYesNo + vbQuestion, DllLoadResString(CLng(5037)))
                bPremierPassage = False
            End If
        
            G_TabProjets(G_IndProjetSelect).szNomContexte = CHAINE_VIDE
            'si on valide, reponse=oui
            If reponse = vbYes Then
                'sauvegarde le nom du contexte
                G_TabProjets(G_IndProjetSelect).szNomContexte = lvListView.ListItems.Item(z).Text
                'recupere l'ID de l'uf a delete
                Texte = "SELECT " & COL_ID_CONTEXTE & " FROM " & TABLE_CONTEXTE _
                        & " WHERE " & COL_MNEMO_CONTEXTE & " ='" & lvListView.ListItems.Item(z).Text & "'"
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_CONTEXTE)
                    If IsNull(VntTempo) Then
                        usID = 0
                    Else
                        usID = CLng(VntTempo)
                    End If
                End If
                'detruire toutes les liens dans la table lnkcontexte
                Texte = "DELETE * FROM " & TABLE_LNKCONTEXTE & " WHERE " _
                        & COL_IDSOURCE_LNKCONTEXTE & "=" & usID
                G_TabProjets(G_IndProjetSelect).DbProjet.Execute (Texte)
                'detruire tout le contexte
                Texte = "DELETE * FROM " & TABLE_CONTEXTE & " WHERE " _
                        & COL_ID_CONTEXTE & "=" & usID
                G_TabProjets(G_IndProjetSelect).DbProjet.Execute (Texte)
                Call SupprimeAdrSnmp(usID, DEVIO_CONTEXT)
                
                Call MajTableLink(usID, DEVIO_CONTEXT, COL_TYPEDESTI_INHIBE, COL_IDDESTI_INHIBE, TABLE_INHIBE, DEVIO_UNSIGNIFIANT_VBINT)
                
                Call MajTableLink(usID, DEVIO_CONTEXT, COL_TYPEDESTI_LNKUF, COL_IDDESTI_LNKUF, TABLE_LNKUF, DEVIO_UNSIGNIFIANT_VBINT)
                
                Call MajTableLink(usID, DEVIO_CONTEXT, COL_TYPEDESTI_LNKCONTEXTE, COL_IDDESTI_LNKCONTEXTE, TABLE_LNKCONTEXTE, DEVIO_UNSIGNIFIANT_VBINT)
                
                Call MajNoeudContexte(G_TabProjets(G_IndProjetSelect).szNomContexte, MODE_SUPP)
                            
            End If
        End If
    Next z
End Sub

Sub SuppApplExt()
Dim usID As Long
Dim CptSelect As Integer
Dim bPremierPassage As Boolean
Dim z As Integer
Dim msg As String
Dim reponse As Integer
Dim Texte As String
Dim cpt As Integer
Dim VntTempo As Variant

    'rechercher le nb d'entites select.
    CptSelect = 0
    For z = 1 To lvListView.ListItems.COUNT
        'si au moins un item de select.
        If (lvListView.ListItems.Item(z).Selected) Then
            CptSelect = CptSelect + 1
        End If
    Next z

    bPremierPassage = True
    For z = 1 To lvListView.ListItems.COUNT
        'si au moins un item de select.
        If (lvListView.ListItems.Item(z).Selected) Then
            'si premier passage
            If (bPremierPassage = True) Then
                'message de confirmation de suppression
                If (CptSelect > 1) Then
                    msg = DllLoadResString(CLng(5430)) & CHAINE_ESPACE & _
                            CStr(CptSelect) & CHAINE_ESPACE & _
                            DllLoadResString(CLng(5431))
                Else
                    msg = DllLoadResString(CLng(5616)) & lvListView.ListItems.Item(z).Text
                End If
                reponse = MsgBox(msg, vbYesNo + vbQuestion, DllLoadResString(CLng(5037)))
                bPremierPassage = False
            End If
        
            G_TabProjets(G_IndProjetSelect).szNomApplExt = CHAINE_VIDE
            'si on valide, reponse=oui
            If reponse = vbYes Then
                'sauvegarde le nom de l'uf
                G_TabProjets(G_IndProjetSelect).szNomApplExt = lvListView.ListItems.Item(z).Text
                'recupere l'ID de l'uf a delete
                Texte = "SELECT " & COL_APPL_AUTO & " FROM " & TDB_APPLEXT _
                        & " WHERE " & COL_APPL_MNEMO & " ='" & lvListView.ListItems.Item(z).Text & "'"
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_APPL_AUTO)
                    If IsNull(VntTempo) Then
                        usID = 0
                    Else
                        usID = CLng(VntTempo)
                    End If
                End If
                
                G_TabProjets(G_IndProjetSelect).lIDApplExt = usID
                
                'detruire toutes l'abaque
                Texte = "DELETE * FROM " & TDB_APPLEXT & " WHERE " _
                        & COL_APPL_AUTO & " = " & usID
                G_TabProjets(G_IndProjetSelect).DbProjet.Execute (Texte)
                            
                Call MajNoeudApplExt(G_TabProjets(G_IndProjetSelect).szNomApplExt, MODE_SUPP)
            
            End If
        End If
    Next z
End Sub

Sub MajTableLnkUF()
Dim usID As Long
Dim usType As Integer
Dim z As Integer
Dim Texte As String
Dim cpt As Integer
Dim VntTempo As Variant
Dim IDUF As Long

    For z = 0 To G_CptTabDonneesSel - 1
        G_szDonneesSel = G_szTabDonneesSel(z)
    
        If (G_szDonneesSel <> CHAINE_VIDE) Then
            'maj de la table lnkuf
            usType = 0
            usID = 0
            'suivant le type d'entite
            Select Case G_szTypeEntite
                Case CARTES
                    'recuperer l'id de la carte select
                    Texte = "SELECT " & COL_ID_CARTES & " FROM " & TABLE_CARTES _
                            & " WHERE " & COL_MNEMO_CARTES & " = '" & G_szDonneesSel & "'"
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_CARTES)
                        If IsNull(VntTempo) Then
                           usID = 0
                        Else
                            usID = CLng(VntTempo)
                        End If
                        usType = DEVIO_BOARD
                    End If
                
                Case INTERFCANAL
                    'recuperer l'id de l'interf canal select
                    Texte = "SELECT " & COL_ID_INTERFCANAL & " FROM " & TABLE_INTERFCANAL _
                            & " WHERE " & COL_MNEMO_INTERFCANAL & " = '" & G_szDonneesSel & "'"
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_INTERFCANAL)
                        If IsNull(VntTempo) Then
                           usID = 0
                        Else
                            usID = CLng(VntTempo)
                        End If
                        usType = DEVIO_CHANNEL_INTERFACE
                    End If
                Case CANAL
                    'recuperer l'id de l'interf canal select
                    Texte = "SELECT " & COL_ID_CANAL & " FROM " & TABLE_CANAL _
                            & " WHERE " & COL_MNEMO_CANAL & " = '" & G_szDonneesSel & "'"
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_CANAL)
                        If IsNull(VntTempo) Then
                           usID = 0
                        Else
                            usID = CLng(VntTempo)
                        End If
                        usType = DEVIO_CHANNEL
                    End If
                Case INTERFEQ
                    'recuperer l'id de l'interf eq select
                    Texte = "SELECT " & COL_ID_INTERFEQ & " FROM " & TABLE_INTERFEQ _
                            & " WHERE " & COL_MNEMO_INTERFEQ & " = '" & G_szDonneesSel & "'"
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_INTERFEQ)
                        If IsNull(VntTempo) Then
                           usID = 0
                        Else
                            usID = CLng(VntTempo)
                        End If
                        usType = DEVIO_EQUIPMENT_INTERFACE
                    End If
                Case EQ
                    'recuperer l'id de l' eq select
                    Texte = "SELECT " & COL_ID_EQ & " FROM " & TABLE_EQ _
                            & " WHERE " & COL_MNEMO_EQ & " = '" & G_szDonneesSel & "'"
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_EQ)
                        If IsNull(VntTempo) Then
                           usID = 0
                        Else
                            usID = CLng(VntTempo)
                        End If
                        usType = DEVIO_EQUIPMENT
                    End If
                Case BLOC
                    'recuperer l'id du bloc select
                    Texte = "SELECT " & COL_ID_BLOCS & " FROM " & TABLE_BLOCS _
                            & " WHERE " & COL_MNEMO_BLOCS & " = '" & G_szDonneesSel & "'" _
                            & " AND " & COL_IDEQ_BLOCS & " =" & G_lIDEqListeEntite
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_BLOCS)
                        If IsNull(VntTempo) Then
                           usID = 0
                        Else
                            usID = CLng(VntTempo)
                        End If
                        usType = DEVIO_BLOC
                    End If
                Case DONNEES
                    'recuperer l'id de la donnees select
                    Texte = "SELECT * FROM " & TABLE_DONNEES _
                            & " WHERE " & COL_MNEMO_DONNEES & " = '" & G_szDonneesSel & "'" _
                            & " AND " & COL_IDEQ_DONNEES & " =" & G_lIDEqListeEntite
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_DONNEES)
                        If IsNull(VntTempo) Then
                           usID = 0
                        Else
                            usID = CLng(VntTempo)
                        End If
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_DONNEES)
                        If IsNull(VntTempo) Then
                           usType = 0
                        Else
                            usType = CLng(VntTempo)
                        End If
                        
                    End If
                Case HISTO
                    'recuperer l'id de l'histo select
                    Texte = "SELECT " & COL_ID_HISTO & " FROM " & TABLE_HISTO _
                            & " WHERE " & COL_MNEMO_HISTO & " = '" & G_szDonneesSel & "'" _
                            & " AND " & COL_IDEQ_HISTO & " =" & G_lIDEqListeEntite
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_HISTO)
                        If IsNull(VntTempo) Then
                           usID = 0
                        Else
                            usID = CLng(VntTempo)
                        End If
                        usType = DEVIO_DATA_HISTORICAL
                    End If
                Case FICHIERS
                    'recuperer l'id du fichier select
                    Texte = "SELECT " & COL_ID_FICHIERS & " FROM " & TABLE_FICHIERS _
                            & " WHERE " & COL_MNEMO_FICHIERS & " = '" & G_szDonneesSel & "'" _
                            & " AND " & COL_IDEQ_FICHIERS & " =" & G_lIDEqListeEntite
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_FICHIERS)
                        If IsNull(VntTempo) Then
                           usID = 0
                        Else
                            usID = CLng(VntTempo)
                        End If
                        usType = DEVIO_DATA_FILE
                    End If
                Case DATATION
                    'recuperer l'id de la datation select
                    Texte = "SELECT " & COL_ID_DATATION & " FROM " & TABLE_DATATION _
                            & " WHERE " & COL_MNEMO_DATATION & " = '" & G_szDonneesSel & "'" _
                            & " AND " & COL_IDEQ_DATATION & " =" & G_lIDEqListeEntite
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_DATATION)
                        If IsNull(VntTempo) Then
                           usID = 0
                        Else
                            usID = CLng(VntTempo)
                        End If
                        usType = DEVIO_DATA_DAY_TIME
                    End If
                    
                Case VAR_LOG
                    'recuperer l'id de la var log select.
                    Texte = "SELECT " & COL_ID_VARLOG & " FROM " & TABLE_VARLOG _
                            & " WHERE " & COL_MNEMO_VARLOG & " = '" & G_szDonneesSel & "'" _
                            & " AND " & COL_IDEQ_VARLOG & " =" & G_lIDEqListeEntite
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_VARLOG)
                        If IsNull(VntTempo) Then
                           usID = 0
                        Else
                            usID = CLng(VntTempo)
                        End If
                        usType = DEVIO_DATA_LOGICAL
                    End If
                
                Case VAR_ALARM
                    'recuperer l'id de la var alarm select.
                    Texte = "SELECT " & COL_ID_VARALARM & " FROM " & TABLE_VARALARM _
                            & " WHERE " & COL_MNEMO_VARALARM & " = '" & G_szDonneesSel & "'" _
                            & " AND " & COL_IDEQ_VARALARM & " =" & G_lIDEqListeEntite
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_VARALARM)
                        If IsNull(VntTempo) Then
                           usID = 0
                        Else
                            usID = CLng(VntTempo)
                        End If
                        usType = DEVIO_DATA_ALARM
                    End If
                
                Case VAR_CHRONO
                    'recuperer l'id de la var chrono select.
                    Texte = "SELECT " & COL_ID_VARCHRONO & " FROM " & TABLE_VARCHRONO _
                            & " WHERE " & COL_MNEMO_VARCHRONO & " = '" & G_szDonneesSel & "'" _
                            & " AND " & COL_IDEQ_VARCHRONO & " =" & G_lIDEqListeEntite
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_VARCHRONO)
                        If IsNull(VntTempo) Then
                           usID = 0
                        Else
                            usID = CLng(VntTempo)
                        End If
                        usType = DEVIO_DATA_CHRONOMETER
                    End If
                Case VAR_COMPT
                    'recuperer l'id de la var compteur select.
                    Texte = "SELECT " & COL_ID_VARCOMPTEUR & " FROM " & TABLE_VARCOMPTEUR _
                            & " WHERE " & COL_MNEMO_VARCOMPTEUR & " = '" & G_szDonneesSel & "'" _
                            & " AND " & COL_IDEQ_VARCOMPTEUR & " =" & G_lIDEqListeEntite
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_VARCOMPTEUR)
                        If IsNull(VntTempo) Then
                           usID = 0
                        Else
                            usID = CLng(VntTempo)
                        End If
                        usType = DEVIO_DATA_COUNTER
                    End If
                Case VAR_PHYS
                    'recuperer l'id de la var select.
                    Texte = "SELECT " & COL_ID_VARPHYSI & " FROM " & TABLE_VARPHYSI _
                            & " WHERE " & COL_MNEMO_VARPHYSI & " = '" & G_szDonneesSel & "'" _
                            & " AND " & COL_IDEQ_VARPHYSI & " =" & G_lIDEqListeEntite
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_VARPHYSI)
                        If IsNull(VntTempo) Then
                           usID = 0
                        Else
                            usID = CLng(VntTempo)
                        End If
                        usType = DEVIO_DATA_PHYSICAL
                    End If
                Case INTERPOLATION
                    'recuperer l'id de la var INTERPOLATION select.
                    Texte = "SELECT " & COL_ID_INTERPOLATION & " FROM " & TABLE_INTERPOLATION _
                            & " WHERE " & COL_MNEMO_INTERPOLATION & " = '" & G_szDonneesSel & "'"
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_INTERPOLATION)
                        If IsNull(VntTempo) Then
                           usID = 0
                        Else
                            usID = CLng(VntTempo)
                        End If
                        usType = DEVIO_INTERPOLATION
                    End If
                    
                Case ABAQUE
                    'recuperer l'id de la var INTERPOLATION select.
                    Texte = "SELECT " & COL_ID_ABAQUE & " FROM " & TABLE_ABAQUE _
                            & " WHERE " & COL_MNEMO_ABAQUE & " = '" & G_szDonneesSel & "'"
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_ABAQUE)
                        If IsNull(VntTempo) Then
                           usID = 0
                        Else
                            usID = CLng(VntTempo)
                        End If
                        usType = DEVIO_ABAQUE
                    End If
                    
                Case VAR_SCRIPT
                    'recuperer l'id de la var select.
                    Texte = "SELECT " & COL_ID_SCRIPT & " FROM " & TABLE_SCRIPT _
                            & " WHERE " & COL_MNEMO_SCRIPT & " = '" & G_szDonneesSel & "'"
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_SCRIPT)
                        If IsNull(VntTempo) Then
                           usID = 0
                        Else
                            usID = CLng(VntTempo)
                        End If
                        usType = DEVIO_SCRIPT
                    End If
                    
                Case VAR_TACHE
                    'recuperer l'id de la var select.
                    Texte = "SELECT " & COL_ID_TACHES & " FROM " & TABLE_TACHES _
                            & " WHERE " & COL_MNEMO_TACHES & " = '" & G_szDonneesSel & "'"
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_TACHES)
                        If IsNull(VntTempo) Then
                           usID = 0
                        Else
                            usID = CLng(VntTempo)
                        End If
                        usType = DEVIO_TASK
                    End If
                    
                Case UF
                    'recuperer l'id de la var select.
                    Texte = "SELECT " & COL_ID_UF & " FROM " & TABLE_UF _
                            & " WHERE " & COL_MNEMO_UF & " = '" & G_szDonneesSel & "'"
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_UF)
                        If IsNull(VntTempo) Then
                           usID = 0
                        Else
                            usID = CLng(VntTempo)
                        End If
                        usType = DEVIO_GROUP
                    End If
                    
                Case CONTEXTE
                    'recuperer l'id de la var select.
                    Texte = "SELECT " & COL_ID_CONTEXTE & " FROM " & TABLE_CONTEXTE _
                            & " WHERE " & COL_MNEMO_CONTEXTE & " = '" & G_szDonneesSel & "'"
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_CONTEXTE)
                        If IsNull(VntTempo) Then
                           usID = 0
                        Else
                            usID = CLng(VntTempo)
                        End If
                        usType = DEVIO_CONTEXT
                    End If
                    
            End Select
    
            'recuperer l'id de l'UF select.
            Texte = "SELECT * FROM " & TABLE_UF & " WHERE " & _
                    COL_MNEMO_UF & "='" & tvTreeView.SelectedItem & "'"
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            IDUF = 0
            If (cpt > 0) Then
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                IDUF = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_UF)
            End If
        
            'ajoute le nouv enreg
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_LNKUF)
            G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDSOURCE_LNKUF) = IDUF
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPESOURCE_LNKUF) = DEVIO_GROUP
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDDESTI_LNKUF) = usID
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPEDESTI_LNKUF) = usType
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMODESTI_LNKUF) = G_szDonneesSel
            'Maj dans la table
            G_TabProjets(G_IndProjetSelect).RstProjet.Update
                    
        End If
    Next z
End Sub


Sub MajTableLnkContexte()
Dim usID As Long
Dim usType As Integer
Dim z As Integer
Dim Texte As String
Dim cpt As Integer
Dim VntTempo As Variant
Dim IDContexte As Long

    For z = 0 To G_CptTabDonneesSel - 1
        G_szDonneesSel = G_szTabDonneesSel(z)

        If (G_szDonneesSel <> CHAINE_VIDE) Then
            'maj de la table lnkuf
            usType = 0
            usID = 0
            'suivant le type d'entite
            Select Case G_szTypeEntite
                Case CARTES
                    'recuperer l'id de la carte select
                    Texte = "SELECT " & COL_ID_CARTES & " FROM " & TABLE_CARTES _
                            & " WHERE " & COL_MNEMO_CARTES & " = '" & G_szDonneesSel & "'"
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_CARTES)
                        If IsNull(VntTempo) Then
                           usID = 0
                        Else
                            usID = CLng(VntTempo)
                        End If
                        usType = DEVIO_BOARD
                    End If
                
                Case INTERFCANAL
                    'recuperer l'id de l'interf canal select
                    Texte = "SELECT " & COL_ID_INTERFCANAL & " FROM " & TABLE_INTERFCANAL _
                            & " WHERE " & COL_MNEMO_INTERFCANAL & " = '" & G_szDonneesSel & "'"
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_INTERFCANAL)
                        If IsNull(VntTempo) Then
                           usID = 0
                        Else
                            usID = CLng(VntTempo)
                        End If
                        usType = DEVIO_CHANNEL_INTERFACE
                    End If
                Case CANAL
                    'recuperer l'id de l'interf canal select
                    Texte = "SELECT " & COL_ID_CANAL & " FROM " & TABLE_CANAL _
                            & " WHERE " & COL_MNEMO_CANAL & " = '" & G_szDonneesSel & "'"
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_CANAL)
                        If IsNull(VntTempo) Then
                           usID = 0
                        Else
                            usID = CLng(VntTempo)
                        End If
                        usType = DEVIO_CHANNEL
                    End If
                Case INTERFEQ
                    'recuperer l'id de l'interf eq select
                    Texte = "SELECT " & COL_ID_INTERFEQ & " FROM " & TABLE_INTERFEQ _
                            & " WHERE " & COL_MNEMO_INTERFEQ & " = '" & G_szDonneesSel & "'"
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_INTERFEQ)
                        If IsNull(VntTempo) Then
                           usID = 0
                        Else
                            usID = CLng(VntTempo)
                        End If
                        usType = DEVIO_EQUIPMENT_INTERFACE
                    End If
                Case EQ
                    'recuperer l'id de l' eq select
                    Texte = "SELECT " & COL_ID_EQ & " FROM " & TABLE_EQ _
                            & " WHERE " & COL_MNEMO_EQ & " = '" & G_szDonneesSel & "'"
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_EQ)
                        If IsNull(VntTempo) Then
                           usID = 0
                        Else
                            usID = CLng(VntTempo)
                        End If
                        usType = DEVIO_EQUIPMENT
                    End If
                Case BLOC
                    'recuperer l'id du bloc select
                    Texte = "SELECT " & COL_ID_BLOCS & " FROM " & TABLE_BLOCS _
                            & " WHERE " & COL_MNEMO_BLOCS & " = '" & G_szDonneesSel & "'" _
                            & " AND " & COL_IDEQ_BLOCS & " =" & G_lIDEqListeEntite
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_BLOCS)
                        If IsNull(VntTempo) Then
                           usID = 0
                        Else
                            usID = CLng(VntTempo)
                        End If
                        usType = DEVIO_BLOC
                    End If
                Case DONNEES
                    'recuperer l'id de la donnees select
                    Texte = "SELECT * FROM " & TABLE_DONNEES _
                            & " WHERE " & COL_MNEMO_DONNEES & " = '" & G_szDonneesSel & "'" _
                            & " AND " & COL_IDEQ_DONNEES & " =" & G_lIDEqListeEntite
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_DONNEES)
                        If IsNull(VntTempo) Then
                           usID = 0
                        Else
                            usID = CLng(VntTempo)
                        End If
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_DONNEES)
                        If IsNull(VntTempo) Then
                           usType = 0
                        Else
                            usType = CLng(VntTempo)
                        End If
                        
                    End If
                Case HISTO
                    'recuperer l'id de l'histo select
                    Texte = "SELECT " & COL_ID_HISTO & " FROM " & TABLE_HISTO _
                            & " WHERE " & COL_MNEMO_HISTO & " = '" & G_szDonneesSel & "'" _
                            & " AND " & COL_IDEQ_HISTO & " =" & G_lIDEqListeEntite
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_HISTO)
                        If IsNull(VntTempo) Then
                           usID = 0
                        Else
                            usID = CLng(VntTempo)
                        End If
                        usType = DEVIO_DATA_HISTORICAL
                    End If
                Case FICHIERS
                    'recuperer l'id du fichier select
                    Texte = "SELECT " & COL_ID_FICHIERS & " FROM " & TABLE_FICHIERS _
                            & " WHERE " & COL_MNEMO_FICHIERS & " = '" & G_szDonneesSel & "'" _
                            & " AND " & COL_IDEQ_FICHIERS & " =" & G_lIDEqListeEntite
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_FICHIERS)
                        If IsNull(VntTempo) Then
                           usID = 0
                        Else
                            usID = CLng(VntTempo)
                        End If
                        usType = DEVIO_DATA_FILE
                    End If
                Case DATATION
                    'recuperer l'id de la datation select
                    Texte = "SELECT " & COL_ID_DATATION & " FROM " & TABLE_DATATION _
                            & " WHERE " & COL_MNEMO_DATATION & " = '" & G_szDonneesSel & "'" _
                            & " AND " & COL_IDEQ_DATATION & " =" & G_lIDEqListeEntite
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_DATATION)
                        If IsNull(VntTempo) Then
                           usID = 0
                        Else
                            usID = CLng(VntTempo)
                        End If
                        usType = DEVIO_DATA_DAY_TIME
                    End If
                    
                Case VAR_LOG
                    'recuperer l'id de la var log select.
                    Texte = "SELECT " & COL_ID_VARLOG & " FROM " & TABLE_VARLOG _
                            & " WHERE " & COL_MNEMO_VARLOG & " = '" & G_szDonneesSel & "'" _
                            & " AND " & COL_IDEQ_VARLOG & " =" & G_lIDEqListeEntite
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_VARLOG)
                        If IsNull(VntTempo) Then
                           usID = 0
                        Else
                            usID = CLng(VntTempo)
                        End If
                        usType = DEVIO_DATA_LOGICAL
                    End If
                    
                Case VAR_ALARM
                    'recuperer l'id de la var alarm select.
                    Texte = "SELECT " & COL_ID_VARALARM & " FROM " & TABLE_VARALARM _
                            & " WHERE " & COL_MNEMO_VARALARM & " = '" & G_szDonneesSel & "'" _
                            & " AND " & COL_IDEQ_VARALARM & " =" & G_lIDEqListeEntite
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_VARALARM)
                        If IsNull(VntTempo) Then
                           usID = 0
                        Else
                            usID = CLng(VntTempo)
                        End If
                        usType = DEVIO_DATA_ALARM
                    End If
                    
                Case VAR_CHRONO
                    'recuperer l'id de la var chrono select.
                    Texte = "SELECT " & COL_ID_VARCHRONO & " FROM " & TABLE_VARCHRONO _
                            & " WHERE " & COL_MNEMO_VARCHRONO & " = '" & G_szDonneesSel & "'" _
                            & " AND " & COL_IDEQ_VARCHRONO & " =" & G_lIDEqListeEntite
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_VARCHRONO)
                        If IsNull(VntTempo) Then
                           usID = 0
                        Else
                            usID = CLng(VntTempo)
                        End If
                        usType = DEVIO_DATA_CHRONOMETER
                    End If
                Case VAR_COMPT
                    'recuperer l'id de la var compteur select.
                    Texte = "SELECT " & COL_ID_VARCOMPTEUR & " FROM " & TABLE_VARCOMPTEUR _
                            & " WHERE " & COL_MNEMO_VARCOMPTEUR & " = '" & G_szDonneesSel & "'" _
                            & " AND " & COL_IDEQ_VARCOMPTEUR & " =" & G_lIDEqListeEntite
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_VARCOMPTEUR)
                        If IsNull(VntTempo) Then
                           usID = 0
                        Else
                            usID = CLng(VntTempo)
                        End If
                        usType = DEVIO_DATA_COUNTER
                    End If
                Case VAR_PHYS
                    'recuperer l'id de la var select.
                    Texte = "SELECT " & COL_ID_VARPHYSI & " FROM " & TABLE_VARPHYSI _
                            & " WHERE " & COL_MNEMO_VARPHYSI & " = '" & G_szDonneesSel & "'" _
                            & " AND " & COL_IDEQ_VARPHYSI & " =" & G_lIDEqListeEntite
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_VARPHYSI)
                        If IsNull(VntTempo) Then
                           usID = 0
                        Else
                            usID = CLng(VntTempo)
                        End If
                        usType = DEVIO_DATA_PHYSICAL
                    End If
                Case INTERPOLATION
                    'recuperer l'id de la var select.
                    Texte = "SELECT " & COL_ID_INTERPOLATION & " FROM " & TABLE_INTERPOLATION _
                            & " WHERE " & COL_MNEMO_INTERPOLATION & " = '" & G_szDonneesSel & "'"
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_INTERPOLATION)
                        If IsNull(VntTempo) Then
                           usID = 0
                        Else
                            usID = CLng(VntTempo)
                        End If
                        usType = DEVIO_INTERPOLATION
                    End If
                    
                Case ABAQUE
                    'recuperer l'id de la var select.
                    Texte = "SELECT " & COL_ID_ABAQUE & " FROM " & TABLE_ABAQUE _
                            & " WHERE " & COL_MNEMO_ABAQUE & " = '" & G_szDonneesSel & "'"
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_ABAQUE)
                        If IsNull(VntTempo) Then
                           usID = 0
                        Else
                            usID = CLng(VntTempo)
                        End If
                        usType = DEVIO_ABAQUE
                    End If
                    
                Case VAR_SCRIPT
                    'recuperer l'id de la var select.
                    Texte = "SELECT " & COL_ID_SCRIPT & " FROM " & TABLE_SCRIPT _
                            & " WHERE " & COL_MNEMO_SCRIPT & " = '" & G_szDonneesSel & "'"
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_SCRIPT)
                        If IsNull(VntTempo) Then
                           usID = 0
                        Else
                            usID = CLng(VntTempo)
                        End If
                        usType = DEVIO_SCRIPT
                    End If
                    
                Case VAR_TACHE
                    'recuperer l'id de la var select.
                    Texte = "SELECT " & COL_ID_TACHES & " FROM " & TABLE_TACHES _
                            & " WHERE " & COL_MNEMO_TACHES & " = '" & G_szDonneesSel & "'"
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_TACHES)
                        If IsNull(VntTempo) Then
                           usID = 0
                        Else
                            usID = CLng(VntTempo)
                        End If
                        usType = DEVIO_TASK
                    End If
                    
                Case UF
                    'recuperer l'id de la var select.
                    Texte = "SELECT " & COL_ID_UF & " FROM " & TABLE_UF _
                            & " WHERE " & COL_MNEMO_UF & " = '" & G_szDonneesSel & "'"
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_UF)
                        If IsNull(VntTempo) Then
                           usID = 0
                        Else
                            usID = CLng(VntTempo)
                        End If
                        usType = DEVIO_GROUP
                    End If
                    
                Case CONTEXTE
                    'recuperer l'id de la var select.
                    Texte = "SELECT " & COL_ID_CONTEXTE & " FROM " & TABLE_CONTEXTE _
                            & " WHERE " & COL_MNEMO_CONTEXTE & " = '" & G_szDonneesSel & "'"
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If (cpt > 0) Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_CONTEXTE)
                        If IsNull(VntTempo) Then
                           usID = 0
                        Else
                            usID = CLng(VntTempo)
                        End If
                        usType = DEVIO_CONTEXT
                    End If
                    
            End Select
    
            'recuperer l'id du contexte select.
            Texte = "SELECT * FROM " & TABLE_CONTEXTE & " WHERE " & _
                    COL_MNEMO_CONTEXTE & "='" & tvTreeView.SelectedItem & "'"
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            IDContexte = 0
            If (cpt > 0) Then
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                IDContexte = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_CONTEXTE)
            End If
        
            'ajoute le nouv enreg
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_LNKCONTEXTE)
            G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDSOURCE_LNKUF) = IDContexte
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPESOURCE_LNKUF) = DEVIO_CONTEXT
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDDESTI_LNKUF) = usID
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPEDESTI_LNKUF) = usType
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMODESTI_LNKUF) = G_szDonneesSel
            'Maj dans la table
            G_TabProjets(G_IndProjetSelect).RstProjet.Update
                    
        End If
    Next z
End Sub

Sub MajTableLnkBloc()
Dim usID As Long
Dim usType As Integer
Dim z As Integer
Dim Texte As String
Dim cpt As Integer
Dim VntTempo As Variant
Dim Retour As Long
Dim lIdBlocOld As Long
Dim InfoDico As INFO_DICO
    
    If G_CptTabDonneesSel > 0 Then
        For z = 0 To G_CptTabDonneesSel - 1
            G_szDonneesSel = G_szTabDonneesSel(z)
            If (G_szDonneesSel <> CHAINE_VIDE) Then
                'maj de la table
                usType = 0
                usID = 0
                'suivant le type d'entite
                Select Case G_szTypeEntite
                    Case DONNEES
                        'recuperer l'id de la donnees select
                        Texte = "SELECT * FROM " & TABLE_DONNEES _
                                & " WHERE " & COL_MNEMO_DONNEES & " = '" & G_szDonneesSel & "'" _
                                & " AND " & COL_IDEQ_DONNEES & " = " & G_TabProjets(G_IndProjetSelect).lIDEq
                        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                        If (cpt > 0) Then
                            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_DONNEES)
                            If IsNull(VntTempo) Then
                               usID = 0
                            Else
                                usID = CLng(VntTempo)
                            End If
                            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_DONNEES)
                            If IsNull(VntTempo) Then
                               usType = 0
                            Else
                                usType = CLng(VntTempo)
                            End If
                            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDBLOC_DONNEES)
                            If IsNull(VntTempo) Then
                               lIdBlocOld = 0
                            Else
                               lIdBlocOld = CLng(VntTempo)
                            End If
                            
                        End If
                    Case FICHIERS
                        'recuperer l'id du fichier select
                        Texte = "SELECT " & COL_ID_FICHIERS & " FROM " & TABLE_FICHIERS _
                                & " WHERE " & COL_MNEMO_FICHIERS & " = '" & G_szDonneesSel & "'" _
                                & " AND " & COL_IDEQ_FICHIERS & " = " & G_TabProjets(G_IndProjetSelect).lIDEq
                        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                        If (cpt > 0) Then
                            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_FICHIERS)
                            If IsNull(VntTempo) Then
                               usID = 0
                            Else
                                usID = CLng(VntTempo)
                            End If
                            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDBLOC_FICHIERS)
                            If IsNull(VntTempo) Then
                               lIdBlocOld = 0
                            Else
                               lIdBlocOld = CLng(VntTempo)
                            End If
                            usType = DEVIO_DATA_FILE
                        End If
                    Case DATATION
                        'recuperer l'id de la datation select
                        Texte = "SELECT " & COL_ID_DATATION & " FROM " & TABLE_DATATION _
                                & " WHERE " & COL_MNEMO_DATATION & " = '" & G_szDonneesSel & "'" _
                                & " AND " & COL_IDEQ_DATATION & " = " & G_TabProjets(G_IndProjetSelect).lIDEq
                        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                        If (cpt > 0) Then
                            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_DATATION)
                            If IsNull(VntTempo) Then
                               usID = 0
                            Else
                                usID = CLng(VntTempo)
                            End If
                            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDBLOC_DATATION)
                            If IsNull(VntTempo) Then
                               lIdBlocOld = 0
                            Else
                               lIdBlocOld = CLng(VntTempo)
                            End If
                            usType = DEVIO_DATA_DAY_TIME
                        End If
                        
                End Select
        
                InfoDico.szMnemo = G_szDonneesSel
                InfoDico.lNumEq = G_TabProjets(G_IndProjetSelect).lIDEq
                Retour = RechercheInfoDico(InfoDico)
                InfoDico.lNumBloc = G_TabProjets(G_IndProjetSelect).lIDBloc
                Retour = MajInfoDico(InfoDico, False)
                
                'suivant le type d'entite
                Select Case usType
                    Case DEVIO_DATA_FILE
                        'modification de la table fichier
                        Texte = "SELECT * FROM " & TABLE_FICHIERS & " WHERE " _
                                & COL_ID_FICHIERS & "= " & usID
                        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                        If cpt > 0 Then
                            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                            G_TabProjets(G_IndProjetSelect).RstProjet.Edit
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDBLOC_FICHIERS) = G_TabProjets(G_IndProjetSelect).lIDBloc
                            G_TabProjets(G_IndProjetSelect).RstProjet.Update
                        End If
                        Retour = MajBDBinDatation(InfoDico)
                    Case DEVIO_DATA_DAY_TIME
                        'modification de la table datation
                        Texte = "SELECT * FROM " & TABLE_DATATION & " WHERE " _
                                & COL_ID_DATATION & "= " & usID
                        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                        If cpt > 0 Then
                            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                            G_TabProjets(G_IndProjetSelect).RstProjet.Edit
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDBLOC_DATATION) = G_TabProjets(G_IndProjetSelect).lIDBloc
                            G_TabProjets(G_IndProjetSelect).RstProjet.Update
                        End If
                        Retour = MajBDBinFichier(InfoDico)
                    Case Else
                        'modification de la table donnees
                        Texte = "SELECT * FROM " & TABLE_DONNEES & " WHERE " _
                                & COL_ID_DONNEES & "= " & usID
                        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                        If cpt > 0 Then
                            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                            G_TabProjets(G_IndProjetSelect).RstProjet.Edit
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDBLOC_DONNEES) = G_TabProjets(G_IndProjetSelect).lIDBloc
                            G_TabProjets(G_IndProjetSelect).RstProjet.Update
                        End If
                        Retour = MajBDBinDonnees(InfoDico)
                End Select
                
                'suppression de l'eventuel ancien bloc
                If lIdBlocOld > 0 Then
                    Retour = MajBDBinBlocSingle(lIdBlocOld)
                End If
                
            End If
        Next z
        
        'ajout dans nouveau bloc
        Retour = MajBDBinBlocSingle(G_TabProjets(G_IndProjetSelect).lIDBloc)
    End If

End Sub

Sub MajTableLnkHisto()
Dim usID As Long
Dim usType As Integer
Dim z As Integer
Dim Texte As String
Dim cpt As Integer
Dim VntTempo As Variant
Dim szAddress As String
Dim szAddressBloc As String
Dim IDHisto As Long
Dim IDBloc As Long

    For z = 0 To G_CptTabDonneesSel - 1
        G_szDonneesSel = G_szTabDonneesSel(z)
        If (G_szDonneesSel <> CHAINE_VIDE) Then
            'maj de la table
            usType = 0
            usID = 0
                    
            'recuperer l'id de la donnees select
            Texte = "SELECT * FROM " & TABLE_DONNEES _
                    & " WHERE " & COL_MNEMO_DONNEES & " = '" & G_szDonneesSel & "'" _
                    & " AND " & COL_IDEQ_DONNEES & " =" & G_lIDEqListeEntite
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            If (cpt > 0) Then
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_DONNEES)
                If IsNull(VntTempo) Then
                   usID = 0
                Else
                    usID = CLng(VntTempo)
                End If
                
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_DONNEES)
                If IsNull(VntTempo) Then
                   usType = 0
                Else
                    usType = CLng(VntTempo)
                End If
                
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_DONNEES)
                If IsNull(VntTempo) Then
                    szAddress = CHAINE_VIDE
                Else
                    szAddress = CStr(VntTempo)
                End If
                
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDBLOC_DONNEES)
                If IsNull(VntTempo) Then
                    IDBloc = 0
                    szAddressBloc = CHAINE_VIDE
                Else
                    IDBloc = CLng(VntTempo)
                    szAddressBloc = CHAINE_VIDE
                    
                    If IDBloc <> 0 Then
                        Texte = "SELECT * FROM " & TABLE_BLOCS _
                        & " WHERE " & COL_ID_BLOCS & " = " & IDBloc
                    
                        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                        If (cpt > 0) Then
                            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                            
                            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_DONNEES)
                            If IsNull(VntTempo) Then
                                szAddressBloc = CHAINE_VIDE
                            Else
                                szAddressBloc = CStr(VntTempo)
                            End If
                        End If
                    End If
                    
                End If
            End If
            
            'recuperer l'id de l'histo
            Texte = "SELECT * FROM " & TABLE_HISTO & " WHERE " & _
                    COL_MNEMO_HISTO & "='" & tvTreeView.SelectedItem & "'" _
                    & " AND " & COL_IDEQ_HISTO & " =" & G_lIDEqListeEntite
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            IDHisto = 0
            If (cpt > 0) Then
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                IDHisto = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_HISTO)
            End If
            
            'ajoute le nouv enreg
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_LNKHISTO)
            G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDHISTO_LNKHISTO) = IDHisto
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDDONNEE_LNKHISTO) = usID
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPEDONNEE_LNKHISTO) = usType
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRDONNEE_LNKHISTO) = szAddress
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMODONNEE_LNKHISTO) = G_szDonneesSel
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMOHISTO_LNKHISTO) = tvTreeView.SelectedItem
            
            If szAddressBloc <> CHAINE_VIDE Then
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRBLOC_LNKHISTO) = szAddressBloc
            Else
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRBLOC_LNKHISTO) = Null
            End If
            
            'Maj dans la table
            G_TabProjets(G_IndProjetSelect).RstProjet.Update
            
        End If
    Next z

End Sub

Private Sub TimerMsgInfo_Timer()
Dim stMessageInfo As DEVIOEXPMESSAGEVB
Dim dDateCourrante As Date
Dim szHorodatage As String
Dim szFamille As String
Dim szMnemo As String
Dim szHandle As String
Dim szType As String
Dim szEtat As String
Dim szValeur As String
Dim itmadd

    While (DevIOEXPVBScruteMsgInfo(stMessageInfo))
        'si serveur demarré (sécurité)
        If (G_TabProjets(G_IndProjetSelect).bStart = True) Then
            szHorodatage = CHAINE_VIDE
            szFamille = CHAINE_VIDE
            szMnemo = CHAINE_VIDE
            szHandle = CHAINE_VIDE
            szType = CHAINE_VIDE
            szEtat = CHAINE_VIDE
            szValeur = CHAINE_VIDE
            Call TraiteLigneEvt(stMessageInfo.pszMessage, szHorodatage, szFamille, _
                                szMnemo, szHandle, szType, szEtat, szValeur)
            'si le nb total message de la liste a atteind le max
            If (ListEvt.ListItems.COUNT = MAX_EVT_LISTE) Then
                'on enleve la premiere ligne de la liste
                ListEvt.ListItems.Remove (1)
            End If
            'affiche le MSG dans la liste des évènements fil de l'eau
            'horodatage
            Set itmadd = ListEvt.ListItems.Add(Text:=CStr(szHorodatage))
            'famille
            itmadd.SubItems(1) = szFamille
            'mnemo
            itmadd.SubItems(2) = szMnemo
            'handle
            itmadd.SubItems(3) = szHandle
            'type
            itmadd.SubItems(4) = szType
            'etat
            itmadd.SubItems(5) = szEtat
            'valeur
            itmadd.SubItems(6) = szValeur
    
            'permet de se placer sur la dernière ligne ecrite dans la liste
            ListEvt.ListItems.Item(ListEvt.ListItems.COUNT).EnsureVisible
            DoEvents
        End If
    Wend
End Sub

Sub InitListeEvt()
Dim clmAdd As ColumnHeader
Dim i As Integer

    'clear des entetes de colonnes
    ListEvt.ColumnHeaders.Clear
    'Add les entetes de colonnes
    'horodatage
    Set clmAdd = ListEvt.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5355)))
    clmAdd.Width = 2000
    'famille
    Set clmAdd = ListEvt.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5364)))
    clmAdd.Width = 1500
    'mnemo
    Set clmAdd = ListEvt.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5006)))
    clmAdd.Width = 2000
    'handle
    Set clmAdd = ListEvt.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5365)))
    clmAdd.Width = 1500
    'Type
    Set clmAdd = ListEvt.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5010)))
    clmAdd.Width = 2000
    'Etat
    Set clmAdd = ListEvt.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5330)))
    clmAdd.Width = 2000
    'Valeur
    Set clmAdd = ListEvt.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5325)))
    clmAdd.Width = 3000
    
    'List view style rapport
    ListEvt.View = lvwReport
    
    'clear des entetes de colonnes
    ListEvt.ListItems.Clear
    
    'init du tableau des filtres famille
    For i = 0 To 255
        'Toutes les famille sont prises en compte par défaut
        G_TabFamilleEvt(i) = True
    Next i
End Sub

Private Sub SaveColumnParam(iEntityId As Integer)
Dim iIndex As Integer

    For iIndex = 1 To MAX_COL_TAB_PROJECT
        G_TabProjets(G_IndProjetSelect).sColumnProject(iEntityId).iSize(iIndex) = Me.lvListView.ColumnHeaders.Item(iIndex).Width
    Next iIndex

End Sub

Sub LanguageListEvt()

    ListEvt.ColumnHeaders.Item(1).Text = DllLoadResString(5355)
    ListEvt.ColumnHeaders.Item(2).Text = DllLoadResString(5364)
    ListEvt.ColumnHeaders.Item(3).Text = DllLoadResString(5006)
    ListEvt.ColumnHeaders.Item(4).Text = DllLoadResString(5365)
    ListEvt.ColumnHeaders.Item(5).Text = DllLoadResString(5310)
    ListEvt.ColumnHeaders.Item(6).Text = DllLoadResString(5330)
    ListEvt.ColumnHeaders.Item(7).Text = DllLoadResString(5325)
    
End Sub
