VERSION 5.00
Object = "{F9043C88-F6F2-101A-A3C9-08002B2F49FB}#1.2#0"; "COMDLG32.OCX"
Begin VB.Form frmInterfEq 
   BorderStyle     =   3  'Fixed Dialog
   Caption         =   "Form1"
   ClientHeight    =   7050
   ClientLeft      =   45
   ClientTop       =   330
   ClientWidth     =   8685
   FillColor       =   &H00808080&
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   LockControls    =   -1  'True
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   7050
   ScaleWidth      =   8685
   ShowInTaskbar   =   0   'False
   StartUpPosition =   1  'CenterOwner
   Tag             =   "5071"
   WhatsThisHelp   =   -1  'True
   Begin VB.CheckBox CheckEcran 
      Alignment       =   1  'Right Justify
      Caption         =   "Check4"
      Height          =   375
      Left            =   480
      TabIndex        =   11
      Tag             =   "5063"
      Top             =   3360
      Width           =   1935
   End
   Begin VB.CommandButton BtVersion 
      Caption         =   "Version"
      Height          =   255
      Left            =   7200
      TabIndex        =   6
      Tag             =   "1073"
      Top             =   1920
      Width           =   855
   End
   Begin VB.TextBox chNbReprise 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   6240
      TabIndex        =   10
      Top             =   2895
      Width           =   1095
   End
   Begin VB.TextBox chAttente 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   3360
      TabIndex        =   9
      Top             =   2880
      Width           =   735
   End
   Begin VB.TextBox chAdresseEsclave 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   6240
      TabIndex        =   8
      Top             =   2400
      Width           =   1815
   End
   Begin VB.TextBox chNbMaxService 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   3360
      TabIndex        =   7
      Top             =   2400
      Width           =   735
   End
   Begin MSComDlg.CommonDialog OuvertureFichier 
      Left            =   7800
      Top             =   3360
      _ExtentX        =   847
      _ExtentY        =   847
      _Version        =   393216
   End
   Begin VB.CommandButton BTChemin 
      Caption         =   "..."
      Height          =   255
      Left            =   7200
      TabIndex        =   4
      Top             =   1440
      Width           =   855
   End
   Begin VB.Frame Frame1 
      Caption         =   "Frame1"
      Height          =   1215
      Left            =   240
      TabIndex        =   24
      Top             =   5640
      Width           =   8175
      Begin VB.CheckBox Check4 
         Caption         =   "Check4"
         Height          =   375
         Left            =   6600
         TabIndex        =   37
         Top             =   480
         Width           =   1455
      End
      Begin VB.TextBox chValeurDem 
         BackColor       =   &H80000003&
         Height          =   285
         Left            =   6720
         TabIndex        =   32
         Top             =   480
         Width           =   1095
      End
      Begin VB.CheckBox Check3 
         Caption         =   "Check3"
         Height          =   375
         Left            =   4680
         TabIndex        =   31
         Top             =   480
         Width           =   1455
      End
      Begin VB.CheckBox Check2 
         Caption         =   "Check2"
         Height          =   375
         Left            =   2760
         TabIndex        =   30
         Top             =   480
         Width           =   1455
      End
      Begin VB.CheckBox Check1 
         Caption         =   "Check1"
         Height          =   375
         Left            =   840
         TabIndex        =   29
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
         TabIndex        =   28
         Top             =   480
         Width           =   1095
      End
      Begin VB.OptionButton Option3 
         Caption         =   "Option3"
         Height          =   375
         Left            =   4560
         TabIndex        =   27
         Top             =   480
         Width           =   1815
      End
      Begin VB.OptionButton Option2 
         Caption         =   "Option2"
         Height          =   375
         Left            =   2580
         TabIndex        =   26
         Top             =   480
         Width           =   1455
      End
      Begin VB.OptionButton Option1 
         Caption         =   "Option1"
         Height          =   375
         Left            =   600
         TabIndex        =   25
         Top             =   480
         Width           =   1455
      End
   End
   Begin VB.CommandButton BtDemarrage 
      Caption         =   "dem"
      Height          =   375
      Left            =   6720
      TabIndex        =   18
      Tag             =   "5013"
      Top             =   4200
      Width           =   1455
   End
   Begin VB.CommandButton BtEvt 
      Caption         =   "evt"
      Height          =   375
      Left            =   5160
      TabIndex        =   17
      Tag             =   "5012"
      Top             =   4200
      Width           =   1455
   End
   Begin VB.CommandButton BtDoc 
      BackColor       =   &H00C0C0C0&
      Caption         =   "doc"
      Height          =   375
      Left            =   480
      TabIndex        =   14
      Tag             =   "5014"
      Top             =   4200
      Width           =   1455
   End
   Begin VB.CommandButton BtInterv 
      Caption         =   "interv"
      Height          =   375
      Left            =   2040
      TabIndex        =   15
      Tag             =   "5015"
      Top             =   4200
      Width           =   1455
   End
   Begin VB.CommandButton BtAbonne 
      Caption         =   "abonne"
      Height          =   375
      Left            =   3600
      TabIndex        =   16
      Tag             =   "5011"
      Top             =   4200
      Width           =   1455
   End
   Begin VB.CommandButton BtValider 
      Caption         =   "Valider"
      Height          =   375
      Left            =   5160
      TabIndex        =   12
      Tag             =   "5017"
      Top             =   4800
      Width           =   1455
   End
   Begin VB.CommandButton BtAnnuler 
      BackColor       =   &H00C0C0C0&
      Caption         =   "Annuler"
      DownPicture     =   "frmInterfEq.frx":0000
      Height          =   375
      Left            =   6720
      TabIndex        =   13
      Tag             =   "5018"
      Top             =   4800
      Width           =   1455
   End
   Begin VB.TextBox ChArg 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   2160
      TabIndex        =   5
      Top             =   1920
      Width           =   4815
   End
   Begin VB.TextBox ChExe 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   2160
      TabIndex        =   3
      Top             =   1440
      Width           =   4815
   End
   Begin VB.ComboBox ComboCartes 
      BackColor       =   &H00FFFFFF&
      Height          =   315
      Left            =   6240
      Style           =   2  'Dropdown List
      TabIndex        =   1
      Top             =   480
      Width           =   1815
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
   Begin VB.Label Label7 
      Caption         =   "Label1"
      Height          =   255
      Left            =   4320
      TabIndex        =   36
      Tag             =   "5070"
      Top             =   2880
      Width           =   1815
   End
   Begin VB.Label Label6 
      Caption         =   "Label1"
      Height          =   255
      Left            =   4320
      TabIndex        =   35
      Tag             =   "5069"
      Top             =   2400
      Width           =   1815
   End
   Begin VB.Label Label5 
      Caption         =   "Label1"
      Height          =   255
      Left            =   480
      TabIndex        =   34
      Tag             =   "5068"
      Top             =   2880
      Width           =   2775
   End
   Begin VB.Label Label4 
      Caption         =   "Label1"
      Height          =   255
      Left            =   480
      TabIndex        =   33
      Tag             =   "5067"
      Top             =   2400
      Width           =   2775
   End
   Begin VB.Label LabMnemo 
      Caption         =   "Label1"
      Height          =   255
      Left            =   480
      TabIndex        =   19
      Tag             =   "5006"
      Top             =   480
      Width           =   1455
   End
   Begin VB.Line Line5 
      BorderWidth     =   2
      X1              =   480
      X2              =   5160
      Y1              =   5160
      Y2              =   5160
   End
   Begin VB.Line Line1 
      BorderColor     =   &H00E0E0E0&
      X1              =   240
      X2              =   8400
      Y1              =   5280
      Y2              =   5280
   End
   Begin VB.Line Line4 
      BorderColor     =   &H00E0E0E0&
      X1              =   8400
      X2              =   8400
      Y1              =   3960
      Y2              =   5280
   End
   Begin VB.Line Line3 
      BorderColor     =   &H00808080&
      X1              =   240
      X2              =   240
      Y1              =   3960
      Y2              =   5280
   End
   Begin VB.Line Line2 
      BorderColor     =   &H00808080&
      X1              =   240
      X2              =   8400
      Y1              =   3960
      Y2              =   3960
   End
   Begin VB.Label Label2 
      Caption         =   "Label1"
      Height          =   255
      Left            =   480
      TabIndex        =   23
      Tag             =   "5040"
      Top             =   1920
      Width           =   1455
   End
   Begin VB.Label Label1 
      Caption         =   "Label1"
      Height          =   255
      Left            =   480
      TabIndex        =   22
      Tag             =   "5039"
      Top             =   1440
      Width           =   1455
   End
   Begin VB.Label LabType 
      Caption         =   "Label1"
      Height          =   255
      Left            =   5280
      TabIndex        =   21
      Tag             =   "5019"
      Top             =   480
      Width           =   855
   End
   Begin VB.Label LabDescription 
      Caption         =   "Label1"
      Height          =   255
      Left            =   480
      TabIndex        =   20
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
      Top             =   3960
      Width           =   8175
   End
End
Attribute VB_Name = "frmInterfEq"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Dim M_bEvt As Boolean
Dim M_usEvt As Integer
Dim M_usDem As Integer
Dim M_dValInit As Double
Dim M_TabCartes() As TableType
Dim M_CptCartes As Long
Dim M_usID As Long
Dim M_bVerifValEvt As Boolean
Dim M_bSnmpOri As Boolean
Dim M_InfoDico As INFO_DICO

Private Sub BtAnnuler_Click()
    G_TabProjets(G_IndProjetSelect).szNomInterfEq = CHAINE_VIDE
    Unload Me
End Sub

Private Sub BtChemin_Click()

    On Error Resume Next
    OuvertureFichier.Flags = cdlOFNHideReadOnly Or cdlOFNExplorer
    OuvertureFichier.CancelError = True
    
    OuvertureFichier.DialogTitle = DllLoadResString(CLng(5041))
    
    'OuvertureFichier.Filter = "*.exe"
    OuvertureFichier.DefaultExt = EXT_EXE
    OuvertureFichier.Filter = "DevIOIE (*.exe)|DevIOIE*.exe"
    
    If OuvertureFichier.InitDir = "" Then
        OuvertureFichier.InitDir = App.Path
    End If
    
    'OuvertureFichier.FileName = "DevioIE*"
    OuvertureFichier.ShowOpen
    
    If Err = cdlCancel Then Exit Sub
    'ChExe.Text = OuvertureFichier.FileName
    ChExe.Text = OuvertureFichier.FileTitle
    BtVersion.Enabled = False
    
End Sub

Private Sub BtDoc_Click()
    'appel de la liste des docs de cet elts
    G_TabProjets(G_IndProjetSelect).usIDXEntite = M_usID
    FrmListeDoc.Show vbModal
End Sub
Private Sub BtEvt_Click()
    Me.Height = 7380
    Call FctBtEvt(Me, M_usID, M_usEvt, M_bEvt, M_bVerifValEvt)
End Sub
Private Sub BtAbonne_Click()
    Me.Height = 7380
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
Dim IDCartes As Long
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
            If (VerifMnemoUniqueBD(ChMnemo.Text, M_usID, ID_ENTITE_INTERFEQ)) Then
            
                'verifier qu'unE CARTE EST SELECT.
                If (ComboCartes.Text <> CHAINE_VIDE) Then
                
                    G_TabProjets(G_IndProjetSelect).szNomInterfEq = ChMnemo.Text
                    
                    'suivant la param select. retrouve l'ID
                    For i = 1 To M_CptCartes
                        If (M_TabCartes(i).szType = ComboCartes.Text) Then
                            IDCartes = M_TabCartes(i).usIdType
                        End If
                    Next i
                    
                    'si existant
                    If (M_usID > 0) Then
                        'maj de la table
                        Texte = "SELECT * FROM " & TABLE_INTERFEQ & " WHERE " _
                                & COL_ID_INTERFEQ & "= " & M_usID
                        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                        If cpt > 0 Then
                            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                            G_TabProjets(G_IndProjetSelect).RstProjet.Edit
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_INTERFEQ) = ChMnemo.Text
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_INTERFEQ) = ChDescription.Text
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_FICHIER_INTERFEQ) = ChExe.Text
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARG_INTERFEQ) = ChArg.Text
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_ECRAN_INTERFEQ) = CheckEcran.Value
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_INTERFEQ) = Check1.Value
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_INTERFEQ) = Check2.Value
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_INTERFEQ) = Check3.Value
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_INTERFEQ) = Check4.Value
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_INTERFEQ) = M_usEvt
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDCARTES_INTERFEQ) = IDCartes
                            If (chNbMaxService.Text = CHAINE_VIDE) Then
                                'renseigne la valeur par def 3
                                chNbMaxService.Text = 3
                            End If
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_NBMAXSERVICE_INTERFEQ) = CInt(chNbMaxService.Text)
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_INTERFEQ) = chAdresseEsclave.Text
                            If (chNbReprise.Text = CHAINE_VIDE) Then
                                chNbReprise.Text = 1
                            End If
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_NBMAXTENTATIVE_INTERFEQ) = CInt(chNbReprise.Text)
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_TIMEOUT_INTERFEQ) = CLng(chAttente.Text)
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
                        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_INTERFEQ)
                        G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_INTERFEQ) = ChMnemo.Text
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_INTERFEQ) = ChDescription.Text
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_FICHIER_INTERFEQ) = ChExe.Text
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARG_INTERFEQ) = ChArg.Text
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ECRAN_INTERFEQ) = CheckEcran.Value
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_INTERFEQ) = Check1.Value
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_INTERFEQ) = Check2.Value
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_INTERFEQ) = Check3.Value
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_INTERFEQ) = Check4.Value
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_INTERFEQ) = M_usEvt
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDCARTES_INTERFEQ) = IDCartes
                        If (chNbMaxService.Text = CHAINE_VIDE) Then
                            'renseigne la valeur par def 3
                            chNbMaxService.Text = 3
                        End If
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_NBMAXSERVICE_INTERFEQ) = CInt(chNbMaxService.Text)
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_INTERFEQ) = chAdresseEsclave.Text
                        If (chNbReprise.Text = CHAINE_VIDE) Then
                            chNbReprise.Text = 1
                        End If
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_NBMAXTENTATIVE_INTERFEQ) = CInt(chNbReprise.Text)
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_TIMEOUT_INTERFEQ) = CLng(chAttente.Text)
                        'Maj dans la table
                        G_TabProjets(G_IndProjetSelect).RstProjet.Update
                        
                        '=========================================
                        'Maj DICO
                        'recupere le nouveau id
                        Texte = "SELECT " & COL_ID_INTERFEQ & " FROM " & TABLE_INTERFEQ & " WHERE " _
                                & COL_MNEMO_INTERFEQ & "='" & ChMnemo.Text & "'"
                        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                        If (cpt > 0) Then
                            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_INTERFEQ)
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
                        M_InfoDico.usType = DEVIO_EQUIPMENT_INTERFACE
                        M_InfoDico.lNumEq = 0
                        If (RechercheIndiceDico(M_InfoDico)) Then
                            Retour = MajInfoDico(M_InfoDico, True)
                        Else
                            Retour = MajInfoDico(M_InfoDico, False)
                        End If
                        '=========================================
                        
                    End If
                    'maj de la bd bin
                    Retour = MajBDBinInterfEq(M_InfoDico)
                    
                    'mise a jour de la liste view
                    G_TabProjets(G_IndProjetSelect).frmD.MajListeInterfEq
                    'si type snmp
                    If (Check4.Value = 1) Then
                        If (M_usID > 0) Then
                            lNumType = M_usID
                        Else
                            'recupere le nouveau id
                            Texte = "SELECT " & COL_ID_INTERFEQ & " FROM " & TABLE_INTERFEQ & " WHERE " _
                                    & COL_MNEMO_INTERFEQ & "='" & ChMnemo.Text & "'"
                            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                            If (cpt > 0) Then
                                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_INTERFEQ)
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
                                        
                            Call MajTableSnmp(lNumType, DEVIO_EQUIPMENT_INTERFACE, szAdrSnmp)
                            M_bSnmpOri = True
                        End If
                    Else
                        'si existant
                        If (M_usID > 0) Then
                            Call SupprimeAdrSnmp(M_usID, DEVIO_EQUIPMENT_INTERFACE)
                            M_bSnmpOri = False
                        End If
                    End If
                    
                    Call IncrementeVersion
                    

                    'Maj de la struct proto
                    Call ChargeDLLProto
                    BtVersion.Enabled = True
                    Unload Me
                Else
                    'message d'erreur type non renseigné
                    msg = DllLoadResString(CLng(5034))
                    titre = DllLoadResString(CLng(5001))
                    style = vbOKOnly + vbCritical
                    reponse = MsgBox(msg, style, titre)
                    ComboCartes.SetFocus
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

Private Sub BtVersion_Click()
Dim ChVersionC As String
Dim ChVersion As String

    ChVersion = DllLoadResString(CLng(5207))
    If (M_usID > 0) Then
        'verifie si le controle d'adresse est possible
        bCharge = False
        For Y = 0 To 50
            If (M_usID = G_TabProjets(G_IndProjetSelect).stProto(Y).lIDInterfEq) Then
                If (G_TabProjets(G_IndProjetSelect).stProto(Y).NomProtoDLL <> CHAINE_VIDE) Then
                    bCharge = True
                    Exit For
                End If
            End If
        Next Y
        If (bCharge = True) Then
            'init de la chaine a 51 caract
            ChVersionC = String(51, "a")
            Retour = DevIOProtoVBVersion(G_TabProjets(G_IndProjetSelect).stProto(Y).NomProtoDLL, ChVersionC)
            If (Retour = DEVIO_RETOUR_OK) Then
                Call TraiteChaineC(ChVersionC, ChVersion)
                If (ChVersion = CHAINE_VIDE) Then
                    ChVersion = DllLoadResString(CLng(5207))
                End If
            End If
        End If
    End If
    'message de version
    titre = DllLoadResString(CLng(1073))
    style = vbOKOnly + vbQuestion
    reponse = MsgBox(ChVersion, style, titre)

End Sub

Private Sub chAttente_Change()
    'verifier que le carac saisie est un numerique (0 à 9)
    lng = Len(chAttente.Text)
    chTmp = chAttente.Text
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
        chAttente.Text = 0
    End If
End Sub

Private Sub ChExe_Change()
    BtVersion.Enabled = False
End Sub

Private Sub chNbMaxService_Change()
    'verifier que le carac saisie est un numerique (0 à 9)
    lng = Len(chNbMaxService.Text)
    chTmp = chNbMaxService.Text
    For i = 1 To lng
        c = Mid(chTmp, i, 1)
        If (c < "0") Or (c > "9") Then
            'carac
            bCaracInterdit = True
        End If
    Next i
    If (bCaracInterdit = False) Then
        If (chNbMaxService.Text <> CHAINE_VIDE) Then
            If (CInt(chNbMaxService.Text) < 1) Or (CInt(chNbMaxService.Text) > 254) Then
                'message d'erreur
                msg = DllLoadResString(CLng(5027))
                titre = DllLoadResString(CLng(5001))
                style = vbOKOnly + vbCritical
                reponse = MsgBox(msg, style, titre)
                chNbMaxService.Text = 3
            End If
        End If
    Else
        'message d'erreur
        msg = DllLoadResString(CLng(5028))
        titre = DllLoadResString(CLng(5001))
        style = vbOKOnly + vbCritical
        reponse = MsgBox(msg, style, titre)
        chNbMaxService.Text = 3
    End If
End Sub

Private Sub chNbReprise_Change()
    'verifier que le carac saisie est un numerique (0 à 9)
    lng = Len(chNbReprise.Text)
    chTmp = chNbReprise.Text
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
        chNbReprise.Text = 1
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
        Call objHelp.Show(App.HelpFile, "W1", 73)
        
        'Destruction de l'objet
        Set objHelp = Nothing
    End If
    'si c'est la touche ECHAP on ferme la fenetre
    If (KeyCode = vbKeyEscape) Then
        BtAnnuler_Click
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
    ' chgt vu avec Eric D le 4/04/03
    'ChMnemo.MaxLength = MAX_CAR_MNEMO
    ChMnemo.MaxLength = MAX_CAR_MNEMO_APIRIC
    ChDescription.MaxLength = MAX_CAR_DESCRIPTION
    ChExe.MaxLength = MAX_CAR_PATH
    ChArg.MaxLength = MAX_CAR_ARG
  
    'association de l'icone avec celui de l'arbre
    Set imgX = imIcones.Item(6)
    Me.Icon = imgX.Picture
    Me.Width = 8805
    Me.Height = 5850
    DllLoadResStrings Me
    BtAbonne.Enabled = True
    BtEvt.Enabled = True
    BtDemarrage.Enabled = False
    BtVersion.Enabled = False
    BtDoc.Enabled = True
    BtInterv.Enabled = True
    
    ChValeurEvt.Text = 1
    chValeurDem.Text = 0
    chNbReprise.Text = 1
    chNbMaxService.Text = 3
    chAttente.Text = 0
    CheckEcran.Value = 0
    'Charger la combo Carte
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_CARTES)
    M_CptCartes = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (M_CptCartes > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        M_CptCartes = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        ReDim M_TabCartes(M_CptCartes)
    End If
    For i = 1 To M_CptCartes
        'recupere l'id du type
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_CARTES)
        If IsNull(VntTempo) Then
            M_TabCartes(i).usIdType = 0
        Else
            M_TabCartes(i).usIdType = CLng(VntTempo)
        End If
        'recupere le mnemo
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_CARTES)
        If IsNull(VntTempo) Then
            M_TabCartes(i).szType = CHAINE_VIDE
        Else
            M_TabCartes(i).szType = CStr(VntTempo)
            ComboCartes.AddItem CStr(VntTempo)
        End If
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
    Next i
    'affectation de l'ID entite
    G_TabProjets(G_IndProjetSelect).usIDEntite = ID_ENTITE_INTERFEQ
    
    '@@@@@@@@@ suivant l'id de l'entite
    M_usID = G_TabProjets(G_IndProjetSelect).lIDInterfEq
    'si existant
    If (M_usID > 0) Then
        Call RenseigneParam(M_usID)
        M_InfoDico.szMnemo = ChMnemo.Text
        M_InfoDico.lNumEq = 0
        Retour = RechercheInfoDico(M_InfoDico)
    Else
        'carte par defaut
        Me.ComboCartes.ListIndex = 0
        
        BtDoc.Enabled = False
        BtInterv.Enabled = False
        M_bSnmpOri = False
        Call FctInitLoadFrmEntite(Me, M_usEvt, M_bVerifValEvt)
        
        'famille par defaut
        Me.ChValeurEvt.Text = DEVIO_EQUIPMENT_INTERFACE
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
    Texte = "SELECT * " & " FROM " & TABLE_INTERFEQ _
            & " WHERE " & COL_ID_INTERFEQ & " = " & usID
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_INTERFEQ)
        If IsNull(VntTempo) Then
            ChMnemo.Text = CHAINE_VIDE
        Else
            ChMnemo.Text = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_INTERFEQ)
        If IsNull(VntTempo) Then
            ChDescription.Text = CHAINE_VIDE
        Else
            ChDescription.Text = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_FICHIER_INTERFEQ)
        If IsNull(VntTempo) Then
            ChExe.Text = CHAINE_VIDE
        Else
            ChExe.Text = CStr(VntTempo)
            BtVersion.Enabled = True
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARG_INTERFEQ)
        If IsNull(VntTempo) Then
            ChArg.Text = CHAINE_VIDE
        Else
            ChArg.Text = CStr(VntTempo)
        End If
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ECRAN_INTERFEQ)
        If IsNull(VntTempo) Then
            CheckEcran.Value = 0
        Else
            If (CBool(VntTempo) = True) Then
                CheckEcran.Value = 1
            Else
                CheckEcran.Value = 0
            End If
        End If
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_INTERFEQ)
        If IsNull(VntTempo) Then
            Check1.Value = 0
        Else
            If (CBool(VntTempo) = True) Then
                Check1.Value = 1
            Else
                Check1.Value = 0
            End If
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_INTERFEQ)
        If IsNull(VntTempo) Then
            Check2.Value = False
        Else
            If (CBool(VntTempo) = True) Then
                Check2.Value = 1
            Else
                Check2.Value = 0
            End If
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_INTERFEQ)
        If IsNull(VntTempo) Then
            Check3.Value = False
        Else
            If (CBool(VntTempo) = True) Then
                Check3.Value = 1
            Else
                Check3.Value = 0
            End If
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_INTERFEQ)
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
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_INTERFEQ)
        If IsNull(VntTempo) Then
            M_usEvt = 0
        Else
            M_usEvt = CInt(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_INTERFEQ)
        If IsNull(VntTempo) Then
            chAdresseEsclave.Text = CHAINE_VIDE
        Else
            chAdresseEsclave.Text = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TIMEOUT_INTERFEQ)
        If IsNull(VntTempo) Then
            chAttente.Text = CHAINE_VIDE
        Else
            chAttente.Text = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_NBMAXTENTATIVE_INTERFEQ)
        If IsNull(VntTempo) Then
            chNbReprise.Text = CHAINE_VIDE
        Else
            chNbReprise.Text = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_NBMAXSERVICE_INTERFEQ)
        If IsNull(VntTempo) Then
            chNbMaxService.Text = CHAINE_VIDE
        Else
            If (VntTempo = 0) Then
                VntTempo = 3
            End If
            chNbMaxService.Text = CStr(VntTempo)
        End If
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDCARTES_INTERFEQ)
        If IsNull(VntTempo) Then
            ComboCartes.Text = CHAINE_VIDE
        Else
            'recuperer le nom de la carte par rapport à l'ID
            For Y = 0 To M_CptCartes
                If (M_TabCartes(Y).usIdType = CLng(VntTempo)) Then
                    ComboCartes.Text = M_TabCartes(Y).szType
                End If
            Next Y
        End If
    End If
End Sub
