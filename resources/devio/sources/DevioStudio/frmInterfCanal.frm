VERSION 5.00
Object = "{F9043C88-F6F2-101A-A3C9-08002B2F49FB}#1.2#0"; "COMDLG32.OCX"
Begin VB.Form frmInterfCanal 
   BorderStyle     =   3  'Fixed Dialog
   Caption         =   "Form1"
   ClientHeight    =   6135
   ClientLeft      =   45
   ClientTop       =   330
   ClientWidth     =   8685
   FillColor       =   &H00808080&
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   LockControls    =   -1  'True
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   6135
   ScaleWidth      =   8685
   ShowInTaskbar   =   0   'False
   StartUpPosition =   1  'CenterOwner
   Tag             =   "5043"
   WhatsThisHelp   =   -1  'True
   Begin MSComDlg.CommonDialog OuvertureFichier 
      Left            =   7305
      Top             =   2415
      _ExtentX        =   847
      _ExtentY        =   847
      _Version        =   393216
   End
   Begin VB.CommandButton BTChemin 
      Caption         =   "..."
      Height          =   255
      Left            =   7200
      TabIndex        =   4
      Top             =   2040
      Width           =   735
   End
   Begin VB.Frame Frame1 
      Caption         =   "Frame1"
      Height          =   1215
      Left            =   210
      TabIndex        =   18
      Top             =   4770
      Width           =   8175
      Begin VB.CheckBox Check4 
         Caption         =   "Check4"
         Height          =   375
         Left            =   6570
         TabIndex        =   27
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
         Left            =   4660
         TabIndex        =   25
         Top             =   480
         Width           =   1455
      End
      Begin VB.CheckBox Check2 
         Caption         =   "Check2"
         Height          =   375
         Left            =   2750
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
      Left            =   6690
      TabIndex        =   12
      Tag             =   "5013"
      Top             =   3330
      Width           =   1455
   End
   Begin VB.CommandButton BtEvt 
      Caption         =   "evt"
      Height          =   375
      Left            =   5145
      TabIndex        =   11
      Tag             =   "5012"
      Top             =   3315
      Width           =   1455
   End
   Begin VB.CommandButton BtDoc 
      BackColor       =   &H00C0C0C0&
      Caption         =   "doc"
      Height          =   375
      Left            =   450
      TabIndex        =   8
      Tag             =   "5014"
      Top             =   3330
      Width           =   1455
   End
   Begin VB.CommandButton BtInterv 
      Caption         =   "interv"
      Height          =   375
      Left            =   2010
      TabIndex        =   9
      Tag             =   "5015"
      Top             =   3330
      Width           =   1455
   End
   Begin VB.CommandButton BtAbonne 
      Caption         =   "abonne"
      Height          =   375
      Left            =   3570
      TabIndex        =   10
      Tag             =   "5011"
      Top             =   3330
      Width           =   1455
   End
   Begin VB.CommandButton BtValider 
      Caption         =   "Valider"
      Height          =   375
      Left            =   5130
      TabIndex        =   6
      Tag             =   "5017"
      Top             =   3930
      Width           =   1455
   End
   Begin VB.CommandButton BtAnnuler 
      BackColor       =   &H00C0C0C0&
      Caption         =   "Annuler"
      DownPicture     =   "frmInterfCanal.frx":0000
      Height          =   375
      Left            =   6690
      TabIndex        =   7
      Tag             =   "5018"
      Top             =   3930
      Width           =   1455
   End
   Begin VB.TextBox ChArg 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   2040
      TabIndex        =   5
      Top             =   2520
      Width           =   4815
   End
   Begin VB.TextBox ChExe 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   2040
      TabIndex        =   3
      Top             =   2040
      Width           =   4815
   End
   Begin VB.ComboBox ComboType 
      BackColor       =   &H00FFFFFF&
      Height          =   315
      Left            =   2040
      Style           =   2  'Dropdown List
      TabIndex        =   1
      Top             =   1440
      Width           =   1695
   End
   Begin VB.TextBox ChDescription 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   2040
      TabIndex        =   2
      Top             =   960
      Width           =   5895
   End
   Begin VB.TextBox ChMnemo 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   2040
      TabIndex        =   0
      Top             =   480
      Width           =   2655
   End
   Begin VB.Label LabelLink 
      Caption         =   "LabelLink"
      Height          =   375
      Left            =   3840
      TabIndex        =   28
      Top             =   1440
      Width           =   4575
   End
   Begin VB.Label LabMnemo 
      Caption         =   "Label1"
      Height          =   255
      Left            =   360
      TabIndex        =   13
      Tag             =   "5006"
      Top             =   480
      Width           =   1455
   End
   Begin VB.Line Line5 
      BorderWidth     =   2
      X1              =   450
      X2              =   5130
      Y1              =   4290
      Y2              =   4290
   End
   Begin VB.Line Line1 
      BorderColor     =   &H00E0E0E0&
      X1              =   210
      X2              =   8370
      Y1              =   4410
      Y2              =   4410
   End
   Begin VB.Line Line4 
      BorderColor     =   &H00E0E0E0&
      X1              =   8370
      X2              =   8370
      Y1              =   3090
      Y2              =   4410
   End
   Begin VB.Line Line3 
      BorderColor     =   &H00808080&
      X1              =   210
      X2              =   210
      Y1              =   3090
      Y2              =   4410
   End
   Begin VB.Line Line2 
      BorderColor     =   &H00808080&
      X1              =   210
      X2              =   8370
      Y1              =   3090
      Y2              =   3090
   End
   Begin VB.Label Label2 
      Caption         =   "Label1"
      Height          =   255
      Left            =   360
      TabIndex        =   17
      Tag             =   "5040"
      Top             =   2520
      Width           =   1455
   End
   Begin VB.Label Label1 
      Caption         =   "Label1"
      Height          =   255
      Left            =   360
      TabIndex        =   16
      Tag             =   "5039"
      Top             =   2040
      Width           =   1455
   End
   Begin VB.Label LabType 
      Caption         =   "Label1"
      Height          =   255
      Left            =   360
      TabIndex        =   15
      Tag             =   "5604"
      Top             =   1440
      Width           =   1455
   End
   Begin VB.Label LabDescription 
      Caption         =   "Label1"
      Height          =   255
      Left            =   360
      TabIndex        =   14
      Tag             =   "5007"
      Top             =   960
      Width           =   1455
   End
   Begin VB.Shape Shape1 
      BackColor       =   &H0000FF00&
      BorderColor     =   &H00000000&
      FillColor       =   &H00E0E0E0&
      FillStyle       =   0  'Solid
      Height          =   1335
      Left            =   210
      Top             =   3105
      Width           =   8175
   End
End
Attribute VB_Name = "frmInterfCanal"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Const HEIGHT_MORE = 6600

Dim M_bEvt As Boolean
Dim M_usEvt As Integer
Dim M_usDem As Integer
Dim M_dValInit As Double
Dim M_TabType() As TableType
Dim M_usID As Long
Dim M_bVerifValEvt As Boolean
Dim M_bSnmpOri  As Boolean
Dim M_InfoDico As INFO_DICO

Dim szDesc() As String


Private Sub BtAnnuler_Click()
    G_TabProjets(G_IndProjetSelect).szNomInterfCanal = CHAINE_VIDE
    Unload Me
End Sub

Private Sub BtChemin_Click()
    
    On Error Resume Next
    OuvertureFichier.Flags = cdlOFNHideReadOnly Or cdlOFNExplorer
    OuvertureFichier.CancelError = True
       
    OuvertureFichier.DialogTitle = DllLoadResString(CLng(5041))
    
    'OuvertureFichier.Filter = "*.exe"
    OuvertureFichier.DefaultExt = EXT_EXE
    OuvertureFichier.Filter = "DevIOIC (*.exe)|DevIOIC*.exe"
    
    If OuvertureFichier.InitDir = "" Then
        OuvertureFichier.InitDir = App.Path
    End If
    
    'OuvertureFichier.FileName = "DevioIC*"
    OuvertureFichier.ShowOpen
    
    If Err = cdlCancel Then Exit Sub
    'ChExe.Text = OuvertureFichier.FileName
    ChExe.Text = OuvertureFichier.FileTitle
    
End Sub

Private Sub BtDoc_Click()
    'appel de la liste des docs de cet elts
    G_TabProjets(G_IndProjetSelect).usIDXEntite = M_usID
    FrmListeDoc.Show vbModal
End Sub

Private Sub BtEvt_Click()
    Me.Height = HEIGHT_MORE
    Call FctBtEvt(Me, M_usID, M_usEvt, M_bEvt, M_bVerifValEvt)
End Sub
Private Sub BtAbonne_Click()
    Me.Height = HEIGHT_MORE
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
Dim rs As Recordset

    fMainForm.sbStatusBar.Panels(4).Visible = True

    'verifier si le champ mnemo est renseigné
    If (ChMnemo.Text <> CHAINE_VIDE) Then
        'verifier si le champ mnemo ne comporte pas de carac interdit
        chTmp = ChMnemo.Text
        lng = Len(chTmp)
        If (VerifCaracMnemo(chTmp, lng)) Then
            ' verifier que le mnemo est unique
            If (VerifMnemoUniqueBD(ChMnemo.Text, M_usID, ID_ENTITE_INTERFCANAL)) Then
            
                'verifier qu'un type est select.
                If (ComboType.Text <> CHAINE_VIDE) Then
                
                    G_TabProjets(G_IndProjetSelect).szNomInterfCanal = ChMnemo.Text
                    'retrouver l'ID Type
                    'Texte = "SELECT " & COL_ID_TYPEINTERFCANAL & " FROM " & TABLE_TYPEINTERFCANAL _
                    '        & " WHERE " & COL_TYPE_TYPEINTERFCANAL & " = '" & ComboType.Text & "'"
                    'Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    'G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    'cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    Texte = "SELECT " & COL_TYPELINKIC_ID & " FROM " & TDB_TYPELINKIC _
                            & " WHERE " & COL_TYPELINKIC_NAME & " = '" & ComboType.Text & "'"
                    'Set rs = G_DbDevioStudio.OpenRecordset(Texte)
                    Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = rs.RecordCount
                    
                    If (cpt > 0) Then
                        'G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        'IDType = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_TYPEINTERFCANAL)
                        rs.MoveLast
                        IDType = rs(COL_TYPELINKIC_ID)
                    End If
                    
                    'si existant
                    If (M_usID > 0) Then
                        'maj de la table
                        Texte = "SELECT * FROM " & TABLE_INTERFCANAL & " WHERE " _
                                & COL_ID_INTERFCANAL & "= " & M_usID
                        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                        If cpt > 0 Then
                            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                            G_TabProjets(G_IndProjetSelect).RstProjet.Edit
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_INTERFCANAL) = ChMnemo.Text
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_INTERFCANAL) = ChDescription.Text
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_FICHIER_INTERFCANAL) = ChExe.Text
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARG_INTERFCANAL) = ChArg.Text
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_INTERFCANAL) = Check1.Value
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_INTERFCANAL) = Check2.Value
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_INTERFCANAL) = Check3.Value
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_INTERFCANAL) = Check4.Value
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_INTERFCANAL) = M_usEvt
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_INTERFCANAL) = IDType
                            G_TabProjets(G_IndProjetSelect).RstProjet.Update
                            
                            'maj dico
                            M_InfoDico.szDescription = ChDescription.Text
                            M_InfoDico.szMnemo = ChMnemo.Text
                            M_InfoDico.bSnmp = Me.Check4.Value
                            M_InfoDico.lNumBloc = 0
                            M_InfoDico.lNumTypeInterne = M_usID
                            Retour = MajInfoDico(M_InfoDico, False)
                            
                        End If
                        
                    Else
                        'On enregistre le nouveau
                        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_INTERFCANAL)
                        G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_INTERFCANAL) = ChMnemo.Text
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_INTERFCANAL) = ChDescription.Text
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_FICHIER_INTERFCANAL) = ChExe.Text
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARG_INTERFCANAL) = ChArg.Text
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_INTERFCANAL) = Check1.Value
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_INTERFCANAL) = Check2.Value
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_INTERFCANAL) = Check3.Value
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_INTERFCANAL) = Check4.Value
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_INTERFCANAL) = M_usEvt
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_INTERFCANAL) = IDType
                        'Maj dans la table
                        G_TabProjets(G_IndProjetSelect).RstProjet.Update
                        
                        '=========================================
                        'Maj DICO
                        'recupere le nouveau id
                        Texte = "SELECT " & COL_ID_INTERFCANAL & " FROM " & TABLE_INTERFCANAL & " WHERE " _
                                & COL_MNEMO_INTERFCANAL & "='" & ChMnemo.Text & "'"
                        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                        If (cpt > 0) Then
                            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_INTERFCANAL)
                            If IsNull(VntTempo) Then
                                lNumType = 0
                            Else
                                lNumType = CLng(VntTempo)
                            End If
                        End If
                        
                        M_InfoDico.bSnmp = Check4.Value
                        M_InfoDico.lNumBloc = 0
                        M_InfoDico.lNumTypeInterne = lNumType
                        
                        M_InfoDico.szMnemo = ChMnemo.Text
                        M_InfoDico.szDescription = ChDescription.Text
                        M_InfoDico.usType = DEVIO_CHANNEL_INTERFACE
                        M_InfoDico.lNumEq = 0
                        If (RechercheIndiceDico(M_InfoDico)) Then
                            Retour = MajInfoDico(M_InfoDico, True)
                        Else
                            Retour = MajInfoDico(M_InfoDico, False)
                        End If
                        '=========================================
                        
                    End If
                    'maj de la bd bin
                    Retour = MajBDBinInterfCanal(M_InfoDico)
                    
                    'mise a jour de la liste view
                    G_TabProjets(G_IndProjetSelect).frmD.MajListeInterfCanal
                    'si type snmp
                    If (Check4.Value = 1) Then
                        If (M_usID > 0) Then
                            lNumType = M_usID
                        Else
                            'recupere le nouveau id
                            Texte = "SELECT " & COL_ID_INTERFCANAL & " FROM " & TABLE_INTERFCANAL & " WHERE " _
                                    & COL_MNEMO_INTERFCANAL & "='" & ChMnemo.Text & "'"
                            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                            If (cpt > 0) Then
                                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_INTERFCANAL)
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
                                        
                            Call MajTableSnmp(lNumType, DEVIO_CHANNEL_INTERFACE, szAdrSnmp)
                            M_bSnmpOri = True
                        End If
                    Else
                        'si existant
                        If (M_usID > 0) Then
                            Call SupprimeAdrSnmp(M_usID, DEVIO_CHANNEL_INTERFACE)
                            M_bSnmpOri = False
                        End If
                    End If
                    
                    Call IncrementeVersion
                    
                    Unload Me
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
    
End Sub

Private Sub ChValeurEvt_Change()
    Call FctChValeurEvt_Change(Me, M_usEvt, M_bVerifValEvt)
End Sub
Private Sub chValeurDem_Change()
    Call FctchValeurDem_Change(Me, M_dValInit)
End Sub

Private Sub ComboType_Click()
    'de 1 a n donc si -1(pas de selection): chaine vide
    Me.LabelLink.Caption = szDesc(Me.ComboType.ListIndex + 1)
End Sub

Private Sub Form_KeyDown(KeyCode As Integer, Shift As Integer)
    Dim objHelp As CHelp
    If (KeyCode = vbKeyF1) Then
        'Créer un objet de la classe CHelp
        Set objHelp = New CHelp
        
        'Appel de la méthode show avec tous ses arguments
        '@@ BG attention mettre la propriete WhatsThisHelp de la fenetre a TRUE
        Call objHelp.Show(App.HelpFile, "W1", 76)
        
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
    ' chgt vu avec Eric D le 4/04/03
    'ChMnemo.MaxLength = MAX_CAR_MNEMO
    ChMnemo.MaxLength = MAX_CAR_MNEMO_APIRIC
    ChDescription.MaxLength = MAX_CAR_DESCRIPTION
    ChExe.MaxLength = MAX_CAR_PATH
    ChArg.MaxLength = MAX_CAR_ARG
  
    'association de l'icone avec celui de l'arbre
    Set imgX = imIcones.Item(3)
    Me.Icon = imgX.Picture
    Me.Width = 8805
    Me.Height = 5200
    DllLoadResStrings Me
    BtAbonne.Enabled = True
    BtEvt.Enabled = True
    BtDemarrage.Enabled = False
    BtDoc.Enabled = True
    BtInterv.Enabled = True
    
    ChValeurEvt.Text = 1
    chValeurDem.Text = 0
    
    Me.LabelLink.Caption = CHAINE_VIDE
    
    'Charger la combo box type
    'Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    'G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_TYPEINTERFCANAL)
    'cptType = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    'Set rs = G_DbDevioStudio.OpenRecordset("SELECT * FROM " & TDB_TYPELINKIC & " ORDER BY " & COL_TYPELINKIC_ORDER)
    Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset("SELECT * FROM " & TDB_TYPELINKIC & " ORDER BY " & COL_TYPELINKIC_ORDER)
    cptType = rs.RecordCount
    
    If (cptType > 0) Then
        'G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        'cptType = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        'G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        rs.MoveLast
        cptType = rs.RecordCount
        rs.MoveFirst
        ReDim M_TabType(cptType)
        ReDim szDesc(cptType)
    End If
    
    For i = 1 To cptType
        'recupere l'id du type
        'VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_TYPEINTERFCANAL)
        VntTempo = rs(COL_TYPELINKIC_ID)
        If IsNull(VntTempo) Then
            M_TabType(i).usIdType = 0
        Else
            M_TabType(i).usIdType = CLng(VntTempo)
        End If
        'recupere le type
        'VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_TYPEINTERFCANAL)
        VntTempo = rs(COL_TYPELINKIC_NAME)
        If IsNull(VntTempo) Then
            M_TabType(i).szType = CHAINE_VIDE
        Else
            M_TabType(i).szType = CStr(VntTempo)
            ComboType.AddItem CStr(VntTempo)
        End If
        
        'recupere la description
        VntTempo = rs(COL_TYPELINKIC_DESC)
        If IsNull(VntTempo) Then
            szDesc(i) = CHAINE_VIDE
        Else
            szDesc(i) = DllLoadResString(CLng(VntTempo))
        End If
        
        'G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        rs.MoveNext
    Next i
    'affectation de l'ID entite
    G_TabProjets(G_IndProjetSelect).usIDEntite = ID_ENTITE_INTERFCANAL
    
    '@@@@@@@@@ suivant l'id de l'entite
    M_usID = G_TabProjets(G_IndProjetSelect).lIDInterfCanal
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
        Me.ChValeurEvt.Text = DEVIO_CHANNEL_INTERFACE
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
    Texte = "SELECT * " & " FROM " & TABLE_INTERFCANAL _
            & " WHERE " & COL_ID_INTERFCANAL & " = " & usID
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_INTERFCANAL)
        If IsNull(VntTempo) Then
            ChMnemo.Text = CHAINE_VIDE
        Else
            ChMnemo.Text = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_INTERFCANAL)
        If IsNull(VntTempo) Then
            ChDescription.Text = CHAINE_VIDE
        Else
            ChDescription.Text = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_FICHIER_INTERFCANAL)
        If IsNull(VntTempo) Then
            ChExe.Text = CHAINE_VIDE
        Else
            ChExe.Text = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARG_INTERFCANAL)
        If IsNull(VntTempo) Then
            ChArg.Text = CHAINE_VIDE
        Else
            ChArg.Text = CStr(VntTempo)
        End If
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_INTERFCANAL)
        If IsNull(VntTempo) Then
            Check1.Value = 0
        Else
            If (CBool(VntTempo) = True) Then
                Check1.Value = 1
            Else
                Check1.Value = 0
            End If
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_INTERFCANAL)
        If IsNull(VntTempo) Then
            Check2.Value = False
        Else
            If (CBool(VntTempo) = True) Then
                Check2.Value = 1
            Else
                Check2.Value = 0
            End If
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_INTERFCANAL)
        If IsNull(VntTempo) Then
            Check3.Value = False
        Else
            If (CBool(VntTempo) = True) Then
                Check3.Value = 1
            Else
                Check3.Value = 0
            End If
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_INTERFCANAL)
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
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_INTERFCANAL)
        If IsNull(VntTempo) Then
            M_usEvt = 0
        Else
            M_usEvt = CInt(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_INTERFCANAL)
        If IsNull(VntTempo) Then
            usIdType = 0
        Else
            'Memoriser l'ID Type carte
            usIdType = CLng(VntTempo)
        End If
    End If
    'rechercher le type carte par rapport à l'ID
    'Texte = "SELECT " & COL_TYPE_TYPEINTERFCANAL & " FROM " & TABLE_TYPEINTERFCANAL _
    '        & " WHERE " & COL_ID_TYPEINTERFCANAL & " = " & usIdType
    'Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    'G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    'cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    Texte = "SELECT " & COL_TYPELINKIC_NAME & " FROM " & TDB_TYPELINKIC _
            & " WHERE " & COL_TYPELINKIC_ID & " = " & usIdType
    'Set rs = G_DbDevioStudio.OpenRecordset(Texte)
    Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = rs.RecordCount
    
    If (cpt > 0) Then
        'G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        'VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_TYPEINTERFCANAL)
        rs.MoveLast
        VntTempo = rs(COL_TYPELINKIC_NAME)
        If IsNull(VntTempo) Then
            ComboType.Text = CHAINE_VIDE
        Else
            ComboType.Text = CStr(VntTempo)
        End If
    End If
End Sub
