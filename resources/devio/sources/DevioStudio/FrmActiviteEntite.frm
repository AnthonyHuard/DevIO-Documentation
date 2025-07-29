VERSION 5.00
Begin VB.Form FrmActiviteEntite 
   BorderStyle     =   3  'Fixed Dialog
   Caption         =   "Activité entité"
   ClientHeight    =   1440
   ClientLeft      =   45
   ClientTop       =   330
   ClientWidth     =   6540
   Icon            =   "FrmActiviteEntite.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   LockControls    =   -1  'True
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   1440
   ScaleWidth      =   6540
   ShowInTaskbar   =   0   'False
   StartUpPosition =   1  'CenterOwner
   Tag             =   "5403"
   Begin VB.CommandButton BtPause 
      Caption         =   "Pause"
      Height          =   375
      Left            =   1395
      TabIndex        =   5
      Tag             =   "5382"
      Top             =   795
      Width           =   1455
   End
   Begin VB.CommandButton BtChoixEntite 
      Caption         =   "..."
      Height          =   285
      Left            =   5715
      TabIndex        =   1
      Top             =   270
      Width           =   540
   End
   Begin VB.TextBox chEntite 
      Enabled         =   0   'False
      Height          =   300
      Left            =   2040
      TabIndex        =   0
      Top             =   270
      Width           =   3585
   End
   Begin VB.CommandButton BtFermer 
      Caption         =   "Fermer"
      Height          =   375
      Left            =   4800
      TabIndex        =   3
      Tag             =   "5128"
      Top             =   795
      Width           =   1455
   End
   Begin VB.CommandButton BtReprise 
      Caption         =   "Reprise"
      Height          =   375
      Left            =   3090
      TabIndex        =   2
      Tag             =   "5404"
      Top             =   795
      Width           =   1455
   End
   Begin VB.Label Label2 
      Caption         =   "Entité select."
      Height          =   300
      Left            =   180
      TabIndex        =   4
      Tag             =   "5201"
      Top             =   270
      Width           =   1830
   End
End
Attribute VB_Name = "FrmActiviteEntite"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Dim M_AbaqueObjet As Long

Private Sub BtChoixEntite_Click()
Dim Retour As Integer
Dim stActiviteEntite As DEVIOEXPACTIVITENTITE

    G_usModeListeEntite = MODE_LISTE_ENTITE
    G_szFiltreSup = CHAINE_VIDE
    G_szDonneesSel = CHAINE_VIDE
    G_TabProjets(G_IndProjetSelect).usCptIDListe = 0
    FrmListeEntite.lvListView.MultiSelect = False
    FrmListeEntite.Show vbModal
    If (G_szDonneesSel <> CHAINE_VIDE) Then
        chEntite.Text = G_szDonneesSel
        stActiviteEntite.pszMnemo = G_szDonneesSel
        Retour = DevIOEXPVBGetEtatActivite(stActiviteEntite)
        If (Retour = DEVIO_RETOUR_OK) Then
            'pas inhibe
            BtPause.Enabled = True
            BtReprise.Enabled = False
        Else
            'inhibe
            BtPause.Enabled = False
            BtReprise.Enabled = True
        End If
    End If
    
End Sub

Private Sub BtFermer_Click()
    Unload Me
End Sub

Private Sub BtPause_Click()
Dim Retour As Integer
Dim stActiviteEntite As DEVIOEXPACTIVITENTITE
    
    stActiviteEntite.iEtatActivite = 1
    stActiviteEntite.pszMnemo = chEntite.Text
    Retour = DevIOEXPVBSetEtatActivite(stActiviteEntite)
    If (Retour = DEVIO_RETOUR_OK) Then
        'inhibe
        BtPause.Enabled = False
        BtReprise.Enabled = True
    End If
End Sub

Private Sub BtReprise_Click()
Dim Retour As Integer
Dim stActiviteEntite As DEVIOEXPACTIVITENTITE
    
    stActiviteEntite.iEtatActivite = 0
    stActiviteEntite.pszMnemo = chEntite.Text
    Retour = DevIOEXPVBSetEtatActivite(stActiviteEntite)
    If (Retour = DEVIO_RETOUR_OK) Then
        'plus inhibe
        BtPause.Enabled = True
        BtReprise.Enabled = False
    End If

End Sub

Private Sub Form_KeyDown(KeyCode As Integer, Shift As Integer)
    'si c'est la touche ECHAP on ferme la fenetre
    If (KeyCode = vbKeyEscape) Then
        Unload Me
    End If

End Sub

Private Sub Form_Load()
Dim imgX As ListImage

    DllLoadResStrings Me
    BtReprise.Enabled = False
    BtPause.Enabled = False
End Sub

