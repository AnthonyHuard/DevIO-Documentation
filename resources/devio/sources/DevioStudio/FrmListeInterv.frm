VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
Object = "{3B7C8863-D78F-101B-B9B5-04021C009402}#1.2#0"; "Richtx32.ocx"
Begin VB.Form FrmListeInterv 
   BorderStyle     =   3  'Fixed Dialog
   Caption         =   "Liste Interv"
   ClientHeight    =   8850
   ClientLeft      =   3360
   ClientTop       =   840
   ClientWidth     =   8670
   Icon            =   "FrmListeInterv.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   LockControls    =   -1  'True
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   8850
   ScaleWidth      =   8670
   ShowInTaskbar   =   0   'False
   Tag             =   "5015"
   Begin VB.CommandButton BtValider 
      Caption         =   "Valider"
      Height          =   375
      Left            =   5220
      TabIndex        =   3
      Tag             =   "5017"
      Top             =   2400
      Width           =   1455
   End
   Begin VB.Frame Frame1 
      Height          =   5415
      Left            =   240
      TabIndex        =   19
      Top             =   3240
      Width           =   8175
      Begin RichTextLib.RichTextBox RichTextSolutions 
         Height          =   2295
         Left            =   615
         TabIndex        =   17
         Top             =   2760
         Width           =   7095
         _ExtentX        =   12515
         _ExtentY        =   4048
         _Version        =   393217
         ScrollBars      =   2
         TextRTF         =   $"FrmListeInterv.frx":0442
      End
      Begin RichTextLib.RichTextBox RichTextActions 
         Height          =   2295
         Left            =   600
         TabIndex        =   16
         Top             =   2760
         Width           =   7095
         _ExtentX        =   12515
         _ExtentY        =   4048
         _Version        =   393217
         ScrollBars      =   2
         TextRTF         =   $"FrmListeInterv.frx":04C4
      End
      Begin RichTextLib.RichTextBox RichTextSymptom 
         Height          =   2295
         Left            =   600
         TabIndex        =   15
         Top             =   2760
         Width           =   7095
         _ExtentX        =   12515
         _ExtentY        =   4048
         _Version        =   393217
         ScrollBars      =   2
         TextRTF         =   $"FrmListeInterv.frx":0546
      End
      Begin VB.TextBox chIntervenant 
         Height          =   285
         Left            =   1320
         MaxLength       =   50
         TabIndex        =   8
         Text            =   "mmmmmmmmm"
         Top             =   840
         Width           =   2775
      End
      Begin VB.TextBox ChDuree 
         Height          =   285
         Left            =   6240
         MaxLength       =   5
         TabIndex        =   12
         Top             =   1320
         Width           =   735
      End
      Begin VB.CommandButton BtDateFerm 
         Caption         =   "..."
         Height          =   255
         Left            =   7440
         TabIndex        =   10
         Top             =   840
         Width           =   495
      End
      Begin VB.TextBox ChFerme 
         Enabled         =   0   'False
         Height          =   285
         Left            =   6240
         MaxLength       =   10
         TabIndex        =   9
         Top             =   840
         Width           =   1095
      End
      Begin MSComctlLib.TabStrip TabStrip1 
         Height          =   3015
         Left            =   375
         TabIndex        =   14
         Top             =   2280
         Width           =   7575
         _ExtentX        =   13361
         _ExtentY        =   5318
         _Version        =   393216
         BeginProperty Tabs {1EFB6598-857C-11D1-B16A-00C0F0283628} 
            NumTabs         =   3
            BeginProperty Tab1 {1EFB659A-857C-11D1-B16A-00C0F0283628} 
               Caption         =   "Symptomes"
               Object.Tag             =   "5136"
               ImageVarType    =   2
            EndProperty
            BeginProperty Tab2 {1EFB659A-857C-11D1-B16A-00C0F0283628} 
               Caption         =   "Actions"
               Object.Tag             =   "5137"
               ImageVarType    =   2
            EndProperty
            BeginProperty Tab3 {1EFB659A-857C-11D1-B16A-00C0F0283628} 
               Caption         =   "Solutions"
               Object.Tag             =   "5138"
               ImageVarType    =   2
            EndProperty
         EndProperty
      End
      Begin VB.ComboBox ComboEtat 
         Height          =   315
         Left            =   1320
         Style           =   2  'Dropdown List
         TabIndex        =   11
         Top             =   1320
         Width           =   1335
      End
      Begin VB.TextBox chDescription 
         Height          =   285
         Left            =   1320
         MaxLength       =   255
         TabIndex        =   13
         Top             =   1800
         Width           =   6615
      End
      Begin VB.CommandButton BtDateOuv 
         Caption         =   "..."
         Height          =   255
         Left            =   7440
         TabIndex        =   7
         Top             =   360
         Width           =   495
      End
      Begin VB.TextBox ChOuvert 
         Enabled         =   0   'False
         Height          =   285
         Left            =   6240
         MaxLength       =   10
         TabIndex        =   6
         Top             =   360
         Width           =   1095
      End
      Begin VB.TextBox ChMnemo 
         Height          =   285
         Left            =   1320
         MaxLength       =   50
         TabIndex        =   5
         Top             =   360
         Width           =   2775
      End
      Begin VB.Label Label8 
         Caption         =   "Intervenant"
         Height          =   255
         Left            =   240
         TabIndex        =   26
         Tag             =   "5139"
         Top             =   840
         Width           =   975
      End
      Begin VB.Label Label7 
         Caption         =   "Durée "
         Height          =   255
         Left            =   4440
         TabIndex        =   25
         Tag             =   "5144"
         Top             =   1320
         Width           =   1695
      End
      Begin VB.Label Label6 
         Caption         =   "Fermeture"
         Height          =   255
         Left            =   4440
         TabIndex        =   24
         Tag             =   "5143"
         Top             =   840
         Width           =   1695
      End
      Begin VB.Label Label5 
         Caption         =   "description"
         Height          =   255
         Left            =   240
         TabIndex        =   23
         Tag             =   "5007"
         Top             =   1800
         Width           =   975
      End
      Begin VB.Label Label4 
         Caption         =   "Ouverture"
         Height          =   255
         Left            =   4440
         TabIndex        =   22
         Tag             =   "5142"
         Top             =   360
         Width           =   1695
      End
      Begin VB.Label Label2 
         Caption         =   "Etat"
         Height          =   255
         Left            =   240
         TabIndex        =   21
         Tag             =   "5140"
         Top             =   1320
         Width           =   735
      End
      Begin VB.Label Label1 
         Caption         =   "Mnemo"
         Height          =   255
         Left            =   240
         TabIndex        =   20
         Tag             =   "5006"
         Top             =   360
         Width           =   975
      End
   End
   Begin VB.CommandButton BtDelete 
      Caption         =   "delete"
      Height          =   375
      Left            =   1980
      TabIndex        =   2
      Tag             =   "5124"
      Top             =   2400
      Width           =   1455
   End
   Begin VB.CommandButton BtNouveau 
      Caption         =   "new"
      Height          =   375
      Left            =   360
      TabIndex        =   1
      Tag             =   "5123"
      Top             =   2400
      Width           =   1455
   End
   Begin VB.CommandButton BtAnnuler 
      Caption         =   "annuler"
      Height          =   375
      Left            =   6840
      TabIndex        =   4
      Tag             =   "5018"
      Top             =   2400
      Width           =   1455
   End
   Begin MSComctlLib.ListView lvListView 
      CausesValidation=   0   'False
      Height          =   1800
      Left            =   240
      TabIndex        =   0
      Top             =   240
      Width           =   8205
      _ExtentX        =   14473
      _ExtentY        =   3175
      LabelEdit       =   1
      LabelWrap       =   -1  'True
      HideSelection   =   0   'False
      FullRowSelect   =   -1  'True
      _Version        =   393217
      ForeColor       =   -2147483640
      BackColor       =   -2147483643
      BorderStyle     =   1
      Appearance      =   1
      NumItems        =   1
      BeginProperty ColumnHeader(1) {BDD1F052-858B-11D1-B16A-00C0F0283628} 
         Object.Width           =   2540
      EndProperty
   End
   Begin VB.Line Line1 
      BorderColor     =   &H00E0E0E0&
      X1              =   240
      X2              =   8400
      Y1              =   2880
      Y2              =   2880
   End
   Begin VB.Line Line2 
      BorderColor     =   &H00808080&
      X1              =   240
      X2              =   8400
      Y1              =   2280
      Y2              =   2280
   End
   Begin VB.Line Line3 
      BorderColor     =   &H00808080&
      X1              =   240
      X2              =   240
      Y1              =   2280
      Y2              =   2880
   End
   Begin VB.Line Line4 
      BorderColor     =   &H00E0E0E0&
      X1              =   8400
      X2              =   8400
      Y1              =   2280
      Y2              =   2880
   End
   Begin VB.Label Label3 
      BackColor       =   &H0000FF00&
      BackStyle       =   0  'Transparent
      Caption         =   "TECHNILOG"
      ForeColor       =   &H00000000&
      Height          =   375
      Left            =   240
      TabIndex        =   18
      Top             =   840
      Width           =   2415
   End
   Begin VB.Line Line5 
      BorderWidth     =   2
      X1              =   240
      X2              =   4920
      Y1              =   1200
      Y2              =   1200
   End
   Begin VB.Shape Shape1 
      BackColor       =   &H0000FF00&
      BorderColor     =   &H0000FF00&
      FillColor       =   &H00E0E0E0&
      FillStyle       =   0  'Solid
      Height          =   615
      Left            =   240
      Top             =   2280
      Width           =   8175
   End
End
Attribute VB_Name = "FrmListeInterv"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Dim M_usIDInterv  As Long
Dim M_CptInterv As Long
Dim M_CptLog As Long
Dim M_tabLog() As TableLog

Private Sub BtAnnuler_Click()
    Unload Me
End Sub

Private Sub BtDateFerm_Click()
    G_bFrmCalendarValider = False
    FrmCalendar.Show 1
    ChFerme.Text = G_szDate

End Sub

Private Sub BtDateOuv_Click()
    G_bFrmCalendarValider = False
    FrmCalendar.Show 1
    ChOuvert.Text = G_szDate

End Sub

Private Sub BtDelete_Click()
Dim usIDInterv As Long
    If (lvListView.SelectedItem <> CHAINE_VIDE) Then
    
        'message de confirmation de suppression
        msg = DllLoadResString(CLng(5133)) & lvListView.SelectedItem
        titre = DllLoadResString(CLng(5037))
        style = vbYesNo + vbQuestion
        reponse = MsgBox(msg, style, titre)
        'si on valide, reponse=oui
        If reponse = vbYes Then
            'recupere l'id du document
            Texte = "SELECT * FROM " & TABLE_INTERV _
                    & " WHERE " & COL_MNEMO_INTERV & " ='" & lvListView.SelectedItem & "'"
            
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            usIDInterv = 0
            If (cpt > 0) Then
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                'ID
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_INTERV)
                If IsNull(VntTempo) Then
                    usIDInterv = 0
                Else
                    usIDInterv = CLng(VntTempo)
                End If
                If (usIDInterv > 0) Then
                    'detruire l'intervention
                    Texte = "DELETE * FROM " & TABLE_INTERV & " WHERE " _
                            & COL_ID_INTERV & "=" & usIDInterv
                    G_TabProjets(G_IndProjetSelect).DbProjet.Execute (Texte)
                    FicInterv = G_TabProjets(G_IndProjetSelect).CheminInterv _
                    & CH_BACKSLASH & lvListView.SelectedItem & EXT_INT
                    DeleteAFile (FicInterv)
                    Me.Height = 3465

                End If
            End If
        End If
    Else
        BtDelete.Enabled = False
    End If
    Call MajListeInterv
End Sub

Private Sub BtNouveau_Click()
    Me.Height = 9225
    M_usIDInterv = 0
    BtValider.Enabled = True
    BtDelete.Enabled = False
'    ChMnemo.Text = CHAINE_VIDE
'    chDescription.Text = CHAINE_VIDE
'    ChPath.Text = CHAINE_VIDE

End Sub


Private Sub BtValider_Click()
Dim chTmp As String
Dim lng As Integer
Dim Texte As String
Dim IDType As Long
Dim VntTempo As Variant
Dim chMnemoTable As String
Dim usIDMnemo As Long
Dim bUnique As Boolean
Dim usIDEtat As Long
Dim stInterv As TableInterv
Dim Ferme As String
    'verifier si le champ mnemo est renseigné
    If (ChMnemo.Text <> CHAINE_VIDE) Then
        'verifier si le champ mnemo ne comporte pas de carac interdit
        chTmp = ChMnemo.Text
        lng = Len(chTmp)
        If (VerifCaracMnemo(chTmp, lng)) Then
            ' verifier que le mnemo est unique
            If (VerifMnemoUnique(TABLE_INTERV, COL_MNEMO_INTERV, COL_ID_INTERV, ChMnemo.Text, M_usIDInterv, 0, 0, CHAINE_VIDE, 0)) Then
        
                'verifier qu'un chemin de fichier est renseigne
                If (ChOuvert.Text <> CHAINE_VIDE) Then
                
                    'verifier qu'un soft est select.
                    If (ComboEtat.Text <> CHAINE_VIDE) Then
                        'recuperer l'id etat
                        Select Case ComboEtat.Text
                            Case (DllLoadResString(CLng(5145)))
                                usIDEtat = 0
                            Case (DllLoadResString(CLng(5146)))
                                usIDEtat = 1
                            Case (DllLoadResString(CLng(5147)))
                                usIDEtat = 2
                        End Select
                        
                        stInterv.Symptome = RichTextSymptom.Text
                        stInterv.Action = RichTextActions.Text
                        stInterv.Solution = RichTextSolutions.Text
                        
                        If (CreateFicInterv(ChMnemo.Text, stInterv)) Then
                            'si date ferme = chaine vide alors mettre date init
                            If (ChFerme.Text = CHAINE_VIDE) Then
                                Ferme = DATE_INIT1
                            Else
                                Ferme = ChFerme.Text
                            End If
                            'si existant
                            If (M_usIDInterv > 0) Then
                                'maj de la table
                                Texte = "SELECT * FROM " & TABLE_INTERV & " WHERE " _
                                        & COL_ID_INTERV & "= " & M_usIDInterv
                                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                                If cpt > 0 Then
                                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                                    G_TabProjets(G_IndProjetSelect).RstProjet.Edit
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_INTERV) = ChMnemo.Text
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_INTERV) = ChDescription.Text
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_DATEOUV_INTERV) = ChOuvert.Text
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_DATEFERM_INTERV) = Ferme
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDETAT_INTERV) = usIDEtat
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_DUREE_INTERV) = CDbl(ChDuree.Text)
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDENTITE_INTERV) = G_TabProjets(G_IndProjetSelect).usIDEntite
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDXENTITE_INTERV) = G_TabProjets(G_IndProjetSelect).usIDXEntite
                                    G_TabProjets(G_IndProjetSelect).RstProjet.Update
                                End If
                                
                            Else
                                'On enregistre le nouveau
                                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_INTERV)
                                G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_INTERV) = ChMnemo.Text
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_INTERV) = ChDescription.Text
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_DATEOUV_INTERV) = ChOuvert.Text
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_DATEFERM_INTERV) = Ferme
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDETAT_INTERV) = usIDEtat
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_DUREE_INTERV) = CDbl(ChDuree.Text)
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDENTITE_INTERV) = G_TabProjets(G_IndProjetSelect).usIDEntite
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDXENTITE_INTERV) = G_TabProjets(G_IndProjetSelect).usIDXEntite
                                'Maj dans la table
                                G_TabProjets(G_IndProjetSelect).RstProjet.Update
                            End If
                            Call IncrementeVersion
                        End If
                    Else
                        'message d'erreur etat non select.
                        msg = DllLoadResString(CLng(5148))
                        titre = DllLoadResString(CLng(5001))
                        style = vbOKOnly + vbCritical
                        reponse = MsgBox(msg, style, titre)
                        ComboEtat.SetFocus
                    End If
                
                Else
                    'message d'erreur date ouv non renseignee
                    msg = DllLoadResString(CLng(5149))
                    titre = DllLoadResString(CLng(5001))
                    style = vbOKOnly + vbCritical
                    reponse = MsgBox(msg, style, titre)
                    BtDateOuv.SetFocus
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
    Call MajListeInterv
End Sub

Private Sub ChDuree_Change()
Dim lng As Integer
Dim chTmp As String
Dim bCaracInterdit As Boolean

    'verifier que le carac saisie est un numerique (0 à 9) + virgule
    lng = Len(ChDuree.Text)
    chTmp = ChDuree.Text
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
        ChDuree.Text = 0
    End If

End Sub

Private Sub Form_KeyDown(KeyCode As Integer, Shift As Integer)
Dim Ctl As Control
    'si c'est la touche ECHAP on ferme la fenetre
    If (KeyCode = vbKeyEscape) Then
        If (Me.Height = 9225) Then
            Me.Height = 3465
            BtValider.Enabled = False
        Else
            Unload Me
        End If
    End If
    If (KeyCode = vbKeyReturn) Then
        If (Me.Height = 9225) Then
            'si version exploitation modif impossible
            If (G_usFctDevioStudio <> FCT_EXPLOITATION) Then
               BtValider_Click
            End If
        Else
            lvListView_DblClick
        End If
    End If
End Sub

Private Sub Form_Load()
    DllLoadResStrings Me
    Me.Height = 3465
    BtValider.Enabled = False
    BtAnnuler.Enabled = True
    BtNouveau.Enabled = True
    BtDelete.Enabled = False
    ChDuree.Text = 0
    chIntervenant.Text = CHAINE_VIDE
    RichTextSymptom.Visible = True
    RichTextActions.Visible = False
    RichTextSolutions.Visible = False
   
    'charger la combo etat
    ComboEtat.Clear
    ComboEtat.AddItem (CStr(DllLoadResString(CLng(5145))))
    ComboEtat.AddItem (CStr(DllLoadResString(CLng(5146))))
    ComboEtat.AddItem (CStr(DllLoadResString(CLng(5147))))
    

    Call MajListeInterv
    
    'si version exploitation modif impossible
    If (G_usFctDevioStudio = FCT_EXPLOITATION) Then
        Me.BtDelete.Enabled = False
        Me.BtNouveau.Enabled = False
        Me.BtValider.Enabled = False
    End If
    
End Sub

Private Sub lvListView_Click()
    'si au moins un elt
    If (M_CptInterv > 0) Then
        If (lvListView.SelectedItem <> CHAINE_VIDE) Then
            'si version exploitation modif impossible
            If (G_usFctDevioStudio = FCT_EXPLOITATION) Then
                BtDelete.Enabled = False
            Else
                BtDelete.Enabled = True
            End If
            Me.Height = 3465
            BtValider.Enabled = False
        Else
            BtDelete.Enabled = False
        End If
    End If
End Sub
Sub MajListeInterv()
Dim usIDEtat As Long
    'clear des entetes de colonnes
    lvListView.ColumnHeaders.Clear
    'Add les entetes de colonnes
    'Mnemo
    Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5006)))
    
    'Description
    Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5007)))
    clmAdd.Width = 3000
    'etat
    Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5140)))
    clmAdd.Width = 1000
    'List view style rapport
    lvListView.View = lvwReport
    
    'clear des entetes de colonnes
    lvListView.ListItems.Clear

    'recupere la liste des interv
    Texte = "SELECT * FROM " & TABLE_INTERV _
            & " WHERE " & COL_IDENTITE_INTERV & " =" & G_TabProjets(G_IndProjetSelect).usIDEntite & " AND " & _
            COL_IDXENTITE_INTERV & " =" & G_TabProjets(G_IndProjetSelect).usIDXEntite
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    M_CptInterv = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (M_CptInterv > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        M_CptInterv = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
    End If
    For i = 1 To M_CptInterv
        'recupere le mnemo
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_INTERV)
        If IsNull(VntTempo) Then
            Set itmadd = lvListView.ListItems.Add(Text:=CHAINE_VIDE)
        Else
            Set itmadd = lvListView.ListItems.Add(Text:=CStr(VntTempo))
        End If

        'Description
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_INTERV)
        If IsNull(VntTempo) Then
            itmadd.SubItems(1) = CHAINE_VIDE
        Else
            itmadd.SubItems(1) = CStr(VntTempo)
        End If
        'path
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDETAT_INTERV)
        If IsNull(VntTempo) Then
            usIDEtat = 0
        Else
            usIDEtat = CLng(VntTempo)
        End If
        Select Case usIDEtat
            Case 0
            'en cours
            itmadd.SubItems(2) = CStr(DllLoadResString(CLng(5145)))
            Case 1
            'suspendu
            itmadd.SubItems(2) = CStr(DllLoadResString(CLng(5146)))
            Case 2
            'terminé
            itmadd.SubItems(2) = CStr(DllLoadResString(CLng(5147)))
        End Select
        
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
    Next i
End Sub


Private Sub lvListView_ColumnClick(ByVal ColumnHeader As MSComctlLib.ColumnHeader)
    If (lvListView.SortOrder = lvwAscending) Then
        lvListView.SortOrder = lvwDescending
    Else
        lvListView.SortOrder = lvwAscending
    End If
    lvListView.SortKey = ColumnHeader.Index - 1
    lvListView.Sorted = True

End Sub

Private Sub lvListView_DblClick()
Dim usIDEtat As Long
    If (M_CptInterv > 0) Then
        If (lvListView.SelectedItem <> CHAINE_VIDE) Then
            Me.Height = 9225
            BtValider.Enabled = True
            'recupere les param de l'interv  pour renseigner la frame
            Texte = "SELECT * FROM " & TABLE_INTERV _
                    & " WHERE " & COL_MNEMO_INTERV & " ='" & lvListView.SelectedItem & "'"
            
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            usIDEtat = 0
            If (cpt > 0) Then
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                'ID
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_INTERV)
                If IsNull(VntTempo) Then
                    M_usIDInterv = 0
                Else
                    M_usIDInterv = CLng(VntTempo)
                End If
                'Mnemo
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_INTERV)
                If IsNull(VntTempo) Then
                    ChMnemo.Text = CHAINE_VIDE
                Else
                    ChMnemo.Text = CStr(VntTempo)
                End If
                'description
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_INTERV)
                If IsNull(VntTempo) Then
                    ChDescription.Text = CHAINE_VIDE
                Else
                    ChDescription.Text = CStr(VntTempo)
                End If
                'date ouv
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DATEOUV_INTERV)
                If IsNull(VntTempo) Then
                    ChOuvert.Text = CHAINE_VIDE
                Else
                    ChOuvert.Text = CStr(VntTempo)
                End If
                'date ferm
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DATEFERM_INTERV)
                If IsNull(VntTempo) Then
                    ChFerme.Text = CHAINE_VIDE
                Else
                    If (CStr(VntTempo) = DATE_INIT1) Or (CStr(VntTempo) = DATE_INIT2) Then
                        ChFerme.Text = CHAINE_VIDE
                    Else
                        ChFerme.Text = CStr(VntTempo)
                    End If
                End If
                'duree
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DUREE_INTERV)
                If IsNull(VntTempo) Then
                    ChDuree.Text = 0
                Else
                    ChDuree.Text = CStr(VntTempo)
                End If
                
                'etat
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDETAT_INTERV)
                If IsNull(VntTempo) Then
                    usIDEtat = 0
                Else
                    usIDEtat = CLng(VntTempo)
                End If
                Select Case usIDEtat
                    Case 0
                    'en cours
                    ComboEtat.Text = CStr(DllLoadResString(CLng(5145)))
                    Case 1
                    'suspendu
                    ComboEtat.Text = CStr(DllLoadResString(CLng(5146)))
                    Case 2
                    'terminé
                    ComboEtat.Text = CStr(DllLoadResString(CLng(5147)))
                End Select
                'symptome
                Call ChargeSymptome(ChMnemo.Text)
                'action
                Call ChargeAction(ChMnemo.Text)
                'solution
                Call ChargeSolution(ChMnemo.Text)
            End If
        End If
    End If
End Sub


Private Sub TabStrip1_Click()
    If (TabStrip1.SelectedItem = DllLoadResString(CLng(5136))) Then
        RichTextSymptom.Visible = True
        RichTextActions.Visible = False
        RichTextSolutions.Visible = False
        RichTextSymptom.SetFocus
    Else
        If (TabStrip1.SelectedItem = DllLoadResString(CLng(5137))) Then
            'ChampALire = COL_ACTION_INTERV
            RichTextSymptom.Visible = False
            RichTextActions.Visible = True
            RichTextSolutions.Visible = False
            RichTextActions.SetFocus

        Else
            If (TabStrip1.SelectedItem = DllLoadResString(CLng(5138))) Then
                'ChampALire = COL_SOLUTIONS_INTERV
                RichTextSymptom.Visible = False
                RichTextActions.Visible = False
                RichTextSolutions.Visible = True
                RichTextSolutions.SetFocus

            End If
        End If
    End If
End Sub
Sub ChargeSymptome(Mnemo As String)
Dim TabLigne() As String
Dim strElement As String
Dim TabLigneAffichee(512) As String
Dim CptLigneAffichee As Integer
Dim IndLigneAffichee  As Integer
Dim FicInterv As String

    FicInterv = G_TabProjets(G_IndProjetSelect).CheminInterv _
                & CH_BACKSLASH & Mnemo & EXT_INT
                
    On Error GoTo ErreurOuvFic
    Open FicInterv For Input Shared As #1
    On Error GoTo 0
    
    On Error GoTo FinNormal
    Input #1, LigneFic
    On Error GoTo 0
    
    CptLigneAffichee = 0
    
    While (1)
        TabLigne = Split(LigneFic, CH_SEPARATEUR)
        '
        For lngcount = LBound(TabLigne) To UBound(TabLigne)
            strElement = TabLigne(lngcount)
            If (strElement = CLE_SYMPTOME) Then
                TypeChaine = strElement
            Else
                If (strElement = CLE_ACTION) Then
                    TypeChaine = strElement
                Else
                    If (strElement = CLE_SOLUTION) Then
                        TypeChaine = strElement
                    End If
                End If
            End If
    
            'si c'est de type SYMPTOME
            If (TypeChaine = CLE_SYMPTOME) Then
                If (CptLigneAffichee < 512) Then
                    TabLigneAffichee(CptLigneAffichee) = strElement
                    CptLigneAffichee = CptLigneAffichee + 1
                End If
            End If
        Next
            
        On Error GoTo FinNormal
        Input #1, LigneFic
        If (LigneFic = CHAINE_VIDE) And (TypeChaine = CLE_SYMPTOME) And (CptLigneAffichee < 512) Then
            TabLigneAffichee(CptLigneAffichee) = LigneFic
            CptLigneAffichee = CptLigneAffichee + 1
        End If
        
        On Error GoTo 0
        
    Wend
    
FinNormal:
    Close #1
    
    'creation d'un fichier tmp pour lire le symptome
    FicInterv = G_TabProjets(G_IndProjetSelect).CheminInterv _
                & CH_BACKSLASH & "fictmp.tmp"
    
    On Error GoTo ErreurOuvFic
    Open FicInterv For Output Shared As #1
    On Error GoTo 0
    
    IndLigneAffichee = 1
    
    While (IndLigneAffichee < CptLigneAffichee)
            
        Print #1, TabLigneAffichee(IndLigneAffichee)
        IndLigneAffichee = IndLigneAffichee + 1
    Wend
    Close #1
    
    RichTextSymptom.LoadFile FicInterv, rtfText
    
    GoTo fin
    
ErreurOuvFic:
'Emettre un message d'erreur impossible d'ouvrir le fichier
msg = DllLoadResString(CLng(5150)) & FicInterv
titre = DllLoadResString(CLng(5001))
style = vbOKOnly + vbCritical
reponse = MsgBox(msg, style, titre)
    
fin:


End Sub
Sub ChargeAction(Mnemo As String)
Dim TabLigne() As String
Dim strElement As String
Dim TabLigneAffichee(512) As String
Dim CptLigneAffichee As Integer
Dim IndLigneAffichee  As Integer
Dim FicInterv As String

    FicInterv = G_TabProjets(G_IndProjetSelect).CheminInterv _
                & CH_BACKSLASH & Mnemo & EXT_INT
                
    On Error GoTo ErreurOuvFic
    Open FicInterv For Input Shared As #1
    On Error GoTo 0
    
    On Error GoTo FinNormal
    Input #1, LigneFic
    On Error GoTo 0
    
    CptLigneAffichee = 0
    
    While (1)
        TabLigne = Split(LigneFic, CH_SEPARATEUR)
        '
        For lngcount = LBound(TabLigne) To UBound(TabLigne)
            strElement = TabLigne(lngcount)
            If (strElement = CLE_SYMPTOME) Then
                TypeChaine = strElement
            Else
                If (strElement = CLE_ACTION) Then
                    TypeChaine = strElement
                Else
                    If (strElement = CLE_SOLUTION) Then
                        TypeChaine = strElement
                    End If
                End If
            End If
    
            'si c'est de type ACTION
            If (TypeChaine = CLE_ACTION) Then
                If (CptLigneAffichee < 512) Then
                    TabLigneAffichee(CptLigneAffichee) = strElement
                    CptLigneAffichee = CptLigneAffichee + 1
                End If
            End If
        Next
            
        On Error GoTo FinNormal
        Input #1, LigneFic
        If (LigneFic = CHAINE_VIDE) And (TypeChaine = CLE_ACTION) And (CptLigneAffichee < 512) Then
            TabLigneAffichee(CptLigneAffichee) = LigneFic
            CptLigneAffichee = CptLigneAffichee + 1
        End If
        
        On Error GoTo 0
        
    Wend
    
FinNormal:
    Close #1
    
    'creation d'un fichier tmp pour lire le symptome
    FicInterv = G_TabProjets(G_IndProjetSelect).CheminInterv _
                & CH_BACKSLASH & "fictmp.tmp"
    
    On Error GoTo ErreurOuvFic
    Open FicInterv For Output Shared As #1
    On Error GoTo 0
    
    IndLigneAffichee = 1
    
    While (IndLigneAffichee < CptLigneAffichee)
            
        Print #1, TabLigneAffichee(IndLigneAffichee)
        IndLigneAffichee = IndLigneAffichee + 1
    Wend
    Close #1
    
    RichTextActions.LoadFile FicInterv, rtfText
    
    GoTo fin
    
ErreurOuvFic:
'Emettre un message d'erreur impossible d'ouvrir le fichier
msg = DllLoadResString(CLng(5150)) & FicInterv
titre = DllLoadResString(CLng(5001))
style = vbOKOnly + vbCritical
reponse = MsgBox(msg, style, titre)
    
fin:


End Sub

Sub ChargeSolution(Mnemo As String)
Dim TabLigne() As String
Dim strElement As String
Dim TabLigneAffichee(512) As String
Dim CptLigneAffichee As Integer
Dim IndLigneAffichee  As Integer
Dim FicInterv As String

    FicInterv = G_TabProjets(G_IndProjetSelect).CheminInterv _
                & CH_BACKSLASH & Mnemo & EXT_INT
                
    On Error GoTo ErreurOuvFic
    Open FicInterv For Input Shared As #1
    On Error GoTo 0
    
    On Error GoTo FinNormal
    Input #1, LigneFic
    On Error GoTo 0
    
    CptLigneAffichee = 0
    
    While (1)
        TabLigne = Split(LigneFic, CH_SEPARATEUR)
        '
        For lngcount = LBound(TabLigne) To UBound(TabLigne)
            strElement = TabLigne(lngcount)
            If (strElement = CLE_SYMPTOME) Then
                TypeChaine = strElement
            Else
                If (strElement = CLE_ACTION) Then
                    TypeChaine = strElement
                Else
                    If (strElement = CLE_SOLUTION) Then
                        TypeChaine = strElement
                    End If
                End If
            End If
    
            'si c'est de type SOLUTION
            If (TypeChaine = CLE_SOLUTION) Then
                If (CptLigneAffichee < 512) Then
                    TabLigneAffichee(CptLigneAffichee) = strElement
                    CptLigneAffichee = CptLigneAffichee + 1
                End If
            End If
        Next
            
        On Error GoTo FinNormal
        Input #1, LigneFic
        If (LigneFic = CHAINE_VIDE) And (TypeChaine = CLE_SOLUTION) And (CptLigneAffichee < 512) Then
            TabLigneAffichee(CptLigneAffichee) = LigneFic
            CptLigneAffichee = CptLigneAffichee + 1
        End If
        
        On Error GoTo 0
        
    Wend
    
FinNormal:
    Close #1
    
    'creation d'un fichier tmp pour lire le symptome
    FicInterv = G_TabProjets(G_IndProjetSelect).CheminInterv _
                & CH_BACKSLASH & "fictmp.tmp"
    
    On Error GoTo ErreurOuvFic
    Open FicInterv For Output Shared As #1
    On Error GoTo 0
    
    IndLigneAffichee = 1
    
    While (IndLigneAffichee < CptLigneAffichee)
            
        Print #1, TabLigneAffichee(IndLigneAffichee)
        IndLigneAffichee = IndLigneAffichee + 1
    Wend
    Close #1
    
    RichTextSolutions.LoadFile FicInterv, rtfText
    
    GoTo fin
    
ErreurOuvFic:
'Emettre un message d'erreur impossible d'ouvrir le fichier
msg = DllLoadResString(CLng(5150)) & FicInterv
titre = DllLoadResString(CLng(5001))
style = vbOKOnly + vbCritical
reponse = MsgBox(msg, style, titre)
    
fin:


End Sub


