VERSION 5.00
Begin VB.Form frmDatationExpl 
   BorderStyle     =   3  'Fixed Dialog
   Caption         =   "Form1"
   ClientHeight    =   7035
   ClientLeft      =   2145
   ClientTop       =   405
   ClientWidth     =   8685
   FillColor       =   &H00808080&
   Icon            =   "frmDatationExpl.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   LockControls    =   -1  'True
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   7035
   ScaleWidth      =   8685
   ShowInTaskbar   =   0   'False
   StartUpPosition =   1  'CenterOwner
   Tag             =   "5244"
   Begin VB.ListBox ListInfo 
      ForeColor       =   &H00000000&
      Height          =   450
      ItemData        =   "frmDatationExpl.frx":000C
      Left            =   240
      List            =   "frmDatationExpl.frx":0019
      TabIndex        =   34
      Top             =   5505
      Width           =   8205
   End
   Begin VB.TextBox ChIOType 
      BackColor       =   &H00FFFFFF&
      Enabled         =   0   'False
      Height          =   285
      Left            =   6585
      TabIndex        =   32
      Text            =   "Entree/Sortie"
      Top             =   270
      Width           =   1455
   End
   Begin VB.Frame FrameDateHeure 
      Caption         =   "Date/.heure"
      Height          =   1290
      Left            =   225
      TabIndex        =   19
      Tag             =   "5398"
      Top             =   4005
      Width           =   8205
      Begin VB.CommandButton BtDate 
         Caption         =   "..."
         Height          =   285
         Left            =   3345
         TabIndex        =   35
         Top             =   330
         Width           =   855
      End
      Begin VB.TextBox ChNumSemaine 
         Alignment       =   2  'Center
         Height          =   285
         Left            =   6415
         MaxLength       =   2
         TabIndex        =   30
         Top             =   810
         Width           =   720
      End
      Begin VB.TextBox ChNumJour 
         Alignment       =   2  'Center
         Height          =   285
         Left            =   2265
         MaxLength       =   3
         TabIndex        =   29
         Top             =   810
         Width           =   720
      End
      Begin VB.TextBox ChSeconde 
         Alignment       =   2  'Center
         Height          =   285
         Left            =   7140
         MaxLength       =   2
         TabIndex        =   25
         Top             =   345
         Width           =   435
      End
      Begin VB.TextBox ChMinute 
         Alignment       =   2  'Center
         Height          =   285
         Left            =   6415
         MaxLength       =   2
         TabIndex        =   24
         Top             =   345
         Width           =   435
      End
      Begin VB.TextBox ChHeure 
         Alignment       =   2  'Center
         Height          =   285
         Left            =   5690
         MaxLength       =   2
         TabIndex        =   23
         Top             =   345
         Width           =   435
      End
      Begin VB.TextBox ChAnnee 
         Alignment       =   2  'Center
         Enabled         =   0   'False
         Height          =   285
         Left            =   2565
         MaxLength       =   4
         TabIndex        =   22
         Top             =   330
         Width           =   720
      End
      Begin VB.TextBox ChMois 
         Alignment       =   2  'Center
         Enabled         =   0   'False
         Height          =   285
         Left            =   1815
         MaxLength       =   2
         TabIndex        =   21
         Top             =   330
         Width           =   435
      End
      Begin VB.TextBox ChJour 
         Alignment       =   2  'Center
         Enabled         =   0   'False
         Height          =   285
         Left            =   1065
         MaxLength       =   2
         TabIndex        =   20
         Top             =   330
         Width           =   435
      End
      Begin VB.Label Label5 
         Caption         =   "Num Semaine"
         Height          =   315
         Left            =   4560
         TabIndex        =   31
         Tag             =   "5400"
         Top             =   810
         Width           =   1770
      End
      Begin VB.Label Label4 
         Caption         =   "Num Jour"
         Height          =   330
         Left            =   300
         TabIndex        =   28
         Tag             =   "5399"
         Top             =   810
         Width           =   1860
      End
      Begin VB.Label Label2 
         Caption         =   "Heure"
         Height          =   285
         Left            =   4560
         TabIndex        =   27
         Tag             =   "5397"
         Top             =   345
         Width           =   1020
      End
      Begin VB.Label Label1 
         Caption         =   "Date"
         Height          =   330
         Left            =   300
         TabIndex        =   26
         Tag             =   "5396"
         Top             =   345
         Width           =   690
      End
   End
   Begin VB.CommandButton BtLecture 
      Caption         =   "Lecture"
      Height          =   375
      Left            =   5250
      TabIndex        =   18
      Tag             =   "5323"
      Top             =   6360
      Width           =   1455
   End
   Begin VB.CommandButton BtAnnuler 
      BackColor       =   &H00C0C0C0&
      Caption         =   "Annuler"
      DownPicture     =   "frmDatationExpl.frx":0056
      Height          =   375
      Left            =   6780
      TabIndex        =   17
      Tag             =   "5018"
      Top             =   6360
      Width           =   1455
   End
   Begin VB.CommandButton BtEcriture 
      Caption         =   "Ecriture"
      Height          =   375
      Left            =   3735
      TabIndex        =   16
      Tag             =   "5324"
      Top             =   6360
      Width           =   1455
   End
   Begin VB.Frame FrameTypeAcces 
      Caption         =   "Frame1"
      Height          =   885
      Left            =   225
      TabIndex        =   12
      Tag             =   "5320"
      Top             =   1890
      Width           =   8190
      Begin VB.OptionButton OptionSynchrone 
         Caption         =   "Option1"
         Height          =   255
         Left            =   495
         TabIndex        =   15
         Tag             =   "5258"
         Top             =   405
         Width           =   2040
      End
      Begin VB.OptionButton OptionAssynchrone 
         Caption         =   "Option2"
         Height          =   255
         Left            =   3082
         TabIndex        =   14
         Tag             =   "5321"
         Top             =   405
         Width           =   2040
      End
      Begin VB.OptionButton OptionMemoire 
         Caption         =   "Option3"
         Height          =   255
         Left            =   5670
         TabIndex        =   13
         Tag             =   "5322"
         Top             =   405
         Width           =   2040
      End
   End
   Begin VB.Frame FramePeriode 
      Caption         =   "Frame1"
      Height          =   885
      Left            =   225
      TabIndex        =   8
      Tag             =   "5366"
      Top             =   2955
      Width           =   8190
      Begin VB.TextBox chPeriode 
         Height          =   285
         Left            =   3630
         MaxLength       =   5
         TabIndex        =   11
         Top             =   330
         Width           =   975
      End
      Begin VB.CommandButton btArretPeriode 
         Caption         =   "arret periode"
         Height          =   285
         Left            =   5445
         TabIndex        =   10
         Tag             =   "5368"
         Top             =   330
         Width           =   2280
      End
      Begin VB.CommandButton btStartPeriode 
         Caption         =   "start periode"
         Height          =   285
         Left            =   510
         TabIndex        =   9
         Tag             =   "5369"
         Top             =   330
         Width           =   2280
      End
   End
   Begin VB.TextBox ChBloc 
      BackColor       =   &H00FFFFFF&
      Enabled         =   0   'False
      Height          =   285
      Left            =   6360
      TabIndex        =   6
      Top             =   1260
      Width           =   1665
   End
   Begin VB.TextBox ChParam 
      BackColor       =   &H00FFFFFF&
      Enabled         =   0   'False
      Height          =   285
      Left            =   2145
      TabIndex        =   2
      Top             =   1230
      Width           =   2655
   End
   Begin VB.TextBox ChDescription 
      BackColor       =   &H00FFFFFF&
      Enabled         =   0   'False
      Height          =   285
      Left            =   2145
      TabIndex        =   1
      Top             =   750
      Width           =   5895
   End
   Begin VB.TextBox ChMnemo 
      BackColor       =   &H00FFFFFF&
      Enabled         =   0   'False
      Height          =   285
      Left            =   2145
      TabIndex        =   0
      Top             =   270
      Width           =   2655
   End
   Begin VB.Label LabType 
      Caption         =   "Label1"
      Height          =   255
      Left            =   5385
      TabIndex        =   33
      Tag             =   "5010"
      Top             =   270
      Width           =   855
   End
   Begin VB.Line Line5 
      BorderWidth     =   2
      X1              =   495
      X2              =   3735
      Y1              =   6735
      Y2              =   6720
   End
   Begin VB.Line Line1 
      BorderColor     =   &H00E0E0E0&
      X1              =   270
      X2              =   8430
      Y1              =   6840
      Y2              =   6840
   End
   Begin VB.Line Line4 
      BorderColor     =   &H00E0E0E0&
      X1              =   8415
      X2              =   8415
      Y1              =   6165
      Y2              =   6855
   End
   Begin VB.Line Line3 
      BorderColor     =   &H00808080&
      X1              =   255
      X2              =   255
      Y1              =   6165
      Y2              =   6855
   End
   Begin VB.Line Line2 
      BorderColor     =   &H00808080&
      X1              =   270
      X2              =   8430
      Y1              =   6165
      Y2              =   6165
   End
   Begin VB.Label Label11 
      Caption         =   "Label1"
      Height          =   255
      Left            =   5370
      TabIndex        =   7
      Tag             =   "5084"
      Top             =   1260
      Width           =   855
   End
   Begin VB.Label Label3 
      Caption         =   "Label1"
      Height          =   255
      Left            =   465
      TabIndex        =   5
      Tag             =   "5009"
      Top             =   1230
      Width           =   1455
   End
   Begin VB.Label LabMnemo 
      Caption         =   "Label1"
      Height          =   255
      Left            =   465
      TabIndex        =   3
      Tag             =   "5006"
      Top             =   270
      Width           =   1455
   End
   Begin VB.Label LabDescription 
      Caption         =   "Label1"
      Height          =   255
      Left            =   465
      TabIndex        =   4
      Tag             =   "5007"
      Top             =   750
      Width           =   1455
   End
   Begin VB.Shape Shape1 
      BackColor       =   &H0000FF00&
      BorderColor     =   &H00E0E0E0&
      FillColor       =   &H00E0E0E0&
      FillStyle       =   0  'Solid
      Height          =   645
      Left            =   270
      Top             =   6180
      Width           =   8130
   End
End
Attribute VB_Name = "frmDatationExpl"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit
Dim M_usID As Long
Dim M_usIOType  As Integer
Dim M_lPeriode As Long
Dim M_bLecture As Boolean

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

Private Sub BtDate_Click()
Dim lng, i As Integer
Dim iType As Integer
Dim chCar As String

    G_bFrmCalendarValider = True
    FrmCalendar.Show vbModal
    If (G_szDate <> CHAINE_VIDE) Then
        iType = 1
        lng = Len(G_szDate)
        ChJour.Text = CHAINE_VIDE
        ChMois.Text = CHAINE_VIDE
        ChAnnee.Text = CHAINE_VIDE
        For i = 1 To lng
            chCar = Mid(G_szDate, i, 1)
            If (chCar = CH_SLASH) Then
                iType = iType + 1
            Else
                Select Case iType
                Case 1
                    ChJour.Text = ChJour.Text & chCar
                Case 2
                    ChMois.Text = ChMois.Text & chCar
                Case 3
                    ChAnnee.Text = ChAnnee.Text & chCar
                End Select
            End If
        Next i
    End If
End Sub

Private Sub BtEcriture_Click()
Dim stWriteDatation As DEVIOEXPDATATION
Dim Retour As Integer
Dim szMnemoLong As String

    If (OptionSynchrone.Value = True) Then
        stWriteDatation.iTypeAcces = DEVIO_SYNCHRONE
    ElseIf (OptionAssynchrone.Value = True) Then
        stWriteDatation.iTypeAcces = DEVIO_ASYNCHRONE
    ElseIf (OptionMemoire.Value = True) Then
        stWriteDatation.iTypeAcces = DEVIO_MEMORY
    End If
    szMnemoLong = G_TabProjets(G_IndProjetSelect).szNomEq & SEPARATEUR_NOMLONG & ChMnemo.Text
    stWriteDatation.pszMnemo = szMnemoLong
    
    stWriteDatation.lTpsTraitement = 0
    
    '@@ BG affectation des valeurs date heure
    If (ChJour.Text = CHAINE_VIDE) Then
        ChJour.Text = Day(Date)
    End If
    If (ChMois.Text = CHAINE_VIDE) Then
        ChMois.Text = Month(Date)
    End If
    If (ChAnnee.Text = CHAINE_VIDE) Then
        ChAnnee.Text = Year(Date)
    End If
    If (ChHeure.Text = CHAINE_VIDE) Then
        ChHeure.Text = "0"
    End If
    If (ChMinute.Text = CHAINE_VIDE) Then
        ChMinute.Text = "0"
    End If
    If (ChSeconde.Text = CHAINE_VIDE) Then
        ChSeconde.Text = "0"
    End If
    If (ChNumJour.Text = CHAINE_VIDE) Then
        ChNumJour.Text = "0"
    End If
    If (ChNumSemaine.Text = CHAINE_VIDE) Then
        ChNumSemaine.Text = "0"
    End If
    
    'If CInt(ChAnnee.Text) > 1900 Then
    '    stWriteDatation.iAnnee = CInt(ChAnnee.Text) - 1900
    'Else
        stWriteDatation.iAnnee = CInt(ChAnnee.Text)
    'End If
    
    stWriteDatation.iMois = CInt(ChMois.Text)
    stWriteDatation.iJour = CInt(ChJour.Text)
    stWriteDatation.iHeure = CInt(ChHeure.Text)
    stWriteDatation.iMinute = CInt(ChMinute.Text)
    stWriteDatation.iSeconde = CInt(ChSeconde.Text)
    stWriteDatation.iNumJour = CInt(ChNumJour.Text)
    stWriteDatation.iNumSemaine = CInt(ChNumSemaine.Text)

    Retour = DevIOEXPVBWriteDatation(stWriteDatation)
    If (Retour = DEVIO_RETOUR_OK) Then
        'maj de liste info
        Call MajListeInfo(ListInfo, stWriteDatation.pszEtat, _
                        stWriteDatation.pszEtatCarte, stWriteDatation.pszEtatInterfCanal, _
                        stWriteDatation.pszEtatCanal, stWriteDatation.pszEtatInterfEq, _
                        stWriteDatation.pszEtatEq, stWriteDatation.lTpsTraitement)
    Else
        'erreur write
        stWriteDatation.pszEtat = ERROR_WRITE_DATATION & CHAINE_ESPACE & CStr(Retour)
        stWriteDatation.pszEtatCarte = CHAINE_VIDE
        stWriteDatation.pszEtatCanal = CHAINE_VIDE
        stWriteDatation.pszEtatEq = CHAINE_VIDE
        stWriteDatation.pszEtatInterfCanal = CHAINE_VIDE
        stWriteDatation.pszEtatInterfEq = CHAINE_VIDE
        'on note l'etat de valeur
        Call MajListeInfo(ListInfo, stWriteDatation.pszEtat, _
                        stWriteDatation.pszEtatCarte, stWriteDatation.pszEtatInterfCanal, _
                        stWriteDatation.pszEtatCanal, stWriteDatation.pszEtatInterfEq, _
                        stWriteDatation.pszEtatEq, stWriteDatation.lTpsTraitement)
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

    Call LectureDatation(TypeAcces)

End Sub

Private Sub btStartPeriode_Click()
Dim stReadPeriodic As DEVIOEXPREADPERIODIC
Dim Retour As Integer
Dim szMnemoLong  As String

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

Private Sub ChHeure_Change()
Dim lng As Integer
Dim chTmp As String
Dim bCaracInterdit As Boolean
Dim i As Integer
Dim c As String
Dim msg, titre, style, reponse

    'si pas lecture DEVIO
    If (M_bLecture = False) Then
        ' si pas chaine vide
        If (ChHeure.Text <> CHAINE_VIDE) Then
            'verifier que le carac saisie est un numerique (0 à 9)
            lng = Len(ChHeure.Text)
            chTmp = ChHeure.Text
            bCaracInterdit = False
            For i = 1 To lng
                c = Mid(chTmp, i, 1)
                If (c < "0") Or (c > "9") Then
                    'carac
                    bCaracInterdit = True
                End If
            Next i
            If (bCaracInterdit = False) Then
                If (ChHeure.Text < "0") Or (ChHeure.Text > "23") Then
                    ChHeure.Text = "0"
                End If
            Else
                ChHeure.Text = "0"
            End If
        Else
            ChHeure.Text = "0"
        End If
    End If
End Sub

Private Sub ChMinute_Change()
Dim lng As Integer
Dim chTmp As String
Dim bCaracInterdit As Boolean
Dim i As Integer
Dim c As String
Dim msg, titre, style, reponse

    'si pas lecture DEVIO
    If (M_bLecture = False) Then
        ' si pas chaine vide
        If (ChMinute.Text <> CHAINE_VIDE) Then
            'verifier que le carac saisie est un numerique (0 à 9)
            lng = Len(ChMinute.Text)
            chTmp = ChMinute.Text
            bCaracInterdit = False
            For i = 1 To lng
                c = Mid(chTmp, i, 1)
                If (c < "0") Or (c > "9") Then
                    'carac
                    bCaracInterdit = True
                End If
            Next i
            If (bCaracInterdit = False) Then
                If (ChMinute.Text < "0") Or (ChMinute.Text > "59") Then
                    ChMinute.Text = "0"
                End If
            Else
                ChMinute.Text = "0"
            End If
        Else
            ChMinute.Text = "0"
        End If
    End If
End Sub

Private Sub ChNumJour_Change()
Dim lng As Integer
Dim chTmp As String
Dim bCaracInterdit As Boolean
Dim i As Integer
Dim c As String
Dim msg, titre, style, reponse

    'si pas lecture DEVIO
    If (M_bLecture = False) Then
        ' si pas chaine vide
        If (ChNumJour.Text <> CHAINE_VIDE) Then
            'verifier que le carac saisie est un numerique (0 à 9)
            lng = Len(ChNumJour.Text)
            chTmp = ChNumJour.Text
            bCaracInterdit = False
            For i = 1 To lng
                c = Mid(chTmp, i, 1)
                If (c < "0") Or (c > "9") Then
                    'carac
                    bCaracInterdit = True
                End If
            Next i
            If (bCaracInterdit) Then
                ChNumJour.Text = "0"
            End If
        Else
            ChNumJour.Text = "0"
        End If
    End If
End Sub

Private Sub ChNumSemaine_Change()
Dim lng As Integer
Dim chTmp As String
Dim bCaracInterdit As Boolean
Dim i As Integer
Dim c As String
Dim msg, titre, style, reponse

    'si pas lecture DEVIO
    If (M_bLecture = False) Then
        ' si pas chaine vide
        If (ChNumSemaine.Text <> CHAINE_VIDE) Then
            'verifier que le carac saisie est un numerique (0 à 9)
            lng = Len(ChNumSemaine.Text)
            chTmp = ChNumSemaine.Text
            bCaracInterdit = False
            For i = 1 To lng
                c = Mid(chTmp, i, 1)
                If (c < "0") Or (c > "9") Then
                    'carac
                    bCaracInterdit = True
                End If
            Next i
            If (bCaracInterdit) Then
                ChNumSemaine.Text = "0"
            End If
        Else
            ChNumSemaine.Text = "0"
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

Private Sub ChSeconde_Change()
Dim lng As Integer
Dim chTmp As String
Dim bCaracInterdit As Boolean
Dim i As Integer
Dim c As String
Dim msg, titre, style, reponse

    'si pas lecture DEVIO
    If (M_bLecture = False) Then
        ' si pas chaine vide
        If (ChSeconde.Text <> CHAINE_VIDE) Then
            'verifier que le carac saisie est un numerique (0 à 9)
            lng = Len(ChSeconde.Text)
            chTmp = ChSeconde.Text
            bCaracInterdit = False
            For i = 1 To lng
                c = Mid(chTmp, i, 1)
                If (c < "0") Or (c > "9") Then
                    'carac
                    bCaracInterdit = True
                End If
            Next i
            If (bCaracInterdit = False) Then
                If (ChSeconde.Text < "0") Or (ChSeconde.Text > "59") Then
                    ChSeconde.Text = "0"
                End If
            Else
                ChSeconde.Text = "0"
            End If
        Else
            ChSeconde.Text = "0"
        End If
    End If
End Sub

Private Sub Form_KeyDown(KeyCode As Integer, Shift As Integer)
    Dim objHelp As CHelp
    If (KeyCode = vbKeyF1) Then
        'Créer un objet de la classe CHelp
        Set objHelp = New CHelp
        
        'Appel de la méthode show avec tous ses arguments
        '@@ BG attention mettre la propriete WhatsThisHelp de la fenetre a TRUE
        Call objHelp.Show(App.HelpFile, "W1", 119)
        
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
    ChParam.MaxLength = MAX_CAR_PARAM_OBJECT
  
    'association de l'icone avec celui de l'arbre
    Set imgX = imIcones.Item(13)
    Me.Icon = imgX.Picture
    'OptionSynchrone.Value = True
    'par defaut
    Me.OptionAssynchrone.Value = True

    DllLoadResStrings Me
    
    'Attention quand le nom de l'eq n'est pas renseigner et que c'est une entite existante
    'il faut recuperer le nom et l'ID de l'equipement et son type IO
    If ((G_TabProjets(G_IndProjetSelect).szNomEq = CHAINE_VIDE _
        Or G_TabProjets(G_IndProjetSelect).lIDEq = 0) _
        And (G_TabProjets(G_IndProjetSelect).lIDDatation > 0)) Then
        'recupere l'id de l'eq
        Texte = "SELECT * " & " FROM " & TABLE_DATATION _
                & " WHERE " & COL_ID_DATATION & " = " & G_TabProjets(G_IndProjetSelect).lIDDatation
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If (cpt > 0) Then
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_DATATION)
            If IsNull(VntTempo) Then
                G_TabProjets(G_IndProjetSelect).lIDEq = 0
            Else
                G_TabProjets(G_IndProjetSelect).lIDEq = CLng(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IOTYPE_DATATION)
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
    
    'affectation de l'ID entite
    G_TabProjets(G_IndProjetSelect).usIDEntite = ID_ENTITE_DATATION
    
    '@@@@@@@@@ suivant l'id de l'entite
    M_usID = G_TabProjets(G_IndProjetSelect).lIDDatation
    'si existant
    If (M_usID > 0) Then
        Call RenseigneParam(M_usID)
        'on lit en memoire pour recuperer la valeur
        LectureDatation (DEVIO_MEMORY)
    End If
End Sub


Sub RenseigneParam(ByVal usID As Long)
Dim Texte As String
Dim VntTempo As Variant
Dim cpt As Integer
Dim IDBloc As Long

    'select des param pour cet indice
    Texte = "SELECT * " & " FROM " & TABLE_DATATION _
            & " WHERE " & COL_ID_DATATION & " = " & usID
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_DATATION)
        If IsNull(VntTempo) Then
            ChMnemo.Text = CHAINE_VIDE
        Else
            ChMnemo.Text = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_DATATION)
        If IsNull(VntTempo) Then
            ChDescription.Text = CHAINE_VIDE
        Else
            ChDescription.Text = CStr(VntTempo)
        End If
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_DATATION)
        If IsNull(VntTempo) Then
            ChParam.Text = CHAINE_VIDE
        Else
            ChParam.Text = CStr(VntTempo)
        End If

        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PERIODE_DATATION)
        If IsNull(VntTempo) Then
            M_lPeriode = 0
        Else
            M_lPeriode = CLng(VntTempo)
        End If
        chPeriode.Text = CStr(M_lPeriode)
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IOTYPE_DATATION)
        If IsNull(VntTempo) Then
            M_usIOType = TYPE_ES
        Else
            M_usIOType = CInt(VntTempo)
        End If
        
        Select Case M_usIOType
            Case TYPE_E
                ChIOType.Text = DllLoadResString(CLng(5081))
                BtEcriture.Enabled = False
            Case TYPE_S
                ChIOType.Text = DllLoadResString(CLng(5082))
            Case TYPE_ES
                ChIOType.Text = DllLoadResString(CLng(5083))
        End Select
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDBLOC_DATATION)
        If IsNull(VntTempo) Then
            IDBloc = 0
        Else
            IDBloc = CLng(VntTempo)
        End If
    End If
    'on recup le nom du bloc
    Texte = "SELECT " & COL_MNEMO_BLOCS & " FROM " & TABLE_BLOCS _
            & " WHERE " & COL_ID_BLOCS & " = " & IDBloc
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_BLOCS)
        If IsNull(VntTempo) Then
            ChBloc.Text = CHAINE_VIDE
        Else
            ChBloc.Text = CStr(VntTempo)
        End If
    End If
End Sub

Private Sub LectureDatation(TypeAcces As Integer)
Dim stReadDatation As DEVIOEXPDATATION
Dim Retour As Integer
Dim szMnemoLong  As String

    M_bLecture = True

    stReadDatation.iTypeAcces = TypeAcces
    szMnemoLong = G_TabProjets(G_IndProjetSelect).szNomEq & SEPARATEUR_NOMLONG & ChMnemo.Text
    stReadDatation.pszMnemo = szMnemoLong
    stReadDatation.lTpsTraitement = 0
    Retour = DevIOEXPVBReadDatation(stReadDatation)
    If (Retour = DEVIO_RETOUR_OK) Then
        'on note l'etat de valeur
        Call MajListeInfo(ListInfo, stReadDatation.pszEtat, _
                        stReadDatation.pszEtatCarte, stReadDatation.pszEtatInterfCanal, _
                        stReadDatation.pszEtatCanal, stReadDatation.pszEtatInterfEq, _
                        stReadDatation.pszEtatEq, stReadDatation.lTpsTraitement)
        'renseigner les champs date heure
        ChJour.Text = CStr(stReadDatation.iJour)
        ChMois.Text = CStr(stReadDatation.iMois)
        If (stReadDatation.iAnnee < 1900) Then
            stReadDatation.iAnnee = stReadDatation.iAnnee + 1900
        End If
        ChAnnee.Text = CStr(stReadDatation.iAnnee)
        ChHeure.Text = CStr(stReadDatation.iHeure)
        ChMinute.Text = CStr(stReadDatation.iMinute)
        ChSeconde.Text = CStr(stReadDatation.iSeconde)
        ChNumJour.Text = CStr(stReadDatation.iNumJour)
        ChNumSemaine.Text = CStr(stReadDatation.iNumSemaine)
    Else
        'erreur read datation
        stReadDatation.pszEtat = ERROR_READ_DATATION & CHAINE_ESPACE & CStr(Retour)
        stReadDatation.pszEtatCarte = CHAINE_VIDE
        stReadDatation.pszEtatCanal = CHAINE_VIDE
        stReadDatation.pszEtatEq = CHAINE_VIDE
        stReadDatation.pszEtatInterfCanal = CHAINE_VIDE
        stReadDatation.pszEtatInterfEq = CHAINE_VIDE
        'on note l'etat de valeur
        Call MajListeInfo(ListInfo, stReadDatation.pszEtat, _
                        stReadDatation.pszEtatCarte, stReadDatation.pszEtatInterfCanal, _
                        stReadDatation.pszEtatCanal, stReadDatation.pszEtatInterfEq, _
                        stReadDatation.pszEtatEq, stReadDatation.lTpsTraitement)
        
    End If
    M_bLecture = False

End Sub


