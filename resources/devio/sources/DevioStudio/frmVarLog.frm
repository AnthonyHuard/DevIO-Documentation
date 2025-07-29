VERSION 5.00
Begin VB.Form frmVarLog 
   BorderStyle     =   3  'Fixed Dialog
   Caption         =   "Form1"
   ClientHeight    =   5655
   ClientLeft      =   2145
   ClientTop       =   405
   ClientWidth     =   8685
   FillColor       =   &H00808080&
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   5655
   ScaleWidth      =   8685
   ShowInTaskbar   =   0   'False
   StartUpPosition =   1  'CenterOwner
   Tag             =   "5100"
   WhatsThisHelp   =   -1  'True
   Begin VB.Frame FrameEquation 
      BorderStyle     =   0  'None
      Caption         =   "Frame2"
      Height          =   855
      Left            =   360
      TabIndex        =   21
      Top             =   1440
      Width           =   8055
      Begin VB.TextBox chEquation 
         BackColor       =   &H00FFFFFF&
         Height          =   285
         Left            =   1680
         TabIndex        =   23
         Top             =   0
         Width           =   4815
      End
      Begin VB.ComboBox ComboInstruction 
         Height          =   315
         Left            =   6600
         Style           =   2  'Dropdown List
         TabIndex        =   22
         Top             =   0
         Width           =   1335
      End
      Begin VB.Label Label2 
         Caption         =   "Label1"
         Height          =   255
         Left            =   0
         TabIndex        =   24
         Tag             =   "5099"
         Top             =   0
         Width           =   1455
      End
   End
   Begin VB.Frame Frame1 
      Caption         =   "Frame1"
      Height          =   1215
      Left            =   240
      TabIndex        =   11
      Top             =   4200
      Width           =   8175
      Begin VB.CheckBox Check4 
         Caption         =   "Check4"
         Height          =   375
         Left            =   6600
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
         Left            =   4680
         TabIndex        =   18
         Top             =   480
         Width           =   1455
      End
      Begin VB.CheckBox Check2 
         Caption         =   "Check2"
         Height          =   375
         Left            =   2760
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
      Left            =   6720
      TabIndex        =   8
      Tag             =   "5013"
      Top             =   2760
      Width           =   1455
   End
   Begin VB.CommandButton BtEvt 
      Caption         =   "evt"
      Height          =   375
      Left            =   5160
      TabIndex        =   7
      Tag             =   "5012"
      Top             =   2760
      Width           =   1455
   End
   Begin VB.CommandButton BtDoc 
      BackColor       =   &H00C0C0C0&
      Caption         =   "doc"
      Height          =   375
      Left            =   480
      TabIndex        =   4
      Tag             =   "5014"
      Top             =   2760
      Width           =   1455
   End
   Begin VB.CommandButton BtInterv 
      Caption         =   "interv"
      Height          =   375
      Left            =   2040
      TabIndex        =   5
      Tag             =   "5015"
      Top             =   2760
      Width           =   1455
   End
   Begin VB.CommandButton BtAbonne 
      Caption         =   "abonne"
      Height          =   375
      Left            =   3600
      TabIndex        =   6
      Tag             =   "5011"
      Top             =   2760
      Width           =   1455
   End
   Begin VB.CommandButton BtValider 
      Caption         =   "Valider"
      Height          =   375
      Left            =   5160
      TabIndex        =   2
      Tag             =   "5017"
      Top             =   3360
      Width           =   1455
   End
   Begin VB.CommandButton BtAnnuler 
      BackColor       =   &H00C0C0C0&
      Caption         =   "Annuler"
      DownPicture     =   "frmVarLog.frx":0000
      Height          =   375
      Left            =   6720
      TabIndex        =   3
      Tag             =   "5018"
      Top             =   3360
      Width           =   1455
   End
   Begin VB.TextBox ChDescription 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   2040
      TabIndex        =   1
      Top             =   960
      Width           =   6255
   End
   Begin VB.TextBox ChMnemo 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   2040
      TabIndex        =   0
      Top             =   480
      Width           =   2655
   End
   Begin VB.Label LabMnemo 
      Caption         =   "Label1"
      Height          =   255
      Left            =   360
      TabIndex        =   9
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
   Begin VB.Label LabDescription 
      Caption         =   "Label1"
      Height          =   255
      Left            =   360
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
      Left            =   240
      Top             =   2520
      Width           =   8175
   End
End
Attribute VB_Name = "frmVarLog"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Dim M_bEvt As Boolean
Dim M_usEvt As Integer
Dim M_usDem As Integer
Dim M_dValInit As Double
Dim M_usID As Long
Dim M_usIOType  As Integer
Dim M_bVerifValEvt As Boolean
Dim M_bSnmpOri  As Boolean
Dim M_bGlobal As Boolean
Dim M_InfoDico As INFO_DICO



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
    Me.Height = 6030
    Call FctBtEvt(Me, M_usID, M_usEvt, M_bEvt, M_bVerifValEvt)
End Sub
Private Sub BtDemarrage_Click()
    Me.Height = 6030
    Call FctBtDemarrage(Me, M_usID, M_usDem, M_dValInit, M_bEvt)
End Sub
Private Sub BtAbonne_Click()
    Me.Height = 6030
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
Dim TypeVar As Integer
Dim Formule As String
Dim Retour As Integer
Dim lNumType As Long
Dim lIDSnmp  As Long
Dim szAdrSnmp  As String
Dim szMnemoLong As String
Dim NomEq As String
Dim bUnload As Boolean
Dim FichierTmp As String
Dim Texte As String
Dim retVal As Long
Dim cpt As Long
Dim VntTempo As Variant
Dim msg As String, titre As String
Dim style As Long
Dim reponse As Integer

    fMainForm.sbStatusBar.Panels(4).Visible = True

    bUnload = False
    
    Retour = 0
    'verifier si le champ mnemo est renseigné
    If (ChMnemo.Text <> CHAINE_VIDE) Then
        'verifier si le champ mnemo ne comporte pas de carac interdit
        chTmp = ChMnemo.Text
        lng = Len(chTmp)
        If (VerifCaracMnemo(chTmp, lng)) Then
            ' verifier que le mnemo est unique
            If (VerifMnemoUniqueBD(ChMnemo.Text, M_usID, ID_ENTITE_VAR_LOG)) Then
                'si var eq
                If (G_TabProjets(G_IndProjetSelect).lIDEq > 0) Then
                    'rechercher dans la table eq le nom de l'eq
                    NomEq = RenseigneNomEq(G_TabProjets(G_IndProjetSelect).lIDEq)
                    szMnemoLong = G_TabProjets(G_IndProjetSelect).szNomEq & SEPARATEUR_NOMLONG & ChMnemo.Text
                Else
                    szMnemoLong = ChMnemo.Text
                End If
                
                G_TabProjets(G_IndProjetSelect).szMnemoNew = szMnemoLong
                
                If (chEquation.Text <> CHAINE_VIDE) Then
                    If chEquation.Locked = False Then
                        Formule = chEquation.Text
                        'verifie la validite de la formule
                        Call VerifEq(Formule, Retour)
                    End If
                End If
                
                If (Retour = 0) Then
                    'si var global
                    If (M_bGlobal = True) Then
                        G_TabProjets(G_IndProjetSelect).lIDEq = 0
                    End If
                    
                    'si existant
                    If (M_usID > 0) Then
                        'maj de la table
                        Texte = "SELECT * FROM " & TABLE_VARLOG & " WHERE " _
                                & COL_ID_VARLOG & "= " & M_usID
                        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                        If cpt > 0 Then
                            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                            G_TabProjets(G_IndProjetSelect).RstProjet.Edit
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_VARLOG) = ChMnemo.Text
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_VARLOG) = ChDescription.Text
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_EQUATION_VARLOG) = chEquation.Text
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_VARLOG) = Check1.value
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_VARLOG) = Check2.value
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_VARLOG) = Check3.value
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_VARLOG) = Check4.value
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_VARLOG) = M_usEvt
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEM_VARLOG) = M_usDem
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_VARLOG) = G_TabProjets(G_IndProjetSelect).lIDEq
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEMVALINIT_VARLOG) = M_dValInit
                            G_TabProjets(G_IndProjetSelect).RstProjet.Update
                            'maj dico
                            M_InfoDico.szDescription = ChDescription.Text
                            M_InfoDico.szMnemo = ChMnemo.Text
                            M_InfoDico.bSnmp = Check4.value
                            M_InfoDico.lNumBloc = 0
                            M_InfoDico.lNumTypeInterne = M_usID
                            Retour = MajInfoDico(M_InfoDico, False)
                            
                            bUnload = True

                        End If
                        
                    Else
                    
                        'On enregistre le nouveau
                        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_VARLOG)
                        G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_VARLOG) = ChMnemo.Text
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_VARLOG) = ChDescription.Text
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_EQUATION_VARLOG) = chEquation.Text
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_VARLOG) = Check1.value
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_VARLOG) = Check2.value
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_VARLOG) = Check3.value
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_VARLOG) = Check4.value
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_VARLOG) = M_usEvt
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEM_VARLOG) = M_usDem
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEMVALINIT_VARLOG) = M_dValInit
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_VARLOG) = G_TabProjets(G_IndProjetSelect).lIDEq
                        'Maj dans la table cartes
                        G_TabProjets(G_IndProjetSelect).RstProjet.Update
                        '=========================================
                        'Maj DICO
                        'rechercher un indice dans le fichier dico
                    
                        'recupere le nouveau id
                        Texte = "SELECT " & COL_ID_VARLOG & " FROM " & TABLE_VARLOG & " WHERE " _
                                & COL_MNEMO_VARLOG & "='" & ChMnemo.Text & "'" _
                                & " AND " & COL_IDEQ_VARLOG & "=" & G_TabProjets(G_IndProjetSelect).lIDEq
                        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                        If (cpt > 0) Then
                            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_VARLOG)
                            If IsNull(VntTempo) Then
                                lNumType = 0
                            Else
                                lNumType = CLng(VntTempo)
                            End If
                        End If
                        
                        M_InfoDico.bSnmp = Check4.value
                        M_InfoDico.lNumBloc = 0
                        M_InfoDico.lNumTypeInterne = lNumType
                        
                        M_InfoDico.szMnemo = ChMnemo.Text
                        M_InfoDico.szDescription = ChDescription.Text
                        M_InfoDico.usType = DEVIO_DATA_LOGICAL
                        M_InfoDico.lNumEq = G_TabProjets(G_IndProjetSelect).lIDEq
                        If (RechercheIndiceDico(M_InfoDico)) Then
                            Retour = MajInfoDico(M_InfoDico, True)
                        Else
                            Retour = MajInfoDico(M_InfoDico, False)
                        End If
                        '=========================================
                    End If
                    'maj bd bin
                    Retour = MajBDBinVarLog(M_InfoDico)
                    
                    'mise a jour de la liste view
                    G_TabProjets(G_IndProjetSelect).frmD.MajListeVarLog
                    
                    'si type snmp
                    If (Check4.value = 1) Then
                        If (M_usID > 0) Then
                            lNumType = M_usID
                        Else
                            'recupere le nouveau id
                            Texte = "SELECT " & COL_ID_VARLOG & " FROM " & TABLE_VARLOG & " WHERE " _
                                    & COL_MNEMO_VARLOG & "='" & ChMnemo.Text & "'" _
                                    & " AND " & COL_IDEQ_VARLOG & " =" & G_TabProjets(G_IndProjetSelect).lIDEq
                            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                            If (cpt > 0) Then
                                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_VARLOG)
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
                                        
                            Call MajTableSnmp(lNumType, DEVIO_DATA_LOGICAL, szAdrSnmp)
                            M_bSnmpOri = True
                        End If
                    Else
                        'si existant
                        If (M_usID > 0) Then
                            Call SupprimeAdrSnmp(M_usID, DEVIO_DATA_LOGICAL)
                            M_bSnmpOri = False
                        End If
                    End If
                    
                    Call IncrementeVersion
                    
                    'Unload Me
                Else
                    chEquation.SetFocus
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

Private Sub chEquation_DblClick()
Dim lIDEqSave As Long
Dim NomEq As String, szNomEntite As String

    G_usModeListeEntite = MODE_LISTE_EQUATION
    G_szFiltreSup = CHAINE_VIDE
    G_szDonneesSel = CHAINE_VIDE
    'recuperer le nom de l'eq
    G_TabProjets(G_IndProjetSelect).szNomEqSelectListeEntite = _
        RenseigneNomEq(G_TabProjets(G_IndProjetSelect).lIDEq)
    ' Ajout CF 19/02/07
    ' Mémorisation, si double click sur l'entité lIDEq est changé
    lIDEqSave = G_TabProjets(G_IndProjetSelect).lIDEq
    
    FrmListeEntite.Show vbModal
    
    'Restauration
    G_TabProjets(G_IndProjetSelect).lIDEq = lIDEqSave
   
    If (G_szDonneesSel <> CHAINE_VIDE) Then
        If (G_lIDEqListeEntite > 0) Then
            'recupere le nom de l'eq
            NomEq = RenseigneNomEq(G_lIDEqListeEntite)
            szNomEntite = NomEq & SEPARATEUR_NOMLONG & G_szDonneesSel
        Else
            szNomEntite = G_szDonneesSel
        End If
        
        'si debut de ligne
        If (chEquation = CHAINE_VIDE) Then
            chEquation = chEquation & szNomEntite & CHAINE_ESPACE
        Else
            chEquation = chEquation & CHAINE_ESPACE & szNomEntite & CHAINE_ESPACE
        End If
        ComboInstruction.SetFocus
    End If
End Sub

Private Sub ChValeurEvt_Change()
    Call FctChValeurEvt_Change(Me, M_usEvt, M_bVerifValEvt)
End Sub
Private Sub chValeurDem_Change()
    Call FctchValeurDem_Change(Me, M_dValInit)
End Sub

Private Sub ComboInstruction_Click()
    If (ComboInstruction.Text <> CHAINE_VIDE) Then
        'si debut de ligne
        If (chEquation = CHAINE_VIDE) Then
            chEquation = chEquation & ComboInstruction.Text & CHAINE_ESPACE
                        
        Else
            chEquation = chEquation & CHAINE_ESPACE & ComboInstruction.Text & CHAINE_ESPACE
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
        Call objHelp.Show(App.HelpFile, "W1", 66)
        
        'Destruction de l'objet
        Set objHelp = Nothing
    End If
    'si c'est la touche ECHAP on ferme la fenetre
    If (KeyCode = vbKeyEscape) Then
        Call ExitFctConstruitTabVarDonnees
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
Dim CptInstructions As Integer
Dim i As Integer
Dim VntTempo As Variant
Dim Texte As String
Dim cpt As Long
Dim Retour As Boolean

    'limite des champs
    ChMnemo.MaxLength = MAX_CAR_MNEMO
    ChDescription.MaxLength = MAX_CAR_DESCRIPTION
    chEquation.MaxLength = MAX_CAR_EQUATION
  
    'association de l'icone avec celui de l'arbre
    Set imgX = imIcones.Item(12)
    Me.Icon = imgX.Picture
    Me.Width = 8805
    Me.Height = 4455
    DllLoadResStrings Me
    BtAbonne.Enabled = True
    BtEvt.Enabled = True
    BtDemarrage.Enabled = True
    BtDoc.Enabled = True
    BtInterv.Enabled = True
    
    ChValeurEvt.Text = 1
    chValeurDem.Text = 0
    
    'affectation de l'ID entite
    G_TabProjets(G_IndProjetSelect).usIDEntite = ID_ENTITE_VAR_LOG
    
    'charge la combo liste des instructions
    Set G_RstDevioStudio = _
    G_DbDevioStudio.OpenRecordset(TABLE_INSTRUCTIONS)
    CptInstructions = G_RstDevioStudio.RecordCount
    If (CptInstructions > 0) Then
        G_RstDevioStudio.MoveLast
        CptInstructions = G_RstDevioStudio.RecordCount
        G_RstDevioStudio.MoveFirst
    End If
    For i = 1 To CptInstructions
        'recupere le mnemo
        VntTempo = G_RstDevioStudio(COL_MNEMO_INSTRUCTIONS)
        If IsNull(VntTempo) Then
        Else
            ComboInstruction.AddItem (CStr(VntTempo))
        End If
        G_RstDevioStudio.MoveNext
    Next i
    
    'renseigne le nom Eq
    If ((G_TabProjets(G_IndProjetSelect).szNomEq = CHAINE_VIDE _
        Or G_TabProjets(G_IndProjetSelect).lIDEq = 0) _
        And (G_TabProjets(G_IndProjetSelect).lIDVarLog > 0)) Then
        'recupere l'id de l'eq
        Texte = "SELECT * " & " FROM " & TABLE_VARLOG _
                & " WHERE " & COL_ID_VARLOG & " = " & G_TabProjets(G_IndProjetSelect).lIDVarLog
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If (cpt > 0) Then
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_VARLOG)
            If IsNull(VntTempo) Then
                G_TabProjets(G_IndProjetSelect).lIDEq = 0
            Else
                G_TabProjets(G_IndProjetSelect).lIDEq = CLng(VntTempo)
            End If
        End If
        'recupere le nom de l'eq
        G_TabProjets(G_IndProjetSelect).szNomEq = RenseigneNomEq(G_TabProjets(G_IndProjetSelect).lIDEq)
    End If
    
    If (G_TabProjets(G_IndProjetSelect).szNomEq <> CHAINE_VIDE) Then
        Me.Caption = Me.Caption & CHAINE_ESPACE & DllLoadResString(CLng(5072)) _
                     & CHAINE_ESPACE & G_TabProjets(G_IndProjetSelect).szNomEq
    End If
    
    'si nom eq pas renseigne alors var global
    If (G_TabProjets(G_IndProjetSelect).szNomEq <> CHAINE_VIDE) Then
        M_bGlobal = False
    Else
        M_bGlobal = True
    End If
    
    'disponibilite SNMP
    Me.Check4.Enabled = EnableCheckSNMP(G_TabProjets(G_IndProjetSelect).DbProjet, G_TabProjets(G_IndProjetSelect).lIDEq)
    
    '@@@@@@@@@ suivant l'id de l'entite
    M_usID = G_TabProjets(G_IndProjetSelect).lIDVarLog
    'si existant
    If (M_usID > 0) Then
        Call RenseigneParam(M_usID)
        M_InfoDico.szMnemo = ChMnemo.Text
        M_InfoDico.lNumEq = G_TabProjets(G_IndProjetSelect).lIDEq
        Retour = RechercheInfoDico(M_InfoDico)
        BtDoc.Enabled = True
        BtInterv.Enabled = True
        
        G_TabProjets(G_IndProjetSelect).szMnemoOld = ChMnemo.Text
        If G_TabProjets(G_IndProjetSelect).szNomEq <> "" Then
            G_TabProjets(G_IndProjetSelect).szMnemoOld = G_TabProjets(G_IndProjetSelect).szNomEq & SEPARATEUR_NOMLONG & G_TabProjets(G_IndProjetSelect).szMnemoOld
        End If
        
        'correction eventuelle
        If (Me.Check4.Enabled = False And Me.Check4.value = Checked) Then
            Me.Check4.value = Unchecked
        End If
    Else
        BtDoc.Enabled = False
        BtInterv.Enabled = False
        M_bSnmpOri = False
        Call FctInitLoadFrmEntite(Me, M_usEvt, M_bVerifValEvt)
        
        'famille par defaut
        Me.ChValeurEvt.Text = DEVIO_DATA_LOGICAL
    End If
    
    'si version exploitation modif impossible
    If (G_usFctDevioStudio = FCT_EXPLOITATION) Then
        Me.BtValider.Enabled = False
    End If
    
End Sub


Private Sub Form_Unload(Cancel As Integer)
    Call ExitFctConstruitTabVarDonnees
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
Dim cpt As Long

    'select des param pour cet indice
    Texte = "SELECT * " & " FROM " & TABLE_VARLOG _
            & " WHERE " & COL_ID_VARLOG & " = " & usID
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_VARLOG)
        If IsNull(VntTempo) Then
            ChMnemo.Text = CHAINE_VIDE
        Else
            ChMnemo.Text = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_VARLOG)
        If IsNull(VntTempo) Then
            ChDescription.Text = CHAINE_VIDE
        Else
            ChDescription.Text = CStr(VntTempo)
        End If
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EQUATION_VARLOG)
        If IsNull(VntTempo) Then
            chEquation.Text = CHAINE_VIDE
        Else
            If Mid(VntTempo, 1, Len(EXT_PSD)) = EXT_PSD Then
                chEquation.Text = VntTempo
                chEquation.Locked = True
                Me.FrameEquation.Enabled = False
            Else
                chEquation.Text = CStr(VntTempo)
            End If
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_VARLOG)
        If IsNull(VntTempo) Then
            Check1.value = 0
        Else
            If (CBool(VntTempo) = True) Then
                Check1.value = 1
            Else
                Check1.value = 0
            End If
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_VARLOG)
        If IsNull(VntTempo) Then
            Check2.value = False
        Else
            If (CBool(VntTempo) = True) Then
                Check2.value = 1
            Else
                Check2.value = 0
            End If
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_VARLOG)
        If IsNull(VntTempo) Then
            Check3.value = False
        Else
            If (CBool(VntTempo) = True) Then
                Check3.value = 1
            Else
                Check3.value = 0
            End If
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_VARLOG)
        If IsNull(VntTempo) Then
            Check4.value = False
        Else
            If (CBool(VntTempo) = True) Then
                Check4.value = 1
                M_bSnmpOri = True
            Else
                Check4.value = 0
                M_bSnmpOri = False
            End If
        End If
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_VARLOG)
        If IsNull(VntTempo) Then
            M_usEvt = 0
        Else
            M_usEvt = CInt(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEM_VARLOG)
        If IsNull(VntTempo) Then
            M_usDem = 0
        Else
            M_usDem = CInt(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEMVALINIT_VARLOG)
        If IsNull(VntTempo) Then
            M_dValInit = 0
        Else
            M_dValInit = CDbl(VntTempo)
        End If

        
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
