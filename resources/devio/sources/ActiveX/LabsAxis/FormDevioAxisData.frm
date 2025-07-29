VERSION 5.00
Begin VB.Form FormDevioAxisData 
   BorderStyle     =   1  'Fixed Single
   Caption         =   "FormDevioAxisData"
   ClientHeight    =   3615
   ClientLeft      =   45
   ClientTop       =   435
   ClientWidth     =   7455
   Icon            =   "FormDevioAxisData.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   ScaleHeight     =   3615
   ScaleWidth      =   7455
   StartUpPosition =   1  'CenterOwner
   Tag             =   "1110"
   Begin VB.CheckBox CheckOPC 
      Caption         =   ".Serveur OPC."
      Height          =   255
      Left            =   3360
      TabIndex        =   19
      Tag             =   "1105"
      Top             =   2280
      Width           =   1335
   End
   Begin VB.TextBox TextAddress 
      Enabled         =   0   'False
      Height          =   285
      Left            =   1320
      Locked          =   -1  'True
      TabIndex        =   17
      Text            =   "TextAddress"
      Top             =   1800
      Width           =   4215
   End
   Begin VB.TextBox TextElement 
      Alignment       =   1  'Right Justify
      Enabled         =   0   'False
      Height          =   285
      Left            =   6600
      Locked          =   -1  'True
      TabIndex        =   16
      Text            =   "TextElement"
      Top             =   2280
      Width           =   615
   End
   Begin VB.ComboBox cbFormat 
      Enabled         =   0   'False
      Height          =   315
      Left            =   6120
      Style           =   2  'Dropdown List
      TabIndex        =   14
      Top             =   1800
      Width           =   1095
   End
   Begin VB.ComboBox cbTypeIO 
      Enabled         =   0   'False
      Height          =   315
      Left            =   5880
      Style           =   2  'Dropdown List
      TabIndex        =   11
      Top             =   360
      Width           =   1335
   End
   Begin VB.TextBox TextPeriode 
      Alignment       =   1  'Right Justify
      Height          =   285
      Left            =   1320
      TabIndex        =   9
      Text            =   "TextPeriode"
      Top             =   2280
      Width           =   735
   End
   Begin VB.ComboBox cbBloc 
      Enabled         =   0   'False
      Height          =   315
      Left            =   1320
      Style           =   2  'Dropdown List
      TabIndex        =   7
      Top             =   1320
      Width           =   3495
   End
   Begin VB.TextBox TextMnemo 
      Height          =   285
      Left            =   1320
      TabIndex        =   5
      Text            =   "TextMnemo"
      Top             =   360
      Width           =   3495
   End
   Begin VB.TextBox TextDescription 
      Height          =   285
      Left            =   1320
      TabIndex        =   3
      Text            =   "TextDescription"
      Top             =   840
      Width           =   5895
   End
   Begin VB.CommandButton CmdClose 
      Cancel          =   -1  'True
      Caption         =   ".Fermer"
      Height          =   375
      Left            =   5880
      TabIndex        =   1
      Tag             =   "3"
      Top             =   3120
      Width           =   1335
   End
   Begin VB.CommandButton CmdOK 
      Caption         =   ".Valider"
      Height          =   375
      Left            =   4320
      TabIndex        =   0
      Tag             =   "2"
      Top             =   3120
      Width           =   1335
   End
   Begin VB.Label Label1 
      Caption         =   "Adresse.:."
      Enabled         =   0   'False
      Height          =   255
      Left            =   240
      TabIndex        =   18
      Tag             =   "1102"
      Top             =   1800
      Width           =   1095
   End
   Begin VB.Image Image1 
      Height          =   510
      Left            =   120
      Picture         =   "FormDevioAxisData.frx":014A
      Top             =   2880
      Width           =   1440
   End
   Begin VB.Line Line1 
      X1              =   120
      X2              =   7320
      Y1              =   2880
      Y2              =   2880
   End
   Begin VB.Label LabelElement 
      Caption         =   "Nombre d'éléments.:."
      Enabled         =   0   'False
      Height          =   255
      Left            =   5040
      TabIndex        =   15
      Tag             =   "1108"
      Top             =   2280
      Width           =   1575
   End
   Begin VB.Label Label2 
      Caption         =   "Format.:."
      Enabled         =   0   'False
      Height          =   255
      Left            =   6120
      TabIndex        =   13
      Tag             =   "1107"
      Top             =   1560
      Width           =   975
   End
   Begin VB.Label Label10 
      Caption         =   "Type ES.:."
      Height          =   255
      Left            =   5040
      TabIndex        =   12
      Tag             =   "1103"
      Top             =   360
      Width           =   855
   End
   Begin VB.Label Label6 
      AutoSize        =   -1  'True
      Caption         =   " (ms)"
      Height          =   195
      Left            =   2040
      TabIndex        =   10
      Top             =   2400
      Width           =   330
   End
   Begin VB.Label Label4 
      Caption         =   "Périodicité.:."
      Height          =   255
      Left            =   240
      TabIndex        =   8
      Tag             =   "1104"
      Top             =   2280
      Width           =   975
   End
   Begin VB.Label Label11 
      Caption         =   "Bloc.:."
      Enabled         =   0   'False
      Height          =   255
      Left            =   240
      TabIndex        =   6
      Tag             =   "1106"
      Top             =   1320
      Width           =   1095
   End
   Begin VB.Label Label8 
      Caption         =   "Mnémonique.:."
      Height          =   255
      Left            =   240
      TabIndex        =   4
      Tag             =   "1101"
      Top             =   360
      Width           =   1095
   End
   Begin VB.Label Label7 
      Caption         =   "Description.:."
      Height          =   255
      Left            =   240
      TabIndex        =   2
      Tag             =   "5"
      Top             =   840
      Width           =   1095
   End
End
Attribute VB_Name = "FormDevioAxisData"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Dim bOK As Boolean

Dim iBlocId() As Integer
Dim iBlocIndex() As Integer


Private Sub TextPeriode_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextPeriode, KeyAscii)
End Sub

Private Sub CmdOK_Click()
        
    'verification des données
    If CheckData = True Then
        'renseignement struct
        
        'enregistrement a faire
        sCommonWork.bCancel = False
        'apres le 1er enregistrement, ce n'est plus un nouvel enregistrement (fenetre conserve les donnees)
        sCommonWork.bNew = False
        
        'struct de donnees
        'sDataWork.usIDDonnees
        'sDataWork.usIDEq
        sDataWork.szDescription = Me.TextDescription.Text
        sDataWork.szNom = Me.TextMnemo.Text
        'sDataWork.usIDBloc = iBlocId(Me.cbBloc.ListIndex)
        'sDataWork.szAdresse = Me.TextAddress.Text
        'sDataWork.usTypeDonnees = SaveFormat(Me.cbFormat.ListIndex)
        'sDataWork.usNbElt = CInt(Me.TextElement.Text)
        sDataWork.ulPeriode = Me.TextPeriode.Text
        sDataWork.fDelta = CDbl(INIT_NULL_VALUE)
        sDataWork.usPriorite = 0
        sDataWork.szParameter = ""
        
        sDataWork.szEquationInput = ""
        sDataWork.szEquationOutput = ""
        
        sAdvanceWork.bOpc = CBool(Me.CheckOPC.Value)
        
        'positionne la validation
        bOK = True
        
        'ferme fenetre
        Unload Me
    End If
    
End Sub

Private Sub CmdClose_Click()
    
    'ferme fenetre
    Unload Me
    
End Sub

Private Sub Form_KeyDown(KeyCode As Integer, Shift As Integer)

    If KeyCode = vbKeyEscape Then
        CmdClose_Click
    ElseIf KeyCode = vbKeyReturn Then
        CmdOK_Click
    End If

End Sub

Private Sub Form_Load()
Dim iIndex As Integer

    'libelles
    DllLoadResStrings Me
    
    'init
    bOK = False
    
    'tabulations: ordonancement dans le meme ordre que les lignes
    Me.TextMnemo.TabIndex = LoadTabIndex(G_iTab, True)
    Me.TextDescription.TabIndex = LoadTabIndex(G_iTab)
    Me.TextPeriode.TabIndex = LoadTabIndex(G_iTab)
    Me.CheckOPC.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdOK.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdClose.TabIndex = LoadTabIndex(G_iTab)
    
    'tailles maxi
    Me.TextDescription.MaxLength = DEVIO_LEN_OBJECT_DESCRIPTION
    Me.TextMnemo.MaxLength = DEVIO_LEN_OBJECT_NAME
    Me.TextAddress.MaxLength = DEVIO_LEN_ADDRESS
    Me.TextElement.MaxLength = DEVIO_LEN_ELEMENT
    Me.TextPeriode.MaxLength = DEVIO_LEN_PERIODE
    
    'remplissage de la combo des blocs
    InitComboBloc
    
    'Type IO
    LoadComboIO Me.cbTypeIO
    Me.cbTypeIO.ListIndex = sDataWork.usIOType
    
    'format de donnee
    InitComboFormat
    
    Me.TextDescription.Text = sDataWork.szDescription
    Me.TextMnemo.Text = sDataWork.szNom
    Me.TextAddress.Text = sDataWork.szAdresse
    Me.TextPeriode.Text = sDataWork.ulPeriode
    
    Me.TextElement.Text = sDataWork.usNbElt
    Me.cbFormat.ListIndex = LoadFormat(sDataWork.usTypeDonnees)
    
    Me.CheckOPC.Value = cCheck(sAdvanceWork.bOpc)
    
    'bloc
    Me.cbBloc.ListIndex = iBlocIndex(sDataWork.usIDBloc)
    
    If Me.cbBloc.ListIndex = COMBO_NO_BLOC Then
        Me.TextPeriode.Enabled = True
    Else
        Me.TextPeriode.Enabled = False
    End If
    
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

Private Sub InitComboBloc()
Dim iIndex As Integer

    Me.cbBloc.Clear
    
    ReDim iBlocId(1)
    ReDim iBlocIndex(1)
    
    Me.cbBloc.AddItem DllLoadResString(1109), COMBO_NO_BLOC
    iBlocId(COMBO_NO_BLOC) = COMBO_NO_BLOC
    iBlocIndex(COMBO_NO_BLOC) = COMBO_NO_BLOC
    
    
    If sDataWork.usNumberBloc > 0 Then
        ReDim Preserve iBlocId(sDataWork.usNumberBloc)
        'ReDim Preserve iBlocIndex(GetMaxBlocId(sDataWork))
        ReDim Preserve iBlocIndex(sDataWork.usMaxBlocId)
        
        For iIndex = 1 To sDataWork.usNumberBloc
            Me.cbBloc.AddItem sDataWork.sBlocSelectionIHM(iIndex - 1).szMnemo, iIndex
            iBlocId(iIndex) = sDataWork.sBlocSelectionIHM(iIndex - 1).usID
            iBlocIndex(sDataWork.sBlocSelectionIHM(iIndex - 1).usID) = iIndex
        Next iIndex
    End If
    
End Sub

Private Sub InitComboFormat()

    Me.cbFormat.Clear
    Me.cbFormat.AddItem FORMAT_BOOL, IDX_BOOL
    Me.cbFormat.AddItem FORMAT_BYTE, IDX_BYTE
    Me.cbFormat.AddItem FORMAT_CHAR, IDX_CHAR
    Me.cbFormat.AddItem FORMAT_UCHAR, IDX_UCHAR
    Me.cbFormat.AddItem FORMAT_SHORT, IDX_SHORT
    Me.cbFormat.AddItem FORMAT_USHORT, IDX_USHORT
    Me.cbFormat.AddItem FORMAT_INT, IDX_INT
    Me.cbFormat.AddItem FORMAT_UINT, IDX_UINT
    Me.cbFormat.AddItem FORMAT_LONG, IDX_LONG
    Me.cbFormat.AddItem FORMAT_ULONG, IDX_ULONG
    Me.cbFormat.AddItem FORMAT_FLOAT, IDX_FLOAT
    Me.cbFormat.AddItem FORMAT_DOUBLE, IDX_DOUBLE
    Me.cbFormat.AddItem FORMAT_STRING, IDX_STRING

    Me.cbFormat.ListIndex = COMBO_NO_SELECTION
    
End Sub

Private Function LoadFormat(iFormat As Integer) As Integer

    Select Case iFormat
        Case DEVIO_DATA_BOOL
            LoadFormat = IDX_BOOL
        Case DEVIO_DATA_BYTE
            LoadFormat = IDX_BYTE
        Case DEVIO_DATA_UCHAR
            LoadFormat = IDX_UCHAR
        Case DEVIO_DATA_CHAR
            LoadFormat = IDX_CHAR
        Case DEVIO_DATA_USHORT
            LoadFormat = IDX_USHORT
        Case DEVIO_DATA_SHORT
            LoadFormat = IDX_SHORT
        Case DEVIO_DATA_UINT
            LoadFormat = IDX_UINT
        Case DEVIO_DATA_INT
            LoadFormat = IDX_INT
        Case DEVIO_DATA_ULONG
            LoadFormat = IDX_ULONG
        Case DEVIO_DATA_LONG
            LoadFormat = IDX_LONG
        Case DEVIO_DATA_FLOAT
            LoadFormat = IDX_FLOAT
        Case DEVIO_DATA_DOUBLE
            LoadFormat = IDX_DOUBLE
        Case DEVIO_DATA_STRING
            LoadFormat = IDX_STRING
        Case Else
            LoadFormat = COMBO_NO_SELECTION
    End Select
    
End Function

Private Function CheckData() As Boolean
Dim szMessage As String

    'init
    CheckData = True
    szMessage = ""
    
    'verification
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
        CheckData = False
    End If
    
End Function

