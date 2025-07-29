VERSION 5.00
Begin VB.Form FrmConfCompile 
   BorderStyle     =   3  'Fixed Dialog
   Caption         =   "Confirmation compilation"
   ClientHeight    =   2415
   ClientLeft      =   45
   ClientTop       =   330
   ClientWidth     =   8175
   Icon            =   "FrmConfCompile.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   2415
   ScaleWidth      =   8175
   ShowInTaskbar   =   0   'False
   StartUpPosition =   1  'CenterOwner
   Tag             =   "5238"
   WhatsThisHelp   =   -1  'True
   Begin VB.CheckBox CheckValuesIndex 
      Caption         =   "checkValues"
      Enabled         =   0   'False
      Height          =   255
      Left            =   480
      TabIndex        =   8
      Tag             =   "5708"
      Top             =   1440
      Width           =   3135
   End
   Begin VB.CheckBox CheckDicoTxt 
      Caption         =   ".Générer le dictionnaire au format texte"
      Height          =   255
      Left            =   480
      TabIndex        =   7
      Tag             =   "5691"
      Top             =   1800
      Width           =   3135
   End
   Begin VB.CheckBox CheckCompileComplete 
      Caption         =   ".Compilation complète"
      Height          =   255
      Left            =   360
      TabIndex        =   6
      Tag             =   "5643"
      Top             =   1080
      Width           =   1935
   End
   Begin VB.TextBox chRepCompile 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   480
      TabIndex        =   0
      Top             =   480
      Width           =   6615
   End
   Begin VB.CommandButton BTCheminCompile 
      Caption         =   "..."
      Height          =   255
      Left            =   7320
      TabIndex        =   1
      Top             =   480
      Width           =   615
   End
   Begin VB.CommandButton BtValider 
      Caption         =   "valider"
      Height          =   375
      Left            =   5040
      TabIndex        =   2
      Tag             =   "5017"
      Top             =   1920
      Width           =   1335
   End
   Begin VB.CommandButton BtAnnuler 
      Caption         =   "annuler"
      Height          =   375
      Left            =   6600
      TabIndex        =   3
      Tag             =   "1060"
      Top             =   1920
      Width           =   1335
   End
   Begin VB.Label LabPatience 
      Alignment       =   1  'Right Justify
      Caption         =   "Label1"
      Height          =   255
      Left            =   2760
      TabIndex        =   5
      Tag             =   "5237"
      Top             =   1080
      Width           =   4335
   End
   Begin VB.Label Label2 
      Caption         =   ".Répertoire compilation : "
      Height          =   255
      Left            =   240
      TabIndex        =   4
      Tag             =   "5239"
      Top             =   240
      Width           =   1815
   End
End
Attribute VB_Name = "FrmConfCompile"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Private Sub BtAnnuler_Click()
    Unload Me
End Sub

Private Sub BTCheminCompile_Click()
    FrmDir.Show vbModal
    If (G_szDir <> CHAINE_VIDE) Then
        chRepCompile.Text = G_szDir
    Else
        chRepCompile.Text = G_TabProjets(G_IndProjetSelect).CheminComplet & BD
    End If
End Sub

Private Sub BtValider_Click()
    'une compil obligatoire a au moins ete lancee
    G_TabProjets(G_IndProjetSelect).bMustCompil = False
    G_TabProjets(G_IndProjetSelect).szRepCompile = chRepCompile.Text
    
    If CheckCompileComplete.value = Checked Then
        G_iCompileDico = Checked 'ne sera pas pris en compte ici car le fichier est généré intrinsequement
        G_iCompileValue = Me.CheckValuesIndex.value
    Else
        G_iCompileValue = Unchecked
        G_iCompileDico = Me.CheckDicoTxt.value
    End If
    
    FrmCompile.Show vbModal
    Unload Me
    
End Sub

Private Sub CheckCompileComplete_Click()
    'si cocher
    If CheckCompileComplete.value = Checked Then
        LabPatience.Visible = True
        G_iCompileFull = Checked
        Me.CheckValuesIndex.value = G_iCompileValue
        Me.CheckValuesIndex.Enabled = True
        G_iCompileDico = Me.CheckDicoTxt.value
        Me.CheckDicoTxt.value = Checked
        Me.CheckDicoTxt.Enabled = Not Me.CheckValuesIndex.Enabled
    Else
        LabPatience.Visible = False
        G_iCompileFull = Unchecked
        Me.CheckDicoTxt.value = G_iCompileDico
        Me.CheckDicoTxt.Enabled = True 'montre que le fichier est généré automatiquement même si c'est intrinseque
        G_iCompileValue = Me.CheckValuesIndex.value
        Me.CheckValuesIndex.value = Unchecked
        Me.CheckValuesIndex.Enabled = Not Me.CheckDicoTxt.Enabled
    End If
End Sub

Private Sub Form_Load()

    DllLoadResStrings Me
    
    'init des variables globales
    G_iCompileFull = Unchecked
    G_iCompileDico = Unchecked
    G_iCompileValue = Checked
    
    'si version ZIP (.zip)
    If (G_CheminFicZip <> CHAINE_VIDE And G_ExtFicZip = EXT_ZIP) Then
        'impossible de modifier le chemin de compilation
        Me.chRepCompile.Enabled = False
        Me.BTCheminCompile.Enabled = False
        chRepCompile.Text = G_TabProjets(G_IndProjetSelect).szRepCompile
    Else
        If (G_TabProjets(G_IndProjetSelect).szRepCompile = CHAINE_VIDE) Then
            chRepCompile.Text = G_TabProjets(G_IndProjetSelect).CheminComplet & BD
        Else
            chRepCompile.Text = G_TabProjets(G_IndProjetSelect).szRepCompile
        End If
    End If
    'si version exploitation modif impossible
    If (G_usFctDevioStudio = FCT_EXPLOITATION) Then
        Me.BtValider.Enabled = False
    End If
    LabPatience.Visible = False
    
    If G_TabProjets(G_IndProjetSelect).bMustCompil = True Then
        Me.CheckCompileComplete.value = Checked
        Me.CheckCompileComplete.Enabled = False
        Me.BtAnnuler.Enabled = False
        
        'si on doit compiler et qu'on est en exploitation,
        'on peut compiler car la fenetre est appelee automatiquement des le debut (pas de modification du projet)
        Me.BtValider.Enabled = True
    End If
    
    'modif du chemin impossible
    Me.BTCheminCompile.Enabled = False
    Me.chRepCompile.Locked = True
    
End Sub

Private Sub Form_KeyDown(KeyCode As Integer, Shift As Integer)
    Dim objHelp As CHelp
    If (KeyCode = vbKeyF1) Then
        'Créer un objet de la classe CHelp
        Set objHelp = New CHelp
        
        'Appel de la méthode show avec tous ses arguments
        '@@ BG attention mettre la propriete WhatsThisHelp de la fenetre a TRUE
        Call objHelp.Show(App.HelpFile, "W1", 81)
        
        'Destruction de l'objet
        Set objHelp = Nothing
    End If
    'si c'est la touche ECHAP on ferme la fenetre
    If (KeyCode = vbKeyEscape) Then
       Unload Me
    End If
End Sub

Private Sub Form_Unload(Cancel As Integer)
    
    If G_TabProjets(G_IndProjetSelect).bMustCompil = True Then
        Cancel = 1
    End If
    
End Sub
