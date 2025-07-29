VERSION 5.00
Begin VB.Form frmContexte 
   BorderStyle     =   3  'Fixed Dialog
   Caption         =   "Form1"
   ClientHeight    =   5715
   ClientLeft      =   2145
   ClientTop       =   510
   ClientWidth     =   8685
   FillColor       =   &H00808080&
   Icon            =   "frmContexte.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   LockControls    =   -1  'True
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   5715
   ScaleWidth      =   8685
   ShowInTaskbar   =   0   'False
   StartUpPosition =   1  'CenterOwner
   Tag             =   "5294"
   WhatsThisHelp   =   -1  'True
   Begin VB.CommandButton chBtTrigger 
      Caption         =   "..."
      Height          =   285
      Left            =   4920
      TabIndex        =   5
      Top             =   1980
      Width           =   795
   End
   Begin VB.TextBox chTrigger 
      BackColor       =   &H00FFFFFF&
      Enabled         =   0   'False
      Height          =   285
      Left            =   2070
      TabIndex        =   4
      Top             =   1995
      Width           =   2655
   End
   Begin VB.TextBox chTpsAval 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   6825
      MaxLength       =   9
      TabIndex        =   3
      Top             =   1485
      Width           =   1500
   End
   Begin VB.TextBox chTpsAmont 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   2070
      MaxLength       =   9
      TabIndex        =   2
      Top             =   1485
      Width           =   1560
   End
   Begin VB.Frame Frame1 
      Caption         =   "Frame1"
      Height          =   1215
      Left            =   270
      TabIndex        =   22
      Top             =   4320
      Width           =   8175
      Begin VB.CheckBox Check4 
         Caption         =   "Check4"
         Height          =   375
         Left            =   6480
         TabIndex        =   18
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
         Left            =   4600
         TabIndex        =   19
         Top             =   480
         Width           =   1455
      End
      Begin VB.CheckBox Check2 
         Caption         =   "Check2"
         Height          =   375
         Left            =   2720
         TabIndex        =   20
         Top             =   480
         Width           =   1455
      End
      Begin VB.CheckBox Check1 
         Caption         =   "Check1"
         Height          =   375
         Left            =   840
         TabIndex        =   21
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
         TabIndex        =   26
         Top             =   480
         Width           =   1095
      End
      Begin VB.OptionButton Option3 
         Caption         =   "Option3"
         Height          =   375
         Left            =   4560
         TabIndex        =   25
         Top             =   480
         Width           =   1815
      End
      Begin VB.OptionButton Option2 
         Caption         =   "Option2"
         Height          =   375
         Left            =   2580
         TabIndex        =   24
         Top             =   480
         Width           =   1455
      End
      Begin VB.OptionButton Option1 
         Caption         =   "Option1"
         Height          =   375
         Left            =   600
         TabIndex        =   23
         Top             =   480
         Width           =   1455
      End
   End
   Begin VB.CommandButton BtDemarrage 
      Caption         =   "dem"
      Height          =   375
      Left            =   6750
      TabIndex        =   12
      Tag             =   "5013"
      Top             =   2880
      Width           =   1455
   End
   Begin VB.CommandButton BtEvt 
      Caption         =   "evt"
      Height          =   375
      Left            =   5190
      TabIndex        =   11
      Tag             =   "5012"
      Top             =   2880
      Width           =   1455
   End
   Begin VB.CommandButton BtDoc 
      BackColor       =   &H00C0C0C0&
      Caption         =   "doc"
      Height          =   375
      Left            =   510
      TabIndex        =   8
      Tag             =   "5014"
      Top             =   2880
      Width           =   1455
   End
   Begin VB.CommandButton BtInterv 
      Caption         =   "interv"
      Height          =   375
      Left            =   2070
      TabIndex        =   9
      Tag             =   "5015"
      Top             =   2880
      Width           =   1455
   End
   Begin VB.CommandButton BtAbonne 
      Caption         =   "abonne"
      Height          =   375
      Left            =   3630
      TabIndex        =   10
      Tag             =   "5011"
      Top             =   2880
      Width           =   1455
   End
   Begin VB.CommandButton BtValider 
      Caption         =   "Valider"
      Height          =   375
      Left            =   5190
      TabIndex        =   6
      Tag             =   "5017"
      Top             =   3465
      Width           =   1455
   End
   Begin VB.CommandButton BtAnnuler 
      BackColor       =   &H00C0C0C0&
      Caption         =   "Annuler"
      DownPicture     =   "frmContexte.frx":0442
      Height          =   375
      Left            =   6750
      TabIndex        =   7
      Tag             =   "5018"
      Top             =   3480
      Width           =   1455
   End
   Begin VB.TextBox ChDescription 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   2070
      TabIndex        =   1
      Top             =   985
      Width           =   6255
   End
   Begin VB.TextBox ChMnemo 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   2070
      TabIndex        =   0
      Top             =   495
      Width           =   2655
   End
   Begin VB.Label Label3 
      Caption         =   "Déclencheur"
      Height          =   255
      Left            =   420
      TabIndex        =   17
      Tag             =   "5297"
      Top             =   1995
      Width           =   1455
   End
   Begin VB.Label Label2 
      Caption         =   "Temps Aval (s)"
      Height          =   255
      Left            =   5220
      TabIndex        =   16
      Tag             =   "5296"
      Top             =   1485
      Width           =   1455
   End
   Begin VB.Label Label1 
      Caption         =   "Temps Amont (s)"
      Height          =   255
      Left            =   420
      TabIndex        =   15
      Tag             =   "5295"
      Top             =   1485
      Width           =   1590
   End
   Begin VB.Label LabMnemo 
      Caption         =   "Label1"
      Height          =   255
      Left            =   420
      TabIndex        =   13
      Tag             =   "5006"
      Top             =   480
      Width           =   1455
   End
   Begin VB.Line Line5 
      BorderWidth     =   2
      X1              =   510
      X2              =   5190
      Y1              =   3840
      Y2              =   3840
   End
   Begin VB.Line Line1 
      BorderColor     =   &H00E0E0E0&
      X1              =   270
      X2              =   8430
      Y1              =   3960
      Y2              =   3960
   End
   Begin VB.Line Line4 
      BorderColor     =   &H00E0E0E0&
      X1              =   8430
      X2              =   8430
      Y1              =   2640
      Y2              =   3960
   End
   Begin VB.Line Line3 
      BorderColor     =   &H00808080&
      X1              =   270
      X2              =   270
      Y1              =   2640
      Y2              =   3960
   End
   Begin VB.Line Line2 
      BorderColor     =   &H00808080&
      X1              =   270
      X2              =   8430
      Y1              =   2640
      Y2              =   2640
   End
   Begin VB.Label LabDescription 
      Caption         =   "Label1"
      Height          =   255
      Left            =   420
      TabIndex        =   14
      Tag             =   "5007"
      Top             =   985
      Width           =   1455
   End
   Begin VB.Shape Shape1 
      BackColor       =   &H0000FF00&
      BorderColor     =   &H0000FF00&
      FillColor       =   &H00E0E0E0&
      FillStyle       =   0  'Solid
      Height          =   1335
      Left            =   270
      Top             =   2640
      Width           =   8175
   End
End
Attribute VB_Name = "frmContexte"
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
Dim M_bVerifValEvt As Boolean
Dim M_IDTrigger As Long
Dim M_TypeTrigger As Integer
Dim M_bSnmpOri  As Boolean
Dim M_InfoDico As INFO_DICO


Private Sub BtAnnuler_Click()
    G_TabProjets(G_IndProjetSelect).szNomContexte = CHAINE_VIDE
    Unload Me
End Sub


Private Sub BtDoc_Click()
    'appel de la liste des docs de cet elts
    G_TabProjets(G_IndProjetSelect).usIDXEntite = M_usID
    FrmListeDoc.Show vbModal
End Sub

Private Sub BtEvt_Click()
    Me.Height = 6090
    Call FctBtEvt(Me, M_usID, M_usEvt, M_bEvt, M_bVerifValEvt)
End Sub
Private Sub BtDemarrage_Click()
    Me.Height = 6090
    Call FctBtDemarrage(Me, M_usID, M_usDem, M_dValInit, M_bEvt)
End Sub
Private Sub BtAbonne_Click()
    Me.Height = 6090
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
Dim usIdContexte As Long
Dim Texte As String
Dim cpt As Long
Dim msg As String, titre As String
Dim style As Long
Dim reponse As Integer

    fMainForm.sbStatusBar.Panels(4).Visible = True

    Retour = 0
    'verifier si le champ mnemo est renseigné
    If (ChMnemo.Text <> CHAINE_VIDE) Then
        'verifier si le champ mnemo ne comporte pas de carac interdit
        chTmp = ChMnemo.Text
        lng = Len(chTmp)
        If (VerifCaracMnemo(chTmp, lng)) Then
            ' verifier que le mnemo est unique
            If (VerifMnemoUniqueBD(ChMnemo.Text, M_usID, ID_ENTITE_CONTEXTE)) Then
                'attention lorsque l'on cree la table dynamiquement
                ' les champs de text ne peuvent être vide
                'If (chDescription.Text = CHAINE_VIDE) Then
                '    chDescription.Text = " "
                'End If
                
                G_TabProjets(G_IndProjetSelect).szNomContexte = ChMnemo.Text
                'si existant
                If (M_usID > 0) Then
                    'maj de la table
                    Texte = "SELECT * FROM " & TABLE_CONTEXTE & " WHERE " _
                            & COL_ID_CONTEXTE & "= " & M_usID
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    If cpt > 0 Then
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        G_TabProjets(G_IndProjetSelect).RstProjet.Edit
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_CONTEXTE) = ChMnemo.Text
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_CONTEXTE) = ChDescription.Text
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_CONTEXTE) = Check1.Value
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_CONTEXTE) = Check2.Value
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_CONTEXTE) = Check3.Value
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_CONTEXTE) = Check4.Value
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_CONTEXTE) = M_usEvt
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEM_CONTEXTE) = M_usDem
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEMVALINIT_CONTEXTE) = M_dValInit
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_TPSAMONT_CONTEXTE) = CLng(chTpsAmont.Text)
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_TPSAVAL_CONTEXTE) = CLng(chTpsAval.Text)
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDTRIGGER_CONTEXTE) = M_IDTrigger
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPETRIGGER_CONTEXTE) = M_TypeTrigger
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
                    'recuperer le Id du dernier contexte
                    'Texte = "Select * from " & TABLE_CONTEXTE
                    'Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    'G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    'cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    'If (cpt > 0) Then
                    '    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    '    usIdContexte = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_CONTEXTE)
                    '    G_TabProjets(G_IndProjetSelect).RstProjet.Close
                    '    usIdContexte = usIdContexte + 1
                    'Else
                    '    usIdContexte = 1
                    'End If
                    
                    usIdContexte = SearchFirstFreeIndexTable(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_CONTEXTE, COL_ID_CONTEXTE, 1)
                    
                    'On enregistre le nouveau
                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_CONTEXTE)
                    G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_CONTEXTE) = usIdContexte
                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_CONTEXTE) = ChMnemo.Text
                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_CONTEXTE) = ChDescription.Text
                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_CONTEXTE) = Check1.Value
                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_CONTEXTE) = Check2.Value
                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_CONTEXTE) = Check3.Value
                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_CONTEXTE) = Check4.Value
                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_CONTEXTE) = M_usEvt
                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEM_CONTEXTE) = M_usDem
                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEMVALINIT_CONTEXTE) = M_dValInit
                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_TPSAMONT_CONTEXTE) = CLng(chTpsAmont.Text)
                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_TPSAVAL_CONTEXTE) = CLng(chTpsAval.Text)
                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDTRIGGER_CONTEXTE) = M_IDTrigger
                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPETRIGGER_CONTEXTE) = M_TypeTrigger
                    G_TabProjets(G_IndProjetSelect).RstProjet.Update
                    'Maj dans la table
                    
                    '=========================================
                    'Maj DICO
                    M_InfoDico.bSnmp = Check4.Value
                    M_InfoDico.lNumBloc = 0
                    M_InfoDico.lNumTypeInterne = usIdContexte
                    
                    M_InfoDico.szMnemo = ChMnemo.Text
                    M_InfoDico.szDescription = ChDescription.Text
                    M_InfoDico.usType = DEVIO_CONTEXT
                    M_InfoDico.lNumEq = 0
                    If (RechercheIndiceDico(M_InfoDico)) Then
                        Retour = MajInfoDico(M_InfoDico, True)
                    Else
                        Retour = MajInfoDico(M_InfoDico, False)
                    End If
                    '=========================================
                End If
                
                'maj bd bin
                Retour = MajBDBinContexte(M_InfoDico)
                
                'si SNMP
                If (Check4.Value = 1) Then
                    If (M_usID > 0) Then
                        lNumType = M_usID
                    Else
                        lNumType = usIdContexte
                    End If
                    'si nouveau SNMP
                    If (M_bSnmpOri = False) Then
                        'recup l ID Snmp
                        lIDSnmp = RecupIDSnmp()
                        
                        'affectation de l'adr snmp
                        szAdrSnmp = CStr(lIDSnmp)
                        Call MajTableSnmp(lNumType, DEVIO_CONTEXT, szAdrSnmp)
                        M_bSnmpOri = True
                    End If
                Else
                    If (M_usID > 0) Then
                        Call SupprimeAdrSnmp(M_usID, DEVIO_CONTEXT)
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

Private Sub chBtTrigger_Click()
Dim Texte As String
Dim cpt As Long
Dim VntTempo As Variant
    
    G_szDonneesSel = CHAINE_VIDE
    G_szFiltreSup = " AND " & COL_TYPE_DONNEES & " = " & DEVIO_DATA_BOOL
        
    If (chTrigger.Text <> CHAINE_VIDE) Then
        ReDim G_TabProjets(G_IndProjetSelect).TabIDType(1)
        G_TabProjets(G_IndProjetSelect).usCptIDListe = 1
        G_TabProjets(G_IndProjetSelect).TabIDType(0).lID = M_IDTrigger
        G_TabProjets(G_IndProjetSelect).TabIDType(0).usType = M_TypeTrigger
    Else
        G_TabProjets(G_IndProjetSelect).usCptIDListe = 0
    End If
    G_usModeListeEntite = MODE_LISTE_TRIGGER_SOURCE
    G_szDonneesSel = CHAINE_VIDE
    G_szTypeEntite = CHAINE_VIDE
    FrmListeEntite.Show vbModal
    G_szFiltreSup = CHAINE_VIDE
    G_TabProjets(G_IndProjetSelect).usCptIDListe = 0
    G_szFiltreSup = CHAINE_VIDE
    If (G_szDonneesSel <> CHAINE_VIDE) Then
    
        Select Case G_szTypeEntite
        Case DONNEES
            'recuperer l'id de la donnees select
            Texte = "SELECT * FROM " & TABLE_DONNEES _
                    & " WHERE " & COL_MNEMO_DONNEES & " = '" & G_szDonneesSel & "'" _
                    & " AND " & COL_IDEQ_DONNEES & "=" & G_lIDEqListeEntite
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            If (cpt > 0) Then
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_DONNEES)
                If IsNull(VntTempo) Then
                    M_IDTrigger = 0
                Else
                    M_IDTrigger = CLng(VntTempo)
                End If
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_DONNEES)
                If IsNull(VntTempo) Then
                    M_TypeTrigger = 0
                Else
                    M_TypeTrigger = CInt(VntTempo)
                End If
                chTrigger.Text = G_szDonneesSel
            End If
            
        Case VAR_LOG
            'recuperer l'id de la var log select.
            Texte = "SELECT " & COL_ID_VARLOG & " FROM " & TABLE_VARLOG _
                    & " WHERE " & COL_MNEMO_VARLOG & " = '" & G_szDonneesSel & "'" _
                    & " AND " & COL_IDEQ_VARLOG & "=" & G_lIDEqListeEntite
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            If (cpt > 0) Then
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_VARLOG)
                If IsNull(VntTempo) Then
                    M_IDTrigger = 0
                Else
                    M_IDTrigger = CLng(VntTempo)
                End If
                M_TypeTrigger = DEVIO_DATA_LOGICAL
                chTrigger.Text = G_szDonneesSel
                
            End If
        
        Case VAR_ALARM
            'recuperer l'id de la var alarm select.
            Texte = "SELECT " & COL_ID_VARALARM & " FROM " & TABLE_VARALARM _
                    & " WHERE " & COL_MNEMO_VARALARM & " = '" & G_szDonneesSel & "'" _
                    & " AND " & COL_IDEQ_VARALARM & "=" & G_lIDEqListeEntite
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            If (cpt > 0) Then
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_VARALARM)
                If IsNull(VntTempo) Then
                    M_IDTrigger = 0
                Else
                    M_IDTrigger = CLng(VntTempo)
                End If
                M_TypeTrigger = DEVIO_DATA_ALARM
                chTrigger.Text = G_szDonneesSel
                
            End If
        
        End Select
    End If
End Sub

Private Sub chTpsAmont_Change()
Dim lng As Integer
Dim chTmp As String
Dim bCaracInterdit As Boolean
Dim i As Integer, c As Integer
Dim msg As String, titre As String
Dim style As Long
Dim reponse As Integer

    ' si pas chaine vide
    If (chTpsAmont.Text <> CHAINE_VIDE) Then
        'verifier que le carac saisie est un numerique (0 à 9)
        lng = Len(chTpsAmont.Text)
        chTmp = chTpsAmont.Text
        For i = 1 To lng
            c = Mid(chTmp, i, 1)
            If (c < "0") Or (c > "9") Then
                'carac
                bCaracInterdit = True
            End If
        Next i
        If (bCaracInterdit = True) Then
            'message d'erreur
            msg = DllLoadResString(CLng(5028))
            titre = DllLoadResString(CLng(5001))
            style = vbOKOnly + vbCritical
            reponse = MsgBox(msg, style, titre)
            chTpsAmont.Text = 0
        End If
    End If

End Sub

Private Sub chTpsAval_Change()
Dim lng As Integer
Dim chTmp As String
Dim bCaracInterdit As Boolean
Dim i As Integer, c As Integer
Dim msg As String, titre As String
Dim style As Long
Dim reponse As Integer

    ' si pas chaine vide
    If (chTpsAval.Text <> CHAINE_VIDE) Then
        'verifier que le carac saisie est un numerique (0 à 9)
        lng = Len(chTpsAval.Text)
        chTmp = chTpsAval.Text
        For i = 1 To lng
            c = Mid(chTmp, i, 1)
            If (c < "0") Or (c > "9") Then
                'carac
                bCaracInterdit = True
            End If
        Next i
        If (bCaracInterdit = True) Then
            'message d'erreur
            msg = DllLoadResString(CLng(5028))
            titre = DllLoadResString(CLng(5001))
            style = vbOKOnly + vbCritical
            reponse = MsgBox(msg, style, titre)
            chTpsAval.Text = 0
        End If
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
        Call objHelp.Show(App.HelpFile, "W1", 58)
        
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
    Set imgX = imIcones.Item(17)
    Me.Icon = imgX.Picture
    Me.Width = 8805
    Me.Height = 4605
    DllLoadResStrings Me
    BtAbonne.Enabled = True
    BtEvt.Enabled = True
    BtDemarrage.Enabled = True
    BtDoc.Enabled = True
    BtInterv.Enabled = True
    
    ChValeurEvt.Text = 1
    chValeurDem.Text = 0
    
    'affectation de l'ID entite
    G_TabProjets(G_IndProjetSelect).usIDEntite = ID_ENTITE_CONTEXTE
    
    '@@@@@@@@@ suivant l'id de l'entite
    M_usID = G_TabProjets(G_IndProjetSelect).lIDContexte
    'si existant
    If (M_usID > 0) Then
        Call RenseigneParam(M_usID)
    Else
        BtDoc.Enabled = False
        BtInterv.Enabled = False
        M_bSnmpOri = False
        Call FctInitLoadFrmEntite(Me, M_usEvt, M_bVerifValEvt)
        
        'famille par defaut
        Me.ChValeurEvt.Text = DEVIO_CONTEXT
        
        chTpsAmont.Text = 0
        chTpsAval.Text = 0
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
Dim cpt As Long

    'select des param pour cet indice
    Texte = "SELECT * " & " FROM " & TABLE_CONTEXTE _
            & " WHERE " & COL_ID_CONTEXTE & " = " & usID
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_CONTEXTE)
        If IsNull(VntTempo) Then
            ChMnemo.Text = CHAINE_VIDE
        Else
            ChMnemo.Text = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_CONTEXTE)
        If IsNull(VntTempo) Then
            ChDescription.Text = CHAINE_VIDE
        Else
            ChDescription.Text = CStr(VntTempo)
        End If
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_CONTEXTE)
        If IsNull(VntTempo) Then
            Check1.Value = 0
        Else
            If (CBool(VntTempo) = True) Then
                Check1.Value = 1
            Else
                Check1.Value = 0
            End If
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_CONTEXTE)
        If IsNull(VntTempo) Then
            Check2.Value = False
        Else
            If (CBool(VntTempo) = True) Then
                Check2.Value = 1
            Else
                Check2.Value = 0
            End If
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_CONTEXTE)
        If IsNull(VntTempo) Then
            Check3.Value = False
        Else
            If (CBool(VntTempo) = True) Then
                Check3.Value = 1
            Else
                Check3.Value = 0
            End If
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_CONTEXTE)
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
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_CONTEXTE)
        If IsNull(VntTempo) Then
            M_usEvt = 0
        Else
            M_usEvt = CInt(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEM_CONTEXTE)
        If IsNull(VntTempo) Then
            M_usDem = 0
        Else
            M_usDem = CInt(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEMVALINIT_CONTEXTE)
        If IsNull(VntTempo) Then
            M_dValInit = 0
        Else
            M_dValInit = CDbl(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TPSAMONT_CONTEXTE)
        If IsNull(VntTempo) Then
            chTpsAmont.Text = 0
        Else
            chTpsAmont.Text = CLng(VntTempo)
        End If
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TPSAVAL_CONTEXTE)
        If IsNull(VntTempo) Then
            chTpsAval.Text = 0
        Else
            chTpsAval.Text = CLng(VntTempo)
        End If
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDTRIGGER_CONTEXTE)
        If IsNull(VntTempo) Then
            M_IDTrigger = 0
        Else
            M_IDTrigger = CLng(VntTempo)
        End If
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPETRIGGER_CONTEXTE)
        If IsNull(VntTempo) Then
            M_TypeTrigger = 0
        Else
            M_TypeTrigger = CInt(VntTempo)
        End If
        
        'suivant le type de trigger
        Select Case (M_TypeTrigger)
        Case DEVIO_DATA_BOOL
                Texte = "SELECT * " & " FROM " & TABLE_DONNEES _
                        & " WHERE " & COL_ID_DONNEES & " = " & M_IDTrigger
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_DONNEES)
                    If IsNull(VntTempo) Then
                        chTrigger.Text = CHAINE_VIDE
                    Else
                        chTrigger.Text = CStr(VntTempo)
                    End If
                End If
        Case DEVIO_DATA_LOGICAL
                Texte = "SELECT * " & " FROM " & TABLE_VARLOG _
                        & " WHERE " & COL_ID_VARLOG & " = " & M_IDTrigger
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_VARLOG)
                    If IsNull(VntTempo) Then
                        chTrigger.Text = CHAINE_VIDE
                    Else
                        chTrigger.Text = CStr(VntTempo)
                    End If
                End If
                
        Case DEVIO_DATA_ALARM
                Texte = "SELECT * " & " FROM " & TABLE_VARALARM _
                        & " WHERE " & COL_ID_VARALARM & " = " & M_IDTrigger
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_VARALARM)
                    If IsNull(VntTempo) Then
                        chTrigger.Text = CHAINE_VIDE
                    Else
                        chTrigger.Text = CStr(VntTempo)
                    End If
                End If
                
        End Select
    End If
End Sub

