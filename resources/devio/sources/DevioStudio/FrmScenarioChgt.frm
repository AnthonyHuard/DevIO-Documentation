VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
Begin VB.Form FrmScenarioChgt 
   BorderStyle     =   3  'Fixed Dialog
   Caption         =   "chgt scénario"
   ClientHeight    =   4365
   ClientLeft      =   45
   ClientTop       =   330
   ClientWidth     =   7575
   Icon            =   "FrmScenarioChgt.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   LockControls    =   -1  'True
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   4365
   ScaleWidth      =   7575
   ShowInTaskbar   =   0   'False
   StartUpPosition =   1  'CenterOwner
   Tag             =   "5346"
   Begin MSComctlLib.ListView ListViewScenario 
      Height          =   3105
      Left            =   255
      TabIndex        =   3
      Top             =   255
      Width           =   7020
      _ExtentX        =   12383
      _ExtentY        =   5477
      LabelEdit       =   1
      LabelWrap       =   -1  'True
      HideSelection   =   0   'False
      FullRowSelect   =   -1  'True
      _Version        =   393217
      ForeColor       =   -2147483640
      BackColor       =   -2147483643
      BorderStyle     =   1
      Appearance      =   1
      NumItems        =   0
   End
   Begin VB.CommandButton BtSupp 
      Caption         =   "Supprimer"
      Height          =   375
      Left            =   1365
      TabIndex        =   2
      Tag             =   "5037"
      Top             =   3675
      Width           =   1455
   End
   Begin VB.CommandButton BtAnnuler 
      Caption         =   "Annuler"
      Height          =   375
      Left            =   4830
      TabIndex        =   1
      Tag             =   "5018"
      Top             =   3675
      Width           =   1455
   End
   Begin VB.CommandButton BtValider 
      Caption         =   "Valider"
      Height          =   375
      Left            =   3090
      TabIndex        =   0
      Tag             =   "5017"
      Top             =   3675
      Width           =   1455
   End
End
Attribute VB_Name = "FrmScenarioChgt"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Private Sub BtAnnuler_Click()
    Unload Me
End Sub

Private Sub BtSupp_Click()
Dim Texte  As String
Dim msg, titre, style, reponse

    'securite
    If (ListViewScenario.ListItems.COUNT > 0) Then
        'message de confirmation de suppression
        msg = DllLoadResString(CLng(5363)) & ListViewScenario.SelectedItem
        titre = DllLoadResString(CLng(5037))
        style = vbYesNo + vbQuestion
        reponse = MsgBox(msg, style, titre)
        'si on valide, reponse=oui
        If reponse = vbYes Then
            'detruire la table select.
            Texte = "DROP TABLE " & ListViewScenario.SelectedItem
            G_TabProjets(G_IndProjetSelect).DbProjet.Execute (Texte)
            'supprimer le scenarion dans la table liste.
            Texte = "DELETE * FROM " & TABLE_LISTESCENARIO & " WHERE " _
                    & COL_MNEMO_LISTESCENARIO & "='" & ListViewScenario.SelectedItem & "'"
            G_TabProjets(G_IndProjetSelect).DbProjet.Execute (Texte)
            
            InitListeScénario
            MajListeScenario
        End If
    End If
    
End Sub

Private Sub BtValider_Click()
Dim i As Integer
    'securite
    If (ListViewScenario.ListItems.COUNT > 0) Then
        G_szScenarioSelect = ListViewScenario.SelectedItem
        
        'recuperer la desc de l'elt select.
        For i = 1 To ListViewScenario.ListItems.COUNT
            If (ListViewScenario.SelectedItem = ListViewScenario.ListItems.Item(i).Text) Then
                G_szDescScenarioSelect = ListViewScenario.ListItems.Item(i).SubItems(1)
                Exit For
            End If
        Next i
        
        Unload Me
    End If
End Sub

Private Sub Form_KeyDown(KeyCode As Integer, Shift As Integer)
    'si c'est la touche ECHAP on ferme la fenetre
    If (KeyCode = vbKeyEscape) Then
        Unload Me
    End If
    If (KeyCode = vbKeyReturn) Then
        BtValider_Click
    End If

End Sub

Private Sub Form_Load()
    DllLoadResStrings Me
    InitListeScénario
    MajListeScenario
End Sub

Sub InitListeScénario()
Dim clmAdd
    'clear des entetes de colonnes
    ListViewScenario.ColumnHeaders.Clear
    'Add les entetes de colonnes
    'Mnemo
    Set clmAdd = ListViewScenario.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5006)))
    'Description
    Set clmAdd = ListViewScenario.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5007)))
    clmAdd.Width = 3000
    'date
    Set clmAdd = ListViewScenario.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5362)))
    clmAdd.Width = 3000
    
    'List view style rapport
    ListViewScenario.View = lvwReport
    
    'clear des colonnes
    ListViewScenario.ListItems.Clear
End Sub

Sub MajListeScenario()
Dim cpt, i As Integer
Dim VntTempo  As Variant
Dim Texte  As String
Dim itmadd


    'ouvrir la table scenario
    Texte = "SELECT * FROM " & TABLE_LISTESCENARIO & " WHERE " _
        & COL_MNEMO_LISTESCENARIO & "<>'" & G_szSaveScenarioSelect & "'"
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        For i = 1 To cpt
            'Mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_LISTESCENARIO)
            If IsNull(VntTempo) Then
                Set itmadd = ListViewScenario.ListItems.Add(Text:=CHAINE_VIDE)
            Else
                Set itmadd = ListViewScenario.ListItems.Add(Text:=CStr(VntTempo))
            End If
            'description
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESC_LISTESCENARIO)
            If IsNull(VntTempo) Then
                itmadd.SubItems(1) = CHAINE_VIDE
            Else
                itmadd.SubItems(1) = CStr(VntTempo)
            End If
            'date
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DATEENREG_LISTESCENARIO)
            If IsNull(VntTempo) Then
                itmadd.SubItems(2) = CHAINE_VIDE
            Else
                itmadd.SubItems(2) = CStr(VntTempo)
            End If
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
    End If
End Sub
