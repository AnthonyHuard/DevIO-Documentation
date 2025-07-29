VERSION 5.00
Begin VB.Form frmUF 
   BorderStyle     =   3  'Fixed Dialog
   Caption         =   "Form1"
   ClientHeight    =   4695
   ClientLeft      =   2145
   ClientTop       =   510
   ClientWidth     =   8685
   FillColor       =   &H00808080&
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   LockControls    =   -1  'True
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   4695
   ScaleWidth      =   8685
   ShowInTaskbar   =   0   'False
   StartUpPosition =   1  'CenterOwner
   Tag             =   "5273"
   WhatsThisHelp   =   -1  'True
   Begin VB.Frame Frame1 
      Caption         =   "Frame1"
      Height          =   1215
      Left            =   225
      TabIndex        =   11
      Top             =   3255
      Width           =   8175
      Begin VB.CheckBox Check4 
         Caption         =   "Check4"
         Height          =   375
         Left            =   6480
         TabIndex        =   20
         Top             =   480
         Width           =   1455
      End
      Begin VB.TextBox chValeurDem 
         BackColor       =   &H80000003&
         Height          =   285
         Left            =   6720
         TabIndex        =   19
         Top             =   480
         Width           =   1095
      End
      Begin VB.CheckBox Check3 
         Caption         =   "Check3"
         Height          =   375
         Left            =   4600
         TabIndex        =   18
         Top             =   480
         Width           =   1455
      End
      Begin VB.CheckBox Check2 
         Caption         =   "Check2"
         Height          =   375
         Left            =   2720
         TabIndex        =   17
         Top             =   480
         Width           =   1455
      End
      Begin VB.CheckBox Check1 
         Caption         =   "Check1"
         Height          =   375
         Left            =   840
         TabIndex        =   16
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
         TabIndex        =   15
         Top             =   480
         Width           =   1095
      End
      Begin VB.OptionButton Option3 
         Caption         =   "Option3"
         Height          =   375
         Left            =   4560
         TabIndex        =   14
         Top             =   480
         Width           =   1815
      End
      Begin VB.OptionButton Option2 
         Caption         =   "Option2"
         Height          =   375
         Left            =   2580
         TabIndex        =   13
         Top             =   480
         Width           =   1455
      End
      Begin VB.OptionButton Option1 
         Caption         =   "Option1"
         Height          =   375
         Left            =   600
         TabIndex        =   12
         Top             =   480
         Width           =   1455
      End
   End
   Begin VB.CommandButton BtDemarrage 
      Caption         =   "dem"
      Height          =   375
      Left            =   6705
      TabIndex        =   8
      Tag             =   "5013"
      Top             =   1815
      Width           =   1455
   End
   Begin VB.CommandButton BtEvt 
      Caption         =   "evt"
      Height          =   375
      Left            =   5145
      TabIndex        =   7
      Tag             =   "5012"
      Top             =   1815
      Width           =   1455
   End
   Begin VB.CommandButton BtDoc 
      BackColor       =   &H00C0C0C0&
      Caption         =   "doc"
      Height          =   375
      Left            =   465
      TabIndex        =   4
      Tag             =   "5014"
      Top             =   1815
      Width           =   1455
   End
   Begin VB.CommandButton BtInterv 
      Caption         =   "interv"
      Height          =   375
      Left            =   2040
      TabIndex        =   5
      Tag             =   "5015"
      Top             =   1815
      Width           =   1455
   End
   Begin VB.CommandButton BtAbonne 
      Caption         =   "abonne"
      Height          =   375
      Left            =   3585
      TabIndex        =   6
      Tag             =   "5011"
      Top             =   1815
      Width           =   1455
   End
   Begin VB.CommandButton BtValider 
      Caption         =   "Valider"
      Height          =   375
      Left            =   5145
      TabIndex        =   2
      Tag             =   "5017"
      Top             =   2400
      Width           =   1455
   End
   Begin VB.CommandButton BtAnnuler 
      BackColor       =   &H00C0C0C0&
      Caption         =   "Annuler"
      DownPicture     =   "frmUF.frx":0000
      Height          =   375
      Left            =   6705
      TabIndex        =   3
      Tag             =   "5018"
      Top             =   2415
      Width           =   1455
   End
   Begin VB.TextBox ChDescription 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   2160
      TabIndex        =   1
      Top             =   960
      Width           =   6255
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
      TabIndex        =   9
      Tag             =   "5006"
      Top             =   480
      Width           =   1455
   End
   Begin VB.Line Line5 
      BorderWidth     =   2
      X1              =   465
      X2              =   5145
      Y1              =   2775
      Y2              =   2775
   End
   Begin VB.Line Line1 
      BorderColor     =   &H00E0E0E0&
      X1              =   225
      X2              =   8385
      Y1              =   2895
      Y2              =   2895
   End
   Begin VB.Line Line4 
      BorderColor     =   &H00E0E0E0&
      X1              =   8385
      X2              =   8385
      Y1              =   1575
      Y2              =   2895
   End
   Begin VB.Line Line3 
      BorderColor     =   &H00808080&
      X1              =   225
      X2              =   225
      Y1              =   1575
      Y2              =   2895
   End
   Begin VB.Line Line2 
      BorderColor     =   &H00808080&
      X1              =   225
      X2              =   8385
      Y1              =   1575
      Y2              =   1575
   End
   Begin VB.Label LabDescription 
      Caption         =   "Label1"
      Height          =   255
      Left            =   480
      TabIndex        =   10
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
      Left            =   225
      Top             =   1575
      Width           =   8175
   End
End
Attribute VB_Name = "frmUF"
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
    G_TabProjets(G_IndProjetSelect).szNomUF = CHAINE_VIDE
    Unload Me
End Sub


Private Sub BtDoc_Click()
    'appel de la liste des docs de cet elts
    G_TabProjets(G_IndProjetSelect).usIDXEntite = M_usID
    FrmListeDoc.Show vbModal
End Sub

Private Sub BtEvt_Click()
    Me.Height = 5070
    Call FctBtEvt(Me, M_usID, M_usEvt, M_bEvt, M_bVerifValEvt)
End Sub
Private Sub BtDemarrage_Click()
    Me.Height = 5070
    Call FctBtDemarrage(Me, M_usID, M_usDem, M_dValInit, M_bEvt)
End Sub
Private Sub BtAbonne_Click()
    Me.Height = 5070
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
Dim MnemoVar As String
Dim TypeVar As Integer
Dim Formule As String
Dim Retour As Integer
Dim bConstuit As Boolean
Dim lNumType As Long
Dim lIDSnmp  As Long
Dim szAdrSnmp  As String
Dim usIdUF As Long

    fMainForm.sbStatusBar.Panels(4).Visible = True

    Retour = 0
    'verifier si le champ mnemo est renseigné
    If (ChMnemo.Text <> CHAINE_VIDE) Then
        'verifier si le champ mnemo ne comporte pas de carac interdit
        chTmp = ChMnemo.Text
        lng = Len(chTmp)
        If (VerifCaracMnemo(chTmp, lng)) Then
            ' verifier que le mnemo est unique
            If (VerifMnemoUniqueBD(ChMnemo.Text, M_usID, ID_ENTITE_UF)) Then
                'attention lorsque l'on cree la table dynamiquement
                ' les champs de text ne peuvent être vide
                'If (chDescription.Text = CHAINE_VIDE) Then
                '    chDescription.Text = " "
                'End If
                
                G_TabProjets(G_IndProjetSelect).szNomUF = ChMnemo.Text
                'si existant
                If (M_usID > 0) Then
                    'maj de la table
                    Texte = "SELECT * FROM " & TABLE_UF & " WHERE " _
                            & COL_ID_UF & "= " & M_usID
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If cpt > 0 Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        G_TabProjets(G_IndProjetSelect).RstProjet.Edit
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_UF) = ChMnemo.Text
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_UF) = ChDescription.Text
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_UF) = Check1.Value
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_UF) = Check2.Value
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_UF) = Check3.Value
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_UF) = Check4.Value
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_UF) = M_usEvt
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEM_UF) = M_usDem
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEMVALINIT_UF) = M_dValInit
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_UF) = G_TabProjets(G_IndProjetSelect).lIDEq
                        G_TabProjets(G_IndProjetSelect).RstProjet.Update
                        
                        'maj dico
                        M_InfoDico.szDescription = ChDescription.Text
                        M_InfoDico.szMnemo = ChMnemo.Text
                        M_InfoDico.bSnmp = Check4.Value
                        M_InfoDico.lNumBloc = 0
                        M_InfoDico.lNumTypeInterne = M_usID
                        M_InfoDico.lNumEq = G_TabProjets(G_IndProjetSelect).lIDEq
                        
                        Retour = MajInfoDico(M_InfoDico, False)
                    End If
                    
                Else
                    'recuperer le Id du dernier uf
                    'Texte = "Select * from " & TABLE_UF
                    'Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    'G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    'cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    'If (cpt > 0) Then
                    '    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    '    usIdUF = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_UF)
                    '    G_TabProjets(G_IndProjetSelect).RstProjet.Close
                    '    usIdUF = usIdUF + 1
                    'Else
                    '    usIdUF = 1
                    'End If
                    
                    usIdUF = SearchFirstFreeIndexTable(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_UF, COL_ID_UF, 1)
                    
                    'On enregistre le nouveau
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_UF)
                    G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_UF) = usIdUF
                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_UF) = ChMnemo.Text
                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_UF) = ChDescription.Text
                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_UF) = Check1.Value
                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_UF) = Check2.Value
                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_UF) = Check3.Value
                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_UF) = Check4.Value
                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_UF) = M_usEvt
                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEM_UF) = M_usDem
                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEMVALINIT_UF) = M_dValInit
                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_UF) = G_TabProjets(G_IndProjetSelect).lIDEq
                    G_TabProjets(G_IndProjetSelect).RstProjet.Update
                    'Maj dans la table
                
                    '=========================================
                    'Maj DICO
                    M_InfoDico.bSnmp = Check4.Value
                    M_InfoDico.lNumBloc = 0
                    M_InfoDico.lNumTypeInterne = usIdUF
                    
                    M_InfoDico.szMnemo = ChMnemo.Text
                    M_InfoDico.szDescription = ChDescription.Text
                    M_InfoDico.usType = DEVIO_GROUP
                    M_InfoDico.lNumEq = G_TabProjets(G_IndProjetSelect).lIDEq
                    If (RechercheIndiceDico(M_InfoDico)) Then
                        Retour = MajInfoDico(M_InfoDico, True)
                    Else
                        Retour = MajInfoDico(M_InfoDico, False)
                    End If
                    '=========================================
                    
                End If
                
                'maj bd bin
                Retour = MajBDBinUF(M_InfoDico)
                
                'si type snmp
                If (Check4.Value = 1) Then
                    If (M_usID > 0) Then
                        lNumType = M_usID
                    Else
                        lNumType = usIdUF
                    End If
                    'si nouveau SNMP
                    If (M_bSnmpOri = False) Then
                        'recup l ID Snmp
                        lIDSnmp = RecupIDSnmp()
                        
                        'affectation de l'adr snmp
                        szAdrSnmp = CStr(lIDSnmp)
                                    
                        Call MajTableSnmp(lNumType, DEVIO_GROUP, szAdrSnmp)
                        M_bSnmpOri = True
                    End If
                Else
                    'si existant
                    If (M_usID > 0) Then
                        Call SupprimeAdrSnmp(M_usID, DEVIO_GROUP)
                        M_bSnmpOri = False
                    End If
                End If
                
                Call IncrementeVersion
                Unload Me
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
        Call objHelp.Show(App.HelpFile, "W1", 77)
        
        'Destruction de l'objet
        Set objHelp = Nothing
    End If
    'si c'est la touche ECHAP on ferme la fenetre
    If (KeyCode = vbKeyEscape) Then
        Unload Me
    End If
    If (KeyCode = vbKeyReturn) Then
        If (BtValider.Enabled = True) Then
            'si version exploitation modif impossible
            If (G_usFctDevioStudio <> FCT_EXPLOITATION) Then
               BtValider_Click
            End If
        End If
    End If

End Sub

Private Sub Form_Load()
Dim imgX As ListImage
  
    'limite des champs
    ChMnemo.MaxLength = MAX_CAR_MNEMO
    ChDescription.MaxLength = MAX_CAR_DESCRIPTION
 
    'association de l'icone avec celui de l'arbre
    Set imgX = imIcones.Item(16)
    Me.Icon = imgX.Picture
    Me.Width = 8805
    Me.Height = 3525
    DllLoadResStrings Me
    BtAbonne.Enabled = True
    BtEvt.Enabled = True
    BtDemarrage.Enabled = False
    BtDoc.Enabled = True
    BtInterv.Enabled = True
    
    ChValeurEvt.Text = 1
    chValeurDem.Text = 0
    
    'affectation de l'ID entite
    G_TabProjets(G_IndProjetSelect).usIDEntite = ID_ENTITE_UF
    
    'disponibilite SNMP
    Me.Check4.Enabled = EnableCheckSNMP(G_TabProjets(G_IndProjetSelect).DbProjet, G_TabProjets(G_IndProjetSelect).lIDEq)
    
    '@@@@@@@@@ suivant l'id de l'entite
    M_usID = G_TabProjets(G_IndProjetSelect).lIDUF
    'si existant
    If (M_usID > 0) Then
        Call RenseigneParam(M_usID)
        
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
        Me.ChValeurEvt.Text = DEVIO_GROUP
        
    End If
    
    'si version exploitation modif impossible
    If (G_usFctDevioStudio = FCT_EXPLOITATION) Then
        Me.BtValider.Enabled = False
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
    Texte = "SELECT * " & " FROM " & TABLE_UF _
            & " WHERE " & COL_ID_UF & " = " & usID
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_UF)
        If IsNull(VntTempo) Then
            ChMnemo.Text = CHAINE_VIDE
        Else
            ChMnemo.Text = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_UF)
        If IsNull(VntTempo) Then
            ChDescription.Text = CHAINE_VIDE
        Else
            ChDescription.Text = CStr(VntTempo)
        End If
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_UF)
        If IsNull(VntTempo) Then
            Check1.Value = 0
        Else
            If (CBool(VntTempo) = True) Then
                Check1.Value = 1
            Else
                Check1.Value = 0
            End If
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_UF)
        If IsNull(VntTempo) Then
            Check2.Value = False
        Else
            If (CBool(VntTempo) = True) Then
                Check2.Value = 1
            Else
                Check2.Value = 0
            End If
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_UF)
        If IsNull(VntTempo) Then
            Check3.Value = False
        Else
            If (CBool(VntTempo) = True) Then
                Check3.Value = 1
            Else
                Check3.Value = 0
            End If
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_UF)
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
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_UF)
        If IsNull(VntTempo) Then
            M_usEvt = 0
        Else
            M_usEvt = CInt(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEM_UF)
        If IsNull(VntTempo) Then
            M_usDem = 0
        Else
            M_usDem = CInt(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEMVALINIT_UF)
        If IsNull(VntTempo) Then
            M_dValInit = 0
        Else
            M_dValInit = CDbl(VntTempo)
        End If
    End If
End Sub

