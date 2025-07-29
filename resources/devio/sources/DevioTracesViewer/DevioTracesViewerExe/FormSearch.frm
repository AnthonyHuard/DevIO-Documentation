VERSION 5.00
Begin VB.Form FormSearch 
   BorderStyle     =   4  'Fixed ToolWindow
   Caption         =   "Rechercher"
   ClientHeight    =   1575
   ClientLeft      =   45
   ClientTop       =   315
   ClientWidth     =   6255
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   1575
   ScaleWidth      =   6255
   ShowInTaskbar   =   0   'False
   StartUpPosition =   2  'CenterScreen
   Begin VB.CheckBox CheckCasse 
      Caption         =   "Respecter la casse"
      Height          =   255
      Left            =   240
      TabIndex        =   5
      Top             =   1200
      Width           =   1695
   End
   Begin VB.CheckBox CheckWord 
      Caption         =   "Mot entier"
      Height          =   255
      Left            =   240
      TabIndex        =   4
      Top             =   840
      Width           =   1695
   End
   Begin VB.CommandButton CommandCancel 
      Caption         =   "Annuler"
      Height          =   375
      Left            =   4680
      TabIndex        =   3
      Top             =   1080
      Width           =   1455
   End
   Begin VB.CommandButton CommandSearch 
      Caption         =   "Suivant"
      Height          =   375
      Left            =   3000
      TabIndex        =   2
      Top             =   1080
      Width           =   1455
   End
   Begin VB.TextBox TextSearch 
      Height          =   285
      Left            =   1320
      TabIndex        =   1
      Top             =   240
      Width           =   4815
   End
   Begin VB.Label Label1 
      Caption         =   "Rechercher : "
      Height          =   255
      Left            =   120
      TabIndex        =   0
      Top             =   240
      Width           =   1095
   End
End
Attribute VB_Name = "FormSearch"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit


Private Sub CommandCancel_Click()
    Unload Me
End Sub

Private Sub CommandSearch_Click()

    gSearch.szSearch = Me.TextSearch.Text
    If Me.CheckWord.Value = Checked Then
        gSearch.bWord = True
    Else
        gSearch.bWord = False
    End If
    
    If Me.CheckCasse.Value = Checked Then
        gSearch.bCasse = True
    Else
        gSearch.bCasse = False
    End If
    
    If frmTrace(gContext.iActiveForm).SearchText = False Then
        Call MsgBox("Texte introuvable", vbInformation, "Rechercher")
    Else
        Unload Me
        gContext.bInitNextSearch = False
    End If
    
End Sub

Private Sub Form_Load()
    
    Me.TextSearch.Text = gSearch.szSearch
    
    If gSearch.bWord = True Then
        Me.CheckWord.Value = Checked
    Else
        Me.CheckWord.Value = Unchecked
    End If
    
    If gSearch.bCasse = True Then
        Me.CheckCasse.Value = Checked
    Else
        Me.CheckCasse.Value = Unchecked
    End If
    
End Sub

Private Sub TextSearch_Change()
    If Len(Me.TextSearch.Text) = 0 Then
        Me.CommandSearch.Enabled = False
    Else
        Me.CommandSearch.Enabled = True
    End If
End Sub
