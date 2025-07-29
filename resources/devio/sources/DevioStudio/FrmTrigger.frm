VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
Begin VB.Form FrmTrigger 
   BorderStyle     =   3  'Fixed Dialog
   Caption         =   "Trigger"
   ClientHeight    =   5145
   ClientLeft      =   45
   ClientTop       =   330
   ClientWidth     =   5415
   Icon            =   "FrmTrigger.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   LockControls    =   -1  'True
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   5145
   ScaleWidth      =   5415
   ShowInTaskbar   =   0   'False
   StartUpPosition =   1  'CenterOwner
   Tag             =   "5269"
   Begin VB.CommandButton BtAjouter 
      Caption         =   "Ajouter"
      Height          =   375
      Left            =   300
      TabIndex        =   1
      Tag             =   "5123"
      Top             =   4335
      Width           =   1455
   End
   Begin VB.CommandButton BtRetirer 
      Caption         =   "retirer"
      Height          =   375
      Left            =   1965
      TabIndex        =   2
      Tag             =   "5124"
      Top             =   4350
      Width           =   1455
   End
   Begin VB.CommandButton BtFermer 
      Caption         =   "Fermer"
      Height          =   375
      Left            =   3630
      TabIndex        =   3
      Tag             =   "5128"
      Top             =   4350
      Width           =   1455
   End
   Begin MSComctlLib.ListView lvTrigger 
      CausesValidation=   0   'False
      Height          =   3765
      Left            =   315
      TabIndex        =   0
      Top             =   285
      Width           =   4770
      _ExtentX        =   8414
      _ExtentY        =   6641
      LabelEdit       =   1
      MultiSelect     =   -1  'True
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
Attribute VB_Name = "FrmTrigger"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Private Sub BtAjouter_Click()
Dim usID As Long
Dim i As Long
Dim z As Long
Dim Texte As String
Dim cpt As Long
Dim VntTempo As Variant

    BtRetirer.Enabled = False
    BtAjouter.Enabled = False

    G_szDonneesSel = CHAINE_VIDE
    G_szFiltreSup = " AND " & COL_TYPE_DONNEES & " = " & DEVIO_DATA_BOOL
        
    ReDim G_TabProjets(G_IndProjetSelect).TabIDType(G_CptTrigger)
    G_TabProjets(G_IndProjetSelect).usCptIDListe = G_CptTrigger
    For i = 0 To G_CptTrigger - 1
        If (G_TableTrigger(i).szMnemo <> CHAINE_VIDE) Then
            G_TabProjets(G_IndProjetSelect).TabIDType(i).lID = G_TableTrigger(i).usIdType
            G_TabProjets(G_IndProjetSelect).TabIDType(i).usType = G_TableTrigger(i).usType
        End If
    Next i
    G_usModeListeEntite = MODE_LISTE_TRIGGER_SOURCE
    G_szDonneesSel = CHAINE_VIDE
    G_szTypeEntite = CHAINE_VIDE
    FrmListeEntite.lvListView.MultiSelect = True
    FrmListeEntite.Show vbModal
    G_szFiltreSup = CHAINE_VIDE
    G_TabProjets(G_IndProjetSelect).usCptIDListe = 0
    G_szFiltreSup = CHAINE_VIDE
    
    For z = 0 To G_CptTabDonneesSel - 1
        G_szDonneesSel = G_szTabDonneesSel(z)
    
        If (G_szDonneesSel <> CHAINE_VIDE) Then
            ReDim Preserve G_TableTrigger(G_CptTrigger + 1)
        
            Select Case G_szTypeEntite
            Case DONNEES
                'recuperer l'id de la donnees select
                Texte = "SELECT * FROM " & TABLE_DONNEES _
                        & " WHERE " & COL_MNEMO_DONNEES & " = '" & G_szDonneesSel & "'" _
                        & " AND " & COL_IDEQ_DONNEES & " =" & G_lIDEqListeEntite
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_DONNEES)
                    If IsNull(VntTempo) Then
                       G_TableTrigger(G_CptTrigger).usIdType = 0
                    Else
                        G_TableTrigger(G_CptTrigger).usIdType = CLng(VntTempo)
                    End If
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_DONNEES)
                    If IsNull(VntTempo) Then
                       G_TableTrigger(G_CptTrigger).usType = 0
                    Else
                        G_TableTrigger(G_CptTrigger).usType = CInt(VntTempo)
                    End If
                    G_TableTrigger(G_CptTrigger).szMnemo = G_szDonneesSel
                    G_TableTrigger(G_CptTrigger).szType = DONNEES
                    G_TableTrigger(G_CptTrigger).szNomEq = RenseigneNomEq(G_lIDEqListeEntite)
                End If
                
            Case VAR_LOG
                'recuperer l'id de la var log select.
                Texte = "SELECT " & COL_ID_VARLOG & " FROM " & TABLE_VARLOG _
                        & " WHERE " & COL_MNEMO_VARLOG & " = '" & G_szDonneesSel & "'" _
                        & " AND " & COL_IDEQ_VARLOG & " = " & G_lIDEqListeEntite
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_VARLOG)
                    If IsNull(VntTempo) Then
                       G_TableTrigger(G_CptTrigger).usIdType = 0
                    Else
                        G_TableTrigger(G_CptTrigger).usIdType = CLng(VntTempo)
                    End If
                    G_TableTrigger(G_CptTrigger).usType = DEVIO_DATA_LOGICAL
                    G_TableTrigger(G_CptTrigger).szMnemo = G_szDonneesSel
                    G_TableTrigger(G_CptTrigger).szType = VAR_LOG
                    G_TableTrigger(G_CptTrigger).szNomEq = CHAINE_VIDE
                    
                End If
            
            Case VAR_ALARM
                'recuperer l'id de la var alarm select.
                Texte = "SELECT " & COL_ID_VARALARM & " FROM " & TABLE_VARALARM _
                        & " WHERE " & COL_MNEMO_VARALARM & " = '" & G_szDonneesSel & "'" _
                        & " AND " & COL_IDEQ_VARALARM & " = " & G_lIDEqListeEntite
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_VARALARM)
                    If IsNull(VntTempo) Then
                       G_TableTrigger(G_CptTrigger).usIdType = 0
                    Else
                        G_TableTrigger(G_CptTrigger).usIdType = CLng(VntTempo)
                    End If
                    G_TableTrigger(G_CptTrigger).usType = DEVIO_DATA_ALARM
                    G_TableTrigger(G_CptTrigger).szMnemo = G_szDonneesSel
                    G_TableTrigger(G_CptTrigger).szType = VAR_ALARM
                    G_TableTrigger(G_CptTrigger).szNomEq = CHAINE_VIDE
                    
                End If
            
            End Select
        
            G_CptTrigger = G_CptTrigger + 1
            
            'maj de la list desti
            Call MajListeTrigger
        End If
    Next z
    
    BtRetirer.Enabled = True
    BtAjouter.Enabled = True

End Sub

Private Sub BtRetirer_Click()
Dim itmadd
Dim z As Long
Dim i As Long

    'securite
    If (lvTrigger.ListItems.COUNT > 0) Then
        For z = 1 To lvTrigger.ListItems.COUNT
            If lvTrigger.ListItems.Item(z).Selected Then
                Set itmadd = lvTrigger.ListItems.Item(z)
                For i = 0 To G_CptTrigger
                    If (lvTrigger.ListItems.Item(z) = G_TableTrigger(i).szMnemo) And _
                        (itmadd.SubItems(1) = G_TableTrigger(i).szNomEq) Then
                        G_TableTrigger(i).szMnemo = CHAINE_VIDE
                        G_TableTrigger(i).szNomEq = CHAINE_VIDE
                        Exit For
                    End If
                Next i
            End If
        Next z
        'Maj de la liste
        Call MajListeTrigger
    End If
End Sub

Private Sub BtFermer_Click()
    Unload Me
End Sub

Private Sub Form_KeyDown(KeyCode As Integer, Shift As Integer)
Dim Ctl As Control
    'si c'est la touche ECHAP on ferme la fenetre
    If (KeyCode = vbKeyEscape) Then
        Unload Me
    End If
End Sub


Private Sub Form_Load()
    DllLoadResStrings Me
    BtAjouter.Enabled = True
    BtRetirer.Enabled = False
    Call MajListeTrigger
    'si version exploitation modif impossible
    If (G_usFctDevioStudio = FCT_EXPLOITATION) Then
        Me.BtAjouter.Enabled = False
        Me.BtRetirer.Enabled = False
    End If
    
End Sub

Private Sub lvTrigger_Click()
    'securite
    If (lvTrigger.ListItems.COUNT > 0) Then
        If (lvTrigger.SelectedItem <> CHAINE_VIDE) Then
            BtRetirer.Enabled = True
        Else
            BtRetirer.Enabled = False
        End If
    End If
End Sub

Private Sub lvTrigger_ItemClick(ByVal Item As MSComctlLib.ListItem)
    'securite
    If (lvTrigger.ListItems.COUNT > 0) Then
        If (lvTrigger.SelectedItem <> CHAINE_VIDE) Then
            BtRetirer.Enabled = True
        Else
            BtRetirer.Enabled = False
        End If
    End If
End Sub

Sub MajListeTrigger()
Dim clmAdd
Dim itmadd
Dim i As Long
    
    'renseigne la liste source
    'clear des entetes de colonnes
    lvTrigger.ColumnHeaders.Clear
    'Add les entetes de colonnes
    'Mnemo
    Set clmAdd = lvTrigger.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5006)))
    'equipement
    Set clmAdd = lvTrigger.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5072)))
    'type
    Set clmAdd = lvTrigger.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5010)))
    
    'Set the view property of the Listview control to Report view
    lvTrigger.View = lvwReport
    
    'clear des entetes de colonnes
    lvTrigger.ListItems.Clear
    
    For i = 0 To G_CptTrigger - 1
        If (G_TableTrigger(i).szMnemo <> CHAINE_VIDE) Then
            Set itmadd = lvTrigger.ListItems.Add(Text:=CStr(G_TableTrigger(i).szMnemo))
            itmadd.SubItems(1) = CStr(G_TableTrigger(i).szNomEq)
            itmadd.SubItems(2) = CStr(G_TableTrigger(i).szType)
        End If
    Next i
End Sub

