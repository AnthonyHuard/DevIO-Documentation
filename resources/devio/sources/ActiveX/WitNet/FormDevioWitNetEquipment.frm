VERSION 5.00
Begin VB.Form FormDevioWitNetEquipment 
   BorderStyle     =   1  'Fixed Single
   Caption         =   "FormDevioWitNetEquipment"
   ClientHeight    =   6255
   ClientLeft      =   45
   ClientTop       =   435
   ClientWidth     =   7440
   Icon            =   "FormDevioWitNetEquipment.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   ScaleHeight     =   6255
   ScaleWidth      =   7440
   StartUpPosition =   1  'CenterOwner
   Tag             =   "1200"
   Begin VB.CheckBox CheckTime 
      Caption         =   "Mise à l'heure automatique"
      Height          =   255
      Left            =   240
      TabIndex        =   35
      Tag             =   "1386"
      Top             =   2880
      Width           =   2295
   End
   Begin VB.CheckBox CheckAcquit 
      Caption         =   ".Acquittement automatique des alarmes"
      Height          =   255
      Left            =   240
      TabIndex        =   34
      Tag             =   "1385"
      Top             =   2400
      Width           =   3255
   End
   Begin VB.CheckBox CheckIdent 
      Caption         =   ".Trames échangées sans l'identité"
      Height          =   255
      Left            =   3840
      TabIndex        =   33
      Tag             =   "1384"
      Top             =   2400
      Width           =   3495
   End
   Begin VB.CommandButton CmdChanel 
      Caption         =   "..."
      Height          =   255
      Left            =   6720
      TabIndex        =   31
      Top             =   2880
      Width           =   495
   End
   Begin VB.FileListBox FileModel 
      Height          =   480
      Left            =   1080
      TabIndex        =   30
      TabStop         =   0   'False
      Top             =   5640
      Visible         =   0   'False
      Width           =   495
   End
   Begin VB.Frame FrameModel 
      Caption         =   ".Modèle d'équipement."
      Height          =   1335
      Left            =   120
      TabIndex        =   25
      Tag             =   "1212"
      Top             =   3840
      Width           =   6975
      Begin VB.TextBox TextPrefix 
         Enabled         =   0   'False
         Height          =   285
         Left            =   2280
         TabIndex        =   27
         Text            =   "TextPrefix"
         Top             =   840
         Width           =   975
      End
      Begin VB.ComboBox cbModels 
         Enabled         =   0   'False
         Height          =   315
         Left            =   2280
         Style           =   2  'Dropdown List
         TabIndex        =   26
         Top             =   360
         Width           =   4215
      End
      Begin VB.Label LabelModels 
         Caption         =   "Nom du modèle.:."
         Enabled         =   0   'False
         Height          =   255
         Left            =   240
         TabIndex        =   29
         Tag             =   "1213"
         Top             =   360
         Width           =   1335
      End
      Begin VB.Label LabelPrefix 
         Caption         =   "Préfixe des mnémoniques.:."
         Enabled         =   0   'False
         Height          =   255
         Left            =   240
         TabIndex        =   28
         Tag             =   "1214"
         Top             =   840
         Width           =   2055
      End
   End
   Begin VB.TextBox TextWait 
      Alignment       =   1  'Right Justify
      Height          =   285
      Left            =   5880
      TabIndex        =   23
      Text            =   "TextWait"
      Top             =   3360
      Width           =   975
   End
   Begin VB.CommandButton CmdHelp 
      Caption         =   "?"
      Height          =   255
      Left            =   6720
      TabIndex        =   21
      Top             =   1320
      Width           =   495
   End
   Begin VB.TextBox TextAccessCode 
      Height          =   285
      Left            =   5040
      TabIndex        =   20
      Text            =   "TextAccessCode"
      Top             =   1800
      Width           =   1455
   End
   Begin VB.TextBox TextTimeout 
      Alignment       =   1  'Right Justify
      Enabled         =   0   'False
      Height          =   285
      Left            =   5880
      TabIndex        =   17
      Text            =   "TextTimeout"
      Top             =   6360
      Visible         =   0   'False
      Width           =   975
   End
   Begin VB.TextBox TextRetries 
      Alignment       =   1  'Right Justify
      Height          =   285
      Left            =   1920
      TabIndex        =   13
      Text            =   "TextRetries"
      Top             =   3360
      Width           =   615
   End
   Begin VB.TextBox TextInactivity 
      Alignment       =   1  'Right Justify
      Enabled         =   0   'False
      Height          =   285
      Left            =   1920
      TabIndex        =   11
      Text            =   "TextInactivity"
      Top             =   6360
      Visible         =   0   'False
      Width           =   975
   End
   Begin VB.ComboBox cbEquipment 
      Height          =   315
      Left            =   1920
      Style           =   2  'Dropdown List
      TabIndex        =   10
      Top             =   1800
      Width           =   1215
   End
   Begin VB.TextBox TextAddress 
      Height          =   285
      Left            =   1320
      TabIndex        =   8
      Text            =   "TextAddress"
      Top             =   1320
      Width           =   5175
   End
   Begin VB.CommandButton CmdOK 
      Caption         =   ".Valider"
      Height          =   375
      Left            =   4320
      TabIndex        =   6
      Tag             =   "2"
      Top             =   5760
      Width           =   1335
   End
   Begin VB.CommandButton CmdClose 
      Cancel          =   -1  'True
      Caption         =   ".Fermer"
      Height          =   375
      Left            =   5880
      TabIndex        =   5
      Tag             =   "3"
      Top             =   5760
      Width           =   1335
   End
   Begin VB.CommandButton CmdMore 
      Caption         =   ".Avancé..."
      Height          =   375
      Left            =   2760
      TabIndex        =   4
      Tag             =   "99"
      Top             =   5760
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
   Begin VB.Label Label12 
      Alignment       =   1  'Right Justify
      Caption         =   ".Canaux de communication..."
      Height          =   255
      Left            =   3840
      TabIndex        =   32
      Tag             =   "120"
      Top             =   2880
      Width           =   2775
   End
   Begin VB.Label Label14 
      AutoSize        =   -1  'True
      Caption         =   " (ms)"
      Height          =   195
      Left            =   6840
      TabIndex        =   24
      Top             =   3480
      Width           =   330
   End
   Begin VB.Label Label13 
      Caption         =   "Attente réponse par défaut.:."
      Height          =   255
      Left            =   3840
      TabIndex        =   22
      Tag             =   "1209"
      Top             =   3360
      Width           =   2055
   End
   Begin VB.Line Line1 
      X1              =   120
      X2              =   7320
      Y1              =   5520
      Y2              =   5520
   End
   Begin VB.Image Image1 
      Height          =   570
      Left            =   120
      Picture         =   "FormDevioWitNetEquipment.frx":0442
      Stretch         =   -1  'True
      Top             =   5520
      Width           =   735
   End
   Begin VB.Label Label10 
      Caption         =   "Code d'accès.:."
      Height          =   255
      Left            =   3840
      TabIndex        =   19
      Tag             =   "1208"
      Top             =   1800
      Width           =   1215
   End
   Begin VB.Label Label9 
      AutoSize        =   -1  'True
      Caption         =   " (s)"
      Enabled         =   0   'False
      Height          =   195
      Left            =   6840
      TabIndex        =   18
      Top             =   6480
      Visible         =   0   'False
      Width           =   210
   End
   Begin VB.Label Label7 
      Caption         =   "Nombre de reprises.:."
      Height          =   255
      Left            =   240
      TabIndex        =   16
      Tag             =   "1206"
      Top             =   3360
      Width           =   1575
   End
   Begin VB.Label Label6 
      Caption         =   "Délai d'inactivité.:."
      Enabled         =   0   'False
      Height          =   255
      Left            =   240
      TabIndex        =   15
      Tag             =   "1204"
      Top             =   6360
      Visible         =   0   'False
      Width           =   1575
   End
   Begin VB.Label Label5 
      Caption         =   "Délai maximum de session.:."
      Enabled         =   0   'False
      Height          =   255
      Left            =   3840
      TabIndex        =   14
      Tag             =   "1205"
      Top             =   6360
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
      Top             =   6480
      Visible         =   0   'False
      Width           =   210
   End
   Begin VB.Label Label8 
      Caption         =   "Famille d'équipement.:."
      Height          =   255
      Left            =   240
      TabIndex        =   9
      Tag             =   "1203"
      Top             =   1800
      Width           =   1695
   End
   Begin VB.Label Label4 
      Caption         =   "Identité.:."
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
Attribute VB_Name = "FormDevioWitNetEquipment"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit


Const MAX_WORD_PARAMETER = 7 'Modif CF +3
Const IDX_KEYWORD_1 = 0
Const IDX_KEYWORD_2 = 2
Const IDX_KEYWORD_3 = 3


Dim bOK As Boolean


Private Sub Check1_Click()

End Sub

Private Sub CmdChanel_Click()
    'FormDevioChanel.Show vbModal
    FormChannelSelect.Show vbModal
End Sub

Private Sub CmdClose_Click()
    
    'ferme fenetre
    Unload Me
    
End Sub

Private Sub CmdHelp_Click()
Dim szMessage As String

    szMessage = Chr(13) & _
    DllLoadResString(1241) & Chr(13) & _
    DllLoadResString(1246) & Chr(13) & _
    Chr(13) & _
    DllLoadResString(1243) & Chr(13) & _
    DllLoadResString(1244) & Chr(13) & _
    DllLoadResString(1242) & Chr(13)
    
    MsgBox szMessage, vbQuestion, DllLoadResString(1240)
    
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
        sEquipmentWork.ulTimeOut = CLng(Me.TextWait.Text)
        
        sEquipmentWork.szParameter = SaveParameters
        
        If Me.TextAddress.Text = "" Then
            sEquipmentWork.szAdresse = DEVIO_NO_ADDRESS
        Else
            sEquipmentWork.szAdresse = Me.TextAddress.Text
        End If
        
        'connexion physique
        If sEquipmentWork.sIhmChannelSelect(0).usIDCanal > ID_NULL_ENTITY Then
            sEquipmentWork.bConnectPhysique = True
        Else
            sEquipmentWork.bConnectPhysique = False
        End If
        
        'modele
        If Me.cbModels.ListIndex <> COMBO_NO_SELECTION Then
            sEquipmentWork.bModel = True
            sEquipmentWork.szModel = Me.FileModel.Path & "\" & Me.cbModels.Text & CH_EXT_MODELS
            sEquipmentWork.szPrefixe = Me.TextPrefix.Text
        Else
            sEquipmentWork.bModel = False
            sEquipmentWork.szModel = ""
            sEquipmentWork.szPrefixe = ""
        End If
        
        'donnees par defaut
        DefaultEquipmentStruct sEquipmentWork
        
        'positionne la validation
        bOK = True
        
        'ferme fenetre
        Unload Me
    End If
    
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
Dim szModelPath As String
Dim iIndex As Integer
Dim szFamily As String

    'libelles
    DllLoadResStrings Me
    
    'init
    bOK = False
    
    'tabulations: ordonancement dans le meme ordre que les lignes
    Me.TextMnemo.TabIndex = LoadTabIndex(G_iTab, True)
    Me.TextDescription.TabIndex = LoadTabIndex(G_iTab)
    Me.TextAddress.TabIndex = LoadTabIndex(G_iTab)
    Me.cbEquipment.TabIndex = LoadTabIndex(G_iTab)
    Me.TextAccessCode.TabIndex = LoadTabIndex(G_iTab)
    Me.CheckAcquit.TabIndex = LoadTabIndex(G_iTab)
    Me.CheckIdent.TabIndex = LoadTabIndex(G_iTab)
    Me.CheckTime.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdChanel.TabIndex = LoadTabIndex(G_iTab)
    Me.TextInactivity.TabIndex = LoadTabIndex(G_iTab)
    Me.TextTimeout.TabIndex = LoadTabIndex(G_iTab)
    Me.TextRetries.TabIndex = LoadTabIndex(G_iTab)
    Me.TextWait.TabIndex = LoadTabIndex(G_iTab)
    Me.cbModels.TabIndex = LoadTabIndex(G_iTab)
    Me.TextPrefix.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdMore.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdOK.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdClose.TabIndex = LoadTabIndex(G_iTab)
    
    'tailles maxi
    Me.TextDescription.MaxLength = DEVIO_LEN_OBJECT_DESCRIPTION
    Me.TextMnemo.MaxLength = DEVIO_LEN_OBJECT_NAME
    Me.TextAddress.MaxLength = DEVIO_LEN_ADDRESS
    Me.TextAccessCode.MaxLength = LEN_ACCESS_CODE
    Me.TextInactivity.MaxLength = LEN_INACTIVITY
    Me.TextTimeout.MaxLength = LEN_TIMEOUT
    Me.TextRetries.MaxLength = LEN_RETRIES
    Me.TextWait.MaxLength = LEN_RESPONSE
    Me.TextPrefix.MaxLength = LEN_PREFIX

    'initialisation des donnees
    Me.TextPrefix.Text = ""
    
    'chargement des modeles
    Me.cbModels.Clear
    
    Me.TextAccessCode.Text = ""
    
    If sCommonWork.bNew = True Then
        Me.TextDescription.Text = ""
        Me.TextMnemo.Text = ""
        Me.TextAddress.Text = ""
        Me.TextInactivity.Text = "0"
        Me.TextTimeout.Text = "0"
        Me.TextRetries.Text = DEF_WITNET_RETRIES
        Me.TextWait.Text = DEF_WITNET_RESPONSE
        
        'chargement combo equipement
        LoadComboEquipment Me.cbEquipment
        Me.cbEquipment.ListIndex = COMBO_NO_SELECTION
        
        'canaux
        For iIndex = 0 To MAX_CHANNEL - 1
            sEquipmentWork.sIhmChannelSelect(iIndex).usIDCanal = 0
            sEquipmentWork.sIhmChannelSelect(iIndex).usIDParamCanal = 0
            sEquipmentWork.sIhmChannelSelect(iIndex).szConnection = ""
        Next iIndex
        'sEquipmentWork.sIhmChannelSelect(0).usIDCanal = ID_NULL_ENTITY
        'sEquipmentWork.sIhmChannelSelect(0).usIDParamCanal = ID_NULL_ENTITY
    
        On Error GoTo ErrorPathModel
        If Right(App.Path, Len(CH_REP_BIN)) = CH_REP_BIN Then
            szModelPath = Mid(App.Path, 1, Len(App.Path) - Len(CH_REP_BIN)) & CH_REP_MODELS & "\" & Mid(App.EXEName, 1, Len(App.EXEName) - 4)
            Me.FileModel.Path = szModelPath
            Me.cbModels.Enabled = True
            Me.LabelModels.Enabled = True
            Me.LabelPrefix.Enabled = True
            Me.TextPrefix.Enabled = True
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
        
        If sEquipmentWork.szAdresse = DEVIO_NO_ADDRESS Then
            Me.TextAddress.Text = ""
        Else
            Me.TextAddress.Text = sEquipmentWork.szAdresse
        End If
        
        szFamily = DataParametersLoad(sEquipmentWork.szParameter)
        Me.cbEquipment.ListIndex = LoadComboEquipment(Me.cbEquipment, szFamily)
        
        'blocage de la modification de la famille d'equipement pour ne pas casser les adresses des blocs ou des données
        Me.cbEquipment.Enabled = False
        
        'Ajout CF 10/12/07
        If szFamily = "0" Then
            Me.CheckTime.Enabled = False
       End If
            
        GoTo EndPathModel
    End If
    
ErrorPathModel:
    MsgBox DllLoadResString(1215) & Chr(13) & szModelPath, vbExclamation, ""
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
    Else
        Me.TextPrefix.Enabled = False
        Me.LabelPrefix.Enabled = False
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

    'sStruct.usIDEq
    'sStruct.usIDInterfEquipements
    sStruct.usTypeLink = 0
    
End Sub

Private Function DataParametersLoad(szParam As String) As String
Dim iIndex As Integer
Dim szWord() As String
Dim iArg As Integer
Dim szCode As String

    DataParametersLoad = "0"
    
    iArg = 0
    ReDim szWord(0)
    szWord(0) = szParam
    iArg = GetArgLineKeyword(szWord())
    
    For iIndex = 1 To iArg
        If szWord(iIndex) = CH_FAMILY Then
            DataParametersLoad = GetArgNextKeyword(szWord(), iIndex, iArg)
        ElseIf szWord(iIndex) = CH_CODE Then
            'PWD prioritaire a CODE (vient de l'AD donc correct)
            If Me.TextAccessCode.Text = "" Then
                'le CODE est entre double cotes
                szCode = GetArgNextKeyword(szWord(), iIndex, iArg)
                Me.TextAccessCode.Text = Mid(szCode, 1 + Len(CH_2COTES), Len(szCode) - 2 * Len(CH_2COTES))
            End If
        ElseIf szWord(iIndex) = ARG_PWD Then
            'le PWD n'est pas entre double cotes
            szCode = GetArgNextKeyword(szWord(), iIndex, iArg)
            Me.TextAccessCode.Text = szCode
        ElseIf szWord(iIndex) = ARG_USER Then
            'rien
        ElseIf szWord(iIndex) = NO_ADDRESSE_INTO_FRAME Then
            Me.CheckIdent.Value = Checked
        ElseIf szWord(iIndex) = ARG_ALRM Then
            Me.CheckAcquit.Value = Checked
        ElseIf szWord(iIndex) = ARG_TIME Then
            Me.CheckTime.Value = Checked
        End If
    Next iIndex

End Function

Public Function SaveParameters() As String
Dim szParameters As String
    
    'init
    SaveParameters = ""
    
    'Modif CF 26/11/07
    If Me.TextAccessCode.Text <> "" Then
        SaveParameters = CH_CODE & CH_SPACE & CH_2COTES & Me.TextAccessCode.Text & CH_2COTES
    
        If Me.CheckAcquit.Value = Checked Then
            'parametre "acquit" au milieu !
            SaveParameters = SaveParameters & CH_SPACE & ARG_ALRM
        End If
        If Me.cbEquipment.ListIndex <> 0 Then
            'pas prendre en compte pour les forces
            If Me.CheckTime.Value = Checked Then
                'parametre "mise à l'heure" au milieu !
                SaveParameters = SaveParameters & CH_SPACE & ARG_TIME
            End If
        End If
        If Me.CheckIdent.Value = Checked Then
            'parametres "no adresse" "acquit" au milieu !
            SaveParameters = SaveParameters & CH_SPACE & NO_ADDRESSE_INTO_FRAME
        End If
        'family en dernier
        SaveParameters = SaveParameters & CH_SPACE & CH_FAMILY & CH_SPACE & Me.cbEquipment.ListIndex
    End If
    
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
        szMessage = szMessage & Chr(13) & DllLoadResString(1221)
    End If
    
    If Me.TextAddress.Text = "" Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1222)
    End If
    
    If Me.cbEquipment.ListIndex = COMBO_NO_SELECTION Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1223)
    End If
    
    If Me.TextAccessCode.Text = "" Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1224)
    Else
        bCheckSpace = CheckSpace(Me.TextAccessCode.Text)
        If bCheckSpace = False Then
            szMessage = szMessage & Chr(13) & DllLoadResString(1225)
        End If
    End If
    
    If sEquipmentWork.sIhmChannelSelect(0).usIDCanal = 0 Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1235)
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



