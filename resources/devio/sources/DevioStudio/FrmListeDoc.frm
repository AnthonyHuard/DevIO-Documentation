VERSION 5.00
Object = "{F9043C88-F6F2-101A-A3C9-08002B2F49FB}#1.2#0"; "COMDLG32.OCX"
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
Begin VB.Form FrmListeDoc 
   BorderStyle     =   3  'Fixed Dialog
   Caption         =   "liste doc"
   ClientHeight    =   6405
   ClientLeft      =   45
   ClientTop       =   330
   ClientWidth     =   8670
   Icon            =   "FrmListeDoc.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   LockControls    =   -1  'True
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   6405
   ScaleWidth      =   8670
   ShowInTaskbar   =   0   'False
   StartUpPosition =   2  'CenterScreen
   Tag             =   "5125"
   Begin VB.CommandButton BtVisualiser 
      Caption         =   "visualiser"
      Height          =   375
      Left            =   3600
      TabIndex        =   2
      Tag             =   "5134"
      Top             =   3480
      Width           =   1455
   End
   Begin VB.CommandButton BtValider 
      Caption         =   "Valider"
      Height          =   375
      Left            =   5220
      TabIndex        =   3
      Tag             =   "5017"
      Top             =   3480
      Width           =   1455
   End
   Begin VB.Frame Frame1 
      Height          =   1815
      Left            =   240
      TabIndex        =   12
      Top             =   4320
      Width           =   8175
      Begin VB.ComboBox ComboSoft 
         Height          =   315
         Left            =   5400
         Style           =   2  'Dropdown List
         TabIndex        =   7
         Top             =   360
         Width           =   2295
      End
      Begin VB.TextBox chDescription 
         Height          =   285
         Left            =   1440
         MaxLength       =   255
         TabIndex        =   10
         Top             =   1320
         Width           =   6255
      End
      Begin VB.CommandButton BtChemin 
         Caption         =   "..."
         Height          =   255
         Left            =   7080
         TabIndex        =   9
         Top             =   840
         Width           =   615
      End
      Begin VB.TextBox ChPath 
         Height          =   285
         Left            =   1440
         MaxLength       =   255
         TabIndex        =   8
         Top             =   840
         Width           =   5415
      End
      Begin VB.TextBox ChMnemo 
         Height          =   285
         Left            =   1440
         MaxLength       =   50
         TabIndex        =   6
         Top             =   360
         Width           =   1935
      End
      Begin VB.Label Label5 
         Caption         =   "description"
         Height          =   255
         Left            =   240
         TabIndex        =   16
         Tag             =   "5007"
         Top             =   1320
         Width           =   1095
      End
      Begin VB.Label Label4 
         Caption         =   "Chemin"
         Height          =   255
         Left            =   240
         TabIndex        =   15
         Tag             =   "5141"
         Top             =   840
         Width           =   1095
      End
      Begin VB.Label Label2 
         Caption         =   "Liste des logiciels"
         Height          =   255
         Left            =   3840
         TabIndex        =   14
         Tag             =   "5126"
         Top             =   360
         Width           =   1455
      End
      Begin VB.Label Label1 
         Caption         =   "Mnemo"
         Height          =   255
         Left            =   240
         TabIndex        =   13
         Tag             =   "5006"
         Top             =   360
         Width           =   975
      End
   End
   Begin VB.CommandButton BtDelete 
      Caption         =   "delete"
      Height          =   375
      Left            =   1980
      TabIndex        =   1
      Tag             =   "5124"
      Top             =   3480
      Width           =   1455
   End
   Begin VB.CommandButton BtNouveau 
      Caption         =   "new"
      Height          =   375
      Left            =   360
      TabIndex        =   0
      Tag             =   "5123"
      Top             =   3480
      Width           =   1455
   End
   Begin VB.CommandButton BtAnnuler 
      Caption         =   "annuler"
      Height          =   375
      Left            =   6840
      TabIndex        =   4
      Tag             =   "5018"
      Top             =   3480
      Width           =   1455
   End
   Begin MSComctlLib.ListView lvListView 
      CausesValidation=   0   'False
      Height          =   2760
      Left            =   240
      TabIndex        =   5
      Top             =   360
      Width           =   8205
      _ExtentX        =   14473
      _ExtentY        =   4868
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
   Begin MSComDlg.CommonDialog OuvertureFichier 
      Left            =   240
      Top             =   0
      _ExtentX        =   847
      _ExtentY        =   847
      _Version        =   393216
   End
   Begin VB.Line Line1 
      BorderColor     =   &H00E0E0E0&
      X1              =   240
      X2              =   8400
      Y1              =   3960
      Y2              =   3960
   End
   Begin VB.Line Line2 
      BorderColor     =   &H00808080&
      X1              =   240
      X2              =   8400
      Y1              =   3360
      Y2              =   3360
   End
   Begin VB.Line Line3 
      BorderColor     =   &H00808080&
      X1              =   240
      X2              =   240
      Y1              =   3360
      Y2              =   3960
   End
   Begin VB.Line Line4 
      BorderColor     =   &H00E0E0E0&
      X1              =   8400
      X2              =   8400
      Y1              =   3360
      Y2              =   3960
   End
   Begin VB.Label Label3 
      BackColor       =   &H0000FF00&
      BackStyle       =   0  'Transparent
      Caption         =   "TECHNILOG"
      ForeColor       =   &H00000000&
      Height          =   375
      Left            =   240
      TabIndex        =   11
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
      Top             =   3360
      Width           =   8175
   End
End
Attribute VB_Name = "FrmListeDoc"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Dim M_usIDDoc  As Long
Dim M_CptDoc As Long
Dim M_CptLog As Long
Dim M_tabLog() As TableLog

Private Sub BtAnnuler_Click()
    Unload Me
End Sub

Private Sub BtChemin_Click()
Dim szExt As String
    'il faut que le soft soit select.
    If ComboSoft.Text <> CHAINE_VIDE Then
        'recuperer l'ext du soft
        For i = 1 To M_CptLog
            If (ComboSoft.Text = M_tabLog(i).szLog) Then
                szExt = M_tabLog(i).szExt
                Exit For
            End If
        Next i
        On Error Resume Next
        OuvertureFichier.Flags = cdlOFNHideReadOnly Or cdlOFNExplorer
        OuvertureFichier.CancelError = True
           
        OuvertureFichier.DialogTitle = DllLoadResString(CLng(5041))
        
        If (szExt <> CHAINE_VIDE) Then
            OuvertureFichier.Filter = "FILE " & M_tabLog(i).szLog & "(*." _
                                & szExt & " )|*." & szExt
        Else
            OuvertureFichier.Filter = szExt
        End If
        
        OuvertureFichier.FileName = ""
        OuvertureFichier.ShowOpen
        
        If Err = cdlCancel Then Exit Sub
        ChPath.Text = OuvertureFichier.FileName
    
    Else
        'message d'erreur soft non renseigné
        msg = DllLoadResString(CLng(5132))
        titre = DllLoadResString(CLng(5001))
        style = vbOKOnly + vbCritical
        reponse = MsgBox(msg, style, titre)
        ComboSoft.SetFocus
    End If

End Sub

Private Sub BtDelete_Click()
Dim usIDDoc As Long
    If (lvListView.SelectedItem <> CHAINE_VIDE) Then
    
        'message de confirmation de suppression
        msg = DllLoadResString(CLng(5133)) & lvListView.SelectedItem
        titre = DllLoadResString(CLng(5037))
        style = vbYesNo + vbQuestion
        reponse = MsgBox(msg, style, titre)
        'si on valide, reponse=oui
        If reponse = vbYes Then
            'recupere l'id du document
            Texte = "SELECT * FROM " & TABLE_DOC _
                    & " WHERE " & COL_MNEMO_DOC & " ='" & lvListView.SelectedItem & "'"
            
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            usIDDoc = 0
            If (cpt > 0) Then
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                'ID
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_DOC)
                If IsNull(VntTempo) Then
                    usIDDoc = 0
                Else
                    usIDDoc = CLng(VntTempo)
                End If
                If (usIDDoc > 0) Then
                    'detruire le document
                    Texte = "DELETE * FROM " & TABLE_DOC & " WHERE " _
                            & COL_ID_DOC & "=" & usIDDoc
                    G_TabProjets(G_IndProjetSelect).DbProjet.Execute (Texte)
                End If
            End If
        End If
    Else
        BtDelete.Enabled = False
        BtVisualiser.Enabled = False
    End If
    Call MajListeDoc
End Sub

Private Sub BtVisualiser_Click()
Dim usIDLog As Long
Dim szDoc As String
    If (lvListView.SelectedItem <> CHAINE_VIDE) Then
        'recuperer l'ID du soft
        Texte = "SELECT * FROM " & TABLE_DOC _
                & " WHERE " & COL_MNEMO_DOC & " ='" & lvListView.SelectedItem & "'"
        
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        usIDLog = 0
        If (cpt > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            'path
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PATH_DOC)
            If IsNull(VntTempo) Then
                szDoc = CHAINE_VIDE
            Else
                szDoc = CStr(VntTempo)
            End If
            
            'ID
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDSOFT_DOC)
            If IsNull(VntTempo) Then
                usIDLog = 0
            Else
                usIDLog = CLng(VntTempo)
            End If
            For i = 1 To M_CptLog
                If (usIDLog = M_tabLog(i).usID) Then
                    Exit For
                End If
            Next i
            On Error GoTo ErreurShell1
            Texte = M_tabLog(i).szPath & CHAINE_ESPACE & szDoc
            retVal = Shell(Texte, 1)
            On Error GoTo 0
            
        End If

    End If
    GoTo fin:
ErreurShell1:
'Msg d'erreur Impossible de lancer le logiciel select
msg = DllLoadResString(CLng(5135))
titre = DllLoadResString(CLng(5001))
style = vbOKOnly + vbCritical
reponse = MsgBox(msg, style, titre)
fin:
End Sub

Private Sub BtNouveau_Click()
    Me.Height = 6780
    M_usIDDoc = 0
    BtValider.Enabled = True
    BtDelete.Enabled = False
    BtVisualiser.Enabled = False
    ChMnemo.Text = CHAINE_VIDE
    ChDescription.Text = CHAINE_VIDE
    ChPath.Text = CHAINE_VIDE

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
Dim usIDLog As Long

    'verifier si le champ mnemo est renseigné
    If (ChMnemo.Text <> CHAINE_VIDE) Then
        'verifier si le champ mnemo ne comporte pas de carac interdit
        chTmp = ChMnemo.Text
        lng = Len(chTmp)
        If (VerifCaracMnemo(chTmp, lng)) Then
            ' verifier que le mnemo est unique
            If (VerifMnemoUnique(TABLE_DOC, COL_MNEMO_DOC, COL_ID_DOC, ChMnemo.Text, M_usIDDoc, 0, 0, CHAINE_VIDE, 0)) Then
                'verifier qu'un chemin de fichier est renseigne
                If (ChPath.Text <> CHAINE_VIDE) Then
                
                    'verifier qu'un soft est select.
                    If (ComboSoft.Text <> CHAINE_VIDE) Then
                        'recuperer l'id du soft
                        For i = 1 To M_CptLog
                            If (ComboSoft.Text = M_tabLog(i).szLog) Then
                                usIDLog = M_tabLog(i).usID
                                Exit For
                            End If
                        Next i
                        'si existant
                        If (M_usIDDoc > 0) Then
                            'maj de la table
                            Texte = "SELECT * FROM " & TABLE_DOC & " WHERE " _
                                    & COL_ID_DOC & "= " & M_usIDDoc
                            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                            If cpt > 0 Then
                                G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                                G_TabProjets(G_IndProjetSelect).RstProjet.Edit
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_DOC) = ChMnemo.Text
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_DOC) = ChDescription.Text
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_PATH_DOC) = ChPath.Text
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDSOFT_DOC) = usIDLog
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDENTITE_DOC) = G_TabProjets(G_IndProjetSelect).usIDEntite
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDXENTITE_DOC) = G_TabProjets(G_IndProjetSelect).usIDXEntite
                                G_TabProjets(G_IndProjetSelect).RstProjet.Update
                            End If
                            
                        Else
                            'On enregistre le nouveau
                            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_DOC)
                            G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_DOC) = ChMnemo.Text
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_DOC) = ChDescription.Text
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_PATH_DOC) = ChPath.Text
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDSOFT_DOC) = usIDLog
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDENTITE_DOC) = G_TabProjets(G_IndProjetSelect).usIDEntite
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDXENTITE_DOC) = G_TabProjets(G_IndProjetSelect).usIDXEntite
                            'Maj dans la table
                            G_TabProjets(G_IndProjetSelect).RstProjet.Update
                        End If
                        
                        Call IncrementeVersion
                    
                    Else
                        'message d'erreur soft non renseigné
                        msg = DllLoadResString(CLng(5132))
                        titre = DllLoadResString(CLng(5001))
                        style = vbOKOnly + vbCritical
                        reponse = MsgBox(msg, style, titre)
                        ComboSoft.SetFocus
                    End If
                
                Else
                    'message d'erreur path non renseigné
                    msg = DllLoadResString(CLng(5130))
                    titre = DllLoadResString(CLng(5001))
                    style = vbOKOnly + vbCritical
                    reponse = MsgBox(msg, style, titre)
                    ChPath.SetFocus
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
    Call MajListeDoc
End Sub

Private Sub Form_KeyDown(KeyCode As Integer, Shift As Integer)
Dim Ctl As Control
    'si c'est la touche ECHAP on ferme la fenetre
    If (KeyCode = vbKeyEscape) Then
        If (Me.Height = 6780) Then
            Me.Height = 4590
            BtValider.Enabled = False
        Else
            Unload Me
        End If
    End If
    If (KeyCode = vbKeyReturn) Then
        If (Me.Height = 6780) Then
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
    Me.Height = 4590
    BtValider.Enabled = False
    BtAnnuler.Enabled = True
    BtNouveau.Enabled = True
    BtDelete.Enabled = False
    BtVisualiser.Enabled = False
    
    'reinit du m-tablog
    For i = 1 To M_CptLog
        M_tabLog(i).szExt = CHAINE_VIDE
        M_tabLog(i).szLog = CHAINE_VIDE
        M_tabLog(i).szPath = CHAINE_VIDE
        M_tabLog(i).usID = 0
    Next i
    'charger la liste des logiciels
    Set G_RstDevioStudio = _
    G_DbDevioStudio.OpenRecordset(TABLE_LOGICIEL)
    M_CptLog = G_RstDevioStudio.RecordCount
    If (M_CptLog > 0) Then
        G_RstDevioStudio.MoveLast
        M_CptLog = G_RstDevioStudio.RecordCount
        ReDim M_tabLog(M_CptLog)
        G_RstDevioStudio.MoveFirst
    End If
    For i = 1 To M_CptLog
        'recupere le mnemo
        VntTempo = G_RstDevioStudio(COL_MNEMO_LOGICIEL)
        If IsNull(VntTempo) Then
            M_tabLog(i).szLog = CHAINE_VIDE
        Else
            M_tabLog(i).szLog = CStr(VntTempo)
            ComboSoft.AddItem (CStr(VntTempo))
        End If
        'recupere le path
        VntTempo = G_RstDevioStudio(COL_PATH_LOGICIEL)
        If IsNull(VntTempo) Then
            M_tabLog(i).szPath = CHAINE_VIDE
        Else
            M_tabLog(i).szPath = CStr(VntTempo)
        End If
        'recupere l'ext
        VntTempo = G_RstDevioStudio(COL_EXT_LOGICIEL)
        If IsNull(VntTempo) Then
            M_tabLog(i).szExt = CHAINE_VIDE
        Else
            M_tabLog(i).szExt = CStr(VntTempo)
        End If

        'id soft
        VntTempo = G_RstDevioStudio(COL_ID_LOGICIEL)
        If IsNull(VntTempo) Then
            M_tabLog(i).usID = 0
        Else
            M_tabLog(i).usID = CLng(VntTempo)
        End If
        G_RstDevioStudio.MoveNext
    Next i
    
    Call MajListeDoc
    
    'si version exploitation modif impossible
    If (G_usFctDevioStudio = FCT_EXPLOITATION) Then
        Me.BtDelete.Enabled = False
        Me.BtNouveau.Enabled = False
        Me.BtValider.Enabled = False
    End If
    
End Sub

Private Sub lvListView_Click()
    'si au moins un elt
    If (M_CptDoc > 0) Then
        If (lvListView.SelectedItem <> CHAINE_VIDE) Then
            'si version exploitation modif impossible
            If (G_usFctDevioStudio = FCT_EXPLOITATION) Then
                BtDelete.Enabled = False
            Else
                BtDelete.Enabled = True
            End If
            BtVisualiser.Enabled = True
            Me.Height = 4590
            BtValider.Enabled = False
        Else
            BtDelete.Enabled = False
            BtVisualiser.Enabled = False
        End If
    End If
End Sub
Sub MajListeDoc()

    'clear des entetes de colonnes
    lvListView.ColumnHeaders.Clear
    'Add les entetes de colonnes
    'Mnemo
    Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5006)))
    
    'Description
    Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5007)))
    clmAdd.Width = 3000
    'chemin
    Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5129)))
    clmAdd.Width = 3000
    'List view style rapport
    lvListView.View = lvwReport
    
    'clear des entetes de colonnes
    lvListView.ListItems.Clear

    'recupere la liste des Documentation
    Texte = "SELECT * FROM " & TABLE_DOC _
            & " WHERE " & COL_IDENTITE_DOC & " =" & G_TabProjets(G_IndProjetSelect).usIDEntite & " AND " & _
            COL_IDXENTITE_DOC & " =" & G_TabProjets(G_IndProjetSelect).usIDXEntite
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    M_CptDoc = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (M_CptDoc > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        M_CptDoc = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
    End If
    For i = 1 To M_CptDoc
        'recupere le mnemo
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_DOC)
        If IsNull(VntTempo) Then
            Set itmadd = lvListView.ListItems.Add(Text:=CHAINE_VIDE)
        Else
            Set itmadd = lvListView.ListItems.Add(Text:=CStr(VntTempo))
        End If

        'Description
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_DOC)
        If IsNull(VntTempo) Then
            itmadd.SubItems(1) = CHAINE_VIDE
        Else
            itmadd.SubItems(1) = CStr(VntTempo)
        End If
        'path
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PATH_DOC)
        If IsNull(VntTempo) Then
            itmadd.SubItems(2) = CHAINE_VIDE
        Else
            itmadd.SubItems(2) = CStr(VntTempo)
        End If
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
Dim usIDLog As Long
    If (M_CptDoc > 0) Then
        If (lvListView.SelectedItem <> CHAINE_VIDE) Then
            Me.Height = 6780
            BtValider.Enabled = True
            'recupere les param du logiciel pour renseigner la frame
            Texte = "SELECT * FROM " & TABLE_DOC _
                    & " WHERE " & COL_MNEMO_DOC & " ='" & lvListView.SelectedItem & "'"
            
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            usIDLog = 0
            If (cpt > 0) Then
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                'ID
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_DOC)
                If IsNull(VntTempo) Then
                    M_usIDDoc = 0
                Else
                    M_usIDDoc = CLng(VntTempo)
                End If
                'Mnemo
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_DOC)
                If IsNull(VntTempo) Then
                    ChMnemo.Text = CHAINE_VIDE
                Else
                    ChMnemo.Text = CStr(VntTempo)
                End If
                'path
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PATH_DOC)
                If IsNull(VntTempo) Then
                    ChPath.Text = CHAINE_VIDE
                Else
                    ChPath.Text = CStr(VntTempo)
                End If
                'description
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_DOC)
                If IsNull(VntTempo) Then
                    ChDescription.Text = CHAINE_VIDE
                Else
                    ChDescription.Text = CStr(VntTempo)
                End If
                'soft
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDSOFT_DOC)
                If IsNull(VntTempo) Then
                    usIDLog = 0
                Else
                    usIDLog = CLng(VntTempo)
                End If
                For i = 1 To M_CptLog
                    If (usIDLog = M_tabLog(i).usID) Then
                        ComboSoft.Text = M_tabLog(i).szLog
                        Exit For
                    End If
                Next i
            End If
            
        End If
    End If
End Sub
