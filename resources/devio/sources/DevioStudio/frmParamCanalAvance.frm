VERSION 5.00
Begin VB.Form frmParamCanalAvance 
   BorderStyle     =   3  'Fixed Dialog
   Caption         =   "param avances"
   ClientHeight    =   5925
   ClientLeft      =   45
   ClientTop       =   330
   ClientWidth     =   8700
   Icon            =   "frmParamCanalAvance.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   LockControls    =   -1  'True
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   5925
   ScaleWidth      =   8700
   ShowInTaskbar   =   0   'False
   StartUpPosition =   2  'CenterScreen
   Tag             =   "5393"
   Visible         =   0   'False
   Begin VB.TextBox chEvtChar 
      Height          =   285
      Left            =   7650
      MaxLength       =   3
      TabIndex        =   26
      Top             =   4365
      Width           =   645
   End
   Begin VB.TextBox chEofChar 
      Height          =   285
      Left            =   5589
      MaxLength       =   3
      TabIndex        =   24
      Top             =   4365
      Width           =   645
   End
   Begin VB.TextBox chErrorChar 
      Height          =   285
      Left            =   3528
      MaxLength       =   3
      TabIndex        =   23
      Top             =   4365
      Width           =   645
   End
   Begin VB.TextBox chXoffLimit 
      Height          =   285
      Left            =   7110
      MaxLength       =   5
      TabIndex        =   20
      Top             =   1245
      Width           =   1260
   End
   Begin VB.TextBox chXonLimit 
      Height          =   285
      Left            =   3420
      MaxLength       =   5
      TabIndex        =   19
      Top             =   1215
      Width           =   1260
   End
   Begin VB.TextBox chXoffChar 
      Height          =   285
      Left            =   7110
      MaxLength       =   3
      TabIndex        =   16
      Top             =   3330
      Width           =   1260
   End
   Begin VB.TextBox chXonChar 
      Height          =   285
      Left            =   3420
      MaxLength       =   3
      TabIndex        =   15
      Top             =   3300
      Width           =   1260
   End
   Begin VB.ComboBox ComboDtrFlowControl 
      Height          =   315
      Left            =   6360
      Style           =   2  'Dropdown List
      TabIndex        =   12
      Top             =   255
      Width           =   2190
   End
   Begin VB.CheckBox CheckNull 
      Caption         =   "Null"
      Height          =   345
      Left            =   375
      TabIndex        =   10
      Tag             =   "5600"
      Top             =   4590
      Width           =   3045
   End
   Begin VB.CheckBox CheckErrorChar 
      Caption         =   "ErrorChar"
      Height          =   345
      Left            =   375
      TabIndex        =   9
      Tag             =   "5596"
      Top             =   4050
      Width           =   3045
   End
   Begin VB.CheckBox CheckInXonXoff 
      Caption         =   "InXonXoff"
      Height          =   345
      Left            =   375
      TabIndex        =   8
      Tag             =   "5595"
      Top             =   3525
      Width           =   3045
   End
   Begin VB.CheckBox CheckOutXonXoff 
      Caption         =   "OutXonXoff"
      Height          =   345
      Left            =   360
      TabIndex        =   7
      Tag             =   "5592"
      Top             =   2970
      Width           =   3045
   End
   Begin VB.CheckBox CheckTxContinueOnXoff 
      Caption         =   "TxContinueOnXoff"
      Height          =   345
      Left            =   375
      TabIndex        =   6
      Tag             =   "5591"
      Top             =   2460
      Width           =   3045
   End
   Begin VB.CheckBox CheckDsrSensitive 
      Caption         =   "DsrSensitive"
      Height          =   345
      Left            =   375
      TabIndex        =   5
      Tag             =   "5590"
      Top             =   1920
      Width           =   3045
   End
   Begin VB.CheckBox CheckDsrFlowControl 
      Caption         =   "DsrFlowControl"
      Height          =   345
      Left            =   375
      TabIndex        =   4
      Tag             =   "5589"
      Top             =   1395
      Width           =   3045
   End
   Begin VB.ComboBox ComboRtsControl 
      Height          =   315
      Left            =   2155
      Style           =   2  'Dropdown List
      TabIndex        =   3
      Top             =   255
      Width           =   2190
   End
   Begin VB.CheckBox CheckCtsFlowControl 
      Caption         =   "CtsFlowControl"
      Height          =   345
      Left            =   375
      TabIndex        =   2
      Tag             =   "5586"
      Top             =   855
      Width           =   3045
   End
   Begin VB.CommandButton BtAnnuler 
      Caption         =   "Annuler"
      Height          =   375
      Left            =   7020
      TabIndex        =   1
      Tag             =   "5018"
      Top             =   5295
      Width           =   1455
   End
   Begin VB.CommandButton BtValider 
      Caption         =   "Valider"
      Height          =   375
      Left            =   5445
      TabIndex        =   0
      Tag             =   "5017"
      Top             =   5295
      Width           =   1455
   End
   Begin VB.Label Label9 
      Caption         =   "EvtChar"
      Height          =   315
      Left            =   6477
      TabIndex        =   27
      Tag             =   "5599"
      Top             =   4365
      Width           =   930
   End
   Begin VB.Label Label8 
      Caption         =   "EofChar"
      Height          =   315
      Left            =   4416
      TabIndex        =   25
      Tag             =   "5598"
      Top             =   4365
      Width           =   930
   End
   Begin VB.Label Label7 
      Caption         =   "ErrorChar"
      Height          =   315
      Left            =   2025
      TabIndex        =   22
      Tag             =   "5597"
      Top             =   4365
      Width           =   1260
   End
   Begin VB.Label Label6 
      Caption         =   "XoffLimit"
      Height          =   315
      Left            =   5715
      TabIndex        =   21
      Tag             =   "5588"
      Top             =   1200
      Width           =   1260
   End
   Begin VB.Label Label5 
      Caption         =   "XonLimit"
      Height          =   315
      Left            =   2025
      TabIndex        =   18
      Tag             =   "5587"
      Top             =   1200
      Width           =   1260
   End
   Begin VB.Label Label4 
      Caption         =   "XoffChar"
      Height          =   315
      Left            =   5715
      TabIndex        =   17
      Tag             =   "5594"
      Top             =   3330
      Width           =   1260
   End
   Begin VB.Label Label3 
      Caption         =   "XonChar"
      Height          =   315
      Left            =   2025
      TabIndex        =   14
      Tag             =   "5593"
      Top             =   3285
      Width           =   1260
   End
   Begin VB.Label Label2 
      Caption         =   "DtrFlowControl"
      Height          =   270
      Left            =   4610
      TabIndex        =   13
      Tag             =   "5585"
      Top             =   255
      Width           =   1485
   End
   Begin VB.Label Label1 
      Caption         =   "RtsControl"
      Height          =   270
      Left            =   405
      TabIndex        =   11
      Tag             =   "5584"
      Top             =   255
      Width           =   1485
   End
End
Attribute VB_Name = "frmParamCanalAvance"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit
Private Sub BtAnnuler_Click()
    Unload Me
End Sub

Private Sub BtValider_Click()
    G_ParamCanalAvance.bCtsFlowControl = Me.CheckCtsFlowControl.Value
    G_ParamCanalAvance.bDsrFlowControl = Me.CheckDsrFlowControl.Value
    G_ParamCanalAvance.bDsrSensitivity = Me.CheckDsrSensitive.Value
    G_ParamCanalAvance.bErrorChar = Me.CheckErrorChar.Value
    G_ParamCanalAvance.bInXonXoff = Me.CheckInXonXoff.Value
    G_ParamCanalAvance.bNull = Me.CheckNull.Value
    G_ParamCanalAvance.bOutXonXoff = Me.CheckOutXonXoff.Value
    Select Case Me.ComboDtrFlowControl.Text
        Case DllLoadResString(CLng(5417))
            G_ParamCanalAvance.byDtrFlowControl = CONTROL_DISABLE
        Case DllLoadResString(CLng(5418))
            G_ParamCanalAvance.byDtrFlowControl = CONTROL_ENABLE
        Case DllLoadResString(CLng(5419))
            G_ParamCanalAvance.byDtrFlowControl = CONTROL_HANDSHAKE
    End Select
    If (Me.chEofChar.Text = CHAINE_VIDE) Then
        Me.chEofChar.Text = CStr(DEF_EOFCHAR)
    End If
    G_ParamCanalAvance.byEofChar = CByte(Me.chEofChar.Text)
    If (Me.chErrorChar.Text = CHAINE_VIDE) Then
        Me.chErrorChar.Text = CStr(DEF_ERRORCHAR)
    End If
    G_ParamCanalAvance.byErrorChar = CByte(Me.chErrorChar.Text)
    If (Me.chEvtChar.Text = CHAINE_VIDE) Then
        Me.chEvtChar.Text = CStr(DEF_EVTCHAR)
    End If
    G_ParamCanalAvance.byEvtChar = CByte(Me.chEvtChar.Text)
    Select Case Me.ComboRtsControl.Text
        Case DllLoadResString(CLng(5417))
            G_ParamCanalAvance.byRtsControl = CONTROL_DISABLE
        Case DllLoadResString(CLng(5418))
            G_ParamCanalAvance.byRtsControl = CONTROL_ENABLE
        Case DllLoadResString(CLng(5419))
            G_ParamCanalAvance.byRtsControl = CONTROL_HANDSHAKE
        Case DllLoadResString(CLng(5420))
            G_ParamCanalAvance.byRtsControl = CONTROL_TOGGLE
    End Select
    If (Me.chXoffChar.Text = CHAINE_VIDE) Then
        Me.chXoffChar.Text = CStr(DEF_XOFFCHAR)
    End If
    G_ParamCanalAvance.byXoffChar = CByte(Me.chXoffChar.Text)
    If (Me.chXonChar.Text = CHAINE_VIDE) Then
        Me.chXonChar.Text = CStr(DEF_XONCHAR)
    End If
    G_ParamCanalAvance.byXonChar = CByte(Me.chXonChar.Text)
    G_ParamCanalAvance.TXContinueOnXoff = Me.CheckTxContinueOnXoff.Value
    If (Me.chXoffLimit.Text = CHAINE_VIDE) Then
        Me.chXoffLimit.Text = CStr(DEF_XOFFLIMIT)
    End If
    G_ParamCanalAvance.usXoffLimit = CLng(Me.chXoffLimit.Text)
    If (Me.chXonLimit.Text = CHAINE_VIDE) Then
        Me.chXonLimit.Text = CStr(DEF_XONLIMIT)
    End If
    G_ParamCanalAvance.usXonLimit = CLng(Me.chXonLimit.Text)
    Unload Me
End Sub

Private Sub chEofChar_Change()
Dim lng As Integer
Dim chTmp As String
Dim bCaracInterdit As Boolean
Dim i As Integer
Dim c As String

    ' si pas chaine vide
    If (chEofChar.Text <> CHAINE_VIDE) Then
        'verifier que le carac saisie est un numerique (0 à 9)
        lng = Len(chEofChar.Text)
        chTmp = chEofChar.Text
        For i = 1 To lng
            c = Mid(chTmp, i, 1)
            If (c < "0") Or (c > "9") Then
                'carac
                bCaracInterdit = True
            End If
        Next i
        If (bCaracInterdit) Then
            chEofChar.Text = CStr(DEF_EOFCHAR)
        Else
            If (chEofChar.Text > 255) Then
                chEofChar.Text = CStr(DEF_EOFCHAR)
            End If
        End If
    End If

End Sub

Private Sub chErrorChar_Change()
Dim lng As Integer
Dim chTmp As String
Dim bCaracInterdit As Boolean
Dim i As Integer
Dim c As String

    ' si pas chaine vide
    If (chErrorChar.Text <> CHAINE_VIDE) Then
        'verifier que le carac saisie est un numerique (0 à 9)
        lng = Len(chErrorChar.Text)
        chTmp = chErrorChar.Text
        For i = 1 To lng
            c = Mid(chTmp, i, 1)
            If (c < "0") Or (c > "9") Then
                'carac
                bCaracInterdit = True
            End If
        Next i
        If (bCaracInterdit) Then
            chErrorChar.Text = CStr(DEF_ERRORCHAR)
        Else
            If (chErrorChar.Text > 255) Then
                chErrorChar.Text = CStr(DEF_ERRORCHAR)
            End If
        End If
    End If

End Sub

Private Sub chEvtChar_Change()
Dim lng As Integer
Dim chTmp As String
Dim bCaracInterdit As Boolean
Dim i As Integer
Dim c As String

    ' si pas chaine vide
    If (chEvtChar.Text <> CHAINE_VIDE) Then
        'verifier que le carac saisie est un numerique (0 à 9)
        lng = Len(chEvtChar.Text)
        chTmp = chEvtChar.Text
        For i = 1 To lng
            c = Mid(chTmp, i, 1)
            If (c < "0") Or (c > "9") Then
                'carac
                bCaracInterdit = True
            End If
        Next i
        If (bCaracInterdit) Then
            chEvtChar.Text = CStr(DEF_EVTCHAR)
        Else
            If (chEvtChar.Text > 255) Then
                chEvtChar.Text = CStr(DEF_EVTCHAR)
            End If
        End If
    End If

End Sub

Private Sub chXoffChar_Change()
Dim lng As Integer
Dim chTmp As String
Dim bCaracInterdit As Boolean
Dim i As Integer
Dim c As String

    ' si pas chaine vide
    If (chXoffChar.Text <> CHAINE_VIDE) Then
        'verifier que le carac saisie est un numerique (0 à 9)
        lng = Len(chXoffChar.Text)
        chTmp = chXoffChar.Text
        For i = 1 To lng
            c = Mid(chTmp, i, 1)
            If (c < "0") Or (c > "9") Then
                'carac
                bCaracInterdit = True
            End If
        Next i
        If (bCaracInterdit) Then
            chXoffChar.Text = CStr(DEF_XOFFCHAR)
        Else
            If (chXoffChar.Text > 255) Then
                chXoffChar.Text = CStr(DEF_XOFFCHAR)
            End If
        End If
    End If

End Sub

Private Sub chXoffLimit_Change()
Dim lng As Integer
Dim chTmp As String
Dim bCaracInterdit As Boolean
Dim i As Integer
Dim c As String

    ' si pas chaine vide
    If (chXoffLimit.Text <> CHAINE_VIDE) Then
        'verifier que le carac saisie est un numerique (0 à 9)
        lng = Len(chXoffLimit.Text)
        chTmp = chXoffLimit.Text
        For i = 1 To lng
            c = Mid(chTmp, i, 1)
            If (c < "0") Or (c > "9") Then
                'carac
                bCaracInterdit = True
            End If
        Next i
        If (bCaracInterdit) Then
            chXoffLimit.Text = CStr(DEF_XOFFLIMIT)
        Else
            If (chXoffLimit.Text > 65535) Then
                chXoffLimit.Text = CStr(DEF_XOFFLIMIT)
            End If
        End If
    End If

End Sub

Private Sub chXonChar_Change()
Dim lng As Integer
Dim chTmp As String
Dim bCaracInterdit As Boolean
Dim i As Integer
Dim c As String

    ' si pas chaine vide
    If (chXonChar.Text <> CHAINE_VIDE) Then
        'verifier que le carac saisie est un numerique (0 à 9)
        lng = Len(chXonChar.Text)
        chTmp = chXonChar.Text
        For i = 1 To lng
            c = Mid(chTmp, i, 1)
            If (c < "0") Or (c > "9") Then
                'carac
                bCaracInterdit = True
            End If
        Next i
        If (bCaracInterdit) Then
            chXonChar.Text = CStr(DEF_XONCHAR)
        Else
            If (chXonChar.Text > 255) Then
                chXonChar.Text = CStr(DEF_XONCHAR)
            End If
        End If
    End If
End Sub

Private Sub chXonLimit_Change()
Dim lng As Integer
Dim chTmp As String
Dim bCaracInterdit As Boolean
Dim i As Integer
Dim c As String

    ' si pas chaine vide
    If (chXonLimit.Text <> CHAINE_VIDE) Then
        'verifier que le carac saisie est un numerique (0 à 9)
        lng = Len(chXonLimit.Text)
        chTmp = chXonLimit.Text
        For i = 1 To lng
            c = Mid(chTmp, i, 1)
            If (c < "0") Or (c > "9") Then
                'carac
                bCaracInterdit = True
            End If
        Next i
        If (bCaracInterdit) Then
            chXonLimit.Text = CStr(DEF_XONLIMIT)
        Else
            If (chXonLimit.Text > 65535) Then
                chXonLimit.Text = CStr(DEF_XONLIMIT)
            End If
        End If
    End If

End Sub

Private Sub Form_KeyDown(KeyCode As Integer, Shift As Integer)
    'si c'est la touche ECHAP on ferme la fenetre
    If (KeyCode = vbKeyEscape) Then
        Unload Me
    End If
    If (KeyCode = vbKeyReturn) Then
        'si version exploitation modif impossible
        If (G_usFctDevioStudio <> FCT_EXPLOITATION) Then
            If (BtValider.Enabled = True) Then
                BtValider_Click
            End If
        End If
    
    End If
End Sub

Private Sub Form_Load()
Dim imgX
    'association de l'icone avec celui de l'arbre
    Set imgX = imIcones.Item(5)
    Me.Icon = imgX.Picture
    DllLoadResStrings Me
    'init comboi RTS
    ComboRtsControl.AddItem DllLoadResString(CLng(5417))
    ComboRtsControl.AddItem DllLoadResString(CLng(5418))
    ComboRtsControl.AddItem DllLoadResString(CLng(5419))
    ComboRtsControl.AddItem DllLoadResString(CLng(5420))
    'init combo DTR
    ComboDtrFlowControl.AddItem DllLoadResString(CLng(5417))
    ComboDtrFlowControl.AddItem DllLoadResString(CLng(5418))
    ComboDtrFlowControl.AddItem DllLoadResString(CLng(5419))
    
    Call RenseigneChamps
    
End Sub

Private Sub RenseigneChamps()
    If (G_ParamCanalAvance.bCtsFlowControl) Then
        Me.CheckCtsFlowControl.Value = 1
    Else
        Me.CheckCtsFlowControl.Value = 0
    End If
    If (G_ParamCanalAvance.bDsrFlowControl) Then
        Me.CheckDsrFlowControl.Value = 1
    Else
        Me.CheckDsrFlowControl.Value = 0
    End If
    If (G_ParamCanalAvance.bDsrSensitivity) Then
        Me.CheckDsrSensitive.Value = 1
    Else
        Me.CheckDsrSensitive.Value = 0
    End If
    If (G_ParamCanalAvance.bErrorChar) Then
        Me.CheckErrorChar.Value = 1
    Else
        Me.CheckErrorChar.Value = 0
    End If
    If (G_ParamCanalAvance.bInXonXoff) Then
        Me.CheckInXonXoff.Value = 1
    Else
        Me.CheckInXonXoff.Value = 0
    End If
    If (G_ParamCanalAvance.bNull) Then
        Me.CheckNull.Value = 1
    Else
        Me.CheckNull.Value = 0
    End If
    If (G_ParamCanalAvance.bOutXonXoff) Then
        Me.CheckOutXonXoff.Value = 1
    Else
        Me.CheckOutXonXoff.Value = 0
    End If
    Select Case G_ParamCanalAvance.byDtrFlowControl
        Case CONTROL_DISABLE
            Me.ComboDtrFlowControl.Text = DllLoadResString(CLng(5417))
        Case CONTROL_ENABLE
            Me.ComboDtrFlowControl.Text = DllLoadResString(CLng(5418))
        Case CONTROL_HANDSHAKE
            Me.ComboDtrFlowControl.Text = DllLoadResString(CLng(5419))
    End Select
    Me.chEofChar.Text = CStr(G_ParamCanalAvance.byEofChar)
    
    Me.chErrorChar.Text = CStr(G_ParamCanalAvance.byErrorChar)
    
    Me.chEvtChar.Text = CStr(G_ParamCanalAvance.byEvtChar)
    
    Select Case G_ParamCanalAvance.byRtsControl
        Case CONTROL_DISABLE
            Me.ComboRtsControl.Text = DllLoadResString(CLng(5417))
        Case CONTROL_ENABLE
            Me.ComboRtsControl.Text = DllLoadResString(CLng(5418))
        Case CONTROL_HANDSHAKE
            Me.ComboRtsControl.Text = DllLoadResString(CLng(5419))
        Case CONTROL_TOGGLE
            Me.ComboRtsControl.Text = DllLoadResString(CLng(5420))
    End Select
    
    Me.chXoffChar.Text = CStr(G_ParamCanalAvance.byXoffChar)
    
    Me.chXonChar.Text = CStr(G_ParamCanalAvance.byXonChar)
    
    If (G_ParamCanalAvance.TXContinueOnXoff) Then
        Me.CheckTxContinueOnXoff.Value = 1
    Else
        Me.CheckTxContinueOnXoff.Value = 0
    End If
    
    Me.chXoffLimit.Text = CStr(G_ParamCanalAvance.usXoffLimit)
    
    Me.chXonLimit.Text = CStr(G_ParamCanalAvance.usXonLimit)

End Sub
