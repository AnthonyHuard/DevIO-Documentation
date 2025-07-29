VERSION 5.00
Begin VB.Form frmParamCanal 
   BorderStyle     =   3  'Fixed Dialog
   Caption         =   "Form1"
   ClientHeight    =   6930
   ClientLeft      =   45
   ClientTop       =   330
   ClientWidth     =   8685
   FillColor       =   &H00808080&
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   LockControls    =   -1  'True
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   6930
   ScaleWidth      =   8685
   ShowInTaskbar   =   0   'False
   StartUpPosition =   1  'CenterOwner
   Tag             =   "5053"
   WhatsThisHelp   =   -1  'True
   Begin VB.Frame FrameSerie 
      Caption         =   "Frame1"
      Enabled         =   0   'False
      Height          =   2100
      Left            =   360
      TabIndex        =   22
      Tag             =   "5048"
      Top             =   2880
      Width           =   7935
      Begin VB.CommandButton btAvance 
         Caption         =   "Param. Avancées"
         Height          =   285
         Left            =   4800
         TabIndex        =   27
         Tag             =   "5393"
         Top             =   1575
         Width           =   2565
      End
      Begin VB.ComboBox ComboFormat 
         Height          =   315
         Left            =   6000
         Style           =   2  'Dropdown List
         TabIndex        =   9
         Top             =   960
         Width           =   1335
      End
      Begin VB.ComboBox ComboBits 
         Height          =   315
         Left            =   4200
         Style           =   2  'Dropdown List
         TabIndex        =   8
         Top             =   960
         Width           =   1335
      End
      Begin VB.ComboBox ComboParite 
         Height          =   315
         Left            =   2400
         Style           =   2  'Dropdown List
         TabIndex        =   7
         Top             =   960
         Width           =   1335
      End
      Begin VB.ComboBox ComboVitesse 
         Height          =   315
         Left            =   600
         Style           =   2  'Dropdown List
         TabIndex        =   6
         Top             =   960
         Width           =   1335
      End
      Begin VB.Label Label7 
         Caption         =   "Label7"
         Height          =   375
         Left            =   6000
         TabIndex        =   26
         Tag             =   "5052"
         Top             =   480
         Width           =   735
      End
      Begin VB.Label Label6 
         Caption         =   "Label6"
         Height          =   375
         Left            =   4200
         TabIndex        =   25
         Tag             =   "5051"
         Top             =   480
         Width           =   735
      End
      Begin VB.Label Label5 
         Caption         =   "Label5"
         Height          =   375
         Left            =   2400
         TabIndex        =   24
         Tag             =   "5050"
         Top             =   480
         Width           =   735
      End
      Begin VB.Label Label4 
         Caption         =   "Label4"
         Height          =   375
         Left            =   600
         TabIndex        =   23
         Tag             =   "5049"
         Top             =   480
         Width           =   735
      End
   End
   Begin VB.CheckBox CheckSerie 
      Alignment       =   1  'Right Justify
      Caption         =   "Check1"
      Height          =   255
      Left            =   480
      TabIndex        =   5
      Tag             =   "5047"
      Top             =   2520
      Width           =   1935
   End
   Begin VB.TextBox chDelaiMax 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   7080
      MaxLength       =   6
      TabIndex        =   4
      Top             =   1920
      Width           =   975
   End
   Begin VB.CommandButton BtDemarrage 
      Caption         =   "dem"
      Height          =   375
      Left            =   6720
      TabIndex        =   16
      Tag             =   "5013"
      Top             =   5535
      Width           =   1455
   End
   Begin VB.CommandButton BtEvt 
      Caption         =   "evt"
      Height          =   375
      Left            =   5160
      TabIndex        =   15
      Tag             =   "5012"
      Top             =   5535
      Width           =   1455
   End
   Begin VB.CommandButton BtDoc 
      BackColor       =   &H00C0C0C0&
      Caption         =   "doc"
      Height          =   375
      Left            =   480
      TabIndex        =   12
      Tag             =   "5014"
      Top             =   5535
      Width           =   1455
   End
   Begin VB.CommandButton BtInterv 
      Caption         =   "interv"
      Height          =   375
      Left            =   2040
      TabIndex        =   13
      Tag             =   "5015"
      Top             =   5535
      Width           =   1455
   End
   Begin VB.CommandButton BtAbonne 
      Caption         =   "abonne"
      Height          =   375
      Left            =   3600
      TabIndex        =   14
      Tag             =   "5011"
      Top             =   5535
      Width           =   1455
   End
   Begin VB.CommandButton BtValider 
      Caption         =   "Valider"
      Height          =   375
      Left            =   5160
      TabIndex        =   10
      Tag             =   "5017"
      Top             =   6135
      Width           =   1455
   End
   Begin VB.CommandButton BtAnnuler 
      BackColor       =   &H00C0C0C0&
      Caption         =   "Annuler"
      DownPicture     =   "frmParamCanal.frx":0000
      Height          =   375
      Left            =   6720
      TabIndex        =   11
      Tag             =   "5018"
      Top             =   6135
      Width           =   1455
   End
   Begin VB.TextBox ChDelaiInact 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   3120
      MaxLength       =   6
      TabIndex        =   3
      Top             =   1920
      Width           =   975
   End
   Begin VB.TextBox ChParam 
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
   Begin VB.Label LabMnemo 
      Caption         =   "Label1"
      Height          =   255
      Left            =   480
      TabIndex        =   17
      Tag             =   "5006"
      Top             =   480
      Width           =   1455
   End
   Begin VB.Line Line5 
      BorderWidth     =   2
      X1              =   480
      X2              =   5160
      Y1              =   6495
      Y2              =   6495
   End
   Begin VB.Line Line1 
      BorderColor     =   &H00E0E0E0&
      X1              =   240
      X2              =   8400
      Y1              =   6615
      Y2              =   6615
   End
   Begin VB.Line Line4 
      BorderColor     =   &H00E0E0E0&
      X1              =   8400
      X2              =   8400
      Y1              =   5295
      Y2              =   6615
   End
   Begin VB.Line Line3 
      BorderColor     =   &H00808080&
      X1              =   240
      X2              =   240
      Y1              =   5295
      Y2              =   6615
   End
   Begin VB.Line Line2 
      BorderColor     =   &H00808080&
      X1              =   240
      X2              =   8400
      Y1              =   5295
      Y2              =   5295
   End
   Begin VB.Label Label2 
      Caption         =   "Label1"
      Height          =   255
      Left            =   480
      TabIndex        =   21
      Tag             =   "5045"
      Top             =   1920
      Width           =   2535
   End
   Begin VB.Label Label1 
      Caption         =   "Label1"
      Height          =   255
      Left            =   480
      TabIndex        =   20
      Tag             =   "5009"
      Top             =   1440
      Width           =   1455
   End
   Begin VB.Label LabType 
      Caption         =   "Label1"
      Height          =   255
      Left            =   4320
      TabIndex        =   19
      Tag             =   "5046"
      Top             =   1920
      Width           =   2655
   End
   Begin VB.Label LabDescription 
      Caption         =   "Label1"
      Height          =   255
      Left            =   480
      TabIndex        =   18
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
      Top             =   5295
      Width           =   8175
   End
End
Attribute VB_Name = "frmParamCanal"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Dim M_TabType() As TableType
Dim M_usID As Long
Dim M_InfoDico As INFO_DICO

Private Sub BtAnnuler_Click()
    Unload Me
End Sub

Private Sub btAvance_Click()
    frmParamCanalAvance.Show vbModal
End Sub

Private Sub BtDoc_Click()
    'appel de la liste des docs de cet elts
    G_TabProjets(G_IndProjetSelect).usIDXEntite = M_usID
    FrmListeDoc.Show vbModal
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
Dim bParamSerie As Boolean
Dim Vitesse As Long
Dim Parite As Integer
Dim BitStop As Integer
Dim Format As Integer
Dim bUnload As Boolean

    fMainForm.sbStatusBar.Panels(4).Visible = True

    bUnload = False
    
    'verifier si le champ mnemo est renseigné
    If (ChMnemo.Text <> CHAINE_VIDE) Then
        'verifier si le champ mnemo ne comporte pas de carac interdit
        chTmp = ChMnemo.Text
        lng = Len(chTmp)
        If (VerifCaracMnemo(chTmp, lng)) Then
            ' verifier que le mnemo est unique
            If (VerifMnemoUniqueBD(ChMnemo.Text, M_usID, ID_ENTITE_PARAMCANAL)) Then
            
                'si param serie select.
                If (CheckSerie.Value = 1) Then
                
                    'verifier si param serie renseigné
                    If (ComboVitesse.Text <> CHAINE_VIDE) And _
                        (ComboParite.Text <> CHAINE_VIDE) And _
                        (ComboBits.Text <> CHAINE_VIDE) And _
                        (ComboFormat.Text <> CHAINE_VIDE) Then
                        bParamSerie = True
                        Vitesse = CLng(ComboVitesse.Text)
                        Format = CInt(ComboFormat.Text)
                        If (ComboBits.Text = "1") Then
                            BitStop = 0
                        ElseIf (ComboBits.Text = "1.5") Then
                            BitStop = 1
                        ElseIf (ComboBits.Text = "2") Then
                            BitStop = 2
                        End If
                        If (ComboParite.Text = DllLoadResString(CLng(5054))) Then
                            Parite = 0
                        ElseIf (ComboParite.Text = DllLoadResString(CLng(5056))) Then
                            Parite = 1
                        ElseIf (ComboParite.Text = DllLoadResString(CLng(5055))) Then
                            Parite = 2
                        ElseIf (ComboParite.Text = DllLoadResString(CLng(5391))) Then
                            Parite = 3
                        ElseIf (ComboParite.Text = DllLoadResString(CLng(5392))) Then
                            Parite = 4
                        End If
                        
                    Else
                        bParamSerie = False
                    End If
                Else
                    Vitesse = 0
                    Parite = 0
                    BitStop = 0
                    Format = 0
                    bParamSerie = True
                End If
                
                'si param serie OK
                If (bParamSerie = True) Then
                    'si existant
                    If (M_usID > 0) Then
                        'maj de la table
                        Texte = "SELECT * FROM " & TABLE_PARAMCANAL & " WHERE " _
                                & COL_ID_PARAMCANAL & "= " & M_usID
                        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                        If cpt > 0 Then
                            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                            G_TabProjets(G_IndProjetSelect).RstProjet.Edit
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_PARAMCANAL) = ChMnemo.Text
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_PARAMCANAL) = ChDescription.Text
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAM_PARAMCANAL) = ChParam
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_VITESSE_PARAMCANAL) = Vitesse
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARITE_PARAMCANAL) = Parite
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_STOPBIT_PARAMCANAL) = BitStop
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_DATA_PARAMCANAL) = Format
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_INACTIVITE_PARAMCANAL) = CInt(chDelaiInact.Text)
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_TIMEOUT_PARAMCANAL) = CInt(chDelaiMax.Text)
                            
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_RTSCONTROL_PARAMCANAL) = G_ParamCanalAvance.byRtsControl
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_CTSFLOWCONTROL_PARAMCANAL) = G_ParamCanalAvance.bCtsFlowControl
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_DSRFLOWCONTROL_PARAMCANAL) = G_ParamCanalAvance.bDsrFlowControl
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_DTRFLOWCONTROL_PARAMCANAL) = G_ParamCanalAvance.byDtrFlowControl
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_DSRSENSITIVITY_PARAMCANAL) = G_ParamCanalAvance.bDsrSensitivity
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_TXCONTINUEONXOFF_PARAMCANAL) = G_ParamCanalAvance.TXContinueOnXoff
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_OUTXONXOFF_PARAMCANAL) = G_ParamCanalAvance.bOutXonXoff
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_INXONXOFF_PARAMCANAL) = G_ParamCanalAvance.bInXonXoff
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_ERRORCHAR_PARAMCANAL) = G_ParamCanalAvance.bErrorChar
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_NULL_PARAMCANAL) = G_ParamCanalAvance.bNull
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_XONLIMIT_PARAMCANAL) = G_ParamCanalAvance.usXonLimit
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_XOFFLIMIT_PARAMCANAL) = G_ParamCanalAvance.usXoffLimit
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_XONCHAR_PARAMCANAL) = G_ParamCanalAvance.byXonChar
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_XOFFCHAR_PARAMCANAL) = G_ParamCanalAvance.byXoffChar
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_VALERRORCHAR_PARAMCANAL) = G_ParamCanalAvance.byErrorChar
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_EOFCHAR_PARAMCANAL) = G_ParamCanalAvance.byEofChar
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVTCHAR_PARAMCANAL) = G_ParamCanalAvance.byEvtChar
                            
                            G_TabProjets(G_IndProjetSelect).RstProjet.Update
                            
                            'maj dico
                            M_InfoDico.szDescription = ChDescription.Text
                            M_InfoDico.szMnemo = ChMnemo.Text
                            M_InfoDico.bSnmp = False
                            M_InfoDico.lNumBloc = 0
                            M_InfoDico.lNumTypeInterne = M_usID
                            Retour = MajInfoDico(M_InfoDico, False)
                            
                            bUnload = True
                            
                        End If
                        
                    Else
                        'On enregistre le nouveau
                        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_PARAMCANAL)
                        G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_PARAMCANAL) = ChMnemo.Text
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_PARAMCANAL) = ChDescription.Text
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAM_PARAMCANAL) = ChParam.Text
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_VITESSE_PARAMCANAL) = Vitesse
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARITE_PARAMCANAL) = Parite
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_STOPBIT_PARAMCANAL) = BitStop
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DATA_PARAMCANAL) = Format
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_INACTIVITE_PARAMCANAL) = CInt(chDelaiInact.Text)
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_TIMEOUT_PARAMCANAL) = CInt(chDelaiMax.Text)
                        
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_RTSCONTROL_PARAMCANAL) = G_ParamCanalAvance.byRtsControl
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_CTSFLOWCONTROL_PARAMCANAL) = G_ParamCanalAvance.bCtsFlowControl
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DSRFLOWCONTROL_PARAMCANAL) = G_ParamCanalAvance.bDsrFlowControl
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DTRFLOWCONTROL_PARAMCANAL) = G_ParamCanalAvance.byDtrFlowControl
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DSRSENSITIVITY_PARAMCANAL) = G_ParamCanalAvance.bDsrSensitivity
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_TXCONTINUEONXOFF_PARAMCANAL) = G_ParamCanalAvance.TXContinueOnXoff
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_OUTXONXOFF_PARAMCANAL) = G_ParamCanalAvance.bOutXonXoff
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_INXONXOFF_PARAMCANAL) = G_ParamCanalAvance.bInXonXoff
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ERRORCHAR_PARAMCANAL) = G_ParamCanalAvance.bErrorChar
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_NULL_PARAMCANAL) = G_ParamCanalAvance.bNull
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_XONLIMIT_PARAMCANAL) = G_ParamCanalAvance.usXonLimit
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_XOFFLIMIT_PARAMCANAL) = G_ParamCanalAvance.usXoffLimit
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_XONCHAR_PARAMCANAL) = G_ParamCanalAvance.byXonChar
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_XOFFCHAR_PARAMCANAL) = G_ParamCanalAvance.byXoffChar
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_VALERRORCHAR_PARAMCANAL) = G_ParamCanalAvance.byErrorChar
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_EOFCHAR_PARAMCANAL) = G_ParamCanalAvance.byEofChar
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVTCHAR_PARAMCANAL) = G_ParamCanalAvance.byEvtChar
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDIC_PARAMCANAL) = G_TabProjets(G_IndProjetSelect).lIDInterfCanal
                        'Maj dans la table cartes
                        G_TabProjets(G_IndProjetSelect).RstProjet.Update
                        
                       '=========================================
                       'Maj DICO
                       'recupere le nouveau id
                       Texte = "SELECT " & COL_ID_PARAMCANAL & " FROM " & TABLE_PARAMCANAL & " WHERE " _
                               & COL_MNEMO_PARAMCANAL & "='" & ChMnemo.Text & "'"
                       Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                       G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                       cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                       If (cpt > 0) Then
                           VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_PARAMCANAL)
                           If IsNull(VntTempo) Then
                               lNumType = 0
                           Else
                               lNumType = CLng(VntTempo)
                           End If
                       End If
                       
                       M_InfoDico.bSnmp = False
                       M_InfoDico.lNumBloc = 0
                       M_InfoDico.lNumTypeInterne = lNumType
                       
                       M_InfoDico.szMnemo = ChMnemo.Text
                       M_InfoDico.szDescription = ChDescription.Text
                       M_InfoDico.usType = DEVIO_CHANNEL_PARAMETERS
                       M_InfoDico.lNumEq = 0
                       If (RechercheIndiceDico(M_InfoDico)) Then
                           Retour = MajInfoDico(M_InfoDico, True)
                       Else
                           Retour = MajInfoDico(M_InfoDico, False)
                       End If
                       '=========================================
                
                    End If
                    'maj de la bd bin
                    Retour = MajBDBinParamCanal(M_InfoDico)
                    
                    'mise a jour de la liste view
                    G_TabProjets(G_IndProjetSelect).frmD.MajListeParamCanal
                    Call IncrementeVersion
                    
                Else
                    'message d'erreur param serie a renseigner
                    msg = DllLoadResString(CLng(5057))
                    titre = DllLoadResString(CLng(5001))
                    style = vbOKOnly + vbCritical
                    reponse = MsgBox(msg, style, titre)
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

Private Sub ChDelaiInact_Change()
Dim lng As Integer
Dim chTmp As String
Dim bCaracInterdit As Boolean

    'verifier que le carac saisie est un numerique (0 à 9)
    lng = Len(chDelaiInact.Text)
    chTmp = chDelaiInact.Text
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
        chDelaiInact.Text = 0
    End If
End Sub

Private Sub chDelaiMax_Change()
Dim lng As Integer
Dim chTmp As String
Dim bCaracInterdit As Boolean

    'verifier que le carac saisie est un numerique (0 à 9)
    lng = Len(chDelaiMax.Text)
    chTmp = chDelaiMax.Text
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
        chDelaiMax.Text = 0
    End If
End Sub

Private Sub CheckSerie_Click()
    If (CheckSerie.Value = 1) Then
        FrameSerie.Enabled = True
    Else
        FrameSerie.Enabled = False
    End If
End Sub


Private Sub Form_KeyDown(KeyCode As Integer, Shift As Integer)
    Dim objHelp As CHelp
    If (KeyCode = vbKeyF1) Then
        'Créer un objet de la classe CHelp
        Set objHelp = New CHelp
        
        'Appel de la méthode show avec tous ses arguments
        '@@ BG attention mettre la propriete WhatsThisHelp de la fenetre a TRUE
        Call objHelp.Show(App.HelpFile, "W1", 75)
        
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
    ChParam.MaxLength = MAX_CAR_PARAM
  
    'association de l'icone avec celui de l'arbre
    Set imgX = imIcones.Item(5)
    Me.Icon = imgX.Picture
    DllLoadResStrings Me
    BtAbonne.Enabled = False
    BtEvt.Enabled = False
    BtDemarrage.Enabled = False
    BtDoc.Enabled = True
    BtInterv.Enabled = True
    
    'charger les combos serie
    'combo Vitesse
    ComboVitesse.AddItem "75"
    ComboVitesse.AddItem "110"
    ComboVitesse.AddItem "300"
    ComboVitesse.AddItem "600"
    ComboVitesse.AddItem "1200"
    ComboVitesse.AddItem "2400"
    ComboVitesse.AddItem "4800"
    ComboVitesse.AddItem "9600"
    ComboVitesse.AddItem "14400"
    ComboVitesse.AddItem "19200"
    ComboVitesse.AddItem "38400"
    ComboVitesse.AddItem "56000"
    ComboVitesse.AddItem "57600"
    ComboVitesse.AddItem "115200"
    ComboVitesse.AddItem "128000"
    ComboVitesse.AddItem "256000"
    'combo Parité
    ComboParite.AddItem DllLoadResString(CLng(5054))
    ComboParite.AddItem DllLoadResString(CLng(5055))
    ComboParite.AddItem DllLoadResString(CLng(5056))
    ComboParite.AddItem DllLoadResString(CLng(5391))
    ComboParite.AddItem DllLoadResString(CLng(5392))
    'combo Bits stop
    ComboBits.AddItem "1"
    ComboBits.AddItem "1.5"
    ComboBits.AddItem "2"
    'combo format
    ComboFormat.AddItem "5"
    ComboFormat.AddItem "7"
    ComboFormat.AddItem "8"
    
    chDelaiMax.Text = 0
    chDelaiInact.Text = 0
    
    'affectation de l'ID entite
    G_TabProjets(G_IndProjetSelect).usIDEntite = ID_ENTITE_PARAMCANAL

    '@@@@@@@@@ suivant l'id de l'entite
    M_usID = G_TabProjets(G_IndProjetSelect).lIDParamCanal
    'si existant
    If (M_usID > 0) Then
        Call RenseigneParam(M_usID)
        M_InfoDico.szMnemo = ChMnemo.Text
        M_InfoDico.lNumEq = 0
        Retour = RechercheInfoDico(M_InfoDico)
    Else
        Call InitStructParamCanalAvance
        
        'famille par defaut
        'Me.ChValeurEvt.Text = DEVIO_CHANNEL_PARAMETERS
        
        BtDoc.Enabled = False
        BtInterv.Enabled = False
    End If
    'si version exploitation modif impossible
    If (G_usFctDevioStudio = FCT_EXPLOITATION) Then
        If G_bDebug = False Then
            Me.BtValider.Enabled = False
        End If
    End If
    
End Sub


Sub RenseigneParam(ByVal usID As Long)
Dim Texte As String
Dim VntTempo As Variant
Dim Vitesse As Long
    'select des param pour cet indice
    Texte = "SELECT * " & " FROM " & TABLE_PARAMCANAL _
            & " WHERE " & COL_ID_PARAMCANAL & " = " & usID
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_PARAMCANAL)
        If IsNull(VntTempo) Then
            ChMnemo.Text = CHAINE_VIDE
        Else
            ChMnemo.Text = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_PARAMCANAL)
        If IsNull(VntTempo) Then
            ChDescription.Text = CHAINE_VIDE
        Else
            ChDescription.Text = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAM_PARAMCANAL)
        If IsNull(VntTempo) Then
            ChParam.Text = CHAINE_VIDE
        Else
            ChParam.Text = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_INACTIVITE_PARAMCANAL)
        If IsNull(VntTempo) Then
            chDelaiInact.Text = 0
        Else
            chDelaiInact.Text = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TIMEOUT_PARAMCANAL)
        If IsNull(VntTempo) Then
            chDelaiMax.Text = 0
        Else
            chDelaiMax.Text = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_VITESSE_PARAMCANAL)
        If IsNull(VntTempo) Then
            Vitesse = 0
        Else
            Vitesse = CLng(VntTempo)
        End If
        'si vitesse = 0 -> pas type serie
        If (Vitesse = 0) Then
            CheckSerie.Value = 0
        Else
            CheckSerie.Value = 1
            ComboVitesse.Text = CStr(Vitesse)
            'format
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DATA_PARAMCANAL)
            If IsNull(VntTempo) Then
                ComboFormat.Text = CHAINE_VIDE
            Else
                ComboFormat.Text = CStr(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARITE_PARAMCANAL)
            If IsNull(VntTempo) Then
                ComboParite.Text = CHAINE_VIDE
            Else
                Parite = CInt(VntTempo)
                If (Parite = 0) Then
                    ComboParite.Text = DllLoadResString(CLng(5054))
                ElseIf (Parite = 1) Then
                    ComboParite.Text = DllLoadResString(CLng(5056))
                ElseIf (Parite = 2) Then
                    ComboParite.Text = DllLoadResString(CLng(5055))
                ElseIf (Parite = 3) Then
                    ComboParite.Text = DllLoadResString(CLng(5391))
                ElseIf (Parite = 4) Then
                    ComboParite.Text = DllLoadResString(CLng(5392))
                End If
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_STOPBIT_PARAMCANAL)
            If IsNull(VntTempo) Then
                ComboBits.Text = CHAINE_VIDE
            Else
                BitStop = CInt(VntTempo)
                If (BitStop = 0) Then
                    ComboBits.Text = "1"
                ElseIf (BitStop = 1) Then
                    ComboBits.Text = "1.5"
                ElseIf (BitStop = 2) Then
                    ComboBits.Text = "2"
                End If
            End If
            
        End If
        ''''''''''''''
        'param avances
        ''''''''''''''
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_RTSCONTROL_PARAMCANAL)
        If IsNull(VntTempo) Then
            G_ParamCanalAvance.byRtsControl = 0
        Else
            G_ParamCanalAvance.byRtsControl = CByte(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_CTSFLOWCONTROL_PARAMCANAL)
        If IsNull(VntTempo) Then
            G_ParamCanalAvance.bCtsFlowControl = False
        Else
            G_ParamCanalAvance.bCtsFlowControl = CBool(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DSRFLOWCONTROL_PARAMCANAL)
        If IsNull(VntTempo) Then
            G_ParamCanalAvance.bDsrFlowControl = False
        Else
            G_ParamCanalAvance.bDsrFlowControl = CBool(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DTRFLOWCONTROL_PARAMCANAL)
        If IsNull(VntTempo) Then
            G_ParamCanalAvance.byDtrFlowControl = 0
        Else
            G_ParamCanalAvance.byDtrFlowControl = CByte(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DSRSENSITIVITY_PARAMCANAL)
        If IsNull(VntTempo) Then
            G_ParamCanalAvance.bDsrSensitivity = False
        Else
            G_ParamCanalAvance.bDsrSensitivity = CBool(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TXCONTINUEONXOFF_PARAMCANAL)
        If IsNull(VntTempo) Then
            G_ParamCanalAvance.TXContinueOnXoff = False
        Else
            G_ParamCanalAvance.TXContinueOnXoff = CBool(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_OUTXONXOFF_PARAMCANAL)
        If IsNull(VntTempo) Then
            G_ParamCanalAvance.bOutXonXoff = False
        Else
            G_ParamCanalAvance.bOutXonXoff = CBool(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_INXONXOFF_PARAMCANAL)
        If IsNull(VntTempo) Then
            G_ParamCanalAvance.bInXonXoff = False
        Else
            G_ParamCanalAvance.bInXonXoff = CBool(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ERRORCHAR_PARAMCANAL)
        If IsNull(VntTempo) Then
            G_ParamCanalAvance.bErrorChar = False
        Else
            G_ParamCanalAvance.bErrorChar = CBool(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_NULL_PARAMCANAL)
        If IsNull(VntTempo) Then
            G_ParamCanalAvance.bNull = False
        Else
            G_ParamCanalAvance.bNull = CBool(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_XONLIMIT_PARAMCANAL)
        If IsNull(VntTempo) Then
            G_ParamCanalAvance.usXonLimit = 0
        Else
            G_ParamCanalAvance.usXonLimit = CLng(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_XOFFLIMIT_PARAMCANAL)
        If IsNull(VntTempo) Then
            G_ParamCanalAvance.usXoffLimit = 0
        Else
            G_ParamCanalAvance.usXoffLimit = CLng(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_XONCHAR_PARAMCANAL)
        If IsNull(VntTempo) Then
            G_ParamCanalAvance.byXonChar = 0
        Else
            G_ParamCanalAvance.byXonChar = CByte(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_XOFFCHAR_PARAMCANAL)
        If IsNull(VntTempo) Then
            G_ParamCanalAvance.byXoffChar = 0
        Else
            G_ParamCanalAvance.byXoffChar = CByte(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_VALERRORCHAR_PARAMCANAL)
        If IsNull(VntTempo) Then
            G_ParamCanalAvance.byErrorChar = 0
        Else
            G_ParamCanalAvance.byErrorChar = CByte(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EOFCHAR_PARAMCANAL)
        If IsNull(VntTempo) Then
            G_ParamCanalAvance.byEofChar = 0
        Else
            G_ParamCanalAvance.byEofChar = CByte(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVTCHAR_PARAMCANAL)
        If IsNull(VntTempo) Then
            G_ParamCanalAvance.byEvtChar = 0
        Else
            G_ParamCanalAvance.byEvtChar = CByte(VntTempo)
        End If
        
        
    End If
End Sub

Private Sub InitStructParamCanalAvance()
    G_ParamCanalAvance.bCtsFlowControl = True
    G_ParamCanalAvance.bDsrFlowControl = False
    G_ParamCanalAvance.bDsrSensitivity = False
    G_ParamCanalAvance.bErrorChar = False
    G_ParamCanalAvance.bInXonXoff = False
    G_ParamCanalAvance.bNull = False
    G_ParamCanalAvance.bOutXonXoff = False
    G_ParamCanalAvance.byDtrFlowControl = CONTROL_ENABLE
    G_ParamCanalAvance.byEofChar = DEF_EOFCHAR
    G_ParamCanalAvance.byErrorChar = DEF_ERRORCHAR
    G_ParamCanalAvance.byEvtChar = DEF_EVTCHAR
    G_ParamCanalAvance.byRtsControl = CONTROL_HANDSHAKE
    G_ParamCanalAvance.byXoffChar = DEF_XOFFCHAR
    G_ParamCanalAvance.byXonChar = DEF_XONCHAR
    G_ParamCanalAvance.TXContinueOnXoff = False
    G_ParamCanalAvance.usXoffLimit = DEF_XOFFLIMIT
    G_ParamCanalAvance.usXonLimit = DEF_XONLIMIT
End Sub
