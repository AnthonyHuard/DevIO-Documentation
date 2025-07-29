VERSION 5.00
Begin VB.Form FormDevioAdvance 
   BorderStyle     =   4  'Fixed ToolWindow
   Caption         =   "FormDevioAdvance"
   ClientHeight    =   2295
   ClientLeft      =   45
   ClientTop       =   315
   ClientWidth     =   7095
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   2295
   ScaleWidth      =   7095
   ShowInTaskbar   =   0   'False
   Tag             =   "100"
   Begin VB.CommandButton CmdOK 
      Caption         =   "OK"
      Height          =   375
      Left            =   5640
      TabIndex        =   15
      Top             =   1800
      Width           =   1335
   End
   Begin VB.Frame FrameSubsrcibe 
      Caption         =   "FrameSubsrcibe"
      Height          =   615
      Left            =   120
      TabIndex        =   10
      Tag             =   "101"
      Top             =   1560
      Width           =   5295
      Begin VB.CheckBox CheckArchive 
         Caption         =   ".Archives."
         Height          =   255
         Left            =   2760
         TabIndex        =   14
         Tag             =   "104"
         Top             =   240
         Width           =   1095
      End
      Begin VB.CheckBox CheckSNMP 
         Caption         =   "SNMP"
         Height          =   255
         Left            =   3960
         TabIndex        =   13
         Top             =   240
         Width           =   1095
      End
      Begin VB.CheckBox CheckOPC 
         Caption         =   "OPC"
         Height          =   255
         Left            =   360
         TabIndex        =   12
         Top             =   240
         Width           =   1095
      End
      Begin VB.CheckBox CheckDDE 
         Caption         =   "DDE"
         Height          =   255
         Left            =   1560
         TabIndex        =   11
         Top             =   240
         Width           =   1095
      End
   End
   Begin VB.Frame FrameEvent 
      Caption         =   "FrameEvent"
      Height          =   615
      Left            =   120
      TabIndex        =   5
      Tag             =   "102"
      Top             =   840
      Width           =   6855
      Begin VB.TextBox TextFamily 
         Enabled         =   0   'False
         Height          =   285
         Left            =   5520
         TabIndex        =   9
         Text            =   "TextFamily"
         Top             =   240
         Width           =   495
      End
      Begin VB.OptionButton OptionFamily 
         Caption         =   ".Famille (1 à 254)."
         Height          =   255
         Left            =   3720
         TabIndex        =   8
         Tag             =   "107"
         Top             =   240
         Width           =   1815
      End
      Begin VB.OptionButton OptionNever 
         Caption         =   ".Jamais (0)."
         Height          =   255
         Left            =   2040
         TabIndex        =   7
         Tag             =   "106"
         Top             =   240
         Width           =   1455
      End
      Begin VB.OptionButton OptionAlways 
         Caption         =   ".Toujours (255)."
         Height          =   255
         Left            =   360
         TabIndex        =   6
         Tag             =   "105"
         Top             =   240
         Width           =   1455
      End
   End
   Begin VB.Frame FrameStart 
      Caption         =   "FrameStart"
      Height          =   615
      Left            =   120
      TabIndex        =   0
      Tag             =   "103"
      Top             =   120
      Width           =   6855
      Begin VB.TextBox TextStart 
         Enabled         =   0   'False
         Height          =   285
         Left            =   5520
         TabIndex        =   4
         Text            =   "TextStart"
         Top             =   240
         Width           =   1095
      End
      Begin VB.OptionButton OptionStart 
         Caption         =   ".Avec valeur initiale."
         Height          =   255
         Left            =   3720
         TabIndex        =   3
         Tag             =   "110"
         Top             =   240
         Width           =   1815
      End
      Begin VB.OptionButton OptionCold 
         Caption         =   ".A froid."
         Height          =   255
         Left            =   2040
         TabIndex        =   2
         Tag             =   "109"
         Top             =   240
         Width           =   1455
      End
      Begin VB.OptionButton OptionHot 
         Caption         =   ".A chaud."
         Height          =   255
         Left            =   360
         TabIndex        =   1
         Tag             =   "108"
         Top             =   240
         Width           =   1455
      End
   End
End
Attribute VB_Name = "FormDevioAdvance"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit


Private Sub CmdOK_Click()

    'correction
    If Me.TextStart.Text = "" Then
        Me.TextStart.Text = INIT_NULL_VALUE
    End If
    
    'verification des données
    If CheckAdvance = True Then
        sAdvanceWork.bArchive = CBool(Me.CheckArchive.Value)
        sAdvanceWork.bDDE = CBool(Me.CheckDDE.Value)
        sAdvanceWork.bOpc = CBool(Me.CheckOPC.Value)
        sAdvanceWork.bSnmp = CBool(Me.CheckSNMP.Value)
        
        If Me.OptionAlways.Value = True Then
            sAdvanceWork.usEvt = EVT_ALWAYS
        ElseIf Me.OptionNever.Value = True Then
            sAdvanceWork.usEvt = EVT_NEVER
        ElseIf Me.OptionFamily.Value = True Then
            sAdvanceWork.usEvt = Me.TextFamily.Text
        Else
            'par defaut
            sAdvanceWork.usEvt = EVT_ALWAYS
        End If
        
        If Me.OptionHot.Value = True Then
            sAdvanceWork.usDem = START_HOT
            sAdvanceWork.usDemValInit = 0
            Me.TextStart.Text = INIT_NULL_VALUE
        ElseIf Me.OptionCold.Value = True Then
            sAdvanceWork.usDem = START_COLD
            sAdvanceWork.usDemValInit = 0
            Me.TextStart.Text = INIT_NULL_VALUE
        ElseIf Me.OptionStart.Value = True Then
            sAdvanceWork.usDem = START_VALUE
            sAdvanceWork.usDemValInit = Me.TextStart.Text
        Else
            sAdvanceWork.usDem = START_HOT
            sAdvanceWork.usDemValInit = 0
            Me.TextStart.Text = INIT_NULL_VALUE
        End If
        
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

    'libelles
    DllLoadResStrings Me
    
    'init
    If sCommonWork.bStart = False Then
        Me.FrameStart.Enabled = False
    Else
        Me.FrameStart.Enabled = True
    End If
    
    'tabulations: ordonancement dans le meme ordre que les lignes
    Me.OptionHot.TabIndex = LoadTabIndex(G_iTab, True)
    Me.OptionCold.TabIndex = LoadTabIndex(G_iTab)
    Me.OptionStart.TabIndex = LoadTabIndex(G_iTab)
    Me.OptionAlways.TabIndex = LoadTabIndex(G_iTab)
    Me.OptionNever.TabIndex = LoadTabIndex(G_iTab)
    Me.OptionFamily.TabIndex = LoadTabIndex(G_iTab)
    Me.CheckOPC.TabIndex = LoadTabIndex(G_iTab)
    Me.CheckDDE.TabIndex = LoadTabIndex(G_iTab)
    Me.CheckArchive.TabIndex = LoadTabIndex(G_iTab)
    Me.CheckSNMP.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdOK.TabIndex = LoadTabIndex(G_iTab)
    
    'tailles maxi
    Me.TextFamily.MaxLength = Len(CStr(EVT_ALWAYS))
    Me.TextStart.MaxLength = LEN_START_VALUE
    
    'initialisation des donnees
    Me.CheckArchive.Value = CCheck(sAdvanceWork.bArchive)
    Me.CheckDDE.Value = CCheck(sAdvanceWork.bDDE)
    Me.CheckOPC.Value = CCheck(sAdvanceWork.bOpc)
    
    Me.CheckSNMP.Enabled = sAdvanceWork.bSnmpEnable
    Me.CheckSNMP.Value = CCheck(sAdvanceWork.bSnmp)
    
    Me.TextStart.Text = sAdvanceWork.usDemValInit
    If sAdvanceWork.usDem = START_HOT Then
        Me.OptionHot.Value = True
    ElseIf sAdvanceWork.usDem = START_COLD Then
        Me.OptionCold.Value = True
    Else
        Me.OptionStart.Value = True
    End If
        
    Me.TextFamily.Text = sAdvanceWork.usEvt
    If sAdvanceWork.usEvt = EVT_ALWAYS Then
        Me.OptionAlways.Value = True
    ElseIf sAdvanceWork.usEvt = EVT_NEVER Then
        Me.OptionNever.Value = True
    Else
        Me.OptionFamily.Value = True
    End If
    
    'modalite de la fenetre
    SetWindowPosTOPMOST Me.hWnd
    
    If G_lTopAdvance <> 0 And G_lLeftAdvance <> 0 And G_lWidthAdvance <> 0 Then
        Me.Top = G_lTopAdvance
        Me.Left = G_lLeftAdvance
        If Me.Width < G_lWidthAdvance Then
            Me.Width = G_lWidthAdvance
        End If
    End If

End Sub

Private Sub OptionAlways_Click()
    
    If Me.OptionAlways.Value = True Then
        Me.TextFamily.Enabled = False
        Me.TextFamily.Text = EVT_ALWAYS
    End If
    
End Sub

Private Sub OptionNever_Click()
    
    If Me.OptionNever.Value = True Then
        Me.TextFamily.Enabled = False
        Me.TextFamily.Text = EVT_NEVER
    End If

End Sub

Private Sub OptionFamily_Click()
    
    If Me.OptionFamily.Value = True Then
        Me.TextFamily.Enabled = True
    Else
        Me.TextFamily.Enabled = False
    End If
    
End Sub

Private Sub OptionHot_Click()

    If Me.OptionHot.Value = True Then
        Me.TextStart.Enabled = False
        Me.TextStart.Text = INIT_NULL_VALUE
    End If
    
End Sub

Private Sub OptionCold_Click()

    If Me.OptionCold.Value = True Then
        Me.TextStart.Enabled = False
        Me.TextStart.Text = INIT_NULL_VALUE
    End If
    
End Sub

Private Sub OptionStart_Click()

    If Me.OptionStart.Value = True Then
        Me.TextStart.Enabled = True
    Else
        Me.TextStart.Enabled = False
    End If
    
End Sub

Private Sub TextFamily_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextFamily, KeyAscii)
End Sub

Private Sub TextStart_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextStart, KeyAscii, True, 0)
End Sub

Private Function CheckAdvance() As Boolean
    
    'init
    CheckAdvance = True
    
    If CheckDecimalText(Me.TextFamily.Text) = False Then
        CheckAdvance = False
        MsgBox DllLoadResString(111), vbExclamation, Me.Caption
    Else
        If CInt(Me.TextFamily.Text) > EVT_ALWAYS Then
            CheckAdvance = False
            MsgBox DllLoadResString(112), vbExclamation, Me.Caption
        Else
            If CheckDecimalText(Me.TextStart.Text) = False Then
                CheckAdvance = False
                MsgBox DllLoadResString(113), vbExclamation, Me.Caption
            End If
        End If
    End If

End Function

