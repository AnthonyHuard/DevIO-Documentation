VERSION 5.00
Begin VB.Form FrmDir 
   BorderStyle     =   3  'Fixed Dialog
   Caption         =   "Dir"
   ClientHeight    =   4080
   ClientLeft      =   45
   ClientTop       =   330
   ClientWidth     =   3915
   Icon            =   "FrmDir.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   LockControls    =   -1  'True
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   4080
   ScaleWidth      =   3915
   ShowInTaskbar   =   0   'False
   StartUpPosition =   1  'CenterOwner
   Tag             =   "5122"
   Begin VB.CommandButton BtAnnuler 
      Caption         =   "Annuler"
      Height          =   375
      Left            =   2160
      TabIndex        =   3
      Tag             =   "5018"
      Top             =   3480
      Width           =   1455
   End
   Begin VB.CommandButton BtValider 
      Caption         =   "Valider"
      Height          =   375
      Left            =   240
      TabIndex        =   2
      Tag             =   "5017"
      Top             =   3480
      Width           =   1455
   End
   Begin VB.DirListBox Dir1 
      Height          =   2565
      Left            =   240
      TabIndex        =   1
      Top             =   720
      Width           =   3375
   End
   Begin VB.DriveListBox Drive1 
      Height          =   315
      Left            =   240
      TabIndex        =   0
      Top             =   240
      Width           =   3375
   End
End
Attribute VB_Name = "FrmDir"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False


Private Sub BtAnnuler_Click()
    Unload Me
End Sub

Private Sub BtValider_Click()
    
    'CheminProjet = Dir1.Path + "\" + ChNomProjet.Text
    G_szDir = Dir1.Path
    Unload Me
    
End Sub

Private Sub Drive1_Change()
    Dir1.Path = Drive1.Drive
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
End Sub
