VERSION 5.00
Begin VB.Form FormDevioAxEquipmentSofbusPL 
   BorderStyle     =   1  'Fixed Single
   Caption         =   "FormDevioSofBusPLEquipment"
   ClientHeight    =   5535
   ClientLeft      =   45
   ClientTop       =   435
   ClientWidth     =   7695
   Icon            =   "FormDevioSofBusPLEquipment.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   LockControls    =   -1  'True
   MaxButton       =   0   'False
   ScaleHeight     =   5535
   ScaleWidth      =   7695
   StartUpPosition =   1  'CenterOwner
   Begin VB.ComboBox cbLacbus 
      Height          =   315
      Left            =   1560
      Style           =   2  'Dropdown List
      TabIndex        =   38
      Top             =   1320
      Visible         =   0   'False
      Width           =   1215
   End
   Begin VB.CheckBox CheckSofbus 
      Caption         =   ".Protocole SofBus"
      Height          =   195
      Left            =   3120
      TabIndex        =   37
      Top             =   1320
      Width           =   3015
   End
   Begin VB.TextBox TextPwd 
      Height          =   285
      Left            =   1560
      TabIndex        =   36
      Text            =   "TextPwd"
      Top             =   2280
      Width           =   2055
   End
   Begin VB.ComboBox cbPC 
      Height          =   315
      Left            =   5040
      Style           =   2  'Dropdown List
      TabIndex        =   33
      Top             =   2235
      Width           =   615
   End
   Begin VB.CheckBox CheckTime 
      Caption         =   "Mise à l'heure automatique"
      Height          =   255
      Left            =   4320
      TabIndex        =   32
      Tag             =   "1207"
      Top             =   3120
      Width           =   3135
   End
   Begin VB.TextBox TextCode 
      Alignment       =   1  'Right Justify
      Height          =   285
      Index           =   2
      Left            =   4320
      TabIndex        =   30
      Text            =   "TextCode"
      Top             =   1800
      Width           =   495
   End
   Begin VB.CheckBox CheckAlrm 
      Caption         =   ".Acquittement automatique des alarmes"
      Height          =   255
      Left            =   240
      TabIndex        =   29
      Tag             =   "1211"
      Top             =   3120
      Width           =   3255
   End
   Begin VB.CheckBox CheckHisto 
      Caption         =   ".Lecture complète de tous les historiques"
      Height          =   255
      Left            =   240
      TabIndex        =   28
      Tag             =   "1210"
      Top             =   2760
      Width           =   3255
   End
   Begin VB.ComboBox cbModels 
      Enabled         =   0   'False
      Height          =   315
      Left            =   1920
      Style           =   2  'Dropdown List
      TabIndex        =   26
      Top             =   4200
      Width           =   4215
   End
   Begin VB.CommandButton CmdChanel 
      Caption         =   ".Channels..."
      Height          =   375
      Left            =   6120
      TabIndex        =   25
      Tag             =   "120"
      Top             =   3600
      Width           =   1335
   End
   Begin VB.FileListBox FileModel 
      Height          =   480
      Left            =   1920
      TabIndex        =   24
      TabStop         =   0   'False
      Top             =   4920
      Visible         =   0   'False
      Width           =   495
   End
   Begin VB.TextBox TextWait 
      Alignment       =   1  'Right Justify
      Height          =   285
      Left            =   4320
      TabIndex        =   22
      Text            =   "TextWait"
      Top             =   3600
      Width           =   975
   End
   Begin VB.TextBox TextCode 
      Alignment       =   1  'Right Justify
      Height          =   285
      Index           =   1
      Left            =   3120
      TabIndex        =   20
      Text            =   "TextCode"
      Top             =   1800
      Width           =   495
   End
   Begin VB.TextBox TextTimeout 
      Alignment       =   1  'Right Justify
      Enabled         =   0   'False
      Height          =   285
      Left            =   6120
      TabIndex        =   17
      Text            =   "TextTimeout"
      Top             =   5640
      Visible         =   0   'False
      Width           =   975
   End
   Begin VB.TextBox TextRetries 
      Alignment       =   1  'Right Justify
      Height          =   285
      Left            =   1800
      TabIndex        =   13
      Text            =   "TextRetries"
      Top             =   3600
      Width           =   615
   End
   Begin VB.TextBox TextInactivity 
      Alignment       =   1  'Right Justify
      Enabled         =   0   'False
      Height          =   285
      Left            =   1920
      TabIndex        =   11
      Text            =   "TextInactivity"
      Top             =   5640
      Visible         =   0   'False
      Width           =   975
   End
   Begin VB.TextBox TextAddress 
      Alignment       =   1  'Right Justify
      Height          =   285
      Left            =   1560
      TabIndex        =   8
      Text            =   "TextAddress"
      Top             =   1800
      Width           =   615
   End
   Begin VB.CommandButton CmdOK 
      Caption         =   ".Valider"
      Height          =   375
      Left            =   4560
      TabIndex        =   6
      Tag             =   "2"
      Top             =   5040
      Width           =   1335
   End
   Begin VB.CommandButton CmdClose 
      Cancel          =   -1  'True
      Caption         =   ".Fermer"
      Height          =   375
      Left            =   6120
      TabIndex        =   5
      Tag             =   "3"
      Top             =   5040
      Width           =   1335
   End
   Begin VB.CommandButton CmdMore 
      Caption         =   ".Avancé..."
      Height          =   375
      Left            =   3000
      TabIndex        =   4
      Tag             =   "99"
      Top             =   5040
      Width           =   1335
   End
   Begin VB.TextBox TextMnemo 
      Height          =   285
      Left            =   1560
      TabIndex        =   3
      Text            =   "TextMnemo"
      Top             =   360
      Width           =   3495
   End
   Begin VB.TextBox TextDescription 
      Height          =   285
      Left            =   1560
      TabIndex        =   2
      Text            =   "TextDescription"
      Top             =   840
      Width           =   5895
   End
   Begin VB.ComboBox cbSofbus 
      Height          =   315
      Left            =   1560
      Style           =   2  'Dropdown List
      TabIndex        =   10
      Top             =   1320
      Visible         =   0   'False
      Width           =   1215
   End
   Begin VB.Label LabelPwd 
      Caption         =   "Authentification.: "
      Height          =   255
      Left            =   240
      TabIndex        =   35
      Tag             =   "1208"
      Top             =   2280
      Width           =   1215
   End
   Begin VB.Label LabelPC 
      Caption         =   "N° PC.:."
      Height          =   255
      Left            =   4320
      TabIndex        =   34
      Tag             =   "1216"
      Top             =   2280
      Width           =   615
   End
   Begin VB.Label LabelCode 
      Caption         =   "ID2.: "
      Height          =   255
      Index           =   2
      Left            =   3840
      TabIndex        =   31
      Tag             =   "1214"
      Top             =   1800
      Width           =   375
   End
   Begin VB.Label LabelModels 
      Caption         =   "Modèle d'équipement.:."
      Enabled         =   0   'False
      Height          =   255
      Left            =   240
      TabIndex        =   27
      Tag             =   "1213"
      Top             =   4200
      Width           =   1695
   End
   Begin VB.Image Image1 
      Height          =   390
      Left            =   120
      Picture         =   "FormDevioSofBusPLEquipment.frx":0442
      Stretch         =   -1  'True
      Top             =   4800
      Width           =   1140
   End
   Begin VB.Label Label14 
      AutoSize        =   -1  'True
      Caption         =   " (ms)"
      Height          =   195
      Left            =   5280
      TabIndex        =   23
      Top             =   3720
      Width           =   330
   End
   Begin VB.Label Label13 
      Alignment       =   1  'Right Justify
      Caption         =   "Waiting response.:."
      Height          =   255
      Left            =   2760
      TabIndex        =   21
      Tag             =   "1209"
      Top             =   3600
      Width           =   1455
   End
   Begin VB.Line Line1 
      X1              =   120
      X2              =   7560
      Y1              =   4800
      Y2              =   4800
   End
   Begin VB.Label LabelCode 
      Caption         =   "ID1.: "
      Height          =   255
      Index           =   1
      Left            =   2640
      TabIndex        =   19
      Tag             =   "1212"
      Top             =   1800
      Width           =   375
   End
   Begin VB.Label Label9 
      AutoSize        =   -1  'True
      Caption         =   " (s)"
      Enabled         =   0   'False
      Height          =   195
      Left            =   7080
      TabIndex        =   18
      Top             =   5760
      Visible         =   0   'False
      Width           =   210
   End
   Begin VB.Label Label7 
      Caption         =   "Nombre de reprises.:."
      Height          =   255
      Left            =   240
      TabIndex        =   16
      Tag             =   "1206"
      Top             =   3600
      Width           =   1575
   End
   Begin VB.Label Label6 
      Caption         =   "Délai d'inactivité.:."
      Enabled         =   0   'False
      Height          =   255
      Left            =   240
      TabIndex        =   15
      Tag             =   "1204"
      Top             =   5640
      Visible         =   0   'False
      Width           =   1575
   End
   Begin VB.Label Label5 
      Caption         =   "Délai maximum de session.:."
      Enabled         =   0   'False
      Height          =   255
      Left            =   3960
      TabIndex        =   14
      Tag             =   "1205"
      Top             =   5640
      Visible         =   0   'False
      Width           =   2055
   End
   Begin VB.Label Label3 
      AutoSize        =   -1  'True
      Caption         =   " (s)"
      Enabled         =   0   'False
      Height          =   195
      Left            =   2880
      TabIndex        =   12
      Top             =   5760
      Visible         =   0   'False
      Width           =   210
   End
   Begin VB.Label Label8 
      Caption         =   "Type d'équipement.:."
      Height          =   375
      Left            =   240
      TabIndex        =   9
      Tag             =   "1203"
      Top             =   1200
      Width           =   1215
   End
   Begin VB.Label Label4 
      Caption         =   "Poste local.:."
      Height          =   255
      Left            =   240
      TabIndex        =   7
      Tag             =   "1202"
      Top             =   1800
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
Attribute VB_Name = "FormDevioAxEquipmentSofbusPL"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit


Dim szFamily As String
Dim szNpcArgIE As String

Dim bOK As Boolean


Private Sub CheckSofbus_Click()

    If sSofbus.szArgSofBus = ARG_SOFBUS Then
        If Me.CheckSofbus.Value = Checked Then
            Me.cbSofbus.Visible = True
            Me.cbSofbus.ListIndex = COMBO_NO_SELECTION
            Me.cbLacbus.Visible = False
        Else
            Me.cbSofbus.Visible = False
            Me.cbLacbus.Visible = True
            Me.cbLacbus.ListIndex = COMBO_NO_SELECTION
        End If
    End If

    If sSofbus.szArgSofBus = ARG_LACBUS Then
        If Me.CheckSofbus.Value = Checked Then
            Me.cbSofbus.Visible = False
            Me.cbLacbus.Visible = True
            Me.cbLacbus.ListIndex = COMBO_NO_SELECTION
        Else
            Me.cbSofbus.Visible = True
            Me.cbSofbus.ListIndex = COMBO_NO_SELECTION
            Me.cbLacbus.Visible = False
        End If
    End If
    
End Sub

Private Sub cbSofbus_Click()
    Call cbEquipmentClick(Me.cbSofbus, TDB_EQPT_S)
End Sub

Private Sub cbLacbus_Click()
    Call cbEquipmentClick(Me.cbLacbus, TDB_EQPT_L)
End Sub

Private Sub CmdChanel_Click()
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
Dim iIndex As Integer

    'verification des données
    If CheckEquipment = True Then
        'renseignement struct
        
        'enregistrement a faire
        sCommonWork.bCancel = False
        
        'struct de donnees
        sEquipmentWork.szNom = Me.TextMnemo.Text
        sEquipmentWork.szDescription = Me.TextDescription.Text
        sEquipmentWork.ulInactivite = CLng(Me.TextInactivity.Text)
        sEquipmentWork.ulTimeOutSession = CLng(Me.TextTimeout.Text)
        sEquipmentWork.usMaxTentatives = CInt(Me.TextRetries.Text)
        sEquipmentWork.ulTimeOut = CLng(Me.TextWait.Text)
        
        'protocole LacBus: affichage de la possibilite de "bascule" SofBus/LacBus donc argument possible
        If sSofbus.bVisible = True Then
            If Me.CheckSofbus.Value = Checked Then
                If sSofbus.szArgSofBus = ARG_SOFBUS Then
                    sEquipmentWork.szParameter = ARG_EQPT & CH_SPACE & Me.cbSofbus.Text
                Else
                    sEquipmentWork.szParameter = ARG_EQPT & CH_SPACE & Me.cbLacbus.Text
                End If
                sEquipmentWork.szParameter = sEquipmentWork.szParameter & CH_SPACE & sSofbus.szArgSofBus
            Else
                If sSofbus.szArgSofBus = ARG_SOFBUS Then
                    sEquipmentWork.szParameter = ARG_EQPT & CH_SPACE & Me.cbLacbus.Text
                Else
                    sEquipmentWork.szParameter = ARG_EQPT & CH_SPACE & Me.cbSofbus.Text
                End If
            End If
        Else
            sEquipmentWork.szParameter = ARG_EQPT & CH_SPACE & Me.cbSofbus.Text
        End If
        
        If Me.CheckHisto.Value = Checked Then
            sEquipmentWork.szParameter = sEquipmentWork.szParameter & CH_SPACE & ARG_HISTO
        End If
        If Me.CheckAlrm.Value = Checked Then
            sEquipmentWork.szParameter = sEquipmentWork.szParameter & CH_SPACE & ARG_ALRM
        End If
        If Me.CheckTime.Value = Checked Then
            sEquipmentWork.szParameter = sEquipmentWork.szParameter & CH_SPACE & ARG_TIME
        End If
            
        sEquipmentWork.szParameter = sEquipmentWork.szParameter & CH_SPACE & ARG_PC & CH_SPACE & Me.cbPC.Text
        
        If Me.TextPwd.Enabled = True Then
            If Me.TextPwd.Text <> "" Then
                sEquipmentWork.szParameter = sEquipmentWork.szParameter & CH_SPACE & ARG_PWD & CH_SPACE & Me.TextPwd.Text
            End If
        End If
        
        sEquipmentWork.szAdresse = ARG_ADDRESS & CH_SPACE & Me.TextAddress.Text & CH_SPACE & ARG_CODE1 & CH_SPACE & Me.TextCode(1).Text & CH_SPACE & ARG_CODE2 & CH_SPACE & Me.TextCode(2).Text
        
        If Me.CmdChanel.Enabled = False Then
            sEquipmentWork.sIhmChannelSelect(0).usIDCanal = ID_NULL_ENTITY
            sEquipmentWork.sIhmChannelSelect(0).usIDParamCanal = ID_NULL_ENTITY
            sEquipmentWork.sIhmChannelSelect(0).szConnection = ""
            For iIndex = 1 To DEVIO_MAX_CHANNEL_EQ - 1
                sEquipmentWork.sIhmChannelSelect(iIndex).usIDCanal = 0
                sEquipmentWork.sIhmChannelSelect(iIndex).usIDParamCanal = 0
                sEquipmentWork.sIhmChannelSelect(iIndex).szConnection = ""
            Next iIndex
        End If
        
        'connexion physique
        If sEquipmentWork.sIhmChannelSelect(0).usIDCanal > ID_NULL_ENTITY Then
            sEquipmentWork.bConnectPhysique = True
        Else
            sEquipmentWork.bConnectPhysique = False
        End If
        
        'modele
        If sCommonWork.bNew = True Then
            If Me.cbModels.ListIndex <> COMBO_NO_SELECTION Then
                sEquipmentWork.bModel = True
                sEquipmentWork.szModel = Me.FileModel.Path & "\" & Me.cbModels.Text & CH_EXT_MODELS
                sEquipmentWork.szPrefixe = ""
            Else
                If sSofbus.bSofBusArgIE = True And Me.CheckSofbus.Value = Unchecked _
                Or sSofbus.bSofBusArgIE = False And Me.CheckSofbus.Value = Checked Then
                'If Me.CheckSofbus.Value = Checked Then
                    sEquipmentWork.bModel = True
                    sEquipmentWork.szModel = G_szPathEXEName & DEF_MODEL_NAME & Me.cbSofbus.Text & EXT_MDB
                    sEquipmentWork.szPrefixe = ""
                Else
                    sEquipmentWork.bModel = False
                    sEquipmentWork.szModel = ""
                    sEquipmentWork.szPrefixe = ""
                End If
            End If
        End If
        
        'donnees par defaut
        DefaultEquipmentStruct sEquipmentWork
        
        'positionne la validation
        bOK = True
        
        'apres le 1er enregistrement, ce n'est plus un nouvel enregistrement (fenetre conserve les donnees)
        sCommonWork.bNew = False
        
        'ferme fenetre
        Unload Me
    End If
    
End Sub

Private Sub TextAddress_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextAddress, KeyAscii)
End Sub

Private Sub TextCode_KeyPress(Index As Integer, KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextCode(Index), KeyAscii)
End Sub

Private Sub TextWait_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextWait, KeyAscii)
End Sub

Private Sub TextInactivity_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextInactivity, KeyAscii)
End Sub

Private Sub TextTimeout_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextTimeout, KeyAscii)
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
Dim szModelPath As String

    'libelles
    DllLoadResStrings Me
    Me.Caption = DllLoadResString(sSofbus.lTagEqpt)
    
    'init
    bOK = False
    
    'tabulations: ordonancement dans le meme ordre que les lignes
    Me.TextMnemo.TabIndex = LoadTabIndex(G_iTab, True)
    Me.TextDescription.TabIndex = LoadTabIndex(G_iTab)
    Me.cbSofbus.TabIndex = LoadTabIndex(G_iTab)
    Me.cbLacbus.TabIndex = LoadTabIndex(G_iTab)
    Me.CheckSofbus.TabIndex = LoadTabIndex(G_iTab)
    Me.TextAddress.TabIndex = LoadTabIndex(G_iTab)
    Me.TextCode(1).TabIndex = LoadTabIndex(G_iTab)
    Me.TextCode(2).TabIndex = LoadTabIndex(G_iTab)
    Me.TextPwd.TabIndex = LoadTabIndex(G_iTab)
    Me.cbPC.TabIndex = LoadTabIndex(G_iTab)
    Me.CheckHisto.TabIndex = LoadTabIndex(G_iTab)
    Me.CheckAlrm.TabIndex = LoadTabIndex(G_iTab)
    Me.CheckTime.TabIndex = LoadTabIndex(G_iTab)
    Me.TextInactivity.TabIndex = LoadTabIndex(G_iTab)
    Me.TextTimeout.TabIndex = LoadTabIndex(G_iTab)
    Me.TextRetries.TabIndex = LoadTabIndex(G_iTab)
    Me.TextWait.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdChanel.TabIndex = LoadTabIndex(G_iTab)
    Me.cbModels.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdMore.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdOK.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdClose.TabIndex = LoadTabIndex(G_iTab)
    
    'tailles maxi
    Me.TextDescription.MaxLength = DEVIO_LEN_OBJECT_DESCRIPTION
    Me.TextMnemo.MaxLength = DEVIO_LEN_OBJECT_NAME
    Me.TextAddress.MaxLength = Len(CStr(MAX_MODBUS_EQPT))
    Me.TextCode(1).MaxLength = LEN_CODE
    Me.TextCode(2).MaxLength = LEN_CODE
    Me.TextPwd.MaxLength = LEN_PASSWORD
    Me.TextInactivity.MaxLength = LEN_INACTIVITY
    Me.TextTimeout.MaxLength = LEN_TIMEOUT
    Me.TextRetries.MaxLength = LEN_RETRIES
    Me.TextWait.MaxLength = LEN_RESPONSE

    'chargement des modeles
    Me.cbModels.Clear
    
    'PC
    Me.cbPC.Clear
    Me.cbPC.AddItem CStr(IDX_PC_1 + 1), IDX_PC_1
    Me.cbPC.AddItem CStr(IDX_PC_2 + 1), IDX_PC_2
    Me.cbPC.AddItem CStr(IDX_PC_3 + 1), IDX_PC_3
    Me.cbPC.AddItem CStr(IDX_PC_4 + 1), IDX_PC_4
    Me.cbPC.ListIndex = IDX_PC_1
    
    szNpcArgIE = GetNpcArgumentIE(sCommonWork.szArgumentsIE)
    If szNpcArgIE <> "" Then
        For iIndex = 0 To Me.cbPC.ListCount - 1
            If Me.cbPC.List(iIndex) = szNpcArgIE Then
                Me.cbPC.ListIndex = iIndex
                Exit For
            End If
        Next iIndex
    Else
        szNpcArgIE = CStr(IDX_PC_1 + 1)
    End If
    
    Me.TextAddress.Text = ""
    Me.TextCode(1).Text = MIN_CODE_EQPT
    Me.TextCode(2).Text = MIN_CODE_EQPT
    Me.TextPwd.Text = ""
    Me.CheckHisto.Value = Checked
    Me.CheckAlrm.Value = Checked
    Me.CheckTime.Value = Checked
    
    Me.CheckSofbus.Visible = sSofbus.bVisible
    Me.CheckSofbus.Enabled = sSofbus.bEnabled
    Me.CheckSofbus.Value = sSofbus.iValue
    Me.CheckSofbus.Caption = sSofbus.szCaption
    
    If sCommonWork.bNew = True Then
        Me.TextDescription.Text = ""
        Me.TextMnemo.Text = ""
        Me.TextInactivity.Text = "0"
        Me.TextTimeout.Text = "0"
        Me.TextRetries.Text = DEF_SOFBUS_RETRIES
        Me.TextWait.Text = DEF_SOFBUS_RESPONSE

        'chargement combo equipement
        Call LoadComboEquipment(Me.cbSofbus, TDB_EQPT_S)
        
        If sSofbus.bVisible = True Then
            Call LoadComboEquipment(Me.cbLacbus, TDB_EQPT_L)
            Call CheckSofbus_Click
        End If
        
        'canaux
        For iIndex = 0 To MAX_CHANNEL - 1
            sEquipmentWork.sIhmChannelSelect(iIndex).usIDCanal = 0
            sEquipmentWork.sIhmChannelSelect(iIndex).usIDParamCanal = 0
            sEquipmentWork.sIhmChannelSelect(iIndex).szConnection = ""
        Next iIndex
        
        On Error GoTo ErrorPathModel
        If Right(App.Path, Len(CH_REP_BIN)) = CH_REP_BIN Then
            szModelPath = Mid(App.Path, 1, Len(App.Path) - Len(CH_REP_BIN)) & CH_REP_MODELS & "\" & Mid(App.EXEName, 1, Len(App.EXEName) - 4)
            Me.FileModel.Path = szModelPath
            Me.cbModels.Enabled = True
            Me.LabelModels.Enabled = True
        Else
            GoTo EndPathModel
        End If
        On Error GoTo 0
        GoTo NextPathModel
        
    Else
        Me.TextDescription.Text = sEquipmentWork.szDescription
        Me.TextMnemo.Text = sEquipmentWork.szNom
        Me.TextInactivity.Text = "0"
        Me.TextTimeout.Text = "0"
        Me.TextRetries.Text = sEquipmentWork.usMaxTentatives
        Me.TextWait.Text = sEquipmentWork.ulTimeOut
        
        Me.CheckHisto.Value = Unchecked
        Me.CheckAlrm.Value = Unchecked
        Me.CheckTime.Value = Unchecked
        
        Call LoadAddress
        Call LoadParam
        
        If sSofbus.bSofBus = True Then
            Me.cbSofbus.ListIndex = LoadComboEquipment(Me.cbSofbus, sSofbus.szTableEqpt, szFamily)
        Else
            Me.cbLacbus.ListIndex = LoadComboEquipment(Me.cbLacbus, sSofbus.szTableEqpt, szFamily)
        End If
        
        'blocage de la modification de la famille d'equipement pour ne pas casser les adresses des blocs ou des données
        Me.cbSofbus.Enabled = False
        Me.cbLacbus.Enabled = False
        
        GoTo EndPathModel
    End If
    
ErrorPathModel:
    MsgBox DllLoadResString(1215) & Chr(13) & szModelPath, vbExclamation, App.EXEName
    GoTo EndPathModel
    
    
NextPathModel:

    Me.FileModel.Pattern = "*" & CH_EXT_MODELS
    
    If Me.FileModel.ListCount > 0 Then
        For iIndex = 0 To Me.FileModel.ListCount - 1
            Me.cbModels.AddItem Mid(Me.FileModel.List(iIndex), 1, Len(Me.FileModel.List(iIndex)) - Len(CH_EXT_MODELS))
            
            If (Me.FileModel.Path & CH_BACKSLASH & Me.FileModel.List(iIndex)) = sEquipmentWork.szModel Then
                'memo de l'index
                Me.cbModels.ListIndex = iIndex
            End If
        Next iIndex
    End If
    
EndPathModel:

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

Private Sub DefaultEquipmentStruct(sStruct As S_IHM_EQUIPMENT)
    sStruct.usTypeLink = 0
End Sub

Private Function LoadAddress()
Dim iIndex As Integer
Dim szWord() As String
Dim iArg As Integer

    iArg = 0
    ReDim szWord(0)
    szWord(0) = sEquipmentWork.szAdresse
    iArg = GetArgLineKeyword(szWord())
    
    For iIndex = 1 To iArg
        If szWord(iIndex) = ARG_ADDRESS Then
            Me.TextAddress.Text = GetArgNextKeyword(szWord(), iIndex, iArg)
        ElseIf szWord(iIndex) = ARG_CODE1 Then
            Me.TextCode(1).Text = GetArgNextKeyword(szWord(), iIndex, iArg)
        ElseIf szWord(iIndex) = ARG_CODE2 Then
            Me.TextCode(2).Text = GetArgNextKeyword(szWord(), iIndex, iArg)
        End If
    Next iIndex
    
End Function

Private Function LoadParam()
Dim iIndex As Integer
Dim szWord() As String
Dim iArg As Integer
Dim iIndexPC As Integer
Dim szPC As String

    iArg = 0
    ReDim szWord(0)
    szWord(0) = sEquipmentWork.szParameter
    iArg = GetArgLineKeyword(szWord())
    
    For iIndex = 1 To iArg
        If szWord(iIndex) = ARG_EQPT Then
            szFamily = GetArgNextKeyword(szWord(), iIndex, iArg)
        ElseIf szWord(iIndex) = ARG_HISTO Then
            Me.CheckHisto.Value = Checked
        ElseIf szWord(iIndex) = ARG_ALRM Then
            Me.CheckAlrm.Value = Checked
        ElseIf szWord(iIndex) = ARG_TIME Then
            Me.CheckTime.Value = Checked
        ElseIf szWord(iIndex) = ARG_PC Then
            szPC = GetArgNextKeyword(szWord(), iIndex, iArg)
            For iIndexPC = 0 To Me.cbPC.ListCount - 1
                If Me.cbPC.List(iIndexPC) = szPC Then
                    Me.cbPC.ListIndex = iIndexPC
                    Exit For
                End If
            Next iIndexPC
        ElseIf szWord(iIndex) = ARG_PWD Then
            If Me.TextPwd.Enabled = True Then
                Me.TextPwd.Text = GetArgNextKeyword(szWord(), iIndex, iArg)
            End If
        End If
    Next iIndex
    
End Function

Private Sub cbEquipmentClick(combo As ComboBox, szTable As String)
Dim szReq As String
Dim rs As Recordset

    If combo.ListIndex <> COMBO_NO_SELECTION Then
        szReq = SELECTFROM & szTable & WHERE & COL_EQPT_ID & " = " & combo.ListIndex
        Set rs = sDBActiveX.dbActiveX.OpenRecordset(szReq)
        If rsCount(rs) = 1 Then
            Me.TextPwd.Enabled = rs(COL_EQPT_PWD)
            Me.CmdChanel.Enabled = rs(COL_EQPT_CHANNEL)
        End If
    Else
        Me.TextPwd.Enabled = True
    End If
    
    Me.LabelPwd.Enabled = Me.TextPwd.Enabled
    
    If Me.TextPwd.Enabled = False Then
        Me.TextPwd.Text = ""
    End If

End Sub

Private Function CheckEquipment() As Boolean
Dim szMessage As String
Dim bCheckSpace As Boolean
Dim iAnswer As Integer
Dim iIndex As Integer

    'init
    CheckEquipment = True
    szMessage = ""
    
    'verifications
    If Me.TextMnemo.Text = "" Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1221)
    End If
    
    If CheckDecimalText(Me.TextAddress.Text) = False Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1222)
    Else
        Me.TextAddress.Text = CLng(Me.TextAddress.Text)
        If CLng(Me.TextAddress.Text) < MIN_MODBUS_EQPT Or CLng(Me.TextAddress.Text) > MAX_MODBUS_EQPT Then
            szMessage = szMessage & Chr(13) & DllLoadResString(1230) & MIN_MODBUS_EQPT & DllLoadResString(1231) & MAX_MODBUS_EQPT
        End If
    End If
    
    For iIndex = 1 To 2
        If CheckDecimalText(Me.TextCode(iIndex).Text) = False Then
            szMessage = szMessage & Chr(13) & DllLoadResString(1224) & Me.LabelCode(iIndex).Caption
        Else
            Me.TextCode(iIndex).Text = CInt(Me.TextCode(iIndex).Text)
            If CInt(Me.TextCode(iIndex).Text) < MIN_CODE_EQPT Or CInt(Me.TextCode(iIndex).Text) > MAX_CODE_EQPT Then
                szMessage = szMessage & Chr(13) & DllLoadResString(1232) & iIndex & DllLoadResString(1233) & MIN_CODE_EQPT & DllLoadResString(1231) & MAX_CODE_EQPT
            End If
        End If
    Next iIndex
    
    If Me.cbSofbus.Visible = True Then
        If Me.cbSofbus.ListIndex = COMBO_NO_SELECTION Then
            szMessage = szMessage & Chr(13) & DllLoadResString(1223)
        End If
    End If
    
    If Me.cbLacbus.Visible = True Then
        If Me.cbLacbus.ListIndex = COMBO_NO_SELECTION Then
            szMessage = szMessage & Chr(13) & DllLoadResString(1223)
        End If
    End If
        
    If Me.CmdChanel.Enabled = True Then
        If sEquipmentWork.sIhmChannelSelect(0).usIDCanal = 0 Then
            szMessage = szMessage & Chr(13) & DllLoadResString(1235)
        End If
    End If
    
    If CheckDecimalText(Me.TextInactivity.Text) = False Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1229)
    Else
        Me.TextInactivity.Text = CLng(Me.TextInactivity.Text)
    End If
    
    If CheckDecimalText(Me.TextTimeout.Text) = False Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1226)
    Else
        Me.TextTimeout.Text = CLng(Me.TextTimeout.Text)
    End If
    
    If CheckDecimalText(Me.TextRetries.Text) = False Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1227)
    Else
        Me.TextRetries.Text = CInt(Me.TextRetries.Text)
    End If
    
    If CheckDecimalText(Me.TextWait.Text) = False Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1228)
    Else
        Me.TextWait.Text = CLng(Me.TextWait.Text)
    End If
    
    'affichage message d'erreur (sauf famille d'equipement si c'est le seul probleme)
    If szMessage <> "" Then
        MsgBox szMessage, vbExclamation, DllLoadResString(1220)
        CheckEquipment = False
    End If
    
End Function

