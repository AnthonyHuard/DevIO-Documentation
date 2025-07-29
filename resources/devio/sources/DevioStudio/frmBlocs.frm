VERSION 5.00
Begin VB.Form frmBlocs 
   BorderStyle     =   3  'Fixed Dialog
   Caption         =   "Form1"
   ClientHeight    =   6450
   ClientLeft      =   45
   ClientTop       =   330
   ClientWidth     =   8685
   FillColor       =   &H00808080&
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   LockControls    =   -1  'True
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   6450
   ScaleWidth      =   8685
   ShowInTaskbar   =   0   'False
   StartUpPosition =   1  'CenterOwner
   Tag             =   "5084"
   WhatsThisHelp   =   -1  'True
   Begin VB.CommandButton BtAide 
      Caption         =   "Aide"
      Height          =   255
      Left            =   7200
      TabIndex        =   3
      Tag             =   "5206"
      Top             =   1440
      Width           =   855
   End
   Begin VB.TextBox ChPeriode 
      Height          =   285
      Left            =   2160
      MaxLength       =   6
      TabIndex        =   5
      Top             =   2400
      Width           =   615
   End
   Begin VB.TextBox ChParam 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   2160
      TabIndex        =   4
      Top             =   1920
      Width           =   4815
   End
   Begin VB.OptionButton OptionES 
      Caption         =   "Option6"
      Height          =   255
      Left            =   6240
      TabIndex        =   8
      Tag             =   "5083"
      Top             =   2880
      Width           =   1815
   End
   Begin VB.OptionButton OptionS 
      Caption         =   "Option5"
      Height          =   255
      Left            =   3360
      TabIndex        =   7
      Tag             =   "5082"
      Top             =   2880
      Width           =   1815
   End
   Begin VB.OptionButton OptionE 
      Caption         =   "Option4"
      Height          =   255
      Left            =   480
      TabIndex        =   6
      Tag             =   "5081"
      Top             =   2880
      Width           =   1815
   End
   Begin VB.Frame Frame1 
      Caption         =   "Frame1"
      Height          =   1215
      Left            =   240
      TabIndex        =   19
      Top             =   5040
      Width           =   8175
      Begin VB.CheckBox Check4 
         Caption         =   "Check4"
         Height          =   375
         Left            =   6480
         TabIndex        =   30
         Top             =   480
         Width           =   1455
      End
      Begin VB.TextBox chValeurDem 
         BackColor       =   &H80000003&
         Height          =   285
         Left            =   6720
         TabIndex        =   27
         Top             =   480
         Width           =   1095
      End
      Begin VB.CheckBox Check3 
         Caption         =   "Check3"
         Height          =   375
         Left            =   4755
         TabIndex        =   26
         Top             =   480
         Width           =   1455
      End
      Begin VB.CheckBox Check2 
         Caption         =   "Check2"
         Height          =   375
         Left            =   2720
         TabIndex        =   25
         Top             =   480
         Width           =   1455
      End
      Begin VB.CheckBox Check1 
         Caption         =   "Check1"
         Height          =   375
         Left            =   840
         TabIndex        =   24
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
         TabIndex        =   23
         Top             =   480
         Width           =   1095
      End
      Begin VB.OptionButton Option3 
         Caption         =   "Option3"
         Height          =   375
         Left            =   4560
         TabIndex        =   22
         Top             =   480
         Width           =   1815
      End
      Begin VB.OptionButton Option2 
         Caption         =   "Option2"
         Height          =   375
         Left            =   2580
         TabIndex        =   21
         Top             =   480
         Width           =   1455
      End
      Begin VB.OptionButton Option1 
         Caption         =   "Option1"
         Height          =   375
         Left            =   600
         TabIndex        =   20
         Top             =   480
         Width           =   1455
      End
   End
   Begin VB.CommandButton BtDemarrage 
      Caption         =   "dem"
      Height          =   375
      Left            =   6720
      TabIndex        =   15
      Tag             =   "5013"
      Top             =   3600
      Width           =   1455
   End
   Begin VB.CommandButton BtEvt 
      Caption         =   "evt"
      Height          =   375
      Left            =   5160
      TabIndex        =   14
      Tag             =   "5012"
      Top             =   3600
      Width           =   1455
   End
   Begin VB.CommandButton BtDoc 
      BackColor       =   &H00C0C0C0&
      Caption         =   "doc"
      Height          =   375
      Left            =   480
      TabIndex        =   11
      Tag             =   "5014"
      Top             =   3600
      Width           =   1455
   End
   Begin VB.CommandButton BtInterv 
      Caption         =   "interv"
      Height          =   375
      Left            =   2040
      TabIndex        =   12
      Tag             =   "5015"
      Top             =   3600
      Width           =   1455
   End
   Begin VB.CommandButton BtAbonne 
      Caption         =   "abonne"
      Height          =   375
      Left            =   3600
      TabIndex        =   13
      Tag             =   "5011"
      Top             =   3600
      Width           =   1455
   End
   Begin VB.CommandButton BtValider 
      Caption         =   "Valider"
      Height          =   375
      Left            =   5160
      TabIndex        =   9
      Tag             =   "5017"
      Top             =   4200
      Width           =   1455
   End
   Begin VB.CommandButton BtAnnuler 
      BackColor       =   &H00C0C0C0&
      Caption         =   "Annuler"
      DownPicture     =   "frmBlocs.frx":0000
      Height          =   375
      Left            =   6720
      TabIndex        =   10
      Tag             =   "5018"
      Top             =   4185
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
   Begin VB.Label Label7 
      Caption         =   "Periodicité (ms) "
      Height          =   255
      Left            =   480
      TabIndex        =   29
      Tag             =   "5086"
      Top             =   2400
      Width           =   1095
   End
   Begin VB.Label Label2 
      Caption         =   "Label1"
      Height          =   255
      Left            =   480
      TabIndex        =   28
      Tag             =   "5009"
      Top             =   1920
      Width           =   1455
   End
   Begin VB.Label LabMnemo 
      Caption         =   "Label1"
      Height          =   255
      Left            =   480
      TabIndex        =   16
      Tag             =   "5006"
      Top             =   480
      Width           =   1455
   End
   Begin VB.Line Line5 
      BorderWidth     =   2
      X1              =   480
      X2              =   5160
      Y1              =   4560
      Y2              =   4560
   End
   Begin VB.Line Line1 
      BorderColor     =   &H00E0E0E0&
      X1              =   240
      X2              =   8400
      Y1              =   4680
      Y2              =   4680
   End
   Begin VB.Line Line4 
      BorderColor     =   &H00E0E0E0&
      X1              =   8400
      X2              =   8400
      Y1              =   3360
      Y2              =   4680
   End
   Begin VB.Line Line3 
      BorderColor     =   &H00808080&
      X1              =   240
      X2              =   240
      Y1              =   3360
      Y2              =   4680
   End
   Begin VB.Line Line2 
      BorderColor     =   &H00808080&
      X1              =   240
      X2              =   8400
      Y1              =   3360
      Y2              =   3360
   End
   Begin VB.Label Label1 
      Caption         =   "Label1"
      Height          =   255
      Left            =   480
      TabIndex        =   18
      Tag             =   "5008"
      Top             =   1440
      Width           =   1455
   End
   Begin VB.Label LabDescription 
      Caption         =   "Label1"
      Height          =   255
      Left            =   480
      TabIndex        =   17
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
      Top             =   3360
      Width           =   8175
   End
End
Attribute VB_Name = "frmBlocs"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Dim M_bEvt As Boolean
Dim M_usEvt As Integer
Dim M_usDem As Integer
Dim M_dValInit As Double
Dim M_usID As Long
Dim M_usIOType  As Integer
Dim M_bVerifValEvt As Boolean
Dim M_bChangeTypeIO As Boolean
Dim M_bSnmpOri As Boolean
Dim M_InfoDico As INFO_DICO
Dim M_NbEltBloc As Long

Private Sub BtAide_Click()
    Call AfficheAide(DEVIO_BLOC)
End Sub

Private Sub BtAnnuler_Click()
    G_TabProjets(G_IndProjetSelect).szNomBloc = CHAINE_VIDE
    Unload Me
End Sub

Private Sub BtDoc_Click()
    'appel de la liste des docs de cet elts
    G_TabProjets(G_IndProjetSelect).usIDXEntite = M_usID
    FrmListeDoc.Show vbModal
    
End Sub

Private Sub BtEvt_Click()
    Me.Height = 6825
    Call FctBtEvt(Me, M_usID, M_usEvt, M_bEvt, M_bVerifValEvt)
End Sub
Private Sub BtAbonne_Click()
    Me.Height = 6825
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
Dim IDEq As Long
Dim lNumType As Long
Dim lIDSnmp  As Long
Dim szAdrSnmp  As String
Dim usIDBloc As Long

    fMainForm.sbStatusBar.Panels(4).Visible = True

    'verifier si le champ mnemo est renseigné
    If (ChMnemo.Text <> CHAINE_VIDE) Then
        'verifier si le champ mnemo ne comporte pas de carac interdit
        chTmp = ChMnemo.Text
        lng = Len(chTmp)
        If (VerifCaracMnemo(chTmp, lng)) Then
            ' verifier que le mnemo est unique
            If (VerifMnemoUniqueBD(ChMnemo.Text, M_usID, ID_ENTITE_BLOC)) Then
                'si l'adresse est renseignee
                If (ChAdresse.Text <> CHAINE_VIDE) Then
                    'sauvegarde du nom du bloc
                    G_TabProjets(G_IndProjetSelect).szNomBloc = ChMnemo.Text
                
                    If (VerifAdr(DEVIO_BLOC, ChAdresse.Text)) Then
                        
                        'si existant
                        If (M_usID > 0) Then
                            'maj de la table
                            Texte = "SELECT * FROM " & TABLE_BLOCS & " WHERE " _
                                    & COL_ID_BLOCS & "= " & M_usID
                            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                            If cpt > 0 Then
                                G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                                G_TabProjets(G_IndProjetSelect).RstProjet.Edit
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_BLOCS) = ChMnemo.Text
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_BLOCS) = ChDescription.Text
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_BLOCS) = ChAdresse.Text
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_BLOCS) = ChParam.Text
                                If (ChPeriode.Text = CHAINE_VIDE) Then
                                    ChPeriode.Text = 0
                                End If
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_PERIODE_BLOCS) = CLng(ChPeriode.Text)
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_BLOCS) = Check1.Value
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_BLOCS) = Check2.Value
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_BLOCS) = Check3.Value
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_BLOCS) = Check4.Value
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_BLOCS) = M_usEvt
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_IOTYPE_BLOCS) = M_usIOType
                                G_TabProjets(G_IndProjetSelect).RstProjet.Update
                                    
                                'maj de la periode pour les donnees appartenant a ce bloc
                                Texte = "UPDATE " & TABLE_DONNEES & " SET " _
                                        & COL_PERIODE_DONNEES & "=" & CLng(ChPeriode.Text) _
                                       & " WHERE " & COL_IDBLOC_DONNEES & " = " & M_usID
                                G_TabProjets(G_IndProjetSelect).DbProjet.Execute (Texte)
                                
                                'maj de la periode pour les fichiers appartenant a ce bloc
                                Texte = "UPDATE " & TABLE_FICHIERS & " SET " _
                                        & COL_PERIODE_FICHIERS & "=" & CLng(ChPeriode.Text) _
                                       & " WHERE " & COL_IDBLOC_FICHIERS & " = " & M_usID
                                G_TabProjets(G_IndProjetSelect).DbProjet.Execute (Texte)
                                
                                'maj de la periode pour les datation appartenant a ce bloc
                                Texte = "UPDATE " & TABLE_DATATION & " SET " _
                                        & COL_PERIODE_DATATION & "=" & CLng(ChPeriode.Text) _
                                       & " WHERE " & COL_IDBLOC_DATATION & " = " & M_usID
                                G_TabProjets(G_IndProjetSelect).DbProjet.Execute (Texte)
                                
                                'maj dico
                                M_InfoDico.szDescription = ChDescription.Text
                                M_InfoDico.szMnemo = ChMnemo.Text
                                M_InfoDico.bSnmp = Me.Check4.Value
                                M_InfoDico.lNumBloc = M_usID
                                M_InfoDico.lNumTypeInterne = M_usID
                                M_InfoDico.lNumEq = G_TabProjets(G_IndProjetSelect).lIDEq
                                Retour = MajInfoDico(M_InfoDico, False)
                                
                                'maj de la bd bin
                                Retour = MajBDBinBlocSingle(M_usID)
                            End If
                            
                        Else
                            'On enregistre le nouveau
                            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_BLOCS)
                            G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_BLOCS) = ChMnemo.Text
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_BLOCS) = ChDescription.Text
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_BLOCS) = ChAdresse.Text
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_BLOCS) = ChParam.Text
                            If (ChPeriode.Text = CHAINE_VIDE) Then
                                ChPeriode.Text = 0
                            End If
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_PERIODE_BLOCS) = CLng(ChPeriode.Text)
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_BLOCS) = Check1.Value
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_BLOCS) = Check2.Value
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_BLOCS) = Check3.Value
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_BLOCS) = Check4.Value
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_BLOCS) = M_usEvt
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_IOTYPE_BLOCS) = M_usIOType
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_BLOCS) = G_TabProjets(G_IndProjetSelect).lIDEq
                            
                            usIDBloc = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_BLOCS)
                            
                            'Maj dans la table cartes
                            G_TabProjets(G_IndProjetSelect).RstProjet.Update
                                    
                            M_InfoDico.usType = DEVIO_BLOC
                            M_InfoDico.szDescription = ChDescription.Text
                            M_InfoDico.szMnemo = ChMnemo.Text
                            M_InfoDico.bSnmp = Me.Check4.Value
                            M_InfoDico.lNumBloc = usIDBloc
                            M_InfoDico.lNumTypeInterne = usIDBloc
                            M_InfoDico.lNumEq = G_TabProjets(G_IndProjetSelect).lIDEq
                            If (RechercheIndiceDico(M_InfoDico)) Then
                                Retour = MajInfoDico(M_InfoDico, True)
                            Else
                                Retour = MajInfoDico(M_InfoDico, False)
                            End If
                            
                            'maj de la bd bin
                            Retour = MajBDBinBlocSingle(usIDBloc)
                        End If
                        
                        If Me.Check4.Value = Checked Then
                            If (M_usID = 0) Then
                                'recupere le nouveau id
                                'Texte = "SELECT " & COL_ID_BLOCS & " FROM " & TABLE_BLOCS & " WHERE " _
                                '        & COL_MNEMO_BLOCS & "='" & ChMnemo.Text & "'"
                                'Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                                'G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                                'cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                                'If (cpt > 0) Then
                                '    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_BLOCS)
                                '    If IsNull(VntTempo) Then
                                '        lNumType = 0
                                '    Else
                                '        lNumType = CLng(VntTempo)
                                '    End If
                                'End If
                                lNumType = usIDBloc
                            Else
                                lNumType = M_usID
                            End If
                            
                            If (M_bSnmpOri = False) Then
                                'recup l ID Snmp
                                lIDSnmp = RecupIDSnmp()
                                
                                'affectation de l'adr snmp
                                szAdrSnmp = CStr(lIDSnmp)
                                
                                Call MajTableSnmp(lNumType, DEVIO_BLOC, szAdrSnmp)
                                M_bSnmpOri = True
                            End If
                        Else
                            'si existant
                            If (M_usID > 0) Then
                                Call SupprimeAdrSnmp(M_usID, DEVIO_BLOC)
                                M_bSnmpOri = False
                            End If
                        End If
                        
                        Call IncrementeVersion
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


Private Sub Form_KeyDown(KeyCode As Integer, Shift As Integer)
    Dim objHelp As CHelp
    If (KeyCode = vbKeyF1) Then
        'Créer un objet de la classe CHelp
        Set objHelp = New CHelp
        
        'Appel de la méthode show avec tous ses arguments
        '@@ BG attention mettre la propriete WhatsThisHelp de la fenetre a TRUE
        Call objHelp.Show(App.HelpFile, "W1", 71)
        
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
    ChParam.MaxLength = MAX_CAR_PARAM_OBJECT
    
    'association de l'icone avec celui de l'arbre
    Set imgX = imIcones.Item(8)
    Me.Icon = imgX.Picture
    Me.Width = 8805
    Me.Height = 5280
    DllLoadResStrings Me
    BtAbonne.Enabled = True
    BtEvt.Enabled = True
    BtDemarrage.Enabled = False
    BtDoc.Enabled = True
    BtInterv.Enabled = True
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
    
    ChValeurEvt.Text = 1
    chValeurDem.Text = 0
    ChPeriode.Text = 0
    
    'affectation de l'ID entite
    G_TabProjets(G_IndProjetSelect).usIDEntite = ID_ENTITE_BLOC
    
    'disponibilite SNMP
    Me.Check4.Enabled = EnableCheckSNMP(G_TabProjets(G_IndProjetSelect).DbProjet, G_TabProjets(G_IndProjetSelect).lIDEq)
    
    '@@@@@@@@@ suivant l'id de l'entite
    M_usID = G_TabProjets(G_IndProjetSelect).lIDBloc
    'si existant
    If (M_usID > 0) Then
        Call RenseigneParam(M_usID)
        'si au moins un elt
        'If (M_NbEltBloc > 0) Then
            M_InfoDico.szMnemo = ChMnemo.Text
            M_InfoDico.lNumEq = G_TabProjets(G_IndProjetSelect).lIDEq
            Retour = RechercheInfoDico(M_InfoDico)
        'End If
        'Impossible de changer de type IO
        M_bChangeTypeIO = False
    Else
        M_bChangeTypeIO = True
        BtDoc.Enabled = False
        OptionES.Value = True
        BtInterv.Enabled = False
        M_bSnmpOri = False
        Call FctInitLoadFrmEntite(Me, M_usEvt, M_bVerifValEvt)
        
        'famille par defaut
        Me.ChValeurEvt.Text = DEVIO_BLOC
    End If

    'indisponibilite SNMP
    If (Me.Check4.Enabled = True And Me.Check4.Value = Checked) Then
        Me.Check4.Enabled = EnableUncheckSNMP(G_TabProjets(G_IndProjetSelect).DbProjet, G_TabProjets(G_IndProjetSelect).lIDBloc, DEVIO_BLOC)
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
            ChPeriode.Text = CHAINE_VIDE
        Else
            ChPeriode.Text = CStr(VntTempo)
        End If

        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_BLOCS)
        If IsNull(VntTempo) Then
            Check1.Value = 0
        Else
            If (CBool(VntTempo) = True) Then
                Check1.Value = 1
            Else
                Check1.Value = 0
            End If
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_BLOCS)
        If IsNull(VntTempo) Then
            Check2.Value = False
        Else
            If (CBool(VntTempo) = True) Then
                Check2.Value = 1
            Else
                Check2.Value = 0
            End If
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_BLOCS)
        If IsNull(VntTempo) Then
            Check3.Value = False
        Else
            If (CBool(VntTempo) = True) Then
                Check3.Value = 1
            Else
                Check3.Value = 0
            End If
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_BLOCS)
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
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_BLOCS)
        If IsNull(VntTempo) Then
            M_usEvt = 0
        Else
            M_usEvt = CInt(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IOTYPE_BLOCS)
        If IsNull(VntTempo) Then
            M_usIOType = TYPE_ES
        Else
            M_usIOType = CInt(VntTempo)
        End If
        'suivant la valeur du type IO
        Select Case M_usIOType
            Case TYPE_E
                OptionE.Value = True
            Case TYPE_S
                OptionS.Value = True
            Case TYPE_ES
                OptionES.Value = True
        End Select
        'rechercher le nb elt du bloc
        M_NbEltBloc = RechercheNbEltBloc(usID)
    End If
End Sub

Private Sub OptionE_Click()
    If (M_bChangeTypeIO = True) Then
        M_usIOType = TYPE_E
    Else
        If (M_usIOType <> TYPE_E) Then
            'mesage d'erreur
            msg = DllLoadResString(CLng(5319))
            titre = DllLoadResString(CLng(5001))
            style = vbOKOnly + vbCritical
            reponse = MsgBox(msg, style, titre)
        End If
        'suivant la valeur du type IO
        Select Case M_usIOType
            Case TYPE_E
                OptionE.Value = True
            Case TYPE_S
                OptionS.Value = True
            Case TYPE_ES
                OptionES.Value = True
        End Select
    End If
End Sub
Private Sub OptionS_Click()
    If (M_bChangeTypeIO = True) Then
        M_usIOType = TYPE_S
    Else
        If (M_usIOType <> TYPE_S) Then
            'mesage d'erreur
            msg = DllLoadResString(CLng(5319))
            titre = DllLoadResString(CLng(5001))
            style = vbOKOnly + vbCritical
            reponse = MsgBox(msg, style, titre)
        End If
        'suivant la valeur du type IO
        Select Case M_usIOType
            Case TYPE_E
                OptionE.Value = True
            Case TYPE_S
                OptionS.Value = True
            Case TYPE_ES
                OptionES.Value = True
        End Select
    End If

End Sub
Private Sub OptionES_Click()
    If (M_bChangeTypeIO = True) Then
        M_usIOType = TYPE_ES
    Else
        If (M_usIOType <> TYPE_ES) Then
            'mesage d'erreur
            msg = DllLoadResString(CLng(5319))
            titre = DllLoadResString(CLng(5001))
            style = vbOKOnly + vbCritical
            reponse = MsgBox(msg, style, titre)
        End If
        'suivant la valeur du type IO
        Select Case M_usIOType
            Case TYPE_E
                OptionE.Value = True
            Case TYPE_S
                OptionS.Value = True
            Case TYPE_ES
                OptionES.Value = True
        End Select
    End If
End Sub

