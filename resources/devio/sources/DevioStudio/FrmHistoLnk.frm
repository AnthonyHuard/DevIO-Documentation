VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
Begin VB.Form FrmHistoLnk 
   BorderStyle     =   3  'Fixed Dialog
   Caption         =   "Histo LNK"
   ClientHeight    =   5070
   ClientLeft      =   45
   ClientTop       =   330
   ClientWidth     =   6450
   Icon            =   "FrmHistoLnk.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   LockControls    =   -1  'True
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   5070
   ScaleWidth      =   6450
   ShowInTaskbar   =   0   'False
   StartUpPosition =   1  'CenterOwner
   Tag             =   "5471"
   Begin VB.Frame Frame1 
      Height          =   1305
      Left            =   255
      TabIndex        =   4
      Top             =   2925
      Width           =   5955
      Begin VB.CommandButton BtValider 
         Caption         =   "Valider"
         Height          =   300
         Left            =   4620
         TabIndex        =   9
         Tag             =   "1064"
         Top             =   510
         Width           =   1140
      End
      Begin VB.TextBox chAdrDonnee 
         Height          =   285
         Left            =   1800
         TabIndex        =   8
         Top             =   795
         Width           =   2565
      End
      Begin VB.TextBox chAdrBloc 
         Height          =   285
         Left            =   1785
         TabIndex        =   7
         Top             =   285
         Width           =   2565
      End
      Begin VB.Label Label2 
         Caption         =   "Adresse données"
         Height          =   285
         Left            =   270
         TabIndex        =   6
         Tag             =   "5473"
         Top             =   795
         Width           =   1515
      End
      Begin VB.Label Label1 
         Caption         =   "Adresse Bloc"
         Height          =   240
         Left            =   285
         TabIndex        =   5
         Tag             =   "5472"
         Top             =   285
         Width           =   1395
      End
   End
   Begin VB.CommandButton BtAjouter 
      Caption         =   "Ajouter"
      Height          =   375
      Left            =   210
      TabIndex        =   1
      Tag             =   "5123"
      Top             =   4470
      Width           =   1455
   End
   Begin VB.CommandButton BtRetirer 
      Caption         =   "retirer"
      Height          =   375
      Left            =   1845
      TabIndex        =   2
      Tag             =   "5124"
      Top             =   4470
      Width           =   1455
   End
   Begin VB.CommandButton BtFermer 
      Caption         =   "Fermer"
      Height          =   375
      Left            =   4755
      TabIndex        =   3
      Tag             =   "5128"
      Top             =   4470
      Width           =   1455
   End
   Begin MSComctlLib.ListView lvLnk 
      CausesValidation=   0   'False
      Height          =   2505
      Left            =   225
      TabIndex        =   0
      Top             =   240
      Width           =   5970
      _ExtentX        =   10530
      _ExtentY        =   4419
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
End
Attribute VB_Name = "FrmHistoLnk"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Private Sub BtAjouter_Click()
Dim usID As Long
Dim lIDBloc As Long
Dim z, cpt, i, Texte, VntTempo

    BtRetirer.Enabled = False
    BtAjouter.Enabled = False

    G_szDonneesSel = CHAINE_VIDE
    
    G_usModeListeEntite = MODE_LISTE_LNK_HISTO
    
    G_szFiltreSup = " AND (" & COL_IDEQ_DONNEES & " = " & _
                G_TabProjets(G_IndProjetSelect).lIDEq & ")"
    
    G_TabProjets(G_IndProjetSelect).szNomEqSelectListeEntite = RenseigneNomEq(G_TabProjets(G_IndProjetSelect).lIDEq)
    
    'exclusion des var interne a l'equipement
    G_szFiltreSup = G_szFiltreSup & ET & InternalVariableExclusion
    
    FrmListeEntite.lvListView.MultiSelect = True
        
    ReDim G_TabProjets(G_IndProjetSelect).TabIDType(G_CptLnkHisto)
    G_TabProjets(G_IndProjetSelect).usCptIDListe = G_CptLnkHisto
    For i = 0 To G_CptLnkHisto - 1
        If (G_TableLnkHisto(i).szMnemo <> CHAINE_VIDE) Then
            G_TabProjets(G_IndProjetSelect).TabIDType(i).lID = G_TableLnkHisto(i).lDonnee
            G_TabProjets(G_IndProjetSelect).TabIDType(i).usType = G_TableLnkHisto(i).usType
        End If
    Next i
    FrmListeEntite.Show vbModal
    G_szFiltreSup = CHAINE_VIDE
    G_TabProjets(G_IndProjetSelect).usCptIDListe = 0
    G_szFiltreSup = CHAINE_VIDE
    
    For z = 0 To G_CptTabDonneesSel - 1
        G_szDonneesSel = G_szTabDonneesSel(z)
        If (G_szDonneesSel <> CHAINE_VIDE) Then
            G_CptLnkHisto = G_CptLnkHisto + 1
            ReDim Preserve G_TableLnkHisto(G_CptLnkHisto)
            'maj de la table
            'suivant le type d'entite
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
                       G_TableLnkHisto(G_CptLnkHisto - 1).lDonnee = 0
                    Else
                        G_TableLnkHisto(G_CptLnkHisto - 1).lDonnee = CLng(VntTempo)
                    End If
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_DONNEES)
                    If IsNull(VntTempo) Then
                       G_TableLnkHisto(G_CptLnkHisto - 1).usType = 0
                    Else
                        G_TableLnkHisto(G_CptLnkHisto - 1).usType = CInt(VntTempo)
                    End If
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_DONNEES)
                    If IsNull(VntTempo) Then
                       G_TableLnkHisto(G_CptLnkHisto - 1).szAdrDonnee = CHAINE_VIDE
                    Else
                        G_TableLnkHisto(G_CptLnkHisto - 1).szAdrDonnee = CStr(VntTempo)
                    End If
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDBLOC_DONNEES)
                    If IsNull(VntTempo) Then
                       lIDBloc = 0
                    Else
                        lIDBloc = CLng(VntTempo)
                    End If
                    G_TableLnkHisto(G_CptLnkHisto - 1).szMnemo = G_szDonneesSel
                End If
                Texte = "SELECT * FROM " & TABLE_BLOCS _
                        & " WHERE " & COL_ID_BLOCS & " = " & lIDBloc
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_BLOCS)
                    If IsNull(VntTempo) Then
                       G_TableLnkHisto(G_CptLnkHisto - 1).szAdrBloc = CHAINE_VIDE
                    Else
                        G_TableLnkHisto(G_CptLnkHisto - 1).szAdrBloc = CStr(VntTempo)
                    End If
                End If
            End Select
        End If
    Next z
    'maj de la liste
    Call MajListeLnk
    
    BtRetirer.Enabled = True
    BtAjouter.Enabled = True
    
End Sub

Private Sub BtRetirer_Click()
Dim i
    'securite
    If (lvLnk.ListItems.COUNT > 0) Then
        If (lvLnk.SelectedItem <> CHAINE_VIDE) Then
            For i = 0 To G_CptLnkHisto
                If (lvLnk.SelectedItem = G_TableLnkHisto(i).szMnemo) Then
                    G_TableLnkHisto(i).szMnemo = CHAINE_VIDE
                    G_TableLnkHisto(i).lDonnee = 0
                    Exit For
                End If
            Next i
            'Maj de la liste
            Call MajListeLnk
        End If
    End If
End Sub

Private Sub BtFermer_Click()
    Unload Me
End Sub

Private Sub BtValider_Click()
Dim i
Dim bErreur As Boolean
Dim msg, style, reponse, titre

    'securite
    bErreur = False
    If (lvLnk.ListItems.COUNT > 0) Then
        If (lvLnk.SelectedItem <> CHAINE_VIDE) Then
            For i = 0 To G_CptLnkHisto
                If (lvLnk.SelectedItem = G_TableLnkHisto(i).szMnemo) Then
                    G_TableLnkHisto(i).szAdrBloc = chAdrBloc.Text
                    If (chAdrDonnee.Text <> CHAINE_VIDE) Then
                        G_TableLnkHisto(i).szAdrDonnee = chAdrDonnee.Text
                    Else
                        bErreur = True
                        msg = DllLoadResString(CLng(5482))
                        titre = DllLoadResString(CLng(5001))
                        style = vbOKOnly + vbCritical
                        reponse = MsgBox(msg, style, titre)
                        chAdrDonnee.SetFocus
                    End If
                    Exit For
                End If
            Next i
            If (bErreur = False) Then
                'Maj de la liste
                Call MajListeLnk
            End If
        End If
    End If
End Sub

Private Sub Form_KeyDown(KeyCode As Integer, Shift As Integer)
Dim Ctl As Control
    'si c'est la touche ECHAP on ferme la fenetre
    If (KeyCode = vbKeyEscape) Then
        Unload Me
    End If
End Sub


Private Sub Form_Load()
Dim imgX As ListImage

    DllLoadResStrings Me
    
    'association de l'icone avec celui de l'arbre
    Set imgX = imIcones.Item(10)
    
    BtAjouter.Enabled = True
    BtRetirer.Enabled = False
    Call InitListeLnk
    Call MajListeLnk
    'si version exploitation modif impossible
    If (G_usFctDevioStudio = FCT_EXPLOITATION) Then
        Me.BtAjouter.Enabled = False
        Me.BtRetirer.Enabled = False
        Me.BtValider.Enabled = False
    End If
    
End Sub

Private Sub lvLnk_Click()
Dim IndListe, itmadd, i

    'securite
    If (lvLnk.ListItems.COUNT > 0) Then
        If (lvLnk.SelectedItem <> CHAINE_VIDE) Then
            BtRetirer.Enabled = True
        Else
            BtRetirer.Enabled = False
        End If
        'recupere l'indice de la ligne select dans tableau
        For i = 1 To lvLnk.ListItems.COUNT
            If (lvLnk.SelectedItem = _
                lvLnk.ListItems.Item(i)) Then
                IndListe = i
                Exit For
            End If
        Next i
        
        Set itmadd = lvLnk.ListItems.Item(IndListe)
        chAdrBloc.Text = itmadd.SubItems(1)
        chAdrDonnee.Text = itmadd.SubItems(2)
        
    End If
End Sub

Sub InitListeLnk()
Dim clmAdd
    'clear des entetes de colonnes
    lvLnk.ColumnHeaders.Clear
    'Add les entetes de colonnes
    'Mnemo
    Set clmAdd = lvLnk.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5006)))
    'adresse bloc
    Set clmAdd = lvLnk.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5472)))
    'adresse donnees
    Set clmAdd = lvLnk.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5473)))
    
    'Set the view property of the Listview control to Report view
    lvLnk.View = lvwReport
    
End Sub

Sub MajListeLnk()
Dim szMnemo As String
Dim i, Texte, cpt, itmadd, VntTempo
    
    'clear des entetes de colonnes
    lvLnk.ListItems.Clear
    
    For i = 0 To G_CptLnkHisto - 1
        If (G_TableLnkHisto(i).lDonnee <> 0) Then
            'il faut recuperer le mnemo et le type de la donnee
            Texte = "SELECT * " & " FROM " & TABLE_DONNEES _
                    & " WHERE " & COL_ID_DONNEES & " = " & G_TableLnkHisto(i).lDonnee
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            If (cpt > 0) Then
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_DONNEES)
                If IsNull(VntTempo) Then
                    G_TableLnkHisto(i).szMnemo = CHAINE_VIDE
                Else
                    G_TableLnkHisto(i).szMnemo = CStr(VntTempo)
                End If
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_DONNEES)
                If IsNull(VntTempo) Then
                    G_TableLnkHisto(i).usType = 0
                Else
                    G_TableLnkHisto(i).usType = CInt(VntTempo)
                End If
            End If
            
            Set itmadd = lvLnk.ListItems.Add(Text:=CStr(G_TableLnkHisto(i).szMnemo))
            itmadd.SubItems(1) = CStr(G_TableLnkHisto(i).szAdrBloc)
            itmadd.SubItems(2) = CStr(G_TableLnkHisto(i).szAdrDonnee)
            If (i = 0) Then
                chAdrBloc.Text = CStr(G_TableLnkHisto(i).szAdrBloc)
                chAdrDonnee.Text = CStr(G_TableLnkHisto(i).szAdrDonnee)
            End If
        End If
    Next i
End Sub

Private Sub lvLnk_ItemClick(ByVal Item As MSComctlLib.ListItem)
Dim IndListe, itmadd, i

    'securite
    If (lvLnk.ListItems.COUNT > 0) Then
        If (lvLnk.SelectedItem <> CHAINE_VIDE) Then
            BtRetirer.Enabled = True
        Else
            BtRetirer.Enabled = False
        End If
        'recupere l'indice de la ligne select dans tableau
        For i = 1 To lvLnk.ListItems.COUNT
            If (lvLnk.SelectedItem = _
                lvLnk.ListItems.Item(i)) Then
                IndListe = i
                Exit For
            End If
        Next i
        
        Set itmadd = lvLnk.ListItems.Item(IndListe)
        chAdrBloc.Text = itmadd.SubItems(1)
        chAdrDonnee.Text = itmadd.SubItems(2)
    End If
End Sub

