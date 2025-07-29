VERSION 5.00
Begin VB.Form FormDevioCallIE 
   BorderStyle     =   4  'Fixed ToolWindow
   Caption         =   "FormDevioCallIE"
   ClientHeight    =   5310
   ClientLeft      =   45
   ClientTop       =   315
   ClientWidth     =   9630
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   5310
   ScaleWidth      =   9630
   ShowInTaskbar   =   0   'False
   StartUpPosition =   1  'CenterOwner
   Tag             =   "140"
   Begin VB.ComboBox cbIE 
      Enabled         =   0   'False
      Height          =   315
      Index           =   0
      Left            =   2040
      Style           =   2  'Dropdown List
      TabIndex        =   26
      Top             =   840
      Width           =   3495
   End
   Begin VB.TextBox TextParam 
      Height          =   285
      Index           =   0
      Left            =   5880
      TabIndex        =   25
      Text            =   "TextParam"
      Top             =   840
      Width           =   3495
   End
   Begin VB.TextBox TextParam 
      Height          =   285
      Index           =   7
      Left            =   5880
      TabIndex        =   23
      Text            =   "TextParam"
      Top             =   4200
      Width           =   3495
   End
   Begin VB.TextBox TextParam 
      Height          =   285
      Index           =   6
      Left            =   5880
      TabIndex        =   22
      Text            =   "TextParam"
      Top             =   3720
      Width           =   3495
   End
   Begin VB.TextBox TextParam 
      Height          =   285
      Index           =   5
      Left            =   5880
      TabIndex        =   21
      Text            =   "TextParam"
      Top             =   3240
      Width           =   3495
   End
   Begin VB.TextBox TextParam 
      Height          =   285
      Index           =   4
      Left            =   5880
      TabIndex        =   20
      Text            =   "TextParam"
      Top             =   2760
      Width           =   3495
   End
   Begin VB.TextBox TextParam 
      Height          =   285
      Index           =   3
      Left            =   5880
      TabIndex        =   19
      Text            =   "TextParam"
      Top             =   2280
      Width           =   3495
   End
   Begin VB.TextBox TextParam 
      Height          =   285
      Index           =   2
      Left            =   5880
      TabIndex        =   18
      Text            =   "TextParam"
      Top             =   1800
      Width           =   3495
   End
   Begin VB.TextBox TextParam 
      Height          =   285
      Index           =   1
      Left            =   5880
      TabIndex        =   17
      Text            =   "TextParam"
      Top             =   1320
      Width           =   3495
   End
   Begin VB.ComboBox cbCount 
      Height          =   315
      Left            =   2280
      Style           =   2  'Dropdown List
      TabIndex        =   8
      Top             =   240
      Width           =   615
   End
   Begin VB.ComboBox cbIE 
      Enabled         =   0   'False
      Height          =   315
      Index           =   7
      Left            =   2040
      Style           =   2  'Dropdown List
      TabIndex        =   7
      Top             =   4200
      Width           =   3495
   End
   Begin VB.ComboBox cbIE 
      Enabled         =   0   'False
      Height          =   315
      Index           =   6
      Left            =   2040
      Style           =   2  'Dropdown List
      TabIndex        =   6
      Top             =   3720
      Width           =   3495
   End
   Begin VB.ComboBox cbIE 
      Enabled         =   0   'False
      Height          =   315
      Index           =   5
      Left            =   2040
      Style           =   2  'Dropdown List
      TabIndex        =   5
      Top             =   3240
      Width           =   3495
   End
   Begin VB.ComboBox cbIE 
      Enabled         =   0   'False
      Height          =   315
      Index           =   4
      Left            =   2040
      Style           =   2  'Dropdown List
      TabIndex        =   4
      Top             =   2760
      Width           =   3495
   End
   Begin VB.ComboBox cbIE 
      Enabled         =   0   'False
      Height          =   315
      Index           =   3
      Left            =   2040
      Style           =   2  'Dropdown List
      TabIndex        =   3
      Top             =   2280
      Width           =   3495
   End
   Begin VB.ComboBox cbIE 
      Enabled         =   0   'False
      Height          =   315
      Index           =   2
      Left            =   2040
      Style           =   2  'Dropdown List
      TabIndex        =   2
      Top             =   1800
      Width           =   3495
   End
   Begin VB.ComboBox cbIE 
      Enabled         =   0   'False
      Height          =   315
      Index           =   1
      Left            =   2040
      Style           =   2  'Dropdown List
      TabIndex        =   1
      Top             =   1320
      Width           =   3495
   End
   Begin VB.CommandButton CmdOK 
      Caption         =   "CmdOK"
      Height          =   375
      Left            =   7920
      TabIndex        =   0
      Tag             =   "130"
      Top             =   4800
      Width           =   1335
   End
   Begin VB.Label LabelIE 
      Caption         =   "Interface d'échanges 1.:."
      Height          =   255
      Index           =   0
      Left            =   120
      TabIndex        =   27
      Tag             =   "141"
      Top             =   840
      Width           =   1815
   End
   Begin VB.Label Label2 
      Alignment       =   2  'Center
      Caption         =   ".Paramètres."
      Height          =   255
      Left            =   5880
      TabIndex        =   24
      Tag             =   "150"
      Top             =   480
      Width           =   3495
   End
   Begin VB.Label Label1 
      Caption         =   "Nombre d'appels entrants.:."
      Height          =   255
      Left            =   120
      TabIndex        =   16
      Tag             =   "149"
      Top             =   240
      Width           =   2175
   End
   Begin VB.Label LabelIE 
      Caption         =   "Interface d'échanges 7.:."
      Height          =   255
      Index           =   7
      Left            =   120
      TabIndex        =   15
      Tag             =   "148"
      Top             =   4200
      Width           =   1815
   End
   Begin VB.Label LabelIE 
      Caption         =   "Interface d'échanges 6.:."
      Height          =   255
      Index           =   6
      Left            =   120
      TabIndex        =   14
      Tag             =   "147"
      Top             =   3720
      Width           =   1815
   End
   Begin VB.Label LabelIE 
      Caption         =   "Interface d'échanges 5.:."
      Height          =   255
      Index           =   5
      Left            =   120
      TabIndex        =   13
      Tag             =   "146"
      Top             =   3240
      Width           =   1815
   End
   Begin VB.Label LabelIE 
      Caption         =   "Interface d'échanges 4.:."
      Height          =   255
      Index           =   4
      Left            =   120
      TabIndex        =   12
      Tag             =   "145"
      Top             =   2760
      Width           =   1815
   End
   Begin VB.Label LabelIE 
      Caption         =   "Interface d'échanges 3.:."
      Height          =   255
      Index           =   3
      Left            =   120
      TabIndex        =   11
      Tag             =   "144"
      Top             =   2280
      Width           =   1815
   End
   Begin VB.Label LabelIE 
      Caption         =   "Interface d'échanges 2.:."
      Height          =   255
      Index           =   2
      Left            =   120
      TabIndex        =   10
      Tag             =   "143"
      Top             =   1800
      Width           =   1815
   End
   Begin VB.Label LabelIE 
      Caption         =   "Interface d'échanges 1.:."
      Height          =   255
      Index           =   1
      Left            =   120
      TabIndex        =   9
      Tag             =   "142"
      Top             =   1320
      Width           =   1815
   End
End
Attribute VB_Name = "FormDevioCallIE"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Dim iIEId() As Integer


Private Sub cbIE_Click(Index As Integer)
Dim iIndex As Integer

    If Me.cbIE(Index).ListIndex = COMBO_NO_SELECTION Then
        'Me.TextParam(Index).Text = ""
    Else
        'exclusion mutuelle des IE
        For iIndex = 1 To Me.cbCount.ListIndex
            If Index <> iIndex Then
                If Me.cbIE(Index).ListIndex = Me.cbIE(iIndex).ListIndex Then
                    Me.cbIE(iIndex).ListIndex = COMBO_NO_SELECTION
                End If
            End If
        Next iIndex
    End If
    
End Sub

Private Sub cbCount_Click()
Dim iIndex As Integer
    
    'liste disponible
    For iIndex = 0 To Me.cbCount.ListIndex - 1
        Me.LabelIE(iIndex).Enabled = True
        Me.cbIE(iIndex).Enabled = True
        Me.TextParam(iIndex).Enabled = True
    Next iIndex
    
    'liste indisponible
    For iIndex = Me.cbCount.ListIndex To MAX_CALL_IE - 1
        Me.LabelIE(iIndex).Enabled = False
        Me.cbIE(iIndex).Enabled = False
        Me.cbIE(iIndex).ListIndex = COMBO_NO_SELECTION
        Me.TextParam(iIndex).Enabled = False
        Me.TextParam(iIndex).Text = ""
    Next iIndex
    
    
End Sub

Private Sub CmdOK_Click()
Dim iIndex As Integer

    If CheckSelection = True Then
        For iIndex = 0 To MAX_CALL_IE - 1
            sChannelWork.sCallIE(iIndex).lIDIE = GetIEId(Me.cbIE(iIndex).ListIndex)
            sChannelWork.sCallIE(iIndex).szParamIE = Me.TextParam(iIndex).Text
        Next iIndex
        
        Unload Me
    End If
    
End Sub

Private Sub Form_KeyDown(KeyCode As Integer, Shift As Integer)

    If KeyCode = vbKeyEscape Then
        Unload Me
    ElseIf KeyCode = vbKeyReturn Then
        CmdOK_Click
    End If

End Sub


Private Sub Form_Load()

    DllLoadResStrings Me
    
    'init des combos
    InitCombos
    
    'chargement de la conf
    LoadIE
    
    'modalite de la fenetre
    SetWindowPosTOPMOST Me.hWnd
    
End Sub

Private Sub InitCombos()
Dim iIndex As Integer
Dim iIndexCount As Integer

    'nombre d'IE
    Me.cbCount.Clear
    
    For iIndex = 0 To MAX_CALL_IE
        Me.cbCount.AddItem iIndex, iIndex
    Next iIndex

    'tableau des ID
    ReDim iIEId(sChannelWork.usNumberIEquipment)
    
    'effacement combos
    For iIndexCount = 0 To MAX_CALL_IE - 1
        Me.cbIE(iIndexCount).Clear
    Next iIndexCount
    
    'remplissage combo IE
    'IE_NULL n'apparait pas
    For iIndex = ID_NULL_ENTITY To sChannelWork.usNumberIEquipment - 1
        For iIndexCount = 0 To MAX_CALL_IE - 1
            Me.cbIE(iIndexCount).AddItem sChannelWork.sDevioIEquipmentIhm(iIndex).szMnemo, iIndex - 1
        Next iIndexCount
        
        iIEId(iIndex - 1) = sChannelWork.sDevioIEquipmentIhm(iIndex).usID
    Next iIndex
    
    For iIndexCount = 0 To MAX_CALL_IE - 1
        Me.TextParam(iIndexCount).Text = ""
    Next iIndexCount
    
End Sub

Private Sub LoadIE()
Dim iIndex As Integer

    For iIndex = 0 To MAX_CALL_IE - 1
        If sChannelWork.sCallIE(iIndex).lIDIE > ID_NULL_ENTITY Then
            Me.cbIE(iIndex).ListIndex = SearchIEId(sChannelWork.sCallIE(iIndex).lIDIE)
            Me.TextParam(iIndex).Text = sChannelWork.sCallIE(iIndex).szParamIE
        Else
            'nombre de IE configure
            Me.cbCount.ListIndex = iIndex
            'plus d'autres IE
            Exit For
        End If
    Next iIndex
    
End Sub

Private Function SearchIEId(iId As Long)
Dim iIndex As Integer

    'init (pas de selection)
    SearchIEId = COMBO_NO_SELECTION
    
    For iIndex = 0 To sChannelWork.usNumberIEquipment - 1
        If iIEId(iIndex) = iId Then
            SearchIEId = iIndex
            'sortie
            Exit For
        End If
    Next iIndex

End Function

Private Function GetIEId(iIndex As Integer) As Integer
    
    If iIndex = COMBO_NO_SELECTION Then
        GetIEId = 0
    Else
        GetIEId = iIEId(iIndex)
    End If
    
End Function

Public Function CheckSelection() As Boolean
Dim iIndex As Integer

    'init
    CheckSelection = True
    
    If Me.cbCount.ListIndex > 0 Then
        For iIndex = 0 To Me.cbCount.ListIndex - 1
            If Me.cbIE(iIndex).ListIndex = COMBO_NO_SELECTION Then
                CheckSelection = False
                
                MsgBox DllLoadResString(151), vbExclamation, ""
                
                'sortie
                Exit For
            End If
        Next iIndex
    End If
    
End Function
