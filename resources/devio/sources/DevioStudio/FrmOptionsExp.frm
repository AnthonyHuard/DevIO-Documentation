VERSION 5.00
Begin VB.Form FrmOptionsExp 
   BorderStyle     =   3  'Fixed Dialog
   Caption         =   "options"
   ClientHeight    =   4845
   ClientLeft      =   45
   ClientTop       =   330
   ClientWidth     =   9045
   Icon            =   "FrmOptionsExp.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   LockControls    =   -1  'True
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   4845
   ScaleWidth      =   9045
   ShowInTaskbar   =   0   'False
   StartUpPosition =   1  'CenterOwner
   Tag             =   "1061"
   Begin VB.Frame FrameNomServeur 
      Caption         =   "Nom du serveur"
      Height          =   1125
      Left            =   360
      TabIndex        =   9
      Tag             =   "5466"
      Top             =   2880
      Width           =   8265
      Begin VB.TextBox chNomServeur 
         Height          =   285
         Left            =   405
         MaxLength       =   7
         TabIndex        =   10
         Top             =   465
         Width           =   7485
      End
   End
   Begin VB.Frame FrameDem 
      Caption         =   "type init"
      Height          =   1215
      Left            =   397
      TabIndex        =   3
      Tag             =   "5401"
      Top             =   1470
      Width           =   8250
      Begin VB.OptionButton OptionConf 
         Caption         =   "Configuration"
         Height          =   390
         Left            =   6465
         TabIndex        =   8
         Top             =   450
         Width           =   1500
      End
      Begin VB.OptionButton OptionAFroid 
         Caption         =   "A Froid"
         Height          =   390
         Left            =   4455
         TabIndex        =   6
         Tag             =   "5025"
         Top             =   465
         Width           =   1500
      End
      Begin VB.OptionButton OptionAChaud 
         Caption         =   "A chaud"
         Height          =   390
         Left            =   2430
         TabIndex        =   5
         Tag             =   "5024"
         Top             =   450
         Width           =   1500
      End
      Begin VB.OptionButton OptionDefaut 
         Caption         =   "Défaut"
         Height          =   390
         Left            =   420
         TabIndex        =   4
         Tag             =   "5402"
         Top             =   420
         Width           =   1500
      End
   End
   Begin VB.Frame FrameArg 
      Caption         =   "Arguments"
      Height          =   1125
      Left            =   397
      TabIndex        =   2
      Tag             =   "5040"
      Top             =   150
      Width           =   8250
      Begin VB.TextBox chArg 
         Height          =   285
         Left            =   405
         MaxLength       =   255
         TabIndex        =   7
         Top             =   465
         Width           =   7485
      End
   End
   Begin VB.CommandButton BtAnnuler 
      Caption         =   "Annuler"
      Height          =   375
      Left            =   7170
      TabIndex        =   1
      Tag             =   "5018"
      Top             =   4275
      Width           =   1455
   End
   Begin VB.CommandButton BtValider 
      Caption         =   "Valider"
      Height          =   375
      Left            =   5490
      TabIndex        =   0
      Tag             =   "5017"
      Top             =   4275
      Width           =   1455
   End
End
Attribute VB_Name = "FrmOptionsExp"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit
Dim M_usInit As Integer

Private Sub BtAnnuler_Click()
    Unload Me
End Sub

Private Sub BtValider_Click()
Dim Texte As String
Dim cpt As Integer
    If (chArg.Text = CHAINE_VIDE) Then
        chArg.Text = CHAINE_ESPACE
    End If
    If (chNomServeur.Text = CHAINE_VIDE) Then
        chNomServeur.Text = CHAINE_ESPACE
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
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARG_OPTIONSEXP) = chArg.Text
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_INIT_OPTIONSEXP) = M_usInit
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_NOMSERVEUR_OPTIONSEXP) = chNomServeur.Text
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
        BtValider_Click
    End If

End Sub

Private Sub Form_Load()
    DllLoadResStrings Me
    'init des champs
    Call RenseigneParam
    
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
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_INIT_OPTIONSEXP)
        If IsNull(VntTempo) Then
            M_usInit = 0
        Else
            M_usInit = CInt(VntTempo)
        End If
        Select Case M_usInit
            Case DEVIO_START_COLD
                OptionAFroid.Value = True
            Case DEVIO_START_HOT
                OptionAChaud.Value = True
            Case DEVIO_START_DEFAULT
                OptionDefaut.Value = True
            Case DEVIO_START_CONFIGURATION
                OptionConf.Value = True
        End Select
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARG_OPTIONSEXP)
        If IsNull(VntTempo) Then
            chArg.Text = CHAINE_VIDE
        Else
            chArg.Text = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_NOMSERVEUR_OPTIONSEXP)
        If IsNull(VntTempo) Then
            chNomServeur.Text = CHAINE_VIDE
        Else
            chNomServeur.Text = CStr(VntTempo)
        End If
    End If
End Sub


Private Sub OptionAChaud_Click()
    M_usInit = DEVIO_START_HOT
End Sub

Private Sub OptionAFroid_Click()
    M_usInit = DEVIO_START_COLD
End Sub

Private Sub OptionConf_Click()
    M_usInit = DEVIO_START_CONFIGURATION
End Sub

Private Sub OptionDefaut_Click()
    M_usInit = DEVIO_START_DEFAULT
End Sub

