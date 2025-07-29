VERSION 5.00
Object = "{A48F4EE0-B408-4376-B4C9-BC9CF6E16EBC}#1.0#0"; "AXISME~1.DLL"
Begin VB.Form FormDevioAxisEquipment 
   BorderStyle     =   1  'Fixed Single
   Caption         =   "FormDevioAxisEquipment"
   ClientHeight    =   6735
   ClientLeft      =   45
   ClientTop       =   435
   ClientWidth     =   8655
   Icon            =   "FormDevioAxisEquipment.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   ScaleHeight     =   6735
   ScaleWidth      =   8655
   ShowInTaskbar   =   0   'False
   StartUpPosition =   1  'CenterOwner
   Tag             =   "1200"
   Begin VB.ComboBox cbAccess 
      Height          =   315
      Left            =   1920
      Style           =   2  'Dropdown List
      TabIndex        =   25
      Top             =   2880
      Width           =   2535
   End
   Begin VB.PictureBox Picture1 
      Height          =   2895
      Left            =   4680
      ScaleHeight     =   2835
      ScaleWidth      =   3795
      TabIndex        =   22
      Top             =   1320
      Width           =   3855
      Begin AXISMEDIACONTROLLibCtl.AxisMediaControl amcCamera 
         Height          =   2895
         Left            =   0
         TabIndex        =   23
         TabStop         =   0   'False
         Top             =   0
         Visible         =   0   'False
         Width           =   3855
         _cx             =   6800
         _cy             =   5106
         MediaURL        =   ""
         AutoStart       =   0   'False
         UIMode          =   "none"
         Mute            =   0   'False
         Volume          =   30
         MediaUsername   =   ""
         MediaPassword   =   ""
         NetworkTimeout  =   15000
         MediaType       =   "auto-sense"
         FullScreen      =   0   'False
         MediaFile       =   ""
         StretchToFit    =   0   'False
         ShowToolbar     =   0   'False
         ShowStatusBar   =   -1  'True
         PTZControlURL   =   ""
         MPEG2VideoDecodingMode=   3
      End
   End
   Begin VB.CommandButton cmdView 
      Caption         =   ".Visualiser."
      Height          =   375
      Left            =   3120
      TabIndex        =   21
      Tag             =   "1208"
      Top             =   3480
      Width           =   1335
   End
   Begin VB.FileListBox FileModel 
      Height          =   480
      Left            =   1680
      TabIndex        =   17
      TabStop         =   0   'False
      Top             =   6120
      Visible         =   0   'False
      Width           =   495
   End
   Begin VB.TextBox TextIp 
      Height          =   285
      Left            =   1320
      TabIndex        =   16
      Text            =   "TextIp"
      Top             =   1440
      Width           =   3135
   End
   Begin VB.Frame FrameModel 
      Caption         =   ".Modèle de caméra."
      Height          =   1335
      Left            =   240
      TabIndex        =   14
      Tag             =   "1210"
      Top             =   4440
      Width           =   6015
      Begin VB.ComboBox cbModels 
         Enabled         =   0   'False
         Height          =   315
         Left            =   1560
         Style           =   2  'Dropdown List
         TabIndex        =   20
         Top             =   360
         Width           =   4215
      End
      Begin VB.TextBox TextPrefix 
         Enabled         =   0   'False
         Height          =   285
         Left            =   3000
         TabIndex        =   18
         Text            =   "TextPrefix"
         Top             =   840
         Width           =   975
      End
      Begin VB.Label LabelPrefix 
         Caption         =   "Préfixe des mnémoniques du modèle.:."
         Enabled         =   0   'False
         Height          =   255
         Left            =   240
         TabIndex        =   19
         Tag             =   "1209"
         Top             =   840
         Width           =   2775
      End
      Begin VB.Label LabelModels 
         Caption         =   "Nom du modèle.:."
         Enabled         =   0   'False
         Height          =   255
         Left            =   240
         TabIndex        =   15
         Tag             =   "1212"
         Top             =   360
         Width           =   1335
      End
   End
   Begin VB.Frame Frame1 
      Caption         =   ".Module AXIS serveur vidéo."
      Height          =   855
      Left            =   240
      TabIndex        =   11
      Tag             =   "1206"
      Top             =   3360
      Width           =   2415
      Begin VB.ComboBox cbCamera 
         Height          =   315
         Left            =   1560
         Style           =   2  'Dropdown List
         TabIndex        =   12
         Top             =   360
         Width           =   615
      End
      Begin VB.Label Label11 
         Caption         =   "Numéro caméra.:."
         Height          =   255
         Left            =   240
         TabIndex        =   13
         Tag             =   "1207"
         Top             =   360
         Width           =   1335
      End
   End
   Begin VB.TextBox TextPwd 
      Height          =   285
      Left            =   1320
      TabIndex        =   8
      Text            =   "TextPwd"
      Top             =   2400
      Width           =   3135
   End
   Begin VB.TextBox TextUser 
      Height          =   285
      Left            =   1320
      TabIndex        =   7
      Text            =   "TextUser"
      Top             =   1920
      Width           =   3135
   End
   Begin VB.CommandButton CmdOK 
      Caption         =   ".Valider"
      Height          =   375
      Left            =   5520
      TabIndex        =   5
      Tag             =   "2"
      Top             =   6240
      Width           =   1335
   End
   Begin VB.CommandButton CmdClose 
      Cancel          =   -1  'True
      Caption         =   ".Fermer"
      Height          =   375
      Left            =   7080
      TabIndex        =   4
      Tag             =   "3"
      Top             =   6240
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
   Begin VB.Label Label6 
      Caption         =   "Paramètres d'accès.:."
      Height          =   255
      Left            =   240
      TabIndex        =   24
      Tag             =   "1216"
      Top             =   2880
      Width           =   1695
   End
   Begin VB.Label Label5 
      Caption         =   "Mot de passe.:."
      Height          =   255
      Left            =   240
      TabIndex        =   10
      Tag             =   "1205"
      Top             =   2400
      Width           =   1095
   End
   Begin VB.Label Label4 
      Caption         =   "Utilisateur.:."
      Height          =   255
      Left            =   240
      TabIndex        =   9
      Tag             =   "1204"
      Top             =   1920
      Width           =   1095
   End
   Begin VB.Label Label3 
      Caption         =   "Adresse IP.:."
      Height          =   255
      Left            =   240
      TabIndex        =   6
      Tag             =   "1203"
      Top             =   1440
      Width           =   1095
   End
   Begin VB.Image Image1 
      Height          =   510
      Left            =   120
      Picture         =   "FormDevioAxisEquipment.frx":0442
      Top             =   6000
      Width           =   1440
   End
   Begin VB.Line Line1 
      X1              =   120
      X2              =   8520
      Y1              =   6000
      Y2              =   6000
   End
   Begin VB.Label Label2 
      Caption         =   "Description.:."
      Height          =   255
      Left            =   240
      TabIndex        =   1
      Tag             =   "1202"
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
Attribute VB_Name = "FormDevioAxisEquipment"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Const MAX_WORD_PARAMETER = 8
Const IDX_KEYWORD_1 = 0
Const IDX_KEYWORD_2 = 2
Const IDX_KEYWORD_3 = 4
Const IDX_KEYWORD_4 = 6

Dim bOK As Boolean

Dim bLoading As Boolean


Private Sub CmdClose_Click()
    
    'ferme fenetre
    Unload Me
    
End Sub

Private Sub CmdOK_Click()

    'verification des données
    If CheckEquipment = True Then
        'renseignement struct
        
        'enregistrement a faire
        sCommonWork.bCancel = False
        'apres le 1er enregistrement, ce n'est plus un nouvel enregistrement (fenetre conserve les donnees)
        'sCommonWork.bNew = False
        
        'struct de donnees
        sEquipmentWork.szNom = Me.TextMnemo.Text
        sEquipmentWork.szDescription = Me.TextDescription.Text
        sEquipmentWork.szAdresse = Me.TextIp.Text
        sEquipmentWork.szParameter = SaveParameters
        
        If sCommonWork.bNew = True Then
            sEquipmentWork.bModel = True
            'sEquipmentWork.szModel = G_szModel
            sEquipmentWork.szModel = Me.FileModel.Path & "\" & Me.cbModels.Text & CH_EXT_MODELS
            sEquipmentWork.szPrefixe = Me.TextPrefix.Text
        Else
            sEquipmentWork.bModel = False
            sEquipmentWork.szModel = ""
            sEquipmentWork.szPrefixe = ""
        End If
        
        'apres le 1er enregistrement, ce n'est plus un nouvel enregistrement (fenetre conserve les donnees)
        'pour pouvoir reprendre les informations en cas de non validation par DevIO
        'restera donc en mode création (et non edition)
        'sCommonWork.bNew = False
        
        'equipement en OPC
        sAdvanceWork.bOpc = True
        
        'donnees par defaut
        DefaultEquipmentStruct sEquipmentWork
        
        'positionne la validation
        bOK = True
        
        'ferme fenetre
        Unload Me
    End If
    
End Sub

Private Sub cmdView_Click()

    If Me.TextIp.Text <> "" Then
        Me.MousePointer = 11
        
        'arret preallable par securite
        Me.amcCamera.Stop
        
        Me.amcCamera.MediaUsername = Me.TextUser.Text 'non obligatoire
        Me.amcCamera.MediaPassword = Me.TextPwd.Text 'non obligatoire
        
        ' Set the PTZ properties
        Me.amcCamera.PTZControlURL = "http://" & Me.TextIp.Text & "/axis-cgi/com/ptz.cgi"
        Me.amcCamera.UIMode = "ptz-absolute"
        
        'parameters
        Me.amcCamera.StretchToFit = True
        Me.amcCamera.AutoStart = True
        Me.amcCamera.EnableContextMenu = True
        Me.amcCamera.EnableReconnect = True
        
        ' Set the media URL and the media type
        On Error GoTo ErrorCameraView
        Me.amcCamera.MediaURL = "http://" & Me.TextIp.Text & "/axis-cgi/mjpg/video.cgi"
        On Error GoTo 0
        
        'amcCamera.MediaType = "mjpeg-unicast"
        Me.amcCamera.Visible = True
        
        Me.MousePointer = 0
    Else
        MsgBox DllLoadResString(1214), vbExclamation, Me.cmdView.Caption
    End If

    GoTo EndCameraView
    
ErrorCameraView:
    Me.MousePointer = 0
    
    MsgBox DllLoadResString(1215), vbCritical, Me.cmdView.Caption
    
EndCameraView:

End Sub

Private Sub TextIp_Change()
    Me.amcCamera.Stop
    Me.amcCamera.Visible = False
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

    'libelles
    DllLoadResStrings Me
    
    'init
    bOK = False
    bLoading = True
    'G_szModel = ""
    
    'tabulations: ordonancement dans le meme ordre que les lignes
    Me.TextMnemo.TabIndex = LoadTabIndex(G_iTab, True)
    Me.TextDescription.TabIndex = LoadTabIndex(G_iTab)
    Me.TextIp.TabIndex = LoadTabIndex(G_iTab)
    Me.TextUser.TabIndex = LoadTabIndex(G_iTab)
    Me.TextPwd.TabIndex = LoadTabIndex(G_iTab)
    Me.cbAccess.TabIndex = LoadTabIndex(G_iTab)
    Me.cmdView.TabIndex = LoadTabIndex(G_iTab)
    Me.cbCamera.TabIndex = LoadTabIndex(G_iTab)
    
    If sCommonWork.bNew = True Then
        Me.cbModels.TabIndex = LoadTabIndex(G_iTab)
        Me.TextPrefix.TabIndex = LoadTabIndex(G_iTab)
        'Me.CmdModel.TabIndex = LoadTabIndex(G_iTab)
    Else
        Me.cbModels.TabStop = False
        Me.TextPrefix.TabStop = False
        'Me.CmdModel.TabStop = False
    End If
    
    Me.CmdOK.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdClose.TabIndex = LoadTabIndex(G_iTab)
    
    
    'tailles maxi
    Me.TextDescription.MaxLength = DEVIO_LEN_OBJECT_DESCRIPTION
    Me.TextMnemo.MaxLength = DEVIO_LEN_OBJECT_NAME
    Me.TextIp.MaxLength = DEVIO_LEN_ADDRESS_EQUIPMENT
    Me.TextUser.MaxLength = (DEVIO_LEN_PARAMETERS - Len(ARG_USER) - 2 - Len(ARG_PWD) - 2 - Len(ARG_CAMERA) - 1 - Len(CStr(MAX_CAMERA_NUMBER)) - 1 - Len(ARG_ACCESS) - 1 - Len(MAX_ACCESS_PARAMETER)) / 2
    Me.TextPwd.MaxLength = Me.TextUser.MaxLength
    Me.TextPrefix.MaxLength = LEN_PREFIX
    
    'chargement combo
    Me.cbCamera.Clear
    Me.cbCamera.AddItem CH_SPACE, COMBO_NO_CAMERA
    For iIndex = 1 To MAX_CAMERA_NUMBER
        Me.cbCamera.AddItem CStr(iIndex), iIndex
    Next iIndex
    
    Me.cbAccess.Clear
    Me.cbAccess.AddItem CH_SPACE, COMBO_NO_ACCESS
    Me.cbAccess.AddItem AP_VIEWER, IDX_VIEWER
    Me.cbAccess.AddItem AP_OPERATOR, IDX_OPERATOR
    Me.cbAccess.AddItem AP_ADMINISTRATOR, IDX_ADMINISTRATOR
    
    'initialisation des donnees
    Me.TextUser.Text = ""
    Me.TextPwd.Text = ""
    Me.cbCamera.ListIndex = COMBO_NO_SELECTION
    'Me.LabelModel.Caption = ""
    Me.TextPrefix.Text = ""
    Me.cbAccess.ListIndex = COMBO_NO_SELECTION
    
    'chargement des modeles
    Me.cbModels.Clear
    
    If sCommonWork.bNew = True Then
        'Me.TextDescription.Text = ""
        'Me.TextMnemo.Text = ""
        'Me.TextIp.Text = ""
        
        'reprendre les informations en cas de non validation par DevIO (reste en mode creation)
        Me.TextDescription.Text = sEquipmentWork.szDescription
        Me.TextMnemo.Text = sEquipmentWork.szNom
        Me.TextIp.Text = sEquipmentWork.szAdresse
        LoadParameters sEquipmentWork.szParameter
        Me.TextPrefix.Text = sEquipmentWork.szPrefixe
        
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
        Me.TextIp.Text = sEquipmentWork.szAdresse
        LoadParameters sEquipmentWork.szParameter
        
        GoTo EndPathModel
    End If
    
    
    
ErrorPathModel:
    MsgBox DllLoadResString(1213) & Chr(13) & szModelPath, vbExclamation, ""
    Me.CmdOK.Enabled = False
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
        MsgBox DllLoadResString(1230) & Chr(13) & Me.FileModel.Path, vbExclamation, ""
        Me.CmdOK.Enabled = False
    End If

EndPathModel:
    
    bLoading = False
    
    'modalite de la fenetre
    SetWindowPosTOPMOST Me.hWnd
    
    'si modif interdite
    If sCommonWork.bCancel = True Then
        Me.CmdOK.Enabled = False
    End If
    
End Sub

Private Sub Form_Unload(Cancel As Integer)
    
    'arret par securite
    Me.amcCamera.Stop

    If bOK = False Then
        'pas d'enregistrement a faire
        sCommonWork.bCancel = True
        'apres le 1er enregistrement, ce n'est plus un nouvel enregistrement (fenetre conserve les donnees)
        sCommonWork.bNew = False
    End If

End Sub

Private Sub DefaultEquipmentStruct(sStruct As S_IHM_EQUIPMENT)
Dim iIndex As Integer

    'sStruct.usIDEq
    'sStruct.usIDInterfEquipements
    
    For iIndex = 0 To MAX_CHANNEL - 1
        sStruct.sIhmChannelSelect(iIndex).usIDCanal = 0
        sStruct.sIhmChannelSelect(iIndex).usIDParamCanal = 0
        sStruct.sIhmChannelSelect(iIndex).szConnection = ""
    Next iIndex
    sStruct.sIhmChannelSelect(0).usIDCanal = ID_NULL_ENTITY
    sStruct.sIhmChannelSelect(0).usIDParamCanal = ID_NULL_ENTITY
    
    sStruct.bConnectPhysique = False
    sStruct.ulInactivite = 0
    sStruct.ulTimeOut = 0
    sStruct.ulTimeOutSession = 0
    sStruct.usMaxTentatives = 0
    sStruct.usTypeLink = 0

End Sub

Private Sub LoadParameters(szParameters)
Dim iIndex As Integer
Dim szWord(MAX_WORD_PARAMETER) As String
Dim iWord As Integer
Dim iPosition As Integer

    'init
    iWord = 0
    iPosition = 1
    
    If sEquipmentWork.szParameter <> "" Then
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
        
        'repartition des parametres
        For iIndex = 0 To MAX_WORD_PARAMETER - 1 Step 2
            LoadKeywordParameter szWord(iIndex), szWord(iIndex + 1)
        Next iIndex
    
    End If
    
End Sub

Private Function LoadKeywordParameter(szKeyWord, szParameter)
    
    If szKeyWord = ARG_USER Then
        Me.TextUser.Text = szParameter
    ElseIf szKeyWord = ARG_PWD Then
        Me.TextPwd.Text = szParameter
    ElseIf szKeyWord = ARG_CAMERA Then
        If CInt(szParameter) <= MAX_CAMERA_NUMBER Then
            Me.cbCamera.ListIndex = CInt(szParameter)
        End If
    ElseIf szKeyWord = ARG_ACCESS Then
        If szParameter = UCase(AP_VIEWER) Then
            Me.cbAccess.ListIndex = IDX_VIEWER
        ElseIf szParameter = UCase(AP_OPERATOR) Then
            Me.cbAccess.ListIndex = IDX_OPERATOR
        ElseIf szParameter = UCase(AP_ADMINISTRATOR) Then
            Me.cbAccess.ListIndex = IDX_ADMINISTRATOR
        Else
            Me.cbAccess.ListIndex = COMBO_NO_SELECTION
        End If
    End If
    
End Function

Public Function SaveParameters() As String
    
    'obligatoire
    SaveParameters = ARG_USER & CH_SPACE & Me.TextUser.Text
    
    'non obligatoires
    If Me.TextPwd.Text <> "" Then
        SaveParameters = SaveParameters & CH_SPACE & ARG_PWD & CH_SPACE & Me.TextPwd.Text
    End If
    
    If Me.cbCamera.ListIndex <> COMBO_NO_SELECTION And Me.cbCamera.ListIndex <> COMBO_NO_CAMERA Then
        SaveParameters = SaveParameters & CH_SPACE & ARG_CAMERA & CH_SPACE & Me.cbCamera.Text
    End If
    
    If Me.cbAccess.ListIndex <> COMBO_NO_SELECTION And Me.cbAccess.ListIndex <> COMBO_NO_ACCESS Then
        SaveParameters = SaveParameters & CH_SPACE & ARG_ACCESS & CH_SPACE & UCase(Me.cbAccess.Text)
    End If
    
End Function

Private Function CheckEquipment() As Boolean
Dim szMessage As String

    'init
    CheckEquipment = True
    szMessage = ""
    
    'verifications
    If Me.TextMnemo.Text = "" Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1221)
    End If
    
    If Me.TextIp.Text = "" Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1222)
    End If
    
    If Me.TextUser.Text = "" Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1223)
    Else
        If CheckSpace(Me.TextUser.Text) = False Then
            szMessage = szMessage & Chr(13) & DllLoadResString(1224)
        End If
    End If
    
    If Me.TextPwd.Text <> "" Then
        If CheckSpace(Me.TextPwd.Text) = False Then
            szMessage = szMessage & Chr(13) & DllLoadResString(1225)
        End If
    End If
    
    If sCommonWork.bNew = True Then
        If Me.cbModels.ListIndex = COMBO_NO_SELECTION Then
            szMessage = szMessage & Chr(13) & DllLoadResString(1226)
        End If
        
        If Me.TextPrefix.Text <> "" Then
            If CheckMnemo(Me.TextPrefix.Text) = False Then
                szMessage = szMessage & Chr(13) & DllLoadResString(1229)
            End If
        End If
    End If
    
    'affichage message d'erreur + retour
    If szMessage <> "" Then
        MsgBox szMessage, vbExclamation, DllLoadResString(1220)
        CheckEquipment = False
    End If
    
End Function

