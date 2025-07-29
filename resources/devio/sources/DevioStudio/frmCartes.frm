VERSION 5.00
Begin VB.Form frmCartes 
   BorderStyle     =   3  'Fixed Dialog
   Caption         =   "Form1"
   ClientHeight    =   5640
   ClientLeft      =   45
   ClientTop       =   330
   ClientWidth     =   8685
   FillColor       =   &H00808080&
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   LockControls    =   -1  'True
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   5640
   ScaleWidth      =   8685
   ShowInTaskbar   =   0   'False
   StartUpPosition =   1  'CenterOwner
   Tag             =   "5019"
   WhatsThisHelp   =   -1  'True
   Begin VB.Frame Frame1 
      Caption         =   "Frame1"
      Height          =   1215
      Left            =   240
      TabIndex        =   17
      Top             =   4200
      Width           =   8175
      Begin VB.CheckBox Check4 
         Caption         =   "Check4"
         Height          =   375
         Left            =   6600
         TabIndex        =   26
         Top             =   480
         Width           =   1455
      End
      Begin VB.TextBox chValeurDem 
         BackColor       =   &H80000003&
         Height          =   285
         Left            =   6720
         TabIndex        =   25
         Top             =   480
         Width           =   1095
      End
      Begin VB.CheckBox Check3 
         Caption         =   "Check3"
         Height          =   375
         Left            =   4680
         TabIndex        =   24
         Top             =   480
         Width           =   1455
      End
      Begin VB.CheckBox Check2 
         Caption         =   "Check2"
         Height          =   375
         Left            =   2760
         TabIndex        =   23
         Top             =   480
         Width           =   1455
      End
      Begin VB.CheckBox Check1 
         Caption         =   "Check1"
         Height          =   375
         Left            =   840
         TabIndex        =   22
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
         TabIndex        =   21
         Top             =   480
         Width           =   1095
      End
      Begin VB.OptionButton Option3 
         Caption         =   "Option3"
         Height          =   375
         Left            =   4560
         TabIndex        =   20
         Top             =   480
         Width           =   1815
      End
      Begin VB.OptionButton Option2 
         Caption         =   "Option2"
         Height          =   375
         Left            =   2580
         TabIndex        =   19
         Top             =   480
         Width           =   1455
      End
      Begin VB.OptionButton Option1 
         Caption         =   "Option1"
         Height          =   375
         Left            =   600
         TabIndex        =   18
         Top             =   480
         Width           =   1455
      End
   End
   Begin VB.CommandButton BtDemarrage 
      Caption         =   "dem"
      Height          =   375
      Left            =   6720
      TabIndex        =   11
      Tag             =   "5013"
      Top             =   2760
      Width           =   1455
   End
   Begin VB.CommandButton BtEvt 
      Caption         =   "evt"
      Height          =   375
      Left            =   5160
      TabIndex        =   10
      Tag             =   "5012"
      Top             =   2760
      Width           =   1455
   End
   Begin VB.CommandButton BtDoc 
      BackColor       =   &H00C0C0C0&
      Caption         =   "doc"
      Height          =   375
      Left            =   480
      TabIndex        =   7
      Tag             =   "5014"
      Top             =   2760
      Width           =   1455
   End
   Begin VB.CommandButton BtInterv 
      Caption         =   "interv"
      Height          =   375
      Left            =   2040
      TabIndex        =   8
      Tag             =   "5015"
      Top             =   2760
      Width           =   1455
   End
   Begin VB.CommandButton BtAbonne 
      Caption         =   "abonne"
      Height          =   375
      Left            =   3600
      TabIndex        =   9
      Tag             =   "5011"
      Top             =   2760
      Width           =   1455
   End
   Begin VB.CommandButton BtValider 
      Caption         =   "Valider"
      Height          =   375
      Left            =   5160
      TabIndex        =   5
      Tag             =   "5017"
      Top             =   3360
      Width           =   1455
   End
   Begin VB.CommandButton BtAnnuler 
      BackColor       =   &H00C0C0C0&
      Caption         =   "Annuler"
      DownPicture     =   "frmCartes.frx":0000
      Height          =   375
      Left            =   6720
      TabIndex        =   6
      Tag             =   "5018"
      Top             =   3360
      Width           =   1455
   End
   Begin VB.TextBox ChParam 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   2160
      TabIndex        =   4
      Top             =   1920
      Width           =   4815
   End
   Begin VB.TextBox ChAdresse 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   2160
      TabIndex        =   3
      Top             =   1440
      Width           =   4815
   End
   Begin VB.ComboBox ComboType 
      BackColor       =   &H00FFFFFF&
      Height          =   315
      Left            =   6480
      Style           =   2  'Dropdown List
      TabIndex        =   1
      Top             =   480
      Width           =   1575
   End
   Begin VB.TextBox ChDescription 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   2160
      TabIndex        =   2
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
   Begin VB.Label LabMnemo 
      Caption         =   "Label1"
      Height          =   255
      Left            =   480
      TabIndex        =   12
      Tag             =   "5006"
      Top             =   480
      Width           =   1455
   End
   Begin VB.Line Line5 
      BorderWidth     =   2
      X1              =   480
      X2              =   5160
      Y1              =   3720
      Y2              =   3720
   End
   Begin VB.Line Line1 
      BorderColor     =   &H00E0E0E0&
      X1              =   240
      X2              =   8400
      Y1              =   3840
      Y2              =   3840
   End
   Begin VB.Line Line4 
      BorderColor     =   &H00E0E0E0&
      X1              =   8400
      X2              =   8400
      Y1              =   2520
      Y2              =   3840
   End
   Begin VB.Line Line3 
      BorderColor     =   &H00808080&
      X1              =   240
      X2              =   240
      Y1              =   2520
      Y2              =   3840
   End
   Begin VB.Line Line2 
      BorderColor     =   &H00808080&
      X1              =   240
      X2              =   8400
      Y1              =   2520
      Y2              =   2520
   End
   Begin VB.Label Label2 
      Caption         =   "Label1"
      Height          =   255
      Left            =   480
      TabIndex        =   16
      Tag             =   "5009"
      Top             =   1920
      Width           =   1455
   End
   Begin VB.Label Label1 
      Caption         =   "Label1"
      Height          =   255
      Left            =   480
      TabIndex        =   15
      Tag             =   "5008"
      Top             =   1440
      Width           =   1455
   End
   Begin VB.Label LabType 
      Caption         =   "Label1"
      Height          =   255
      Left            =   5400
      TabIndex        =   14
      Tag             =   "5010"
      Top             =   480
      Width           =   855
   End
   Begin VB.Label LabDescription 
      Caption         =   "Label1"
      Height          =   255
      Left            =   480
      TabIndex        =   13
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
      Top             =   2520
      Width           =   8175
   End
End
Attribute VB_Name = "frmCartes"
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

Private Sub BtAnnuler_Click()
    Unload Me
End Sub

Private Sub BtDoc_Click()
    'appel de la liste des docs de cet elts
    G_TabProjets(G_IndProjetSelect).usIDXEntite = M_usID
    FrmListeDoc.Show vbModal
End Sub

Private Sub BtEvt_Click()
    Me.Height = 5910
    Call FctBtEvt(Me, M_usID, M_usEvt, M_bEvt, M_bVerifValEvt)
End Sub
Private Sub BtAbonne_Click()
    Me.Height = 5910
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
Dim IDType As Long
Dim lNumType As Long
Dim lIDSnmp  As Long
Dim szAdrSnmp  As String
Dim bUnload As Boolean
Dim rs As Recordset

    fMainForm.sbStatusBar.Panels(4).Visible = True

    bUnload = False
    
    'verifier si le champ mnemo est renseigné
    If (ChMnemo.Text <> CHAINE_VIDE) Then
        'verifier si le champ mnemo ne comporte pas de carac interdit
        chTmp = ChMnemo.Text
        lng = Len(chTmp)
        If (VerifCaracMnemo(chTmp, lng)) Then
            ' verifier que le mnemo est unique
            If (VerifMnemoUniqueBD(ChMnemo.Text, M_usID, ID_ENTITE_CARTES)) Then
            
                'verifier qu'un type de carte est select.
                If (ComboType.Text <> CHAINE_VIDE) Then
                    'retrouver l'ID Type Cartes
                    'Texte = "SELECT " & COL_ID_TYPECARTES & " FROM " & TABLE_TYPECARTES _
                    '        & " WHERE " & COL_TYPE_TYPECARTES & " = '" & ComboType.Text & "'"
                    'Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    'G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    'cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    Texte = "SELECT " & COL_TYPECARD_ID & " FROM " & TDB_TYPECARD _
                            & " WHERE " & COL_TYPECARD_NAME & " = '" & ComboType.Text & "'"
                    Set rs = G_DbDevioStudio.OpenRecordset(Texte)
                    cpt = rs.RecordCount
                    
                    If (cpt > 0) Then
                        'G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        'IDType = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_TYPECARTES)
                        rs.MoveLast
                        IDType = rs(COL_TYPECARD_ID)
                    End If
                    
                    'si existant
                    If (M_usID > 0) Then
                        'maj de la table
                        Texte = "SELECT * FROM " & TABLE_CARTES & " WHERE " _
                                & COL_ID_CARTES & "= " & M_usID
                        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                        If cpt > 0 Then
                            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                            G_TabProjets(G_IndProjetSelect).RstProjet.Edit
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_CARTES) = ChMnemo.Text
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_CARTES) = ChDescription.Text
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_CARTES) = ChAdresse.Text
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_CARTES) = ChParam.Text
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_CARTES) = Check1.Value
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_CARTES) = Check2.Value
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_CARTES) = Check3.Value
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_CARTES) = Check4.Value
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_CARTES) = M_usEvt
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_CARTES) = IDType
                            G_TabProjets(G_IndProjetSelect).RstProjet.Update
                            
                            'maj dico
                            M_InfoDico.szDescription = ChDescription.Text
                            M_InfoDico.szMnemo = ChMnemo.Text
                            M_InfoDico.bSnmp = Me.Check4.Value
                            M_InfoDico.lNumBloc = 0
                            M_InfoDico.lNumTypeInterne = M_usID
                            Retour = MajInfoDico(M_InfoDico, False)
                            
                            bUnload = True
                            
                        End If
                        
                    Else
                        'On enregistre le nouveau
                        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_CARTES)
                        G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_CARTES) = ChMnemo.Text
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_CARTES) = ChDescription.Text
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_CARTES) = ChAdresse.Text
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_CARTES) = ChParam.Text
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_CARTES) = Check1.Value
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_CARTES) = Check2.Value
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_CARTES) = Check3.Value
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_CARTES) = Check4.Value
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_CARTES) = M_usEvt
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_CARTES) = IDType
                        'Maj dans la table cartes
                        G_TabProjets(G_IndProjetSelect).RstProjet.Update
                        
                        '=========================================
                        'Maj DICO
                        'recupere le nouveau id
                        Texte = "SELECT " & COL_ID_CARTES & " FROM " & TABLE_CARTES & " WHERE " _
                                & COL_MNEMO_CARTES & "='" & ChMnemo.Text & "'"
                        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                        If (cpt > 0) Then
                            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_CARTES)
                            If IsNull(VntTempo) Then
                                lNumType = 0
                            Else
                                lNumType = CLng(VntTempo)
                            End If
                        End If
                        
                        M_InfoDico.bSnmp = Me.Check4.Value
                        M_InfoDico.lNumBloc = 0
                        M_InfoDico.lNumTypeInterne = lNumType
                        
                        M_InfoDico.szMnemo = ChMnemo.Text
                        M_InfoDico.szDescription = ChDescription.Text
                        M_InfoDico.usType = DEVIO_BOARD
                        M_InfoDico.lNumEq = 0
                        If (RechercheIndiceDico(M_InfoDico)) Then
                            Retour = MajInfoDico(M_InfoDico, True)
                        Else
                            Retour = MajInfoDico(M_InfoDico, False)
                        End If
                        '=========================================
                        
                    End If
                    'maj de la bd bin
                    Retour = MajBDBinCarte(M_InfoDico)
                    
                    'mise a jour de la liste view
                    G_TabProjets(G_IndProjetSelect).frmD.MajListeCartes
                    'si type snmp
                    If (Check4.Value = 1) Then
                        If (M_usID > 0) Then
                            lNumType = M_usID
                        Else
                            'recupere le nouveau id
                            Texte = "SELECT " & COL_ID_CARTES & " FROM " & TABLE_CARTES & " WHERE " _
                                    & COL_MNEMO_CARTES & "='" & ChMnemo.Text & "'"
                            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                            If (cpt > 0) Then
                                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_CARTES)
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
                            Call MajTableSnmp(lNumType, DEVIO_BOARD, szAdrSnmp)
                            M_bSnmpOri = True
                        End If
                    Else
                        If (M_usID > 0) Then
                            Call SupprimeAdrSnmp(M_usID, DEVIO_BOARD)
                            M_bSnmpOri = False
                        End If
                        
                    End If
                    
                    Call IncrementeVersion
                    'Unload Me
                Else
                    'message d'erreur type non renseigné
                    msg = DllLoadResString(CLng(5034))
                    titre = DllLoadResString(CLng(5001))
                    style = vbOKOnly + vbCritical
                    reponse = MsgBox(msg, style, titre)
                    ComboType.SetFocus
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
    
    'quitte si modification OK
    If bUnload = True Then
        Unload Me
    End If
    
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
        Call objHelp.Show(App.HelpFile, "W1", 57)
        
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
Dim rs As Recordset

    'limite des champs
    ChMnemo.MaxLength = MAX_CAR_MNEMO
    ChDescription.MaxLength = MAX_CAR_DESCRIPTION
    ChAdresse.MaxLength = MAX_CAR_ADRESSE
    ChParam.MaxLength = MAX_CAR_PARAM
  
    'association de l'icone avec celui de l'arbre
    Set imgX = imIcones.Item(2)
    Me.Icon = imgX.Picture
    Me.Width = 8805
    Me.Height = 4530
    DllLoadResStrings Me
    'frmCartes.Icon = imgX.Picture
    BtAbonne.Enabled = True
    BtEvt.Enabled = True
    BtDemarrage.Enabled = False
    BtDoc.Enabled = True
    BtInterv.Enabled = True
    
    ChValeurEvt.Text = 1
    chValeurDem.Text = 0
    'Charger la combo box type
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
    End If
    
    For i = 1 To cptTypeCarte
        'recupere le type carte
        'VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_TYPECARTES)
        VntTempo = rs(COL_TYPECARD_NAME)
        If IsNull(VntTempo) Then
        Else
            ComboType.AddItem CStr(VntTempo)
        End If
        'G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        rs.MoveNext
    Next i
    'affectation de l'ID entite
    G_TabProjets(G_IndProjetSelect).usIDEntite = ID_ENTITE_CARTES
    
    '@@@@@@@@@ suivant l'id de l'entite
    M_usID = G_TabProjets(G_IndProjetSelect).lIDCartes
    'si existant
    If (M_usID > 0) Then
        Call RenseigneParam(M_usID)
        M_InfoDico.szMnemo = ChMnemo.Text
        M_InfoDico.lNumEq = 0
        Retour = RechercheInfoDico(M_InfoDico)
    Else
        BtDoc.Enabled = False
        BtInterv.Enabled = False
        M_bSnmpOri = False
        Call FctInitLoadFrmEntite(Me, M_usEvt, M_bVerifValEvt)
        
        'famille par defaut
        Me.ChValeurEvt.Text = DEVIO_BOARD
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
Dim rs As Recordset

    'select des param pour cet indice
    Texte = "SELECT * " & " FROM " & TABLE_CARTES _
            & " WHERE " & COL_ID_CARTES & " = " & usID
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_CARTES)
        If IsNull(VntTempo) Then
            ChMnemo.Text = CHAINE_VIDE
        Else
            ChMnemo.Text = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_CARTES)
        If IsNull(VntTempo) Then
            ChDescription.Text = CHAINE_VIDE
        Else
            ChDescription.Text = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_CARTES)
        If IsNull(VntTempo) Then
            ChAdresse.Text = CHAINE_VIDE
        Else
            ChAdresse.Text = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_CARTES)
        If IsNull(VntTempo) Then
            ChParam.Text = CHAINE_VIDE
        Else
            ChParam.Text = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_CARTES)
        If IsNull(VntTempo) Then
            Check1.Value = 0
        Else
            If (CBool(VntTempo) = True) Then
                Check1.Value = 1
            Else
                Check1.Value = 0
            End If
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_CARTES)
        If IsNull(VntTempo) Then
            Check2.Value = False
        Else
            If (CBool(VntTempo) = True) Then
                Check2.Value = 1
            Else
                Check2.Value = 0
            End If
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_CARTES)
        If IsNull(VntTempo) Then
            Check3.Value = False
        Else
            If (CBool(VntTempo) = True) Then
                Check3.Value = 1
            Else
                Check3.Value = 0
            End If
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_CARTES)
        If IsNull(VntTempo) Then
            Check4.Value = 0
        Else
            If (CBool(VntTempo) = True) Then
                Check4.Value = 1
                M_bSnmpOri = True
            Else
                Check4.Value = 0
                M_bSnmpOri = False
            End If
        End If
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_CARTES)
        If IsNull(VntTempo) Then
            M_usEvt = 0
        Else
            M_usEvt = CInt(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_CARTES)
        If IsNull(VntTempo) Then
            usIDTypeCarte = 0
        Else
            'Memoriser l'ID Type carte
            usIDTypeCarte = CLng(VntTempo)
        End If
    End If
    'rechercher le type carte par rapport à l'ID
    'Texte = "SELECT " & COL_TYPE_TYPECARTES & " FROM " & TABLE_TYPECARTES _
    '        & " WHERE " & COL_ID_TYPECARTES & " = " & usIDTypeCarte
    'Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    'G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    'cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    Texte = "SELECT " & COL_TYPECARD_NAME & " FROM " & TDB_TYPECARD _
            & " WHERE " & COL_TYPECARD_ID & " = " & usIDTypeCarte
    Set rs = G_DbDevioStudio.OpenRecordset(Texte)
    cpt = rs.RecordCount
    
    If (cpt > 0) Then
        'G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        'VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_TYPECARTES)
        rs.MoveLast
        VntTempo = rs(COL_TYPECARD_NAME)
        If IsNull(VntTempo) Then
            ComboType.Text = CHAINE_VIDE
        Else
            ComboType.Text = CStr(VntTempo)
        End If
    End If
End Sub
