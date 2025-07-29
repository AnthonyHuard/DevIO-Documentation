VERSION 5.00
Begin VB.Form FormDevioAxisBloc 
   BorderStyle     =   1  'Fixed Single
   Caption         =   "FormDevioAxisBloc"
   ClientHeight    =   3135
   ClientLeft      =   45
   ClientTop       =   435
   ClientWidth     =   7455
   Icon            =   "FormDevioAxisBloc.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   ScaleHeight     =   3135
   ScaleWidth      =   7455
   StartUpPosition =   1  'CenterOwner
   Tag             =   "1100"
   Begin VB.CheckBox CheckOPC 
      Caption         =   ".Serveur OPC."
      Height          =   255
      Left            =   3360
      TabIndex        =   13
      Tag             =   "1105"
      Top             =   1800
      Width           =   1335
   End
   Begin VB.TextBox TextAddress 
      Enabled         =   0   'False
      Height          =   285
      Left            =   1320
      Locked          =   -1  'True
      TabIndex        =   12
      Text            =   "TextAdddress"
      Top             =   1320
      Width           =   4215
   End
   Begin VB.ComboBox cbTypeIO 
      Height          =   315
      Left            =   5880
      Style           =   2  'Dropdown List
      TabIndex        =   9
      Top             =   360
      Width           =   1335
   End
   Begin VB.TextBox TextPeriode 
      Alignment       =   1  'Right Justify
      Height          =   285
      Left            =   1320
      TabIndex        =   7
      Text            =   "TextPeriode"
      Top             =   1800
      Width           =   735
   End
   Begin VB.CommandButton CmdOK 
      Caption         =   ".Valider"
      Height          =   375
      Left            =   4320
      TabIndex        =   5
      Tag             =   "2"
      Top             =   2640
      Width           =   1335
   End
   Begin VB.CommandButton CmdClose 
      Cancel          =   -1  'True
      Caption         =   ".Fermer"
      Height          =   375
      Left            =   5880
      TabIndex        =   4
      Tag             =   "3"
      Top             =   2640
      Width           =   1335
   End
   Begin VB.TextBox TextMnemo 
      Height          =   285
      Left            =   1320
      TabIndex        =   3
      Text            =   "TextMnemo"
      Top             =   360
      Width           =   3495
   End
   Begin VB.TextBox TextDescription 
      Height          =   285
      Left            =   1320
      TabIndex        =   2
      Text            =   "TextDescription"
      Top             =   840
      Width           =   5895
   End
   Begin VB.Image Image1 
      Height          =   510
      Left            =   120
      Picture         =   "FormDevioAxisBloc.frx":030A
      Top             =   2400
      Width           =   1440
   End
   Begin VB.Label Label4 
      Caption         =   "Adresse.:."
      Enabled         =   0   'False
      Height          =   255
      Left            =   240
      TabIndex        =   11
      Tag             =   "1102"
      Top             =   1320
      Width           =   1095
   End
   Begin VB.Label LabelTypeIO 
      Caption         =   "Type E/S.:."
      Height          =   255
      Left            =   5040
      TabIndex        =   10
      Tag             =   "1103"
      Top             =   360
      Width           =   855
   End
   Begin VB.Label Label8 
      AutoSize        =   -1  'True
      Caption         =   " (ms)"
      Height          =   195
      Left            =   2040
      TabIndex        =   8
      Top             =   1920
      Width           =   330
   End
   Begin VB.Label Label3 
      Caption         =   "Périodicité.:."
      Height          =   255
      Left            =   240
      TabIndex        =   6
      Tag             =   "1104"
      Top             =   1800
      Width           =   975
   End
   Begin VB.Line Line1 
      X1              =   120
      X2              =   7320
      Y1              =   2400
      Y2              =   2400
   End
   Begin VB.Label Label2 
      Caption         =   "Description.:."
      Height          =   255
      Left            =   240
      TabIndex        =   1
      Tag             =   "5"
      Top             =   840
      Width           =   1095
   End
   Begin VB.Label Label1 
      Caption         =   "Mnémonique.:. "
      Height          =   255
      Left            =   240
      TabIndex        =   0
      Tag             =   "1101"
      Top             =   360
      Width           =   1095
   End
End
Attribute VB_Name = "FormDevioAxisBloc"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit


Dim bOK As Boolean


Private Sub CmdClose_Click()
    
    'ferme fenetre
    Unload Me
    
End Sub

Private Sub CmdOK_Click()
   
    'verification des données
    If CheckBloc = True Then
        'renseignement struct
        
        'enregistrement a faire
        sCommonWork.bCancel = False
        'apres le 1er enregistrement, ce n'est plus un nouvel enregistrement (fenetre conserve les donnees)
        sCommonWork.bNew = False
        
        'struct de donnees
        'sBlocWork.usIDBloc
        'sBlocWork.usIDEq
        sBlocWork.szNom = Me.TextMnemo.Text
        sBlocWork.szDescription = Me.TextDescription.Text
        sBlocWork.ulPeriode = CLng(Me.TextPeriode.Text)
        'sBlocWork.usIOType = Me.cbTypeIO.ListIndex
        'sBlocWork.szAdresse = Me.TextAddress.Text
        sBlocWork.szParameter = ""
        sAdvanceWork.bOpc = cBool(Me.CheckOPC.Value)
        
        'positionne la validation
        bOK = True
        
        'ferme fenetre
        Unload Me
    End If
    
End Sub

Private Sub TextPeriode_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextPeriode, KeyAscii)
End Sub

Private Sub Form_KeyDown(KeyCode As Integer, Shift As Integer)

    If KeyCode = vbKeyEscape Then
        CmdClose_Click
    ElseIf KeyCode = vbKeyReturn Then
        CmdOK_Click
    End If

End Sub

Private Sub Form_Load()

    'libelles
    DllLoadResStrings Me
    
    'init
    bOK = False
    
    'tabulations: ordonancement dans le meme ordre que les lignes
    Me.TextMnemo.TabIndex = LoadTabIndex(G_iTab, True)
    'Me.cbTypeIO.TabIndex = LoadTabIndex(G_iTab)
    Me.TextDescription.TabIndex = LoadTabIndex(G_iTab)
    Me.TextAddress.TabIndex = LoadTabIndex(G_iTab)
    Me.TextPeriode.TabIndex = LoadTabIndex(G_iTab)
    Me.CheckOPC.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdOK.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdClose.TabIndex = LoadTabIndex(G_iTab)
    
    'tailles maxi
    Me.TextDescription.MaxLength = DEVIO_LEN_OBJECT_DESCRIPTION
    Me.TextMnemo.MaxLength = DEVIO_LEN_OBJECT_NAME
    Me.TextAddress.MaxLength = DEVIO_LEN_ADDRESS
    Me.TextPeriode.MaxLength = DEVIO_LEN_PERIODE
    
    'type IO
    LoadComboIO Me.cbTypeIO

    Me.TextDescription.Text = sBlocWork.szDescription
    Me.TextMnemo.Text = sBlocWork.szNom
    Me.TextAddress.Text = sBlocWork.szAdresse
    Me.TextPeriode.Text = sBlocWork.ulPeriode
    Me.CheckOPC.Value = cCheck(sAdvanceWork.bOpc)
    
    'impossible de changer le type
    Me.LabelTypeIO.Enabled = False
    Me.cbTypeIO.Enabled = False
    Me.cbTypeIO.ListIndex = sBlocWork.usIOType
    
    'modalite de la fenetre
    SetWindowPosTOPMOST Me.hWnd
    
    'si modif interdite
    If sCommonWork.bCancel = True Then
        Me.CmdOK.Enabled = False
    End If
    
End Sub

Private Sub Form_Unload(Cancel As Integer)

    If bOK = False Then
        'pas d'enregistrement a faire
        sCommonWork.bCancel = True
        'apres le 1er enregistrement, ce n'est plus un nouvel enregistrement (fenetre conserve les donnees)
        sCommonWork.bNew = False
    End If

End Sub

Private Function CheckBloc() As Boolean
Dim szMessage As String

    'init
    CheckBloc = True
    szMessage = ""
    
    'verifications
    If Me.TextMnemo.Text = "" Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1121)
    End If
    
    If CheckDecimalText(Me.TextPeriode.Text) = False Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1122)
    Else
        Me.TextPeriode.Text = CLng(Me.TextPeriode.Text)
    End If
    
    'affichage message d'erreur + retour
    If szMessage <> "" Then
        MsgBox szMessage, vbExclamation, DllLoadResString(1120)
        CheckBloc = False
    End If
    
End Function
