VERSION 5.00
Begin VB.Form FormDevioTboxData 
   BorderStyle     =   1  'Fixed Single
   Caption         =   "FormDevioTboxData"
   ClientHeight    =   7335
   ClientLeft      =   45
   ClientTop       =   435
   ClientWidth     =   7455
   Icon            =   "FormDevioTboxData.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   ScaleHeight     =   7335
   ScaleWidth      =   7455
   StartUpPosition =   1  'CenterOwner
   Tag             =   "1000"
   Begin VB.OptionButton OptionSynchro 
      Caption         =   ".Synchronisation"
      Height          =   255
      Left            =   3120
      TabIndex        =   43
      Tag             =   "1049"
      Top             =   1920
      Width           =   1575
   End
   Begin VB.OptionButton OptionData 
      Caption         =   ".Donnée."
      Height          =   255
      Left            =   240
      TabIndex        =   28
      Tag             =   "1412"
      Top             =   3960
      Width           =   975
   End
   Begin VB.OptionButton OptionHisto 
      Caption         =   ".Historique."
      Height          =   255
      Left            =   240
      TabIndex        =   29
      Tag             =   "1413"
      Top             =   2400
      Width           =   1095
   End
   Begin VB.Frame FrameAddress 
      Caption         =   ".Donnée."
      Enabled         =   0   'False
      Height          =   1815
      Left            =   360
      TabIndex        =   16
      Tag             =   "1412"
      Top             =   3960
      Width           =   6855
      Begin VB.ComboBox cbFormatD 
         Height          =   315
         Left            =   5520
         Style           =   2  'Dropdown List
         TabIndex        =   41
         Top             =   1320
         Width           =   1095
      End
      Begin VB.ComboBox cbAddress 
         Height          =   315
         Left            =   1920
         Style           =   2  'Dropdown List
         TabIndex        =   21
         Top             =   840
         Width           =   4695
      End
      Begin VB.TextBox TextOffset 
         Alignment       =   1  'Right Justify
         Enabled         =   0   'False
         Height          =   285
         Left            =   1920
         TabIndex        =   20
         Text            =   "TextOffset"
         Top             =   1320
         Width           =   615
      End
      Begin VB.ComboBox cbEquipment 
         Enabled         =   0   'False
         Height          =   315
         Left            =   1920
         Style           =   2  'Dropdown List
         TabIndex        =   19
         Top             =   360
         Width           =   1455
      End
      Begin VB.CheckBox CheckJBus 
         Caption         =   ".Adressage de type JBus."
         Height          =   255
         Left            =   3840
         TabIndex        =   18
         Tag             =   "1411"
         Top             =   360
         Width           =   2175
      End
      Begin VB.TextBox TextRegister 
         Alignment       =   1  'Right Justify
         Height          =   285
         Left            =   3840
         TabIndex        =   17
         Text            =   "TextRegister"
         Top             =   1320
         Width           =   615
      End
      Begin VB.Label LabelFormatD 
         Caption         =   "Format.:."
         Height          =   255
         Left            =   4800
         TabIndex        =   42
         Tag             =   "1048"
         Top             =   1320
         Width           =   735
      End
      Begin VB.Label LabelAddress 
         Caption         =   "LabelAddress"
         Height          =   255
         Left            =   240
         TabIndex        =   25
         Tag             =   "1415"
         Top             =   840
         Width           =   1335
      End
      Begin VB.Label LabelOffset 
         Caption         =   "LabelOffset"
         Enabled         =   0   'False
         Height          =   255
         Left            =   240
         TabIndex        =   24
         Top             =   1320
         Width           =   1335
      End
      Begin VB.Label LabelFamily 
         Caption         =   "Famille d'équipement.:."
         Height          =   255
         Left            =   240
         TabIndex        =   23
         Tag             =   "1414"
         Top             =   360
         Width           =   1695
      End
      Begin VB.Label LabelRegistre 
         Caption         =   "Registre.:."
         Height          =   255
         Left            =   3000
         TabIndex        =   22
         Tag             =   "1429"
         Top             =   1320
         Width           =   855
      End
   End
   Begin VB.Frame FrameHisto 
      Caption         =   ".Historique."
      Enabled         =   0   'False
      Height          =   1335
      Left            =   360
      TabIndex        =   30
      Tag             =   "1413"
      Top             =   2400
      Width           =   6855
      Begin VB.ComboBox cbFormatH 
         Enabled         =   0   'False
         Height          =   315
         Left            =   5520
         Style           =   2  'Dropdown List
         TabIndex        =   40
         Top             =   840
         Width           =   975
      End
      Begin VB.TextBox TextTempo 
         Alignment       =   1  'Right Justify
         Enabled         =   0   'False
         Height          =   285
         Left            =   1560
         TabIndex        =   36
         Text            =   "TextTempo"
         Top             =   840
         Width           =   615
      End
      Begin VB.ComboBox cbHisto 
         Height          =   315
         Left            =   960
         Style           =   2  'Dropdown List
         TabIndex        =   32
         Top             =   360
         Width           =   3015
      End
      Begin VB.TextBox TextHisto 
         Alignment       =   1  'Right Justify
         Enabled         =   0   'False
         Height          =   285
         Left            =   3840
         TabIndex        =   31
         Text            =   "TextHisto"
         Top             =   840
         Width           =   615
      End
      Begin VB.Label LabelFormatH 
         Caption         =   "Format.:."
         Enabled         =   0   'False
         Height          =   255
         Left            =   4800
         TabIndex        =   39
         Tag             =   "1048"
         Top             =   840
         Width           =   735
      End
      Begin VB.Label LabelTempoMS 
         Alignment       =   1  'Right Justify
         AutoSize        =   -1  'True
         Caption         =   "ms"
         Enabled         =   0   'False
         Height          =   195
         Left            =   2160
         TabIndex        =   37
         Top             =   960
         Width           =   315
      End
      Begin VB.Label LabelTempo 
         Caption         =   "Sampling period.:."
         Enabled         =   0   'False
         Height          =   255
         Left            =   240
         TabIndex        =   35
         Tag             =   "1431"
         Top             =   840
         Width           =   1335
      End
      Begin VB.Label Label1 
         Caption         =   "Type.:."
         Height          =   255
         Left            =   240
         TabIndex        =   34
         Tag             =   "1432"
         Top             =   360
         Width           =   615
      End
      Begin VB.Label LabelHisto 
         Caption         =   "Registre.:."
         Enabled         =   0   'False
         Height          =   255
         Left            =   3000
         TabIndex        =   33
         Tag             =   "1430"
         Top             =   840
         Width           =   855
      End
   End
   Begin VB.OptionButton OptionAlert 
      Caption         =   ".Alerte"
      Height          =   255
      Left            =   240
      TabIndex        =   27
      Tag             =   "1039"
      Top             =   1920
      Width           =   855
   End
   Begin VB.TextBox TextAlert 
      Alignment       =   1  'Right Justify
      Enabled         =   0   'False
      Height          =   285
      Left            =   1800
      TabIndex        =   26
      Text            =   "TextAlert"
      Top             =   1920
      Width           =   495
   End
   Begin VB.ComboBox cbTypeIO 
      Enabled         =   0   'False
      Height          =   315
      Left            =   5880
      Style           =   2  'Dropdown List
      TabIndex        =   14
      Top             =   360
      Width           =   1335
   End
   Begin VB.TextBox TextDelta 
      Alignment       =   1  'Right Justify
      Height          =   285
      Left            =   1200
      TabIndex        =   12
      Text            =   "TextDelta"
      Top             =   6000
      Width           =   1095
   End
   Begin VB.TextBox TextPeriode 
      Alignment       =   1  'Right Justify
      Height          =   285
      Left            =   6240
      TabIndex        =   11
      Text            =   "TextPeriode"
      Top             =   1320
      Width           =   735
   End
   Begin VB.ComboBox cbBloc 
      Height          =   315
      Left            =   1320
      Style           =   2  'Dropdown List
      TabIndex        =   8
      Top             =   1320
      Width           =   3495
   End
   Begin VB.TextBox TextMnemo 
      Height          =   285
      Left            =   1320
      TabIndex        =   6
      Text            =   "TextMnemo"
      Top             =   360
      Width           =   3495
   End
   Begin VB.CommandButton CmdMore 
      Caption         =   ".Avancé..."
      Height          =   375
      Left            =   2760
      TabIndex        =   4
      Tag             =   "99"
      Top             =   6840
      Width           =   1335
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
      Top             =   6840
      Width           =   1335
   End
   Begin VB.CommandButton CmdOK 
      Caption         =   ".Valider"
      Height          =   375
      Left            =   4320
      TabIndex        =   0
      Tag             =   "2"
      Top             =   6840
      Width           =   1335
   End
   Begin VB.Label LabelAlert 
      Caption         =   "N°.:."
      Enabled         =   0   'False
      Height          =   255
      Left            =   1320
      TabIndex        =   38
      Tag             =   "1045"
      Top             =   1920
      Width           =   375
   End
   Begin VB.Line Line1 
      X1              =   120
      X2              =   7320
      Y1              =   6600
      Y2              =   6600
   End
   Begin VB.Image Image1 
      Height          =   555
      Left            =   120
      Picture         =   "FormDevioTboxData.frx":014A
      Top             =   6600
      Width           =   1815
   End
   Begin VB.Label Label10 
      Caption         =   "Type ES.:."
      Height          =   255
      Left            =   5040
      TabIndex        =   15
      Tag             =   "1003"
      Top             =   360
      Width           =   855
   End
   Begin VB.Label Label6 
      Alignment       =   1  'Right Justify
      Caption         =   "ms"
      Height          =   195
      Left            =   6960
      TabIndex        =   13
      Top             =   1440
      Width           =   285
   End
   Begin VB.Label Label5 
      Caption         =   "Delta.:."
      Height          =   255
      Left            =   240
      TabIndex        =   10
      Tag             =   "1018"
      Top             =   6000
      Width           =   615
   End
   Begin VB.Label Label4 
      Caption         =   "Périodicité.:."
      Height          =   255
      Left            =   5160
      TabIndex        =   9
      Tag             =   "1017"
      Top             =   1320
      Width           =   975
   End
   Begin VB.Label Label11 
      Caption         =   "Bloc.:."
      Height          =   255
      Left            =   240
      TabIndex        =   7
      Tag             =   "1008"
      Top             =   1320
      Width           =   1095
   End
   Begin VB.Label Label8 
      Caption         =   "Mnémonique.:."
      Height          =   255
      Left            =   240
      TabIndex        =   5
      Tag             =   "1007"
      Top             =   360
      Width           =   1095
   End
   Begin VB.Label Label7 
      Caption         =   "Description.:."
      Height          =   255
      Left            =   240
      TabIndex        =   2
      Tag             =   "1009"
      Top             =   840
      Width           =   1095
   End
End
Attribute VB_Name = "FormDevioTboxData"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Dim bOK As Boolean

Dim iBlocId() As Integer
Dim iBlocIndex() As Integer
Dim szBlocAddress() As String


Private Sub cbFormatD_Click()
    
    If Me.CheckJBus.Value = Checked Then
        If Me.cbAddress.ListIndex = IDX_IO_DIGITAL Then
            'If Me.cbFormatD.ListIndex <> IDX_BOOL Then
            '    Me.cbFormatD.ListIndex = IDX_BOOL
            'End If
            If Me.cbFormatD.ListIndex <> COMBO_NO_SELECTION Then
                Me.cbFormatD.ListIndex = COMBO_NO_SELECTION
            End If
        End If
    Else
        If Mid(Me.cbAddress.Text, 1, Len(CH_IODIG)) = CH_IODIG Then
            If Me.cbFormatD.ListIndex <> COMBO_NO_SELECTION Then
                Me.cbFormatD.ListIndex = COMBO_NO_SELECTION
            End If
        End If
    End If
    
End Sub

Private Sub OptionData_Click()

    If Me.OptionData.Value = True Then
        'Me.LabelFormatD.Visible = True
        'Me.cbFormatD.Visible = True
        'Me.cbFormatD.Enabled = True
        
        Me.FrameAddress.Enabled = True
        
        Me.FrameHisto.Enabled = False
        Me.cbHisto.ListIndex = COMBO_NO_SELECTION
        Me.TextHisto.Text = ""
        Me.TextTempo.Text = INIT_NULL_VALUE
        
        Me.LabelAlert.Enabled = False
        Me.TextAlert.Enabled = False
        Me.TextAlert.Text = ""
    End If

End Sub

Private Sub OptionHisto_Click()

    If Me.OptionHisto.Value = True Then
        'Me.LabelFormatD.Visible = True
        'Me.cbFormatD.Visible = True
        'Me.cbFormatD.Enabled = False
        Me.cbFormatD.ListIndex = COMBO_NO_SELECTION
        
        Me.FrameHisto.Enabled = True
    
        Me.FrameAddress.Enabled = False
        Me.cbAddress.ListIndex = COMBO_NO_SELECTION
        
        Me.LabelAlert.Enabled = False
        Me.TextAlert.Enabled = False
        Me.TextAlert.Text = ""
    End If
    
End Sub

Private Sub OptionAlert_Click()

    If Me.OptionAlert.Value = True Then
        'Me.LabelFormatD.Visible = False
        'Me.cbFormatD.Visible = False
        'Me.cbFormatD.Enabled = False
        Me.cbFormatD.ListIndex = COMBO_NO_SELECTION
        
        Me.LabelAlert.Enabled = True
        Me.TextAlert.Enabled = True
        
        Me.FrameAddress.Enabled = False
        Me.cbAddress.ListIndex = COMBO_NO_SELECTION
        
        Me.FrameHisto.Enabled = False
        Me.cbHisto.ListIndex = COMBO_NO_SELECTION
        Me.TextHisto.Text = ""
        Me.TextTempo.Text = INIT_NULL_VALUE
    End If

End Sub

Private Sub OptionSynchro_Click()

    If Me.OptionSynchro.Value = True Then
        'Me.LabelFormatD.Visible = False
        'Me.cbFormatD.Visible = False
        'Me.cbFormatD.Enabled = False
        Me.cbFormatD.ListIndex = COMBO_NO_SELECTION
        
        Me.LabelAlert.Enabled = False
        Me.TextAlert.Enabled = False
        Me.TextAlert.Text = ""
        
        Me.FrameAddress.Enabled = False
        Me.cbAddress.ListIndex = COMBO_NO_SELECTION
        
        Me.FrameHisto.Enabled = False
        Me.cbHisto.ListIndex = COMBO_NO_SELECTION
        Me.TextHisto.Text = ""
        Me.TextTempo.Text = INIT_NULL_VALUE
        
        Me.TextPeriode.Text = INIT_NULL_VALUE
        
    End If

End Sub

Private Sub CheckJBus_Click()

    LoadComboAddress Me.CheckJBus.Value, Me.cbAddress
    
    If Me.CheckJBus.Value = Unchecked Then
        Me.LabelAddress.Caption = DllLoadResString(1422)
        Me.LabelOffset.Caption = DllLoadResString(1423)
    Else
        Me.LabelAddress.Caption = DllLoadResString(1424)
        Me.LabelOffset.Caption = DllLoadResString(1425)
    End If
    
    Me.cbFormatD.ListIndex = COMBO_NO_SELECTION
    
End Sub

Private Sub cbHisto_Click()
    
    Select Case Me.cbHisto.ListIndex
        Case IDX_HISTO_DIGITAL
            Me.TextHisto.MaxLength = Len(CStr(MAX_HISTO))
            Me.TextHisto.Enabled = True
            Me.LabelHisto.Enabled = True
            
            Me.LabelTempo.Enabled = True
            Me.TextTempo.Enabled = True
            Me.LabelTempoMS.Enabled = True
            
            'preselection log
            'Me.cbFormatD.ListIndex = IDX_BOOL
            
            'Me.cbFormatH.Visible = False
            'Me.LabelFormatH.Visible = False
            Me.cbFormatH.Enabled = False
            Me.LabelFormatH.Enabled = False
            Me.cbFormatH.ListIndex = COMBO_NO_SELECTION
            
        Case IDX_HISTO_ANALOG
            Me.TextHisto.MaxLength = Len(CStr(MAX_HISTO))
            Me.TextHisto.Enabled = True
            Me.LabelHisto.Enabled = True
            
            Me.LabelTempo.Enabled = True
            Me.TextTempo.Enabled = True
            Me.LabelTempoMS.Enabled = True
            
            'si format <> ana: preselection
            'If Me.cbFormatD.ListIndex = COMBO_NO_SELECTION Or Me.cbFormatD.ListIndex = IDX_BOOL Then
            '    Me.cbFormatD.ListIndex = IDX_INT
            'End If
            
            'Me.cbFormatH.Visible = True
            'Me.LabelFormatH.Visible = True
            Me.cbFormatH.Enabled = True
            Me.LabelFormatH.Enabled = True
        
        Case IDX_HISTO_SAMPLING
            Me.TextHisto.MaxLength = Len(CStr(MAX_SAMPLING))
            Me.TextHisto.Enabled = True
            Me.LabelHisto.Enabled = True
            
            Me.LabelTempo.Enabled = True
            Me.TextTempo.Enabled = True
            Me.LabelTempoMS.Enabled = True
            
            'si format <> ana: preselection
            'If Me.cbFormatD.ListIndex = COMBO_NO_SELECTION Or Me.cbFormatD.ListIndex = IDX_BOOL Then
            '    Me.cbFormatD.ListIndex = IDX_INT
            'End If
            
            'Me.cbFormatH.Visible = True
            'Me.LabelFormatH.Visible = True
            Me.cbFormatH.Enabled = True
            Me.LabelFormatH.Enabled = True
        
        Case IDX_HISTO_STATE
            Me.TextHisto.MaxLength = 0
            Me.TextHisto.Enabled = False
            Me.LabelHisto.Enabled = False
            
            Me.TextHisto.Text = ""
        
            Me.LabelTempo.Enabled = False
            Me.TextTempo.Enabled = False
            Me.LabelTempoMS.Enabled = False
            Me.TextTempo.Text = INIT_NULL_VALUE
            
            'Me.cbFormatH.Visible = False
            'Me.LabelFormatH.Visible = False
            Me.cbFormatH.Enabled = False
            Me.LabelFormatH.Enabled = False
            Me.cbFormatH.ListIndex = COMBO_NO_SELECTION
            
            Me.TextPeriode.Text = INIT_NULL_VALUE
        
        Case IDX_HISTO_RETRIEVE
            Me.TextHisto.MaxLength = 0
            Me.TextHisto.Enabled = False
            Me.LabelHisto.Enabled = False
            
            Me.TextHisto.Text = ""
            
            Me.LabelTempo.Enabled = False
            Me.TextTempo.Enabled = False
            Me.LabelTempoMS.Enabled = False
            Me.TextTempo.Text = INIT_NULL_VALUE
            
            'Me.cbFormatH.Visible = False
            'Me.LabelFormatH.Visible = False
            Me.cbFormatH.Enabled = False
            Me.LabelFormatH.Enabled = False
            Me.cbFormatH.ListIndex = COMBO_NO_SELECTION
            
            Me.TextPeriode.Text = INIT_NULL_VALUE
        
        Case IDX_HISTO_NUMBER
            Me.TextHisto.MaxLength = 0
            Me.TextHisto.Enabled = False
            Me.LabelHisto.Enabled = False
            
            Me.TextHisto.Text = ""
            
            Me.LabelTempo.Enabled = False
            Me.TextTempo.Enabled = False
            Me.LabelTempoMS.Enabled = False
            Me.TextTempo.Text = INIT_NULL_VALUE
            
            'Me.cbFormatH.Visible = False
            'Me.LabelFormatH.Visible = False
            Me.cbFormatH.Enabled = False
            Me.LabelFormatH.Enabled = False
            Me.cbFormatH.ListIndex = COMBO_NO_SELECTION
            
            Me.TextPeriode.Text = INIT_NULL_VALUE
        
        Case Else
            Me.TextHisto.MaxLength = 0
            Me.TextHisto.Enabled = False
            Me.LabelHisto.Enabled = False
            
            Me.TextHisto.Text = ""
            
            Me.LabelTempo.Enabled = False
            Me.TextTempo.Enabled = False
            Me.LabelTempoMS.Enabled = False
            Me.TextTempo.Text = INIT_NULL_VALUE
            
            'Me.cbFormatH.Visible = False
            'Me.LabelFormatH.Visible = False
            Me.cbFormatH.Enabled = False
            Me.LabelFormatH.Enabled = False
            Me.cbFormatH.ListIndex = COMBO_NO_SELECTION
            
            Me.TextPeriode.Text = INIT_NULL_VALUE
            
    End Select
    
    If Len(Me.TextHisto.Text) > Me.TextHisto.MaxLength Then
        Me.TextHisto.Text = ""
    End If
    
End Sub

Private Sub cbAddress_Click()

    'preselection pour du JBus
    If Me.CheckJBus.Value = Checked Then
        Select Case Me.cbAddress.ListIndex
            Case IDX_IO_DIGITAL
                'preselection log
                'Me.cbFormatD.ListIndex = IDX_BOOL
                Me.cbFormatD.ListIndex = COMBO_NO_SELECTION
                'Me.cbFormatD.Enabled = False
                
            Case IDX_IO_ANALOG16
                'si format <> ana: preselection
                'If Me.cbFormatD.ListIndex = COMBO_NO_SELECTION Or Me.cbFormatD.ListIndex = IDX_BOOL Then
                If Me.cbFormatD.ListIndex = COMBO_NO_SELECTION Then
                    Me.cbFormatD.ListIndex = IDX_INT
                End If
                
            Case IDX_IO_ANALOG32
                'si format <> ana: preselection
                'If Me.cbFormatD.ListIndex = COMBO_NO_SELECTION Or Me.cbFormatD.ListIndex = IDX_BOOL Then
                If Me.cbFormatD.ListIndex = COMBO_NO_SELECTION Then
                    Me.cbFormatD.ListIndex = IDX_INT
                End If
                
        End Select
    Else
        If Mid(Me.cbAddress.Text, 1, Len(CH_IODIG)) = CH_IODIG Then
            Me.cbFormatD.ListIndex = COMBO_NO_SELECTION
        End If
    End If
    
End Sub

Private Sub cbBloc_Click()
Dim szOffset As String

    If Me.cbBloc.ListIndex = COMBO_NO_BLOC Then
        Me.TextPeriode.Enabled = True
        
        Me.OptionAlert.Enabled = True
        Me.OptionHisto.Enabled = True
        Me.OptionData.Enabled = True
        
        If Me.cbTypeIO.ListIndex = TYPE_S Then
            Me.OptionSynchro.Enabled = True
        End If
        
        Me.LabelAddress.Enabled = True
        Me.cbAddress.Enabled = True
        'Me.LabelOffset.Enabled = True
        'Me.TextOffset.Enabled = True
        Me.TextOffset.Text = ""
        
        If G_szTypeEquipment = ADR_EQ_TCOMMDEV_LP _
        Or G_szTypeEquipment = ADR_EQ_TCOMMDEV_FLOCOM _
        Or G_szTypeEquipment = ADR_EQ_TCOMMDEV_TBOXLP _
        Or G_szTypeEquipment = ADR_EQ_TCOMMDEV_TBOXLP300 _
        Then
            Me.CheckJBus.Enabled = False
        Else
            If Me.cbEquipment.ListIndex <> IDX_TCOMMDEV_LP Then
                Me.CheckJBus.Enabled = True
            Else
                Me.CheckJBus.Enabled = False
            End If
        End If
        
        'disponibilite SNMP
        sAdvanceWork.bSnmpEnable = EnableCheckSNMP(G_dbProject, sDataWork.usIDEq)
    Else
        Me.TextPeriode.Enabled = False
        Me.TextPeriode.Text = sDataWork.sBlocSelectionIHM(Me.cbBloc.ListIndex - 1).ulPeriode
        
        If szBlocAddress(Me.cbBloc.ListIndex) = ADR_ALARMS Then
            Me.OptionAlert.Value = True
            Me.OptionAlert.Enabled = True
            Me.OptionData.Enabled = False
        Else
            Me.OptionData.Value = True
            Me.OptionData.Enabled = True
            Me.OptionAlert.Enabled = False
        End If
        
        Me.OptionHisto.Enabled = False
        Me.OptionSynchro.Enabled = False
        
        If Me.OptionAlert.Value = False Then
            Me.cbAddress.ListIndex = LoadAddress(sDataWork.sBlocSelectionIHM(Me.cbBloc.ListIndex - 1).szAddress, sDataWork.sBlocSelectionIHM(Me.cbBloc.ListIndex - 1).szParameters, szOffset, Me.CheckJBus, Me.cbEquipment.ListIndex)
            Me.TextOffset.Text = szOffset
            
            Me.LabelAddress.Enabled = False
            Me.cbAddress.Enabled = False
            'Me.LabelOffset.Enabled = False
            'Me.TextOffset.Enabled = False
            Me.CheckJBus.Enabled = False
        End If
        
        'disponibilite SNMP
        sAdvanceWork.bSnmpEnable = EnableCheckSNMP(G_dbProject, sDataWork.usIDEq, CLng(iBlocId(Me.cbBloc.ListIndex)))
        If sAdvanceWork.bSnmpEnable = False And sAdvanceWork.bSnmp = True Then
            sAdvanceWork.bSnmp = False
        End If
    End If
    
End Sub

Private Sub TextAlert_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextAlert, KeyAscii)
End Sub

Private Sub TextHisto_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextHisto, KeyAscii)
End Sub

Private Sub TextTempo_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextTempo, KeyAscii)
End Sub

Private Sub TextPeriode_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextPeriode, KeyAscii)
End Sub

Private Sub TextDelta_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextDelta, KeyAscii, , 0)
End Sub

Private Sub TextOffset_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextOffset, KeyAscii)
End Sub

Private Sub TextRegister_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextRegister, KeyAscii)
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
        sDataWork.ulPeriode = Me.TextPeriode.Text
        sDataWork.fDelta = Me.TextDelta.Text
        sDataWork.usPriorite = 0
        
        sDataWork.usIDBloc = iBlocId(Me.cbBloc.ListIndex)
        
        'memo du type equipement dans le champ szParameter
        'pour verifier les modif dans l'ecran equipement
        'sDataWork.szParameter = G_szTypeEquipment
        
        'adresse
        If Me.OptionAlert.Value = True Then
            'sDataWork.szAdresse = ADR_ALARMS
            sDataWork.szAdresse = CH_BRAQUET_ON & Me.TextAlert.Text & CH_BRAQUET_OFF
            
            If Me.cbBloc.ListIndex = COMBO_NO_BLOC Then
                sDataWork.szAdresse = ADR_ALARMS & sDataWork.szAdresse
            End If
            
            sDataWork.szParameter = ""
            sDataWork.usNbElt = NB_ALERT_ELEMENTS
            sDataWork.usTypeDonnees = DEVIO_DATA_CHAR
        
        ElseIf Me.OptionSynchro.Value = True Then
            sDataWork.szAdresse = ADR_SYNCHRO
            sDataWork.szParameter = ""
            sDataWork.usNbElt = 1
            sDataWork.usTypeDonnees = DEVIO_DATA_BOOL
            sDataWork.ulPeriode = INIT_NULL_VALUE
            
        ElseIf Me.OptionHisto.Value = True Then
            Select Case Me.cbHisto.ListIndex
                Case IDX_HISTO_DIGITAL
                    'sDataWork.szAdresse = ADR_HISTO_DIGITAL & CH_BRAQUET_ON & Me.TextHisto.Text & CH_BRAQUET_OFF
                    sDataWork.szAdresse = ADR_HISTO_DIGITAL & Me.TextHisto.Text
                    sDataWork.usTypeDonnees = DEVIO_DATA_BOOL
                    
                Case IDX_HISTO_ANALOG
                    'sDataWork.szAdresse = ADR_HISTO_ANALOG & CH_BRAQUET_ON & Me.TextHisto.Text & CH_BRAQUET_OFF
                    sDataWork.szAdresse = ADR_HISTO_ANALOG & Me.TextHisto.Text
                    sDataWork.usTypeDonnees = DEVIO_MAX_OBJECTS
                    
                Case IDX_HISTO_SAMPLING
                    'sDataWork.szAdresse = ADR_HISTO_SAMPLING & CH_BRAQUET_ON & Me.TextHisto.Text & CH_BRAQUET_OFF
                    sDataWork.szAdresse = ADR_HISTO_SAMPLING & Me.TextHisto.Text
                    sDataWork.usTypeDonnees = DEVIO_MAX_OBJECTS
                    
                Case IDX_HISTO_STATE
                    sDataWork.szAdresse = ADR_HISTO_STATE
                    sDataWork.usTypeDonnees = DEVIO_DATA_USHORT
                    sDataWork.ulPeriode = INIT_NULL_VALUE
                    
                Case IDX_HISTO_RETRIEVE
                    sDataWork.szAdresse = ADR_HISTO_RETRIEVE
                    sDataWork.usTypeDonnees = DEVIO_DATA_USHORT
                    sDataWork.ulPeriode = INIT_NULL_VALUE
                    
                Case IDX_HISTO_NUMBER
                    sDataWork.szAdresse = ADR_HISTO_NUMBER
                    sDataWork.usTypeDonnees = DEVIO_DATA_USHORT
                    sDataWork.ulPeriode = INIT_NULL_VALUE
                
            End Select
            
            'sDataWork.usTypeDonnees = SaveFormat(Me.cbFormatD.ListIndex)
            If sDataWork.usTypeDonnees = DEVIO_MAX_OBJECTS Then
                Select Case Me.cbFormatH.ListIndex
                    Case IDX_HISTO_LONG
                        sDataWork.usTypeDonnees = DEVIO_DATA_LONG
                    Case IDX_HISTO_ULONG
                        sDataWork.usTypeDonnees = DEVIO_DATA_ULONG
                    Case IDX_HISTO_FLOAT
                        sDataWork.usTypeDonnees = DEVIO_DATA_FLOAT
                End Select
            End If
            
            sDataWork.usNbElt = 1
            If CLng(Me.TextTempo.Text) <> 0 Then
                sDataWork.szParameter = PARAM_TBOX_HISTO & Me.TextTempo.Text
            Else
                sDataWork.szParameter = ""
            End If
            
        Else
            If sDataWork.usIDBloc = COMBO_NO_BLOC Then
                'sDataWork.szAdresse = SaveAddress(Me.CheckJBus.Value, Me.cbAddress.ListIndex) & CH_BRAQUET_ON & Me.TextRegister.Text & CH_BRAQUET_OFF
                'rajouter "[0]" a la fin des donnees unitaires
                sDataWork.szAdresse = SaveAddress(Me.CheckJBus.Value, Me.cbAddress.ListIndex) & CH_OPEN & Me.TextRegister.Text & CH_CLOSE & ADR_END_DATA_UNIT
            Else
                'sDataWork.szAdresse = CH_BRAQUET_ON & ((CLng(Me.TextRegister.Text) - CLng(Me.TextOffset.Text)) * SIZEOF_INT) & CH_BRAQUET_OFF
                sDataWork.szAdresse = CH_BRAQUET_ON & CLng(Me.TextRegister.Text) * SIZEOF_INT & CH_BRAQUET_OFF
                sDataWork.szAdresse = szBlocAddress(Me.cbBloc.ListIndex) & sDataWork.szAdresse
            End If
            
            sDataWork.szParameter = ""
            sDataWork.usNbElt = 1
            sDataWork.usTypeDonnees = SaveFormat(Me.cbFormatD.ListIndex)

        End If
        
        sDataWork.szEquationInput = ""
        sDataWork.szEquationOutput = ""
        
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

Private Sub CmdMore_Click()

    'démarrage parametrable (remis par securite)
    sCommonWork.bStart = True
    
    Call GetFormAdvancePosition(Me.Top, Me.Left, Me.Width, Me.CmdMore.Top + Me.CmdMore.Height)
    
    FormDevioAdvance.Show vbModal
    
End Sub

Private Sub Form_KeyDown(KeyCode As Integer, Shift As Integer)

    If KeyCode = vbKeyEscape Then
        CmdClose_Click
    ElseIf KeyCode = vbKeyReturn Then
        CmdOK_Click
    End If

End Sub

Private Sub Form_Load()
Dim szOffset As String
Dim iIndex As Integer

    'libelles
    DllLoadResStrings Me
    
    'init
    bOK = False
    
    'tabulations: ordonancement dans le meme ordre que les lignes
    Me.TextMnemo.TabIndex = LoadTabIndex(G_iTab, True)
    Me.TextDescription.TabIndex = LoadTabIndex(G_iTab)
    Me.cbBloc.TabIndex = LoadTabIndex(G_iTab)
    Me.TextPeriode.TabIndex = LoadTabIndex(G_iTab)
    Me.OptionAlert.TabIndex = LoadTabIndex(G_iTab)
    Me.TextAlert.TabIndex = LoadTabIndex(G_iTab)
    Me.OptionSynchro.TabIndex = LoadTabIndex(G_iTab)
    Me.OptionHisto.TabIndex = LoadTabIndex(G_iTab)
    Me.cbHisto.TabIndex = LoadTabIndex(G_iTab)
    Me.TextTempo.TabIndex = LoadTabIndex(G_iTab)
    Me.TextHisto.TabIndex = LoadTabIndex(G_iTab)
    Me.cbFormatH.TabIndex = LoadTabIndex(G_iTab)
    Me.OptionData.TabIndex = LoadTabIndex(G_iTab)
    Me.cbEquipment.TabIndex = LoadTabIndex(G_iTab)
    Me.CheckJBus.TabIndex = LoadTabIndex(G_iTab)
    Me.cbAddress.TabIndex = LoadTabIndex(G_iTab)
    Me.cbFormatD.TabIndex = LoadTabIndex(G_iTab)
    Me.TextOffset.TabIndex = LoadTabIndex(G_iTab)
    Me.TextRegister.TabIndex = LoadTabIndex(G_iTab)
    Me.TextDelta.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdMore.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdOK.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdClose.TabIndex = LoadTabIndex(G_iTab)
    
    'tailles maxi
    Me.TextDescription.MaxLength = DEVIO_LEN_OBJECT_DESCRIPTION
    Me.TextMnemo.MaxLength = DEVIO_LEN_OBJECT_NAME
    Me.TextOffset.MaxLength = Len(CStr(MAX_OFFSET))
    Me.TextRegister.MaxLength = Len(CStr(MAX_REGISTER))
    Me.TextPeriode.MaxLength = DEVIO_LEN_PERIODE
    Me.TextDelta.MaxLength = DEVIO_LEN_DELTA
    Me.TextAlert.MaxLength = Len(CStr(MAX_ALERT))
    Me.TextHisto.MaxLength = 0
    Me.TextTempo.MaxLength = LEN_TEMPO_HISTO_TBOX
    
    'remplissage de la combo des blocs
    InitComboBloc
    
    'pas d'histo en sortie
    If sDataWork.usIOType = TYPE_S Then
        Me.OptionHisto.Visible = False
        Me.FrameHisto.Enabled = False
    Else
        Me.OptionSynchro.Enabled = False
    End If
    
    'Type IO
    LoadComboIO Me.cbTypeIO
    Me.cbTypeIO.ListIndex = sDataWork.usIOType
    
    'combo histo
    Me.cbHisto.Clear
    Me.cbHisto.AddItem DllLoadResString(1453), IDX_HISTO_DIGITAL
    Me.cbHisto.AddItem DllLoadResString(1454), IDX_HISTO_ANALOG
    Me.cbHisto.AddItem DllLoadResString(1455), IDX_HISTO_SAMPLING
    Me.cbHisto.AddItem DllLoadResString(1456), IDX_HISTO_STATE
    Me.cbHisto.AddItem DllLoadResString(1457), IDX_HISTO_RETRIEVE
    Me.cbHisto.AddItem DllLoadResString(1458), IDX_HISTO_NUMBER
    
    Me.cbFormatH.Clear
    Me.cbFormatH.AddItem FORMAT_LONG, IDX_HISTO_LONG
    Me.cbFormatH.AddItem FORMAT_ULONG, IDX_HISTO_ULONG
    Me.cbFormatH.AddItem FORMAT_FLOAT, IDX_HISTO_FLOAT
    
    'chargement combo equipement
    LoadComboEquipment Me.cbEquipment
    
    'chargement du type equipement et debut parametrage adresse
    Me.cbEquipment.ListIndex = LoadEquipment(Me.CheckJBus)
    
    'force un chargement d'adresse
    CheckJBus_Click
    
    'initialisation des donnees
    If sCommonWork.bNew = True Then
        Me.TextDescription.Text = ""
        Me.TextMnemo.Text = ""
        Me.TextOffset.Text = ""
        Me.TextRegister.Text = ""
        Me.TextPeriode.Text = INIT_NULL_VALUE
        Me.TextDelta.Text = INIT_NULL_VALUE
        
        'pas de bloc
        Me.cbBloc.ListIndex = COMBO_NO_BLOC
        
        Me.TextAlert.Text = ""
        Me.TextHisto.Text = ""
        Me.TextTempo.Text = INIT_NULL_VALUE
        
        If Me.cbEquipment.ListIndex = IDX_TCOMMDEV_LP Then
            Me.CheckJBus.Value = Checked
            Me.CheckJBus.Enabled = False
        End If
        
        Call LoadComboFormat(COMBO_NO_SELECTION)
        
        'disponibilite SNMP
        sAdvanceWork.bSnmpEnable = EnableCheckSNMP(G_dbProject, sDataWork.usIDEq)
    Else
        Me.TextDescription.Text = sDataWork.szDescription
        Me.TextMnemo.Text = sDataWork.szNom
        Me.TextOffset.Text = ""
        Me.TextRegister.Text = ""
        Me.TextPeriode.Text = sDataWork.ulPeriode
        Me.TextDelta.Text = sDataWork.fDelta
        Me.TextAlert.Text = ""
        Me.TextTempo.Text = INIT_NULL_VALUE
        
        'Me.cbFormatD.ListIndex = LoadComboFormat(sDataWork.usTypeDonnees)
        
        If Mid(sDataWork.szAdresse, 1, Len(ADR_ALARMS)) = ADR_ALARMS Then
            Me.OptionAlert.Value = True
            Me.cbBloc.ListIndex = COMBO_NO_BLOC
            Me.TextAlert.Text = Mid(sDataWork.szAdresse, Len(ADR_ALARMS) + Len(CH_BRAQUET_ON) + 1, Len(sDataWork.szAdresse) - Len(ADR_ALARMS & CH_BRAQUET_ON & CH_BRAQUET_OFF))
            
        ElseIf Mid(sDataWork.szAdresse, 1, Len(ADR_SYNCHRO)) = ADR_SYNCHRO Then
            Me.OptionSynchro.Value = True
            Me.cbBloc.ListIndex = COMBO_NO_BLOC
            
        ElseIf Mid(sDataWork.szAdresse, 1, Len(ADR_HISTO_DIGITAL)) = ADR_HISTO_DIGITAL Then
            Me.OptionHisto.Value = True
            Me.cbBloc.ListIndex = COMBO_NO_BLOC
            Me.cbHisto.ListIndex = IDX_HISTO_DIGITAL
            'Me.TextHisto.Text = Mid(sDataWork.szAdresse, Len(ADR_HISTO_DIGITAL) + Len(CH_BRAQUET_ON) + 1, Len(sDataWork.szAdresse) - Len(ADR_HISTO_DIGITAL & CH_BRAQUET_ON & CH_BRAQUET_OFF))
            Me.TextHisto.Text = Mid(sDataWork.szAdresse, Len(ADR_HISTO_DIGITAL) + 1, Len(sDataWork.szAdresse) - Len(ADR_HISTO_DIGITAL))
            'Me.TextTempo.Text = Mid(sDataWork.szParameter, Len(PARAM_TBOX_HISTO) + 1)
            
        ElseIf Mid(sDataWork.szAdresse, 1, Len(ADR_HISTO_ANALOG)) = ADR_HISTO_ANALOG Then
            Me.OptionHisto.Value = True
            Me.cbBloc.ListIndex = COMBO_NO_BLOC
            Me.cbHisto.ListIndex = IDX_HISTO_ANALOG
            'Me.TextHisto.Text = Mid(sDataWork.szAdresse, Len(ADR_HISTO_ANALOG) + Len(CH_BRAQUET_ON) + 1, Len(sDataWork.szAdresse) - Len(ADR_HISTO_ANALOG & CH_BRAQUET_ON & CH_BRAQUET_OFF))
            Me.TextHisto.Text = Mid(sDataWork.szAdresse, Len(ADR_HISTO_ANALOG) + 1, Len(sDataWork.szAdresse) - Len(ADR_HISTO_ANALOG))
            'Me.TextTempo.Text = Mid(sDataWork.szParameter, Len(PARAM_TBOX_HISTO) + 1)
        
        ElseIf Mid(sDataWork.szAdresse, 1, Len(ADR_HISTO_SAMPLING)) = ADR_HISTO_SAMPLING Then
            Me.OptionHisto.Value = True
            Me.cbBloc.ListIndex = COMBO_NO_BLOC
            Me.cbHisto.ListIndex = IDX_HISTO_SAMPLING
            'Me.TextHisto.Text = Mid(sDataWork.szAdresse, Len(ADR_HISTO_SAMPLING) + Len(CH_BRAQUET_ON) + 1, Len(sDataWork.szAdresse) - Len(ADR_HISTO_SAMPLING & CH_BRAQUET_ON & CH_BRAQUET_OFF))
            Me.TextHisto.Text = Mid(sDataWork.szAdresse, Len(ADR_HISTO_SAMPLING) + 1, Len(sDataWork.szAdresse) - Len(ADR_HISTO_SAMPLING))
            'Me.TextTempo.Text = Mid(sDataWork.szParameter, Len(PARAM_TBOX_HISTO) + 1)
            
        ElseIf Mid(sDataWork.szAdresse, 1, Len(ADR_HISTO_STATE)) = ADR_HISTO_STATE Then
            Me.OptionHisto.Value = True
            Me.cbBloc.ListIndex = COMBO_NO_BLOC
            Me.cbHisto.ListIndex = IDX_HISTO_STATE
        
        ElseIf Mid(sDataWork.szAdresse, 1, Len(ADR_HISTO_RETRIEVE)) = ADR_HISTO_RETRIEVE Then
            Me.OptionHisto.Value = True
            Me.cbBloc.ListIndex = COMBO_NO_BLOC
            Me.cbHisto.ListIndex = IDX_HISTO_RETRIEVE
        
        ElseIf Mid(sDataWork.szAdresse, 1, Len(ADR_HISTO_NUMBER)) = ADR_HISTO_NUMBER Then
            Me.OptionHisto.Value = True
            Me.cbBloc.ListIndex = COMBO_NO_BLOC
            Me.cbHisto.ListIndex = IDX_HISTO_NUMBER
            
        Else
            'bloc
            'Me.cbBloc.ListIndex = iBlocIndex(sDataWork.usIDBloc)
            
            'If Me.OptionAlert.Value = False Then
                Me.cbFormatD.ListIndex = LoadComboFormat(sDataWork.usTypeDonnees)
                
                'bloc
                Me.cbBloc.ListIndex = iBlocIndex(sDataWork.usIDBloc)
                
                If sDataWork.usIDBloc <> COMBO_NO_BLOC Then
                    'recupere apres le "[" et enleve le dernier "]"
                    'Me.TextRegister.Text = Mid(sDataWork.szAdresse, 2, Len(sDataWork.szAdresse) - 2)
                    
                    'szOffset = Mid(sDataWork.szAdresse, 2, Len(sDataWork.szAdresse) - 2)
                    If szBlocAddress(Me.cbBloc.ListIndex) <> ADR_ALARMS Then
                        If Mid(sDataWork.szAdresse, 1, Len(szBlocAddress(Me.cbBloc.ListIndex))) = szBlocAddress(Me.cbBloc.ListIndex) Then
                            szOffset = Mid(sDataWork.szAdresse, Len(szBlocAddress(Me.cbBloc.ListIndex)) + 1)
                        Else
                            'szOffset = sDataWork.szAdresse
                            'adresse du bloc a peut etre ete modifiee
                            'recherche de la valeur entre crochets
                            For iIndex = Len(sDataWork.szAdresse) - 1 To 1 Step -1
                                If Mid(sDataWork.szAdresse, iIndex, 1) = CH_BRAQUET_ON Then
                                    szOffset = Mid(sDataWork.szAdresse, iIndex)
                                    Exit For
                                End If
                            Next iIndex
                        End If
                        
                        'enleve les 2 crochets
                        szOffset = Mid(szOffset, 2, Len(szOffset) - 2)
                        
                        If Me.TextOffset.Text <> "" And szOffset <> "" Then
                            'Me.TextRegister.Text = CLng(Me.TextOffset.Text) + (CLng(szOffset) / SIZEOF_INT)
                            Me.TextRegister.Text = CLng(szOffset) / SIZEOF_INT
                            If CLng(Me.TextRegister.Text) > MAX_REGISTER Then
                                MsgBox DllLoadResString(1036), vbExclamation, "Error"
                            End If
                        Else
                            Me.TextRegister.Text = ""
                        End If
                    Else
                        Me.TextAlert.Text = Mid(sDataWork.szAdresse, Len(CH_BRAQUET_ON) + 1, Len(sDataWork.szAdresse) - Len(CH_BRAQUET_ON & CH_BRAQUET_OFF))
                    End If
                    
                Else
                    Me.OptionData.Value = True
                    
                    'Me.cbAddress.ListIndex = LoadAddress(sDataWork.szAdresse, sDataWork.szParameter, szOffset, Me.CheckJBus, Me.cbEquipment.ListIndex)
                    'retirer le "[0]" de la fin
                    Me.cbAddress.ListIndex = LoadAddress(Mid(sDataWork.szAdresse, 1, Len(sDataWork.szAdresse) - Len(ADR_END_DATA_UNIT)), sDataWork.szParameter, szOffset, Me.CheckJBus, Me.cbEquipment.ListIndex)
                    
                    'Dans szOffset, il y a: 'Offset][Registre'
                    'For iIndex = 1 To Len(szOffset)
                    '    If Mid(szOffset, iIndex, 1) = CH_BRAQUET_C Then
                    '        Me.TextOffset.Text = Mid(szOffset, 1, iIndex - 1)
                    '        Me.TextRegister.Text = Mid(szOffset, iIndex + 2)
                    '       'sortie
                    '        Exit For
                    '    End If
                    'Next iIndex
                    
                    Me.TextOffset.Text = ""
                    Me.TextRegister.Text = szOffset
                    
                End If
                
                'If Me.OptionAlert.Value = True Then
                '    Me.TextAlert.Text = Mid(sDataWork.szAdresse, Len(CH_BRAQUET_ON) + 1, Len(sDataWork.szAdresse) - Len(CH_BRAQUET_ON & CH_BRAQUET_OFF))
                'End If
                
            'Else
            '    Me.TextAlert.Text = Mid(sDataWork.szAdresse, Len(CH_BRAQUET_ON) + 1, Len(sDataWork.szAdresse) - Len(CH_BRAQUET_ON & CH_BRAQUET_OFF))
            'End If
        End If
        
        'disponibilite SNMP
        sAdvanceWork.bSnmpEnable = EnableCheckSNMP(G_dbProject, sDataWork.usIDEq, CLng(sDataWork.usIDBloc))
        If sAdvanceWork.bSnmpEnable = False And sAdvanceWork.bSnmp = True Then
            sAdvanceWork.bSnmp = False
        End If
        
        If sDataWork.szParameter <> "" Then
            If Mid(sDataWork.szParameter, 1, Len(PARAM_TBOX_HISTO)) = PARAM_TBOX_HISTO Then
                Me.TextTempo.Text = Mid(sDataWork.szParameter, Len(PARAM_TBOX_HISTO) + 1)
            End If
        End If
        
        If Me.OptionHisto.Value = True Then
            Select Case sDataWork.usTypeDonnees
                Case DEVIO_DATA_LONG
                    Me.cbFormatH.ListIndex = IDX_HISTO_LONG
                Case DEVIO_DATA_ULONG
                    Me.cbFormatH.ListIndex = IDX_HISTO_ULONG
                Case DEVIO_DATA_FLOAT
                    Me.cbFormatH.ListIndex = IDX_HISTO_FLOAT
                Case Else
                    Me.cbFormatH.ListIndex = COMBO_NO_SELECTION
            End Select
        End If
        
        If Me.OptionData.Value = False Then
            Call LoadComboFormat(COMBO_NO_SELECTION)
        End If
        
    End If
    
    'modalite de la fenetre
    'SetWindowPosTOPMOST Me.hWnd
    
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
    
    ReDim iBlocId(0)
    ReDim iBlocIndex(0)
    ReDim szBlocAddress(0)
    
    Me.cbBloc.AddItem DllLoadResString(1019), COMBO_NO_BLOC
    iBlocId(COMBO_NO_BLOC) = COMBO_NO_BLOC
    iBlocIndex(COMBO_NO_BLOC) = COMBO_NO_BLOC
    szBlocAddress(COMBO_NO_BLOC) = ""
    
    If sDataWork.usNumberBloc > 0 Then
        ReDim Preserve iBlocId(sDataWork.usNumberBloc)
        'ReDim Preserve iBlocIndex(GetMaxBlocId(sDataWork))
        ReDim Preserve iBlocIndex(sDataWork.usMaxBlocId)
        ReDim Preserve szBlocAddress(sDataWork.usMaxBlocId)
        
        For iIndex = 1 To sDataWork.usNumberBloc
            Me.cbBloc.AddItem sDataWork.sBlocSelectionIHM(iIndex - 1).szMnemo, iIndex
            iBlocId(iIndex) = sDataWork.sBlocSelectionIHM(iIndex - 1).usID
            iBlocIndex(sDataWork.sBlocSelectionIHM(iIndex - 1).usID) = iIndex
            szBlocAddress(iIndex) = sDataWork.sBlocSelectionIHM(iIndex - 1).szAddress
        Next iIndex
    End If
    
End Sub

Private Function LoadComboFormat(iFormat As Integer) As Integer

    Me.cbFormatD.Clear
    Me.cbFormatD.AddItem FORMAT_SHORT, IDX_SHORT
    Me.cbFormatD.AddItem FORMAT_USHORT, IDX_USHORT
    Me.cbFormatD.AddItem FORMAT_INT, IDX_INT
    Me.cbFormatD.AddItem FORMAT_UINT, IDX_UINT
    Me.cbFormatD.AddItem FORMAT_LONG, IDX_LONG
    Me.cbFormatD.AddItem FORMAT_ULONG, IDX_ULONG
    Me.cbFormatD.AddItem FORMAT_FLOAT, IDX_FLOAT
    'Me.cbFormatD.AddItem FORMAT_BOOL, IDX_BOOL
    
    Select Case iFormat
        Case DEVIO_DATA_BOOL
            'LoadComboFormat = IDX_BOOL
            LoadComboFormat = COMBO_NO_SELECTION
        Case DEVIO_DATA_SHORT
            LoadComboFormat = IDX_SHORT
        Case DEVIO_DATA_USHORT
            LoadComboFormat = IDX_USHORT
        Case DEVIO_DATA_INT
            LoadComboFormat = IDX_INT
        Case DEVIO_DATA_UINT
            LoadComboFormat = IDX_UINT
        Case DEVIO_DATA_LONG
            LoadComboFormat = IDX_LONG
        Case DEVIO_DATA_ULONG
            LoadComboFormat = IDX_ULONG
        Case DEVIO_DATA_FLOAT
            LoadComboFormat = IDX_FLOAT
        Case Else
            LoadComboFormat = COMBO_NO_SELECTION
    End Select
    
End Function

Private Function SaveFormat(iIndex As Integer) As Integer

    Select Case iIndex
        'Case IDX_BOOL
            'SaveFormat = DEVIO_DATA_BOOL
        Case IDX_SHORT
            SaveFormat = DEVIO_DATA_SHORT
        Case IDX_USHORT
            SaveFormat = DEVIO_DATA_USHORT
        Case IDX_INT
            SaveFormat = DEVIO_DATA_INT
        Case IDX_UINT
            SaveFormat = DEVIO_DATA_UINT
        Case IDX_LONG
            SaveFormat = DEVIO_DATA_LONG
        Case IDX_ULONG
            SaveFormat = DEVIO_DATA_ULONG
        Case IDX_FLOAT
            SaveFormat = DEVIO_DATA_FLOAT
        Case COMBO_NO_SELECTION
            SaveFormat = DEVIO_DATA_BOOL
        Case Else
            SaveFormat = DEVIO_DATA_BOOL
    End Select
    
End Function

Private Function CheckData() As Boolean
Dim szMessage As String

    'init
    CheckData = True
    szMessage = ""
    
    'verification
    If Me.TextMnemo.Text = "" Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1024)
    End If
    
    If Me.OptionAlert.Value = True Then
        If CheckDecimalText(Me.TextAlert.Text) = True Then
            If CInt(Me.TextAlert.Text) > MAX_ALERT Then
                szMessage = szMessage & Chr(13) & DllLoadResString(1038) & MAX_ALERT
            End If
        Else
            szMessage = szMessage & Chr(13) & DllLoadResString(1037)
        End If
        
    ElseIf Me.OptionHisto.Value = True Then
        If Me.cbHisto.ListIndex <> COMBO_NO_SELECTION Then
            If Me.TextTempo.Enabled = True Then
                If CheckDecimalText(Me.TextTempo.Text) = False Then
                    szMessage = szMessage & Chr(13) & DllLoadResString(1041)
                Else
                    Me.TextTempo.Text = CLng(Me.TextTempo.Text)
                End If
            End If
            
            If Me.TextHisto.Enabled = True Then
                If CheckDecimalText(Me.TextHisto.Text) = True Then
                    If Me.cbHisto.ListIndex = IDX_HISTO_SAMPLING Then
                        If CLng(Me.TextHisto.Text) > MAX_SAMPLING Then
                            szMessage = szMessage & Chr(13) & DllLoadResString(1044) & MAX_SAMPLING
                        End If
                    Else
                        If CLng(Me.TextHisto.Text) > MAX_HISTO Then
                            szMessage = szMessage & Chr(13) & DllLoadResString(1044) & MAX_HISTO
                        End If
                    End If
                Else
                    szMessage = szMessage & Chr(13) & DllLoadResString(1043)
                End If
            End If
            
            'If Me.LabelFormatH.Visible = True Then
            If Me.LabelFormatH.Enabled = True Then
                If Me.cbFormatH.ListIndex = COMBO_NO_SELECTION Then
                    szMessage = szMessage & Chr(13) & DllLoadResString(1047)
                End If
            End If
            
        Else
            szMessage = szMessage & Chr(13) & DllLoadResString(1042)
        End If
        
    ElseIf Me.OptionData.Value = True Then
        If Me.cbBloc.ListIndex = COMBO_NO_BLOC Then
            CheckAddress szMessage, Me.cbAddress.ListIndex, Me.TextOffset, Me.CheckJBus.Value, False
        End If
        
        If CheckDecimalText(Me.TextRegister.Text) = False Then
            szMessage = szMessage & Chr(13) & DllLoadResString(1028)
        Else
            Me.TextRegister.Text = CLng(Me.TextRegister.Text)
            
            'PLUS DE CONTROLE SUR LA VALEUR DU REGISTRE
            'If Me.TextRegister.Text <= MAX_REGISTER Then
            '    If Me.cbBloc.ListIndex <> COMBO_NO_BLOC Then
            '        'le registre doit être superieur a l'offset
            '        If CLng(Me.TextRegister.Text) < CLng(Me.TextOffset.Text) Then
            '            If Me.CheckJBus.Value = Unchecked Then
            '                'szMessage = szMessage & Chr(13) & DllLoadResString(1031) & MAX_REGISTER & CH_CLOSE
            '                szMessage = szMessage & Chr(13) & DllLoadResString(1029) & Me.TextOffset.Text & DllLoadResString(1033) & MAX_REGISTER & CH_CLOSE
            '            Else
            '                'szMessage = szMessage & Chr(13) & DllLoadResString(1032) & MAX_REGISTER & CH_CLOSE
            '                szMessage = szMessage & Chr(13) & DllLoadResString(1029) & Me.TextOffset.Text & DllLoadResString(1033) & MAX_REGISTER & CH_CLOSE
            '            End If
            '        End If
            '    End If
            'Else
            '    If Me.cbBloc.ListIndex <> COMBO_NO_BLOC Then
            '        szMessage = szMessage & Chr(13) & DllLoadResString(1029) & Me.TextOffset.Text & DllLoadResString(1033) & MAX_REGISTER & CH_CLOSE
            '    Else
            '        szMessage = szMessage & Chr(13) & DllLoadResString(1029) & "0" & DllLoadResString(1033) & MAX_REGISTER & CH_CLOSE
            '    End If
            'End If
        End If
        
        If Me.cbFormatD.ListIndex = COMBO_NO_SELECTION Then
            If (Me.CheckJBus.Value = Checked And Me.cbAddress.ListIndex <> IDX_IO_DIGITAL) _
            Or (Me.CheckJBus.Value = Unchecked And Mid(Me.cbAddress.Text, 1, Len(CH_IOANA)) = CH_IOANA) Then
                szMessage = szMessage & Chr(13) & DllLoadResString(1046)
            End If
        End If
    
    ElseIf Me.OptionSynchro.Value = True Then
        'rien
        
    Else
        szMessage = szMessage & Chr(13) & DllLoadResString(1040)
    End If
    
    If CheckDecimalText(Me.TextPeriode.Text) = False Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1034)
    Else
        Me.TextPeriode.Text = CLng(Me.TextPeriode.Text)
    End If
    
    If CheckDecimalText(Me.TextDelta.Text) = False Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1035)
    Else
        Me.TextDelta.Text = CDbl(Me.TextDelta.Text)
    End If
    
    'affichage message d'erreur + retour
    If szMessage <> "" Then
        MsgBox szMessage, vbExclamation, DllLoadResString(1023)
        CheckData = False
    End If
    
End Function

