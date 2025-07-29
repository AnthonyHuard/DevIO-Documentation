VERSION 5.00
Begin VB.Form FormDevioTboxChannel 
   BorderStyle     =   1  'Fixed Single
   Caption         =   "FormDevioTboxChannel"
   ClientHeight    =   3135
   ClientLeft      =   45
   ClientTop       =   435
   ClientWidth     =   7935
   Icon            =   "FormDevioTboxChannel.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   ScaleHeight     =   3135
   ScaleWidth      =   7935
   StartUpPosition =   1  'CenterOwner
   Tag             =   "1500"
   Begin VB.CommandButton CmdIE 
      Caption         =   "..."
      Height          =   255
      Left            =   2880
      TabIndex        =   12
      Top             =   1800
      Width           =   495
   End
   Begin VB.ComboBox cbParam 
      Height          =   315
      Left            =   1800
      Style           =   2  'Dropdown List
      TabIndex        =   11
      Top             =   1320
      Width           =   3495
   End
   Begin VB.CheckBox CheckScreen 
      Caption         =   ".Traces écran."
      Height          =   255
      Left            =   3960
      TabIndex        =   9
      Tag             =   "1504"
      Top             =   1800
      Width           =   1455
   End
   Begin VB.TextBox TextAddress 
      Alignment       =   1  'Right Justify
      Height          =   285
      Left            =   7320
      TabIndex        =   7
      Text            =   "TextAddress"
      Top             =   1320
      Width           =   375
   End
   Begin VB.CommandButton CmdOK 
      Caption         =   ".Valider"
      Height          =   375
      Left            =   4800
      TabIndex        =   6
      Tag             =   "2"
      Top             =   2640
      Width           =   1335
   End
   Begin VB.CommandButton CmdClose 
      Cancel          =   -1  'True
      Caption         =   ".Fermer"
      Height          =   375
      Left            =   6360
      TabIndex        =   5
      Tag             =   "3"
      Top             =   2640
      Width           =   1335
   End
   Begin VB.CommandButton CmdMore 
      Caption         =   ".Avancé..."
      Height          =   375
      Left            =   3240
      TabIndex        =   4
      Tag             =   "99"
      Top             =   2640
      Width           =   1335
   End
   Begin VB.TextBox TextMnemo 
      Height          =   285
      Left            =   1800
      TabIndex        =   3
      Text            =   "TextMnemo"
      Top             =   360
      Width           =   3495
   End
   Begin VB.TextBox TextDescription 
      Height          =   285
      Left            =   1800
      TabIndex        =   2
      Text            =   "TextDescription"
      Top             =   840
      Width           =   5895
   End
   Begin VB.Label Label4 
      Caption         =   "Configuration des appels entrants.:."
      Height          =   255
      Left            =   240
      TabIndex        =   13
      Tag             =   "1506"
      Top             =   1800
      Width           =   2535
   End
   Begin VB.Label Label3 
      Caption         =   "Paramètres privés.:."
      Height          =   255
      Left            =   240
      TabIndex        =   10
      Tag             =   "1505"
      Top             =   1320
      Width           =   1575
   End
   Begin VB.Line Line1 
      X1              =   120
      X2              =   7800
      Y1              =   2400
      Y2              =   2400
   End
   Begin VB.Image Image1 
      Height          =   555
      Left            =   120
      Picture         =   "FormDevioTboxChannel.frx":0442
      Top             =   2400
      Width           =   1815
   End
   Begin VB.Label Label12 
      Caption         =   "Numéro modem.:."
      Height          =   255
      Left            =   6000
      TabIndex        =   8
      Tag             =   "1503"
      Top             =   1320
      Width           =   1335
   End
   Begin VB.Label Label2 
      Caption         =   "Description.:."
      Height          =   255
      Left            =   240
      TabIndex        =   1
      Tag             =   "1502"
      Top             =   840
      Width           =   1095
   End
   Begin VB.Label Label1 
      Caption         =   "Mnémonique.:. "
      Height          =   255
      Left            =   240
      TabIndex        =   0
      Tag             =   "1501"
      Top             =   360
      Width           =   1095
   End
End
Attribute VB_Name = "FormDevioTboxChannel"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit


Dim iParamId() As Integer

Dim bOK As Boolean


Private Sub CmdClose_Click()
    
    'ferme fenetre
    Unload Me
    
End Sub

Private Sub CmdIE_Click()
    FormDevioCallIE.Show vbModal
End Sub

Private Sub CmdMore_Click()

    'démarrage non parametrable (remis par securite)
    sCommonWork.bStart = False
    
    Call GetFormAdvancePosition(Me.Top, Me.Left, Me.Width, Me.CmdMore.Top + Me.CmdMore.Height)
    
    FormDevioAdvance.Show vbModal
    
End Sub

Private Sub CmdOK_Click()
   
    'verification des données
    If CheckChannel = True Then
        'renseignement struct
        
        'enregistrement a faire
        sCommonWork.bCancel = False
        'apres le 1er enregistrement, ce n'est plus un nouvel enregistrement (fenetre conserve les donnees)
        sCommonWork.bNew = False
        
        'struct de donnees
        sChannelWork.szNom = Me.TextMnemo.Text
        sChannelWork.szDescription = Me.TextDescription.Text
        sChannelWork.szAdresse = Me.TextAddress.Text
        sChannelWork.bEcran = cBool(Me.CheckScreen.Value)
        sChannelWork.usIDParamCanal = iParamId(Me.cbParam.ListIndex)
        
        'donnees par defaut
        DefaultChannelStruct sChannelWork
        
        'positionne la validation
        bOK = True
        
        'ferme fenetre
        Unload Me
    End If
    
End Sub

Private Sub TextAddress_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextAddress, KeyAscii)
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
    Me.TextAddress.TabIndex = LoadTabIndex(G_iTab)
    Me.CheckScreen.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdMore.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdOK.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdClose.TabIndex = LoadTabIndex(G_iTab)
    
    'tailles maxi
    Me.TextDescription.MaxLength = DEVIO_LEN_OBJECT_DESCRIPTION
    Me.TextMnemo.MaxLength = DEVIO_LEN_OBJECT_NAME
    Me.TextAddress.MaxLength = LEN_MODEM
    
    'chargement parametres
    Me.cbParam.ListIndex = InitComboParam(sChannelWork.usIDParamCanal)
    
    'initialisation des donnees
    If sCommonWork.bNew = True Then
        Me.TextDescription.Text = ""
        Me.TextMnemo.Text = ""
        Me.TextAddress.Text = ""
        
        For iIndex = 0 To MAX_CALL_IE - 1
            sChannelWork.sCallIE(iIndex).lIDIE = 0
            sChannelWork.sCallIE(iIndex).szParamIE = ""
        Next iIndex
        
    Else
        Me.TextDescription.Text = sChannelWork.szDescription
        Me.TextMnemo.Text = sChannelWork.szNom
        Me.TextAddress.Text = sChannelWork.szAdresse
        Me.CheckScreen.Value = cCheck(sChannelWork.bEcran)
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

Private Sub DefaultChannelStruct(sStruct As S_IHM_CHANNEL)

    'sStruct.usIDCanal
    'sStruct.usIDInterfCanal
    sStruct.szArguments = ""
    sStruct.szParameter = ""
    sStruct.usIDCartes = ID_NULL_ENTITY
    
End Sub

Private Function InitComboParam(iIDParam As Integer) As Integer
Dim iIndex As Integer

    'init
    InitComboParam = COMBO_NO_SELECTION
    
    Me.cbParam.Clear
    
    If sChannelWork.usNumberPChanel > 0 Then
        ReDim iParamId(sChannelWork.usNumberPChanel)
        
        For iIndex = 0 To sChannelWork.usNumberPChanel - 1
            Me.cbParam.AddItem sChannelWork.sDevioPChanelIhm(iIndex).szMnemo, iIndex
            iParamId(iIndex) = sChannelWork.sDevioPChanelIhm(iIndex).usID
            
            If sChannelWork.sDevioPChanelIhm(iIndex).usID = iIDParam Then
                InitComboParam = iIndex
            End If
        Next iIndex
    End If
    
End Function

Private Function CheckChannel() As Boolean
Dim szMessage As String

    'init
    CheckChannel = True
    szMessage = ""
    
    'verifications
    If Me.TextMnemo.Text = "" Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1511)
    End If
    
    If CheckDecimalText(Me.TextAddress.Text) = False Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1512)
    Else
        Me.TextAddress.Text = CInt(Me.TextAddress.Text)
    End If
    
    If Me.cbParam.ListIndex = COMBO_NO_SELECTION Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1513)
    End If
    
    'affichage message d'erreur
    If szMessage <> "" Then
        MsgBox szMessage, vbExclamation, DllLoadResString(1210)
        CheckChannel = False
    End If
    
End Function

