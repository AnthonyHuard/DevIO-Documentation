VERSION 5.00
Object = "{F9043C88-F6F2-101A-A3C9-08002B2F49FB}#1.2#0"; "comdlg32.ocx"
Begin VB.Form frmHistoExpl 
   BorderStyle     =   3  'Fixed Dialog
   Caption         =   "Form1"
   ClientHeight    =   8595
   ClientLeft      =   2145
   ClientTop       =   510
   ClientWidth     =   8685
   FillColor       =   &H00808080&
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   LockControls    =   -1  'True
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   8595
   ScaleWidth      =   8685
   ShowInTaskbar   =   0   'False
   StartUpPosition =   1  'CenterOwner
   Tag             =   "5096"
   Begin VB.Frame FramePeriode 
      Caption         =   "Frame1"
      Height          =   885
      Left            =   240
      TabIndex        =   25
      Tag             =   "5366"
      Top             =   3660
      Width           =   8190
      Begin VB.TextBox chPeriode 
         Height          =   285
         Left            =   3630
         MaxLength       =   5
         TabIndex        =   28
         Top             =   330
         Width           =   975
      End
      Begin VB.CommandButton btArretPeriode 
         Caption         =   "arret periode"
         Height          =   285
         Left            =   5445
         TabIndex        =   27
         Tag             =   "5368"
         Top             =   330
         Width           =   2280
      End
      Begin VB.CommandButton btStartPeriode 
         Caption         =   "start periode"
         Height          =   285
         Left            =   510
         TabIndex        =   26
         Tag             =   "5369"
         Top             =   330
         Width           =   2280
      End
   End
   Begin VB.Frame FrameTypeAcces 
      Caption         =   "Frame1"
      Height          =   990
      Left            =   232
      TabIndex        =   14
      Tag             =   "5320"
      Top             =   2520
      Width           =   8190
      Begin VB.OptionButton OptionMemoire 
         Caption         =   "Option3"
         Height          =   255
         Left            =   5670
         TabIndex        =   17
         Tag             =   "5322"
         Top             =   405
         Width           =   2040
      End
      Begin VB.OptionButton OptionAssynchrone 
         Caption         =   "Option2"
         Height          =   255
         Left            =   2985
         TabIndex        =   16
         Tag             =   "5321"
         Top             =   405
         Width           =   2040
      End
      Begin VB.OptionButton OptionSynchrone 
         Caption         =   "Option1"
         Height          =   255
         Left            =   495
         TabIndex        =   15
         Tag             =   "5258"
         Top             =   405
         Width           =   2040
      End
   End
   Begin VB.OptionButton OptionRefMemoire 
      Caption         =   "References fichier en memoire"
      Height          =   345
      Left            =   540
      TabIndex        =   13
      Tag             =   "5331"
      Top             =   4605
      Width           =   4095
   End
   Begin VB.CommandButton BtAnnuler 
      BackColor       =   &H00C0C0C0&
      Caption         =   "Annuler"
      DownPicture     =   "frmHistoExpl.frx":0000
      Height          =   375
      Left            =   6765
      TabIndex        =   12
      Tag             =   "5018"
      Top             =   7905
      Width           =   1455
   End
   Begin VB.CommandButton BtValider 
      Caption         =   "Valider"
      Height          =   375
      Left            =   5235
      TabIndex        =   11
      Tag             =   "5017"
      Top             =   7905
      Width           =   1455
   End
   Begin VB.ListBox ListInfo 
      ForeColor       =   &H00000000&
      Height          =   450
      ItemData        =   "frmHistoExpl.frx":030A
      Left            =   210
      List            =   "frmHistoExpl.frx":0317
      TabIndex        =   10
      Top             =   7050
      Width           =   8205
   End
   Begin VB.TextBox ChParam 
      BackColor       =   &H00FFFFFF&
      Enabled         =   0   'False
      Height          =   285
      Left            =   2160
      TabIndex        =   3
      Top             =   1635
      Width           =   4815
   End
   Begin VB.TextBox chRepStock 
      BackColor       =   &H00FFFFFF&
      Enabled         =   0   'False
      Height          =   285
      Left            =   2160
      TabIndex        =   4
      Top             =   2115
      Width           =   4815
   End
   Begin VB.TextBox ChAdresse 
      BackColor       =   &H00FFFFFF&
      Enabled         =   0   'False
      Height          =   285
      Left            =   2160
      TabIndex        =   2
      Top             =   1155
      Width           =   4815
   End
   Begin VB.TextBox ChDescription 
      BackColor       =   &H00FFFFFF&
      Enabled         =   0   'False
      Height          =   285
      Left            =   2160
      TabIndex        =   1
      Top             =   675
      Width           =   5895
   End
   Begin VB.TextBox ChMnemo 
      BackColor       =   &H00FFFFFF&
      Enabled         =   0   'False
      Height          =   285
      Left            =   2160
      TabIndex        =   0
      Top             =   195
      Width           =   2655
   End
   Begin VB.OptionButton OptionRefSaisie 
      Caption         =   "References fichiers saisies"
      Height          =   345
      Left            =   525
      TabIndex        =   18
      Tag             =   "5332"
      Top             =   5325
      Width           =   4095
   End
   Begin VB.Frame FrameSaisie 
      Height          =   1860
      Left            =   210
      TabIndex        =   19
      Top             =   4965
      Width           =   8190
      Begin VB.TextBox ChHistoriqueLocal 
         Height          =   285
         Left            =   2175
         TabIndex        =   22
         Top             =   795
         Width           =   4635
      End
      Begin VB.CommandButton BTCheminSource 
         Caption         =   "..."
         Height          =   255
         Left            =   7035
         TabIndex        =   21
         Top             =   825
         Width           =   855
      End
      Begin VB.ComboBox ComboOperation 
         Height          =   315
         Left            =   2160
         Style           =   2  'Dropdown List
         TabIndex        =   20
         Top             =   1260
         Width           =   2910
      End
      Begin VB.Label LabelHistoLocal 
         Caption         =   "historique local"
         Height          =   285
         Left            =   285
         TabIndex        =   24
         Tag             =   "5333"
         Top             =   810
         Width           =   1620
      End
      Begin VB.Label LabelOperation 
         Caption         =   "Opération"
         Height          =   285
         Left            =   270
         TabIndex        =   23
         Tag             =   "5335"
         Top             =   1245
         Width           =   1620
      End
   End
   Begin MSComDlg.CommonDialog OuvertureFichier 
      Left            =   7635
      Top             =   1800
      _ExtentX        =   847
      _ExtentY        =   847
      _Version        =   393216
   End
   Begin VB.Line Line2 
      BorderColor     =   &H00808080&
      X1              =   255
      X2              =   8415
      Y1              =   7710
      Y2              =   7710
   End
   Begin VB.Line Line3 
      BorderColor     =   &H00808080&
      X1              =   240
      X2              =   240
      Y1              =   7710
      Y2              =   8400
   End
   Begin VB.Line Line4 
      BorderColor     =   &H00E0E0E0&
      X1              =   8400
      X2              =   8400
      Y1              =   7710
      Y2              =   8400
   End
   Begin VB.Line Line1 
      BorderColor     =   &H00E0E0E0&
      X1              =   255
      X2              =   8415
      Y1              =   8385
      Y2              =   8385
   End
   Begin VB.Line Line5 
      BorderWidth     =   2
      X1              =   480
      X2              =   5220
      Y1              =   8280
      Y2              =   8265
   End
   Begin VB.Label Label3 
      Caption         =   "Label1"
      Height          =   255
      Left            =   480
      TabIndex        =   9
      Tag             =   "5009"
      Top             =   1635
      Width           =   1455
   End
   Begin VB.Label Label2 
      Caption         =   "Label1"
      Height          =   255
      Left            =   480
      TabIndex        =   8
      Tag             =   "5095"
      Top             =   2115
      Width           =   1455
   End
   Begin VB.Label LabMnemo 
      Caption         =   "Label1"
      Height          =   255
      Left            =   480
      TabIndex        =   5
      Tag             =   "5006"
      Top             =   195
      Width           =   1455
   End
   Begin VB.Label Label1 
      Caption         =   "Label1"
      Height          =   255
      Left            =   480
      TabIndex        =   7
      Tag             =   "5008"
      Top             =   1155
      Width           =   1455
   End
   Begin VB.Label LabDescription 
      Caption         =   "Label1"
      Height          =   255
      Left            =   480
      TabIndex        =   6
      Tag             =   "5007"
      Top             =   675
      Width           =   1455
   End
   Begin VB.Shape Shape1 
      BackColor       =   &H0000FF00&
      BorderColor     =   &H00E0E0E0&
      FillColor       =   &H00E0E0E0&
      FillStyle       =   0  'Solid
      Height          =   645
      Left            =   255
      Top             =   7725
      Width           =   8130
   End
End
Attribute VB_Name = "frmHistoExpl"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Dim M_usID As Long
Dim M_usOperation As Integer
Dim M_lPeriode As Long

Private Sub BtAnnuler_Click()
    Unload Me
End Sub


Private Sub btArretPeriode_Click()
Dim stReadPeriodic As DEVIOEXPREADPERIODIC
Dim Retour As Integer
Dim szMnemoLong  As String

    szMnemoLong = G_TabProjets(G_IndProjetSelect).szNomEq & SEPARATEUR_NOMLONG & ChMnemo.Text
    stReadPeriodic.pszMnemo = szMnemoLong
    stReadPeriodic.iIoCrtl = 0 'arret de la periode
    stReadPeriodic.lPeriode = M_lPeriode
    Retour = DevIOEXPVBReadPeriodic(stReadPeriodic)
    If (Retour = DEVIO_RETOUR_OK) Then
    End If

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
   Me.ChHistoriqueLocal.Text = OuvertureFichier.FileName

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
    
    LectureHisto (usTypeAcces)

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
    'ElseIf (ComboOperation.Text = DllLoadResString(CLng(5338))) Then
    '    M_usOperation = DEVIO_LOAD
    ElseIf (ComboOperation.Text = DllLoadResString(CLng(5339))) Then
        M_usOperation = DEVIO_UNLOAD
    ElseIf (ComboOperation.Text = DllLoadResString(CLng(5340))) Then
        M_usOperation = DEVIO_STATUS
    ElseIf (ComboOperation.Text = DllLoadResString(CLng(5341))) Then
        M_usOperation = DEVIO_DEL
    'ElseIf (ComboOperation.Text = DllLoadResString(CLng(5342))) Then
    '    M_usOperation = DEVIO_DIR
    'ElseIf (ComboOperation.Text = DllLoadResString(CLng(5343))) Then
    '    M_usOperation = DEVIO_CHGDIR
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
        Call objHelp.Show(App.HelpFile, "W1", 115)
        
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
  
    'limite des champs
    ChMnemo.MaxLength = MAX_CAR_MNEMO
    ChDescription.MaxLength = MAX_CAR_DESCRIPTION
    ChAdresse.MaxLength = MAX_CAR_ADRESSE
    chRepStock.MaxLength = MAX_CAR_PATH
    ChParam.MaxLength = MAX_CAR_PARAM_OBJECT
  
    'association de l'icone avec celui de l'arbre
    Set imgX = imIcones.Item(10)
    Me.Icon = imgX.Picture
    DllLoadResStrings Me
    'Attention quand le nom de l'eq n'est pas renseigner et que c'est une entite existante
    'il faut recuperer le nom et l'ID de l'equipement
    If ((G_TabProjets(G_IndProjetSelect).szNomEq = CHAINE_VIDE _
        Or G_TabProjets(G_IndProjetSelect).lIDEq = 0) _
        And (G_TabProjets(G_IndProjetSelect).lIDHisto > 0)) Then
        'recupere l'id de l'eq
        Texte = "SELECT * " & " FROM " & TABLE_HISTO _
                & " WHERE " & COL_ID_HISTO & " = " & G_TabProjets(G_IndProjetSelect).lIDHisto
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If (cpt > 0) Then
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_HISTO)
            If IsNull(VntTempo) Then
                G_TabProjets(G_IndProjetSelect).lIDEq = 0
            Else
                G_TabProjets(G_IndProjetSelect).lIDEq = CLng(VntTempo)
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
    
    Me.Caption = Me.Caption & CHAINE_ESPACE & DllLoadResString(CLng(5072)) _
                 & CHAINE_ESPACE & G_TabProjets(G_IndProjetSelect).szNomEq
    
    'chgt de la combo operation
    ComboOperation.AddItem CStr(DllLoadResString(CLng(5336)))
    ComboOperation.AddItem CStr(DllLoadResString(CLng(5337)))
    'ComboOperation.AddItem CStr(DllLoadResString(CLng(5338)))
    ComboOperation.AddItem CStr(DllLoadResString(CLng(5339)))
    ComboOperation.AddItem CStr(DllLoadResString(CLng(5340)))
    ComboOperation.AddItem CStr(DllLoadResString(CLng(5341)))
    'ComboOperation.AddItem CStr(DllLoadResString(CLng(5342)))
    'ComboOperation.AddItem CStr(DllLoadResString(CLng(5343)))
    ComboOperation.AddItem CStr(DllLoadResString(CLng(5370)))
    ComboOperation.AddItem CStr(DllLoadResString(CLng(5371)))
    ComboOperation.Text = CStr(DllLoadResString(CLng(5336)))
    M_usOperation = DEVIO_START
    
    'affectation de l'ID entite
    G_TabProjets(G_IndProjetSelect).usIDEntite = ID_ENTITE_HISTO
    
    '@@@@@@@@@ suivant l'id de l'entite
    M_usID = G_TabProjets(G_IndProjetSelect).lIDHisto
    'si existant
    If (M_usID > 0) Then
        'OptionSynchrone.Value = True
        'par defaut
        Me.OptionAssynchrone.Value = True

        OptionRefMemoire.Value = True
        Call InhibeFrameSaisie
        Call RenseigneParam(M_usID)
        LectureHisto (DEVIO_MEMORY)
    End If
End Sub


Sub RenseigneParam(ByVal usID As Long)
Dim Texte As String
Dim VntTempo As Variant
    'select des param pour cet indice
    Texte = "SELECT * " & " FROM " & TABLE_HISTO _
            & " WHERE " & COL_ID_HISTO & " = " & usID
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_HISTO)
        If IsNull(VntTempo) Then
            ChMnemo.Text = CHAINE_VIDE
        Else
            ChMnemo.Text = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_HISTO)
        If IsNull(VntTempo) Then
            ChDescription.Text = CHAINE_VIDE
        Else
            ChDescription.Text = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_HISTO)
        If IsNull(VntTempo) Then
            ChAdresse.Text = CHAINE_VIDE
        Else
            ChAdresse.Text = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_HISTO)
        If IsNull(VntTempo) Then
            ChParam.Text = CHAINE_VIDE
        Else
            ChParam.Text = CStr(VntTempo)
        End If
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DIRFICHIER_HISTO)
        If IsNull(VntTempo) Then
            chRepStock.Text = CHAINE_VIDE
        Else
            chRepStock.Text = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PERIODE_HISTO)
        If IsNull(VntTempo) Then
            M_lPeriode = 0
        Else
            M_lPeriode = CLng(VntTempo)
        End If
        chPeriode.Text = CStr(M_lPeriode)
        
    End If
End Sub

Private Sub OptionRefMemoire_Click()
    Call InhibeFrameSaisie
End Sub

Private Sub OptionRefSaisie_Click()
    Call ValideFrameSaisie
End Sub
Sub InhibeFrameSaisie()
    Me.LabelHistoLocal.Enabled = False
    Me.LabelOperation.Enabled = False
    Me.ChHistoriqueLocal.Enabled = False
    Me.ComboOperation.Enabled = False
    Me.BTCheminSource.Enabled = False
End Sub

Sub ValideFrameSaisie()
    Me.LabelHistoLocal.Enabled = True
    Me.LabelOperation.Enabled = True
    Me.ChHistoriqueLocal.Enabled = True
    Me.ComboOperation.Enabled = True
    Me.BTCheminSource.Enabled = True
End Sub

Sub LectureHisto(usTypAcces As Integer)
Dim stHisto As DEVIOEXPHISTO
Dim Retour As Integer
Dim szMnemoLong As String

    stHisto.iTypeAcces = usTypAcces
    szMnemoLong = G_TabProjets(G_IndProjetSelect).szNomEq & SEPARATEUR_NOMLONG & ChMnemo.Text
    stHisto.pszMnemo = szMnemoLong
    If (Me.OptionRefMemoire = True) Then
        stHisto.iRefMem = 0
    Else
        stHisto.iRefMem = 1
        stHisto.iOperation = M_usOperation
        'vu avec Eric
        'stHisto.pszRepEq = CHAINE_VIDE
        stHisto.pszRepEq = Me.ChAdresse.Text
        stHisto.pszRepLocal = CPointerNotNull(Me.ChHistoriqueLocal.Text)
    End If
    stHisto.lTpsTraitement = 0
    Retour = DevIOEXPVBHisto(stHisto)
    If (Retour = DEVIO_RETOUR_OK) Then
        'on note l'etat
        Call MajListeInfo(ListInfo, stHisto.pszEtat, _
                        stHisto.pszEtatCarte, stHisto.pszEtatInterfCanal, _
                        stHisto.pszEtatCanal, stHisto.pszEtatInterfEq, _
                        stHisto.pszEtatEq, stHisto.lTpsTraitement)
    Else
        'erreur read
        stHisto.pszEtat = ERROR_READ_Histo & CHAINE_ESPACE & CStr(Retour)
        stHisto.pszEtatCarte = CHAINE_VIDE
        stHisto.pszEtatCanal = CHAINE_VIDE
        stHisto.pszEtatEq = CHAINE_VIDE
        stHisto.pszEtatInterfCanal = CHAINE_VIDE
        stHisto.pszEtatInterfEq = CHAINE_VIDE
        'on note l'etat
        Call MajListeInfo(ListInfo, stHisto.pszEtat, _
                        stHisto.pszEtatCarte, stHisto.pszEtatInterfCanal, _
                        stHisto.pszEtatCanal, stHisto.pszEtatInterfEq, _
                        stHisto.pszEtatEq, stHisto.lTpsTraitement)
    End If

End Sub


