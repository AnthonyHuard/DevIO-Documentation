VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
Begin VB.Form FrmEvtFiltreFamille 
   BorderStyle     =   3  'Fixed Dialog
   Caption         =   "famille"
   ClientHeight    =   5595
   ClientLeft      =   45
   ClientTop       =   330
   ClientWidth     =   7785
   Icon            =   "FrmEvtFiltreFamille.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   LockControls    =   -1  'True
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   5595
   ScaleWidth      =   7785
   ShowInTaskbar   =   0   'False
   StartUpPosition =   1  'CenterOwner
   Tag             =   "5364"
   Begin VB.CommandButton btToutDeselect 
      Caption         =   "Tout déselectionner"
      Height          =   375
      Left            =   285
      TabIndex        =   4
      Tag             =   "5511"
      Top             =   4950
      Width           =   1755
   End
   Begin VB.CommandButton btToutSelect 
      Caption         =   "Tout selectionner"
      Height          =   375
      Left            =   2090
      TabIndex        =   3
      Tag             =   "5510"
      Top             =   4950
      Width           =   1755
   End
   Begin VB.CommandButton BtValider 
      Caption         =   "valider"
      Height          =   375
      Left            =   3895
      TabIndex        =   2
      Tag             =   "5017"
      Top             =   4950
      Width           =   1755
   End
   Begin MSComctlLib.ListView ListViewFamille 
      Height          =   4485
      Left            =   292
      TabIndex        =   1
      Top             =   255
      Width           =   7200
      _ExtentX        =   12700
      _ExtentY        =   7911
      View            =   2
      LabelEdit       =   1
      LabelWrap       =   -1  'True
      HideSelection   =   0   'False
      Checkboxes      =   -1  'True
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
      Left            =   5700
      TabIndex        =   0
      Tag             =   "5018"
      Top             =   4950
      Width           =   1755
   End
End
Attribute VB_Name = "FrmEvtFiltreFamille"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Private Sub BtAnnuler_Click()
    Unload Me
End Sub


Private Sub btToutDeselect_Click()
Dim i
    For i = 0 To 255
        ListViewFamille.ListItems(i + 1).Checked = False
    Next i
End Sub

Private Sub btToutSelect_Click()
Dim i
    For i = 0 To 255
        ListViewFamille.ListItems(i + 1).Checked = True
    Next i
End Sub

Private Sub BtValider_Click()
Dim i, Texte, cpt
    For i = 0 To 255
        'maj de la table
        Texte = "SELECT * FROM " & TABLE_EVTFAMILLE & " WHERE " _
                & COL_ID_EVTFAMILLE & "= " & i
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If cpt > 0 Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            G_TabProjets(G_IndProjetSelect).RstProjet.Edit
            
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_FLAG_EVTFAMILLE) = _
                    ListViewFamille.ListItems(i + 1).Checked
            G_TabProjets(G_IndProjetSelect).RstProjet.Update
        End If
        DoEvents
    Next i
    Call MajFamilleEvt
    Unload Me
End Sub

Private Sub Form_KeyDown(KeyCode As Integer, Shift As Integer)
    'si c'est la touche ECHAP on ferme la fenetre
    If (KeyCode = vbKeyEscape) Then
        Unload Me
    End If
End Sub

Private Sub Form_Load()
    DllLoadResStrings Me
    Call MajListeViewFamille
End Sub

Sub MajListeViewFamille()
Dim i, Texte, itmadd, cpt, VntTempo, usID, bFlag
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_EVTFAMILLE)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        For i = 1 To cpt
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_EVTFAMILLE)
            If IsNull(VntTempo) Then
                usID = 0
            Else
                usID = CInt(VntTempo)
            End If
            Texte = DllLoadResString(5364) & CHAINE_ESPACE & CStr(usID)
            Set itmadd = ListViewFamille.ListItems.Add(Text:=Texte)
            
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_FLAG_EVTFAMILLE)
            If IsNull(VntTempo) Then
                bFlag = False
            Else
                bFlag = CBool(VntTempo)
            End If
            If (bFlag) Then
                'famille démarrée
                ListViewFamille.ListItems(i).Checked = True
            Else
                'famille arrêtée
                ListViewFamille.ListItems(i).Checked = False
            End If
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
    End If
End Sub
