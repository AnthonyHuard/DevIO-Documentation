VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
Begin VB.Form frmDonneesExpl 
   BorderStyle     =   3  'Fixed Dialog
   Caption         =   "Form1"
   ClientHeight    =   8670
   ClientLeft      =   2145
   ClientTop       =   510
   ClientWidth     =   8835
   FillColor       =   &H00808080&
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   8670
   ScaleWidth      =   8835
   ShowInTaskbar   =   0   'False
   StartUpPosition =   1  'CenterOwner
   Tag             =   "5094"
   Begin VB.TextBox chEquationO 
      BackColor       =   &H00FFFFFF&
      Enabled         =   0   'False
      Height          =   285
      Left            =   2160
      TabIndex        =   30
      Top             =   2880
      Width           =   5910
   End
   Begin VB.TextBox chEquationI 
      BackColor       =   &H00FFFFFF&
      Enabled         =   0   'False
      Height          =   285
      Left            =   2160
      TabIndex        =   28
      Top             =   2385
      Width           =   5910
   End
   Begin VB.TextBox chLngTableau 
      Height          =   285
      Left            =   5745
      MaxLength       =   5
      TabIndex        =   27
      Top             =   5475
      Width           =   1065
   End
   Begin VB.ListBox ListInfo 
      ForeColor       =   &H00000000&
      Height          =   450
      ItemData        =   "frmDonneesExpl.frx":0000
      Left            =   285
      List            =   "frmDonneesExpl.frx":000D
      TabIndex        =   25
      Top             =   7200
      Width           =   8205
   End
   Begin VB.Frame FramePeriode 
      Caption         =   "Frame1"
      Height          =   885
      Left            =   285
      TabIndex        =   21
      Tag             =   "5366"
      Top             =   4425
      Width           =   8190
      Begin VB.CommandButton btStartPeriode 
         Caption         =   "start periode"
         Height          =   285
         Left            =   510
         TabIndex        =   24
         Tag             =   "5369"
         Top             =   330
         Width           =   2280
      End
      Begin VB.CommandButton btArretPeriode 
         Caption         =   "arret periode"
         Height          =   285
         Left            =   5445
         TabIndex        =   23
         Tag             =   "5368"
         Top             =   330
         Width           =   2280
      End
      Begin VB.TextBox chPeriode 
         Height          =   285
         Left            =   3630
         MaxLength       =   5
         TabIndex        =   22
         Top             =   330
         Width           =   975
      End
   End
   Begin MSComctlLib.ListView ListeValeur 
      CausesValidation=   0   'False
      Height          =   1170
      Left            =   285
      TabIndex        =   19
      Top             =   5910
      Width           =   8205
      _ExtentX        =   14473
      _ExtentY        =   2064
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
   Begin VB.TextBox ChBloc 
      BackColor       =   &H00FFFFFF&
      Enabled         =   0   'False
      Height          =   285
      Left            =   6390
      TabIndex        =   18
      Top             =   1440
      Width           =   1665
   End
   Begin VB.Frame FrameTypeAcces 
      Caption         =   "Frame1"
      Height          =   885
      Left            =   285
      TabIndex        =   13
      Tag             =   "5320"
      Top             =   3360
      Width           =   8190
      Begin VB.OptionButton OptionMemoire 
         Caption         =   "Option3"
         Height          =   255
         Left            =   5670
         TabIndex        =   16
         Tag             =   "5322"
         Top             =   405
         Width           =   2040
      End
      Begin VB.OptionButton OptionAssynchrone 
         Caption         =   "Option2"
         Height          =   255
         Left            =   3082
         TabIndex        =   15
         Tag             =   "5321"
         Top             =   405
         Width           =   2040
      End
      Begin VB.OptionButton OptionSynchrone 
         Caption         =   "Option1"
         Height          =   255
         Left            =   495
         TabIndex        =   14
         Tag             =   "5258"
         Top             =   405
         Width           =   2040
      End
   End
   Begin VB.CommandButton BtEcriture 
      Caption         =   "Ecriture"
      Height          =   375
      Left            =   3780
      TabIndex        =   12
      Tag             =   "5324"
      Top             =   8040
      Width           =   1455
   End
   Begin VB.CommandButton BtAnnuler 
      BackColor       =   &H00C0C0C0&
      Caption         =   "Annuler"
      DownPicture     =   "frmDonneesExpl.frx":004A
      Height          =   375
      Left            =   6825
      TabIndex        =   11
      Tag             =   "5018"
      Top             =   8040
      Width           =   1455
   End
   Begin VB.CommandButton BtLecture 
      Caption         =   "Lecture"
      Height          =   375
      Left            =   5295
      TabIndex        =   10
      Tag             =   "5323"
      Top             =   8040
      Width           =   1455
   End
   Begin VB.TextBox ChParam 
      BackColor       =   &H00FFFFFF&
      Enabled         =   0   'False
      Height          =   285
      Left            =   2160
      TabIndex        =   3
      Top             =   1920
      Width           =   5910
   End
   Begin VB.TextBox ChIOType 
      BackColor       =   &H00FFFFFF&
      Enabled         =   0   'False
      Height          =   285
      Left            =   6600
      TabIndex        =   8
      Text            =   "Entree/Sortie"
      Top             =   480
      Width           =   1455
   End
   Begin VB.TextBox ChAdresse 
      BackColor       =   &H00FFFFFF&
      Enabled         =   0   'False
      Height          =   285
      Left            =   2160
      TabIndex        =   2
      Top             =   1440
      Width           =   2655
   End
   Begin VB.TextBox ChDescription 
      BackColor       =   &H00FFFFFF&
      Enabled         =   0   'False
      Height          =   285
      Left            =   2160
      TabIndex        =   1
      Top             =   960
      Width           =   5895
   End
   Begin VB.TextBox ChMnemo 
      BackColor       =   &H00FFFFFF&
      Enabled         =   0   'False
      Height          =   285
      Left            =   2160
      TabIndex        =   0
      Top             =   480
      Width           =   2655
   End
   Begin VB.Label Label5 
      Caption         =   "Label1"
      Height          =   255
      Left            =   480
      TabIndex        =   31
      Tag             =   "5581"
      Top             =   2880
      Width           =   1455
   End
   Begin VB.Label Label4 
      Caption         =   "Label1"
      Height          =   255
      Left            =   480
      TabIndex        =   29
      Tag             =   "5580"
      Top             =   2385
      Width           =   1455
   End
   Begin VB.Label LabelTypeTableau 
      Caption         =   "Données de type tableau, sasie du nombre d'élement à écrire :"
      Height          =   300
      Left            =   330
      TabIndex        =   26
      Tag             =   "5390"
      Top             =   5475
      Width           =   4965
   End
   Begin VB.Label LabelTmp 
      Height          =   315
      Left            =   615
      TabIndex        =   20
      Top             =   60
      Visible         =   0   'False
      Width           =   990
   End
   Begin VB.Label Label3 
      Caption         =   "Label1"
      Height          =   255
      Left            =   5400
      TabIndex        =   17
      Tag             =   "5084"
      Top             =   1440
      Width           =   855
   End
   Begin VB.Line Line2 
      BorderColor     =   &H00808080&
      X1              =   315
      X2              =   8475
      Y1              =   7845
      Y2              =   7845
   End
   Begin VB.Line Line3 
      BorderColor     =   &H00808080&
      X1              =   300
      X2              =   300
      Y1              =   7845
      Y2              =   8535
   End
   Begin VB.Line Line4 
      BorderColor     =   &H00E0E0E0&
      X1              =   8460
      X2              =   8460
      Y1              =   7845
      Y2              =   8535
   End
   Begin VB.Line Line1 
      BorderColor     =   &H00E0E0E0&
      X1              =   315
      X2              =   8475
      Y1              =   8520
      Y2              =   8520
   End
   Begin VB.Line Line5 
      BorderWidth     =   2
      X1              =   540
      X2              =   3780
      Y1              =   8415
      Y2              =   8400
   End
   Begin VB.Label Label2 
      Caption         =   "Label1"
      Height          =   255
      Left            =   480
      TabIndex        =   9
      Tag             =   "5009"
      Top             =   1920
      Width           =   1455
   End
   Begin VB.Label LabType 
      Caption         =   "Label1"
      Height          =   255
      Left            =   5400
      TabIndex        =   7
      Tag             =   "5010"
      Top             =   480
      Width           =   855
   End
   Begin VB.Label LabMnemo 
      Caption         =   "Label1"
      Height          =   255
      Left            =   480
      TabIndex        =   4
      Tag             =   "5006"
      Top             =   480
      Width           =   1455
   End
   Begin VB.Label Label1 
      Caption         =   "Label1"
      Height          =   255
      Left            =   480
      TabIndex        =   6
      Tag             =   "5008"
      Top             =   1440
      Width           =   1455
   End
   Begin VB.Label LabDescription 
      Caption         =   "Label1"
      Height          =   255
      Left            =   480
      TabIndex        =   5
      Tag             =   "5007"
      Top             =   960
      Width           =   1455
   End
   Begin VB.Shape Shape1 
      BackColor       =   &H0000FF00&
      BorderColor     =   &H00E0E0E0&
      FillColor       =   &H00E0E0E0&
      FillStyle       =   0  'Solid
      Height          =   645
      Left            =   315
      Top             =   7860
      Width           =   8130
   End
End
Attribute VB_Name = "frmDonneesExpl"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit
Dim M_usID As Long
Dim M_usIOType  As Integer
Dim M_CptBloc As Long
Dim M_TabBloc() As TableBloc
Dim M_usNbElts As Integer
Dim M_usType As Integer
Dim M_lPeriode As Long

Private Sub BtAnnuler_Click()
    G_TabProjets(G_IndProjetSelect).lIDDonnees = 0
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

Private Sub BtEcriture_Click()
Dim stWrite As DEVIOEXPWRITE
Dim Retour As Integer
Dim szValeur As String
Dim itmadd
Dim msg, titre, reponse, style
Dim szMnemoLong As String

    If (OptionSynchrone.Value = True) Then
        stWrite.iTypeAcces = DEVIO_SYNCHRONE
    ElseIf (OptionAssynchrone.Value = True) Then
        stWrite.iTypeAcces = DEVIO_ASYNCHRONE
    ElseIf (OptionMemoire.Value = True) Then
        stWrite.iTypeAcces = DEVIO_MEMORY
    End If
    szMnemoLong = G_TabProjets(G_IndProjetSelect).szNomEq & SEPARATEUR_NOMLONG & ChMnemo.Text
    stWrite.pszMnemo = szMnemoLong
    stWrite.iType = M_usType
    stWrite.iNbElt = CInt(Me.chLngTableau.Text)
    stWrite.iNbMaxElt = M_usNbElts
    
    If Me.chEquationO.Text <> "" Then
        stWrite.bEquation = True
    Else
        stWrite.bEquation = False
    End If
    
    If (stWrite.iNbElt < MAX_CH_VAL_AFF) Then
        For stWrite.iIndElt = 0 To CInt(Me.chLngTableau.Text) - 1
            Set itmadd = ListeValeur.ListItems.Item(stWrite.iIndElt + 1)
            stWrite.pszValeur = itmadd.SubItems(1)
            stWrite.lTpsTraitement = 0
        
            Retour = DevIOEXPVBWrite(stWrite)
            If (Retour = DEVIO_RETOUR_OK) Then
                'maj de liste info
                Call MajListeInfo(ListInfo, stWrite.pszEtat, _
                                stWrite.pszEtatCarte, stWrite.pszEtatInterfCanal, _
                                stWrite.pszEtatCanal, stWrite.pszEtatInterfEq, _
                                stWrite.pszEtatEq, stWrite.lTpsTraitement)
            Else
                'erreur write
                stWrite.pszEtat = ERROR_WRITE & CHAINE_ESPACE & stWrite.pszEtat
                'on note l'etat de valeur
                Call MajListeInfo(ListInfo, stWrite.pszEtat, _
                                stWrite.pszEtatCarte, stWrite.pszEtatInterfCanal, _
                                stWrite.pszEtatCanal, stWrite.pszEtatInterfEq, _
                                stWrite.pszEtatEq, stWrite.lTpsTraitement)
            End If
        Next stWrite.iIndElt
    Else
        'message d'erreur
        msg = DllLoadResString(CLng(5478))
        titre = DllLoadResString(CLng(5001))
        style = vbOKOnly + vbCritical
        reponse = MsgBox(msg, style, titre)
    End If
End Sub

Private Sub BtLecture_Click()
Dim TypeAcces As Integer

    If (OptionSynchrone.Value = True) Then
        TypeAcces = DEVIO_SYNCHRONE
    ElseIf (OptionAssynchrone.Value = True) Then
        TypeAcces = DEVIO_ASYNCHRONE
    ElseIf (OptionMemoire.Value = True) Then
        TypeAcces = DEVIO_MEMORY
    End If

    Call LectureDonnee(TypeAcces)
End Sub

Private Sub btStartPeriode_Click()
Dim stReadPeriodic As DEVIOEXPREADPERIODIC
Dim Retour As Integer
Dim szMnemoLong As String

    If (ChPeriode.Text <> CHAINE_VIDE) Then
        'If (CLng(chPeriode.Text) < MIN_FREQ_LECTURE) Or (CLng(chPeriode.Text) > MAX_FREQ_LECTURE) Then
        If (CLng(ChPeriode.Text) <= MIN_FREQ_LECTURE) Or (CLng(ChPeriode.Text) > MAX_FREQ_LECTURE) Then
            ChPeriode.Text = CLng(DEF_FREQ_LECTURE)
        End If
    Else
        ChPeriode.Text = CLng(DEF_FREQ_LECTURE)
    End If

    M_lPeriode = CLng(ChPeriode.Text)
    szMnemoLong = G_TabProjets(G_IndProjetSelect).szNomEq & SEPARATEUR_NOMLONG & ChMnemo.Text
    stReadPeriodic.pszMnemo = szMnemoLong
    stReadPeriodic.iIoCrtl = 1 'pour demarrage
    stReadPeriodic.lPeriode = M_lPeriode
    Retour = DevIOEXPVBReadPeriodic(stReadPeriodic)
    If (Retour = DEVIO_RETOUR_OK) Then
    End If
End Sub

Private Sub chLngTableau_Change()
Dim lng As Integer
Dim chTmp As String
Dim bCaracInterdit As Boolean
Dim i As Integer
Dim c As String
Dim msg, titre, style, reponse

    ' si pas chaine vide
    If (chLngTableau.Text <> CHAINE_VIDE) Then
        'verifier que le carac saisie est un numerique (0 à 9)
        lng = Len(chLngTableau.Text)
        chTmp = chLngTableau.Text
        For i = 1 To lng
            c = Mid(chTmp, i, 1)
            If (c < "0") Or (c > "9") Then
                'carac
                bCaracInterdit = True
            End If
        Next i
        If (bCaracInterdit = False) Then
            If (CInt(chLngTableau.Text) < 1) Or (CInt(chLngTableau.Text) > M_usNbElts) Then
                'message d'erreur
                msg = DllLoadResString(CLng(5394)) & CStr(M_usNbElts)
                titre = DllLoadResString(CLng(5001))
                style = vbOKOnly + vbCritical
                reponse = MsgBox(msg, style, titre)
                chLngTableau.Text = M_usNbElts
            End If
        Else
            'message d'erreur
            msg = DllLoadResString(CLng(5028))
            titre = DllLoadResString(CLng(5001))
            style = vbOKOnly + vbCritical
            reponse = MsgBox(msg, style, titre)
            chLngTableau.Text = M_usNbElts
        End If
    End If

End Sub

Private Sub chPeriode_Change()
Dim lng As Integer
Dim chTmp As String
Dim bCaracInterdit As Boolean
Dim i As Integer
Dim c As String
Dim msg, titre, style, reponse

    ' si pas chaine vide
    If (ChPeriode.Text <> CHAINE_VIDE) Then
        'verifier que le carac saisie est un numerique (0 à 9)
        lng = Len(ChPeriode.Text)
        chTmp = ChPeriode.Text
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
            ChPeriode.Text = DEF_FREQ_LECTURE
        End If
        M_lPeriode = CLng(ChPeriode.Text)
    End If

End Sub

Private Sub Form_KeyDown(KeyCode As Integer, Shift As Integer)
    Dim objHelp As CHelp
    If (KeyCode = vbKeyF1) Then
        'Créer un objet de la classe CHelp
        Set objHelp = New CHelp
        
        'Appel de la méthode show avec tous ses arguments
        '@@ BG attention mettre la propriete WhatsThisHelp de la fenetre a TRUE
        Call objHelp.Show(App.HelpFile, "W1", 116)
        
        'Destruction de l'objet
        Set objHelp = Nothing
    End If
    'si c'est la touche ECHAP on ferme la fenetre
    If (KeyCode = vbKeyEscape) Then
        Unload Me
        G_TabProjets(G_IndProjetSelect).lIDDonnees = 0
    End If

End Sub

Private Sub Form_Load()
Dim imgX As ListImage
Dim Texte  As String
Dim cpt As Long
Dim VntTempo As Variant
Dim i As Integer

    'limite des champs
    ChMnemo.MaxLength = MAX_CAR_MNEMO
    ChDescription.MaxLength = MAX_CAR_DESCRIPTION
    ChAdresse.MaxLength = MAX_CAR_ADRESSE
    ChParam.MaxLength = MAX_CAR_PARAM_OBJECT
  
    'association de l'icone avec celui de l'arbre
    Set imgX = imIcones.Item(9)
    Me.Icon = imgX.Picture
    'OptionSynchrone.Value = True
    'par defaut
    Me.OptionAssynchrone.Value = True
    
    DllLoadResStrings Me
    
    'Attention quand le nom de l'eq n'est pas renseigner et que c'est une entite existante
    'il faut recuperer le nom et l'ID de l'equipement et son type IO
    If ((G_TabProjets(G_IndProjetSelect).szNomEq = CHAINE_VIDE _
        Or G_TabProjets(G_IndProjetSelect).lIDEq = 0) _
        And (G_TabProjets(G_IndProjetSelect).lIDDonnees > 0)) Then
        'recupere l'id de l'eq
        Texte = "SELECT * " & " FROM " & TABLE_DONNEES _
                & " WHERE " & COL_ID_DONNEES & " = " & G_TabProjets(G_IndProjetSelect).lIDDonnees
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If (cpt > 0) Then
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_DONNEES)
            If IsNull(VntTempo) Then
                G_TabProjets(G_IndProjetSelect).lIDEq = 0
            Else
                G_TabProjets(G_IndProjetSelect).lIDEq = CLng(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IOTYPE_DONNEES)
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
    Me.Caption = Me.Caption & CHAINE_ESPACE & DllLoadResString(CLng(5072)) _
                 & CHAINE_ESPACE & G_TabProjets(G_IndProjetSelect).szNomEq
    
    M_usIOType = G_TabProjets(G_IndProjetSelect).usTypeIO
    
    'suivant le type IO
    'suivant la valeur du type IO
    Select Case M_usIOType
        Case TYPE_E
            ChIOType.Text = DllLoadResString(CLng(5081))
        Case TYPE_S
            ChIOType.Text = DllLoadResString(CLng(5082))
        Case TYPE_ES
            ChIOType.Text = DllLoadResString(CLng(5083))
    End Select
    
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
        'recupere le mnemo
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
    
    'affectation de l'ID entite
    '@@ BG a voir
    'G_TabProjets(G_IndProjetSelect).usIDEntite = ID_ENTITE_DONNEES
    
    '@@@@@@@@@ suivant l'id de l'entite
    M_usID = G_TabProjets(G_IndProjetSelect).lIDDonnees
    
    'si existant
    If (M_usID > 0) Then
        Call RenseigneParam(M_usID)
        Call InitListeValeur
        'on lit en memoire pour recuperer la valeur
        LectureDonnee (DEVIO_MEMORY)
    End If
End Sub

Sub RenseigneParam(ByVal usID As Long)
Dim Texte As String
Dim VntTempo As Variant
Dim cpt  As Long
Dim i As Integer

    'select des param pour cet indice
    Texte = "SELECT * " & " FROM " & TABLE_DONNEES _
            & " WHERE " & COL_ID_DONNEES & " = " & usID
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_DONNEES)
        If IsNull(VntTempo) Then
            ChMnemo.Text = CHAINE_VIDE
        Else
            ChMnemo.Text = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_DONNEES)
        If IsNull(VntTempo) Then
            ChDescription.Text = CHAINE_VIDE
        Else
            ChDescription.Text = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_DONNEES)
        If IsNull(VntTempo) Then
            ChAdresse.Text = CHAINE_VIDE
        Else
            ChAdresse.Text = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_DONNEES)
        If IsNull(VntTempo) Then
            ChParam.Text = CHAINE_VIDE
        Else
            ChParam.Text = CStr(VntTempo)
        End If
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EQ_INPUT_DONNEES)
        If IsNull(VntTempo) Then
            chEquationI.Text = CHAINE_VIDE
        Else
            chEquationI.Text = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EQ_OUTPUT_DONNEES)
        If IsNull(VntTempo) Then
            chEquationO.Text = CHAINE_VIDE
        Else
            chEquationO.Text = CStr(VntTempo)
        End If
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_NBELT_DONNEES)
        If IsNull(VntTempo) Then
            M_usNbElts = 0
        Else
            M_usNbElts = CInt(VntTempo)
        End If
        If (M_usNbElts > 1) Then
            'permet la saisie du nb d'elt a ecrire
            Me.LabelTypeTableau.Enabled = True
            Me.chLngTableau.Enabled = True
            Me.chLngTableau.Text = CStr(M_usNbElts)
        Else
            Me.LabelTypeTableau.Enabled = False
            Me.chLngTableau.Text = CStr(M_usNbElts)
            Me.chLngTableau.Enabled = False
        End If
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_DONNEES)
        If IsNull(VntTempo) Then
            M_usType = 0
        Else
            M_usType = CInt(VntTempo)
        End If
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PERIODE_DONNEES)
        If IsNull(VntTempo) Then
            M_lPeriode = 0
        Else
            M_lPeriode = CLng(VntTempo)
        End If
        ChPeriode.Text = CStr(M_lPeriode)
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDBLOC_DONNEES)
        If IsNull(VntTempo) Then
            ChBloc.Text = CHAINE_VIDE
        Else
            'suivant l'id on recup le mnemo
            If (CLng(VntTempo) > 0) Then
                For i = 1 To M_CptBloc
                    If (M_TabBloc(i).usIdType = CLng(VntTempo)) Then
                        ChBloc.Text = M_TabBloc(i).szType
                        Exit For
                    End If
                Next i
            Else
                ChBloc.Text = CHAINE_VIDE
            End If
        End If
        
    End If
End Sub

Sub InitListeValeur()
Dim clmAdd, itmadd, i

    'clear des entetes de colonnes
    ListeValeur.ColumnHeaders.Clear
    'Add les entetes de colonnes
    'Indice
    Set clmAdd = ListeValeur.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5326)))
    clmAdd.Width = 1500
    'Valeur
    Set clmAdd = ListeValeur.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5325)))
    clmAdd.Width = 6000

    'Set the view property of the Listview control to Report view
    ListeValeur.View = lvwReport
    
    'clear des entetes de colonnes
    ListeValeur.ListItems.Clear

    For i = 0 To M_usNbElts - 1
        'Renseigne l'Indice
        Set itmadd = ListeValeur.ListItems.Add(Text:=CStr(i))
        
        If (M_usType <> DEVIO_DATA_STRING) Then
            'Renseigne la valeur
            itmadd.SubItems(1) = CH_ZERO
        End If
    Next i
End Sub

Private Sub ListeValeur_DblClick()
Dim itmadd, c
Dim i, CptLng
    If (ListeValeur.ListItems.COUNT > 0) Then
        If (M_usType <> DEVIO_DATA_CHAR) And (M_usType <> DEVIO_DATA_STRING) Then
            For i = 1 To ListeValeur.ListItems.COUNT
                If (ListeValeur.SelectedItem = ListeValeur.ListItems.Item(i)) Then
                    Exit For
                End If
            Next i
            Set itmadd = ListeValeur.ListItems.Item(i)
            G_szValeur = itmadd.SubItems(1)
            frmSaisieValeur.Show vbModal
            itmadd.SubItems(1) = G_szValeur
        Else
            G_szValeur = CHAINE_VIDE
            For i = 1 To ListeValeur.ListItems.COUNT
                Set itmadd = ListeValeur.ListItems.Item(i)
                'si caract imprimable
                If ((itmadd.SubItems(1) > 31) And (itmadd.SubItems(1) < 125)) Then
                    G_szValeur = G_szValeur & Chr(itmadd.SubItems(1))
                End If
            Next i
            frmSaisieValeur.Show vbModal
            CptLng = 0
            For i = 1 To ListeValeur.ListItems.COUNT
                If (i <= Len(G_szValeur)) Then
                    c = Mid(G_szValeur, i, 1)
                    Set itmadd = ListeValeur.ListItems.Item(i)
                    itmadd.SubItems(1) = Asc(c)
                    CptLng = CptLng + 1
                Else
                    Set itmadd = ListeValeur.ListItems.Item(i)
                    itmadd.SubItems(1) = 0
                End If
            Next i
            chLngTableau.Text = CStr(CptLng)
        End If
    End If
End Sub

Private Sub LectureDonnee(TypeAcces As Integer)
Dim stRead As DEVIOEXPREAD
Dim Retour As Integer
Dim szValeur As String
Dim stReadValeur As DEVIOEXPREADVALEUR
Dim itmadd
Dim szMnemoLong As String

    stRead.iTypeAcces = TypeAcces
    szMnemoLong = G_TabProjets(G_IndProjetSelect).szNomEq & SEPARATEUR_NOMLONG & ChMnemo.Text
    stRead.pszMnemo = szMnemoLong
    stRead.iType = M_usType
    stRead.iNbElt = M_usNbElts
    stRead.lTpsTraitement = 0
    Retour = DevIOEXPVBRead(stRead)
    If (Retour = DEVIO_RETOUR_OK) Then
        'on note l'etat de valeur
        Call MajListeInfo(ListInfo, stRead.pszEtat, _
                        stRead.pszEtatCarte, stRead.pszEtatInterfCanal, _
                        stRead.pszEtatCanal, stRead.pszEtatInterfEq, _
                        stRead.pszEtatEq, stRead.lTpsTraitement)
        
        If Me.chEquationI.Text <> "" Then
            stReadValeur.bEquation = True
        Else
            stReadValeur.bEquation = False
        End If
        
        For stReadValeur.iIndElt = 0 To M_usNbElts - 1
            stReadValeur.iNbElt = M_usNbElts
            stReadValeur.iType = M_usType
            'on affiche les tableaux
            stReadValeur.iTypeAffTableau = 1
            Retour = DevIOEXPVBReadValeur(stReadValeur)
            If (Retour = DEVIO_RETOUR_OK) Then
                Set itmadd = ListeValeur.ListItems.Item(stReadValeur.iIndElt + 1)
                    itmadd.SubItems(1) = stReadValeur.pszValeur
            Else
                'erreur read valeur
                stRead.pszEtat = ERROR_READ_VALEUR & CHAINE_ESPACE & CStr(Retour)
                'on note l'etat de valeur
                Call MajListeInfo(ListInfo, stRead.pszEtat, _
                                stRead.pszEtatCarte, stRead.pszEtatInterfCanal, _
                                stRead.pszEtatCanal, stRead.pszEtatInterfEq, _
                                stRead.pszEtatEq, stRead.lTpsTraitement)
            End If
        Next stReadValeur.iIndElt
    Else
        'erreur read
        stRead.pszEtat = ERROR_READ & CHAINE_ESPACE & stRead.pszEtat
        'on note l'etat de valeur
        Call MajListeInfo(ListInfo, stRead.pszEtat, _
                        stRead.pszEtatCarte, stRead.pszEtatInterfCanal, _
                        stRead.pszEtatCanal, stRead.pszEtatInterfEq, _
                        stRead.pszEtatEq, stRead.lTpsTraitement)
        
    End If
End Sub

