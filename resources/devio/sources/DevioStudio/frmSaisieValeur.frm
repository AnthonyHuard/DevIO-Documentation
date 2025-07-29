VERSION 5.00
Begin VB.Form frmSaisieValeur 
   BorderStyle     =   3  'Fixed Dialog
   Caption         =   "Saisie Valeur"
   ClientHeight    =   1665
   ClientLeft      =   45
   ClientTop       =   330
   ClientWidth     =   5355
   Icon            =   "frmSaisieValeur.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   LockControls    =   -1  'True
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   1665
   ScaleWidth      =   5355
   ShowInTaskbar   =   0   'False
   StartUpPosition =   2  'CenterScreen
   Tag             =   "5327"
   Visible         =   0   'False
   Begin VB.CommandButton BtAnnuler 
      Caption         =   "Annuler"
      Height          =   375
      Left            =   3660
      TabIndex        =   2
      Tag             =   "5018"
      Top             =   975
      Width           =   1455
   End
   Begin VB.TextBox ChValeur 
      Height          =   300
      Left            =   255
      TabIndex        =   1
      Top             =   330
      Width           =   4860
   End
   Begin VB.CommandButton BtValider 
      Caption         =   "Valider"
      Height          =   375
      Left            =   2085
      TabIndex        =   0
      Tag             =   "5017"
      Top             =   975
      Width           =   1455
   End
End
Attribute VB_Name = "frmSaisieValeur"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Private Sub BtAnnuler_Click()
    Unload Me
End Sub

Private Sub BtValider_Click()
    G_szValeur = ChValeur.Text
    Unload Me
End Sub
Private Sub Form_KeyDown(KeyCode As Integer, Shift As Integer)
    'si c'est la touche ECHAP on ferme la fenetre
    If (KeyCode = vbKeyEscape) Then
        Unload Me
    End If
    If (KeyCode = vbKeyReturn) Then
        If (BtValider.Enabled = True) Then
            BtValider_Click
        End If
    End If

End Sub

Private Sub Form_Load()
    DllLoadResStrings Me
    ChValeur.Text = G_szValeur
End Sub
