VERSION 5.00
Begin VB.Form frmBlocsExpl 
   BorderStyle     =   3  'Fixed Dialog
   Caption         =   "Form1"
   ClientHeight    =   6045
   ClientLeft      =   45
   ClientTop       =   330
   ClientWidth     =   8685
   FillColor       =   &H00808080&
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   LockControls    =   -1  'True
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   6045
   ScaleWidth      =   8685
   ShowInTaskbar   =   0   'False
   StartUpPosition =   1  'CenterOwner
   Tag             =   "5084"
   Begin VB.CommandButton BtEcriture 
      Caption         =   "Ecriture"
      Height          =   375
      Left            =   3750
      TabIndex        =   21
      Tag             =   "5324"
      Top             =   5295
      Width           =   1455
   End
   Begin VB.Frame FrameTypeAcces 
      Caption         =   "Frame1"
      Height          =   885
      Left            =   240
      TabIndex        =   17
      Tag             =   "5320"
      Top             =   2370
      Width           =   8190
      Begin VB.OptionButton OptionSynchrone 
         Caption         =   "Option1"
         Height          =   255
         Left            =   495
         TabIndex        =   20
         Tag             =   "5258"
         Top             =   405
         Width           =   2040
      End
      Begin VB.OptionButton OptionAssynchrone 
         Caption         =   "Option2"
         Height          =   255
         Left            =   3082
         TabIndex        =   19
         Tag             =   "5321"
         Top             =   405
         Width           =   2040
      End
      Begin VB.OptionButton OptionMemoire 
         Caption         =   "Option3"
         Height          =   255
         Left            =   5670
         TabIndex        =   18
         Tag             =   "5322"
         Top             =   405
         Width           =   2040
      End
   End
   Begin VB.CommandButton BtLecture 
      Caption         =   "Lecture"
      Height          =   375
      Left            =   5272
      TabIndex        =   16
      Tag             =   "5323"
      Top             =   5295
      Width           =   1455
   End
   Begin VB.CommandButton BtAnnuler 
      BackColor       =   &H00C0C0C0&
      Caption         =   "Annuler"
      DownPicture     =   "frmBlocsExpl.frx":0000
      Height          =   375
      Left            =   6795
      TabIndex        =   15
      Tag             =   "5018"
      Top             =   5295
      Width           =   1455
   End
   Begin VB.ListBox ListInfo 
      ForeColor       =   &H00000000&
      Height          =   450
      ItemData        =   "frmBlocsExpl.frx":030A
      Left            =   255
      List            =   "frmBlocsExpl.frx":0317
      TabIndex        =   14
      Top             =   4455
      Width           =   8205
   End
   Begin VB.Frame FramePeriode 
      Caption         =   "Frame1"
      Height          =   885
      Left            =   240
      TabIndex        =   10
      Tag             =   "5366"
      Top             =   3360
      Width           =   8190
      Begin VB.TextBox chPeriode 
         Height          =   285
         Left            =   3630
         MaxLength       =   5
         TabIndex        =   13
         Top             =   330
         Width           =   975
      End
      Begin VB.CommandButton btArretPeriode 
         Caption         =   "arret periode"
         Height          =   285
         Left            =   5445
         TabIndex        =   12
         Tag             =   "5368"
         Top             =   330
         Width           =   2280
      End
      Begin VB.CommandButton btStartPeriode 
         Caption         =   "start periode"
         Height          =   285
         Left            =   510
         TabIndex        =   11
         Tag             =   "5369"
         Top             =   330
         Width           =   2280
      End
   End
   Begin VB.TextBox ChIOType 
      BackColor       =   &H00FFFFFF&
      Enabled         =   0   'False
      Height          =   285
      Left            =   6585
      TabIndex        =   8
      Text            =   "Entree/Sortie"
      Top             =   480
      Width           =   1455
   End
   Begin VB.TextBox ChParam 
      BackColor       =   &H00FFFFFF&
      Enabled         =   0   'False
      Height          =   285
      Left            =   2160
      TabIndex        =   3
      Top             =   1920
      Width           =   4815
   End
   Begin VB.TextBox ChAdresse 
      BackColor       =   &H00FFFFFF&
      Enabled         =   0   'False
      Height          =   285
      Left            =   2160
      TabIndex        =   2
      Top             =   1440
      Width           =   4815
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
   Begin VB.Line Line5 
      BorderWidth     =   2
      X1              =   510
      X2              =   3750
      Y1              =   5670
      Y2              =   5655
   End
   Begin VB.Line Line1 
      BorderColor     =   &H00E0E0E0&
      X1              =   285
      X2              =   8445
      Y1              =   5775
      Y2              =   5775
   End
   Begin VB.Line Line4 
      BorderColor     =   &H00E0E0E0&
      X1              =   8430
      X2              =   8430
      Y1              =   5100
      Y2              =   5790
   End
   Begin VB.Line Line3 
      BorderColor     =   &H00808080&
      X1              =   270
      X2              =   270
      Y1              =   5100
      Y2              =   5790
   End
   Begin VB.Line Line2 
      BorderColor     =   &H00808080&
      X1              =   285
      X2              =   8445
      Y1              =   5100
      Y2              =   5100
   End
   Begin VB.Label LabType 
      Caption         =   "Label1"
      Height          =   255
      Left            =   5385
      TabIndex        =   9
      Tag             =   "5010"
      Top             =   480
      Width           =   855
   End
   Begin VB.Label Label2 
      Caption         =   "Label1"
      Height          =   255
      Left            =   480
      TabIndex        =   7
      Tag             =   "5009"
      Top             =   1920
      Width           =   1455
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
      Left            =   285
      Top             =   5115
      Width           =   8130
   End
End
Attribute VB_Name = "frmBlocsExpl"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit
Dim M_usID As Long
Dim M_usIOType  As Integer
Dim M_lPeriode As Long

Private Sub BtAnnuler_Click()
    G_TabProjets(G_IndProjetSelect).szNomBloc = CHAINE_VIDE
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
Dim szMnemoLong  As String

    If (OptionSynchrone.Value = True) Then
        stWrite.iTypeAcces = DEVIO_SYNCHRONE
    ElseIf (OptionAssynchrone.Value = True) Then
        stWrite.iTypeAcces = DEVIO_ASYNCHRONE
    ElseIf (OptionMemoire.Value = True) Then
        stWrite.iTypeAcces = DEVIO_MEMORY
    End If
    szMnemoLong = G_TabProjets(G_IndProjetSelect).szNomEq & SEPARATEUR_NOMLONG & ChMnemo.Text
    stWrite.pszMnemo = szMnemoLong
    stWrite.iType = DEVIO_BLOC
    stWrite.iNbElt = 1
    
    stWrite.pszValeur = "1"
    stWrite.lTpsTraitement = 0
    stWrite.iIndElt = 0

    Retour = DevIOEXPVBWrite(stWrite)
    If (Retour = DEVIO_RETOUR_OK) Then
        'maj de liste info
        Call MajListeInfo(ListInfo, stWrite.pszEtat, _
                        stWrite.pszEtatCarte, stWrite.pszEtatInterfCanal, _
                        stWrite.pszEtatCanal, stWrite.pszEtatInterfEq, _
                        stWrite.pszEtatEq, stWrite.lTpsTraitement)
    Else
        'erreur write
        stWrite.pszEtat = ERROR_WRITE & CHAINE_ESPACE & CStr(Retour)
        stWrite.pszEtatCarte = CHAINE_VIDE
        stWrite.pszEtatCanal = CHAINE_VIDE
        stWrite.pszEtatEq = CHAINE_VIDE
        stWrite.pszEtatInterfCanal = CHAINE_VIDE
        stWrite.pszEtatInterfEq = CHAINE_VIDE
        'on note l'etat de valeur
        Call MajListeInfo(ListInfo, stWrite.pszEtat, _
                        stWrite.pszEtatCarte, stWrite.pszEtatInterfCanal, _
                        stWrite.pszEtatCanal, stWrite.pszEtatInterfEq, _
                        stWrite.pszEtatEq, stWrite.lTpsTraitement)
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

    Call LectureBloc(TypeAcces)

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

Private Sub Form_KeyDown(KeyCode As Integer, Shift As Integer)
    Dim objHelp As CHelp
    If (KeyCode = vbKeyF1) Then
        'Créer un objet de la classe CHelp
        Set objHelp = New CHelp
        
        'Appel de la méthode show avec tous ses arguments
        '@@ BG attention mettre la propriete WhatsThisHelp de la fenetre a TRUE
        Call objHelp.Show(App.HelpFile, "W1", 117)
        
        'Destruction de l'objet
        Set objHelp = Nothing
    End If
    'si c'est la touche ECHAP on ferme la fenetre
    If (KeyCode = vbKeyEscape) Then
        Unload Me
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
    Set imgX = imIcones.Item(8)
    Me.Icon = imgX.Picture
    DllLoadResStrings Me
    'OptionSynchrone.Value = True
    'par defaut
    Me.OptionAssynchrone.Value = True
    
    'Attention quand le nom de l'eq n'est pas renseigner et que c'est une entite existante
    'il faut recuperer le nom et l'ID de l'equipement
    If ((G_TabProjets(G_IndProjetSelect).szNomEq = CHAINE_VIDE _
        Or G_TabProjets(G_IndProjetSelect).lIDEq = 0) _
        And (G_TabProjets(G_IndProjetSelect).lIDBloc > 0)) Then
        'recupere l'id de l'eq
        Texte = "SELECT * " & " FROM " & TABLE_BLOCS _
                & " WHERE " & COL_ID_BLOCS & " = " & G_TabProjets(G_IndProjetSelect).lIDBloc
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If (cpt > 0) Then
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_BLOCS)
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
    
    'affectation de l'ID entite
    G_TabProjets(G_IndProjetSelect).usIDEntite = ID_ENTITE_BLOC
    
    '@@@@@@@@@ suivant l'id de l'entite
    M_usID = G_TabProjets(G_IndProjetSelect).lIDBloc
    'si existant
    If (M_usID > 0) Then
        Call RenseigneParam(M_usID)
        'on lit en memoire pour recuperer la valeur
        LectureBloc (DEVIO_MEMORY)
        
    End If
    
End Sub

Sub RenseigneParam(ByVal usID As Long)
Dim Texte As String
Dim VntTempo As Variant
Dim cpt  As Long
Dim i As Integer

    'select des param pour cet indice
    Texte = "SELECT * " & " FROM " & TABLE_BLOCS _
            & " WHERE " & COL_ID_BLOCS & " = " & usID
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_BLOCS)
        If IsNull(VntTempo) Then
            ChMnemo.Text = CHAINE_VIDE
        Else
            ChMnemo.Text = CStr(VntTempo)
        End If
        G_TabProjets(G_IndProjetSelect).szNomBloc = ChMnemo.Text
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_BLOCS)
        If IsNull(VntTempo) Then
            ChDescription.Text = CHAINE_VIDE
        Else
            ChDescription.Text = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_BLOCS)
        If IsNull(VntTempo) Then
            ChAdresse.Text = CHAINE_VIDE
        Else
            ChAdresse.Text = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_BLOCS)
        If IsNull(VntTempo) Then
            ChParam.Text = CHAINE_VIDE
        Else
            ChParam.Text = CStr(VntTempo)
        End If
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PERIODE_BLOCS)
        If IsNull(VntTempo) Then
            M_lPeriode = 0
        Else
            M_lPeriode = CLng(VntTempo)
        End If
        chPeriode.Text = CStr(M_lPeriode)

        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IOTYPE_BLOCS)
        If IsNull(VntTempo) Then
            M_usIOType = TYPE_ES
        Else
            M_usIOType = CInt(VntTempo)
        End If
        'suivant la valeur du type IO
        Select Case M_usIOType
            Case TYPE_E
                ChIOType.Text = DllLoadResString(CLng(5081))
                BtEcriture.Enabled = False
            Case TYPE_S
                ChIOType.Text = DllLoadResString(CLng(5082))
            Case TYPE_ES
                ChIOType.Text = DllLoadResString(CLng(5083))
        End Select
        
    End If
End Sub

Private Sub LectureBloc(TypeAcces As Integer)
Dim stRead As DEVIOEXPREAD
Dim Retour As Integer
Dim szMnemoLong As String

    stRead.iTypeAcces = TypeAcces
    szMnemoLong = G_TabProjets(G_IndProjetSelect).szNomEq & SEPARATEUR_NOMLONG & ChMnemo.Text
    stRead.pszMnemo = szMnemoLong
    stRead.iType = DEVIO_BLOC
    stRead.iNbElt = 1
    stRead.lTpsTraitement = 0
    Retour = DevIOEXPVBRead(stRead)
    If (Retour = DEVIO_RETOUR_OK) Then
        'on note l'etat de valeur
        Call MajListeInfo(ListInfo, stRead.pszEtat, _
                        stRead.pszEtatCarte, stRead.pszEtatInterfCanal, _
                        stRead.pszEtatCanal, stRead.pszEtatInterfEq, _
                        stRead.pszEtatEq, stRead.lTpsTraitement)
        
    Else
        'erreur read
        stRead.pszEtat = ERROR_READ & CHAINE_ESPACE & CStr(Retour)
        stRead.pszEtatCarte = CHAINE_VIDE
        stRead.pszEtatCanal = CHAINE_VIDE
        stRead.pszEtatEq = CHAINE_VIDE
        stRead.pszEtatInterfCanal = CHAINE_VIDE
        stRead.pszEtatInterfEq = CHAINE_VIDE
        'on note l'etat de valeur
        Call MajListeInfo(ListInfo, stRead.pszEtat, _
                        stRead.pszEtatCarte, stRead.pszEtatInterfCanal, _
                        stRead.pszEtatCanal, stRead.pszEtatInterfEq, _
                        stRead.pszEtatEq, stRead.lTpsTraitement)
        
    End If
End Sub


