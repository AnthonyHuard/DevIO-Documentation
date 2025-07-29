VERSION 5.00
Begin VB.Form frmHisto 
   BorderStyle     =   3  'Fixed Dialog
   Caption         =   "Form1"
   ClientHeight    =   6600
   ClientLeft      =   2145
   ClientTop       =   510
   ClientWidth     =   8685
   FillColor       =   &H00808080&
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   LockControls    =   -1  'True
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   6600
   ScaleWidth      =   8685
   ShowInTaskbar   =   0   'False
   StartUpPosition =   1  'CenterOwner
   Tag             =   "5096"
   WhatsThisHelp   =   -1  'True
   Begin VB.CommandButton BtConfiguration 
      Caption         =   "Configuration histo"
      Height          =   255
      Left            =   4680
      TabIndex        =   31
      Tag             =   "5471"
      Top             =   2880
      Width           =   3405
   End
   Begin VB.TextBox ChParam 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   2160
      TabIndex        =   4
      Top             =   1920
      Width           =   4815
   End
   Begin VB.CommandButton BtAide 
      Caption         =   "Aide"
      Height          =   255
      Left            =   7200
      TabIndex        =   3
      Tag             =   "5206"
      Top             =   1440
      Width           =   855
   End
   Begin VB.CommandButton BTChemin 
      Caption         =   "..."
      Height          =   255
      Left            =   7200
      TabIndex        =   6
      Top             =   2400
      Width           =   855
   End
   Begin VB.TextBox chPeriode 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   2160
      MaxLength       =   6
      TabIndex        =   7
      Top             =   2880
      Width           =   735
   End
   Begin VB.TextBox chRepStock 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   2160
      TabIndex        =   5
      Top             =   2400
      Width           =   4815
   End
   Begin VB.Frame Frame1 
      Caption         =   "Frame1"
      Height          =   1215
      Left            =   240
      TabIndex        =   18
      Top             =   5160
      Width           =   8175
      Begin VB.CheckBox Check4 
         Caption         =   "Check4"
         Height          =   375
         Left            =   6600
         TabIndex        =   30
         Top             =   480
         Width           =   1455
      End
      Begin VB.TextBox chValeurDem 
         BackColor       =   &H80000003&
         Height          =   285
         Left            =   6720
         TabIndex        =   26
         Top             =   480
         Width           =   1095
      End
      Begin VB.CheckBox Check3 
         Caption         =   "Check3"
         Height          =   375
         Left            =   4680
         TabIndex        =   25
         Top             =   480
         Width           =   1455
      End
      Begin VB.CheckBox Check2 
         Caption         =   "Check2"
         Height          =   375
         Left            =   2760
         TabIndex        =   24
         Top             =   480
         Width           =   1455
      End
      Begin VB.CheckBox Check1 
         Caption         =   "Check1"
         Height          =   375
         Left            =   840
         TabIndex        =   23
         Top             =   480
         Width           =   1455
      End
      Begin VB.TextBox ChValeurEvt 
         BackColor       =   &H00C0C0C0&
         BeginProperty DataFormat 
            Type            =   0
            Format          =   "0"
            HaveTrueFalseNull=   0
            FirstDayOfWeek  =   0
            FirstWeekOfYear =   0
            LCID            =   1036
            SubFormatType   =   0
         EndProperty
         Height          =   285
         Left            =   6720
         TabIndex        =   22
         Top             =   480
         Width           =   1095
      End
      Begin VB.OptionButton Option3 
         Caption         =   "Option3"
         Height          =   375
         Left            =   4560
         TabIndex        =   21
         Top             =   480
         Width           =   1815
      End
      Begin VB.OptionButton Option2 
         Caption         =   "Option2"
         Height          =   375
         Left            =   2580
         TabIndex        =   20
         Top             =   480
         Width           =   1455
      End
      Begin VB.OptionButton Option1 
         Caption         =   "Option1"
         Height          =   375
         Left            =   600
         TabIndex        =   19
         Top             =   480
         Width           =   1455
      End
   End
   Begin VB.CommandButton BtDemarrage 
      Caption         =   "dem"
      Height          =   375
      Left            =   6720
      TabIndex        =   14
      Tag             =   "5013"
      Top             =   3720
      Width           =   1455
   End
   Begin VB.CommandButton BtEvt 
      Caption         =   "evt"
      Height          =   375
      Left            =   5160
      TabIndex        =   13
      Tag             =   "5012"
      Top             =   3720
      Width           =   1455
   End
   Begin VB.CommandButton BtDoc 
      BackColor       =   &H00C0C0C0&
      Caption         =   "doc"
      Height          =   375
      Left            =   480
      TabIndex        =   10
      Tag             =   "5014"
      Top             =   3720
      Width           =   1455
   End
   Begin VB.CommandButton BtInterv 
      Caption         =   "interv"
      Height          =   375
      Left            =   2040
      TabIndex        =   11
      Tag             =   "5015"
      Top             =   3720
      Width           =   1455
   End
   Begin VB.CommandButton BtAbonne 
      Caption         =   "abonne"
      Height          =   375
      Left            =   3600
      TabIndex        =   12
      Tag             =   "5011"
      Top             =   3720
      Width           =   1455
   End
   Begin VB.CommandButton BtValider 
      Caption         =   "Valider"
      Height          =   375
      Left            =   5160
      TabIndex        =   8
      Tag             =   "5017"
      Top             =   4320
      Width           =   1455
   End
   Begin VB.CommandButton BtAnnuler 
      BackColor       =   &H00C0C0C0&
      Caption         =   "Annuler"
      DownPicture     =   "frmHisto.frx":0000
      Height          =   375
      Left            =   6750
      TabIndex        =   9
      Tag             =   "5018"
      Top             =   4320
      Width           =   1455
   End
   Begin VB.TextBox ChAdresse 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   2160
      TabIndex        =   2
      Top             =   1440
      Width           =   4815
   End
   Begin VB.TextBox ChDescription 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   2160
      TabIndex        =   1
      Top             =   960
      Width           =   5895
   End
   Begin VB.TextBox ChMnemo 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   2160
      TabIndex        =   0
      Top             =   480
      Width           =   2655
   End
   Begin VB.Label Label3 
      Caption         =   "Label1"
      Height          =   255
      Left            =   480
      TabIndex        =   29
      Tag             =   "5009"
      Top             =   1920
      Width           =   1455
   End
   Begin VB.Label Label4 
      Caption         =   "Label1"
      Height          =   255
      Left            =   480
      TabIndex        =   28
      Tag             =   "5086"
      Top             =   2880
      Width           =   1455
   End
   Begin VB.Label Label2 
      Caption         =   "Label1"
      Height          =   255
      Left            =   480
      TabIndex        =   27
      Tag             =   "5095"
      Top             =   2400
      Width           =   1455
   End
   Begin VB.Label LabMnemo 
      Caption         =   "Label1"
      Height          =   255
      Left            =   480
      TabIndex        =   15
      Tag             =   "5006"
      Top             =   480
      Width           =   1455
   End
   Begin VB.Line Line5 
      BorderWidth     =   2
      X1              =   480
      X2              =   5160
      Y1              =   4680
      Y2              =   4680
   End
   Begin VB.Line Line1 
      BorderColor     =   &H00E0E0E0&
      X1              =   240
      X2              =   8400
      Y1              =   4800
      Y2              =   4800
   End
   Begin VB.Line Line4 
      BorderColor     =   &H00E0E0E0&
      X1              =   8400
      X2              =   8400
      Y1              =   3480
      Y2              =   4800
   End
   Begin VB.Line Line3 
      BorderColor     =   &H00808080&
      X1              =   240
      X2              =   240
      Y1              =   3480
      Y2              =   4800
   End
   Begin VB.Line Line2 
      BorderColor     =   &H00808080&
      X1              =   240
      X2              =   8400
      Y1              =   3480
      Y2              =   3480
   End
   Begin VB.Label Label1 
      Caption         =   "Label1"
      Height          =   255
      Left            =   480
      TabIndex        =   17
      Tag             =   "5008"
      Top             =   1440
      Width           =   1455
   End
   Begin VB.Label LabDescription 
      Caption         =   "Label1"
      Height          =   255
      Left            =   480
      TabIndex        =   16
      Tag             =   "5007"
      Top             =   960
      Width           =   1455
   End
   Begin VB.Shape Shape1 
      BackColor       =   &H0000FF00&
      BorderColor     =   &H0000FF00&
      FillColor       =   &H00E0E0E0&
      FillStyle       =   0  'Solid
      Height          =   1335
      Left            =   240
      Top             =   3480
      Width           =   8175
   End
End
Attribute VB_Name = "frmHisto"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Dim M_bEvt As Boolean
Dim M_usEvt As Integer
Dim M_usDem As Integer
Dim M_dValInit As Double
Dim M_usID As Long
Dim M_bVerifValEvt As Boolean
Dim M_bSnmpOri As Boolean
Dim M_InfoDico As INFO_DICO

Private Sub BtAide_Click()
    Call AfficheAide(DEVIO_DATA_HISTORICAL)
End Sub

Private Sub BtAnnuler_Click()
    G_TabProjets(G_IndProjetSelect).szNomHisto = CHAINE_VIDE
    Unload Me
End Sub

Private Sub BtChemin_Click()
    FrmDir.Show vbModal
    chRepStock.Text = G_szDir
End Sub

Private Sub BtConfiguration_Click()
    FrmHistoLnk.Show vbModal
End Sub

Private Sub BtDoc_Click()
    'appel de la liste des docs de cet elts
    G_TabProjets(G_IndProjetSelect).usIDXEntite = M_usID
    FrmListeDoc.Show vbModal
End Sub

Private Sub BtEvt_Click()
    Me.Height = 6975
    Call FctBtEvt(Me, M_usID, M_usEvt, M_bEvt, M_bVerifValEvt)
End Sub
Private Sub BtDemarrage_Click()
    Me.Height = 6975
    Call FctBtDemarrage(Me, M_usID, M_usDem, M_dValInit, M_bEvt)
End Sub
Private Sub BtAbonne_Click()
    Me.Height = 6975
    Call FctBtAbonne(Me)
End Sub

Private Sub BtInterv_Click()
    'appel de la liste des intervs de cet elts
    G_TabProjets(G_IndProjetSelect).usIDXEntite = M_usID
    FrmListeInterv.Show vbModal
End Sub

Private Sub BtValider_Click()
Dim chTmp As String
Dim lng As Integer
Dim Texte As String
Dim lNumType As Long
Dim lIDSnmp  As Long
Dim szAdrSnmp  As String

    fMainForm.sbStatusBar.Panels(4).Visible = True

    'verifier si le champ mnemo est renseigné
    If (ChMnemo.Text <> CHAINE_VIDE) Then
        'verifier si le champ mnemo ne comporte pas de carac interdit
        chTmp = ChMnemo.Text
        lng = Len(chTmp)
        If (VerifCaracMnemo(chTmp, lng)) Then
            ' verifier que le mnemo est unique
            If (VerifMnemoUniqueBD(ChMnemo.Text, M_usID, ID_ENTITE_HISTO)) Then
                'adresse doit être renseigné
                If (ChAdresse.Text <> CHAINE_VIDE) Then
                    'verifie l'adresse
                    If (VerifAdr(DEVIO_DATA_HISTORICAL, ChAdresse.Text)) Then
                        G_TabProjets(G_IndProjetSelect).szNomHisto = ChMnemo.Text
                        'si existant
                        If (M_usID > 0) Then
                            'maj de la table
                            Texte = "SELECT * FROM " & TABLE_HISTO & " WHERE " _
                                    & COL_ID_HISTO & "= " & M_usID
                            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                            If cpt > 0 Then
                                G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                                G_TabProjets(G_IndProjetSelect).RstProjet.Edit
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_HISTO) = ChMnemo.Text
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_HISTO) = ChDescription.Text
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_HISTO) = ChAdresse.Text
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_HISTO) = ChParam.Text
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_HISTO) = Check1.Value
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_HISTO) = Check2.Value
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_HISTO) = Check3.Value
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_HISTO) = Check4.Value
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_HISTO) = M_usEvt
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEM_HISTO) = M_usDem
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEMVALINIT_HISTO) = M_dValInit
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_DIRFICHIER_HISTO) = chRepStock.Text
                                If (ChPeriode.Text = CHAINE_VIDE) Then
                                    ChPeriode.Text = 0
                                End If
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_PERIODE_HISTO) = CLng(ChPeriode.Text)
                                G_TabProjets(G_IndProjetSelect).RstProjet.Update
                                'maj dico
                                M_InfoDico.szDescription = ChDescription.Text
                                M_InfoDico.szMnemo = ChMnemo.Text
                                M_InfoDico.bSnmp = Check4.Value
                                M_InfoDico.lNumBloc = 0
                                M_InfoDico.lNumTypeInterne = M_usID
                                Retour = MajInfoDico(M_InfoDico, False)
                                
                            End If
                            
                        Else
                            'On enregistre le nouveau
                            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_HISTO)
                            G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_HISTO) = ChMnemo.Text
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_HISTO) = ChDescription.Text
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_HISTO) = ChAdresse.Text
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_HISTO) = ChParam.Text
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_HISTO) = Check1.Value
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_HISTO) = Check2.Value
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_HISTO) = Check3.Value
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_HISTO) = Check4.Value
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_HISTO) = M_usEvt
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEM_HISTO) = M_usDem
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEMVALINIT_HISTO) = M_dValInit
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_DIRFICHIER_HISTO) = chRepStock.Text
                            If (ChPeriode.Text = CHAINE_VIDE) Then
                                ChPeriode.Text = 0
                            End If
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_PERIODE_HISTO) = CLng(ChPeriode.Text)
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_HISTO) = G_TabProjets(G_IndProjetSelect).lIDEq
                            'Maj dans la table cartes
                            G_TabProjets(G_IndProjetSelect).RstProjet.Update
                            
                            '=========================================
                            'Maj DICO
                            'recupere le nouveau id
                            Texte = "SELECT " & COL_ID_HISTO & " FROM " & TABLE_HISTO & " WHERE " _
                                    & COL_MNEMO_HISTO & "='" & ChMnemo.Text & "'" _
                                    & " AND " & COL_IDEQ_HISTO & "=" & G_TabProjets(G_IndProjetSelect).lIDEq
                            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                            If (cpt > 0) Then
                                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_HISTO)
                                If IsNull(VntTempo) Then
                                    lNumType = 0
                                Else
                                    lNumType = CLng(VntTempo)
                                End If
                            End If
                            
                            M_InfoDico.bSnmp = Check4.Value
                            M_InfoDico.lNumBloc = usIDBloc
                            M_InfoDico.lNumTypeInterne = lNumType
                            
                            M_InfoDico.szMnemo = ChMnemo.Text
                            M_InfoDico.szDescription = ChDescription.Text
                            M_InfoDico.usType = DEVIO_DATA_HISTORICAL
                            M_InfoDico.lNumEq = G_TabProjets(G_IndProjetSelect).lIDEq
                            If (RechercheIndiceDico(M_InfoDico)) Then
                                Retour = MajInfoDico(M_InfoDico, True)
                            Else
                                Retour = MajInfoDico(M_InfoDico, False)
                            End If
                            '=========================================
                            
                        End If
                        'maj bd bin
                        Retour = MajBDBinHisto(M_InfoDico)
                        
                        'enregistrement de la configuration
                        Call EnregLnk
                        'mise a jour de la liste view
                        G_TabProjets(G_IndProjetSelect).frmD.MajListeHisto
                        'si type snmp
                        If (Check4.Value = 1) Then
                            If (M_usID > 0) Then
                                lNumType = M_usID
                            Else
                                'recupere le nouveau id
                                Texte = "SELECT " & COL_ID_HISTO & " FROM " & TABLE_HISTO & " WHERE " _
                                        & COL_MNEMO_HISTO & "='" & ChMnemo.Text & "'" _
                                        & " AND " & COL_IDEQ_HISTO & "=" & G_TabProjets(G_IndProjetSelect).lIDEq
                                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                                If (cpt > 0) Then
                                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_HISTO)
                                    If IsNull(VntTempo) Then
                                        lNumType = 0
                                    Else
                                        lNumType = CLng(VntTempo)
                                    End If
                                End If
                            End If
                            'si nouveau SNMP
                            If (M_bSnmpOri = False) Then
                                'recup l ID Snmp
                                lIDSnmp = RecupIDSnmp()
                                
                                'affectation de l'adr snmp
                                szAdrSnmp = CStr(lIDSnmp)
                                            
                                Call MajTableSnmp(lNumType, DEVIO_DATA_HISTORICAL, szAdrSnmp)
                                M_bSnmpOri = True
                            End If
                        Else
                            'si existant
                            If (M_usID > 0) Then
                                Call SupprimeAdrSnmp(M_usID, DEVIO_DATA_HISTORICAL)
                                M_bSnmpOri = False
                            End If
                        End If
                        
                        Call IncrementeVersion
                        
                        'desormais, les histo ne sont plus crees a la volee (a cause de l'abre)
                        Unload Me
                    
                    Else
                        'message d'erreur Adresse non correcte
                        msg = DllLoadResString(CLng(5204))
                        titre = DllLoadResString(CLng(5001))
                        style = vbOKOnly + vbCritical
                        reponse = MsgBox(msg, style, titre)
                        ChAdresse.SetFocus
                    End If
                Else
                    'message d'erreur champ doit etre renseigné
                    msg = DllLoadResString(CLng(5090))
                    titre = DllLoadResString(CLng(5001))
                    style = vbOKOnly + vbCritical
                    reponse = MsgBox(msg, style, titre)
                    ChAdresse.SetFocus
                End If
            
               
            Else
                'message d'erreur mnemo non unique
                msg = DllLoadResString(CLng(5035))
                titre = DllLoadResString(CLng(5001))
                style = vbOKOnly + vbCritical
                reponse = MsgBox(msg, style, titre)
                ChMnemo.SetFocus
            End If
        Else
            'message d'erreur caract autorisés
            msg = DllLoadResString(CLng(5033))
            titre = DllLoadResString(CLng(5001))
            style = vbOKOnly + vbCritical
            reponse = MsgBox(msg, style, titre)
            ChMnemo.SetFocus
        End If
    Else
        'message d'erreur champ doit etre renseigné
        msg = DllLoadResString(CLng(5032))
        titre = DllLoadResString(CLng(5001))
        style = vbOKOnly + vbCritical
        reponse = MsgBox(msg, style, titre)
        ChMnemo.SetFocus
    End If
    Sleep (500)
    fMainForm.sbStatusBar.Panels(4).Visible = False
    
End Sub

Private Sub ChValeurEvt_Change()
    Call FctChValeurEvt_Change(Me, M_usEvt, M_bVerifValEvt)
End Sub
Private Sub chValeurDem_Change()
    Call FctchValeurDem_Change(Me, M_dValInit)
End Sub


Private Sub Form_KeyDown(KeyCode As Integer, Shift As Integer)
    Dim objHelp As CHelp
    If (KeyCode = vbKeyF1) Then
        'Créer un objet de la classe CHelp
        Set objHelp = New CHelp
        
        'Appel de la méthode show avec tous ses arguments
        '@@ BG attention mettre la propriete WhatsThisHelp de la fenetre a TRUE
        Call objHelp.Show(App.HelpFile, "W1", 69)
        
        'Destruction de l'objet
        Set objHelp = Nothing
    End If
    'si c'est la touche ECHAP on ferme la fenetre
    If (KeyCode = vbKeyEscape) Then
        Unload Me
    End If
    If (KeyCode = vbKeyReturn) Then
        'si version exploitation modif impossible
        If (G_usFctDevioStudio <> FCT_EXPLOITATION) Then
           BtValider_Click
        End If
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
    Me.Width = 8805
    Me.Height = 5400
    DllLoadResStrings Me
    BtAbonne.Enabled = True
    BtEvt.Enabled = True
    BtDemarrage.Enabled = True
    BtDoc.Enabled = True
    BtInterv.Enabled = True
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
    
    ChValeurEvt.Text = 1
    chValeurDem.Text = 0
    ChPeriode.Text = 0
    'affectation de l'ID entite
    G_TabProjets(G_IndProjetSelect).usIDEntite = ID_ENTITE_HISTO
    
    '@@@@@@@@@ suivant l'id de l'entite
    M_usID = G_TabProjets(G_IndProjetSelect).lIDHisto
    G_IdLnkHisto = M_usID
    G_CptLnkHisto = 0
    
    'disponibilite SNMP
    Me.Check4.Enabled = EnableCheckSNMP(G_TabProjets(G_IndProjetSelect).DbProjet, G_TabProjets(G_IndProjetSelect).lIDEq)
    
    'si existant
    If (M_usID > 0) Then
        Call RenseigneParam(M_usID)
        Call RenseigneLnkHisto
        M_InfoDico.szMnemo = ChMnemo.Text
        M_InfoDico.lNumEq = G_TabProjets(G_IndProjetSelect).lIDEq
        Retour = RechercheInfoDico(M_InfoDico)
        
        'correction eventuelle
        If (Me.Check4.Enabled = False And Me.Check4.Value = Checked) Then
            Me.Check4.Value = Unchecked
        End If
    Else
        BtDoc.Enabled = False
        BtInterv.Enabled = False
        M_bSnmpOri = False
        Call FctInitLoadFrmEntite(Me, M_usEvt, M_bVerifValEvt)
        
        'famille par defaut
        Me.ChValeurEvt.Text = DEVIO_DATA_HISTORICAL
    End If

    'si version exploitation modif impossible
    If (G_usFctDevioStudio = FCT_EXPLOITATION) Then
        If G_bDebug = False Then
            Me.BtValider.Enabled = False
        End If
    End If
    
End Sub

Private Sub Option3_Click()
    Call FctOption3_Click(Me, M_bEvt, M_usEvt, M_bVerifValEvt, M_usDem)
End Sub
Private Sub Option2_Click()
    Call FctOption2_Click(Me, M_bEvt, M_usEvt, M_bVerifValEvt, M_usDem)
End Sub
Private Sub Option1_Click()
    Call FctOption1_Click(Me, M_bEvt, M_usEvt, M_bVerifValEvt, M_usDem)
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
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_HISTO)
        If IsNull(VntTempo) Then
            Check1.Value = 0
        Else
            If (CBool(VntTempo) = True) Then
                Check1.Value = 1
            Else
                Check1.Value = 0
            End If
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_HISTO)
        If IsNull(VntTempo) Then
            Check2.Value = False
        Else
            If (CBool(VntTempo) = True) Then
                Check2.Value = 1
            Else
                Check2.Value = 0
            End If
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_HISTO)
        If IsNull(VntTempo) Then
            Check3.Value = False
        Else
            If (CBool(VntTempo) = True) Then
                Check3.Value = 1
            Else
                Check3.Value = 0
            End If
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_HISTO)
        If IsNull(VntTempo) Then
            Check4.Value = False
        Else
            If (CBool(VntTempo) = True) Then
                Check4.Value = 1
                M_bSnmpOri = True
            Else
                Check4.Value = 0
                M_bSnmpOri = False
            End If
        End If
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_HISTO)
        If IsNull(VntTempo) Then
            M_usEvt = 0
        Else
            M_usEvt = CInt(VntTempo)
        End If
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEM_HISTO)
        If IsNull(VntTempo) Then
            M_usDem = 0
        Else
            M_usDem = CInt(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEMVALINIT_HISTO)
        If IsNull(VntTempo) Then
            M_dValInit = 0
        Else
            M_dValInit = CDbl(VntTempo)
        End If
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DIRFICHIER_HISTO)
        If IsNull(VntTempo) Then
            chRepStock.Text = CHAINE_VIDE
        Else
            chRepStock.Text = CStr(VntTempo)
        End If
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PERIODE_HISTO)
        If IsNull(VntTempo) Then
            ChPeriode.Text = CHAINE_VIDE
        Else
            ChPeriode.Text = CStr(VntTempo)
        End If
        
        
    End If
End Sub

Private Sub RenseigneLnkHisto()

    'recupere tous les ID source de la table trigger = ID Desti (tache)
    Texte = "SELECT * FROM " & TABLE_LNKHISTO _
            & " WHERE " & COL_IDHISTO_LNKHISTO & "=" & G_IdLnkHisto
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    G_CptLnkHisto = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (G_CptLnkHisto > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        G_CptLnkHisto = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        ReDim G_TableLnkHisto(G_CptLnkHisto)
        IndIDDesti = 0
        For i = 0 To G_CptLnkHisto - 1
            'id donnee
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDDONNEE_LNKHISTO)
            If IsNull(VntTempo) Then
                G_TableLnkHisto(i).lDonnee = 0
            Else
               G_TableLnkHisto(i).lDonnee = CLng(VntTempo)
            End If
        
            'adr bloc
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRBLOC_LNKHISTO)
            If IsNull(VntTempo) Then
                G_TableLnkHisto(i).szAdrBloc = CHAINE_VIDE
            Else
               G_TableLnkHisto(i).szAdrBloc = CStr(VntTempo)
               If (G_TableLnkHisto(i).szAdrBloc = CHAINE_ESPACE) Then
                    G_TableLnkHisto(i).szAdrBloc = CHAINE_VIDE
               End If
            End If

            'adr donnee
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRDONNEE_LNKHISTO)
            If IsNull(VntTempo) Then
                G_TableLnkHisto(i).szAdrDonnee = CHAINE_VIDE
            Else
               G_TableLnkHisto(i).szAdrDonnee = CStr(VntTempo)
               If (G_TableLnkHisto(i).szAdrDonnee = CHAINE_ESPACE) Then
                    G_TableLnkHisto(i).szAdrDonnee = CHAINE_VIDE
               End If
            End If

            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
    End If
    '@@ BG 16/08/2005
    For i = 0 To G_CptLnkHisto - 1
        If (G_TableLnkHisto(i).lDonnee <> 0) Then
            'il faut recuperer le mnemo et le type de la donnee
            Texte = "SELECT * " & " FROM " & TABLE_DONNEES _
                    & " WHERE " & COL_ID_DONNEES & " = " & G_TableLnkHisto(i).lDonnee
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            If (cpt > 0) Then
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_DONNEES)
                If IsNull(VntTempo) Then
                    G_TableLnkHisto(i).szMnemo = CHAINE_VIDE
                Else
                    G_TableLnkHisto(i).szMnemo = CStr(VntTempo)
                End If
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_DONNEES)
                If IsNull(VntTempo) Then
                    G_TableLnkHisto(i).usType = 0
                Else
                    G_TableLnkHisto(i).usType = CInt(VntTempo)
                End If
            End If
            
        End If
    Next i

End Sub

Sub EnregLnk()

    If (M_usID = 0) Then
        'recupere le nouveau id histo
        Texte = "SELECT " & COL_ID_HISTO & " FROM " & TABLE_HISTO & " WHERE " _
                & COL_MNEMO_HISTO & "='" & ChMnemo.Text & "'" _
                & " AND " & COL_IDEQ_HISTO & "=" & G_TabProjets(G_IndProjetSelect).lIDEq
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If (cpt > 0) Then
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_HISTO)
            If IsNull(VntTempo) Then
                G_IdLnkHisto = 0
            Else
                G_IdLnkHisto = CLng(VntTempo)
            End If
        End If
    End If

    Texte = "DELETE * FROM " & TABLE_LNKHISTO & " WHERE " & _
            COL_IDHISTO_LNKHISTO & " =" & G_IdLnkHisto
    G_TabProjets(G_IndProjetSelect).DbProjet.Execute (Texte)

    For i = 0 To G_CptLnkHisto - 1
        If (G_TableLnkHisto(i).szMnemo <> CHAINE_VIDE) Then
            'On enregistre le nouveau
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_LNKHISTO)
            G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDHISTO_LNKHISTO) = G_IdLnkHisto
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDDONNEE_LNKHISTO) = G_TableLnkHisto(i).lDonnee
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPEDONNEE_LNKHISTO) = G_TableLnkHisto(i).usType
            'If (G_TableLnkHisto(i).szAdrBloc = CHAINE_VIDE) Then
            '    G_TableLnkHisto(i).szAdrBloc = CHAINE_ESPACE
            'End If
            'If (G_TableLnkHisto(i).szAdrDonnee = CHAINE_VIDE) Then
            '    G_TableLnkHisto(i).szAdrDonnee = CHAINE_ESPACE
            'End If
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRBLOC_LNKHISTO) = G_TableLnkHisto(i).szAdrBloc
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRDONNEE_LNKHISTO) = G_TableLnkHisto(i).szAdrDonnee
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMODONNEE_LNKHISTO) = G_TableLnkHisto(i).szMnemo
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMOHISTO_LNKHISTO) = ChMnemo.Text
            G_TabProjets(G_IndProjetSelect).RstProjet.Update
        End If
    Next i
End Sub

