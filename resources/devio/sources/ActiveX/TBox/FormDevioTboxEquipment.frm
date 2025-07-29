VERSION 5.00
Begin VB.Form FormDevioTboxEquipment 
   BorderStyle     =   1  'Fixed Single
   Caption         =   "FormDevioTboxEquipment"
   ClientHeight    =   4215
   ClientLeft      =   45
   ClientTop       =   435
   ClientWidth     =   7455
   Icon            =   "FormDevioTboxEquipment.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   ScaleHeight     =   4215
   ScaleWidth      =   7455
   StartUpPosition =   1  'CenterOwner
   Tag             =   "1200"
   Begin VB.TextBox TextGap 
      Alignment       =   1  'Right Justify
      Height          =   285
      Left            =   6000
      TabIndex        =   28
      Text            =   "TextGap"
      Top             =   1920
      Width           =   975
   End
   Begin VB.TextBox TextResponse 
      Alignment       =   1  'Right Justify
      Height          =   285
      Left            =   2280
      TabIndex        =   26
      Text            =   "TextResponse"
      Top             =   2880
      Width           =   975
   End
   Begin VB.CommandButton CmdChanel 
      Caption         =   "..."
      Height          =   255
      Left            =   6480
      TabIndex        =   23
      Top             =   2400
      Width           =   495
   End
   Begin VB.TextBox TextPwd 
      Height          =   285
      Left            =   1320
      TabIndex        =   21
      Text            =   "TextPwd"
      Top             =   2400
      Width           =   615
   End
   Begin VB.TextBox TextUser 
      Height          =   285
      Left            =   1320
      TabIndex        =   20
      Text            =   "TextUser"
      Top             =   1920
      Width           =   1455
   End
   Begin VB.TextBox TextTimeout 
      Alignment       =   1  'Right Justify
      Enabled         =   0   'False
      Height          =   285
      Left            =   2160
      TabIndex        =   17
      Text            =   "TextTimeout"
      Top             =   4320
      Visible         =   0   'False
      Width           =   975
   End
   Begin VB.TextBox TextRetries 
      Alignment       =   1  'Right Justify
      Height          =   285
      Left            =   6000
      TabIndex        =   13
      Text            =   "TextRetries"
      Top             =   2880
      Width           =   615
   End
   Begin VB.TextBox TextInactivity 
      Alignment       =   1  'Right Justify
      Enabled         =   0   'False
      Height          =   285
      Left            =   5880
      TabIndex        =   11
      Text            =   "TextInactivity"
      Top             =   4320
      Visible         =   0   'False
      Width           =   975
   End
   Begin VB.ComboBox cbEquipment 
      Height          =   315
      Left            =   5520
      Style           =   2  'Dropdown List
      TabIndex        =   10
      Top             =   1320
      Width           =   1455
   End
   Begin VB.TextBox TextAddress 
      Alignment       =   1  'Right Justify
      Height          =   285
      Left            =   1320
      TabIndex        =   8
      Text            =   "TextAddress"
      Top             =   1320
      Width           =   495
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
   Begin VB.Label Label16 
      Caption         =   "Temporisation entre trames.:."
      Height          =   255
      Left            =   3840
      TabIndex        =   30
      Tag             =   "1225"
      Top             =   1920
      Width           =   2175
   End
   Begin VB.Label Label15 
      Alignment       =   1  'Right Justify
      Caption         =   "ms"
      Height          =   255
      Left            =   6960
      TabIndex        =   29
      Top             =   2040
      Width           =   255
   End
   Begin VB.Label Label14 
      Alignment       =   1  'Right Justify
      Caption         =   "ms"
      Height          =   255
      Left            =   3240
      TabIndex        =   27
      Top             =   3000
      Width           =   255
   End
   Begin VB.Label Label12 
      Caption         =   "Délai réponse par défaut.:."
      Height          =   255
      Left            =   240
      TabIndex        =   25
      Tag             =   "1207"
      Top             =   2880
      Width           =   2055
   End
   Begin VB.Label Label13 
      Caption         =   "Paramétrage des canaux de communication.:."
      Height          =   255
      Left            =   3000
      TabIndex        =   24
      Tag             =   "120"
      Top             =   2400
      Width           =   3375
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
      Picture         =   "FormDevioTboxEquipment.frx":0442
      Top             =   3480
      Width           =   1815
   End
   Begin VB.Label Label11 
      Caption         =   "Mot de passe.:."
      Height          =   255
      Left            =   240
      TabIndex        =   22
      Tag             =   "1219"
      Top             =   2400
      Width           =   1095
   End
   Begin VB.Label Label10 
      Caption         =   "Utilisateur.:."
      Height          =   255
      Left            =   240
      TabIndex        =   19
      Tag             =   "1218"
      Top             =   1920
      Width           =   1095
   End
   Begin VB.Label Label9 
      Alignment       =   2  'Center
      AutoSize        =   -1  'True
      Caption         =   "s"
      Enabled         =   0   'False
      Height          =   195
      Left            =   3120
      TabIndex        =   18
      Top             =   4440
      Visible         =   0   'False
      Width           =   195
   End
   Begin VB.Label Label7 
      Caption         =   "Nombre de reprises.:."
      Height          =   255
      Left            =   4440
      TabIndex        =   16
      Tag             =   "1206"
      Top             =   2880
      Width           =   1575
   End
   Begin VB.Label Label6 
      Caption         =   "Délai d'inactivité.:."
      Enabled         =   0   'False
      Height          =   255
      Left            =   4320
      TabIndex        =   15
      Tag             =   "1204"
      Top             =   4320
      Visible         =   0   'False
      Width           =   1575
   End
   Begin VB.Label Label5 
      Caption         =   "Délai maximum de session.:."
      Enabled         =   0   'False
      Height          =   255
      Left            =   120
      TabIndex        =   14
      Tag             =   "1205"
      Top             =   4320
      Visible         =   0   'False
      Width           =   2055
   End
   Begin VB.Label Label3 
      Alignment       =   2  'Center
      AutoSize        =   -1  'True
      Caption         =   "s"
      Enabled         =   0   'False
      Height          =   195
      Left            =   6840
      TabIndex        =   12
      Top             =   4440
      Visible         =   0   'False
      Width           =   195
   End
   Begin VB.Label Label8 
      Caption         =   "Famille d'équipement.:."
      Height          =   255
      Left            =   3840
      TabIndex        =   9
      Tag             =   "1203"
      Top             =   1320
      Width           =   1695
   End
   Begin VB.Label Label4 
      Caption         =   "N° station.:."
      Height          =   255
      Left            =   240
      TabIndex        =   7
      Tag             =   "1202"
      Top             =   1320
      Width           =   1095
   End
   Begin VB.Label Label2 
      Caption         =   "Description.:."
      Height          =   255
      Left            =   240
      TabIndex        =   1
      Tag             =   "5"
      Top             =   840
      Width           =   1095
   End
   Begin VB.Label Label1 
      Caption         =   "Mnémonique.:. "
      Height          =   255
      Left            =   240
      TabIndex        =   0
      Tag             =   "1201"
      Top             =   360
      Width           =   1095
   End
End
Attribute VB_Name = "FormDevioTboxEquipment"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit


Const MAX_WORD_PARAMETER = 8


Dim bOK As Boolean


Private Sub CmdChanel_Click()
    'FormDevioChanel.Show vbModal
    FormChannelSelect.Show vbModal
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
    If CheckEquipment = True Then
        'renseignement struct
        
        'enregistrement a faire
        sCommonWork.bCancel = False
        'apres le 1er enregistrement, ce n'est plus un nouvel enregistrement (fenetre conserve les donnees)
        sCommonWork.bNew = False
        
        'struct de donnees
        sEquipmentWork.szNom = Me.TextMnemo.Text
        sEquipmentWork.szDescription = Me.TextDescription.Text
        sEquipmentWork.ulInactivite = CLng(Me.TextInactivity.Text)
        sEquipmentWork.ulTimeOutSession = CLng(Me.TextTimeout.Text)
        sEquipmentWork.usMaxTentatives = CInt(Me.TextRetries.Text)
        sEquipmentWork.ulTimeOut = CLng(Me.TextResponse.Text)
        
        'Select Case Me.cbEquipment.ListIndex
        '    Case IDX_TCOMMDEV_TBOX
        '        sEquipmentWork.szAdresse = ADR_EQ_TCOMMDEV_TBOX
        '    Case IDX_TCOMMDEV_TLOG
        '        sEquipmentWork.szAdresse = ADR_EQ_TCOMMDEV_TLOG
        '    Case IDX_TCOMMDEV_RM
        '        sEquipmentWork.szAdresse = ADR_EQ_TCOMMDEV_RM
        '    Case IDX_TCOMMDEV_LP
        '        sEquipmentWork.szAdresse = ADR_EQ_TCOMMDEV_LP
        'End Select
        
        'adresse/parametres
        'sEquipmentWork.szAdresse = Me.TextAddress.Text & CH_SPACE & sEquipmentWork.szAdresse
        sEquipmentWork.szAdresse = Me.TextAddress.Text
        sEquipmentWork.szParameter = SaveParameters
        
        'connexion physique
        If sEquipmentWork.sIhmChannelSelect(0).usIDCanal > ID_NULL_ENTITY Then
            sEquipmentWork.bConnectPhysique = True
        Else
            sEquipmentWork.bConnectPhysique = False
        End If
        
        'donnees par defaut
        DefaultEquipmentStruct sEquipmentWork
        
        'positionne la validation
        bOK = True
        
        'ferme fenetre
        Unload Me
    End If
    
End Sub

Private Sub TextAddress_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextAddress, KeyAscii)
End Sub

Private Sub TextGap_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextGap, KeyAscii)
End Sub

Private Sub TextInactivity_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextInactivity, KeyAscii)
End Sub

Private Sub TextPwd_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextPwd, KeyAscii)
End Sub

Private Sub TextTimeout_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextTimeout, KeyAscii)
End Sub

Private Sub TextResponse_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextResponse, KeyAscii)
End Sub

Private Sub TextRetries_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextRetries, KeyAscii)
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
Dim szEquipment As String

    'libelles
    DllLoadResStrings Me
    
    'init
    bOK = False
    
    'tabulations: ordonancement dans le meme ordre que les lignes
    Me.TextMnemo.TabIndex = LoadTabIndex(G_iTab, True)
    Me.TextDescription.TabIndex = LoadTabIndex(G_iTab)
    Me.TextAddress.TabIndex = LoadTabIndex(G_iTab)
    Me.cbEquipment.TabIndex = LoadTabIndex(G_iTab)
    Me.TextUser.TabIndex = LoadTabIndex(G_iTab)
    Me.TextPwd.TabIndex = LoadTabIndex(G_iTab)
    Me.TextGap.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdChanel.TabIndex = LoadTabIndex(G_iTab)
    Me.TextTimeout.TabIndex = LoadTabIndex(G_iTab)
    Me.TextInactivity.TabIndex = LoadTabIndex(G_iTab)
    Me.TextResponse.TabIndex = LoadTabIndex(G_iTab)
    Me.TextRetries.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdMore.TabIndex = LoadTabIndex(G_iTab)
    Me.cmdOK.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdClose.TabIndex = LoadTabIndex(G_iTab)
    
    'tailles maxi
    Me.TextDescription.MaxLength = DEVIO_LEN_OBJECT_DESCRIPTION
    Me.TextMnemo.MaxLength = DEVIO_LEN_OBJECT_NAME
    Me.TextAddress.MaxLength = Len(CStr(MAX_STATION))
    Me.TextUser.MaxLength = LEN_USER
    Me.TextPwd.MaxLength = Len(CStr(MAX_PWD))
    Me.TextInactivity.MaxLength = LEN_INACTIVITY
    Me.TextTimeout.MaxLength = LEN_TIMEOUT
    Me.TextResponse.MaxLength = LEN_TIMEOUT
    Me.TextRetries.MaxLength = LEN_RETRIES
    Me.TextGap.MaxLength = Len(CStr(MAX_LONG)) - 1
    
    'chargement combo equipement
    LoadComboEquipment Me.cbEquipment

    Me.TextUser.Text = ""
    Me.TextPwd.Text = ""
    Me.TextGap.Text = INIT_NULL_VALUE
    Me.cbEquipment.ListIndex = IDX_TCOMMDEV_LP
    
    If sCommonWork.bNew = True Then
        Me.TextDescription.Text = ""
        Me.TextMnemo.Text = ""
        Me.TextAddress.Text = ""
        Me.TextInactivity.Text = "0"
        Me.TextTimeout.Text = "0"
        Me.TextRetries.Text = INIT_NULL_VALUE
        Me.TextResponse.Text = INIT_NULL_VALUE
        'Me.cbEquipment.ListIndex = COMBO_NO_SELECTION
        
        'canaux
        For iIndex = 0 To MAX_CHANNEL - 1
            sEquipmentWork.sIhmChannelSelect(iIndex).usIDCanal = 0
            sEquipmentWork.sIhmChannelSelect(iIndex).usIDParamCanal = 0
            sEquipmentWork.sIhmChannelSelect(iIndex).szConnection = ""
        Next iIndex
        sEquipmentWork.sIhmChannelSelect(0).usIDCanal = ID_NULL_ENTITY
        sEquipmentWork.sIhmChannelSelect(0).usIDParamCanal = ID_NULL_ENTITY
        
    Else
        Me.TextDescription.Text = sEquipmentWork.szDescription
        Me.TextMnemo.Text = sEquipmentWork.szNom
        Me.TextInactivity.Text = "0"
        Me.TextTimeout.Text = "0"
        Me.TextRetries.Text = sEquipmentWork.usMaxTentatives
        Me.TextResponse.Text = sEquipmentWork.ulTimeOut
        
        'LoadParameters
        
        'Me.TextAddress.Text = ""
        
        'For iIndex = 1 To Len(sEquipmentWork.szAdresse)
        '    If Mid(sEquipmentWork.szAdresse, iIndex, 1) = CH_SPACE Then
        '        Me.TextAddress.Text = Mid(sEquipmentWork.szAdresse, 1, iIndex - 1)
        '        szEquipment = Mid(sEquipmentWork.szAdresse, iIndex + 1)
                
        '        If szEquipment = ADR_EQ_TCOMMDEV_LP Then
        '            Me.cbEquipment.ListIndex = IDX_TCOMMDEV_LP
        '        ElseIf Mid(szEquipment, 1, Len(ADR_EQ_TCOMMDEV_TBOX)) = ADR_EQ_TCOMMDEV_TBOX Then
        '            Me.cbEquipment.ListIndex = IDX_TCOMMDEV_TBOX
        '        ElseIf Mid(szEquipment, 1, Len(ADR_EQ_TCOMMDEV_TLOG)) = ADR_EQ_TCOMMDEV_TLOG Then
        '            Me.cbEquipment.ListIndex = IDX_TCOMMDEV_TLOG
        '        ElseIf Mid(szEquipment, 1, Len(ADR_EQ_TCOMMDEV_RM)) = ADR_EQ_TCOMMDEV_RM Then
        '            Me.cbEquipment.ListIndex = IDX_TCOMMDEV_RM
        '        ElseIf szEquipment = ADR_EQ_TCOMMDEV_FLOCOM Then
        '            Me.cbEquipment.ListIndex = IDX_TCOMMDEV_LP
        '        ElseIf szEquipment = ADR_EQ_TCOMMDEV_TBOXLP Then
        '            Me.cbEquipment.ListIndex = IDX_TCOMMDEV_LP
        '        ElseIf szEquipment = ADR_EQ_TCOMMDEV_TBOXLP300 Then
        '            Me.cbEquipment.ListIndex = IDX_TCOMMDEV_LP
        '        Else
        '            Me.cbEquipment.ListIndex = COMBO_NO_SELECTION
        '        End If
                
        '        'sortie
        '        Exit For
        '    End If
        'Next iIndex
        
        Me.TextAddress.Text = sEquipmentWork.szAdresse
        
        Me.cbEquipment.ListIndex = LoadParameters
        
        'blocage de la modification de la famille d'equipement pour ne pas casser les adresses des blocs ou des données
        'Me.cbEquipment.Enabled = False
    End If
    
    'modalite de la fenetre
    'SetWindowPosTOPMOST Me.hWnd
    
    'si modif interdite
    If sCommonWork.bCancel = True Then
        Me.cmdOK.Enabled = False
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

Private Sub DefaultEquipmentStruct(sStruct As S_IHM_EQUIPMENT)

    'sStruct.usIDEq
    'sStruct.usIDInterfEquipements
    
    sStruct.bModel = False
    sStruct.szModel = ""
    sStruct.szPrefixe = ""

End Sub

Private Function LoadParameters()
Dim iIndex As Integer
Dim szWord(MAX_WORD_PARAMETER) As String
Dim iWord As Integer
Dim iPosition As Integer

    'init
    LoadParameters = IDX_TCOMMDEV_LP
    
    If sEquipmentWork.szParameter <> "" Then
        'init
        iWord = 0
        iPosition = 1
        
        'decoupe de la ligne des parametres entre les espaces
        For iIndex = 1 To Len(sEquipmentWork.szParameter)
            If Mid(sEquipmentWork.szParameter, iIndex, 1) = CH_SPACE Then
                szWord(iWord) = Mid(sEquipmentWork.szParameter, iPosition, iIndex - iPosition)
                
                '1 mot en plus
                iWord = iWord + 1
                
                'nouvelle position de l'indice
                iPosition = iIndex + 1
            End If
        Next iIndex
        
        'recup du dernier mot
        szWord(iWord) = Mid(sEquipmentWork.szParameter, iPosition)
        
        For iWord = 0 To MAX_WORD_PARAMETER - 1 Step 2
            If szWord(iWord) = ARG_TYPE Then
                If szWord(iWord + 1) = ADR_EQ_TCOMMDEV_TBOX Then
                    LoadParameters = IDX_TCOMMDEV_TBOX
                ElseIf szWord(iWord + 1) = ADR_EQ_TCOMMDEV_TLOG Then
                    LoadParameters = IDX_TCOMMDEV_TLOG
                ElseIf szWord(iWord + 1) = ADR_EQ_TCOMMDEV_RM Then
                    LoadParameters = IDX_TCOMMDEV_RM
                End If
            ElseIf szWord(iWord) = ARG_USER Then
                Me.TextUser.Text = szWord(iWord + 1)
            ElseIf szWord(iWord) = ARG_PWD Then
                Me.TextPwd.Text = szWord(iWord + 1)
            ElseIf szWord(iWord) = ARG_GAP Then
                Me.TextGap.Text = szWord(iWord + 1)
            End If
        Next iWord
        
    End If
    
End Function

Public Function SaveParameters() As String
Dim szParameters As String
    
    'init
    SaveParameters = ""
    
    If Me.TextGap.Text <> INIT_NULL_VALUE Then
        SaveParameters = ARG_GAP & CH_SPACE & Me.TextGap.Text & CH_SPACE
    End If
    
    If Me.TextUser.Text <> "" And Me.TextPwd.Text <> "" Then
        SaveParameters = SaveParameters & ARG_USER & CH_SPACE & Me.TextUser.Text & CH_SPACE & ARG_PWD & CH_SPACE & Me.TextPwd.Text & CH_SPACE
    End If
    
    Select Case Me.cbEquipment.ListIndex
        Case IDX_TCOMMDEV_TBOX
            SaveParameters = SaveParameters & ARG_TYPE & CH_SPACE & ADR_EQ_TCOMMDEV_TBOX
        Case IDX_TCOMMDEV_TLOG
            SaveParameters = SaveParameters & ARG_TYPE & CH_SPACE & ADR_EQ_TCOMMDEV_TLOG
        Case IDX_TCOMMDEV_RM
            SaveParameters = SaveParameters & ARG_TYPE & CH_SPACE & ADR_EQ_TCOMMDEV_RM
        Case IDX_TCOMMDEV_LP
            'rien
    End Select
    
End Function

Private Function CheckEquipment() As Boolean
Dim szMessage As String
Dim bCheckSpace As Boolean
Dim iAnswer As Integer

    'init
    CheckEquipment = True
    szMessage = ""
    
    'verifications
    If Me.TextMnemo.Text = "" Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1211)
    End If
    
    If CheckDecimalText(Me.TextAddress.Text) = False Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1212)
    Else
        Me.TextAddress.Text = CInt(Me.TextAddress.Text)
        
        If Me.TextAddress.Text = 0 Or Me.TextAddress.Text > MAX_STATION Then
            szMessage = szMessage & Chr(13) & DllLoadResString(1213) & MAX_STATION & CH_CLOSE
        End If
    End If
    
    If Me.cbEquipment.ListIndex = COMBO_NO_SELECTION Then
        iAnswer = MsgBox(DllLoadResString(1209), vbQuestion + vbYesNo, DllLoadResString(1208))
        
        If iAnswer = vbNo Then
            szMessage = szMessage & Chr(13) & DllLoadResString(1214)
            'pour ne pas enregistrer si c'est le seul probleme
            CheckEquipment = False
        End If
    End If
    
    bCheckSpace = CheckSpace(Me.TextUser.Text)
    If bCheckSpace = False Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1220)
    End If
    
    If (Me.TextUser.Text <> "" And Me.TextPwd = "") _
    Or (Me.TextUser.Text = "" And Me.TextPwd <> "") Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1221)
    End If
    
    'non obligatoire !!
    If Me.TextPwd.Text <> "" Then
        If CheckDecimalText(Me.TextPwd.Text) = True Then
            Me.TextPwd.Text = CLng(Me.TextPwd.Text)
            
            If Me.TextPwd.Text > MAX_PWD Then
                szMessage = szMessage & Chr(13) & DllLoadResString(1222) & MAX_PWD & CH_CLOSE
            End If
        End If
    End If
    
    If CheckDecimalText(Me.TextGap.Text) = True Then
        Me.TextGap.Text = CLng(Me.TextGap.Text)
    Else
        szMessage = szMessage & Chr(13) & DllLoadResString(1224)
    End If
    
    If CheckDecimalText(Me.TextTimeout.Text) = False Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1216)
    Else
        Me.TextTimeout.Text = CLng(Me.TextTimeout.Text)
    End If
    
    If CheckDecimalText(Me.TextInactivity.Text) = False Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1215)
    Else
        Me.TextInactivity.Text = CLng(Me.TextInactivity.Text)
    End If
    
    If CheckDecimalText(Me.TextResponse.Text) = True Then
        Me.TextResponse.Text = CLng(Me.TextResponse.Text)
    Else
        szMessage = szMessage & Chr(13) & DllLoadResString(1223)
    End If
    
    If CheckDecimalText(Me.TextRetries.Text) = False Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1217)
    Else
        Me.TextRetries.Text = CInt(Me.TextRetries.Text)
    End If
    
    'affichage message d'erreur (sauf famille d'equipement si c'est le seul probleme)
    If szMessage <> "" And szMessage <> (Chr(13) & DllLoadResString(1214)) Then
        MsgBox szMessage, vbExclamation, DllLoadResString(1210)
        CheckEquipment = False
    End If
    
End Function

