VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
Begin VB.Form FrmTabValeur 
   BorderStyle     =   3  'Fixed Dialog
   Caption         =   "Tableau de points"
   ClientHeight    =   5625
   ClientLeft      =   45
   ClientTop       =   330
   ClientWidth     =   3915
   Icon            =   "FrmTabValeur.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   LockControls    =   -1  'True
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   5625
   ScaleWidth      =   3915
   ShowInTaskbar   =   0   'False
   StartUpPosition =   1  'CenterOwner
   Tag             =   "5303"
   Begin VB.Frame Frame1 
      Height          =   1170
      Left            =   255
      TabIndex        =   8
      Top             =   3405
      Width           =   3345
      Begin VB.CommandButton btRetirer 
         Caption         =   "Command3"
         Height          =   285
         Left            =   120
         TabIndex        =   3
         Tag             =   "5311"
         Top             =   780
         Width           =   885
      End
      Begin VB.CommandButton btModifier 
         Caption         =   "Command2"
         Height          =   285
         Left            =   1200
         TabIndex        =   4
         Tag             =   "5310"
         Top             =   780
         Width           =   885
      End
      Begin VB.CommandButton btAjouter 
         Caption         =   "Command1"
         Height          =   285
         Left            =   2295
         TabIndex        =   5
         Tag             =   "5309"
         Top             =   780
         Width           =   885
      End
      Begin VB.TextBox chY 
         Height          =   300
         Left            =   1740
         TabIndex        =   2
         Text            =   "Text2"
         Top             =   330
         Width           =   1410
      End
      Begin VB.TextBox chX 
         Height          =   300
         Left            =   150
         TabIndex        =   1
         Text            =   "Text1"
         Top             =   330
         Width           =   1410
      End
   End
   Begin MSComctlLib.ListView lvListView 
      Height          =   2925
      Left            =   270
      TabIndex        =   0
      Top             =   330
      Width           =   3330
      _ExtentX        =   5874
      _ExtentY        =   5159
      LabelWrap       =   -1  'True
      HideSelection   =   0   'False
      _Version        =   393217
      ForeColor       =   -2147483640
      BackColor       =   -2147483643
      BorderStyle     =   1
      Appearance      =   1
      NumItems        =   0
   End
   Begin VB.CommandButton BtAnnuler 
      Caption         =   "Annuler"
      Height          =   375
      Left            =   2160
      TabIndex        =   7
      Tag             =   "5018"
      Top             =   4950
      Width           =   1455
   End
   Begin VB.CommandButton BtValider 
      Caption         =   "Valider"
      Height          =   375
      Left            =   240
      TabIndex        =   6
      Tag             =   "5017"
      Top             =   4950
      Width           =   1455
   End
End
Attribute VB_Name = "FrmTabValeur"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Private Sub BtAjouter_Click()
    'x
    Set itmadd = lvListView.ListItems.Add(Text:=CStr(chX.Text))
    'y
    itmadd.SubItems(1) = CStr(chY.Text)
End Sub

Private Sub BtAnnuler_Click()
    Unload Me
End Sub


Private Sub btModifier_Click()
    If (lvListView.ListItems.COUNT > 0) Then
        If (lvListView.SelectedItem <> CHAINE_VIDE) Then
            lvListView.ListItems(lvListView.SelectedItem.Index).Text = chX.Text
            lvListView.ListItems(lvListView.SelectedItem.Index).SubItems(1) = chY.Text
        End If
    End If
End Sub

Private Sub BtRetirer_Click()
    If (lvListView.ListItems.COUNT > 0) Then
        If (lvListView.SelectedItem <> CHAINE_VIDE) Then
            lvListView.ListItems.Remove (lvListView.SelectedItem.Index)
        End If
    End If
End Sub

Private Sub BtValider_Click()
    'delete tous les enreg
    Texte = "DELETE * FROM " & G_szNomTablePoints
    G_TabProjets(G_IndProjetSelect).DbProjet.Execute (Texte)
    
    'enregistrer les nouveaux points dans la bd
    For i = 1 To lvListView.ListItems.COUNT
        'On enregistre le nouveau
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(G_szNomTablePoints)
        G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_VALX_TABLE_POINT) = lvListView.ListItems(i).Text
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_VALY_TABLE_POINT) = lvListView.ListItems(i).SubItems(1)
        G_TabProjets(G_IndProjetSelect).RstProjet.Update
    Next i
    G_TabProjets(G_IndProjetSelect).RstProjet.Close
    Unload Me
End Sub

Private Sub chX_Change()
Dim lng As Integer
Dim chTmp As String
Dim bCaracInterdit As Boolean

    'verifier que le carac saisie est un numerique (0 à 9) + virgule
    lng = Len(chX.Text)
    chTmp = chX.Text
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
        chX.Text = 0
    End If
End Sub

Private Sub chY_Change()
Dim lng As Integer
Dim chTmp As String
Dim bCaracInterdit As Boolean

    'verifier que le carac saisie est un numerique (0 à 9) + virgule
    lng = Len(chY.Text)
    chTmp = chY.Text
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
        chY.Text = 0
    End If

End Sub

Private Sub Form_KeyDown(KeyCode As Integer, Shift As Integer)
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
    If (KeyCode = vbKeyDown) Or (KeyCode = vbKeyUp) Then
        lvListView_Click
    End If

End Sub

Private Sub Form_Load()
    DllLoadResStrings Me
    lvListView.LabelEdit = lvwManual
    Call MajListeTableauPointsBD
    chX.Text = "0"
    chY.Text = "0"
    'si version exploitation modif impossible
    If (G_usFctDevioStudio = FCT_EXPLOITATION) Then
        Me.BtValider.Enabled = False
    End If
    
End Sub

Sub MajListeTableauPointsBD()
Dim Texte As String

    M_CptPoints = 0
    M_CptPointsVisible = 0
    'clear des entetes de colonnes
    lvListView.ColumnHeaders.Clear
    'Add les entetes de colonnes
    'points X
    Set clmAdd = lvListView.ColumnHeaders.Add(Text:=G_szLibelleX)
    'Points Y
    Set clmAdd = lvListView.ColumnHeaders.Add(Text:=G_szLibelleY)
    
    'Set the view property of the Listview control to Report view
    lvListView.View = lvwReport
    
    'clear des entetes de colonnes
    lvListView.ListItems.Clear
    'ouvrir la table des points
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(G_szNomTablePoints)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        For i = 0 To cpt - 1
            'x
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_VALX_TABLE_POINT)
            If IsNull(VntTempo) Then
                Set itmadd = lvListView.ListItems.Add(Text:="0")
            Else
                Set itmadd = lvListView.ListItems.Add(Text:=CStr(VntTempo))
            End If
            'y
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_VALY_TABLE_POINT)
            If IsNull(VntTempo) Then
                itmadd.SubItems(1) = "0"
            Else
                itmadd.SubItems(1) = CStr(VntTempo)
            End If
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
    End If
    G_TabProjets(G_IndProjetSelect).RstProjet.Close
End Sub


Private Sub lvListView_Click()
    If (lvListView.ListItems.COUNT > 0) Then
        If (lvListView.SelectedItem <> CHAINE_VIDE) Then
            chX.Text = lvListView.ListItems(lvListView.SelectedItem.Index).Text
            chY.Text = lvListView.ListItems(lvListView.SelectedItem.Index).SubItems(1)
        End If
    End If
End Sub
