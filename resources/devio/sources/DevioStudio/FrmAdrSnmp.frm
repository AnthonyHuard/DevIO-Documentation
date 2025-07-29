VERSION 5.00
Begin VB.Form FrmAdrSnmp 
   BorderStyle     =   3  'Fixed Dialog
   Caption         =   "Adresse de base snmp"
   ClientHeight    =   2205
   ClientLeft      =   45
   ClientTop       =   330
   ClientWidth     =   9045
   Icon            =   "FrmAdrSnmp.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   LockControls    =   -1  'True
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   2205
   ScaleWidth      =   9045
   ShowInTaskbar   =   0   'False
   StartUpPosition =   1  'CenterOwner
   Tag             =   "5414"
   Begin VB.Frame FrameArg 
      Caption         =   "Adresse de base snmp"
      Height          =   1125
      Left            =   397
      TabIndex        =   2
      Tag             =   "5414"
      Top             =   150
      Width           =   8250
      Begin VB.TextBox chAdr 
         Height          =   285
         Left            =   405
         TabIndex        =   3
         Top             =   465
         Width           =   7485
      End
   End
   Begin VB.CommandButton BtAnnuler 
      Caption         =   "Annuler"
      Height          =   375
      Left            =   7185
      TabIndex        =   1
      Tag             =   "5018"
      Top             =   1605
      Width           =   1455
   End
   Begin VB.CommandButton BtValider 
      Caption         =   "Valider"
      Height          =   375
      Left            =   5505
      TabIndex        =   0
      Tag             =   "5017"
      Top             =   1605
      Width           =   1455
   End
End
Attribute VB_Name = "FrmAdrSnmp"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Private Sub BtAnnuler_Click()
    Unload Me
End Sub

Private Sub BtValider_Click()
Dim Texte As String
Dim cpt As Integer
    If (chAdr.Text = CHAINE_VIDE) Then
        chAdr.Text = CHAINE_ESPACE
    End If
    'maj de la table
    Texte = "SELECT * FROM " & TABLE_OPTIONSEXP & " WHERE " _
            & COL_ID_OPTIONSEXP & "= 1"
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If cpt > 0 Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        G_TabProjets(G_IndProjetSelect).RstProjet.Edit
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRBASESNMP_OPTIONSEXP) = chAdr.Text
        G_TabProjets(G_IndProjetSelect).RstProjet.Update
    End If
    Unload Me
End Sub



Private Sub Form_KeyDown(KeyCode As Integer, Shift As Integer)
    'si c'est la touche ECHAP on ferme la fenetre
    If (KeyCode = vbKeyEscape) Then
        BtAnnuler_Click
    End If
    If (KeyCode = vbKeyReturn) Then
        'si version exploitation modif impossible
        If (G_usFctDevioStudio <> FCT_EXPLOITATION) Then
            If (BtValider.Enabled = True) Then
                BtValider_Click
            End If
        End If
    End If

End Sub

Private Sub Form_Load()
    DllLoadResStrings Me
    'init des champs
    Call RenseigneParam
    
    'si version exploitation modif impossible
    If (G_usFctDevioStudio = FCT_EXPLOITATION) Then
        Me.BtValider.Enabled = False
    End If
    
End Sub

Sub RenseigneParam()
Dim Texte As String
Dim VntTempo As Variant
Dim cpt As Integer

    'select des param pour cet indice
    Texte = "SELECT * " & " FROM " & TABLE_OPTIONSEXP _
            & " WHERE " & COL_ID_OPTIONSEXP & " = 1"
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRBASESNMP_OPTIONSEXP)
        If IsNull(VntTempo) Then
            chAdr.Text = CHAINE_VIDE
        Else
            chAdr.Text = CStr(VntTempo)
        End If
        If (chAdr.Text = CHAINE_VIDE) Or (chAdr.Text = CHAINE_ESPACE) Then
            chAdr.Text = ADR_BASE_SNMP
        End If
    End If
End Sub
