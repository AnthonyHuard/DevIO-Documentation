VERSION 5.00
Object = "{3B7C8863-D78F-101B-B9B5-04021C009402}#1.2#0"; "RICHTX32.OCX"
Begin VB.Form frmScript 
   BorderStyle     =   3  'Fixed Dialog
   Caption         =   "Form1"
   ClientHeight    =   8115
   ClientLeft      =   2145
   ClientTop       =   510
   ClientWidth     =   8685
   FillColor       =   &H00808080&
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   LockControls    =   -1  'True
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   8115
   ScaleWidth      =   8685
   ShowInTaskbar   =   0   'False
   StartUpPosition =   1  'CenterOwner
   Tag             =   "5254"
   WhatsThisHelp   =   -1  'True
   Begin RichTextLib.RichTextBox RichTextBoxScript 
      Height          =   3180
      Left            =   270
      TabIndex        =   2
      Top             =   1575
      Width           =   8145
      _ExtentX        =   14367
      _ExtentY        =   5609
      _Version        =   393217
      TextRTF         =   $"frmScript.frx":0000
   End
   Begin VB.Frame Frame1 
      Caption         =   "Frame1"
      Height          =   1215
      Left            =   240
      TabIndex        =   12
      Top             =   6750
      Width           =   8175
      Begin VB.CheckBox Check4 
         Caption         =   "Check4"
         Height          =   375
         Left            =   6480
         TabIndex        =   21
         Top             =   480
         Width           =   1455
      End
      Begin VB.TextBox chValeurDem 
         BackColor       =   &H80000003&
         Height          =   285
         Left            =   6720
         TabIndex        =   20
         Top             =   480
         Width           =   1095
      End
      Begin VB.CheckBox Check3 
         Caption         =   "Check3"
         Height          =   375
         Left            =   4600
         TabIndex        =   19
         Top             =   480
         Width           =   1455
      End
      Begin VB.CheckBox Check2 
         Caption         =   "Check2"
         Height          =   375
         Left            =   2720
         TabIndex        =   18
         Top             =   480
         Width           =   1455
      End
      Begin VB.CheckBox Check1 
         Caption         =   "Check1"
         Height          =   375
         Left            =   840
         TabIndex        =   17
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
         TabIndex        =   16
         Top             =   480
         Width           =   1095
      End
      Begin VB.OptionButton Option3 
         Caption         =   "Option3"
         Height          =   375
         Left            =   4560
         TabIndex        =   15
         Top             =   480
         Width           =   1815
      End
      Begin VB.OptionButton Option2 
         Caption         =   "Option2"
         Height          =   375
         Left            =   2580
         TabIndex        =   14
         Top             =   480
         Width           =   1455
      End
      Begin VB.OptionButton Option1 
         Caption         =   "Option1"
         Height          =   375
         Left            =   600
         TabIndex        =   13
         Top             =   480
         Width           =   1455
      End
   End
   Begin VB.CommandButton BtDemarrage 
      Caption         =   "dem"
      Height          =   375
      Left            =   6735
      TabIndex        =   9
      Tag             =   "5013"
      Top             =   5310
      Width           =   1455
   End
   Begin VB.CommandButton BtEvt 
      Caption         =   "evt"
      Height          =   375
      Left            =   5160
      TabIndex        =   8
      Tag             =   "5012"
      Top             =   5310
      Width           =   1455
   End
   Begin VB.CommandButton BtDoc 
      BackColor       =   &H00C0C0C0&
      Caption         =   "doc"
      Height          =   375
      Left            =   480
      TabIndex        =   5
      Tag             =   "5014"
      Top             =   5310
      Width           =   1455
   End
   Begin VB.CommandButton BtInterv 
      Caption         =   "interv"
      Height          =   375
      Left            =   2040
      TabIndex        =   6
      Tag             =   "5015"
      Top             =   5310
      Width           =   1455
   End
   Begin VB.CommandButton BtAbonne 
      Caption         =   "abonne"
      Height          =   375
      Left            =   3600
      TabIndex        =   7
      Tag             =   "5011"
      Top             =   5310
      Width           =   1455
   End
   Begin VB.CommandButton BtValider 
      Caption         =   "Valider"
      Height          =   375
      Left            =   5160
      TabIndex        =   3
      Tag             =   "5017"
      Top             =   5880
      Width           =   1455
   End
   Begin VB.CommandButton BtAnnuler 
      BackColor       =   &H00C0C0C0&
      Caption         =   "Annuler"
      DownPicture     =   "frmScript.frx":0082
      Height          =   375
      Left            =   6720
      TabIndex        =   4
      Tag             =   "5018"
      Top             =   5910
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
      TabIndex        =   10
      Tag             =   "5006"
      Top             =   480
      Width           =   1455
   End
   Begin VB.Line Line5 
      BorderWidth     =   2
      X1              =   480
      X2              =   5160
      Y1              =   6270
      Y2              =   6270
   End
   Begin VB.Line Line1 
      BorderColor     =   &H00E0E0E0&
      X1              =   240
      X2              =   8400
      Y1              =   6390
      Y2              =   6390
   End
   Begin VB.Line Line4 
      BorderColor     =   &H00E0E0E0&
      X1              =   8400
      X2              =   8400
      Y1              =   5070
      Y2              =   6390
   End
   Begin VB.Line Line3 
      BorderColor     =   &H00808080&
      X1              =   240
      X2              =   240
      Y1              =   5070
      Y2              =   6390
   End
   Begin VB.Line Line2 
      BorderColor     =   &H00808080&
      X1              =   240
      X2              =   8400
      Y1              =   5070
      Y2              =   5070
   End
   Begin VB.Label LabDescription 
      Caption         =   "Label1"
      Height          =   255
      Left            =   480
      TabIndex        =   11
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
      Top             =   5070
      Width           =   8175
   End
End
Attribute VB_Name = "frmScript"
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
Dim M_bSnmpOri  As Boolean

Private Sub BtAnnuler_Click()
    Call ExitFctConstruitTabVarDonnees
    Unload Me
End Sub


Private Sub BtDoc_Click()
    'appel de la liste des docs de cet elts
    G_TabProjets(G_IndProjetSelect).usIDXEntite = M_usID
    FrmListeDoc.Show vbModal
End Sub

Private Sub BtEvt_Click()
    Me.Height = 8490
    Call FctBtEvt(Me, M_usID, M_usEvt, M_bEvt, M_bVerifValEvt)
End Sub
Private Sub BtDemarrage_Click()
    Me.Height = 8490
    Call FctBtDemarrage(Me, M_usID, M_usDem, M_dValInit, M_bEvt)
End Sub
Private Sub BtAbonne_Click()
    Me.Height = 8490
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
Dim usIdScript As Long

    fMainForm.sbStatusBar.Panels(4).Visible = True

    Retour = 0
    'verifier si le champ mnemo est renseigné
    If (ChMnemo.Text <> CHAINE_VIDE) Then
        'verifier si le champ mnemo ne comporte pas de carac interdit
        chTmp = ChMnemo.Text
        lng = Len(chTmp)
        If (VerifCaracMnemo(chTmp, lng)) Then
            ' verifier que le mnemo est unique
            If (VerifMnemoUniqueBD(ChMnemo.Text, M_usID, ID_ENTITE_SCRIPT)) Then
            'si la var n'existe pas encore
                If (M_usID = 0) Then
                    MnemoVar = ChMnemo.Text
                    TypeVar = DEVIO_SCRIPT
                    bConstuit = ConstruitTabVarDonneesFic(MnemoVar, TypeVar)
                        
                Else
                    MnemoVar = CHAINE_VIDE
                    TypeVar = 0
                    bConstuit = True
                End If
                If (bConstuit) Then
                    If (CreateFicScript()) Then
                        Retour = 0
                        '@@@@@ a voir
                        FicScript = G_TabProjets(G_IndProjetSelect).CheminScript _
                                    & CH_BACKSLASH & ChMnemo.Text & EXT_SCR

                        'verifie la validite de la formule
                        '@@@ Modif B.Greco 1/08/03 Pour eviter Erreur Verif Equation
                        'Retour = DevIODBVBtrVerifFormule(Formule)
                        Texte = EXEVERIFSCRIPT & " " & CH_GUILEMET & _
                                App.Path & _
                                CH_GUILEMET & " " & FICVERIFTMP & " " _
                                & CH_GUILEMET & FicScript & CH_GUILEMET
                        retVal = Shell(Texte, vbHide)
                        'on attent que le fichier soit renseigne
                        Sleep (500)
                        Retour = LectureFicEtatEq()
                        If (Retour = 0) Then
                            'attention lorsque l'on cree la table dynamiquement
                            ' les champs de text ne peuvent être vide
                            'If (chDescription.Text = CHAINE_VIDE) Then
                            '    chDescription.Text = " "
                            'End If
                            
                            'si existant
                            If (M_usID > 0) Then
                                'maj de la table
                                Texte = "SELECT * FROM " & TABLE_SCRIPT & " WHERE " _
                                        & COL_ID_SCRIPT & "= " & M_usID
                                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                                If cpt > 0 Then
                                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                                    G_TabProjets(G_IndProjetSelect).RstProjet.Edit
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_SCRIPT) = ChMnemo.Text
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_SCRIPT) = chDescription.Text
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_SCRIPT) = Check1.Value
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_SCRIPT) = Check2.Value
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_SCRIPT) = Check3.Value
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_SCRIPT) = Check4.Value
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_SCRIPT) = M_usEvt
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEM_SCRIPT) = M_usDem
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEMVALINIT_SCRIPT) = M_dValInit
                                    G_TabProjets(G_IndProjetSelect).RstProjet.Update
                                    
                                End If
                                
                            Else
                                'recuperer le Id du dernier script
                                'Texte = "Select * from " & TABLE_SCRIPT
                                'Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                                'G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                                'cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                                'If (cpt > 0) Then
                                '    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                                '    usIdScript = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_SCRIPT)
                                '    G_TabProjets(G_IndProjetSelect).RstProjet.Close
                                '    usIdScript = usIdScript + 1
                                'Else
                                '    usIdScript = 1
                                'End If
                                
                                usIdScript = SearchFirstFreeIndexTable(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_SCRIPT, COL_ID_SCRIPT, 1)
                                
                                'On enregistre le nouveau
                                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_SCRIPT)
                                G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_SCRIPT) = usIdScript
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_SCRIPT) = ChMnemo.Text
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_SCRIPT) = chDescription.Text
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_SCRIPT) = Check1.Value
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_SCRIPT) = Check2.Value
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_SCRIPT) = Check3.Value
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_SCRIPT) = Check4.Value
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_SCRIPT) = M_usEvt
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEM_SCRIPT) = M_usDem
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEMVALINIT_SCRIPT) = M_dValInit
                                G_TabProjets(G_IndProjetSelect).RstProjet.Update
                                'Maj dans la table cartes
                            End If
                            'mise a jour de la liste view
                            G_TabProjets(G_IndProjetSelect).frmD.MajListeScript
                            'si type snmp
                            If (Check4.Value = 1) Then
                                If (M_usID > 0) Then
                                    lNumType = M_usID
                                Else
                                    lNumType = usIdScript
                                End If
                                'si nouveau SNMP
                                If (M_bSnmpOri = False) Then
                                    'recup l ID Snmp
                                    lIDSnmp = RecupIDSnmp()
                                    
                                    'affectation de l'adr snmp
                                    szAdrSnmp = CStr(lIDSnmp)
                                                
                                    Call MajTableSnmp(lNumType, DEVIO_SCRIPT, szAdrSnmp)
                                    M_bSnmpOri = True
                                End If
                            Else
                                'si existant
                                If (M_usID > 0) Then
                                    Call SupprimeAdrSnmp(M_usID, DEVIO_SCRIPT)
                                    M_bSnmpOri = False
                                End If
                            End If
                                
                            Call IncrementeVersion
                                
                                'Unload Me
                            Else
                                'message d'erreur Equation
                                msg = DllLoadResString(CLng(5195))
                                titre = DllLoadResString(CLng(5001))
                                style = vbOKOnly + vbCritical
                                reponse = MsgBox(msg, style, titre)
                            End If
                        End If
                Else
                    'message d'erreur memoire
                    msg = DllLoadResString(CLng(5194))
                    titre = DllLoadResString(CLng(5001))
                    style = vbOKOnly + vbCritical
                    reponse = MsgBox(msg, style, titre)
                    ChMnemo.SetFocus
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
        Call objHelp.Show(App.HelpFile, "W1", 60)
        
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
    chDescription.MaxLength = MAX_CAR_DESCRIPTION
 
    'association de l'icone avec celui de l'arbre
    Set imgX = imIcones.Item(14)
    Me.Icon = imgX.Picture
    Me.Width = 8805
    Me.Height = 6990
    DllLoadResStrings Me
    BtAbonne.Enabled = True
    BtEvt.Enabled = True
    BtDemarrage.Enabled = False
    BtDoc.Enabled = True
    BtInterv.Enabled = True
    
    ChValeurEvt.Text = 1
    chValeurDem.Text = 0
    
    'affectation de l'ID entite
    G_TabProjets(G_IndProjetSelect).usIDEntite = ID_ENTITE_SCRIPT
    
    '@@@@@@@@@ suivant l'id de l'entite
    M_usID = G_TabProjets(G_IndProjetSelect).lIDScript
    'si existant
    If (M_usID > 0) Then
        Call RenseigneParam(M_usID)
        BtDoc.Enabled = True
        BtInterv.Enabled = True
    Else
        BtDoc.Enabled = False
        BtInterv.Enabled = False
        M_bSnmpOri = False
        Call FctInitLoadFrmEntite(Me, M_usEvt, M_bVerifValEvt)
        
        'famille par defaut
        Me.ChValeurEvt.Text = DEVIO_SCRIPT
        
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
    Texte = "SELECT * " & " FROM " & TABLE_SCRIPT _
            & " WHERE " & COL_ID_SCRIPT & " = " & usID
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_SCRIPT)
        If IsNull(VntTempo) Then
            ChMnemo.Text = CHAINE_VIDE
        Else
            ChMnemo.Text = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_SCRIPT)
        If IsNull(VntTempo) Then
            chDescription.Text = CHAINE_VIDE
        Else
            chDescription.Text = CStr(VntTempo)
        End If
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_SCRIPT)
        If IsNull(VntTempo) Then
            Check1.Value = 0
        Else
            If (CBool(VntTempo) = True) Then
                Check1.Value = 1
            Else
                Check1.Value = 0
            End If
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_SCRIPT)
        If IsNull(VntTempo) Then
            Check2.Value = False
        Else
            If (CBool(VntTempo) = True) Then
                Check2.Value = 1
            Else
                Check2.Value = 0
            End If
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_SCRIPT)
        If IsNull(VntTempo) Then
            Check3.Value = False
        Else
            If (CBool(VntTempo) = True) Then
                Check3.Value = 1
            Else
                Check3.Value = 0
            End If
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_SCRIPT)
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
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_SCRIPT)
        If IsNull(VntTempo) Then
            M_usEvt = 0
        Else
            M_usEvt = CInt(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEM_SCRIPT)
        If IsNull(VntTempo) Then
            M_usDem = 0
        Else
            M_usDem = CInt(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEMVALINIT_SCRIPT)
        If IsNull(VntTempo) Then
            M_dValInit = 0
        Else
            M_dValInit = CDbl(VntTempo)
        End If
        'charger le fichier scr
        Call ChargerScr
    End If
End Sub

Function CreateFicScript()
 Dim bRetour As Boolean

    bRetour = True
    'ouverture du fichier en ecriture pour sauvegarder le fichier script
    FicScript = G_TabProjets(G_IndProjetSelect).CheminScript _
                & CH_BACKSLASH & ChMnemo.Text & EXT_SCR

    On Error GoTo ErreurOuvFic
    Open FicScript For Output Shared As #1
    On Error GoTo 0

    'constuire le fichier
    ligne = RichTextBoxScript.Text
    Write #1, ligne

    Close #1

    GoTo Fin

ErreurOuvFic:
'Emettre un message d'erreur impossible d'ouvrir le fichier
msg = DllLoadResString(CLng(5150)) & FicScript
titre = DllLoadResString(CLng(5001))
style = vbOKOnly + vbCritical
reponse = MsgBox(msg, style, titre)
bRetour = False
Fin:
CreateFicScript = bRetour
End Function

Sub ChargerScr()
    'ouverture du fichier en lecture pour lire le fichier script
    FicScript = G_TabProjets(G_IndProjetSelect).CheminScript _
                & CH_BACKSLASH & ChMnemo.Text & EXT_SCR

    On Error GoTo ErreurOuvFic
    Open FicScript For Input Shared As #1
    On Error GoTo 0

    On Error GoTo FinNormal
    Input #1, LigneFic
    On Error GoTo 0
    RichTextBoxScript.Text = LigneFic
    
FinNormal:
    Close #1

    GoTo Fin

ErreurOuvFic:
'Emettre un message d'erreur impossible d'ouvrir le fichier
msg = DllLoadResString(CLng(5150)) & FicScript
titre = DllLoadResString(CLng(5001))
style = vbOKOnly + vbCritical
reponse = MsgBox(msg, style, titre)
bRetour = False
Fin:

End Sub


Private Sub RichTextBoxScript_DblClick()
    G_usModeListeEntite = MODE_LISTE_EQUATION
    G_szFiltreSup = CHAINE_VIDE
    G_szDonneesSel = CHAINE_VIDE
    FrmListeEntite.Show vbModal
    If (G_szDonneesSel <> CHAINE_VIDE) Then
        RichTextBoxScript.Text = RichTextBoxScript.Text & CHAINE_ESPACE & G_szDonneesSel
    End If

End Sub


Sub ExitFctConstruitTabVarDonnees()
    If (BtValider.Enabled = False) Then
        G_TabProjets(G_IndProjetSelect).bAnnulerVariable = True
        DoEvents
    Else
        DevIODBVBTRDeleteTabMemDonnees
    End If
End Sub

Private Sub ScriptControl1_Error()

End Sub
