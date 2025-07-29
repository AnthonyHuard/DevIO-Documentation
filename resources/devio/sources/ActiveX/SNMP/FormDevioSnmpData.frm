VERSION 5.00
Begin VB.Form FormDevioSnmpData 
   BorderStyle     =   1  'Fixed Single
   Caption         =   "FormDevioSnmpData"
   ClientHeight    =   7095
   ClientLeft      =   45
   ClientTop       =   435
   ClientWidth     =   7455
   Icon            =   "FormDevioSnmpData.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   ScaleHeight     =   7095
   ScaleWidth      =   7455
   StartUpPosition =   1  'CenterOwner
   Tag             =   "1000"
   Begin VB.ComboBox cbTypeIO 
      Enabled         =   0   'False
      Height          =   315
      Left            =   5880
      Style           =   2  'Dropdown List
      TabIndex        =   35
      Top             =   960
      Width           =   1335
   End
   Begin VB.Frame Frame1 
      Caption         =   ".Elément(s)."
      Height          =   1215
      Left            =   240
      TabIndex        =   25
      Tag             =   "1014"
      Top             =   4920
      Width           =   4815
      Begin VB.CommandButton cmdHelp 
         Caption         =   "?"
         Height          =   255
         Left            =   1080
         TabIndex        =   33
         Top             =   0
         Width           =   495
      End
      Begin VB.TextBox TextElement 
         Alignment       =   1  'Right Justify
         Height          =   285
         Left            =   960
         TabIndex        =   32
         Text            =   "TextElement"
         Top             =   720
         Width           =   615
      End
      Begin VB.CheckBox CheckTable 
         Caption         =   ".Tableau."
         Height          =   255
         Left            =   240
         TabIndex        =   30
         Tag             =   "1039"
         Top             =   360
         Width           =   975
      End
      Begin VB.ComboBox cbFormat 
         Height          =   315
         Left            =   1800
         Style           =   2  'Dropdown List
         TabIndex        =   28
         Top             =   720
         Width           =   1095
      End
      Begin VB.ComboBox cbParameter 
         Height          =   315
         Left            =   3120
         Style           =   2  'Dropdown List
         TabIndex        =   26
         Top             =   720
         Width           =   1575
      End
      Begin VB.Label Label14 
         Caption         =   "Type ASN.:."
         Height          =   255
         Left            =   3120
         TabIndex        =   31
         Tag             =   "1042"
         Top             =   480
         Width           =   975
      End
      Begin VB.Label Label9 
         Caption         =   "Format.:."
         Height          =   255
         Left            =   1800
         TabIndex        =   29
         Tag             =   "1041"
         Top             =   480
         Width           =   615
      End
      Begin VB.Label Label2 
         Caption         =   "Nombre.:."
         Height          =   255
         Left            =   240
         TabIndex        =   27
         Tag             =   "1016"
         Top             =   720
         Width           =   735
      End
   End
   Begin VB.TextBox TextDelta 
      Alignment       =   1  'Right Justify
      Height          =   285
      Left            =   6120
      TabIndex        =   20
      Text            =   "TextDelta"
      Top             =   5640
      Width           =   1095
   End
   Begin VB.TextBox TextPeriode 
      Alignment       =   1  'Right Justify
      Height          =   285
      Left            =   6120
      TabIndex        =   19
      Text            =   "TextPeriode"
      Top             =   5160
      Width           =   735
   End
   Begin VB.ComboBox cbBloc 
      Height          =   315
      Left            =   1320
      Style           =   2  'Dropdown List
      TabIndex        =   10
      Top             =   1920
      Width           =   3495
   End
   Begin VB.TextBox TextMnemo 
      Height          =   285
      Left            =   1320
      TabIndex        =   8
      Text            =   "TextMnemo"
      Top             =   960
      Width           =   3495
   End
   Begin VB.CommandButton CmdMib 
      Caption         =   "..."
      Height          =   255
      Left            =   3720
      TabIndex        =   6
      Top             =   360
      Width           =   495
   End
   Begin VB.CommandButton CmdMore 
      Caption         =   ".Avancé..."
      Height          =   375
      Left            =   2760
      TabIndex        =   4
      Tag             =   "99"
      Top             =   6600
      Width           =   1335
   End
   Begin VB.TextBox TextDescription 
      Height          =   285
      Left            =   1320
      TabIndex        =   3
      Text            =   "TextDescription"
      Top             =   1440
      Width           =   5895
   End
   Begin VB.CommandButton CmdClose 
      Cancel          =   -1  'True
      Caption         =   ".Fermer"
      Height          =   375
      Left            =   5880
      TabIndex        =   1
      Tag             =   "3"
      Top             =   6600
      Width           =   1335
   End
   Begin VB.CommandButton CmdOK 
      Caption         =   ".Valider"
      Height          =   375
      Left            =   4320
      TabIndex        =   0
      Tag             =   "2"
      Top             =   6600
      Width           =   1335
   End
   Begin VB.Frame FrameOID 
      Caption         =   ".Object IDentifier (OID)."
      Height          =   2175
      Left            =   240
      TabIndex        =   5
      Tag             =   "1010"
      Top             =   2520
      Width           =   6975
      Begin VB.TextBox TextEndOID 
         Height          =   285
         Left            =   4320
         TabIndex        =   15
         Text            =   "TextEndOID"
         Top             =   960
         Width           =   2415
      End
      Begin VB.TextBox TextBeginOID 
         Alignment       =   1  'Right Justify
         Enabled         =   0   'False
         Height          =   285
         Left            =   1080
         TabIndex        =   13
         Text            =   "TextBeginOID"
         Top             =   960
         Width           =   2415
      End
      Begin VB.Label LabelOID 
         BorderStyle     =   1  'Fixed Single
         Caption         =   "LabelOID"
         Height          =   255
         Left            =   480
         TabIndex        =   24
         Top             =   1680
         Width           =   6255
      End
      Begin VB.Label Label3 
         Caption         =   "OID complet de la donnée.:."
         Height          =   255
         Left            =   240
         TabIndex        =   23
         Tag             =   "1033"
         Top             =   1440
         Width           =   2055
      End
      Begin VB.Label Label1 
         Caption         =   "OID (fin).:."
         Height          =   255
         Left            =   3960
         TabIndex        =   22
         Tag             =   "1013"
         Top             =   720
         Width           =   1095
      End
      Begin VB.Label LabelBeginOid 
         Caption         =   "Arborescence amont complémentaire.:."
         Enabled         =   0   'False
         Height          =   255
         Left            =   240
         TabIndex        =   14
         Tag             =   "1012"
         Top             =   720
         Width           =   2775
      End
      Begin VB.Label LabelBlocOID 
         BorderStyle     =   1  'Fixed Single
         Caption         =   "LabelBlocOID"
         Height          =   255
         Left            =   1080
         TabIndex        =   12
         Top             =   360
         Width           =   2415
      End
      Begin VB.Label Label12 
         Caption         =   "OID bloc.:."
         Height          =   255
         Left            =   240
         TabIndex        =   11
         Tag             =   "1011"
         Top             =   360
         Width           =   855
      End
   End
   Begin VB.Label Label15 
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
      TabIndex        =   36
      ToolTipText     =   "DevIOIESNMP"
      Top             =   6360
      Width           =   1755
   End
   Begin VB.Label Label10 
      Caption         =   "Type E/S.:."
      Height          =   255
      Left            =   5040
      TabIndex        =   34
      Tag             =   "1003"
      Top             =   960
      Width           =   855
   End
   Begin VB.Line Line1 
      X1              =   120
      X2              =   7320
      Y1              =   6360
      Y2              =   6360
   End
   Begin VB.Label Label6 
      Caption         =   " (ms)"
      Height          =   255
      Left            =   6840
      TabIndex        =   21
      Top             =   5280
      Width           =   375
   End
   Begin VB.Label Label5 
      Caption         =   "Delta.:."
      Height          =   255
      Left            =   5160
      TabIndex        =   18
      Tag             =   "1018"
      Top             =   5640
      Width           =   615
   End
   Begin VB.Label Label4 
      Caption         =   "Périodicité.:."
      Height          =   255
      Left            =   5160
      TabIndex        =   17
      Tag             =   "1017"
      Top             =   5160
      Width           =   975
   End
   Begin VB.Label Label13 
      Caption         =   "Recherche d'une donnée dans un fichier MIB.:."
      Height          =   255
      Left            =   240
      TabIndex        =   16
      Tag             =   "1001"
      Top             =   360
      Width           =   3375
   End
   Begin VB.Label Label11 
      Caption         =   "Bloc.:."
      Height          =   255
      Left            =   240
      TabIndex        =   9
      Tag             =   "1008"
      Top             =   1920
      Width           =   1095
   End
   Begin VB.Label Label8 
      Caption         =   "Mnémonique.:."
      Height          =   255
      Left            =   240
      TabIndex        =   7
      Tag             =   "1007"
      Top             =   960
      Width           =   1095
   End
   Begin VB.Label Label7 
      Caption         =   "Description.:."
      Height          =   255
      Left            =   240
      TabIndex        =   2
      Tag             =   "1009"
      Top             =   1440
      Width           =   1095
   End
End
Attribute VB_Name = "FormDevioSnmpData"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Dim bOK As Boolean

Dim iBlocId() As Integer
Dim iBlocIndex() As Integer

Dim bFormatClic As Boolean
Dim bParameterClic As Boolean
Dim bTableClic As Boolean


Private Sub cbFormat_Click()
    
    bFormatClic = True
    
    'si c'est pas la consequence d'un autre clic
    If bParameterClic = False And bTableClic = False Then
        Select Case Me.cbFormat.ListIndex
            Case IDX_STRING
                Me.CheckTable.Value = Unchecked
                Me.cbParameter.ListIndex = IDX_OCTET_STRING
                
            Case IDX_BYTE
                If Me.cbParameter.ListIndex = IDX_COUNTER64 Then
                    Me.cbParameter.ListIndex = COMBO_NO_SELECTION
                End If
                
            Case IDX_CHAR
                If Me.cbParameter.ListIndex = IDX_COUNTER64 Then
                    Me.cbParameter.ListIndex = COMBO_NO_SELECTION
                End If
                
            Case IDX_UCHAR
                If Me.cbParameter.ListIndex = IDX_COUNTER64 Then
                    Me.cbParameter.ListIndex = COMBO_NO_SELECTION
                End If
                
            Case IDX_SHORT
                Me.CheckTable.Value = Unchecked
                
                If Me.cbParameter.ListIndex = IDX_COUNTER64 _
                Or Me.cbParameter.ListIndex = IDX_OCTET_STRING _
                Or Me.cbParameter.ListIndex = IDX_BITS _
                Or Me.cbParameter.ListIndex = IDX_SEQUENCE _
                Or Me.cbParameter.ListIndex = IDX_IPADDRESS _
                Or Me.cbParameter.ListIndex = IDX_OPAQUE _
                Then
                    Me.cbParameter.ListIndex = COMBO_NO_SELECTION
                End If
                
            Case IDX_USHORT
                Me.CheckTable.Value = Unchecked
                
                If Me.cbParameter.ListIndex = IDX_COUNTER64 _
                Or Me.cbParameter.ListIndex = IDX_OCTET_STRING _
                Or Me.cbParameter.ListIndex = IDX_BITS _
                Or Me.cbParameter.ListIndex = IDX_SEQUENCE _
                Or Me.cbParameter.ListIndex = IDX_IPADDRESS _
                Or Me.cbParameter.ListIndex = IDX_OPAQUE _
                Then
                    Me.cbParameter.ListIndex = COMBO_NO_SELECTION
                End If
                
            Case IDX_INT
                Me.CheckTable.Value = Unchecked
                
                If Me.cbParameter.ListIndex = IDX_COUNTER64 _
                Or Me.cbParameter.ListIndex = IDX_OCTET_STRING _
                Or Me.cbParameter.ListIndex = IDX_BITS _
                Or Me.cbParameter.ListIndex = IDX_SEQUENCE _
                Or Me.cbParameter.ListIndex = IDX_IPADDRESS _
                Or Me.cbParameter.ListIndex = IDX_OPAQUE _
                Then
                    Me.cbParameter.ListIndex = COMBO_NO_SELECTION
                End If
                
            Case IDX_UINT
                Me.CheckTable.Value = Unchecked
                
                If Me.cbParameter.ListIndex = IDX_COUNTER64 _
                Or Me.cbParameter.ListIndex = IDX_OCTET_STRING _
                Or Me.cbParameter.ListIndex = IDX_BITS _
                Or Me.cbParameter.ListIndex = IDX_SEQUENCE _
                Or Me.cbParameter.ListIndex = IDX_IPADDRESS _
                Or Me.cbParameter.ListIndex = IDX_OPAQUE _
                Then
                    Me.cbParameter.ListIndex = COMBO_NO_SELECTION
                End If
                
            Case IDX_LONG
                Me.CheckTable.Value = Unchecked
                
                If Me.cbParameter.ListIndex = IDX_COUNTER64 _
                Or Me.cbParameter.ListIndex = IDX_OCTET_STRING _
                Or Me.cbParameter.ListIndex = IDX_BITS _
                Or Me.cbParameter.ListIndex = IDX_SEQUENCE _
                Or Me.cbParameter.ListIndex = IDX_IPADDRESS _
                Or Me.cbParameter.ListIndex = IDX_OPAQUE _
                Then
                    Me.cbParameter.ListIndex = COMBO_NO_SELECTION
                End If
                
            Case IDX_ULONG
                
            Case IDX_FLOAT
                Me.CheckTable.Value = Unchecked
                Me.cbParameter.ListIndex = IDX_OCTET_STRING
                
                
            Case IDX_DOUBLE
                Me.CheckTable.Value = Unchecked
                Me.cbParameter.ListIndex = IDX_OCTET_STRING
                
            Case IDX_BOOL
                Me.CheckTable.Value = Unchecked
                
                If Me.cbParameter.ListIndex = IDX_COUNTER64 _
                Or Me.cbParameter.ListIndex = IDX_OCTET_STRING _
                Or Me.cbParameter.ListIndex = IDX_BITS _
                Or Me.cbParameter.ListIndex = IDX_SEQUENCE _
                Or Me.cbParameter.ListIndex = IDX_IPADDRESS _
                Or Me.cbParameter.ListIndex = IDX_OPAQUE _
                Then
                    Me.cbParameter.ListIndex = COMBO_NO_SELECTION
                End If
                
        End Select
    End If
    
    bFormatClic = False
    
End Sub

Private Sub cbParameter_Click()

    bParameterClic = True
    
    'si c'est pas la consequence d'un autre clic
    If bFormatClic = False And bTableClic = False Then
        Select Case Me.cbParameter.ListIndex
            Case IDX_OCTET_STRING
            
                Select Case Me.cbFormat.ListIndex
                    Case IDX_STRING
                        Me.cbFormat.ListIndex = COMBO_NO_SELECTION
                        Me.CheckTable.Value = Unchecked
                    Case IDX_BYTE
                        Me.CheckTable.Value = Checked
                    Case IDX_CHAR
                        Me.CheckTable.Value = Checked
                    Case IDX_UCHAR
                        Me.CheckTable.Value = Checked
                    Case IDX_SHORT
                        Me.cbFormat.ListIndex = COMBO_NO_SELECTION
                        Me.CheckTable.Value = Unchecked
                    Case IDX_USHORT
                        Me.cbFormat.ListIndex = COMBO_NO_SELECTION
                        Me.CheckTable.Value = Unchecked
                    Case IDX_INT
                        Me.cbFormat.ListIndex = COMBO_NO_SELECTION
                        Me.CheckTable.Value = Unchecked
                    Case IDX_UINT
                        Me.cbFormat.ListIndex = COMBO_NO_SELECTION
                        Me.CheckTable.Value = Unchecked
                    Case IDX_LONG
                        Me.cbFormat.ListIndex = COMBO_NO_SELECTION
                        Me.CheckTable.Value = Unchecked
                    Case IDX_ULONG
                        Me.cbFormat.ListIndex = COMBO_NO_SELECTION
                        Me.CheckTable.Value = Unchecked
                    Case IDX_FLOAT
                        Me.CheckTable.Value = Unchecked
                    Case IDX_DOUBLE
                        Me.CheckTable.Value = Unchecked
                    Case IDX_BOOL
                        Me.cbFormat.ListIndex = COMBO_NO_SELECTION
                End Select
                
            Case IDX_INTEGER32
                Me.CheckTable.Value = Unchecked
                
                If Me.cbFormat.ListIndex = IDX_STRING Or Me.cbFormat.ListIndex = IDX_FLOAT Or Me.cbFormat.ListIndex = IDX_DOUBLE Then
                    Me.cbFormat.ListIndex = COMBO_NO_SELECTION
                End If
                
            Case IDX_UNSIGNED32
                Me.CheckTable.Value = Unchecked
                
                If Me.cbFormat.ListIndex = IDX_STRING Or Me.cbFormat.ListIndex = IDX_FLOAT Or Me.cbFormat.ListIndex = IDX_DOUBLE Then
                    Me.cbFormat.ListIndex = COMBO_NO_SELECTION
                End If
            
            Case IDX_COUNTER32
                Me.CheckTable.Value = Unchecked
            
                If Me.cbFormat.ListIndex = IDX_STRING Or Me.cbFormat.ListIndex = IDX_FLOAT Or Me.cbFormat.ListIndex = IDX_DOUBLE Then
                    Me.cbFormat.ListIndex = COMBO_NO_SELECTION
                End If
            
            Case IDX_COUNTER64
                Me.CheckTable.Value = Checked
                Me.cbFormat.ListIndex = IDX_ULONG
                Me.TextElement.Text = ELEMENT_COUNTER64
            
            Case IDX_GAUGE32
                Me.CheckTable.Value = Unchecked
            
                If Me.cbFormat.ListIndex = IDX_STRING Or Me.cbFormat.ListIndex = IDX_FLOAT Or Me.cbFormat.ListIndex = IDX_DOUBLE Then
                    Me.cbFormat.ListIndex = COMBO_NO_SELECTION
                End If
            
            Case IDX_IPADDRESS
                Me.CheckTable.Value = Checked
            
                If Me.cbFormat.ListIndex = IDX_STRING Or Me.cbFormat.ListIndex = IDX_SHORT Or Me.cbFormat.ListIndex = IDX_USHORT Or Me.cbFormat.ListIndex = IDX_INT Or Me.cbFormat.ListIndex = IDX_UINT Or Me.cbFormat.ListIndex = IDX_LONG Or Me.cbFormat.ListIndex = IDX_ULONG Then
                    Me.cbFormat.ListIndex = COMBO_NO_SELECTION
                End If
            
            Case IDX_TIMETICKS
                Me.CheckTable.Value = Unchecked
            
                If Me.cbFormat.ListIndex = IDX_STRING Or Me.cbFormat.ListIndex = IDX_FLOAT Or Me.cbFormat.ListIndex = IDX_DOUBLE Then
                    Me.cbFormat.ListIndex = COMBO_NO_SELECTION
                End If
            
            Case IDX_OPAQUE
                Me.CheckTable.Value = Checked
            
                If Me.cbFormat.ListIndex = IDX_STRING Or Me.cbFormat.ListIndex = IDX_SHORT Or Me.cbFormat.ListIndex = IDX_USHORT Or Me.cbFormat.ListIndex = IDX_INT Or Me.cbFormat.ListIndex = IDX_UINT Or Me.cbFormat.ListIndex = IDX_LONG Or Me.cbFormat.ListIndex = IDX_ULONG Then
                    Me.cbFormat.ListIndex = COMBO_NO_SELECTION
                End If
            
            Case IDX_SEQUENCE
                Me.CheckTable.Value = Checked
            
                If Me.cbFormat.ListIndex = IDX_STRING Or Me.cbFormat.ListIndex = IDX_SHORT Or Me.cbFormat.ListIndex = IDX_USHORT Or Me.cbFormat.ListIndex = IDX_INT Or Me.cbFormat.ListIndex = IDX_UINT Or Me.cbFormat.ListIndex = IDX_LONG Or Me.cbFormat.ListIndex = IDX_ULONG Then
                    Me.cbFormat.ListIndex = COMBO_NO_SELECTION
                End If
            
            Case IDX_BITS
                Me.CheckTable.Value = Checked
                
                If Me.cbFormat.ListIndex = IDX_STRING Or Me.cbFormat.ListIndex = IDX_SHORT Or Me.cbFormat.ListIndex = IDX_USHORT Or Me.cbFormat.ListIndex = IDX_INT Or Me.cbFormat.ListIndex = IDX_UINT Or Me.cbFormat.ListIndex = IDX_LONG Or Me.cbFormat.ListIndex = IDX_ULONG Then
                    Me.cbFormat.ListIndex = COMBO_NO_SELECTION
                End If
        
        End Select
    End If
    
    bParameterClic = False
    
End Sub

Private Sub CheckTable_Click()
    
    bTableClic = True
    
    'si c'est pas la consequence d'un autre clic
    If bParameterClic = False And bFormatClic = False Then
        If Me.CheckTable.Value = Unchecked Then
            Me.TextElement.Text = SIMPLE_ELEMENT
            
            If Me.cbParameter.ListIndex = IDX_COUNTER64 _
            Or Me.cbParameter.ListIndex = IDX_OCTET_STRING _
            Or Me.cbParameter.ListIndex = IDX_BITS _
            Or Me.cbParameter.ListIndex = IDX_SEQUENCE _
            Or Me.cbParameter.ListIndex = IDX_IPADDRESS _
            Or Me.cbParameter.ListIndex = IDX_OPAQUE _
            Then
                Me.cbParameter.ListIndex = COMBO_NO_SELECTION
            End If
            
        Else
            
            If Me.cbParameter.ListIndex = IDX_INTEGER32 _
            Or Me.cbParameter.ListIndex = IDX_UNSIGNED32 _
            Or Me.cbParameter.ListIndex = IDX_COUNTER32 _
            Or Me.cbParameter.ListIndex = IDX_GAUGE32 _
            Or Me.cbParameter.ListIndex = IDX_TIMETICKS _
            Then
                Me.cbParameter.ListIndex = COMBO_NO_SELECTION
            End If
            
            Select Case Me.cbFormat.ListIndex
                Case IDX_STRING
                    Me.cbFormat.ListIndex = COMBO_NO_SELECTION
                Case IDX_BYTE
                    'rien
                Case IDX_CHAR
                    'rien
                Case IDX_UCHAR
                    'rien
                Case IDX_SHORT
                    Me.cbFormat.ListIndex = COMBO_NO_SELECTION
                Case IDX_USHORT
                    Me.cbFormat.ListIndex = COMBO_NO_SELECTION
                Case IDX_INT
                    Me.cbFormat.ListIndex = COMBO_NO_SELECTION
                Case IDX_UINT
                    Me.cbFormat.ListIndex = COMBO_NO_SELECTION
                Case IDX_LONG
                    Me.cbFormat.ListIndex = COMBO_NO_SELECTION
                Case IDX_ULONG
                    Me.TextElement.Text = ELEMENT_COUNTER64
                    Me.cbParameter.ListIndex = IDX_COUNTER64
                    
                Case IDX_FLOAT
                    Me.cbFormat.ListIndex = COMBO_NO_SELECTION
                Case IDX_DOUBLE
                    Me.cbFormat.ListIndex = COMBO_NO_SELECTION
                Case IDX_BOOL
                    Me.cbFormat.ListIndex = COMBO_NO_SELECTION
            End Select
            
        End If
    End If
    
    bTableClic = False
    
End Sub

Private Sub cbBloc_Click()

    If Me.cbBloc.ListIndex = COMBO_NO_BLOC Then
        Me.LabelBlocOID.Caption = ""
        
        Me.TextPeriode.Enabled = True
        
        sAdvanceWork.bSnmpEnable = EnableCheckSNMP(G_dbProject, sDataWork.usIDEq)
    Else
        Me.LabelBlocOID.Caption = sDataWork.sBlocSelectionIHM(Me.cbBloc.ListIndex - 1).szAddress
        
        Me.TextPeriode.Enabled = False
        Me.TextPeriode.Text = sDataWork.sBlocSelectionIHM(Me.cbBloc.ListIndex - 1).ulPeriode
        
        sAdvanceWork.bSnmpEnable = EnableCheckSNMP(G_dbProject, sDataWork.usIDEq, CLng(iBlocId(Me.cbBloc.ListIndex)))
        If sAdvanceWork.bSnmpEnable = False And sAdvanceWork.bSnmp = True Then
            sAdvanceWork.bSnmp = False
        End If
    End If
    
    Me.LabelOID.Caption = Me.LabelBlocOID.Caption & Me.TextBeginOID.Text & Me.TextEndOID.Text
    
End Sub

Private Sub cmdHelp_Click()
Dim szMessage As String

    szMessage = _
    DllLoadResString(1051) _
        & Chr(13) & DllLoadResString(1056) & SIMPLE_ELEMENT _
        & Chr(13) & DllLoadResString(1057) & FORMAT_BYTE & ", " & FORMAT_CHAR & ", " & FORMAT_UCHAR & ", " & FORMAT_SHORT & ", " & FORMAT_USHORT & ", " & FORMAT_INT & ", " & FORMAT_UINT & ", " & FORMAT_LONG & ", " & FORMAT_ULONG _
        & Chr(13) & DllLoadResString(1058) & MIB_TYPE_INTEGER32 & ", " & MIB_TYPE_UNSIGNED32 & ", " & MIB_TYPE_COUNTER32 & ", " & MIB_TYPE_GAUGE32 & ", " & MIB_TYPE_TIMETICKS
        
    szMessage = szMessage & Chr(13) & Chr(13)
    
    szMessage = szMessage & DllLoadResString(1052) _
        & Chr(13) & DllLoadResString(1056) & SIMPLE_ELEMENT _
        & Chr(13) & DllLoadResString(1057) & FORMAT_FLOAT & ", " & FORMAT_DOUBLE _
        & Chr(13) & DllLoadResString(1058) & MIB_TYPE_OCTET_STRING
        
    szMessage = szMessage & Chr(13) & Chr(13)
    
    szMessage = szMessage & DllLoadResString(1053) _
        & Chr(13) & DllLoadResString(1056) & DllLoadResString(1059) _
        & Chr(13) & DllLoadResString(1057) & FORMAT_STRING _
        & Chr(13) & DllLoadResString(1058) & MIB_TYPE_OCTET_STRING _
        
    szMessage = szMessage & Chr(13) & Chr(13)
    
    szMessage = szMessage & DllLoadResString(1054) _
        & Chr(13) & DllLoadResString(1056) & DllLoadResString(1059) _
        & Chr(13) & DllLoadResString(1057) & FORMAT_BYTE & ", " & FORMAT_CHAR & ", " & FORMAT_UCHAR _
        & Chr(13) & DllLoadResString(1058) & MIB_TYPE_IPADDRESS & ", " & MIB_TYPE_OPAQUE & ", " & MIB_TYPE_SEQUENCE & ", " & MIB_TYPE_BITS _
        
    szMessage = szMessage & Chr(13) & Chr(13)
    
    szMessage = szMessage & DllLoadResString(1055) & Chr(13) & DllLoadResString(1060) _
        & Chr(13) & DllLoadResString(1056) & ELEMENT_COUNTER64 _
        & Chr(13) & DllLoadResString(1057) & FORMAT_ULONG _
        & Chr(13) & DllLoadResString(1058) & MIB_TYPE_COUNTER64

    MsgBox szMessage, vbInformation, DllLoadResString(1050)
    
End Sub

Private Sub TextBeginOID_Change()
    Me.LabelOID.Caption = Me.LabelBlocOID.Caption & Me.TextBeginOID.Text & Me.TextEndOID.Text
End Sub

Private Sub TextEndOID_Change()
    Me.LabelOID.Caption = Me.LabelBlocOID.Caption & Me.TextBeginOID.Text & Me.TextEndOID.Text
End Sub

Private Sub TextElement_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextElement, KeyAscii)
End Sub

Private Sub TextPeriode_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextPeriode, KeyAscii)
End Sub

Private Sub TextDelta_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextDelta, KeyAscii, , 0)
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
        sDataWork.szAdresse = Me.TextBeginOID.Text & Me.TextEndOID.Text
        sDataWork.ulPeriode = Me.TextPeriode.Text
        sDataWork.fDelta = Me.TextDelta.Text
        sDataWork.usIDBloc = iBlocId(Me.cbBloc.ListIndex)
        sDataWork.usPriorite = 0
        
        sDataWork.szEquationInput = ""
        sDataWork.szEquationOutput = ""
        
        'sDataWork.usIOType = Me.cbTypeIO.ListIndex
        
        sDataWork.usNbElt = CInt(Me.TextElement.Text)
        ValidFormat
        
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
    
    'quelque soit la valeur de SNMP, ce parametre n'a pas de sens pour SNMP
    'sAdvanceWork.bSNMP = False
    
End Sub

Private Sub CmdMib_Click()

    'init
    G_sDataSelected.iWaitIO = sDataWork.usIOType
    G_sDataSelected.bValid = False
    G_sDataSelected.iNumberElement = 0
    G_sDataSelected.szName = ""
    G_sDataSelected.szOID = ""
    G_sDataSelected.szDescription = ""
    G_sDataSelected.iIO = NUM_ICO_FOLDER
    G_sDataSelected.iType = COMBO_NO_SELECTION
    G_sDataSelected.iParameters = COMBO_NO_SELECTION
    
    'charge fenetre
    FormDevioSnmpMib.Show vbModal
    
    If G_sDataSelected.bValid = True Then
        'complément d'adresse actif
        Me.LabelBeginOid.Enabled = True
        Me.TextBeginOID.Enabled = True
        
        'par defaut: element inconnu
        Me.CheckTable.Value = Unchecked
        Me.cbFormat.ListIndex = COMBO_NO_SELECTION
        Me.cbParameter.ListIndex = COMBO_NO_SELECTION
        Me.TextElement.Text = ""
        
        Me.TextMnemo.Text = G_sDataSelected.szName
        Me.TextDescription.Text = G_sDataSelected.szDescription
        Me.TextEndOID.Text = G_sDataSelected.szOID
        Me.TextElement.Text = G_sDataSelected.iNumberElement
        
        Select Case G_sDataSelected.iType
            Case DEVIO_DATA_BOOL
                Me.cbFormat.ListIndex = IDX_BOOL
            Case DEVIO_DATA_BYTE
                Me.cbFormat.ListIndex = IDX_BYTE
            Case DEVIO_DATA_UCHAR
                Me.cbFormat.ListIndex = IDX_UCHAR
            Case DEVIO_DATA_CHAR
                Me.cbFormat.ListIndex = IDX_CHAR
            Case DEVIO_DATA_USHORT
                Me.cbFormat.ListIndex = IDX_USHORT
            Case DEVIO_DATA_SHORT
                Me.cbFormat.ListIndex = IDX_SHORT
            Case DEVIO_DATA_UINT
                Me.cbFormat.ListIndex = IDX_UINT
            Case DEVIO_DATA_INT
                Me.cbFormat.ListIndex = IDX_INT
            Case DEVIO_DATA_ULONG
                Me.cbFormat.ListIndex = IDX_ULONG
            Case DEVIO_DATA_LONG
                Me.cbFormat.ListIndex = IDX_LONG
            Case DEVIO_DATA_FLOAT
                Me.cbFormat.ListIndex = IDX_FLOAT
            Case DEVIO_DATA_DOUBLE
                Me.cbFormat.ListIndex = IDX_DOUBLE
            Case DEVIO_DATA_STRING
                Me.cbFormat.ListIndex = IDX_STRING
            Case Else
                Me.cbFormat.ListIndex = COMBO_NO_SELECTION
        End Select
        
        Me.cbParameter.ListIndex = G_sDataSelected.iParameters
        
        Select Case Me.cbParameter.ListIndex
            Case IDX_OCTET_STRING
                Me.CheckTable.Value = Checked
            Case IDX_INTEGER32
                Me.CheckTable.Value = Unchecked
            Case IDX_UNSIGNED32
                Me.CheckTable.Value = Unchecked
            Case IDX_COUNTER32
                Me.CheckTable.Value = Unchecked
            Case IDX_COUNTER64
                Me.CheckTable.Value = Checked
            Case IDX_GAUGE32
                Me.CheckTable.Value = Unchecked
            Case IDX_IPADDRESS
                Me.CheckTable.Value = Checked
            Case IDX_TIMETICKS
                Me.CheckTable.Value = Unchecked
            Case IDX_OPAQUE
                Me.CheckTable.Value = Checked
            Case IDX_SEQUENCE
                Me.CheckTable.Value = Checked
            Case IDX_BITS
                Me.CheckTable.Value = Unchecked
        End Select
       
    End If
    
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
    bFormatClic = False
    bParameterClic = False
    bTableClic = False
    
    'tabulations: ordonancement dans le meme ordre que les lignes
    Me.CmdMib.TabIndex = LoadTabIndex(G_iTab, True)
    Me.TextMnemo.TabIndex = LoadTabIndex(G_iTab)
    Me.TextDescription.TabIndex = LoadTabIndex(G_iTab)
    Me.cbBloc.TabIndex = LoadTabIndex(G_iTab)
    Me.TextBeginOID.TabIndex = LoadTabIndex(G_iTab)
    Me.TextEndOID.TabIndex = LoadTabIndex(G_iTab)
    Me.CheckTable.TabIndex = LoadTabIndex(G_iTab)
    Me.TextElement.TabIndex = LoadTabIndex(G_iTab)
    Me.cbFormat.TabIndex = LoadTabIndex(G_iTab)
    Me.cbParameter.TabIndex = LoadTabIndex(G_iTab)
    Me.TextPeriode.TabIndex = LoadTabIndex(G_iTab)
    Me.TextDelta.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdMore.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdOK.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdClose.TabIndex = LoadTabIndex(G_iTab)
    
    'tailles maxi
    Me.TextDescription.MaxLength = DEVIO_LEN_OBJECT_DESCRIPTION
    Me.TextMnemo.MaxLength = DEVIO_LEN_OBJECT_NAME
    Me.TextBeginOID.MaxLength = DEVIO_LEN_ADDRESS
    Me.TextEndOID.MaxLength = DEVIO_LEN_ADDRESS
    Me.TextPeriode.MaxLength = DEVIO_LEN_PERIODE
    Me.TextDelta.MaxLength = DEVIO_LEN_DELTA
    Me.TextElement.MaxLength = DEVIO_LEN_ELEMENT
    
    'remplissage des combos
    InitComboBloc
    InitFormat
    
    'initialisation des donnees
    If sCommonWork.bNew = True Then
        Me.TextDescription.Text = ""
        Me.TextMnemo.Text = ""
        Me.TextBeginOID.Text = ""
        Me.TextEndOID.Text = ""
        Me.TextElement.Text = SIMPLE_ELEMENT
        Me.TextPeriode.Text = INIT_NULL_VALUE
        Me.TextDelta.Text = INIT_NULL_VALUE
        Me.CheckTable.Value = Unchecked
        
        sAdvanceWork.bSnmpEnable = EnableCheckSNMP(G_dbProject, sDataWork.usIDEq)
    Else
        Me.TextDescription.Text = sDataWork.szDescription
        Me.TextMnemo.Text = sDataWork.szNom
        Me.TextBeginOID.Text = ""
        Me.TextEndOID = sDataWork.szAdresse
        Me.TextPeriode.Text = sDataWork.ulPeriode
        Me.TextDelta.Text = sDataWork.fDelta
        LoadFormat sDataWork.usTypeDonnees, sDataWork.usNbElt, sDataWork.szParameter
    End If
    
    'type IO
    Me.cbTypeIO.ListIndex = sDataWork.usIOType
    
    'bloc
    Me.cbBloc.ListIndex = iBlocIndex(sDataWork.usIDBloc)
    
    'modalite de la fenetre
    'SetWindowPosTOPMOST Me.hWnd
    
    'si modif interdite
    If sCommonWork.bCancel = True Then
        Me.CmdOK.Enabled = False
    End If
    
End Sub

Private Sub Form_Unload(Cancel As Integer)
'Dim sTemp As S_IHM_DATA

    If bOK = False Then
        'pas d'enregistrement a faire
        sCommonWork.bCancel = True
        'apres le 1er enregistrement, ce n'est plus un nouvel enregistrement (fenetre conserve les donnees)
        sCommonWork.bNew = False
        
        '"memset" de la struct
        'DefaultDataStruct sTemp
        'sTemp.usIDDonnees
        'sTemp.usIDEq
        'sTemp.usPriorite = 0
        'sDataWork = sTemp
    End If

End Sub

Private Sub InitComboBloc()
Dim iIndex As Integer

    Me.cbBloc.Clear
    
    ReDim iBlocId(1)
    ReDim iBlocIndex(1)
    
    Me.cbBloc.AddItem DllLoadResString(1019), COMBO_NO_BLOC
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

Private Sub InitFormat()

    'Type IO
    Me.cbTypeIO.Clear
    Me.cbTypeIO.AddItem DllLoadResString(90), TYPE_E
    Me.cbTypeIO.AddItem DllLoadResString(91), TYPE_S
    Me.cbTypeIO.AddItem DllLoadResString(92), TYPE_ES

    'type de données
    Me.cbFormat.Clear
    Me.cbFormat.AddItem FORMAT_STRING, IDX_STRING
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
    Me.cbFormat.AddItem FORMAT_BOOL, IDX_BOOL
    
    'parametres
    Me.cbParameter.Clear
    Me.cbParameter.AddItem MIB_TYPE_OCTET_STRING, IDX_OCTET_STRING
    Me.cbParameter.AddItem MIB_TYPE_INTEGER32, IDX_INTEGER32
    Me.cbParameter.AddItem MIB_TYPE_UNSIGNED32, IDX_UNSIGNED32
    Me.cbParameter.AddItem MIB_TYPE_COUNTER32, IDX_COUNTER32
    Me.cbParameter.AddItem MIB_TYPE_COUNTER64, IDX_COUNTER64
    Me.cbParameter.AddItem MIB_TYPE_GAUGE32, IDX_GAUGE32
    Me.cbParameter.AddItem MIB_TYPE_IPADDRESS, IDX_IPADDRESS
    Me.cbParameter.AddItem MIB_TYPE_TIMETICKS, IDX_TIMETICKS
    Me.cbParameter.AddItem MIB_TYPE_OPAQUE, IDX_OPAQUE
    Me.cbParameter.AddItem MIB_TYPE_SEQUENCE, IDX_SEQUENCE
    Me.cbParameter.AddItem MIB_TYPE_BITS, IDX_BITS

End Sub

Private Function LoadFormat(iFormat As Integer, iNumberElement As Integer, szParameters As String)

    Me.TextElement.Text = CStr(iNumberElement)
    
    If szParameters = ASN_OCTET_STRING Then
        Me.cbParameter.ListIndex = IDX_OCTET_STRING
        
        If iFormat = DEVIO_DATA_STRING Or iFormat = DEVIO_DATA_FLOAT Or iFormat = DEVIO_DATA_DOUBLE Then
            Me.CheckTable.Value = Unchecked
        Else
            Me.CheckTable.Value = Checked
        End If
        
    ElseIf szParameters = ASN_INTEGER32 Then
        Me.cbParameter.ListIndex = IDX_INTEGER32
        Me.CheckTable.Value = Unchecked
    ElseIf szParameters = ASN_UNSIGNED32 Then
        Me.cbParameter.ListIndex = IDX_UNSIGNED32
        Me.CheckTable.Value = Unchecked
    ElseIf szParameters = ASN_COUNTER32 Then
        Me.cbParameter.ListIndex = IDX_COUNTER32
        Me.CheckTable.Value = Unchecked
    ElseIf szParameters = ASN_COUNTER64 Then
        Me.cbParameter.ListIndex = IDX_COUNTER64
        Me.CheckTable.Value = Checked
    ElseIf szParameters = ASN_GAUGE32 Then
        Me.cbParameter.ListIndex = IDX_GAUGE32
        Me.CheckTable.Value = Unchecked
    ElseIf szParameters = ASN_IPADDRESS Then
        Me.cbParameter.ListIndex = IDX_IPADDRESS
        Me.CheckTable.Value = Checked
    ElseIf szParameters = ASN_TIMETICKS Then
        Me.cbParameter.ListIndex = IDX_TIMETICKS
        Me.CheckTable.Value = Unchecked
    ElseIf szParameters = ASN_OPAQUE Then
        Me.cbParameter.ListIndex = IDX_OPAQUE
        Me.CheckTable.Value = Checked
    ElseIf szParameters = ASN_SEQUENCE Then
        Me.cbParameter.ListIndex = IDX_SEQUENCE
        Me.CheckTable.Value = Checked
    ElseIf szParameters = ASN_BITS Then
        Me.cbParameter.ListIndex = IDX_BITS
        Me.CheckTable.Value = Checked
    Else
        Me.cbParameter.ListIndex = COMBO_NO_SELECTION
    End If
    
    Select Case iFormat
        Case DEVIO_DATA_STRING
            Me.cbFormat.ListIndex = IDX_STRING
        Case DEVIO_DATA_BYTE
            Me.cbFormat.ListIndex = IDX_BYTE
        Case DEVIO_DATA_CHAR
            Me.cbFormat.ListIndex = IDX_CHAR
        Case DEVIO_DATA_UCHAR
            Me.cbFormat.ListIndex = IDX_UCHAR
        Case DEVIO_DATA_USHORT
            Me.cbFormat.ListIndex = IDX_USHORT
        Case DEVIO_DATA_SHORT
            Me.cbFormat.ListIndex = IDX_SHORT
        Case DEVIO_DATA_UINT
            Me.cbFormat.ListIndex = IDX_UINT
        Case DEVIO_DATA_INT
            Me.cbFormat.ListIndex = IDX_INT
        Case DEVIO_DATA_ULONG
            Me.cbFormat.ListIndex = IDX_ULONG
        Case DEVIO_DATA_LONG
            Me.cbFormat.ListIndex = IDX_LONG
        Case DEVIO_DATA_FLOAT
            Me.cbFormat.ListIndex = IDX_FLOAT
        Case DEVIO_DATA_DOUBLE
            Me.cbFormat.ListIndex = IDX_DOUBLE
        Case DEVIO_DATA_BOOL
            Me.cbFormat.ListIndex = IDX_BOOL
        Case Else
            Me.cbFormat.ListIndex = COMBO_NO_SELECTION
    End Select
    
End Function

Private Sub ValidFormat()

    Select Case Me.cbFormat.ListIndex
        Case IDX_STRING
            sDataWork.usTypeDonnees = DEVIO_DATA_STRING
        Case IDX_BYTE
            sDataWork.usTypeDonnees = DEVIO_DATA_BYTE
        Case IDX_CHAR
            sDataWork.usTypeDonnees = DEVIO_DATA_CHAR
        Case IDX_UCHAR
            sDataWork.usTypeDonnees = DEVIO_DATA_UCHAR
        Case IDX_SHORT
            sDataWork.usTypeDonnees = DEVIO_DATA_SHORT
        Case IDX_USHORT
            sDataWork.usTypeDonnees = DEVIO_DATA_USHORT
        Case IDX_INT
            sDataWork.usTypeDonnees = DEVIO_DATA_INT
        Case IDX_UINT
            sDataWork.usTypeDonnees = DEVIO_DATA_UINT
        Case IDX_LONG
            sDataWork.usTypeDonnees = DEVIO_DATA_LONG
        Case IDX_ULONG
            sDataWork.usTypeDonnees = DEVIO_DATA_ULONG
        Case IDX_FLOAT
            sDataWork.usTypeDonnees = DEVIO_DATA_FLOAT
        Case IDX_DOUBLE
            sDataWork.usTypeDonnees = DEVIO_DATA_DOUBLE
        Case IDX_BOOL
            sDataWork.usTypeDonnees = DEVIO_DATA_BOOL
    End Select

    Select Case Me.cbParameter.ListIndex
        Case IDX_OCTET_STRING
            sDataWork.szParameter = ASN_OCTET_STRING
        Case IDX_INTEGER32
            sDataWork.szParameter = ASN_INTEGER32
        Case IDX_UNSIGNED32
            sDataWork.szParameter = ASN_UNSIGNED32
        Case IDX_COUNTER32
            sDataWork.szParameter = ASN_COUNTER32
        Case IDX_COUNTER64
            sDataWork.szParameter = ASN_COUNTER64
        Case IDX_GAUGE32
            sDataWork.szParameter = ASN_GAUGE32
        Case IDX_IPADDRESS
            sDataWork.szParameter = ASN_IPADDRESS
        Case IDX_TIMETICKS
            sDataWork.szParameter = ASN_TIMETICKS
        Case IDX_OPAQUE
            sDataWork.szParameter = ASN_OPAQUE
        Case IDX_SEQUENCE
            sDataWork.szParameter = ASN_SEQUENCE
        Case IDX_BITS
            sDataWork.szParameter = ASN_BITS
    End Select
    
End Sub

Private Function CheckData() As Boolean
Dim szMessage As String

    'init
    CheckData = True
    szMessage = ""
    
    'verification
    If Me.TextMnemo.Text = "" Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1024)
    End If
    
    If Me.TextBeginOID.Text = "" And Me.TextEndOID.Text = "" Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1025)
    End If
    
    If (Len(Me.TextBeginOID.Text) + Len(Me.TextEndOID.Text)) > DEVIO_LEN_ADDRESS Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1026) & DEVIO_LEN_ADDRESS & DllLoadResString(1027)
    End If
    
    If CheckDecimalText(Me.TextElement.Text) = False Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1036)
    Else
        Me.TextElement.Text = CInt(Me.TextElement.Text)
        
        If Me.TextElement.Text = "0" _
        Or (Me.CheckTable.Value = Unchecked And Me.TextElement.Text <> SIMPLE_ELEMENT And Me.cbFormat.ListIndex <> IDX_STRING) _
        Or (Me.cbParameter.ListIndex = IDX_COUNTER64 And Me.TextElement.Text <> ELEMENT_COUNTER64) Then
            szMessage = szMessage & Chr(13) & DllLoadResString(1036)
        End If
    End If
    
    If Me.cbFormat.ListIndex = COMBO_NO_SELECTION Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1037)
    End If
    
    If Me.cbParameter.ListIndex = COMBO_NO_SELECTION Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1038)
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
