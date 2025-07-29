VERSION 5.00
Begin VB.Form frmDonnees 
   BorderStyle     =   3  'Fixed Dialog
   Caption         =   "Form1"
   ClientHeight    =   9015
   ClientLeft      =   2145
   ClientTop       =   405
   ClientWidth     =   8655
   FillColor       =   &H00808080&
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   LockControls    =   -1  'True
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   9015
   ScaleWidth      =   8655
   ShowInTaskbar   =   0   'False
   StartUpPosition =   1  'CenterOwner
   Tag             =   "5094"
   WhatsThisHelp   =   -1  'True
   Begin VB.Frame FrameEquation 
      Caption         =   ".Equation"
      Height          =   1335
      Left            =   240
      TabIndex        =   42
      Tag             =   "5601"
      Top             =   2760
      Width           =   8175
      Begin VB.OptionButton OptionEquation 
         Caption         =   "Option4"
         Height          =   255
         Index           =   2
         Left            =   6120
         TabIndex        =   52
         Top             =   840
         Visible         =   0   'False
         Width           =   255
      End
      Begin VB.OptionButton OptionEquation 
         Caption         =   "Option4"
         Height          =   255
         Index           =   1
         Left            =   6120
         TabIndex        =   51
         Top             =   360
         Visible         =   0   'False
         Width           =   255
      End
      Begin VB.ComboBox cbInstruction 
         BackColor       =   &H00FFFFFF&
         Height          =   315
         Index           =   2
         Left            =   6600
         Style           =   2  'Dropdown List
         TabIndex        =   45
         Top             =   840
         Visible         =   0   'False
         Width           =   1335
      End
      Begin VB.TextBox chEquation 
         BackColor       =   &H00FFFFFF&
         Enabled         =   0   'False
         Height          =   285
         Index           =   1
         Left            =   1200
         TabIndex        =   44
         Top             =   360
         Width           =   4800
      End
      Begin VB.TextBox chEquation 
         BackColor       =   &H00FFFFFF&
         Enabled         =   0   'False
         Height          =   285
         Index           =   2
         Left            =   1200
         TabIndex        =   43
         Top             =   840
         Width           =   4800
      End
      Begin VB.ComboBox cbInstruction 
         BackColor       =   &H00FFFFFF&
         Height          =   315
         Index           =   1
         Left            =   6600
         Style           =   2  'Dropdown List
         TabIndex        =   49
         Top             =   840
         Visible         =   0   'False
         Width           =   1335
      End
      Begin VB.CommandButton cmdData 
         Caption         =   "cmdData"
         Height          =   255
         Index           =   1
         Left            =   6600
         TabIndex        =   46
         Tag             =   "5602"
         Top             =   360
         Visible         =   0   'False
         Width           =   1335
      End
      Begin VB.CommandButton cmdData 
         Caption         =   "cmdData"
         Height          =   255
         Index           =   2
         Left            =   6600
         TabIndex        =   50
         Tag             =   "5602"
         Top             =   360
         Visible         =   0   'False
         Width           =   1335
      End
      Begin VB.Label LabelEquation 
         Caption         =   "Entrée.:"
         Enabled         =   0   'False
         Height          =   255
         Index           =   1
         Left            =   240
         TabIndex        =   48
         Tag             =   "5580"
         Top             =   360
         Width           =   855
      End
      Begin VB.Label LabelEquation 
         Caption         =   "Sortie.:"
         Enabled         =   0   'False
         Height          =   255
         Index           =   2
         Left            =   240
         TabIndex        =   47
         Tag             =   "5581"
         Top             =   840
         Width           =   855
      End
   End
   Begin VB.CommandButton BtAide 
      Caption         =   "Aide"
      Height          =   255
      Left            =   7080
      TabIndex        =   3
      Tag             =   "5206"
      Top             =   1320
      Width           =   855
   End
   Begin VB.TextBox ChParam 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   2040
      TabIndex        =   4
      Top             =   1800
      Width           =   4815
   End
   Begin VB.Frame FrameTypeDonnees 
      Caption         =   "Frame2"
      Height          =   1575
      Left            =   240
      TabIndex        =   35
      Tag             =   "5089"
      Top             =   4320
      Width           =   8175
      Begin VB.OptionButton OptionString 
         Caption         =   "Option4"
         Height          =   255
         Left            =   3960
         TabIndex        =   9
         Tag             =   "5243"
         Top             =   360
         Width           =   1095
      End
      Begin VB.TextBox ChPeriode 
         Height          =   285
         Left            =   7080
         MaxLength       =   6
         TabIndex        =   10
         Top             =   360
         Width           =   615
      End
      Begin VB.OptionButton OptionTableau 
         Caption         =   "Option5"
         Height          =   255
         Left            =   2100
         TabIndex        =   8
         Tag             =   "5088"
         Top             =   360
         Width           =   1095
      End
      Begin VB.OptionButton OptionSimple 
         Caption         =   "Option4"
         Height          =   255
         Left            =   240
         TabIndex        =   7
         Tag             =   "5087"
         Top             =   360
         Width           =   1095
      End
      Begin VB.TextBox ChDelta 
         Height          =   285
         Left            =   7080
         MaxLength       =   10
         TabIndex        =   13
         Text            =   "Text2"
         Top             =   960
         Width           =   615
      End
      Begin VB.TextBox ChNbElt 
         Height          =   285
         Left            =   4440
         MaxLength       =   4
         TabIndex        =   12
         Text            =   "Text1"
         Top             =   960
         Width           =   735
      End
      Begin VB.ComboBox ComboFormat 
         Height          =   315
         Left            =   1080
         Style           =   2  'Dropdown List
         TabIndex        =   11
         Top             =   960
         Width           =   1575
      End
      Begin VB.Label Label7 
         Caption         =   "Periodicité (ms) "
         Height          =   255
         Left            =   5880
         TabIndex        =   39
         Tag             =   "5086"
         Top             =   360
         Width           =   1095
      End
      Begin VB.Label Label6 
         Caption         =   "Delta"
         Height          =   255
         Left            =   5880
         TabIndex        =   38
         Tag             =   "5098"
         Top             =   960
         Width           =   615
      End
      Begin VB.Label Label5 
         Caption         =   "Nb Eléments"
         Height          =   255
         Left            =   3120
         TabIndex        =   37
         Tag             =   "5092"
         Top             =   960
         Width           =   1215
      End
      Begin VB.Label Label4 
         Caption         =   "Format"
         Height          =   255
         Left            =   240
         TabIndex        =   36
         Tag             =   "5093"
         Top             =   960
         Width           =   735
      End
   End
   Begin VB.CheckBox CheckBloc 
      Alignment       =   1  'Right Justify
      Caption         =   "Check4"
      Height          =   255
      Left            =   360
      TabIndex        =   5
      Tag             =   "5084"
      Top             =   2280
      Width           =   1815
   End
   Begin VB.TextBox ChIOType 
      BackColor       =   &H00E0E0E0&
      Enabled         =   0   'False
      Height          =   285
      Left            =   6480
      TabIndex        =   34
      Text            =   "Entree/Sortie"
      Top             =   360
      Width           =   1455
   End
   Begin VB.ComboBox ComboBloc 
      BackColor       =   &H00FFFFFF&
      Height          =   315
      Left            =   2760
      Style           =   2  'Dropdown List
      TabIndex        =   6
      Top             =   2280
      Width           =   4110
   End
   Begin VB.Frame Frame1 
      Caption         =   "Frame1"
      Height          =   1215
      Left            =   225
      TabIndex        =   24
      Top             =   7680
      Width           =   8175
      Begin VB.CheckBox Check4 
         Caption         =   "Check4"
         Height          =   375
         Left            =   6660
         TabIndex        =   41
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
         Left            =   4760
         TabIndex        =   31
         Top             =   480
         Width           =   1455
      End
      Begin VB.CheckBox Check2 
         Caption         =   "Check2"
         Height          =   375
         Left            =   2800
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
         Left            =   4575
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
      Left            =   6705
      TabIndex        =   20
      Tag             =   "5013"
      Top             =   6255
      Width           =   1455
   End
   Begin VB.CommandButton BtEvt 
      Caption         =   "evt"
      Height          =   375
      Left            =   5145
      TabIndex        =   19
      Tag             =   "5012"
      Top             =   6270
      Width           =   1455
   End
   Begin VB.CommandButton BtDoc 
      BackColor       =   &H00C0C0C0&
      Caption         =   "doc"
      Height          =   375
      Left            =   465
      TabIndex        =   16
      Tag             =   "5014"
      Top             =   6270
      Width           =   1455
   End
   Begin VB.CommandButton BtInterv 
      Caption         =   "interv"
      Height          =   375
      Left            =   2025
      TabIndex        =   17
      Tag             =   "5015"
      Top             =   6270
      Width           =   1455
   End
   Begin VB.CommandButton BtAbonne 
      Caption         =   "abonne"
      Height          =   375
      Left            =   3585
      TabIndex        =   18
      Tag             =   "5011"
      Top             =   6255
      Width           =   1455
   End
   Begin VB.CommandButton BtValider 
      Caption         =   "Valider"
      Height          =   375
      Left            =   5115
      TabIndex        =   14
      Tag             =   "5017"
      Top             =   6870
      Width           =   1455
   End
   Begin VB.CommandButton BtAnnuler 
      BackColor       =   &H00C0C0C0&
      Caption         =   "Annuler"
      DownPicture     =   "frmDonnees.frx":0000
      Height          =   375
      Left            =   6705
      TabIndex        =   15
      Tag             =   "5018"
      Top             =   6870
      Width           =   1455
   End
   Begin VB.TextBox ChAdresse 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   2040
      TabIndex        =   2
      Top             =   1320
      Width           =   4815
   End
   Begin VB.TextBox ChDescription 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   2040
      TabIndex        =   1
      Top             =   840
      Width           =   5895
   End
   Begin VB.TextBox ChMnemo 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   2040
      TabIndex        =   0
      Top             =   360
      Width           =   2655
   End
   Begin VB.Label Label2 
      Caption         =   "Label1"
      Height          =   255
      Left            =   360
      TabIndex        =   40
      Tag             =   "5009"
      Top             =   1800
      Width           =   1455
   End
   Begin VB.Label LabType 
      Caption         =   "Label1"
      Height          =   255
      Left            =   5280
      TabIndex        =   33
      Tag             =   "5010"
      Top             =   360
      Width           =   855
   End
   Begin VB.Label LabMnemo 
      Caption         =   "Label1"
      Height          =   255
      Left            =   360
      TabIndex        =   21
      Tag             =   "5006"
      Top             =   360
      Width           =   1455
   End
   Begin VB.Line Line5 
      BorderWidth     =   2
      X1              =   465
      X2              =   5160
      Y1              =   7230
      Y2              =   7230
   End
   Begin VB.Line Line3 
      BorderColor     =   &H00808080&
      X1              =   225
      X2              =   225
      Y1              =   6120
      Y2              =   7440
   End
   Begin VB.Label Label1 
      Caption         =   "Label1"
      Height          =   255
      Left            =   360
      TabIndex        =   23
      Tag             =   "5008"
      Top             =   1320
      Width           =   1455
   End
   Begin VB.Label LabDescription 
      Caption         =   "Label1"
      Height          =   255
      Left            =   360
      TabIndex        =   22
      Tag             =   "5007"
      Top             =   840
      Width           =   1455
   End
   Begin VB.Shape Shape1 
      BackColor       =   &H00808080&
      BorderColor     =   &H00808080&
      FillColor       =   &H00E0E0E0&
      FillStyle       =   0  'Solid
      Height          =   1335
      Left            =   240
      Top             =   6120
      Width           =   8175
   End
   Begin VB.Line Line1 
      BorderColor     =   &H00E0E0E0&
      X1              =   240
      X2              =   8400
      Y1              =   7440
      Y2              =   7440
   End
End
Attribute VB_Name = "frmDonnees"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Const HEIGHT_MORE = 9500

Const EQ_IN = 1
Const EQ_OUT = 2

Dim M_bEvt As Boolean
Dim M_usEvt As Integer
Dim M_usDem As Integer
Dim M_dValInit As Double
Dim M_usID As Long
Dim M_usIOType  As Integer
Dim M_CptFormat As Long
Dim M_TabFormat() As TableType
Dim M_CptBloc As Long
Dim M_TabBloc() As TableBloc
Dim M_bVerifValEvt As Boolean
Dim M_OldMnemo As String
Dim M_FormatDonnees As Integer
Dim M_bSnmpOri As Boolean
Dim M_InfoDico As INFO_DICO

Private Sub BtAide_Click()
Dim usIDTypeDonnees As Integer

    'retrouver l'ID du type de donnees
    For i = 1 To M_CptFormat
        If (ComboFormat.Text = M_TabFormat(i).szType) Then
            usIDTypeDonnees = M_TabFormat(i).usIdType
        End If
    Next i
    Call AfficheAide(usIDTypeDonnees)
    
End Sub

Private Sub BtAnnuler_Click()
    Unload Me
    G_TabProjets(G_IndProjetSelect).lIDDonnees = 0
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
Private Sub BtDemarrage_Click()
    Me.Height = HEIGHT_MORE
    Call FctBtDemarrage(Me, M_usID, M_usDem, M_dValInit, M_bEvt)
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
Dim bErreurBloc As Boolean
Dim usIDBloc As Long
Dim usIDTypeDonnees As Integer
Dim lNumType As Long
Dim lIDSnmp  As Long
Dim szAdrSnmp  As String
Dim usIDTypeDonneesOri As Integer
Dim szMnemoLong As String
Dim bConstruit As Boolean
Dim Formule1 As String
Dim Formule2 As String
Dim Retour As Integer
Dim bUnload As Boolean
Dim usFormatDonnee As Integer
Dim lIdBlocOld As Long
Dim iTypeOld As Integer

    fMainForm.sbStatusBar.Panels(4).Visible = True

    bUnload = False
    
    Formule1 = ""
    Formule2 = ""
    
    'verifier si le champ mnemo est renseigné
    If (ChMnemo.Text <> CHAINE_VIDE) Then
        'verifier si le champ mnemo ne comporte pas de carac interdit
        chTmp = ChMnemo.Text
        lng = Len(chTmp)
        If (VerifCaracMnemo(chTmp, lng)) Then
            ' verifier que le mnemo est unique
            If (VerifMnemoUniqueBD(ChMnemo.Text, M_usID, ID_ENTITE_DONNEES_ES)) Then
                'adresse doit être renseigné
                If (ChAdresse.Text <> CHAINE_VIDE) Then
                    'si le type bloc select
                    'verifie qu 'il soit renseigné
                    bErreurBloc = False
                    If (CheckBloc.value = 1) Then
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
                        'retrouver l'ID du type de donnees
                        'si type string select
                        If (OptionString.value = True) Then
                            usIDTypeDonnees = DEVIO_DATA_STRING
                            usFormatDonnee = usIDTypeDonnees
                        Else
                            For i = 1 To M_CptFormat
                                If (ComboFormat.Text = M_TabFormat(i).szType) Then
                                    usFormatDonnee = M_TabFormat(i).usIdType
                                End If
                            Next i
                            If (OptionTableau.value = True) Then
                                usIDTypeDonnees = DEVIO_DATA_ARRAY
                            Else
                                usIDTypeDonnees = usFormatDonnee
                            End If
                        End If
                        If (VerifAdr(usIDTypeDonnees, ChAdresse.Text)) Then
                            'rechercher dans la table eq le nom de l'eq
                            NomEq = RenseigneNomEq(G_TabProjets(G_IndProjetSelect).lIDEq)
                            
                            szMnemoLong = NomEq & SEPARATEUR_NOMLONG & ChMnemo.Text
                            G_TabProjets(G_IndProjetSelect).szMnemoNew = szMnemoLong
                            
                            'si equations possibles
                            If Me.FrameEquation.Enabled = True Then
                                If (chEquation(EQ_IN).Text <> CHAINE_VIDE) Then
                                    If chEquation(EQ_IN).Locked = True Then
                                        Formule1 = chEquation(EQ_IN).Text
                                    Else
                                        'verifie la validite de la formule
                                        Formule1 = EquationDataTranscription(chEquation(EQ_IN).Text, usIDTypeDonnees, True)
                                        Call VerifEq(Formule1, Retour, DONNEES)
                                        
                                        If Retour <> 0 Then
                                            chEquation(EQ_IN).SetFocus
                                        End If
                                    End If
                                End If
                            
                                If Retour = 0 Then
                                    If (chEquation(EQ_OUT).Text <> CHAINE_VIDE And Me.FrameEquation.Enabled = True) Then
                                        If Mid(chEquation(EQ_OUT).Text, 1, Len(EXT_PSD)) = EXT_PSD Then
                                            Formule2 = chEquation(EQ_OUT).Text
                                        Else
                                            'verifie la validite de la formule
                                            Formule2 = EquationDataTranscription(chEquation(EQ_OUT).Text, usIDTypeDonnees, True)
                                            Call VerifEq(Formule2, Retour, DONNEES)
                                            
                                            If Retour <> 0 Then
                                                chEquation(EQ_OUT).SetFocus
                                            End If
                                        End If
                                    Else
                                        Me.chEquation(EQ_OUT).Text = CHAINE_VIDE
                                    End If
                                End If
                            Else
                                If Me.chEquation(EQ_IN).Text <> CHAINE_VIDE Or Me.chEquation(EQ_OUT).Text <> CHAINE_VIDE Then
                                    Me.chEquation(EQ_IN).Text = CHAINE_VIDE
                                    Me.chEquation(EQ_OUT).Text = CHAINE_VIDE
                                    MsgBox DllLoadResString(5603), vbExclamation, DllLoadResString(5601)
                                End If
                            End If
                            
                            If (Retour = 0) Then
                                'si existant
                                If (M_usID > 0) Then
                                    'maj de la table
                                    Texte = "SELECT * FROM " & TABLE_DONNEES & " WHERE " _
                                            & COL_ID_DONNEES & "= " & M_usID
                                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                                    If cpt > 0 Then
                                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                                        G_TabProjets(G_IndProjetSelect).RstProjet.Edit
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_DONNEES) = ChMnemo.Text
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_DONNEES) = ChDescription.Text
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_DONNEES) = ChAdresse.Text
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_DONNEES) = ChParam.Text
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_DONNEES) = Check1.value
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_DONNEES) = Check2.value
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_DONNEES) = Check3.value
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_DONNEES) = Check4.value
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_DONNEES) = M_usEvt
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEM_DONNEES) = M_usDem
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEMVALINIT_DONNEES) = M_dValInit
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDBLOC_DONNEES) = usIDBloc
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_DONNEES) = usFormatDonnee
                                        If (ChNbElt.Text = CHAINE_VIDE) Then
                                            ChNbElt.Text = 2
                                        End If
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_NBELT_DONNEES) = CInt(ChNbElt.Text)
                                        If (ChDelta.Text = CHAINE_VIDE) Then
                                            ChDelta.Text = 0
                                        End If
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DELTA_DONNEES) = CDbl(ChDelta.Text)
                                        If (ChPeriode.Text = CHAINE_VIDE) Then
                                            ChPeriode.Text = 0
                                        End If
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_PERIODE_DONNEES) = CLng(ChPeriode.Text)
                                        
                                        'G_TabProjets(G_IndProjetSelect).RstProjet(COL_EQ_INPUT_DONNEES) = chEquation(EQ_IN).Text
                                        'G_TabProjets(G_IndProjetSelect).RstProjet(COL_EQ_OUTPUT_DONNEES) = chEquation(EQ_OUT).Text
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_EQ_INPUT_DONNEES) = Formule1
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_EQ_OUTPUT_DONNEES) = Formule2
                                        
                                        G_TabProjets(G_IndProjetSelect).RstProjet.Update
                                        
                                        'Maj des tables liens (trigger, inhibition ..........)
                                        Call MajTableLink(M_usID, usIDTypeDonnees, COL_TYPESOURCE_TRIGGER, COL_IDSOURCE_TRIGGER, TABLE_TRIGGER, M_FormatDonnees)
                                        Call MajTableLink(M_usID, usIDTypeDonnees, COL_TYPESOURCE_INHIBE, COL_IDSOURCE_INHIBE, TABLE_INHIBE, M_FormatDonnees)
                                        Call MajTableLink(M_usID, usIDTypeDonnees, COL_TYPEDESTI_INHIBE, COL_IDDESTI_INHIBE, TABLE_INHIBE, M_FormatDonnees)
                                        Call MajTableLink(M_usID, usIDTypeDonnees, COL_TYPEDESTI_LNKUF, COL_IDDESTI_LNKUF, TABLE_LNKUF, M_FormatDonnees)
                                        Call MajTableLink(M_usID, usIDTypeDonnees, COL_TYPEDESTI_LNKCONTEXTE, COL_IDDESTI_LNKCONTEXTE, TABLE_LNKCONTEXTE, M_FormatDonnees)
                                        Call MajTableLink(M_usID, usIDTypeDonnees, COL_TYPEDONNEE_LNKHISTO, COL_IDDONNEE_LNKHISTO, TABLE_LNKHISTO, M_FormatDonnees)
                                        Call MajTableLinkAlarmSource(M_usID, usIDTypeDonnees, M_FormatDonnees)
                                        Call MajTableLinkAlarmMask(M_usID, usIDTypeDonnees, M_FormatDonnees)
                                        
                                        lIdBlocOld = M_InfoDico.lNumBloc
                                        iTypeOld = M_InfoDico.usType
                                        
                                        'si le type de donnee change
                                        If (iTypeOld <> usIDTypeDonnees) Then
                                            'on supprime l'enreg de la table dico
                                            'pour cela on affecte le mnemo a chaine_vide
                                            M_InfoDico.szMnemo = MNEMO_DICO_SUPPRIME
                                            Retour = MajInfoDico(M_InfoDico, False)
                                            
                                            M_InfoDico.szDescription = ChDescription.Text
                                            M_InfoDico.szMnemo = ChMnemo.Text
                                            M_InfoDico.usType = usIDTypeDonnees
                                            M_InfoDico.bSnmp = Check4.value
                                            M_InfoDico.lNumBloc = usIDBloc
                                            M_InfoDico.lNumTypeInterne = M_usID
                                            'rechercher un indice dans le fichier dico
                                            'pour creer un nouvel enreg
                                            If (RechercheIndiceDico(M_InfoDico)) Then
                                                Retour = MajInfoDico(M_InfoDico, True)
                                            Else
                                                Retour = MajInfoDico(M_InfoDico, False)
                                            End If
                                        Else
                                            'maj de l'enreg existant
                                            M_InfoDico.szDescription = ChDescription.Text
                                            M_InfoDico.szMnemo = ChMnemo.Text
                                            M_InfoDico.bSnmp = Check4.value
                                            M_InfoDico.lNumBloc = usIDBloc
                                            M_InfoDico.lNumTypeInterne = M_usID
                                            Retour = MajInfoDico(M_InfoDico, False)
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
                                        Else
                                            'pas de changement de bloc mais presence dans 1 bloc et changement de type de donnee
                                            If (usIDBloc > 0 And iTypeOld <> usIDTypeDonnees) Then
                                                Retour = MajBDBinBlocSingle(usIDBloc)
                                            End If
                                        End If
                                        
                                        'Maj du fichier bin des donnees (databool.dvo, databyte.dvo ....)
                                        M_InfoDico.szMnemo = ChMnemo.Text
                                        Retour = MajBDBinDonnees(M_InfoDico)
                                        
                                        bUnload = True
                                        
                                    End If
    
                                Else
                                    
                                    'On enregistre le nouveau
                                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_DONNEES)
                                    G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_DONNEES) = ChMnemo.Text
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_DONNEES) = ChDescription.Text
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_DONNEES) = ChAdresse.Text
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_DONNEES) = ChParam.Text
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_DONNEES) = Check1.value
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_DONNEES) = Check2.value
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_DONNEES) = Check3.value
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_DONNEES) = Check4.value
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_DONNEES) = M_usEvt
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEM_DONNEES) = M_usDem
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEMVALINIT_DONNEES) = M_dValInit
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDBLOC_DONNEES) = usIDBloc
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_DONNEES) = usFormatDonnee
                                    If (ChNbElt.Text = CHAINE_VIDE) Then
                                        ChNbElt.Text = 2
                                    End If
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_NBELT_DONNEES) = CInt(ChNbElt.Text)
                                    If (ChDelta.Text = CHAINE_VIDE) Then
                                        ChDelta.Text = 0
                                    End If
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_DELTA_DONNEES) = CDbl(ChDelta.Text)
                                    If (ChPeriode.Text = CHAINE_VIDE) Then
                                        ChPeriode.Text = 0
                                    End If
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_PERIODE_DONNEES) = CLng(ChPeriode.Text)
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_IOTYPE_DONNEES) = G_TabProjets(G_IndProjetSelect).usTypeIO
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_DONNEES) = G_TabProjets(G_IndProjetSelect).lIDEq
                                    'G_TabProjets(G_IndProjetSelect).RstProjet(COL_EQ_INPUT_DONNEES) = chEquation(EQ_IN).Text
                                    'G_TabProjets(G_IndProjetSelect).RstProjet(COL_EQ_OUTPUT_DONNEES) = chEquation(EQ_OUT).Text
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_EQ_INPUT_DONNEES) = Formule1
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_EQ_OUTPUT_DONNEES) = Formule2
                                    'Maj dans la table
                                    G_TabProjets(G_IndProjetSelect).RstProjet.Update
                                    
                                    '=========================================
                                    'Maj DICO
                                    'rechercher un indice dans le fichier dico
                                
                                    'recupere le nouveau id
                                    Texte = "SELECT " & COL_ID_DONNEES & " FROM " & TABLE_DONNEES & " WHERE " _
                                            & COL_MNEMO_DONNEES & "='" & ChMnemo.Text & "'" _
                                            & " AND " & COL_IDEQ_DONNEES & "=" & G_TabProjets(G_IndProjetSelect).lIDEq
                                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                                    If (cpt > 0) Then
                                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_DONNEES)
                                        If IsNull(VntTempo) Then
                                            lNumType = 0
                                        Else
                                            lNumType = CLng(VntTempo)
                                        End If
                                    End If
                                    
                                    M_InfoDico.bSnmp = Check4.value
                                    M_InfoDico.lNumBloc = usIDBloc
                                    M_InfoDico.lNumTypeInterne = lNumType
                                    
                                    M_InfoDico.szMnemo = ChMnemo.Text
                                    M_InfoDico.szDescription = ChDescription.Text
                                    M_InfoDico.usType = usIDTypeDonnees
                                    M_InfoDico.lNumEq = G_TabProjets(G_IndProjetSelect).lIDEq
                                    If (RechercheIndiceDico(M_InfoDico)) Then
                                        Retour = MajInfoDico(M_InfoDico, True)
                                    Else
                                        Retour = MajInfoDico(M_InfoDico, False)
                                    End If
                                    
                                    'si entite appartient a un bloc
                                    If usIDBloc > 0 Then
                                        Retour = MajBDBinBlocSingle(usIDBloc)
                                    End If
                                    
                                    Retour = MajBDBinDonnees(M_InfoDico)
                                    
                                End If
                                If (G_bAppelFrmListeEntite = False) Then
                                    'mise a jour de la liste view
                                    G_TabProjets(G_IndProjetSelect).frmD.MajListeDonnees
                                End If
                                'Unload Me
                                
                                'si type snmp
                                If (Check4.value = 1) Then
                                    If (M_usID > 0) Then
                                        lNumType = M_usID
                                        'si type de donnees different
                                        If (M_FormatDonnees <> usIDTypeDonnees) Then
                                            usIDTypeDonneesOri = M_FormatDonnees
                                            Call SupprimeAdrSnmp(lNumType, usIDTypeDonneesOri)
                                        End If
                                    Else
                                        'recupere le nouveau id
                                        Texte = "SELECT " & COL_ID_DONNEES & " FROM " & TABLE_DONNEES & " WHERE " _
                                                & COL_MNEMO_DONNEES & "='" & ChMnemo.Text & "'" _
                                                & " AND " & COL_IDEQ_DONNEES & "=" & G_TabProjets(G_IndProjetSelect).lIDEq
                                        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                                        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                                        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                                        If (cpt > 0) Then
                                            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_DONNEES)
                                            If IsNull(VntTempo) Then
                                                lNumType = 0
                                            Else
                                                lNumType = CLng(VntTempo)
                                            End If
                                        End If
                                    End If
                                    'si chgt de type ou nouveau SNMP
                                    If (M_FormatDonnees <> usIDTypeDonnees) Or (M_bSnmpOri = False) Then
                                        ''''''''''''''''''''''''''''''''''''
                                        'creation d'un nouvelle adresse SNMP
                                        ''''''''''''''''''''''''''''''''''''
                                        'recup l ID Snmp
                                        lIDSnmp = RecupIDSnmp()
                                        
                                        'affectation de l'adr snmp
                                        szAdrSnmp = CStr(lIDSnmp)
                                        Call MajTableSnmp(lNumType, usIDTypeDonnees, szAdrSnmp)
                                    End If
                                Else
                                    If (M_usID > 0) Then
                                        Call SupprimeAdrSnmp(M_usID, usIDTypeDonnees)
                                        M_bSnmpOri = False
                                    End If
                                    
                                End If
                                
                                Call IncrementeVersion
                                
                                G_TabProjets(G_IndProjetSelect).lIDDonnees = 0
                            End If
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
                        msg = DllLoadResString(CLng(5091))
                        titre = DllLoadResString(CLng(5001))
                        style = vbOKOnly + vbCritical
                        reponse = MsgBox(msg, style, titre)
                        ComboBloc.SetFocus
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
    
    'quitte si modification OK
    If bUnload = True Then
        Unload Me
    End If
    
End Sub

Private Sub ChDelta_Change()
    'verifier que le carac saisie est un numerique (0 à 9) + virgule
    lng = Len(ChDelta.Text)
    chTmp = ChDelta.Text
    For i = 1 To lng
        c = Mid(chTmp, i, 1)
        If ((c < "0") Or (c > "9")) And (c <> ",") Then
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
        ChDelta.Text = 0
    End If

End Sub


Private Sub CheckBloc_Click()
    If (CheckBloc.value = 1) Then
        ComboBloc.Enabled = True
        'recherche la periode du bloc select
        If (ComboBloc.Text <> CHAINE_VIDE) Then
            'retrouver la periode du bloc
            For i = 1 To M_CptBloc
                If (ComboBloc.Text = M_TabBloc(i).szType) Then
                    ChPeriode.Text = CStr(M_TabBloc(i).lPeriode)
                    
                    'disponibilite SNMP
                    Me.Check4.Enabled = EnableCheckSNMP(G_TabProjets(G_IndProjetSelect).DbProjet, G_TabProjets(G_IndProjetSelect).lIDEq, M_TabBloc(i).usIdType)
                    If (Me.Check4.Enabled = False And Me.Check4.value = Checked) Then
                        Me.Check4.value = Unchecked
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
    End If
End Sub

Private Sub chEquation_GotFocus(Index As Integer)
    Me.OptionEquation(Index).value = True
End Sub

Private Sub ChNbElt_Change()
    'verifier que le carac saisie est un numerique (0 à 9)
    lng = Len(ChNbElt.Text)
    chTmp = ChNbElt.Text
    For i = 1 To lng
        c = Mid(chTmp, i, 1)
        If (c < "0") Or (c > "9") Then
            'carac
            bCaracInterdit = True
        End If
    Next i
    If (bCaracInterdit = False) Then
    Else
        'message d'erreur
        msg = DllLoadResString(CLng(5028))
        titre = DllLoadResString(CLng(5001))
        style = vbOKOnly + vbCritical
        reponse = MsgBox(msg, style, titre)
        If (OptionTableau.value = True) Then
            ChNbElt.Text = 2
        Else
            ChNbElt.Text = 1
        End If
    End If
End Sub

Private Sub ChValeurEvt_Change()
    Call FctChValeurEvt_Change(Me, M_usEvt, M_bVerifValEvt)
End Sub
Private Sub chValeurDem_Change()
    Call FctchValeurDem_Change(Me, M_dValInit)
End Sub

Private Sub cmdData_Click(Index As Integer)
    
    If Me.chEquation(Index).Locked = True Then
        Me.chEquation(Index).Text = ""
        Me.chEquation(Index).Locked = False
        Me.cmdData(Index).Caption = DllLoadResString(5602)
        Me.cbInstruction(Index).Enabled = True
    Else
        'si debut de ligne
        If (chEquation(Index) = CHAINE_VIDE) Then
            chEquation(Index) = chEquation(Index) & WORD_EQUATION_DATA & CHAINE_ESPACE
        Else
            chEquation(Index) = chEquation(Index) & CHAINE_ESPACE & WORD_EQUATION_DATA & CHAINE_ESPACE
        End If
    End If
    
    'faire perdre le focus du bouton et eviter que le bouton espace reexecute la commande
    Me.chEquation(Index).SetFocus
    Me.chEquation(Index).SelStart = Len(Me.chEquation(Index).Text)
    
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
                If (Me.Check4.Enabled = False And Me.Check4.value = Checked) Then
                    Me.Check4.value = Unchecked
                End If
            End If
        Next i
    End If
End Sub

Private Sub cbInstruction_Click(Index As Integer)
    If (cbInstruction(Index).Text <> CHAINE_VIDE) Then
        'si debut de ligne
        If (chEquation(Index) = CHAINE_VIDE) Then
            chEquation(Index) = chEquation(Index) & cbInstruction(Index).Text & CHAINE_ESPACE
                        
        Else
            chEquation(Index) = chEquation(Index) & CHAINE_ESPACE & cbInstruction(Index).Text & CHAINE_ESPACE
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
        Call objHelp.Show(App.HelpFile, "W1", 70)
        
        'Destruction de l'objet
        Set objHelp = Nothing
    End If
    'si c'est la touche ECHAP on ferme la fenetre
    If (KeyCode = vbKeyEscape) Then
        Unload Me
        G_TabProjets(G_IndProjetSelect).lIDDonnees = 0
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
    ChMnemo.MaxLength = MAX_CAR_MNEMO
    ChDescription.MaxLength = MAX_CAR_DESCRIPTION
    ChAdresse.MaxLength = MAX_CAR_ADRESSE
    ChParam.MaxLength = MAX_CAR_PARAM_OBJECT
  
    'association de l'icone avec celui de l'arbre
    Set imgX = imIcones.Item(9)
    Me.Icon = imgX.Picture
    Me.Width = 8750
    Me.Height = 8050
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
        And (G_TabProjets(G_IndProjetSelect).lIDDonnees > 0)) Then
        'recupere l'id de l'eq
        Texte = "SELECT * " & " FROM " & TABLE_DONNEES _
                & " WHERE " & COL_ID_DONNEES & " = " & G_TabProjets(G_IndProjetSelect).lIDDonnees
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If (cpt > 0) Then
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_DONNEES)
            If IsNull(VntTempo) Then
                G_TabProjets(G_IndProjetSelect).lIDEq = 0
            Else
                G_TabProjets(G_IndProjetSelect).lIDEq = CLng(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IOTYPE_DONNEES)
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
    
    OptionSimple.value = True
    ChNbElt.Enabled = False
    ChNbElt.Text = 1
    ChDelta.Text = 0
    CheckBloc.value = 0
    ComboBloc.Enabled = False
    ChPeriode.Text = 0
    
    M_usIOType = G_TabProjets(G_IndProjetSelect).usTypeIO
    
    'suivant le type IO
    'suivant la valeur du type IO
    Select Case M_usIOType
        Case TYPE_E
            ChIOType.Text = DllLoadResString(CLng(5081))
        Case TYPE_S
            ChIOType.Text = DllLoadResString(CLng(5082))
        Case TYPE_ES
            ChIOType.Text = DllLoadResString(CLng(5083))
    End Select
    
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
            cbInstruction(EQ_IN).AddItem (CStr(VntTempo))
            cbInstruction(EQ_OUT).AddItem (CStr(VntTempo))
        End If
        G_RstDevioStudio.MoveNext
    Next i
    
    'renseigner les formats de données
    'Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    'G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_TYPEDONNEES)
    'M_CptFormat = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    Set rs = G_DbDevioStudio.OpenRecordset(TDB_TYPEDATA)
    M_CptFormat = rs.RecordCount
    
    If (M_CptFormat > 0) Then
        'G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        'M_CptFormat = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        'G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        rs.MoveLast
        M_CptFormat = rs.RecordCount
        rs.MoveFirst
        ReDim M_TabFormat(M_CptFormat)
    End If
    
    For i = 1 To M_CptFormat
        'recupere l'id du type
        'VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_TYPEDONNEES)
        VntTempo = rs(COL_TYPEDATA_ID)
        If IsNull(VntTempo) Then
            M_TabFormat(i).usIdType = 0
        Else
            M_TabFormat(i).usIdType = CLng(VntTempo)
        End If
        'recupere le type
        'VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_TYPEDONNEES)
        VntTempo = rs(COL_TYPEDATA_NAME)
        If IsNull(VntTempo) Then
            M_TabFormat(i).szType = CHAINE_VIDE
        Else
            M_TabFormat(i).szType = CStr(VntTempo)
            ComboFormat.AddItem CStr(VntTempo)
        End If
        'G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        rs.MoveNext
    Next i
    ComboFormat.Text = M_TabFormat(1).szType
    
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
        'recupere le mnemo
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
    
    'affectation de l'ID entite
    G_TabProjets(G_IndProjetSelect).usIDEntite = ID_ENTITE_DONNEES
    
    '@@@@@@@@@ suivant l'id de l'entite
    M_usID = G_TabProjets(G_IndProjetSelect).lIDDonnees
    
    'si existant
    If (M_usID > 0) Then
        Call RenseigneParam(M_usID)
        M_InfoDico.szMnemo = ChMnemo.Text
        M_InfoDico.lNumEq = G_TabProjets(G_IndProjetSelect).lIDEq
        Retour = RechercheInfoDico(M_InfoDico)
        
        G_TabProjets(G_IndProjetSelect).szMnemoOld = G_TabProjets(G_IndProjetSelect).szNomEq & SEPARATEUR_NOMLONG & ChMnemo.Text
        
        'correction eventuelle
        If (Me.Check4.Enabled = False And Me.Check4.value = Checked) Then
            Me.Check4.value = Unchecked
        End If
    Else
        M_FormatDonnees = 0
        M_bSnmpOri = False
        Call FctInitLoadFrmEntite(Me, M_usEvt, M_bVerifValEvt)
        
        'famille par defaut
        'on ne connait pas le type de donnees
        Me.ChValeurEvt.Text = EVT_DATA_NEW
        
        'disponibilite SNMP
        Me.Check4.Enabled = EnableCheckSNMP(G_TabProjets(G_IndProjetSelect).DbProjet, G_TabProjets(G_IndProjetSelect).lIDEq)
    End If
    M_OldMnemo = ChMnemo.Text
    
    
    'accessibilite des equations selon le type IO
    Select Case M_usIOType
    Case TYPE_ES
        Me.OptionEquation(EQ_IN).Visible = True
        Me.OptionEquation(EQ_OUT).Visible = True
        
        Me.OptionEquation(EQ_IN).value = True
        
        Me.LabelEquation(EQ_IN).Enabled = True
        Me.chEquation(EQ_IN).Enabled = True
        Me.LabelEquation(EQ_OUT).Enabled = True
        Me.chEquation(EQ_OUT).Enabled = True
        
    Case TYPE_E
        Me.OptionEquation(EQ_IN).Visible = False
        Me.OptionEquation(EQ_OUT).Visible = False
        
        Me.OptionEquation(EQ_IN).value = True
        
        Me.LabelEquation(EQ_IN).Enabled = True
        Me.chEquation(EQ_IN).Enabled = True
        Me.LabelEquation(EQ_OUT).Enabled = False
        Me.chEquation(EQ_OUT).Enabled = False
        
        Me.chEquation(EQ_OUT).Text = ""
        
    Case TYPE_S
        Me.OptionEquation(EQ_IN).Visible = False
        Me.OptionEquation(EQ_OUT).Visible = False
        
        Me.OptionEquation(EQ_OUT).value = True
        
        Me.LabelEquation(EQ_IN).Enabled = False
        Me.chEquation(EQ_IN).Enabled = False
        Me.LabelEquation(EQ_OUT).Enabled = True
        Me.chEquation(EQ_OUT).Enabled = True
        
        Me.chEquation(EQ_IN).Text = ""
        
    Case Else
        Me.OptionEquation(EQ_IN).Visible = False
        Me.OptionEquation(EQ_OUT).Visible = False
        
        Me.LabelEquation(EQ_IN).Enabled = False
        Me.chEquation(EQ_IN).Enabled = False
        Me.LabelEquation(EQ_OUT).Enabled = False
        Me.chEquation(EQ_OUT).Enabled = False
        
        Me.chEquation(EQ_IN).Text = ""
        Me.chEquation(EQ_OUT).Text = ""
        
        Me.cbInstruction(EQ_IN).Visible = False
        Me.cbInstruction(EQ_OUT).Visible = False
        Me.cmdData(EQ_IN).Visible = False
        Me.cmdData(EQ_OUT).Visible = False
        
        Me.FrameEquation.Enabled = False
        
    End Select
    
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
    Texte = "SELECT * " & " FROM " & TABLE_DONNEES _
            & " WHERE " & COL_ID_DONNEES & " = " & usID
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_DONNEES)
        If IsNull(VntTempo) Then
            ChMnemo.Text = CHAINE_VIDE
        Else
            ChMnemo.Text = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_DONNEES)
        If IsNull(VntTempo) Then
            ChDescription.Text = CHAINE_VIDE
        Else
            ChDescription.Text = CStr(VntTempo)
        End If
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EQ_INPUT_DONNEES)
        If IsNull(VntTempo) Then
            chEquation(EQ_IN).Text = CHAINE_VIDE
        Else
            If Mid(VntTempo, 1, Len(EXT_PSD)) = EXT_PSD Then
                chEquation(EQ_IN).Text = VntTempo
                chEquation(EQ_IN).Locked = True
                Me.cmdData(EQ_IN).Caption = DllLoadResString(5778)
                Me.cbInstruction(EQ_IN).Enabled = False
            Else
                chEquation(EQ_IN).Text = EquationDataTranscription(CStr(VntTempo), G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_DONNEES), False)
            End If
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EQ_OUTPUT_DONNEES)
        If IsNull(VntTempo) Then
            chEquation(EQ_OUT).Text = CHAINE_VIDE
        Else
            If Mid(VntTempo, 1, Len(EXT_PSD)) = EXT_PSD Then
                chEquation(EQ_OUT).Text = VntTempo
                chEquation(EQ_OUT).Locked = True
                Me.cmdData(EQ_OUT).Caption = DllLoadResString(5778)
                Me.cbInstruction(EQ_OUT).Enabled = False
            Else
                chEquation(EQ_OUT).Text = EquationDataTranscription(CStr(VntTempo), G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_DONNEES), False)
            End If
        End If
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_DONNEES)
        If IsNull(VntTempo) Then
            ChAdresse.Text = CHAINE_VIDE
        Else
            ChAdresse.Text = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_DONNEES)
        If IsNull(VntTempo) Then
            ChParam.Text = CHAINE_VIDE
        Else
            ChParam.Text = CStr(VntTempo)
        End If
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_DONNEES)
        If IsNull(VntTempo) Then
            Check1.value = 0
        Else
            If (CBool(VntTempo) = True) Then
                Check1.value = 1
            Else
                Check1.value = 0
            End If
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_DONNEES)
        If IsNull(VntTempo) Then
            Check2.value = False
        Else
            If (CBool(VntTempo) = True) Then
                Check2.value = 1
            Else
                Check2.value = 0
            End If
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_DONNEES)
        If IsNull(VntTempo) Then
            Check3.value = False
        Else
            If (CBool(VntTempo) = True) Then
                Check3.value = 1
            Else
                Check3.value = 0
            End If
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_DONNEES)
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
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_DONNEES)
        If IsNull(VntTempo) Then
            M_usEvt = 0
        Else
            M_usEvt = CInt(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEM_DONNEES)
        If IsNull(VntTempo) Then
            M_usDem = 0
        Else
            M_usDem = CInt(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEMVALINIT_DONNEES)
        If IsNull(VntTempo) Then
            M_dValInit = 0
        Else
            M_dValInit = CDbl(VntTempo)
        End If
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_DONNEES)
        If IsNull(VntTempo) Then
            ComboFormat.Text = CHAINE_VIDE
            M_FormatDonnees = 0
        Else
            M_FormatDonnees = CLng(VntTempo)
            'suivant l'id on recup le mnemo
            For i = 1 To M_CptFormat
                If (M_TabFormat(i).usIdType = CLng(VntTempo)) Then
                    ComboFormat.Text = M_TabFormat(i).szType
                    Exit For
                End If
            Next i
        End If

        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_NBELT_DONNEES)
        If IsNull(VntTempo) Then
            OptionSimple.value = True
        Else
            If (CInt(VntTempo) > 1) Then
                'si type String
                If (M_FormatDonnees = DEVIO_DATA_STRING) Then
                    OptionString.value = True
                    ChNbElt.Enabled = True
                    ChNbElt.Text = CInt(VntTempo)
                    ComboFormat.Enabled = False
                Else
                    OptionTableau.value = True
                    ChNbElt.Enabled = True
                    ChNbElt.Text = CInt(VntTempo)
                    M_FormatDonnees = DEVIO_DATA_ARRAY
                End If
            Else
                OptionSimple.value = True
                ChNbElt.Enabled = False
                ChNbElt.Text = 1
            End If
        End If
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DELTA_DONNEES)
        If IsNull(VntTempo) Then
            ChDelta.Text = CHAINE_VIDE
        Else
            ChDelta.Text = CStr(VntTempo)
        End If
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PERIODE_DONNEES)
        If IsNull(VntTempo) Then
            ChPeriode.Text = CHAINE_VIDE
        Else
            ChPeriode.Text = CStr(VntTempo)
        End If
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDBLOC_DONNEES)
        If IsNull(VntTempo) Then
            ComboBloc.Enabled = False
            CheckBloc.value = 0
        Else
            'suivant l'id on recup le mnemo
            If (CLng(VntTempo) > 0) Then
                ComboBloc.Enabled = True
                For i = 1 To M_CptBloc
                    If (M_TabBloc(i).usIdType = CLng(VntTempo)) Then
                        ComboBloc.Text = M_TabBloc(i).szType
                        CheckBloc.value = 1
                        ChPeriode.Text = CStr(M_TabBloc(i).lPeriode)
                        ChPeriode.Enabled = False
                        Exit For
                    End If
                Next i
            Else
                ComboBloc.Enabled = False
                CheckBloc.value = 0
            End If
        End If
        
    End If
End Sub

Private Sub OptionE_Click()
    M_usIOType = TYPE_E
End Sub
Private Sub OptionS_Click()
    M_usIOType = TYPE_S
End Sub
Private Sub OptionES_Click()
    M_usIOType = TYPE_ES
End Sub

Private Sub OptionEquation_Click(Index As Integer)

    Me.cbInstruction(Index).Visible = True
    Me.cmdData(Index).Visible = True
    
    Select Case Index
        Case EQ_IN
            Me.cbInstruction(EQ_OUT).Visible = False
            Me.cmdData(EQ_OUT).Visible = False
        Case EQ_OUT
            Me.cbInstruction(EQ_IN).Visible = False
            Me.cmdData(EQ_IN).Visible = False
    End Select
    
End Sub

Private Sub OptionSimple_Click()
    ChNbElt.Enabled = False
    ChNbElt.Text = 1
    ChDelta.Text = 0
    ComboFormat.Enabled = True
    
    'equation possible
    Me.FrameEquation.Enabled = True
End Sub

Private Sub OptionString_Click()
    ChNbElt.Enabled = True
    ChNbElt.Text = 2
    ChDelta.Text = 0
    ComboFormat.Enabled = False
    
    'pas d'equation sur un string
    Me.FrameEquation.Enabled = False
End Sub

Private Sub OptionTableau_Click()
    ChNbElt.Enabled = True
    ChNbElt.Text = 2
    ChDelta.Text = 0
    ComboFormat.Enabled = True
    
    'pas d'equation sur un tableau
    Me.FrameEquation.Enabled = False
End Sub

