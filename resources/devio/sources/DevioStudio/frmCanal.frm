VERSION 5.00
Begin VB.Form frmCanal 
   BorderStyle     =   3  'Fixed Dialog
   Caption         =   "Form1"
   ClientHeight    =   7230
   ClientLeft      =   45
   ClientTop       =   330
   ClientWidth     =   8685
   FillColor       =   &H00808080&
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   LockControls    =   -1  'True
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   7230
   ScaleWidth      =   8685
   ShowInTaskbar   =   0   'False
   StartUpPosition =   1  'CenterOwner
   Tag             =   "5062"
   WhatsThisHelp   =   -1  'True
   Begin VB.CommandButton BtSelectionIE 
      Caption         =   "Command1"
      Height          =   300
      Left            =   6405
      TabIndex        =   9
      Tag             =   "5477"
      Top             =   3435
      Width           =   1680
   End
   Begin VB.TextBox chParam 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   2160
      TabIndex        =   7
      Top             =   2880
      Width           =   4815
   End
   Begin VB.CheckBox CheckEcran 
      Alignment       =   1  'Right Justify
      Caption         =   "Check4"
      Height          =   375
      Left            =   480
      TabIndex        =   8
      Tag             =   "5063"
      Top             =   3435
      Width           =   1935
   End
   Begin VB.ComboBox ComboParamCanal 
      BackColor       =   &H00FFFFFF&
      Height          =   315
      Left            =   6240
      Style           =   2  'Dropdown List
      TabIndex        =   6
      Top             =   2400
      Width           =   1815
   End
   Begin VB.ComboBox ComboCartes 
      BackColor       =   &H00FFFFFF&
      Height          =   315
      Left            =   2160
      Style           =   2  'Dropdown List
      TabIndex        =   5
      Top             =   2400
      Width           =   1815
   End
   Begin VB.Frame Frame1 
      Caption         =   "Frame1"
      Height          =   1215
      Left            =   255
      TabIndex        =   22
      Top             =   5775
      Width           =   8175
      Begin VB.CheckBox Check4 
         Caption         =   "Check4"
         Height          =   375
         Left            =   6600
         TabIndex        =   34
         Top             =   480
         Width           =   1455
      End
      Begin VB.TextBox chValeurDem 
         BackColor       =   &H80000003&
         Height          =   285
         Left            =   6720
         TabIndex        =   30
         Top             =   480
         Width           =   1095
      End
      Begin VB.CheckBox Check3 
         Caption         =   "Check3"
         Height          =   375
         Left            =   4680
         TabIndex        =   29
         Top             =   480
         Width           =   1455
      End
      Begin VB.CheckBox Check2 
         Caption         =   "Check2"
         Height          =   375
         Left            =   2760
         TabIndex        =   28
         Top             =   480
         Width           =   1455
      End
      Begin VB.CheckBox Check1 
         Caption         =   "Check1"
         Height          =   375
         Left            =   840
         TabIndex        =   27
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
      Left            =   6720
      TabIndex        =   16
      Tag             =   "5013"
      Top             =   4320
      Width           =   1455
   End
   Begin VB.CommandButton BtEvt 
      Caption         =   "evt"
      Height          =   375
      Left            =   5160
      TabIndex        =   15
      Tag             =   "5012"
      Top             =   4320
      Width           =   1455
   End
   Begin VB.CommandButton BtDoc 
      BackColor       =   &H00C0C0C0&
      Caption         =   "doc"
      Height          =   375
      Left            =   480
      TabIndex        =   12
      Tag             =   "5014"
      Top             =   4320
      Width           =   1455
   End
   Begin VB.CommandButton BtInterv 
      Caption         =   "interv"
      Height          =   375
      Left            =   2040
      TabIndex        =   13
      Tag             =   "5015"
      Top             =   4320
      Width           =   1455
   End
   Begin VB.CommandButton BtAbonne 
      Caption         =   "abonne"
      Height          =   375
      Left            =   3600
      TabIndex        =   14
      Tag             =   "5011"
      Top             =   4320
      Width           =   1455
   End
   Begin VB.CommandButton BtValider 
      Caption         =   "Valider"
      Height          =   375
      Left            =   5160
      TabIndex        =   10
      Tag             =   "5017"
      Top             =   4920
      Width           =   1455
   End
   Begin VB.CommandButton BtAnnuler 
      BackColor       =   &H00C0C0C0&
      Caption         =   "Annuler"
      DownPicture     =   "frmCanal.frx":0000
      Height          =   375
      Left            =   6720
      TabIndex        =   11
      Tag             =   "5018"
      Top             =   4920
      Width           =   1455
   End
   Begin VB.TextBox ChArg 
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
   Begin VB.ComboBox ComboInterf 
      BackColor       =   &H00FFFFFF&
      Enabled         =   0   'False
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
      Width           =   2535
   End
   Begin VB.Label Label3 
      Caption         =   "Label3"
      Height          =   240
      Left            =   4470
      TabIndex        =   35
      Tag             =   "5475"
      Top             =   3435
      Width           =   1695
   End
   Begin VB.Label Label6 
      Caption         =   "Label1"
      Height          =   255
      Left            =   480
      TabIndex        =   33
      Tag             =   "5060"
      Top             =   2880
      Width           =   1455
   End
   Begin VB.Label Label5 
      Caption         =   "Label1"
      Height          =   255
      Left            =   4440
      TabIndex        =   32
      Tag             =   "5061"
      Top             =   2400
      Width           =   1455
   End
   Begin VB.Label Label4 
      Caption         =   "Label1"
      Height          =   255
      Left            =   480
      TabIndex        =   31
      Tag             =   "5019"
      Top             =   2400
      Width           =   1455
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
      Y1              =   5280
      Y2              =   5280
   End
   Begin VB.Line Line1 
      BorderColor     =   &H00E0E0E0&
      X1              =   240
      X2              =   8400
      Y1              =   5400
      Y2              =   5400
   End
   Begin VB.Line Line4 
      BorderColor     =   &H00E0E0E0&
      X1              =   8400
      X2              =   8400
      Y1              =   4080
      Y2              =   5400
   End
   Begin VB.Line Line3 
      BorderColor     =   &H00808080&
      X1              =   240
      X2              =   240
      Y1              =   4080
      Y2              =   5400
   End
   Begin VB.Line Line2 
      BorderColor     =   &H00808080&
      X1              =   240
      X2              =   8400
      Y1              =   4080
      Y2              =   4080
   End
   Begin VB.Label Label2 
      Caption         =   "Label1"
      Height          =   255
      Left            =   480
      TabIndex        =   21
      Tag             =   "5040"
      Top             =   1920
      Width           =   1455
   End
   Begin VB.Label Label1 
      Caption         =   "Label1"
      Height          =   255
      Left            =   480
      TabIndex        =   20
      Tag             =   "5008"
      Top             =   1440
      Width           =   1455
   End
   Begin VB.Label LabType 
      Caption         =   "Label1"
      Height          =   255
      Left            =   4800
      TabIndex        =   19
      Tag             =   "5043"
      Top             =   480
      Width           =   1335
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
      Top             =   4080
      Width           =   8175
   End
End
Attribute VB_Name = "frmCanal"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Dim M_bEvt As Boolean
Dim M_usEvt As Integer
Dim M_usDem As Integer
Dim M_dValInit As Double
Dim M_usID As Long
Dim M_TabInterf() As TableType
Dim M_TabCartes() As TableType
Dim M_TabParam() As TableType
Dim M_CptInterf As Long
Dim M_CptCartes As Long
Dim M_CptParam As Long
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
    Me.Height = 7605
    Call FctBtEvt(Me, M_usID, M_usEvt, M_bEvt, M_bVerifValEvt)
End Sub
Private Sub BtAbonne_Click()
    Me.Height = 7605
    Call FctBtAbonne(Me)
End Sub

Private Sub BtInterv_Click()
    'appel de la liste des intervs de cet elts
    G_TabProjets(G_IndProjetSelect).usIDXEntite = M_usID
    FrmListeInterv.Show vbModal
End Sub

Private Sub BtSelectionIE_Click()
    FrmSelInterfEq.Show vbModal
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

    fMainForm.sbStatusBar.Panels(4).Visible = True

    bUnload = False
    
    'verifier si le champ mnemo est renseigné
    If (ChMnemo.Text <> CHAINE_VIDE) Then
        'verifier si le champ mnemo ne comporte pas de carac interdit
        chTmp = ChMnemo.Text
        lng = Len(chTmp)
        If (VerifCaracMnemo(chTmp, lng)) Then
            ' verifier que le mnemo est unique
            If (VerifMnemoUniqueBD(ChMnemo.Text, M_usID, ID_ENTITE_CANAL)) Then
            
                'verifier qu'une interf est select.
                If (ComboInterf.Text <> CHAINE_VIDE) Then
                    'verifie qu'une carte est select.
                    If (ComboCartes.Text <> CHAINE_VIDE) Then
                        'verifie qu'une carte est select.
                        If (ComboParamCanal.Text <> CHAINE_VIDE) Then
                            'suivant l'interf select. retrouve l'ID
                            For i = 1 To M_CptInterf
                                If (M_TabInterf(i).szType = ComboInterf.Text) Then
                                    IDInterf = M_TabInterf(i).usIdType
                                End If
                            Next i
                            'suivant la carte select. retrouve l'ID
                            For i = 1 To M_CptCartes
                                If (M_TabCartes(i).szType = ComboCartes.Text) Then
                                    IDCarte = M_TabCartes(i).usIdType
                                End If
                            Next i
                            'suivant la param select. retrouve l'ID
                            For i = 1 To M_CptParam
                                If (M_TabParam(i).szType = ComboParamCanal.Text) Then
                                    IDParam = M_TabParam(i).usIdType
                                End If
                            Next i
                            
                            'si existant
                            If (M_usID > 0) Then
                                'maj de la table
                                Texte = "SELECT * FROM " & TABLE_CANAL & " WHERE " _
                                        & COL_ID_CANAL & "= " & M_usID
                                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                                If cpt > 0 Then
                                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                                    G_TabProjets(G_IndProjetSelect).RstProjet.Edit
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_CANAL) = ChMnemo.Text
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_CANAL) = ChDescription.Text
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_CANAL) = ChAdresse.Text
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_CANAL) = chParam.Text
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARG_CANAL) = ChArg.Text
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_CANAL) = Check1.Value
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_CANAL) = Check2.Value
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_CANAL) = Check3.Value
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_CANAL) = Check4.Value
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_ECRAN_CANAL) = CheckEcran.Value
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_CANAL) = M_usEvt
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDINTERFCANAL_CANAL) = IDInterf
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDCARTE_CANAL) = IDCarte
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDPARAMCANAL_CANAL) = IDParam
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDIE1_CANAL) = _
                                            G_TabProjets(G_IndProjetSelect).TabInterfEq(0).usIdType
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDIE2_CANAL) = _
                                            G_TabProjets(G_IndProjetSelect).TabInterfEq(1).usIdType
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDIE3_CANAL) = _
                                            G_TabProjets(G_IndProjetSelect).TabInterfEq(2).usIdType
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDIE4_CANAL) = _
                                            G_TabProjets(G_IndProjetSelect).TabInterfEq(3).usIdType
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDIE5_CANAL) = _
                                            G_TabProjets(G_IndProjetSelect).TabInterfEq(4).usIdType
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDIE6_CANAL) = _
                                            G_TabProjets(G_IndProjetSelect).TabInterfEq(5).usIdType
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDIE7_CANAL) = _
                                            G_TabProjets(G_IndProjetSelect).TabInterfEq(6).usIdType
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDIE8_CANAL) = _
                                            G_TabProjets(G_IndProjetSelect).TabInterfEq(7).usIdType
                                            
                                    'If (G_TabProjets(G_IndProjetSelect).TabInterfEq(0).szParam = CHAINE_VIDE) Then
                                    '    G_TabProjets(G_IndProjetSelect).TabInterfEq(0).szParam = CHAINE_ESPACE
                                    'End If
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMIE1_CANAL) = _
                                            G_TabProjets(G_IndProjetSelect).TabInterfEq(0).szParam
                                            
                                    'If (G_TabProjets(G_IndProjetSelect).TabInterfEq(1).szParam = CHAINE_VIDE) Then
                                    '    G_TabProjets(G_IndProjetSelect).TabInterfEq(1).szParam = CHAINE_ESPACE
                                    'End If
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMIE2_CANAL) = _
                                            G_TabProjets(G_IndProjetSelect).TabInterfEq(1).szParam
                                            
                                    'If (G_TabProjets(G_IndProjetSelect).TabInterfEq(2).szParam = CHAINE_VIDE) Then
                                    '    G_TabProjets(G_IndProjetSelect).TabInterfEq(2).szParam = CHAINE_ESPACE
                                    'End If
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMIE3_CANAL) = _
                                            G_TabProjets(G_IndProjetSelect).TabInterfEq(2).szParam
                                            
                                    'If (G_TabProjets(G_IndProjetSelect).TabInterfEq(3).szParam = CHAINE_VIDE) Then
                                    '    G_TabProjets(G_IndProjetSelect).TabInterfEq(3).szParam = CHAINE_ESPACE
                                    'End If
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMIE4_CANAL) = _
                                            G_TabProjets(G_IndProjetSelect).TabInterfEq(3).szParam
                                            
                                    'If (G_TabProjets(G_IndProjetSelect).TabInterfEq(4).szParam = CHAINE_VIDE) Then
                                    '    G_TabProjets(G_IndProjetSelect).TabInterfEq(4).szParam = CHAINE_ESPACE
                                    'End If
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMIE5_CANAL) = _
                                            G_TabProjets(G_IndProjetSelect).TabInterfEq(4).szParam
                                            
                                    'If (G_TabProjets(G_IndProjetSelect).TabInterfEq(5).szParam = CHAINE_VIDE) Then
                                    '    G_TabProjets(G_IndProjetSelect).TabInterfEq(5).szParam = CHAINE_ESPACE
                                    'End If
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMIE6_CANAL) = _
                                            G_TabProjets(G_IndProjetSelect).TabInterfEq(5).szParam
                                            
                                    'If (G_TabProjets(G_IndProjetSelect).TabInterfEq(6).szParam = CHAINE_VIDE) Then
                                    '    G_TabProjets(G_IndProjetSelect).TabInterfEq(6).szParam = CHAINE_ESPACE
                                    'End If
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMIE7_CANAL) = _
                                            G_TabProjets(G_IndProjetSelect).TabInterfEq(6).szParam
                                            
                                    'If (G_TabProjets(G_IndProjetSelect).TabInterfEq(7).szParam = CHAINE_VIDE) Then
                                    '    G_TabProjets(G_IndProjetSelect).TabInterfEq(7).szParam = CHAINE_ESPACE
                                    'End If
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMIE8_CANAL) = _
                                            G_TabProjets(G_IndProjetSelect).TabInterfEq(7).szParam
                                            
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
                                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_CANAL)
                                G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_ECRAN_CANAL) = CheckEcran.Value
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_CANAL) = ChMnemo.Text
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_CANAL) = ChDescription.Text
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_CANAL) = ChAdresse.Text
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_CANAL) = chParam.Text
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARG_CANAL) = ChArg.Text
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_CANAL) = Check1.Value
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_CANAL) = Check2.Value
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_CANAL) = Check3.Value
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_CANAL) = Check4.Value
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_CANAL) = M_usEvt
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDINTERFCANAL_CANAL) = IDInterf
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDCARTE_CANAL) = IDCarte
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDPARAMCANAL_CANAL) = IDParam
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDIE1_CANAL) = _
                                        G_TabProjets(G_IndProjetSelect).TabInterfEq(0).usIdType
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDIE2_CANAL) = _
                                        G_TabProjets(G_IndProjetSelect).TabInterfEq(1).usIdType
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDIE3_CANAL) = _
                                        G_TabProjets(G_IndProjetSelect).TabInterfEq(2).usIdType
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDIE4_CANAL) = _
                                        G_TabProjets(G_IndProjetSelect).TabInterfEq(3).usIdType
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDIE5_CANAL) = _
                                        G_TabProjets(G_IndProjetSelect).TabInterfEq(4).usIdType
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDIE6_CANAL) = _
                                        G_TabProjets(G_IndProjetSelect).TabInterfEq(5).usIdType
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDIE7_CANAL) = _
                                        G_TabProjets(G_IndProjetSelect).TabInterfEq(6).usIdType
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDIE8_CANAL) = _
                                        G_TabProjets(G_IndProjetSelect).TabInterfEq(7).usIdType
                                
                                'If (G_TabProjets(G_IndProjetSelect).TabInterfEq(0).szParam = CHAINE_VIDE) Then
                                '    G_TabProjets(G_IndProjetSelect).TabInterfEq(0).szParam = CHAINE_ESPACE
                                'End If
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMIE1_CANAL) = _
                                        G_TabProjets(G_IndProjetSelect).TabInterfEq(0).szParam
                                        
                                'If (G_TabProjets(G_IndProjetSelect).TabInterfEq(1).szParam = CHAINE_VIDE) Then
                                '    G_TabProjets(G_IndProjetSelect).TabInterfEq(1).szParam = CHAINE_ESPACE
                                'End If
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMIE2_CANAL) = _
                                        G_TabProjets(G_IndProjetSelect).TabInterfEq(1).szParam
                                        
                                'If (G_TabProjets(G_IndProjetSelect).TabInterfEq(2).szParam = CHAINE_VIDE) Then
                                '    G_TabProjets(G_IndProjetSelect).TabInterfEq(2).szParam = CHAINE_ESPACE
                                'End If
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMIE3_CANAL) = _
                                        G_TabProjets(G_IndProjetSelect).TabInterfEq(2).szParam
                                        
                                'If (G_TabProjets(G_IndProjetSelect).TabInterfEq(3).szParam = CHAINE_VIDE) Then
                                '    G_TabProjets(G_IndProjetSelect).TabInterfEq(3).szParam = CHAINE_ESPACE
                                'End If
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMIE4_CANAL) = _
                                        G_TabProjets(G_IndProjetSelect).TabInterfEq(3).szParam
                                        
                                'If (G_TabProjets(G_IndProjetSelect).TabInterfEq(4).szParam = CHAINE_VIDE) Then
                                '    G_TabProjets(G_IndProjetSelect).TabInterfEq(4).szParam = CHAINE_ESPACE
                                'End If
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMIE5_CANAL) = _
                                        G_TabProjets(G_IndProjetSelect).TabInterfEq(4).szParam
                                        
                                'If (G_TabProjets(G_IndProjetSelect).TabInterfEq(5).szParam = CHAINE_VIDE) Then
                                '    G_TabProjets(G_IndProjetSelect).TabInterfEq(5).szParam = CHAINE_ESPACE
                                'End If
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMIE6_CANAL) = _
                                        G_TabProjets(G_IndProjetSelect).TabInterfEq(5).szParam
                                        
                                'If (G_TabProjets(G_IndProjetSelect).TabInterfEq(6).szParam = CHAINE_VIDE) Then
                                '    G_TabProjets(G_IndProjetSelect).TabInterfEq(6).szParam = CHAINE_ESPACE
                                'End If
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMIE7_CANAL) = _
                                        G_TabProjets(G_IndProjetSelect).TabInterfEq(6).szParam
                                        
                                'If (G_TabProjets(G_IndProjetSelect).TabInterfEq(7).szParam = CHAINE_VIDE) Then
                                '    G_TabProjets(G_IndProjetSelect).TabInterfEq(7).szParam = CHAINE_ESPACE
                                'End If
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMIE8_CANAL) = _
                                        G_TabProjets(G_IndProjetSelect).TabInterfEq(7).szParam
                                
                                'Maj dans la table cartes
                                G_TabProjets(G_IndProjetSelect).RstProjet.Update
                                
                                '=========================================
                                'Maj DICO
                                'recupere le nouveau id
                                Texte = "SELECT " & COL_ID_CANAL & " FROM " & TABLE_CANAL & " WHERE " _
                                        & COL_MNEMO_CANAL & "='" & ChMnemo.Text & "'"
                                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                                If (cpt > 0) Then
                                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_CANAL)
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
                                M_InfoDico.usType = DEVIO_CHANNEL
                                M_InfoDico.lNumEq = 0
                                If (RechercheIndiceDico(M_InfoDico)) Then
                                    Retour = MajInfoDico(M_InfoDico, True)
                                Else
                                    Retour = MajInfoDico(M_InfoDico, False)
                                End If
                                '=========================================
                                
                            End If
                            'maj de la bd bin
                            Retour = MajBDBinCanal(M_InfoDico)
                            
                            'mise a jour de la liste view
                            G_TabProjets(G_IndProjetSelect).frmD.MajListeCanal
                            'si type snmp
                            If (Check4.Value = 1) Then
                                If (M_usID > 0) Then
                                    lNumType = M_usID
                                Else
                                    'recupere le nouveau id
                                    Texte = "SELECT " & COL_ID_CANAL & " FROM " & TABLE_CANAL & " WHERE " _
                                            & COL_MNEMO_CANAL & "='" & ChMnemo.Text & "'"
                                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                                    If (cpt > 0) Then
                                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_CANAL)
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
                                    Call MajTableSnmp(lNumType, DEVIO_CHANNEL, szAdrSnmp)
                                    M_bSnmpOri = True
                                End If
                            Else
                                If (M_usID > 0) Then
                                    Call SupprimeAdrSnmp(M_usID, DEVIO_CHANNEL)
                                    M_bSnmpOri = False
                                End If
                            End If
                            Call IncrementeVersion
                            'Unload Me
                        Else
                            'message d'erreur param  non renseigné
                            msg = DllLoadResString(CLng(5066))
                            titre = DllLoadResString(CLng(5001))
                            style = vbOKOnly + vbCritical
                            reponse = MsgBox(msg, style, titre)
                            ComboParamCanal.SetFocus
                        End If
                    Else
                        'message d'erreur carte non renseigné
                        msg = DllLoadResString(CLng(5065))
                        titre = DllLoadResString(CLng(5001))
                        style = vbOKOnly + vbCritical
                        reponse = MsgBox(msg, style, titre)
                        ComboCartes.SetFocus
                    End If
                Else
                    'message d'erreur interf non renseigné
                    msg = DllLoadResString(CLng(5064))
                    titre = DllLoadResString(CLng(5001))
                    style = vbOKOnly + vbCritical
                    reponse = MsgBox(msg, style, titre)
                    ComboInterf.SetFocus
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
        Call objHelp.Show(App.HelpFile, "W1", 74)
        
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
Dim szReq As String

    'limite des champs
    'ChMnemo.MaxLength = MAX_CAR_MNEMO
    ChMnemo.MaxLength = MAX_CAR_MNEMO_APIRIC
    ChDescription.MaxLength = MAX_CAR_DESCRIPTION
    ChAdresse.MaxLength = MAX_CAR_ADRESSE
    ChArg.MaxLength = MAX_CAR_ARG
    chParam.MaxLength = MAX_CAR_PARAM
    
    'init du tab des interf canal
    For i = 0 To MAX_INTERFEQ - 1
        G_TabProjets(G_IndProjetSelect).TabInterfEq(i).usIdType = 0
        G_TabProjets(G_IndProjetSelect).TabInterfEq(i).szParam = CHAINE_VIDE
    Next i
    
    'association de l'icone avec celui de l'arbre
    Set imgX = imIcones.Item(4)
    Me.Icon = imgX.Picture
    Me.Width = 8805
    Me.Height = 6060
    DllLoadResStrings Me
    'frmCartes.Icon = imgX.Picture
    BtAbonne.Enabled = True
    BtEvt.Enabled = True
    BtDemarrage.Enabled = False
    BtDoc.Enabled = True
    BtInterv.Enabled = True
    
    ChValeurEvt.Text = 1
    chValeurDem.Text = 0
    
    'Charger la combo interf canal
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_INTERFCANAL)
    M_CptInterf = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (M_CptInterf > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        M_CptInterf = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        ReDim M_TabInterf(M_CptInterf)
    End If
    For i = 1 To M_CptInterf
        'recupere l'ID
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_INTERFCANAL)
        If IsNull(VntTempo) Then
            M_TabInterf(i).usIdType = 0
        Else
            M_TabInterf(i).usIdType = CLng(VntTempo)
        End If
        'recupere le mnemo
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_INTERFCANAL)
        If IsNull(VntTempo) Then
            M_TabInterf(i).szType = CHAINE_VIDE
        Else
            M_TabInterf(i).szType = CStr(VntTempo)
            ComboInterf.AddItem CStr(VntTempo)
        End If
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
    Next i
    
    'init de la combo interf avec l'interf canal choisie
    For Y = 1 To M_CptInterf
        If (M_TabInterf(Y).usIdType = G_TabProjets(G_IndProjetSelect).lIDInterfCanal) Then
            M_bInit = False
            ComboInterf.Text = M_TabInterf(Y).szType
            M_bInit = False
        End If
    Next Y
    
    'Charger la combo carte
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
        'recupere l'ID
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
    
    'Charger la combo param canal
    'Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    'G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_PARAMCANAL)
    szReq = SELECTFROM & TABLE_PARAMCANAL & WHERE & _
            COL_IDIC_PARAMCANAL & " = " & G_TabProjets(G_IndProjetSelect).lIDInterfCanal & OU & _
            COL_IDIC_PARAMCANAL & " = " & ID_NULL_ENTITY
            
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
    
    M_CptParam = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    
    If (M_CptParam > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        M_CptParam = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        ReDim M_TabParam(M_CptParam)
    End If
    For i = 1 To M_CptParam
        'recupere l'ID
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_PARAMCANAL)
        If IsNull(VntTempo) Then
            M_TabParam(i).usIdType = 0
        Else
            M_TabParam(i).usIdType = CLng(VntTempo)
        End If
        'recupere le mnemo
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_PARAMCANAL)
        If IsNull(VntTempo) Then
            M_TabParam(i).szType = CHAINE_VIDE
        Else
            M_TabParam(i).szType = CStr(VntTempo)
            ComboParamCanal.AddItem CStr(VntTempo)
        End If
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
    Next i
    
    'affectation de l'ID entite
    G_TabProjets(G_IndProjetSelect).usIDEntite = ID_ENTITE_CANAL
    
    '@@@@@@@@@ suivant l'id de l'entite
    M_usID = G_TabProjets(G_IndProjetSelect).lIDCanal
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
        Me.ChValeurEvt.Text = DEVIO_CHANNEL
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
    Texte = "SELECT * " & " FROM " & TABLE_CANAL _
            & " WHERE " & COL_ID_CANAL & " = " & usID
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_CANAL)
        If IsNull(VntTempo) Then
            ChMnemo.Text = CHAINE_VIDE
        Else
            ChMnemo.Text = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_CANAL)
        If IsNull(VntTempo) Then
            ChDescription.Text = CHAINE_VIDE
        Else
            ChDescription.Text = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_CANAL)
        If IsNull(VntTempo) Then
            ChAdresse.Text = CHAINE_VIDE
        Else
            ChAdresse.Text = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_CANAL)
        If IsNull(VntTempo) Then
            chParam.Text = CHAINE_VIDE
        Else
            chParam.Text = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARG_CANAL)
        If IsNull(VntTempo) Then
            ChArg.Text = CHAINE_VIDE
        Else
            ChArg.Text = CStr(VntTempo)
        End If
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ECRAN_CANAL)
        If IsNull(VntTempo) Then
            CheckEcran.Value = 0
        Else
            If (CBool(VntTempo) = True) Then
                CheckEcran.Value = 1
            Else
                CheckEcran.Value = 0
            End If
        End If
        
        'recherche de la carte utilisé
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDCARTE_CANAL)
        If IsNull(VntTempo) Then
            ComboCartes.Text = CHAINE_VIDE
        Else
            'rechercher le mnemo  suivant l'ID
            For Y = 0 To M_CptCartes
                If (M_TabCartes(Y).usIdType = CLng(VntTempo)) Then
                    ComboCartes.Text = M_TabCartes(Y).szType
                    Exit For
                End If
            Next Y
        End If
        
        'recherche de l'interf canal utilisé
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDINTERFCANAL_CANAL)
        If IsNull(VntTempo) Then
            ComboInterf.Text = CHAINE_VIDE
        Else
            'rechercher le mnemo  suivant l'ID
            For Y = 0 To M_CptInterf
                If (M_TabInterf(Y).usIdType = CLng(VntTempo)) Then
                    ComboInterf.Text = M_TabInterf(Y).szType
                    Exit For
                End If
            Next Y
        End If

        'recherche du param canal utilisé
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDPARAMCANAL_CANAL)
        If IsNull(VntTempo) Then
            ComboParamCanal.Text = CHAINE_VIDE
        Else
            'rechercher le mnemo  suivant l'ID
            For Y = 0 To M_CptParam
                If (M_TabParam(Y).usIdType = CLng(VntTempo)) Then
                    ComboParamCanal.Text = M_TabParam(Y).szType
                    Exit For
                End If
            Next Y
        End If

        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_CANAL)
        If IsNull(VntTempo) Then
            Check1.Value = 0
        Else
            If (CBool(VntTempo) = True) Then
                Check1.Value = 1
            Else
                Check1.Value = 0
            End If
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_CANAL)
        If IsNull(VntTempo) Then
            Check2.Value = False
        Else
            If (CBool(VntTempo) = True) Then
                Check2.Value = 1
            Else
                Check2.Value = 0
            End If
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_CANAL)
        If IsNull(VntTempo) Then
            Check3.Value = False
        Else
            If (CBool(VntTempo) = True) Then
                Check3.Value = 1
            Else
                Check3.Value = 0
            End If
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_CANAL)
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
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_CANAL)
        If IsNull(VntTempo) Then
            M_usEvt = 0
        Else
            M_usEvt = CInt(VntTempo)
        End If
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDIE1_CANAL)
        If IsNull(VntTempo) Then
            G_TabProjets(G_IndProjetSelect).TabInterfEq(0).usIdType = 0
        Else
            G_TabProjets(G_IndProjetSelect).TabInterfEq(0).usIdType = CLng(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDIE2_CANAL)
        If IsNull(VntTempo) Then
            G_TabProjets(G_IndProjetSelect).TabInterfEq(1).usIdType = 0
        Else
            G_TabProjets(G_IndProjetSelect).TabInterfEq(1).usIdType = CLng(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDIE3_CANAL)
        If IsNull(VntTempo) Then
            G_TabProjets(G_IndProjetSelect).TabInterfEq(2).usIdType = 0
        Else
            G_TabProjets(G_IndProjetSelect).TabInterfEq(2).usIdType = CLng(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDIE4_CANAL)
        If IsNull(VntTempo) Then
            G_TabProjets(G_IndProjetSelect).TabInterfEq(3).usIdType = 0
        Else
            G_TabProjets(G_IndProjetSelect).TabInterfEq(3).usIdType = CLng(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDIE5_CANAL)
        If IsNull(VntTempo) Then
            G_TabProjets(G_IndProjetSelect).TabInterfEq(4).usIdType = 0
        Else
            G_TabProjets(G_IndProjetSelect).TabInterfEq(4).usIdType = CLng(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDIE6_CANAL)
        If IsNull(VntTempo) Then
            G_TabProjets(G_IndProjetSelect).TabInterfEq(5).usIdType = 0
        Else
            G_TabProjets(G_IndProjetSelect).TabInterfEq(5).usIdType = CLng(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDIE7_CANAL)
        If IsNull(VntTempo) Then
            G_TabProjets(G_IndProjetSelect).TabInterfEq(6).usIdType = 0
        Else
            G_TabProjets(G_IndProjetSelect).TabInterfEq(6).usIdType = CLng(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDIE8_CANAL)
        If IsNull(VntTempo) Then
            G_TabProjets(G_IndProjetSelect).TabInterfEq(7).usIdType = 0
        Else
            G_TabProjets(G_IndProjetSelect).TabInterfEq(7).usIdType = CLng(VntTempo)
        End If
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMIE1_CANAL)
        If IsNull(VntTempo) Then
            G_TabProjets(G_IndProjetSelect).TabInterfEq(0).szParam = CHAINE_VIDE
        Else
            G_TabProjets(G_IndProjetSelect).TabInterfEq(0).szParam = CStr(VntTempo)
            If (G_TabProjets(G_IndProjetSelect).TabInterfEq(0).szParam = CHAINE_ESPACE) Then
                G_TabProjets(G_IndProjetSelect).TabInterfEq(0).szParam = CHAINE_VIDE
            End If
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMIE2_CANAL)
        If IsNull(VntTempo) Then
            G_TabProjets(G_IndProjetSelect).TabInterfEq(1).szParam = CHAINE_VIDE
        Else
            G_TabProjets(G_IndProjetSelect).TabInterfEq(1).szParam = CStr(VntTempo)
            If (G_TabProjets(G_IndProjetSelect).TabInterfEq(1).szParam = CHAINE_ESPACE) Then
                G_TabProjets(G_IndProjetSelect).TabInterfEq(1).szParam = CHAINE_VIDE
            End If
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMIE3_CANAL)
        If IsNull(VntTempo) Then
            G_TabProjets(G_IndProjetSelect).TabInterfEq(2).szParam = CHAINE_VIDE
        Else
            G_TabProjets(G_IndProjetSelect).TabInterfEq(2).szParam = CStr(VntTempo)
            If (G_TabProjets(G_IndProjetSelect).TabInterfEq(2).szParam = CHAINE_ESPACE) Then
                G_TabProjets(G_IndProjetSelect).TabInterfEq(2).szParam = CHAINE_VIDE
            End If
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMIE4_CANAL)
        If IsNull(VntTempo) Then
            G_TabProjets(G_IndProjetSelect).TabInterfEq(3).szParam = CHAINE_VIDE
        Else
            G_TabProjets(G_IndProjetSelect).TabInterfEq(3).szParam = CStr(VntTempo)
            If (G_TabProjets(G_IndProjetSelect).TabInterfEq(3).szParam = CHAINE_ESPACE) Then
                G_TabProjets(G_IndProjetSelect).TabInterfEq(3).szParam = CHAINE_VIDE
            End If
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMIE5_CANAL)
        If IsNull(VntTempo) Then
            G_TabProjets(G_IndProjetSelect).TabInterfEq(4).szParam = CHAINE_VIDE
        Else
            G_TabProjets(G_IndProjetSelect).TabInterfEq(4).szParam = CStr(VntTempo)
            If (G_TabProjets(G_IndProjetSelect).TabInterfEq(4).szParam = CHAINE_ESPACE) Then
                G_TabProjets(G_IndProjetSelect).TabInterfEq(4).szParam = CHAINE_VIDE
            End If
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMIE6_CANAL)
        If IsNull(VntTempo) Then
            G_TabProjets(G_IndProjetSelect).TabInterfEq(5).szParam = CHAINE_VIDE
        Else
            G_TabProjets(G_IndProjetSelect).TabInterfEq(5).szParam = CStr(VntTempo)
            If (G_TabProjets(G_IndProjetSelect).TabInterfEq(5).szParam = CHAINE_ESPACE) Then
                G_TabProjets(G_IndProjetSelect).TabInterfEq(5).szParam = CHAINE_VIDE
            End If
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMIE7_CANAL)
        If IsNull(VntTempo) Then
            G_TabProjets(G_IndProjetSelect).TabInterfEq(6).szParam = CHAINE_VIDE
        Else
            G_TabProjets(G_IndProjetSelect).TabInterfEq(6).szParam = CStr(VntTempo)
            If (G_TabProjets(G_IndProjetSelect).TabInterfEq(6).szParam = CHAINE_ESPACE) Then
                G_TabProjets(G_IndProjetSelect).TabInterfEq(6).szParam = CHAINE_VIDE
            End If
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMIE8_CANAL)
        If IsNull(VntTempo) Then
            G_TabProjets(G_IndProjetSelect).TabInterfEq(7).szParam = CHAINE_VIDE
        Else
            G_TabProjets(G_IndProjetSelect).TabInterfEq(7).szParam = CStr(VntTempo)
            If (G_TabProjets(G_IndProjetSelect).TabInterfEq(7).szParam = CHAINE_ESPACE) Then
                G_TabProjets(G_IndProjetSelect).TabInterfEq(7).szParam = CHAINE_VIDE
            End If
        End If
        
    End If
End Sub
