VERSION 5.00
Begin VB.Form FormDevioTboxHistory 
   BorderStyle     =   1  'Fixed Single
   Caption         =   "FormDevioTboxHistory"
   ClientHeight    =   4215
   ClientLeft      =   45
   ClientTop       =   435
   ClientWidth     =   7455
   Icon            =   "FormDevioTboxHistory.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   ScaleHeight     =   4215
   ScaleWidth      =   7455
   StartUpPosition =   1  'CenterOwner
   Tag             =   "1150"
   Begin VB.CommandButton cmdData 
      Caption         =   "..."
      Height          =   255
      Left            =   6720
      TabIndex        =   18
      Top             =   2880
      Width           =   495
   End
   Begin VB.Frame FrameAddress 
      Caption         =   ".Adresse."
      Height          =   855
      Left            =   240
      TabIndex        =   12
      Tag             =   "1157"
      Top             =   1800
      Width           =   4935
      Begin VB.TextBox TextRegister 
         Alignment       =   1  'Right Justify
         Height          =   285
         Left            =   4080
         TabIndex        =   14
         Text            =   "TextRegister"
         Top             =   360
         Width           =   615
      End
      Begin VB.ComboBox cbAddress 
         Height          =   315
         Left            =   1440
         Style           =   2  'Dropdown List
         TabIndex        =   13
         Top             =   360
         Width           =   1695
      End
      Begin VB.Label LabelRegistre 
         Caption         =   "Registre.:."
         Height          =   255
         Left            =   3360
         TabIndex        =   16
         Tag             =   "1156"
         Top             =   360
         Width           =   735
      End
      Begin VB.Label LabelAddress 
         Caption         =   "Type de donnée.:."
         Height          =   255
         Left            =   120
         TabIndex        =   15
         Tag             =   "1155"
         Top             =   360
         Width           =   1335
      End
   End
   Begin VB.TextBox TextPath 
      Height          =   285
      Left            =   1320
      TabIndex        =   10
      Text            =   "TextPath"
      Top             =   1320
      Width           =   5175
   End
   Begin VB.CommandButton CmdDir 
      Caption         =   "..."
      Height          =   255
      Left            =   6720
      TabIndex        =   9
      Top             =   1320
      Width           =   495
   End
   Begin VB.TextBox TextPeriode 
      Alignment       =   1  'Right Justify
      Height          =   285
      Left            =   1320
      TabIndex        =   8
      Text            =   "TextPeriode"
      Top             =   2880
      Width           =   735
   End
   Begin VB.CommandButton CmdOK 
      Caption         =   ".Valider"
      Height          =   375
      Left            =   4320
      TabIndex        =   6
      Tag             =   "2"
      Top             =   3720
      Width           =   1335
   End
   Begin VB.CommandButton CmdClose 
      Cancel          =   -1  'True
      Caption         =   ".Fermer"
      Height          =   375
      Left            =   5880
      TabIndex        =   5
      Tag             =   "3"
      Top             =   3720
      Width           =   1335
   End
   Begin VB.CommandButton CmdMore 
      Caption         =   ".Avancé..."
      Height          =   375
      Left            =   2760
      TabIndex        =   4
      Tag             =   "99"
      Top             =   3720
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
      TabIndex        =   19
      Top             =   3000
      Width           =   315
   End
   Begin VB.Label Label5 
      Caption         =   "Paramétrage des données dans l'historique.:."
      Height          =   255
      Left            =   3360
      TabIndex        =   17
      Top             =   2880
      Width           =   3255
   End
   Begin VB.Line Line1 
      X1              =   120
      X2              =   7320
      Y1              =   3480
      Y2              =   3480
   End
   Begin VB.Image Image1 
      Height          =   555
      Left            =   120
      Picture         =   "FormDevioTboxHistory.frx":0442
      Top             =   3480
      Width           =   1815
   End
   Begin VB.Label Label4 
      Caption         =   "Répertoire de stockage.:."
      Height          =   495
      Left            =   240
      TabIndex        =   11
      Tag             =   "1154"
      Top             =   1200
      Width           =   975
   End
   Begin VB.Label Label3 
      Caption         =   "Périodicité.:."
      Height          =   255
      Left            =   240
      TabIndex        =   7
      Tag             =   "1153"
      Top             =   2880
      Width           =   975
   End
   Begin VB.Label Label2 
      Caption         =   "Description.:."
      Height          =   255
      Left            =   240
      TabIndex        =   1
      Tag             =   "1152"
      Top             =   840
      Width           =   975
   End
   Begin VB.Label Label1 
      Caption         =   "Mnémonique.:. "
      Height          =   255
      Left            =   240
      TabIndex        =   0
      Tag             =   "1151"
      Top             =   360
      Width           =   1095
   End
End
Attribute VB_Name = "FormDevioTboxHistory"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit


Dim bOK As Boolean


Private Sub cmdData_Click()
    
    FormDevioDataHistory.Show vbModal
    
End Sub

Private Sub CmdDir_Click()
    
    G_szFolderChoose = App.Path
    
    FormDevioFolderChoose.Show vbModal
    
    If G_szFolderChoose <> "" Then
        Me.TextPath.Text = G_szFolderChoose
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
    If CheckHistory = True Then
        'renseignement struct
        
        'enregistrement a faire
        sCommonWork.bCancel = False
        'apres le 1er enregistrement, ce n'est plus un nouvel enregistrement (fenetre conserve les donnees)
        sCommonWork.bNew = False
        
        'struct de donnees
        'sHistoryWork.usIDHisto
        'sHistoryWork.usIDEq
        sHistoryWork.szDescription = Me.TextDescription.Text
        sHistoryWork.szNom = Me.TextMnemo.Text
        sHistoryWork.ulPeriode = Me.TextPeriode.Text
        sHistoryWork.usPriorite = 0
        sHistoryWork.szDirFichier = Me.TextPath.Text
        sHistoryWork.szHeureFixe = ""
        sHistoryWork.usIOType = TYPE_E
        sHistoryWork.szParameter = ""
        
        sHistoryWork.szAdresse = CH_BRAQUET_ON & Me.TextRegister.Text & CH_BRAQUET_OFF
        
        Select Case Me.cbAddress.ListIndex
            Case IDX_IO_DIGITAL
                sHistoryWork.szAdresse = ADR_TCOMM_IO_DIGITAL & sHistoryWork.szAdresse
            Case IDX_IO_ANALOG16
                sHistoryWork.szAdresse = ADR_TCOMM_IO_ANA16 & sHistoryWork.szAdresse
            Case IDX_IO_ANALOG32
                sHistoryWork.szAdresse = ADR_TCOMM_IO_ANA32 & sHistoryWork.szAdresse
        End Select
        
        'positionne la validation
        bOK = True
        
        'ferme fenetre
        Unload Me
    End If
    
End Sub

Private Sub TextPeriode_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextPeriode, KeyAscii)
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

    'libelles
    DllLoadResStrings Me
    
    'init
    bOK = False
    
    'tabulations: ordonancement dans le meme ordre que les lignes
    Me.TextMnemo.TabIndex = LoadTabIndex(G_iTab, True)
    Me.TextDescription.TabIndex = LoadTabIndex(G_iTab)
    Me.TextPath.TabIndex = LoadTabIndex(G_iTab)
    Me.cbAddress.TabIndex = LoadTabIndex(G_iTab)
    Me.TextRegister.TabIndex = LoadTabIndex(G_iTab)
    Me.TextPeriode.TabIndex = LoadTabIndex(G_iTab)
    Me.cmdData.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdMore.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdOK.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdClose.TabIndex = LoadTabIndex(G_iTab)
    
    'tailles maxi
    Me.TextDescription.MaxLength = DEVIO_LEN_OBJECT_DESCRIPTION
    Me.TextMnemo.MaxLength = DEVIO_LEN_OBJECT_NAME
    Me.TextPath.MaxLength = MAX_PATH
    Me.TextPeriode.MaxLength = DEVIO_LEN_PERIODE
    
    'chargement combo adresse (JBus)
    LoadComboAddress Checked, Me.cbAddress

    'initialisation des donnees
    If sCommonWork.bNew = True Then
        Me.TextDescription.Text = ""
        Me.TextMnemo.Text = ""
        Me.TextRegister.Text = ""
        Me.TextPath.Text = ""
        Me.TextPeriode.Text = INIT_NULL_VALUE
    Else
        Me.TextDescription.Text = sHistoryWork.szDescription
        Me.TextMnemo.Text = sHistoryWork.szNom
        Me.TextPath.Text = sHistoryWork.szDirFichier
        Me.TextPeriode.Text = sHistoryWork.ulPeriode
        
        'chargement de l'adresse
        If Mid(sHistoryWork.szAdresse, 1, Len(ADR_TCOMM_IO_DIGITAL)) = ADR_TCOMM_IO_DIGITAL And Mid(sHistoryWork.szAdresse, Len(ADR_TCOMM_IO_DIGITAL) + 1, 1) = CH_BRAQUET_ON Then
            Me.cbAddress.ListIndex = IDX_IO_DIGITAL
            Me.TextRegister.Text = Mid(sHistoryWork.szAdresse, Len(ADR_TCOMM_IO_DIGITAL) + 2, Len(sHistoryWork.szAdresse) - Len(ADR_TCOMM_IO_DIGITAL) - 2)
            
        ElseIf Mid(sHistoryWork.szAdresse, 1, Len(ADR_TCOMM_IO_ANA16)) = ADR_TCOMM_IO_ANA16 And Mid(sHistoryWork.szAdresse, Len(ADR_TCOMM_IO_ANA16) + 1, 1) = CH_BRAQUET_ON Then
            Me.cbAddress.ListIndex = IDX_IO_ANALOG16
            Me.TextRegister.Text = Mid(sHistoryWork.szAdresse, Len(ADR_TCOMM_IO_ANA16) + 2, Len(sHistoryWork.szAdresse) - Len(ADR_TCOMM_IO_ANA16) - 2)
            
        ElseIf Mid(sHistoryWork.szAdresse, 1, Len(ADR_TCOMM_IO_ANA32)) = ADR_TCOMM_IO_ANA32 And Mid(sHistoryWork.szAdresse, Len(ADR_TCOMM_IO_ANA32) + 1, 1) = CH_BRAQUET_ON Then
            Me.cbAddress.ListIndex = IDX_IO_ANALOG32
            Me.TextRegister.Text = Mid(sHistoryWork.szAdresse, Len(ADR_TCOMM_IO_ANA32) + 2, Len(sHistoryWork.szAdresse) - Len(ADR_TCOMM_IO_ANA32) - 2)
            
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

Private Function CheckHistory() As Boolean
Dim szMessage As String
Dim lIndex As Integer

    'init
    CheckHistory = True
    szMessage = ""
    
    'verifications
    If Me.TextMnemo.Text = "" Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1161)
    End If
    
    If Me.cbAddress.ListIndex = COMBO_NO_SELECTION Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1164)
    End If
    
    If CheckDecimalText(Me.TextRegister.Text) = False Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1162)
    Else
        Me.TextRegister.Text = CLng(Me.TextRegister.Text)
        
        If Me.TextRegister.Text > MAX_REGISTER Then
            szMessage = szMessage & Chr(13) & DllLoadResString(1163) & MAX_REGISTER & CH_CLOSE
        End If
    End If
    
    'If Me.TextPath.Text = "" Then
    '    szMessage = szMessage & Chr(13) & DllLoadResString(1165)
    'End If
    
    If CheckDecimalText(Me.TextPeriode.Text) = False Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1166)
    Else
        Me.TextPeriode.Text = CLng(Me.TextPeriode.Text)
    End If
    
    'adresses des donnees de l'historique doivent exister
    For lIndex = 1 To G_lDataEquipment
        If FormDevioDataHistory.lvData.ListItems(lIndex).ListSubItems(IDX_ADH_DATA).Text = "" _
        And FormDevioDataHistory.lvData.ListItems(lIndex).Checked = True Then
            szMessage = szMessage & Chr(13) & DllLoadResString(204)
            '1 suffit: sortie du for
            Exit For
        End If
    Next lIndex
    
    'affichage message d'erreur + retour
    If szMessage <> "" Then
        MsgBox szMessage, vbExclamation, DllLoadResString(1160)
        CheckHistory = False
    End If
    
End Function

