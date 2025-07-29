VERSION 5.00
Begin VB.Form frmDatation 
   BorderStyle     =   3  'Fixed Dialog
   Caption         =   "Form1"
   ClientHeight    =   8130
   ClientLeft      =   2145
   ClientTop       =   510
   ClientWidth     =   8685
   FillColor       =   &H00808080&
   Icon            =   "frmDatation.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   LockControls    =   -1  'True
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   8130
   ScaleWidth      =   8685
   ShowInTaskbar   =   0   'False
   StartUpPosition =   1  'CenterOwner
   Tag             =   "5244"
   WhatsThisHelp   =   -1  'True
   Begin VB.TextBox ChAdresseNumSemaine 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   6000
      TabIndex        =   11
      Top             =   3360
      Width           =   2055
   End
   Begin VB.TextBox ChAdresseNumJour 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   2160
      TabIndex        =   7
      Top             =   3360
      Width           =   2055
   End
   Begin VB.TextBox ChAdresseSeconde 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   6000
      TabIndex        =   10
      Top             =   2880
      Width           =   2055
   End
   Begin VB.TextBox ChAdresseAnnee 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   2160
      TabIndex        =   6
      Top             =   2880
      Width           =   2055
   End
   Begin VB.TextBox ChAdresseMinute 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   6000
      TabIndex        =   9
      Top             =   2400
      Width           =   2055
   End
   Begin VB.TextBox ChAdresseMois 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   2160
      TabIndex        =   5
      Top             =   2400
      Width           =   2055
   End
   Begin VB.TextBox ChAdresseHeure 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   6000
      TabIndex        =   8
      Top             =   1920
      Width           =   2055
   End
   Begin VB.TextBox ChParam 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   2160
      TabIndex        =   2
      Top             =   1440
      Width           =   4815
   End
   Begin VB.CommandButton BtAide 
      Caption         =   "Aide"
      Height          =   255
      Left            =   7200
      TabIndex        =   3
      Tag             =   "5206"
      Top             =   1440
      Width           =   855
   End
   Begin VB.ComboBox ComboBloc 
      BackColor       =   &H00FFFFFF&
      Height          =   315
      Left            =   2880
      Style           =   2  'Dropdown List
      TabIndex        =   13
      Top             =   3840
      Width           =   2490
   End
   Begin VB.CheckBox CheckBloc 
      Alignment       =   1  'Right Justify
      Caption         =   "Check4"
      Height          =   255
      Left            =   480
      TabIndex        =   12
      Tag             =   "5084"
      Top             =   3840
      Width           =   1815
   End
   Begin VB.OptionButton OptionES 
      Caption         =   "Option4"
      Height          =   255
      Left            =   6360
      TabIndex        =   17
      Tag             =   "5083"
      Top             =   4440
      Width           =   1695
   End
   Begin VB.OptionButton OptionS 
      Caption         =   "Option4"
      Height          =   255
      Left            =   3420
      TabIndex        =   16
      Tag             =   "5082"
      Top             =   4440
      Width           =   1695
   End
   Begin VB.OptionButton OptionE 
      Caption         =   "Option4"
      Height          =   255
      Left            =   480
      TabIndex        =   15
      Tag             =   "5081"
      Top             =   4440
      Width           =   1695
   End
   Begin VB.TextBox chPeriode 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   7215
      MaxLength       =   6
      TabIndex        =   14
      Top             =   3840
      Width           =   735
   End
   Begin VB.Frame Frame1 
      Caption         =   "Frame1"
      Height          =   1215
      Left            =   240
      TabIndex        =   28
      Top             =   6720
      Width           =   8175
      Begin VB.CheckBox Check4 
         Caption         =   "Check4"
         Height          =   375
         Left            =   6600
         TabIndex        =   46
         Top             =   480
         Width           =   1455
      End
      Begin VB.TextBox chValeurDem 
         BackColor       =   &H80000003&
         Height          =   285
         Left            =   6720
         TabIndex        =   36
         Top             =   480
         Width           =   1095
      End
      Begin VB.CheckBox Check3 
         Caption         =   "Check3"
         Height          =   375
         Left            =   4680
         TabIndex        =   35
         Top             =   480
         Width           =   1455
      End
      Begin VB.CheckBox Check2 
         Caption         =   "Check2"
         Height          =   375
         Left            =   2760
         TabIndex        =   34
         Top             =   480
         Width           =   1455
      End
      Begin VB.CheckBox Check1 
         Caption         =   "Check1"
         Height          =   375
         Left            =   840
         TabIndex        =   33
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
         TabIndex        =   32
         Top             =   480
         Width           =   1095
      End
      Begin VB.OptionButton Option3 
         Caption         =   "Option3"
         Height          =   375
         Left            =   4560
         TabIndex        =   31
         Top             =   480
         Width           =   1815
      End
      Begin VB.OptionButton Option2 
         Caption         =   "Option2"
         Height          =   375
         Left            =   2580
         TabIndex        =   30
         Top             =   480
         Width           =   1455
      End
      Begin VB.OptionButton Option1 
         Caption         =   "Option1"
         Height          =   375
         Left            =   600
         TabIndex        =   29
         Top             =   480
         Width           =   1455
      End
   End
   Begin VB.CommandButton BtDemarrage 
      Caption         =   "dem"
      Height          =   375
      Left            =   6720
      TabIndex        =   24
      Tag             =   "5013"
      Top             =   5280
      Width           =   1455
   End
   Begin VB.CommandButton BtEvt 
      Caption         =   "evt"
      Height          =   375
      Left            =   5160
      TabIndex        =   23
      Tag             =   "5012"
      Top             =   5280
      Width           =   1455
   End
   Begin VB.CommandButton BtDoc 
      BackColor       =   &H00C0C0C0&
      Caption         =   "doc"
      Height          =   375
      Left            =   480
      TabIndex        =   20
      Tag             =   "5014"
      Top             =   5280
      Width           =   1455
   End
   Begin VB.CommandButton BtInterv 
      Caption         =   "interv"
      Height          =   375
      Left            =   2040
      TabIndex        =   21
      Tag             =   "5015"
      Top             =   5280
      Width           =   1455
   End
   Begin VB.CommandButton BtAbonne 
      Caption         =   "abonne"
      Height          =   375
      Left            =   3600
      TabIndex        =   22
      Tag             =   "5011"
      Top             =   5280
      Width           =   1455
   End
   Begin VB.CommandButton BtValider 
      Caption         =   "Valider"
      Height          =   375
      Left            =   5160
      TabIndex        =   18
      Tag             =   "5017"
      Top             =   5880
      Width           =   1455
   End
   Begin VB.CommandButton BtAnnuler 
      BackColor       =   &H00C0C0C0&
      Caption         =   "Annuler"
      DownPicture     =   "frmDatation.frx":000C
      Height          =   375
      Left            =   6720
      TabIndex        =   19
      Tag             =   "5018"
      Top             =   5880
      Width           =   1455
   End
   Begin VB.TextBox ChAdresseJour 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   2160
      TabIndex        =   4
      Top             =   1920
      Width           =   2055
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
   Begin VB.Label Label10 
      Caption         =   "Label1"
      Height          =   255
      Left            =   4440
      TabIndex        =   45
      Tag             =   "5252"
      Top             =   3360
      Width           =   1455
   End
   Begin VB.Label Label9 
      Caption         =   "Label1"
      Height          =   255
      Left            =   480
      TabIndex        =   44
      Tag             =   "5251"
      Top             =   3360
      Width           =   1455
   End
   Begin VB.Label Label8 
      Caption         =   "Label1"
      Height          =   255
      Left            =   4440
      TabIndex        =   43
      Tag             =   "5250"
      Top             =   2880
      Width           =   1455
   End
   Begin VB.Label Label7 
      Caption         =   "Label1"
      Height          =   255
      Left            =   480
      TabIndex        =   42
      Tag             =   "5247"
      Top             =   2880
      Width           =   1455
   End
   Begin VB.Label Label6 
      Caption         =   "Label1"
      Height          =   255
      Left            =   4440
      TabIndex        =   41
      Tag             =   "5249"
      Top             =   2400
      Width           =   1455
   End
   Begin VB.Label Label5 
      Caption         =   "Label1"
      Height          =   255
      Left            =   480
      TabIndex        =   40
      Tag             =   "5246"
      Top             =   2400
      Width           =   1455
   End
   Begin VB.Label Label2 
      Caption         =   "Label1"
      Height          =   255
      Left            =   4440
      TabIndex        =   39
      Tag             =   "5248"
      Top             =   1920
      Width           =   1455
   End
   Begin VB.Label Label3 
      Caption         =   "Label1"
      Height          =   255
      Left            =   480
      TabIndex        =   38
      Tag             =   "5009"
      Top             =   1440
      Width           =   1455
   End
   Begin VB.Label Label4 
      Caption         =   "Label1"
      Height          =   255
      Left            =   5520
      TabIndex        =   37
      Tag             =   "5086"
      Top             =   3840
      Width           =   1455
   End
   Begin VB.Label LabMnemo 
      Caption         =   "Label1"
      Height          =   255
      Left            =   480
      TabIndex        =   25
      Tag             =   "5006"
      Top             =   480
      Width           =   1455
   End
   Begin VB.Line Line5 
      BorderWidth     =   2
      X1              =   480
      X2              =   5160
      Y1              =   6240
      Y2              =   6240
   End
   Begin VB.Line Line1 
      BorderColor     =   &H00E0E0E0&
      X1              =   240
      X2              =   8400
      Y1              =   6360
      Y2              =   6360
   End
   Begin VB.Line Line4 
      BorderColor     =   &H00E0E0E0&
      X1              =   8400
      X2              =   8400
      Y1              =   5040
      Y2              =   6360
   End
   Begin VB.Line Line3 
      BorderColor     =   &H00808080&
      X1              =   240
      X2              =   240
      Y1              =   5040
      Y2              =   6360
   End
   Begin VB.Line Line2 
      BorderColor     =   &H00808080&
      X1              =   240
      X2              =   8400
      Y1              =   5040
      Y2              =   5040
   End
   Begin VB.Label Label1 
      Caption         =   "Label1"
      Height          =   255
      Left            =   480
      TabIndex        =   27
      Tag             =   "5245"
      Top             =   1920
      Width           =   1455
   End
   Begin VB.Label LabDescription 
      Caption         =   "Label1"
      Height          =   255
      Left            =   480
      TabIndex        =   26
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
      Top             =   5040
      Width           =   8175
   End
End
Attribute VB_Name = "frmDatation"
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
Dim M_CptBloc As Long
Dim M_TabBloc() As TableBloc
Dim M_bVerifValEvt As Boolean
Dim M_bChangeTypeIO As Boolean
Dim M_bSnmpOri As Boolean
Dim M_InfoDico As INFO_DICO

Private Sub BtAide_Click()
    Call AfficheAide(DEVIO_DATA_FILE)
End Sub

Private Sub BtAnnuler_Click()
    Unload Me
End Sub

Private Sub BtDoc_Click()
    'appel de la liste des docs de cet elts
    G_TabProjets(G_IndProjetSelect).usIDXEntite = M_usID
    FrmListeDoc.Show vbModal
End Sub

Private Sub BtEvt_Click()
    Me.Height = 8505
    Call FctBtEvt(Me, M_usID, M_usEvt, M_bEvt, M_bVerifValEvt)
End Sub
Private Sub BtDemarrage_Click()
    Me.Height = 8505
    Call FctBtDemarrage(Me, M_usID, M_usDem, M_dValInit, M_bEvt)
End Sub
Private Sub BtAbonne_Click()
    Me.Height = 8505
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
Dim lNumType As Long
Dim lIDSnmp  As Long
Dim szAdrSnmp  As String
Dim usIDBloc As Long
Dim bUnload As Boolean
Dim lIdBlocOld As Long

    fMainForm.sbStatusBar.Panels(4).Visible = True

    bUnload = False
    
    'verifier si le champ mnemo est renseigné
    If (ChMnemo.Text <> CHAINE_VIDE) Then
        'verifier si le champ mnemo ne comporte pas de carac interdit
        chTmp = ChMnemo.Text
        lng = Len(chTmp)
        If (VerifCaracMnemo(chTmp, lng)) Then
            ' verifier que le mnemo est unique
            If (VerifMnemoUniqueBD(ChMnemo.Text, M_usID, ID_ENTITE_DATATION)) Then
                'si le type bloc select
                'verifie qu 'il soit renseigné
                bErreurBloc = False
                If (CheckBloc.Value = 1) Then
                    If (ComboBloc.Text = CHAINE_VIDE) Then
                        bErreurBloc = True
                    Else
                        'retrouver l'ID du bloc
                        For i = 1 To M_CptBloc
                            If (ComboBloc.Text = M_TabBloc(i).szType) Then
                                usIDBloc = M_TabBloc(i).usIdType
                            End If
                        Next i
                    End If
                End If
                
                If (bErreurBloc = False) Then
                    'verifie l'adresse
                    '@@@@@@@ il faut verifier toutes les adresses
                    'If (VerifAdr(DEVIO_DATA_FILE, ChAdresse.Text)) Then
                        'si existant
                        If (M_usID > 0) Then
                            'maj de la table
                            Texte = "SELECT * FROM " & TABLE_DATATION & " WHERE " _
                                    & COL_ID_DATATION & "= " & M_usID
                            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                            If cpt > 0 Then
                                G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                                G_TabProjets(G_IndProjetSelect).RstProjet.Edit
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_DATATION) = ChMnemo.Text
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_DATATION) = ChDescription.Text
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRJOUR_DATATION) = ChAdresseJour.Text
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRMOIS_DATATION) = ChAdresseMois.Text
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRANNEE_DATATION) = ChAdresseAnnee.Text
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRHEURE_DATATION) = ChAdresseHeure.Text
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRMINUTE_DATATION) = ChAdresseMinute.Text
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRSECONDE_DATATION) = ChAdresseSeconde.Text
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRNUMJOUR_DATATION) = ChAdresseNumJour.Text
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRNUMSEMAINE_DATATION) = ChAdresseNumSemaine.Text
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_DATATION) = ChParam.Text
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDBLOC_DATATION) = usIDBloc
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_DATATION) = Check1.Value
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_DATATION) = Check2.Value
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_DATATION) = Check3.Value
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_DATATION) = Check4.Value
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_DATATION) = M_usEvt
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEM_DATATION) = M_usDem
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEMVALINIT_DATATION) = M_dValInit
                                If (ChPeriode.Text = CHAINE_VIDE) Then
                                    ChPeriode.Text = 0
                                End If
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_PERIODE_DATATION) = CLng(ChPeriode.Text)
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_IOTYPE_DATATION) = M_usIOType
                                G_TabProjets(G_IndProjetSelect).RstProjet.Update
                                
                                lIdBlocOld = M_InfoDico.lNumBloc
                                
                                'maj dico
                                M_InfoDico.szDescription = ChDescription.Text
                                M_InfoDico.szMnemo = ChMnemo.Text
                                M_InfoDico.bSnmp = Check4.Value
                                M_InfoDico.lNumBloc = usIDBloc
                                M_InfoDico.lNumTypeInterne = M_usID
                                Retour = MajInfoDico(M_InfoDico, False)
                                
                                bUnload = True
                                
                            End If
                            
                        Else
                            'On enregistre le nouveau
                            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_DATATION)
                            G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_DATATION) = ChMnemo.Text
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_DATATION) = ChDescription.Text
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRJOUR_DATATION) = ChAdresseJour.Text
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRMOIS_DATATION) = ChAdresseMois.Text
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRANNEE_DATATION) = ChAdresseAnnee.Text
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRHEURE_DATATION) = ChAdresseHeure.Text
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRMINUTE_DATATION) = ChAdresseMinute.Text
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRSECONDE_DATATION) = ChAdresseSeconde.Text
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRNUMJOUR_DATATION) = ChAdresseNumJour.Text
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRNUMSEMAINE_DATATION) = ChAdresseNumSemaine.Text
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_DATATION) = ChParam.Text
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDBLOC_DATATION) = usIDBloc
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_DATATION) = Check1.Value
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_DATATION) = Check2.Value
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_DATATION) = Check3.Value
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_DATATION) = Check4.Value
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_DATATION) = M_usEvt
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEM_DATATION) = M_usDem
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEMVALINIT_DATATION) = M_dValInit
                            
                            If (ChPeriode.Text = CHAINE_VIDE) Then
                                ChPeriode.Text = 0
                            End If
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_PERIODE_DATATION) = CLng(ChPeriode.Text)
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_IOTYPE_DATATION) = M_usIOType
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_DATATION) = G_TabProjets(G_IndProjetSelect).lIDEq
                            'Maj dans la table
                            G_TabProjets(G_IndProjetSelect).RstProjet.Update
                            
                            '=========================================
                            'Maj DICO
                            'recupere le nouveau id
                            Texte = "SELECT " & COL_ID_DATATION & " FROM " & TABLE_DATATION & " WHERE " _
                                    & COL_MNEMO_DATATION & "='" & ChMnemo.Text & "'" _
                                    & " AND " & COL_IDEQ_DATATION & "=" & G_TabProjets(G_IndProjetSelect).lIDEq
                            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                            If (cpt > 0) Then
                                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_DATATION)
                                If IsNull(VntTempo) Then
                                    lNumType = 0
                                Else
                                    lNumType = CLng(VntTempo)
                                End If
                            End If
                            
                            lIdBlocOld = 0
                            
                            M_InfoDico.bSnmp = Check4.Value
                            M_InfoDico.lNumBloc = usIDBloc
                            M_InfoDico.lNumTypeInterne = lNumType
                            
                            M_InfoDico.szMnemo = ChMnemo.Text
                            M_InfoDico.szDescription = ChDescription.Text
                            M_InfoDico.usType = DEVIO_DATA_DAY_TIME
                            M_InfoDico.lNumEq = G_TabProjets(G_IndProjetSelect).lIDEq
                            If (RechercheIndiceDico(M_InfoDico)) Then
                                Retour = MajInfoDico(M_InfoDico, True)
                            Else
                                Retour = MajInfoDico(M_InfoDico, False)
                            End If
                        End If
                        
                        'traitement pour blocs
                        If usIDBloc <> lIdBlocOld Then
                            'nouveau bloc
                            If usIDBloc > 0 Then
                                Retour = MajBDBinBlocSingle(usIDBloc)
                            End If
                            'ancien bloc
                            If lIdBlocOld > 0 Then
                                Retour = MajBDBinBlocSingle(lIdBlocOld)
                            End If
                        End If
                        
                        'maj bd bin
                        Retour = MajBDBinDatation(M_InfoDico)
                        
                        'mise a jour de la liste view
                        G_TabProjets(G_IndProjetSelect).frmD.MajListeDatation
                        'si type snmp
                        If (Check4.Value = 1) Then
                            If (M_usID > 0) Then
                                lNumType = M_usID
                            Else
                                'recupere le nouveau id
                                Texte = "SELECT " & COL_ID_DATATION & " FROM " & TABLE_DATATION & " WHERE " _
                                        & COL_MNEMO_DATATION & "='" & ChMnemo.Text & "'" _
                                        & " AND " & COL_IDEQ_DATATION & " =" & G_TabProjets(G_IndProjetSelect).lIDEq
                                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                                If (cpt > 0) Then
                                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_DATATION)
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
                                            
                                Call MajTableSnmp(lNumType, DEVIO_DATA_DAY_TIME, szAdrSnmp)
                                M_bSnmpOri = True
                            End If
                        Else
                            'si existant
                            If (M_usID > 0) Then
                                Call SupprimeAdrSnmp(M_usID, DEVIO_DATA_DAY_TIME)
                                M_bSnmpOri = False
                            End If
                        End If
                        
                        Call IncrementeVersion
                        
                        'Unload Me
                    
'                        Else
'                            'message d'erreur Adresse non correcte
'                            Msg = DllLoadResString(clng(5204))
'                            titre = DllLoadResString(clng(5001))
'                            Style = vbOKOnly + vbCritical
'                            reponse = MsgBox(Msg, Style, titre)
'                            ChAdresse.SetFocus
'                        End If
                
                Else
                    'message d'erreur champ doit etre renseigné
                    msg = DllLoadResString(CLng(5091))
                    titre = DllLoadResString(CLng(5001))
                    style = vbOKOnly + vbCritical
                    reponse = MsgBox(msg, style, titre)
                    ComboBloc.SetFocus
                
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

Private Sub CheckBloc_Click()
    If (CheckBloc.Value = 1) Then
        ComboBloc.Enabled = True
        'recherche la periode du bloc select
        If (ComboBloc.Text <> CHAINE_VIDE) Then
            'retrouver la periode du bloc
            For i = 1 To M_CptBloc
                If (ComboBloc.Text = M_TabBloc(i).szType) Then
                    ChPeriode.Text = CStr(M_TabBloc(i).lPeriode)
                    
                    'disponibilite SNMP
                    Me.Check4.Enabled = EnableCheckSNMP(G_TabProjets(G_IndProjetSelect).DbProjet, G_TabProjets(G_IndProjetSelect).lIDEq, M_TabBloc(i).usIdType)
                    If (Me.Check4.Enabled = False And Me.Check4.Value = Checked) Then
                        Me.Check4.Value = Unchecked
                    End If
                End If
            Next i
        Else
            ChPeriode.Text = 0
        End If
        ChPeriode.Enabled = False
    Else
        ComboBloc.Enabled = False
        ChPeriode.Enabled = True
        
        'disponibilite SNMP
        Me.Check4.Enabled = EnableCheckSNMP(G_TabProjets(G_IndProjetSelect).DbProjet, G_TabProjets(G_IndProjetSelect).lIDEq)
        
        M_bChangeTypeIO = True
    End If

End Sub

Private Sub ChValeurEvt_Change()
    Call FctChValeurEvt_Change(Me, M_usEvt, M_bVerifValEvt)
End Sub
Private Sub chValeurDem_Change()
    Call FctchValeurDem_Change(Me, M_dValInit)
End Sub

Private Sub ComboBloc_Click()
    If (ComboBloc.Text <> CHAINE_VIDE) Then
        'retrouver la periode du bloc
        For i = 1 To M_CptBloc
            If (ComboBloc.Text = M_TabBloc(i).szType) Then
                ChPeriode.Text = CStr(M_TabBloc(i).lPeriode)
                ChPeriode.Enabled = False
                
                'disponibilite SNMP
                Me.Check4.Enabled = EnableCheckSNMP(G_TabProjets(G_IndProjetSelect).DbProjet, G_TabProjets(G_IndProjetSelect).lIDEq, M_TabBloc(i).usIdType)
                If (Me.Check4.Enabled = False And Me.Check4.Value = Checked) Then
                    Me.Check4.Value = Unchecked
                End If
                
                M_bChangeTypeIO = False
            End If
        Next i
    End If
End Sub

Private Sub Form_KeyDown(KeyCode As Integer, Shift As Integer)
    Dim objHelp As CHelp
    If (KeyCode = vbKeyF1) Then
        'Créer un objet de la classe CHelp
        Set objHelp = New CHelp
        
        'Appel de la méthode show avec tous ses arguments
        '@@ BG attention mettre la propriete WhatsThisHelp de la fenetre a TRUE
        Call objHelp.Show(App.HelpFile, "W1", 67)
        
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
    ChAdresseJour.MaxLength = MAX_CAR_ADRESSE
    ChAdresseMois.MaxLength = MAX_CAR_ADRESSE
    ChAdresseAnnee.MaxLength = MAX_CAR_ADRESSE
    ChAdresseHeure.MaxLength = MAX_CAR_ADRESSE
    ChAdresseMinute.MaxLength = MAX_CAR_ADRESSE
    ChAdresseSeconde.MaxLength = MAX_CAR_ADRESSE
    ChAdresseNumSemaine.MaxLength = MAX_CAR_ADRESSE
    ChAdresseNumJour.MaxLength = MAX_CAR_ADRESSE
    ChParam.MaxLength = MAX_CAR_PARAM_OBJECT
  
    'association de l'icone avec celui de l'arbre
    Set imgX = imIcones.Item(13)
    Me.Icon = imgX.Picture
    Me.Width = 8805
    Me.Height = 6960
    DllLoadResStrings Me
    BtAbonne.Enabled = True
    BtEvt.Enabled = True
    BtDemarrage.Enabled = True
    BtDoc.Enabled = True
    BtInterv.Enabled = True
    'Attention quand le nom de l'eq n'est pas renseigner et que c'est une entite existante
    'il faut recuperer le nom et l'ID de l'equipement et son type IO
    If ((G_TabProjets(G_IndProjetSelect).szNomEq = CHAINE_VIDE _
        Or G_TabProjets(G_IndProjetSelect).lIDEq = 0) _
        And (G_TabProjets(G_IndProjetSelect).lIDDatation > 0)) Then
        'recupere l'id de l'eq
        Texte = "SELECT * " & " FROM " & TABLE_DATATION _
                & " WHERE " & COL_ID_DATATION & " = " & G_TabProjets(G_IndProjetSelect).lIDDatation
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If (cpt > 0) Then
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_DATATION)
            If IsNull(VntTempo) Then
                G_TabProjets(G_IndProjetSelect).lIDEq = 0
            Else
                G_TabProjets(G_IndProjetSelect).lIDEq = CLng(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IOTYPE_DATATION)
            If IsNull(VntTempo) Then
                G_TabProjets(G_IndProjetSelect).usTypeIO = 0
            Else
                G_TabProjets(G_IndProjetSelect).usTypeIO = CInt(VntTempo)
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
    
    M_usIOType = G_TabProjets(G_IndProjetSelect).usTypeIO
    
    ChValeurEvt.Text = 1
    chValeurDem.Text = 0
    ChPeriode.Text = 0
    Call MajComboBloc
    CheckBloc.Value = 0
    ComboBloc.Enabled = False
        
    'affectation de l'ID entite
    G_TabProjets(G_IndProjetSelect).usIDEntite = ID_ENTITE_DATATION
    
    '@@@@@@@@@ suivant l'id de l'entite
    M_usID = G_TabProjets(G_IndProjetSelect).lIDDatation
    'si existant
    If (M_usID > 0) Then
        Call RenseigneParam(M_usID)
        M_InfoDico.szMnemo = ChMnemo.Text
        M_InfoDico.lNumEq = G_TabProjets(G_IndProjetSelect).lIDEq
        Retour = RechercheInfoDico(M_InfoDico)
        
        'correction eventuelle
        If (Me.Check4.Enabled = False And Me.Check4.Value = Checked) Then
            Me.Check4.Value = Unchecked
        End If
    Else
        M_bChangeTypeIO = True
        OptionES.Value = True
        M_usIOType = TYPE_ES
        BtDoc.Enabled = False
        BtInterv.Enabled = False
        M_bSnmpOri = False
        Call FctInitLoadFrmEntite(Me, M_usEvt, M_bVerifValEvt)
        
        'famille par defaut
        Me.ChValeurEvt.Text = DEVIO_DATA_DAY_TIME
    
        'disponibilite SNMP
        Me.Check4.Enabled = EnableCheckSNMP(G_TabProjets(G_IndProjetSelect).DbProjet, G_TabProjets(G_IndProjetSelect).lIDEq)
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
    Texte = "SELECT * " & " FROM " & TABLE_DATATION _
            & " WHERE " & COL_ID_DATATION & " = " & usID
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_DATATION)
        If IsNull(VntTempo) Then
            ChMnemo.Text = CHAINE_VIDE
        Else
            ChMnemo.Text = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_DATATION)
        If IsNull(VntTempo) Then
            ChDescription.Text = CHAINE_VIDE
        Else
            ChDescription.Text = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRJOUR_DATATION)
        If IsNull(VntTempo) Then
            ChAdresseJour.Text = CHAINE_VIDE
        Else
            ChAdresseJour.Text = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRMOIS_DATATION)
        If IsNull(VntTempo) Then
            ChAdresseMois.Text = CHAINE_VIDE
        Else
            ChAdresseMois.Text = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRANNEE_DATATION)
        If IsNull(VntTempo) Then
            ChAdresseAnnee.Text = CHAINE_VIDE
        Else
            ChAdresseAnnee.Text = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRHEURE_DATATION)
        If IsNull(VntTempo) Then
            ChAdresseHeure.Text = CHAINE_VIDE
        Else
            ChAdresseHeure.Text = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRMINUTE_DATATION)
        If IsNull(VntTempo) Then
            ChAdresseMinute.Text = CHAINE_VIDE
        Else
            ChAdresseMinute.Text = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRSECONDE_DATATION)
        If IsNull(VntTempo) Then
            ChAdresseSeconde.Text = CHAINE_VIDE
        Else
            ChAdresseSeconde.Text = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRNUMJOUR_DATATION)
        If IsNull(VntTempo) Then
            ChAdresseNumJour.Text = CHAINE_VIDE
        Else
            ChAdresseNumJour.Text = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRNUMSEMAINE_DATATION)
        If IsNull(VntTempo) Then
            ChAdresseNumSemaine.Text = CHAINE_VIDE
        Else
            ChAdresseNumSemaine.Text = CStr(VntTempo)
        End If
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_DATATION)
        If IsNull(VntTempo) Then
            ChParam.Text = CHAINE_VIDE
        Else
            ChParam.Text = CStr(VntTempo)
        End If

        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_DATATION)
        If IsNull(VntTempo) Then
            Check1.Value = 0
        Else
            If (CBool(VntTempo) = True) Then
                Check1.Value = 1
            Else
                Check1.Value = 0
            End If
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_DATATION)
        If IsNull(VntTempo) Then
            Check2.Value = False
        Else
            If (CBool(VntTempo) = True) Then
                Check2.Value = 1
            Else
                Check2.Value = 0
            End If
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_DATATION)
        If IsNull(VntTempo) Then
            Check3.Value = False
        Else
            If (CBool(VntTempo) = True) Then
                Check3.Value = 1
            Else
                Check3.Value = 0
            End If
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_DATATION)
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
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_DATATION)
        If IsNull(VntTempo) Then
            M_usEvt = 0
        Else
            M_usEvt = CInt(VntTempo)
        End If
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEM_HISTO)
        If IsNull(VntTempo) Then
            M_usDem = 0
        Else
            M_usDem = CInt(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEMVALINIT_HISTO)
        If IsNull(VntTempo) Then
            M_dValInit = 0
        Else
            M_dValInit = CDbl(VntTempo)
        End If
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PERIODE_DATATION)
        If IsNull(VntTempo) Then
            ChPeriode.Text = CHAINE_VIDE
        Else
            ChPeriode.Text = CStr(VntTempo)
        End If
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IOTYPE_DATATION)
        If IsNull(VntTempo) Then
            M_usIOType = TYPE_ES
        Else
            M_usIOType = CInt(VntTempo)
        End If
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDBLOC_DATATION)
        If IsNull(VntTempo) Then
            IDBloc = 0
        Else
            IDBloc = CLng(VntTempo)
        End If
        
        'suivant la valeur du type IO
        M_bChangeTypeIO = True
        Select Case M_usIOType
            Case TYPE_E
                OptionE.Value = True
            Case TYPE_S
                OptionS.Value = True
            Case TYPE_ES
                OptionES.Value = True
        End Select
        
        'suivant l'id on recup le mnemo
        If (IDBloc > 0) Then
            'impossible de changer de type IO
            M_bChangeTypeIO = False
            
            ComboBloc.Enabled = True
            For i = 1 To M_CptBloc
                If (M_TabBloc(i).usIdType = IDBloc) Then
                    ComboBloc.Text = M_TabBloc(i).szType
                    CheckBloc.Value = 1
                    ChPeriode.Text = CStr(M_TabBloc(i).lPeriode)
                    ChPeriode.Enabled = False
                    Exit For
                End If
            Next i
        Else
            ComboBloc.Enabled = False
            CheckBloc.Value = 0
        End If
        
    End If
End Sub
Private Sub OptionE_Click()
    If (M_bChangeTypeIO = True) Then
        M_usIOType = TYPE_E
        Call MajComboBloc
        CheckBloc.Value = 0
        ComboBloc.Enabled = False
    Else
        If (M_usIOType <> TYPE_E) Then
            'mesage d'erreur
            msg = DllLoadResString(CLng(5318))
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
        Call MajComboBloc
        CheckBloc.Value = 0
        ComboBloc.Enabled = False
    Else
        If (M_usIOType <> TYPE_S) Then
            'mesage d'erreur
            msg = DllLoadResString(CLng(5318))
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
        Call MajComboBloc
        CheckBloc.Value = 0
        ComboBloc.Enabled = False
    Else
        If (M_usIOType <> TYPE_ES) Then
            'mesage d'erreur
            msg = DllLoadResString(CLng(5318))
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

Sub MajComboBloc()

    'reset la combo bloc
    ComboBloc.Clear

    'si type IO = TYPE_ES
    If (M_usIOType = TYPE_ES) Then
        'renseigner tous les blocs de l'eq
        Texte = "SELECT * " & " FROM " & TABLE_BLOCS _
                & " WHERE " & COL_IDEQ_BLOCS & " = " & G_TabProjets(G_IndProjetSelect).lIDEq
    Else
        'renseigner les blocs suivant le type de données (entree, sortie ....)
        Texte = "SELECT * " & " FROM " & TABLE_BLOCS _
                & " WHERE " & COL_IDEQ_BLOCS & " = " & G_TabProjets(G_IndProjetSelect).lIDEq & " AND " _
                & "(" & COL_IOTYPE_BLOCS & " = " & M_usIOType & " OR " & COL_IOTYPE_BLOCS & " = " & TYPE_ES & ")"
    End If
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    M_CptBloc = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (M_CptBloc > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        M_CptBloc = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        ReDim M_TabBloc(M_CptBloc)
    End If
    For i = 1 To M_CptBloc
        'recupere l'id du type
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_BLOCS)
        If IsNull(VntTempo) Then
            M_TabBloc(i).usIdType = 0
        Else
            M_TabBloc(i).usIdType = CLng(VntTempo)
        End If
        'recupere le type
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_BLOCS)
        If IsNull(VntTempo) Then
            M_TabBloc(i).szType = CHAINE_VIDE
        Else
            M_TabBloc(i).szType = CStr(VntTempo)
            ComboBloc.AddItem CStr(VntTempo)
        End If
        'recupere la periode
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PERIODE_BLOCS)
        If IsNull(VntTempo) Then
            M_TabBloc(i).lPeriode = 0
        Else
            M_TabBloc(i).lPeriode = CLng(VntTempo)
        End If
        
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
    Next i
End Sub
