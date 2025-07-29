VERSION 5.00
Begin VB.Form FormDevioAxHistorySofbusPL 
   BorderStyle     =   1  'Fixed Single
   Caption         =   "FormDevioSofBusPLHistory"
   ClientHeight    =   3135
   ClientLeft      =   45
   ClientTop       =   435
   ClientWidth     =   7575
   Icon            =   "FormDevioSofBusPLHistory.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   ScaleHeight     =   3135
   ScaleWidth      =   7575
   StartUpPosition =   1  'CenterOwner
   Begin VB.CommandButton cmdData 
      Caption         =   "..."
      Height          =   255
      Left            =   6840
      TabIndex        =   14
      Top             =   1800
      Width           =   495
   End
   Begin VB.TextBox TextPath 
      Height          =   285
      Left            =   1440
      TabIndex        =   11
      Text            =   "TextPath"
      Top             =   1320
      Width           =   5175
   End
   Begin VB.CommandButton CmdDir 
      Caption         =   "..."
      Height          =   255
      Left            =   6840
      TabIndex        =   10
      Top             =   1320
      Width           =   495
   End
   Begin VB.TextBox TextPeriode 
      Alignment       =   1  'Right Justify
      Height          =   285
      Left            =   1440
      TabIndex        =   8
      Text            =   "TextPeriode"
      Top             =   1800
      Width           =   735
   End
   Begin VB.CommandButton CmdOK 
      Caption         =   ".Valider"
      Height          =   375
      Left            =   4440
      TabIndex        =   6
      Tag             =   "2"
      Top             =   2640
      Width           =   1335
   End
   Begin VB.CommandButton CmdClose 
      Cancel          =   -1  'True
      Caption         =   ".Fermer"
      Height          =   375
      Left            =   6000
      TabIndex        =   5
      Tag             =   "3"
      Top             =   2640
      Width           =   1335
   End
   Begin VB.CommandButton CmdMore 
      Caption         =   ".Avancé..."
      Height          =   375
      Left            =   2880
      TabIndex        =   4
      Tag             =   "99"
      Top             =   2640
      Width           =   1335
   End
   Begin VB.TextBox TextMnemo 
      Height          =   285
      Left            =   1440
      TabIndex        =   3
      Tag             =   "1301"
      Text            =   "TextMnemo"
      Top             =   360
      Width           =   3495
   End
   Begin VB.TextBox TextDescription 
      Height          =   285
      Left            =   1440
      TabIndex        =   2
      Text            =   "TextDescription"
      Top             =   840
      Width           =   5895
   End
   Begin VB.Image Image1 
      Height          =   390
      Left            =   120
      Picture         =   "FormDevioSofBusPLHistory.frx":0442
      Stretch         =   -1  'True
      Top             =   2400
      Width           =   1140
   End
   Begin VB.Label Label5 
      Caption         =   "Paramétrage des données dans l'historique.:."
      Height          =   255
      Left            =   3480
      TabIndex        =   13
      Tag             =   "200"
      Top             =   1800
      Width           =   3255
   End
   Begin VB.Line Line1 
      X1              =   120
      X2              =   7440
      Y1              =   2400
      Y2              =   2400
   End
   Begin VB.Label Label4 
      Caption         =   "Répertoire de stockage.:."
      Height          =   495
      Left            =   240
      TabIndex        =   12
      Tag             =   "1154"
      Top             =   1200
      Width           =   1095
   End
   Begin VB.Label Label8 
      Caption         =   " (ms)"
      Height          =   255
      Left            =   2160
      TabIndex        =   9
      Top             =   1920
      Width           =   375
   End
   Begin VB.Label Label3 
      Caption         =   "Périodicité.:."
      Height          =   255
      Left            =   240
      TabIndex        =   7
      Tag             =   "1153"
      Top             =   1800
      Width           =   975
   End
   Begin VB.Label Label2 
      Caption         =   "Description.:."
      Height          =   255
      Left            =   240
      TabIndex        =   1
      Tag             =   "1152"
      Top             =   840
      Width           =   1095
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
Attribute VB_Name = "FormDevioAxHistorySofbusPL"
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
Dim szReq As String
Dim rs As Recordset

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
        sHistoryWork.szParameter = ARG_ALARMS
        
        szReq = SELECTFROM & sSofbus.szTableBloc & WHERE & COL_BLOC_TYPE & " = " & DEVIO_DATA_HISTORICAL
        Set rs = sDBActiveX.dbActiveX.OpenRecordset(szReq)
        Call rsCount(rs)
        sHistoryWork.szAdresse = rs(COL_BLOC_ADDRESS)
        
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
    Me.Caption = DllLoadResString(sSofbus.lTagHisto)
    
    'init
    bOK = False
    
    'tabulations: ordonancement dans le meme ordre que les lignes
    Me.TextMnemo.TabIndex = LoadTabIndex(G_iTab, True)
    Me.TextDescription.TabIndex = LoadTabIndex(G_iTab)
    Me.TextPath.TabIndex = LoadTabIndex(G_iTab)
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
    
    'initialisation des donnees
    If sCommonWork.bNew = True Then
        Me.TextDescription.Text = ""
        Me.TextMnemo.Text = ""
        Me.TextPath.Text = ""
        Me.TextPeriode.Text = INIT_NULL_VALUE
    Else
        Me.TextDescription.Text = sHistoryWork.szDescription
        Me.TextMnemo.Text = sHistoryWork.szNom
        Me.TextPath.Text = sHistoryWork.szDirFichier
        Me.TextPeriode.Text = sHistoryWork.ulPeriode
    End If
    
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
    
    'If Me.TextPath.Text = "" Then
    '    szMessage = szMessage & Chr(13) & DllLoadResString(1162)
    'End If
    
    If CheckDecimalText(Me.TextPeriode.Text) = False Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1163)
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

