VERSION 5.00
Begin VB.Form FormDevioSnmpBloc 
   BorderStyle     =   1  'Fixed Single
   Caption         =   "FormDevioSnmpBloc"
   ClientHeight    =   3135
   ClientLeft      =   45
   ClientTop       =   435
   ClientWidth     =   7455
   Icon            =   "FormDevioSnmpBloc.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   ScaleHeight     =   3135
   ScaleWidth      =   7455
   ShowInTaskbar   =   0   'False
   StartUpPosition =   1  'CenterOwner
   Tag             =   "1300"
   Begin VB.ComboBox cbTypeIO 
      Height          =   315
      Left            =   5880
      Style           =   2  'Dropdown List
      TabIndex        =   12
      Top             =   360
      Width           =   1335
   End
   Begin VB.TextBox TextPeriode 
      Alignment       =   1  'Right Justify
      Height          =   285
      Left            =   1320
      TabIndex        =   10
      Text            =   "TextPeriode"
      Top             =   1800
      Width           =   735
   End
   Begin VB.TextBox TextAddress 
      Height          =   285
      Left            =   1320
      TabIndex        =   8
      Text            =   "TextAddress"
      Top             =   1320
      Width           =   3495
   End
   Begin VB.CommandButton CmdOK 
      Caption         =   ".Valider"
      Height          =   375
      Left            =   4320
      TabIndex        =   6
      Tag             =   "2"
      Top             =   2640
      Width           =   1335
   End
   Begin VB.CommandButton CmdClose 
      Cancel          =   -1  'True
      Caption         =   ".Fermer"
      Height          =   375
      Left            =   5880
      TabIndex        =   5
      Tag             =   "3"
      Top             =   2640
      Width           =   1335
   End
   Begin VB.CommandButton CmdMore 
      Caption         =   ".Avancé..."
      Height          =   375
      Left            =   2760
      TabIndex        =   4
      Tag             =   "99"
      Top             =   2640
      Width           =   1335
   End
   Begin VB.TextBox TextMnemo 
      Height          =   285
      Left            =   1320
      TabIndex        =   3
      Tag             =   "1301"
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
   Begin VB.Label Label5 
      AutoSize        =   -1  'True
      BackColor       =   &H80000017&
      Caption         =   " SNMP  "
      BeginProperty Font 
         Name            =   "Comic Sans MS"
         Size            =   20.25
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   -1  'True
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H80000018&
      Height          =   570
      Left            =   120
      TabIndex        =   14
      ToolTipText     =   "DevIOIESNMP"
      Top             =   2400
      Width           =   1755
   End
   Begin VB.Label LabelTypeIO 
      Caption         =   "Type E/S.:."
      Height          =   255
      Left            =   5040
      TabIndex        =   13
      Tag             =   "1307"
      Top             =   360
      Width           =   855
   End
   Begin VB.Label Label8 
      Caption         =   " (ms)"
      Height          =   255
      Left            =   2040
      TabIndex        =   11
      Top             =   1920
      Width           =   375
   End
   Begin VB.Label Label3 
      Caption         =   "Périodicité.:."
      Height          =   255
      Left            =   240
      TabIndex        =   9
      Tag             =   "1303"
      Top             =   1800
      Width           =   975
   End
   Begin VB.Label Label4 
      Caption         =   "OID.:."
      Height          =   255
      Left            =   240
      TabIndex        =   7
      Tag             =   "1302"
      Top             =   1320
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
      Width           =   975
   End
   Begin VB.Label Label1 
      Caption         =   "Mnémonique.:. "
      Height          =   255
      Left            =   240
      TabIndex        =   0
      Tag             =   "1301"
      Top             =   360
      Width           =   1095
   End
End
Attribute VB_Name = "FormDevioSnmpBloc"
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

Private Sub CmdMore_Click()

    'démarrage non parametrable (remis par securite)
    sCommonWork.bStart = False
    
    Call GetFormAdvancePosition(Me.Top, Me.Left, Me.Width, Me.CmdMore.Top + Me.CmdMore.Height)
    
    FormDevioAdvance.Show vbModal
    
    'quelque soit la valeur de SNMP, ce parametre n'a pas de sens pour SNMP
    'sAdvanceWork.bSNMP = False
    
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
        sBlocWork.szAdresse = Me.TextAddress.Text
        sBlocWork.ulPeriode = Me.TextPeriode.Text
        sBlocWork.szParameter = ""
        sBlocWork.usIOType = Me.cbTypeIO.ListIndex
        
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
    Me.cbTypeIO.TabIndex = LoadTabIndex(G_iTab)
    Me.TextDescription.TabIndex = LoadTabIndex(G_iTab)
    Me.TextAddress.TabIndex = LoadTabIndex(G_iTab)
    Me.TextPeriode.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdMore.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdOK.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdClose.TabIndex = LoadTabIndex(G_iTab)
    
    'tailles maxi
    Me.TextDescription.MaxLength = DEVIO_LEN_OBJECT_DESCRIPTION
    Me.TextMnemo.MaxLength = DEVIO_LEN_OBJECT_NAME
    Me.TextAddress.MaxLength = DEVIO_LEN_ADDRESS
    Me.TextPeriode.MaxLength = DEVIO_LEN_PERIODE
    
    'type IO
    Me.cbTypeIO.Clear
    Me.cbTypeIO.AddItem DllLoadResString(90), TYPE_E
    Me.cbTypeIO.AddItem DllLoadResString(91), TYPE_S
    Me.cbTypeIO.AddItem DllLoadResString(92), TYPE_ES
    
    'initialisation des donnees
    If sCommonWork.bNew = True Then
        Me.TextDescription.Text = ""
        Me.TextMnemo.Text = ""
        Me.TextAddress.Text = ""
        Me.cbTypeIO.ListIndex = COMBO_NO_SELECTION
        Me.TextPeriode.Text = INIT_NULL_VALUE
    Else
        Me.TextDescription.Text = sBlocWork.szDescription
        Me.TextMnemo.Text = sBlocWork.szNom
        Me.TextAddress.Text = sBlocWork.szAdresse
        Me.TextPeriode.Text = sBlocWork.ulPeriode
        
        'impossible de changer le type
        Me.LabelTypeIO.Enabled = False
        Me.cbTypeIO.Enabled = False
        Me.cbTypeIO.ListIndex = sBlocWork.usIOType
        
    End If
    
    'modalite de la fenetre
    'SetWindowPosTOPMOST Me.hWnd
    
    'si modif interdite
    If sCommonWork.bCancel = True Then
        Me.CmdOK.Enabled = False
    End If
    
End Sub

Private Sub Form_Unload(Cancel As Integer)
'Dim sTemp As S_IHM_BLOC

    If bOK = False Then
        'pas d'enregistrement a faire
        sCommonWork.bCancel = True
        'apres le 1er enregistrement, ce n'est plus un nouvel enregistrement (fenetre conserve les donnees)
        sCommonWork.bNew = False
        
        '"memset" de la struct
        'DefaultBlocStruct sTemp
        'sTemp.usIDBloc
        'sTemp.usIDEq
        'sTemp.szParameter = ""
        'sBlocWork = sTemp
    End If

End Sub

Private Function CheckBloc() As Boolean
Dim szMessage As String

    'init
    CheckBloc = True
    szMessage = ""
    
    'verifications
    If Me.TextMnemo.Text = "" Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1308)
    End If
    
    If Me.TextAddress.Text = "" Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1309)
    End If
    
    If Me.cbTypeIO.ListIndex = COMBO_NO_SELECTION Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1310)
    End If
    
    If CheckDecimalText(Me.TextPeriode.Text) = False Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1311)
    Else
        Me.TextPeriode.Text = CLng(Me.TextPeriode.Text)
    End If
    
    'affichage message d'erreur + retour
    If szMessage <> "" Then
        MsgBox szMessage, vbExclamation, DllLoadResString(1312)
        CheckBloc = False
    End If
    
End Function

