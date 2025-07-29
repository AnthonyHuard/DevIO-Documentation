VERSION 5.00
Begin VB.Form FormDevioTboxBloc 
   BorderStyle     =   1  'Fixed Single
   Caption         =   "FormDevioTboxBloc"
   ClientHeight    =   5055
   ClientLeft      =   45
   ClientTop       =   435
   ClientWidth     =   7455
   Icon            =   "FormDevioTboxBloc.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   ScaleHeight     =   5055
   ScaleWidth      =   7455
   StartUpPosition =   1  'CenterOwner
   Tag             =   "1300"
   Begin VB.CheckBox CheckWrite 
      Caption         =   "Ecriture.unitaire"
      Height          =   255
      Left            =   3360
      TabIndex        =   23
      Tag             =   "1313"
      Top             =   1320
      Width           =   1455
   End
   Begin VB.CheckBox CheckAlert 
      Caption         =   ".Alerte."
      Height          =   255
      Left            =   240
      TabIndex        =   21
      Tag             =   "1302"
      Top             =   1800
      Width           =   975
   End
   Begin VB.ComboBox cbTypeIO 
      Height          =   315
      Left            =   5880
      Style           =   2  'Dropdown List
      TabIndex        =   10
      Top             =   360
      Width           =   1335
   End
   Begin VB.Frame FrameAddress 
      Caption         =   "FrameAddress"
      Height          =   1815
      Left            =   360
      TabIndex        =   9
      Tag             =   "1410"
      Top             =   2160
      Width           =   6855
      Begin VB.TextBox TextRegister 
         Alignment       =   1  'Right Justify
         Height          =   285
         Left            =   3840
         TabIndex        =   20
         Text            =   "TextRegister"
         Top             =   1320
         Visible         =   0   'False
         Width           =   615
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
      Begin VB.ComboBox cbEquipment 
         Enabled         =   0   'False
         Height          =   315
         Left            =   1920
         Style           =   2  'Dropdown List
         TabIndex        =   16
         Top             =   360
         Width           =   1455
      End
      Begin VB.TextBox TextOffset 
         Alignment       =   1  'Right Justify
         Height          =   285
         Left            =   1920
         TabIndex        =   15
         Text            =   "TextOffset"
         Top             =   1320
         Width           =   615
      End
      Begin VB.ComboBox cbAddress 
         Height          =   315
         Left            =   1920
         Style           =   2  'Dropdown List
         TabIndex        =   12
         Top             =   840
         Width           =   4575
      End
      Begin VB.Label LabelRegistre 
         Caption         =   "Registre.:."
         Height          =   255
         Left            =   3000
         TabIndex        =   19
         Tag             =   "1429"
         Top             =   1320
         Visible         =   0   'False
         Width           =   855
      End
      Begin VB.Label LabelFamily 
         Caption         =   "Famille d'équipement.:."
         Height          =   255
         Left            =   240
         TabIndex        =   17
         Tag             =   "1414"
         Top             =   360
         Width           =   1695
      End
      Begin VB.Label LabelOffset 
         Caption         =   "LabelOffset"
         Height          =   255
         Left            =   240
         TabIndex        =   14
         Top             =   1320
         Width           =   1335
      End
      Begin VB.Label LabelAddress 
         Caption         =   "LabelAddress"
         Height          =   255
         Left            =   240
         TabIndex        =   13
         Tag             =   "1415"
         Top             =   840
         Width           =   1335
      End
   End
   Begin VB.TextBox TextPeriode 
      Alignment       =   1  'Right Justify
      Height          =   285
      Left            =   1320
      TabIndex        =   8
      Text            =   "TextPeriode"
      Top             =   1320
      Width           =   735
   End
   Begin VB.CommandButton CmdOK 
      Caption         =   ".Valider"
      Height          =   375
      Left            =   4320
      TabIndex        =   6
      Tag             =   "2"
      Top             =   4560
      Width           =   1335
   End
   Begin VB.CommandButton CmdClose 
      Cancel          =   -1  'True
      Caption         =   ".Fermer"
      Height          =   375
      Left            =   5880
      TabIndex        =   5
      Tag             =   "3"
      Top             =   4560
      Width           =   1335
   End
   Begin VB.CommandButton CmdMore 
      Caption         =   ".Avancé..."
      Height          =   375
      Left            =   2760
      TabIndex        =   4
      Tag             =   "99"
      Top             =   4560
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
   Begin VB.Label Label9 
      Alignment       =   1  'Right Justify
      AutoSize        =   -1  'True
      Caption         =   "ms"
      Height          =   195
      Left            =   2040
      TabIndex        =   22
      Top             =   1440
      Width           =   255
   End
   Begin VB.Line Line1 
      X1              =   120
      X2              =   7320
      Y1              =   4320
      Y2              =   4320
   End
   Begin VB.Image Image1 
      Height          =   555
      Left            =   120
      Picture         =   "FormDevioTboxBloc.frx":030A
      Top             =   4320
      Width           =   1815
   End
   Begin VB.Label LabelTypeIO 
      Caption         =   "Type E/S.:."
      Height          =   255
      Left            =   5040
      TabIndex        =   11
      Tag             =   "1307"
      Top             =   360
      Width           =   855
   End
   Begin VB.Label Label3 
      Caption         =   "Périodicité.:."
      Height          =   255
      Left            =   240
      TabIndex        =   7
      Tag             =   "1303"
      Top             =   1320
      Width           =   975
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
Attribute VB_Name = "FormDevioTboxBloc"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit


Dim bOK As Boolean


Private Sub cbTypeIO_Click()
    
    Select Case Me.cbTypeIO.ListIndex
        Case TYPE_E
            Me.CheckWrite.Enabled = False
        Case TYPE_S
            Me.CheckWrite.Enabled = True
        Case TYPE_ES
            Me.CheckWrite.Enabled = True
        Case Else
            Me.CheckWrite.Enabled = True
    End Select
    
End Sub

Private Sub CheckAlert_Click()

    If Me.CheckAlert.Value = Checked Then
        Me.FrameAddress.Enabled = False
    Else
        Me.FrameAddress.Enabled = True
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
    
End Sub

Private Sub CmdClose_Click()
    
    'ferme fenetre
    Unload Me
    
End Sub

Private Sub CmdMore_Click()

    'démarrage non parametrable (remis par securite)
    sCommonWork.bStart = False
    
    Call GetFormAdvancePosition(Me.Top, Me.Left, Me.Width, Me.CmdMore.Top + Me.CmdMore.Height)
    
    FormDevioAdvance.Show vbModal
    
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
        sBlocWork.usIOType = Me.cbTypeIO.ListIndex
        
        'memo du type equipement dans le champ szParameter
        'pour verifier les modif dans l'ecran equipement
        'sBlocWork.szParameter = G_szTypeEquipment
        If Me.CheckWrite.Value = Checked Then
            If Me.cbTypeIO.ListIndex <> TYPE_E Then
                sBlocWork.szParameter = SINGLE_WRITE_PARAMETER
            Else
                sBlocWork.szParameter = ""
            End If
        Else
            sBlocWork.szParameter = ""
        End If
        
        'enregistrement adresse
        'sBlocWork.szAdresse = SaveAddress(Me.CheckJBus.Value, Me.cbAddress.ListIndex) & CH_BRAQUET_ON & Me.TextOffset.Text & CH_BRAQUET_OFF
        
        If Me.CheckAlert.Value = Unchecked Then
            sBlocWork.szAdresse = SaveAddress(Me.CheckJBus.Value, Me.cbAddress.ListIndex) & CH_OPEN & Me.TextOffset.Text & CH_CLOSE
        Else
            sBlocWork.szAdresse = ADR_ALARMS
        End If
        
        'positionne la validation
        bOK = True
        
        'ferme fenetre
        Unload Me
    End If
    
End Sub

Private Sub TextPeriode_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextPeriode, KeyAscii)
End Sub

Private Sub TextOffset_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextOffset, KeyAscii)
End Sub

Private Sub TextRegister_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextRegister, KeyAscii)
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

    'libelles
    DllLoadResStrings Me
    
    'init
    bOK = False
    
    'tabulations: ordonancement dans le meme ordre que les lignes
    Me.TextMnemo.TabIndex = LoadTabIndex(G_iTab, True)
    Me.cbTypeIO.TabIndex = LoadTabIndex(G_iTab)
    Me.TextDescription.TabIndex = LoadTabIndex(G_iTab)
    Me.TextPeriode.TabIndex = LoadTabIndex(G_iTab)
    Me.CheckWrite.TabIndex = LoadTabIndex(G_iTab)
    Me.CheckAlert.TabIndex = LoadTabIndex(G_iTab)
    Me.cbEquipment.TabIndex = LoadTabIndex(G_iTab)
    Me.CheckJBus.TabIndex = LoadTabIndex(G_iTab)
    Me.cbAddress.TabIndex = LoadTabIndex(G_iTab)
    Me.TextOffset.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdMore.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdOK.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdClose.TabIndex = LoadTabIndex(G_iTab)
    
    'tailles maxi
    Me.TextDescription.MaxLength = DEVIO_LEN_OBJECT_DESCRIPTION
    Me.TextMnemo.MaxLength = DEVIO_LEN_OBJECT_NAME
    Me.TextOffset.MaxLength = Len(CStr(MAX_OFFSET))
    Me.TextPeriode.MaxLength = DEVIO_LEN_PERIODE
    
    'type IO
    LoadComboIO Me.cbTypeIO
    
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
        Me.cbTypeIO.ListIndex = COMBO_NO_SELECTION
        Me.TextOffset.Text = ""
        Me.TextRegister.Text = ""
        Me.TextPeriode.Text = INIT_NULL_VALUE
        Me.CheckAlert.Value = Unchecked
    Else
        Me.TextDescription.Text = sBlocWork.szDescription
        Me.TextMnemo.Text = sBlocWork.szNom
        Me.TextRegister.Text = ""
        Me.TextPeriode.Text = sBlocWork.ulPeriode
        
        If sBlocWork.szAdresse = ADR_ALARMS Then
            Me.CheckAlert.Value = Checked
            Me.CheckAlert.Enabled = False
        End If
        
        'chargement de l'adresse
        If Me.CheckAlert.Value = Unchecked Then
            Me.cbAddress.ListIndex = LoadAddress(sBlocWork.szAdresse, sBlocWork.szParameter, szOffset, Me.CheckJBus, Me.cbEquipment.ListIndex)
            Me.TextOffset.Text = szOffset
        Else
            Me.cbAddress.ListIndex = COMBO_NO_SELECTION
            Me.TextOffset.Text = ""
        End If
        
        'impossible de changer le type
        Me.LabelTypeIO.Enabled = False
        Me.cbTypeIO.Enabled = False
        Me.cbTypeIO.ListIndex = sBlocWork.usIOType
        
        'blocage de la modification de l'offset pour ne pas casser la conf des données
        'Me.TextOffset.Enabled = False
        
        If sBlocWork.szParameter = SINGLE_WRITE_PARAMETER Then
            Me.CheckWrite.Value = Checked
        Else
            Me.CheckWrite.Value = Unchecked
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

Private Function CheckBloc() As Boolean
Dim szMessage As String

    'init
    CheckBloc = True
    szMessage = ""
    
    'verifications
    If Me.TextMnemo.Text = "" Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1309)
    End If
    
    If Me.cbTypeIO.ListIndex = COMBO_NO_SELECTION Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1310)
    End If
    
    If Me.CheckAlert.Value = Unchecked Then
        CheckAddress szMessage, Me.cbAddress.ListIndex, Me.TextOffset, Me.CheckJBus.Value, True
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
