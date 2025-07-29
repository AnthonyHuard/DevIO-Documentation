VERSION 5.00
Object = "{F9043C88-F6F2-101A-A3C9-08002B2F49FB}#1.2#0"; "comdlg32.ocx"
Begin VB.Form frmFichierExpl 
   BorderStyle     =   3  'Fixed Dialog
   Caption         =   "Form1"
   ClientHeight    =   9015
   ClientLeft      =   2145
   ClientTop       =   510
   ClientWidth     =   8685
   FillColor       =   &H00808080&
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   LockControls    =   -1  'True
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   9015
   ScaleWidth      =   8685
   ShowInTaskbar   =   0   'False
   StartUpPosition =   1  'CenterOwner
   Tag             =   "5097"
   Begin VB.Frame FramePeriode 
      Caption         =   "Frame1"
      Height          =   885
      Left            =   240
      TabIndex        =   34
      Tag             =   "5366"
      Top             =   3930
      Width           =   8190
      Begin VB.CommandButton btStartPeriode 
         Caption         =   "start periode"
         Height          =   285
         Left            =   510
         TabIndex        =   37
         Tag             =   "5369"
         Top             =   330
         Width           =   2280
      End
      Begin VB.CommandButton btArretPeriode 
         Caption         =   "arret periode"
         Height          =   285
         Left            =   5445
         TabIndex        =   36
         Tag             =   "5368"
         Top             =   330
         Width           =   2280
      End
      Begin VB.TextBox chPeriode 
         Height          =   285
         Left            =   3630
         MaxLength       =   5
         TabIndex        =   35
         Top             =   330
         Width           =   975
      End
   End
   Begin VB.ListBox ListInfo 
      ForeColor       =   &H00000000&
      Height          =   450
      ItemData        =   "frmFichierExpl.frx":0000
      Left            =   240
      List            =   "frmFichierExpl.frx":000D
      TabIndex        =   33
      Top             =   7500
      Width           =   8205
   End
   Begin VB.CommandButton BtValider 
      Caption         =   "Valider"
      Height          =   375
      Left            =   5265
      TabIndex        =   32
      Tag             =   "5017"
      Top             =   8355
      Width           =   1455
   End
   Begin VB.CommandButton BtAnnuler 
      BackColor       =   &H00C0C0C0&
      Caption         =   "Annuler"
      DownPicture     =   "frmFichierExpl.frx":004A
      Height          =   375
      Left            =   6795
      TabIndex        =   31
      Tag             =   "5018"
      Top             =   8355
      Width           =   1455
   End
   Begin VB.OptionButton OptionRefSaisie 
      Caption         =   "References fichiers saisies"
      Height          =   345
      Left            =   555
      TabIndex        =   21
      Tag             =   "5332"
      Top             =   5505
      Width           =   4095
   End
   Begin VB.Frame FrameSaisie 
      Height          =   2220
      Left            =   240
      TabIndex        =   22
      Top             =   5145
      Width           =   8190
      Begin VB.ComboBox ComboOperation 
         Height          =   315
         Left            =   2175
         Style           =   2  'Dropdown List
         TabIndex        =   30
         Top             =   1680
         Width           =   2910
      End
      Begin VB.CommandButton BTCheminSource 
         Caption         =   "..."
         Height          =   255
         Left            =   7035
         TabIndex        =   28
         Top             =   825
         Width           =   855
      End
      Begin VB.CommandButton BtCheminDesti 
         Caption         =   "..."
         Height          =   255
         Left            =   7035
         TabIndex        =   27
         Top             =   1260
         Width           =   855
      End
      Begin VB.TextBox ChFichierEq 
         Height          =   285
         Left            =   2175
         TabIndex        =   24
         Top             =   1237
         Width           =   4650
      End
      Begin VB.TextBox ChFichierLocal 
         Height          =   285
         Left            =   2175
         TabIndex        =   23
         Top             =   795
         Width           =   4635
      End
      Begin VB.Label LabelOperation 
         Caption         =   "Opération"
         Height          =   285
         Left            =   285
         TabIndex        =   29
         Tag             =   "5335"
         Top             =   1665
         Width           =   1620
      End
      Begin VB.Label LabelFichierEq 
         Caption         =   "Fichier équipement"
         Height          =   285
         Left            =   270
         TabIndex        =   26
         Tag             =   "5334"
         Top             =   1245
         Width           =   1620
      End
      Begin VB.Label LabelFichierLocal 
         Caption         =   "Fichier local"
         Height          =   285
         Left            =   285
         TabIndex        =   25
         Tag             =   "5333"
         Top             =   810
         Width           =   1620
      End
   End
   Begin VB.OptionButton OptionRefMemoire 
      Caption         =   "References fichier en memoire"
      Height          =   345
      Left            =   570
      TabIndex        =   20
      Tag             =   "5331"
      Top             =   4875
      Width           =   4095
   End
   Begin VB.TextBox ChMnemo 
      BackColor       =   &H00FFFFFF&
      Enabled         =   0   'False
      Height          =   285
      Left            =   2145
      TabIndex        =   13
      Top             =   195
      Width           =   2655
   End
   Begin VB.TextBox ChDescription 
      BackColor       =   &H00FFFFFF&
      Enabled         =   0   'False
      Height          =   285
      Left            =   2145
      TabIndex        =   12
      Top             =   660
      Width           =   5895
   End
   Begin VB.TextBox ChAdresse 
      BackColor       =   &H00FFFFFF&
      Enabled         =   0   'False
      Height          =   285
      Left            =   2145
      TabIndex        =   11
      Top             =   1125
      Width           =   2655
   End
   Begin VB.TextBox ChIOType 
      BackColor       =   &H00FFFFFF&
      Enabled         =   0   'False
      Height          =   285
      Left            =   6585
      TabIndex        =   10
      Text            =   "Entree/Sortie"
      Top             =   195
      Width           =   1455
   End
   Begin VB.TextBox ChParam 
      BackColor       =   &H00FFFFFF&
      Enabled         =   0   'False
      Height          =   285
      Left            =   2145
      TabIndex        =   9
      Top             =   1590
      Width           =   5910
   End
   Begin VB.Frame FrameTypeAcces 
      Caption         =   "Frame1"
      Height          =   990
      Left            =   225
      TabIndex        =   5
      Tag             =   "5320"
      Top             =   2910
      Width           =   8190
      Begin VB.OptionButton OptionSynchrone 
         Caption         =   "Option1"
         Height          =   255
         Left            =   495
         TabIndex        =   8
         Tag             =   "5258"
         Top             =   405
         Width           =   2040
      End
      Begin VB.OptionButton OptionAssynchrone 
         Caption         =   "Option2"
         Height          =   255
         Left            =   2985
         TabIndex        =   7
         Tag             =   "5321"
         Top             =   405
         Width           =   2040
      End
      Begin VB.OptionButton OptionMemoire 
         Caption         =   "Option3"
         Height          =   255
         Left            =   5670
         TabIndex        =   6
         Tag             =   "5322"
         Top             =   405
         Width           =   2040
      End
   End
   Begin VB.TextBox ChBloc 
      BackColor       =   &H00FFFFFF&
      Enabled         =   0   'False
      Height          =   285
      Left            =   6375
      TabIndex        =   4
      Top             =   1155
      Width           =   1665
   End
   Begin VB.TextBox ChRepDesti 
      BackColor       =   &H00FFFFFF&
      Enabled         =   0   'False
      Height          =   285
      Left            =   2145
      TabIndex        =   1
      Top             =   2520
      Width           =   5910
   End
   Begin VB.TextBox chRepSource 
      BackColor       =   &H00FFFFFF&
      Enabled         =   0   'False
      Height          =   285
      Left            =   2145
      TabIndex        =   0
      Top             =   2055
      Width           =   5910
   End
   Begin MSComDlg.CommonDialog OuvertureFichier 
      Left            =   8190
      Top             =   2385
      _ExtentX        =   847
      _ExtentY        =   847
      _Version        =   393216
   End
   Begin VB.Line Line5 
      BorderWidth     =   2
      X1              =   510
      X2              =   5250
      Y1              =   8730
      Y2              =   8715
   End
   Begin VB.Shape Shape1 
      BackColor       =   &H0000FF00&
      BorderColor     =   &H00E0E0E0&
      FillColor       =   &H00E0E0E0&
      FillStyle       =   0  'Solid
      Height          =   645
      Left            =   285
      Top             =   8175
      Width           =   8130
   End
   Begin VB.Line Line1 
      BorderColor     =   &H00E0E0E0&
      X1              =   285
      X2              =   8445
      Y1              =   8835
      Y2              =   8835
   End
   Begin VB.Line Line4 
      BorderColor     =   &H00E0E0E0&
      X1              =   8430
      X2              =   8430
      Y1              =   8160
      Y2              =   8850
   End
   Begin VB.Line Line3 
      BorderColor     =   &H00808080&
      X1              =   270
      X2              =   270
      Y1              =   8160
      Y2              =   8850
   End
   Begin VB.Line Line2 
      BorderColor     =   &H00808080&
      X1              =   285
      X2              =   8445
      Y1              =   8160
      Y2              =   8160
   End
   Begin VB.Label LabDescription 
      Caption         =   "Label1"
      Height          =   255
      Left            =   465
      TabIndex        =   19
      Tag             =   "5007"
      Top             =   660
      Width           =   1455
   End
   Begin VB.Label Label6 
      Caption         =   "Label1"
      Height          =   255
      Left            =   465
      TabIndex        =   18
      Tag             =   "5008"
      Top             =   1125
      Width           =   1455
   End
   Begin VB.Label LabMnemo 
      Caption         =   "Label1"
      Height          =   255
      Left            =   465
      TabIndex        =   17
      Tag             =   "5006"
      Top             =   195
      Width           =   1455
   End
   Begin VB.Label LabType 
      Caption         =   "Label1"
      Height          =   255
      Left            =   5385
      TabIndex        =   16
      Tag             =   "5010"
      Top             =   195
      Width           =   855
   End
   Begin VB.Label Label1 
      Caption         =   "Label1"
      Height          =   255
      Left            =   465
      TabIndex        =   15
      Tag             =   "5009"
      Top             =   1605
      Width           =   1455
   End
   Begin VB.Label Label3 
      Caption         =   "Label1"
      Height          =   255
      Left            =   5385
      TabIndex        =   14
      Tag             =   "5084"
      Top             =   1155
      Width           =   855
   End
   Begin VB.Label Label5 
      Caption         =   "Label1"
      Height          =   255
      Left            =   465
      TabIndex        =   3
      Tag             =   "5191"
      Top             =   2535
      Width           =   1455
   End
   Begin VB.Label Label2 
      Height          =   255
      Left            =   465
      TabIndex        =   2
      Tag             =   "5190"
      Top             =   2070
      Width           =   1455
   End
End
Attribute VB_Name = "frmFichierExpl"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit
Dim M_usID As Long
Dim M_usIOType  As Integer
Dim M_CptBloc As Long
Dim M_TabBloc() As TableBloc
Dim M_usOperation As Integer
Dim M_lPeriode As Long


Private Sub BtAnnuler_Click()
    Unload Me
End Sub


Private Sub btArretPeriode_Click()
Dim stReadPeriodic As DEVIOEXPREADPERIODIC
Dim Retour As Integer
Dim szMnemoLong As String

    szMnemoLong = G_TabProjets(G_IndProjetSelect).szNomEq & SEPARATEUR_NOMLONG & ChMnemo.Text
    stReadPeriodic.pszMnemo = szMnemoLong
    stReadPeriodic.iIoCrtl = 0 'arret de la periode
    stReadPeriodic.lPeriode = M_lPeriode
    Retour = DevIOEXPVBReadPeriodic(stReadPeriodic)
    If (Retour = DEVIO_RETOUR_OK) Then
    End If

End Sub

Private Sub BtCheminDesti_Click()
   On Error Resume Next
   OuvertureFichier.Flags = cdlOFNHideReadOnly Or cdlOFNExplorer
   OuvertureFichier.CancelError = True
      
   OuvertureFichier.DialogTitle = DllLoadResString(CLng(5041))
   
   OuvertureFichier.Filter = ""
   
   OuvertureFichier.FileName = ""
   OuvertureFichier.ShowOpen
   
   If Err = cdlCancel Then Exit Sub
   Me.ChFichierEq.Text = OuvertureFichier.FileName

End Sub

Private Sub BTCheminSource_Click()
   On Error Resume Next
   OuvertureFichier.Flags = cdlOFNHideReadOnly Or cdlOFNExplorer
   OuvertureFichier.CancelError = True
      
   OuvertureFichier.DialogTitle = DllLoadResString(CLng(5041))
   
   OuvertureFichier.Filter = ""
   
   OuvertureFichier.FileName = ""
   OuvertureFichier.ShowOpen
   
   If Err = cdlCancel Then Exit Sub
   Me.ChFichierLocal.Text = OuvertureFichier.FileName

End Sub

Private Sub btStartPeriode_Click()
Dim stReadPeriodic As DEVIOEXPREADPERIODIC
Dim Retour As Integer
Dim szMnemoLong As String

    If (chPeriode.Text <> CHAINE_VIDE) Then
        'If (CLng(chPeriode.Text) < MIN_FREQ_LECTURE) Or (CLng(chPeriode.Text) > MAX_FREQ_LECTURE) Then
        If (CLng(chPeriode.Text) <= MIN_FREQ_LECTURE) Or (CLng(chPeriode.Text) > MAX_FREQ_LECTURE) Then
            chPeriode.Text = CLng(DEF_FREQ_LECTURE)
        End If
    Else
        chPeriode.Text = CLng(DEF_FREQ_LECTURE)
    End If

    M_lPeriode = CLng(chPeriode.Text)
    szMnemoLong = G_TabProjets(G_IndProjetSelect).szNomEq & SEPARATEUR_NOMLONG & ChMnemo.Text
    stReadPeriodic.pszMnemo = szMnemoLong
    stReadPeriodic.iIoCrtl = 1 'pour demarrage
    stReadPeriodic.lPeriode = M_lPeriode
    Retour = DevIOEXPVBReadPeriodic(stReadPeriodic)
    If (Retour = DEVIO_RETOUR_OK) Then
    End If

End Sub

Private Sub BtValider_Click()
Dim usTypeAcces As Integer

    If (OptionSynchrone.Value = True) Then
        usTypeAcces = DEVIO_SYNCHRONE
    ElseIf (OptionAssynchrone.Value = True) Then
        usTypeAcces = DEVIO_ASYNCHRONE
    ElseIf (OptionMemoire.Value = True) Then
        usTypeAcces = DEVIO_MEMORY
    End If
    
    LectureFichier (usTypeAcces)

End Sub

Private Sub chPeriode_Change()
Dim lng As Integer
Dim chTmp As String
Dim bCaracInterdit As Boolean
Dim i As Integer
Dim c As String
Dim msg, titre, style, reponse

    ' si pas chaine vide
    If (chPeriode.Text <> CHAINE_VIDE) Then
        'verifier que le carac saisie est un numerique (0 à 9)
        lng = Len(chPeriode.Text)
        chTmp = chPeriode.Text
        For i = 1 To lng
            c = Mid(chTmp, i, 1)
            If (c < "0") Or (c > "9") Then
                'carac
                bCaracInterdit = True
            End If
        Next i
        If (bCaracInterdit) Then
            'message d'erreur
            msg = DllLoadResString(CLng(5028))
            titre = DllLoadResString(CLng(5001))
            style = vbOKOnly + vbCritical
            reponse = MsgBox(msg, style, titre)
            chPeriode.Text = DEF_FREQ_LECTURE
        End If
        M_lPeriode = CLng(chPeriode.Text)
    End If

End Sub

Private Sub ComboOperation_Click()
    'suivant le type d'operation choisie
    If (ComboOperation.Text = DllLoadResString(CLng(5336))) Then
        M_usOperation = DEVIO_START
    ElseIf (ComboOperation.Text = DllLoadResString(CLng(5337))) Then
        M_usOperation = DEVIO_STOP
    ElseIf (ComboOperation.Text = DllLoadResString(CLng(5338))) Then
        M_usOperation = DEVIO_LOAD
    ElseIf (ComboOperation.Text = DllLoadResString(CLng(5339))) Then
        M_usOperation = DEVIO_UNLOAD
    ElseIf (ComboOperation.Text = DllLoadResString(CLng(5340))) Then
        M_usOperation = DEVIO_STATUS
    ElseIf (ComboOperation.Text = DllLoadResString(CLng(5341))) Then
        M_usOperation = DEVIO_DEL
    ElseIf (ComboOperation.Text = DllLoadResString(CLng(5342))) Then
        M_usOperation = DEVIO_DIR
    ElseIf (ComboOperation.Text = DllLoadResString(CLng(5343))) Then
        M_usOperation = DEVIO_CHGDIR
    ElseIf (ComboOperation.Text = DllLoadResString(CLng(5370))) Then
        M_usOperation = DEVIO_RUN
    ElseIf (ComboOperation.Text = DllLoadResString(CLng(5371))) Then
        M_usOperation = DEVIO_ABORT
    End If
End Sub

Private Sub Form_KeyDown(KeyCode As Integer, Shift As Integer)
    Dim objHelp As CHelp
    If (KeyCode = vbKeyF1) Then
        'Créer un objet de la classe CHelp
        Set objHelp = New CHelp
        
        'Appel de la méthode show avec tous ses arguments
        '@@ BG attention mettre la propriete WhatsThisHelp de la fenetre a TRUE
        Call objHelp.Show(App.HelpFile, "W1", 114)
        
        'Destruction de l'objet
        Set objHelp = Nothing
    End If
    'si c'est la touche ECHAP on ferme la fenetre
    If (KeyCode = vbKeyEscape) Then
        Unload Me
    End If
    If (KeyCode = vbKeyReturn) Then
        BtValider_Click
    End If

End Sub

Private Sub Form_Load()
Dim imgX As ListImage
Dim Texte As String
Dim cpt As Long
Dim VntTempo As Variant

    'limite des champs
    ChFichierLocal.MaxLength = MAX_CAR_PATH
    ChFichierEq.MaxLength = MAX_CAR_PATH
    ChParam.MaxLength = MAX_CAR_PARAM_OBJECT
  
    'association de l'icone avec celui de l'arbre
    Set imgX = imIcones.Item(11)
    Me.Icon = imgX.Picture
    DllLoadResStrings Me
    
    'Attention quand le nom de l'eq n'est pas renseigner et que c'est une entite existante
    'il faut recuperer le nom et l'ID de l'equipement et son type IO
    If ((G_TabProjets(G_IndProjetSelect).szNomEq = CHAINE_VIDE _
        Or G_TabProjets(G_IndProjetSelect).lIDEq = 0) _
        And (G_TabProjets(G_IndProjetSelect).lIDFichier > 0)) Then
        'recupere l'id de l'eq
        Texte = "SELECT * " & " FROM " & TABLE_FICHIERS _
                & " WHERE " & COL_ID_FICHIERS & " = " & G_TabProjets(G_IndProjetSelect).lIDFichier
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If (cpt > 0) Then
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_FICHIERS)
            If IsNull(VntTempo) Then
                G_TabProjets(G_IndProjetSelect).lIDEq = 0
            Else
                G_TabProjets(G_IndProjetSelect).lIDEq = CLng(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IOTYPE_FICHIERS)
            If IsNull(VntTempo) Then
                G_TabProjets(G_IndProjetSelect).usTypeIO = 0
            Else
                G_TabProjets(G_IndProjetSelect).usTypeIO = CInt(VntTempo)
            End If
            
        End If
        'recupere le nom de l'eq
        Texte = "SELECT * " & " FROM " & TABLE_EQ _
                & " WHERE " & COL_ID_EQ & " = " & G_TabProjets(G_IndProjetSelect).lIDEq
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If (cpt > 0) Then
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_EQ)
            If IsNull(VntTempo) Then
                G_TabProjets(G_IndProjetSelect).szNomEq = CHAINE_VIDE
            Else
                G_TabProjets(G_IndProjetSelect).szNomEq = CStr(VntTempo)
            End If
        End If
    End If
    
    'chgt de la combo operation
    ComboOperation.AddItem CStr(DllLoadResString(CLng(5336)))
    ComboOperation.AddItem CStr(DllLoadResString(CLng(5337)))
    ComboOperation.AddItem CStr(DllLoadResString(CLng(5338)))
    ComboOperation.AddItem CStr(DllLoadResString(CLng(5339)))
    ComboOperation.AddItem CStr(DllLoadResString(CLng(5340)))
    ComboOperation.AddItem CStr(DllLoadResString(CLng(5341)))
    ComboOperation.AddItem CStr(DllLoadResString(CLng(5342)))
    ComboOperation.AddItem CStr(DllLoadResString(CLng(5343)))
    ComboOperation.AddItem CStr(DllLoadResString(CLng(5370)))
    ComboOperation.AddItem CStr(DllLoadResString(CLng(5371)))
    ComboOperation.Text = CStr(DllLoadResString(CLng(5336)))
    M_usOperation = DEVIO_START
    
    Me.Caption = Me.Caption & CHAINE_ESPACE & DllLoadResString(CLng(5072)) _
                 & CHAINE_ESPACE & G_TabProjets(G_IndProjetSelect).szNomEq
    
    M_usIOType = G_TabProjets(G_IndProjetSelect).usTypeIO
    
    'affectation de l'ID entite
    G_TabProjets(G_IndProjetSelect).usIDEntite = ID_ENTITE_FICHIERS
    
    '@@@@@@@@@ suivant l'id de l'entite
    M_usID = G_TabProjets(G_IndProjetSelect).lIDFichier
    'si existant
    If (M_usID > 0) Then
        'OptionSynchrone.Value = True
        'par defaut
        Me.OptionAssynchrone.Value = True

        OptionRefMemoire.Value = True
        Call InhibeFrameSaisie
        Call MajListeBloc
        Call RenseigneParam(M_usID)
        Call LectureFichier(DEVIO_MEMORY)
    End If
End Sub

Sub RenseigneParam(ByVal usID As Long)
Dim Texte As String
Dim VntTempo As Variant
Dim cpt As Long
Dim IDBloc As Long
Dim i As Long
    'select des param pour cet indice
    Texte = "SELECT * " & " FROM " & TABLE_FICHIERS _
            & " WHERE " & COL_ID_FICHIERS & " = " & usID
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_FICHIERS)
        If IsNull(VntTempo) Then
            ChMnemo.Text = CHAINE_VIDE
        Else
            ChMnemo.Text = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_FICHIERS)
        If IsNull(VntTempo) Then
            ChDescription.Text = CHAINE_VIDE
        Else
            ChDescription.Text = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_FICHIERS)
        If IsNull(VntTempo) Then
            ChAdresse.Text = CHAINE_VIDE
        Else
            ChAdresse.Text = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_FICHIERS)
        If IsNull(VntTempo) Then
            ChParam.Text = CHAINE_VIDE
        Else
            ChParam.Text = CStr(VntTempo)
        End If

        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DIRSOURCE_FICHIERS)
        If IsNull(VntTempo) Then
            chRepSource.Text = CHAINE_VIDE
        Else
            chRepSource.Text = CStr(VntTempo)
            Me.ChFichierLocal = chRepSource.Text
        End If
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DIRDESTI_FICHIERS)
        If IsNull(VntTempo) Then
            ChRepDesti.Text = CHAINE_VIDE
        Else
            ChRepDesti.Text = CStr(VntTempo)
            Me.ChFichierEq = ChRepDesti.Text
        End If
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IOTYPE_FICHIERS)
        If IsNull(VntTempo) Then
            M_usIOType = TYPE_ES
        Else
            M_usIOType = CInt(VntTempo)
        End If
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDBLOC_FICHIERS)
        If IsNull(VntTempo) Then
            IDBloc = 0
        Else
            IDBloc = CLng(VntTempo)
        End If
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PERIODE_FICHIERS)
        If IsNull(VntTempo) Then
            M_lPeriode = 0
        Else
            M_lPeriode = CLng(VntTempo)
        End If
        chPeriode.Text = CStr(M_lPeriode)
        
        'suivant la valeur du type IO
        Select Case M_usIOType
            Case TYPE_E
                ChIOType.Text = DllLoadResString(CLng(5081))
            Case TYPE_S
                ChIOType.Text = DllLoadResString(CLng(5082))
            Case TYPE_ES
                ChIOType.Text = DllLoadResString(CLng(5083))
        End Select
        
        'suivant l'id on recup le mnemo
        If (IDBloc > 0) Then
            For i = 1 To M_CptBloc
                If (M_TabBloc(i).usIdType = IDBloc) Then
                    ChBloc.Text = M_TabBloc(i).szType
                    Exit For
                End If
            Next i
        Else
            ChBloc.Text = CHAINE_VIDE
        End If
        
    End If
End Sub

Sub MajListeBloc()
Dim Texte As String
Dim i As Integer
Dim VntTempo As Variant

    'si type IO = TYPE_ES
    If (M_usIOType = TYPE_ES) Then
        'renseigner tous les blocs de l'eq
        Texte = "SELECT * " & " FROM " & TABLE_BLOCS _
                & " WHERE " & COL_IDEQ_BLOCS & " = " & G_TabProjets(G_IndProjetSelect).lIDEq
    Else
        'renseigner les blocs suivant le type de données (entree, sortie ....)
        Texte = "SELECT * " & " FROM " & TABLE_BLOCS _
                & " WHERE " & COL_IDEQ_BLOCS & " = " & G_TabProjets(G_IndProjetSelect).lIDEq & " AND " _
                & "(" & COL_IOTYPE_BLOCS & " = " & M_usIOType & " OR " & COL_IOTYPE_BLOCS & " = " & TYPE_ES & ")"
    End If

    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    M_CptBloc = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (M_CptBloc > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        M_CptBloc = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        ReDim M_TabBloc(M_CptBloc)
    End If
    For i = 1 To M_CptBloc
        'recupere l'id du type
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_BLOCS)
        If IsNull(VntTempo) Then
            M_TabBloc(i).usIdType = 0
        Else
            M_TabBloc(i).usIdType = CLng(VntTempo)
        End If
        'recupere le type
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_BLOCS)
        If IsNull(VntTempo) Then
            M_TabBloc(i).szType = CHAINE_VIDE
        Else
            M_TabBloc(i).szType = CStr(VntTempo)
        End If
        'recupere la periode
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PERIODE_BLOCS)
        If IsNull(VntTempo) Then
            M_TabBloc(i).lPeriode = 0
        Else
            M_TabBloc(i).lPeriode = CLng(VntTempo)
        End If
        
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
    Next i
End Sub

Private Sub OptionRefMemoire_Click()
    Call InhibeFrameSaisie
End Sub

Private Sub OptionRefSaisie_Click()
    Call ValideFrameSaisie
End Sub
Sub InhibeFrameSaisie()
    Me.LabelFichierEq.Enabled = False
    Me.LabelFichierLocal.Enabled = False
    Me.LabelOperation.Enabled = False
    Me.ChFichierLocal.Enabled = False
    Me.ChFichierEq.Enabled = False
    Me.ComboOperation.Enabled = False
    Me.BTCheminSource.Enabled = False
    Me.BtCheminDesti.Enabled = False
End Sub

Sub ValideFrameSaisie()
    Me.LabelFichierEq.Enabled = True
    Me.LabelFichierLocal.Enabled = True
    Me.LabelOperation.Enabled = True
    Me.ChFichierLocal.Enabled = True
    Me.ChFichierEq.Enabled = True
    Me.ComboOperation.Enabled = True
    Me.BTCheminSource.Enabled = True
    Me.BtCheminDesti.Enabled = True
End Sub

Sub LectureFichier(usTypAcces As Integer)
Dim stFile As DEVIOEXPFILE
Dim Retour As Integer
Dim szMnemoLong As String

    stFile.iTypeAcces = usTypAcces
    szMnemoLong = G_TabProjets(G_IndProjetSelect).szNomEq & SEPARATEUR_NOMLONG & ChMnemo.Text
    stFile.pszMnemo = szMnemoLong
    If (Me.OptionRefMemoire = True) Then
        stFile.iRefMem = 0
    Else
        stFile.iRefMem = 1
        stFile.iOperation = M_usOperation
        stFile.pszRepEq = Me.ChFichierEq
        stFile.pszRepLocal = Me.ChFichierLocal
    End If
    stFile.lTpsTraitement = 0
    Retour = DevIOEXPVBFile(stFile)
    If (Retour = DEVIO_RETOUR_OK) Then
        'on note l'etat
        Call MajListeInfo(ListInfo, stFile.pszEtat, _
                        stFile.pszEtatCarte, stFile.pszEtatInterfCanal, _
                        stFile.pszEtatCanal, stFile.pszEtatInterfEq, _
                        stFile.pszEtatEq, stFile.lTpsTraitement)
    Else
        'erreur read
        stFile.pszEtat = ERROR_READ_FILE & CHAINE_ESPACE & CStr(Retour)
        stFile.pszEtatCarte = CHAINE_VIDE
        stFile.pszEtatCanal = CHAINE_VIDE
        stFile.pszEtatEq = CHAINE_VIDE
        stFile.pszEtatInterfCanal = CHAINE_VIDE
        stFile.pszEtatInterfEq = CHAINE_VIDE
        'on note l'etat
        Call MajListeInfo(ListInfo, stFile.pszEtat, _
                        stFile.pszEtatCarte, stFile.pszEtatInterfCanal, _
                        stFile.pszEtatCanal, stFile.pszEtatInterfEq, _
                        stFile.pszEtatEq, stFile.lTpsTraitement)
    End If

End Sub

