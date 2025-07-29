VERSION 5.00
Begin VB.Form FormDevioAxEquipment 
   BorderStyle     =   1  'Fixed Single
   Caption         =   "FormDevioNapBusEquipment"
   ClientHeight    =   5175
   ClientLeft      =   45
   ClientTop       =   435
   ClientWidth     =   7575
   Icon            =   "FormDevioNapBusEquipment.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   ScaleHeight     =   5175
   ScaleWidth      =   7575
   StartUpPosition =   1  'CenterOwner
   Tag             =   "1200"
   Begin VB.TextBox TextName 
      Height          =   285
      Left            =   3840
      TabIndex        =   37
      Text            =   "TextName"
      Top             =   1320
      Width           =   3495
   End
   Begin VB.TextBox TextFT 
      Alignment       =   1  'Right Justify
      Height          =   285
      Left            =   6000
      TabIndex        =   34
      Text            =   "TextFT"
      Top             =   2760
      Visible         =   0   'False
      Width           =   615
   End
   Begin VB.TextBox TextFS 
      Alignment       =   1  'Right Justify
      Height          =   285
      Left            =   6480
      TabIndex        =   32
      Text            =   "TextFS"
      Top             =   2280
      Width           =   615
   End
   Begin VB.TextBox TextPwd 
      Height          =   285
      Left            =   1440
      TabIndex        =   28
      Text            =   "TextPwd"
      Top             =   2280
      Width           =   2655
   End
   Begin VB.ComboBox cbModels 
      Enabled         =   0   'False
      Height          =   315
      Left            =   1920
      Style           =   2  'Dropdown List
      TabIndex        =   26
      Top             =   3840
      Width           =   4215
   End
   Begin VB.CommandButton CmdChanel 
      Caption         =   "..."
      Height          =   255
      Left            =   2400
      TabIndex        =   24
      Top             =   2760
      Width           =   495
   End
   Begin VB.FileListBox FileModel 
      Height          =   480
      Left            =   1920
      TabIndex        =   23
      TabStop         =   0   'False
      Top             =   4560
      Visible         =   0   'False
      Width           =   495
   End
   Begin VB.TextBox TextWait 
      Alignment       =   1  'Right Justify
      Height          =   285
      Left            =   6000
      TabIndex        =   21
      Text            =   "TextWait"
      Top             =   3240
      Width           =   975
   End
   Begin VB.TextBox TextUser 
      Height          =   285
      Left            =   1440
      TabIndex        =   19
      Text            =   "TextUser"
      Top             =   1800
      Width           =   2655
   End
   Begin VB.TextBox TextTimeout 
      Alignment       =   1  'Right Justify
      Enabled         =   0   'False
      Height          =   285
      Left            =   6000
      TabIndex        =   17
      Text            =   "TextTimeout"
      Top             =   5280
      Visible         =   0   'False
      Width           =   975
   End
   Begin VB.TextBox TextRetries 
      Alignment       =   1  'Right Justify
      Height          =   285
      Left            =   1920
      TabIndex        =   13
      Text            =   "TextRetries"
      Top             =   3240
      Width           =   615
   End
   Begin VB.TextBox TextInactivity 
      Alignment       =   1  'Right Justify
      Enabled         =   0   'False
      Height          =   285
      Left            =   1920
      TabIndex        =   11
      Text            =   "TextInactivity"
      Top             =   5280
      Visible         =   0   'False
      Width           =   975
   End
   Begin VB.ComboBox cbEquipment 
      Height          =   315
      Left            =   6000
      Style           =   2  'Dropdown List
      TabIndex        =   10
      Top             =   1800
      Width           =   1335
   End
   Begin VB.TextBox TextModbus 
      Alignment       =   1  'Right Justify
      Height          =   285
      Left            =   1440
      TabIndex        =   8
      Text            =   "TextAddress"
      Top             =   1320
      Width           =   495
   End
   Begin VB.CommandButton CmdOK 
      Caption         =   ".Valider"
      Height          =   375
      Left            =   4440
      TabIndex        =   6
      Tag             =   "2"
      Top             =   4680
      Width           =   1335
   End
   Begin VB.CommandButton CmdClose 
      Cancel          =   -1  'True
      Caption         =   ".Fermer"
      Height          =   375
      Left            =   6000
      TabIndex        =   5
      Tag             =   "3"
      Top             =   4680
      Width           =   1335
   End
   Begin VB.CommandButton CmdMore 
      Caption         =   ".Avancé..."
      Height          =   375
      Left            =   2880
      TabIndex        =   4
      Tag             =   "99"
      Top             =   4680
      Width           =   1335
   End
   Begin VB.TextBox TextMnemo 
      Height          =   285
      Left            =   1440
      TabIndex        =   3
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
   Begin VB.Label Label15 
      Caption         =   "Nom.:."
      Height          =   255
      Left            =   3120
      TabIndex        =   36
      Tag             =   "1212"
      Top             =   1320
      Width           =   615
   End
   Begin VB.Label Label20 
      AutoSize        =   -1  'True
      Caption         =   " (ms)"
      Height          =   195
      Left            =   6600
      TabIndex        =   35
      Top             =   2760
      Visible         =   0   'False
      Width           =   330
   End
   Begin VB.Label Label19 
      Caption         =   "Temps entre trames.:."
      Height          =   255
      Left            =   4440
      TabIndex        =   33
      Tag             =   "1211"
      Top             =   2760
      Visible         =   0   'False
      Width           =   1575
   End
   Begin VB.Label Label18 
      Caption         =   "Taille trames NapBus.:."
      Height          =   255
      Left            =   4440
      TabIndex        =   31
      Tag             =   "1210"
      Top             =   2280
      Width           =   1695
   End
   Begin VB.Label Label11 
      Caption         =   "Mot de passe.:."
      Height          =   255
      Left            =   240
      TabIndex        =   30
      Tag             =   "1208"
      Top             =   2280
      Width           =   1215
   End
   Begin VB.Label Label10 
      Caption         =   "Utilisateur.:."
      Height          =   255
      Left            =   240
      TabIndex        =   29
      Tag             =   "1207"
      Top             =   1800
      Width           =   1215
   End
   Begin VB.Label LabelModels 
      Caption         =   "Modèle d'équipement.:."
      Enabled         =   0   'False
      Height          =   255
      Left            =   240
      TabIndex        =   27
      Tag             =   "1213"
      Top             =   3840
      Width           =   1695
   End
   Begin VB.Image Image1 
      Height          =   555
      Left            =   120
      Picture         =   "FormDevioNapBusEquipment.frx":0442
      Stretch         =   -1  'True
      Top             =   4440
      Width           =   930
   End
   Begin VB.Label Label12 
      Caption         =   "Canaux de communication.:."
      Height          =   255
      Left            =   240
      TabIndex        =   25
      Tag             =   "120"
      Top             =   2760
      Width           =   2055
   End
   Begin VB.Label Label14 
      AutoSize        =   -1  'True
      Caption         =   " (ms)"
      Height          =   195
      Left            =   6960
      TabIndex        =   22
      Top             =   3240
      Width           =   330
   End
   Begin VB.Label Label13 
      Caption         =   "Attente réponse par défaut.:."
      Height          =   255
      Left            =   3840
      TabIndex        =   20
      Tag             =   "1209"
      Top             =   3240
      Width           =   2055
   End
   Begin VB.Line Line1 
      X1              =   120
      X2              =   7440
      Y1              =   4440
      Y2              =   4440
   End
   Begin VB.Label Label9 
      AutoSize        =   -1  'True
      Caption         =   " (s)"
      Enabled         =   0   'False
      Height          =   195
      Left            =   6960
      TabIndex        =   18
      Top             =   5400
      Visible         =   0   'False
      Width           =   210
   End
   Begin VB.Label Label7 
      Caption         =   "Nombre de reprises.:."
      Height          =   255
      Left            =   240
      TabIndex        =   16
      Tag             =   "1206"
      Top             =   3240
      Width           =   1575
   End
   Begin VB.Label Label6 
      Caption         =   "Délai d'inactivité.:."
      Enabled         =   0   'False
      Height          =   255
      Left            =   240
      TabIndex        =   15
      Tag             =   "1204"
      Top             =   5280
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
      Top             =   5280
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
      Top             =   5400
      Visible         =   0   'False
      Width           =   210
   End
   Begin VB.Label Label8 
      Caption         =   "Type d'équipement.:."
      Height          =   255
      Left            =   4440
      TabIndex        =   9
      Tag             =   "1203"
      Top             =   1800
      Width           =   1575
   End
   Begin VB.Label Label4 
      Caption         =   "Adresse.:."
      Height          =   255
      Left            =   240
      TabIndex        =   7
      Tag             =   "1202"
      Top             =   1320
      Width           =   855
   End
   Begin VB.Label Label2 
      Caption         =   "Description.:."
      Height          =   255
      Left            =   240
      TabIndex        =   1
      Tag             =   "5"
      Top             =   840
      Width           =   1215
   End
   Begin VB.Label Label1 
      Caption         =   "Mnémonique.:. "
      Height          =   255
      Left            =   240
      TabIndex        =   0
      Tag             =   "1201"
      Top             =   360
      Width           =   1215
   End
End
Attribute VB_Name = "FormDevioAxEquipment"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit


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
        'sCommonWork.bNew = False
        
        'struct de donnees
        sEquipmentWork.szNom = Me.TextMnemo.Text
        sEquipmentWork.szDescription = Me.TextDescription.Text
        sEquipmentWork.ulInactivite = CLng(Me.TextInactivity.Text)
        sEquipmentWork.ulTimeOutSession = CLng(Me.TextTimeout.Text)
        sEquipmentWork.usMaxTentatives = CInt(Me.TextRetries.Text)
        sEquipmentWork.ulTimeOut = CLng(Me.TextWait.Text)
        
        sEquipmentWork.szAdresse = Me.TextName.Text
        sEquipmentWork.szParameter = SaveParamEquipment
        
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
                sEquipmentWork.bModel = False
                sEquipmentWork.szModel = ""
                sEquipmentWork.szPrefixe = ""
            End If
        End If
        
        'donnees par defaut
        'sEquipmentWork.usIDEq
        'sEquipmentWork.usIDInterfEquipements
        sEquipmentWork.usTypeLink = 0
        
        'positionne la validation
        bOK = True
        
        'apres le 1er enregistrement, ce n'est plus un nouvel enregistrement (fenetre conserve les donnees)
        sCommonWork.bNew = False
        
        'ferme fenetre
        Unload Me
    End If
    
End Sub

Private Sub TextModbus_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextModbus, KeyAscii)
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

Private Sub TextFT_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextFT, KeyAscii)
End Sub

Private Sub TextFS_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextFS, KeyAscii)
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
Dim byTab As Byte
Dim szFamily As String
Dim szUser As String
Dim szPwd As String
Dim szFS As String
Dim szFT As String
Dim szAddress As String

    'libelles
    DllLoadResStrings Me
    
    'init
    bOK = False
    
    'tabulations: ordonancement dans le meme ordre que les lignes
    byTab = 0
    Me.TextMnemo.TabIndex = TabIndex(byTab)
    Me.TextDescription.TabIndex = TabIndex(byTab)
    Me.TextModbus.TabIndex = TabIndex(byTab)
    Me.TextName.TabIndex = TabIndex(byTab)
    Me.TextUser.TabIndex = TabIndex(byTab)
    Me.TextPwd.TabIndex = TabIndex(byTab)
    Me.cbEquipment.TabIndex = TabIndex(byTab)
    Me.TextFS.TabIndex = TabIndex(byTab)
    Me.TextFT.TabIndex = TabIndex(byTab)
    Me.CmdChanel.TabIndex = TabIndex(byTab)
    Me.TextInactivity.TabIndex = TabIndex(byTab)
    Me.TextTimeout.TabIndex = TabIndex(byTab)
    Me.TextRetries.TabIndex = TabIndex(byTab)
    Me.TextWait.TabIndex = TabIndex(byTab)
    Me.cbModels.TabIndex = TabIndex(byTab)
    Me.CmdMore.TabIndex = TabIndex(byTab)
    Me.CmdOK.TabIndex = TabIndex(byTab)
    Me.CmdClose.TabIndex = TabIndex(byTab)
    
    'tailles maxi
    Me.TextDescription.MaxLength = DEVIO_LEN_OBJECT_DESCRIPTION
    Me.TextMnemo.MaxLength = DEVIO_LEN_OBJECT_NAME
    Me.TextModbus.MaxLength = Len(CStr(MAX_UCHAR))
    Me.TextName.MaxLength = LEN_NAPBUS_EQPT_NAME
    Me.TextUser.MaxLength = LEN_NAPBUS_USER
    Me.TextPwd.MaxLength = LEN_NAPBUS_PWD
    Me.TextFS.MaxLength = Len(CStr(MAX_NAPBUS_FRAME_SIZE))
    Me.TextFT.MaxLength = LEN_NAPBUS_FRAMETIME
    Me.TextInactivity.MaxLength = DEVIO_LEN_INACTIVITY
    Me.TextTimeout.MaxLength = DEVIO_LEN_TIMEOUT
    Me.TextRetries.MaxLength = DEVIO_LEN_RETRIES
    Me.TextWait.MaxLength = DEVIO_LEN_RESPONSE

    'chargement des modeles
    Me.cbModels.Clear
    
    szUser = ""
    szPwd = ""
    szAddress = ""
    szFS = CStr(DEF_NAPBUS_FRAME_SIZE)
    szFT = CStr(DEF_NAPBUS_FRAME_TIME)
    
    Call LoadParamEquipment(sEquipmentWork.szParameter, szFamily, szUser, szPwd, szFS, szFT, szAddress)
    
    Me.TextFS.Text = szFS
    Me.TextFT.Text = szFT
    Me.TextUser.Text = szUser
    Me.TextPwd.Text = szPwd
    Me.TextModbus.Text = szAddress
    
    Me.cbEquipment.ListIndex = LoadComboEquipment(Me.cbEquipment, szFamily)
    
    If sCommonWork.bNew = True Then
        Me.TextDescription.Text = ""
        Me.TextMnemo.Text = ""
        'Me.TextModbus.Text = ""
        Me.TextName.Text = ""
        Me.TextInactivity.Text = "0"
        Me.TextTimeout.Text = "0"
        Me.TextRetries.Text = DEF_NAPBUS_RETRIES
        Me.TextWait.Text = DEF_NAPBUS_RESPONSE
        
        'chargement combo equipement
        Me.cbEquipment.ListIndex = LoadComboEquipment(Me.cbEquipment)
        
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
        
        Me.TextName.Text = sEquipmentWork.szAdresse
        If Left(Me.TextName.Text, 1) = CH_2COTES Then
            Me.TextName.Text = Mid(Me.TextName.Text, 2)
        End If
        If Right(Me.TextName.Text, 1) = CH_2COTES Then
            Me.TextName.Text = Mid(Me.TextName.Text, 1, Len(Me.TextName.Text) - 1)
        End If
        
        'blocage de la modification de la famille d'equipement pour ne pas casser les adresses des blocs ou des données
        Me.cbEquipment.Enabled = False
        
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

Private Function SaveParamEquipment() As String
Dim szReq As String
Dim rs As Recordset
Dim szFile As String
Dim szFS As String
Dim szFT As String

    If Me.TextFS.Text <> CStr(DEF_NAPBUS_FRAME_SIZE) Then
        szFS = Me.TextFS.Text
    Else
        szFS = ""
    End If
    
    If Me.TextFT.Text <> CStr(DEF_NAPBUS_FRAME_TIME) Then
        szFT = Me.TextFT.Text
    Else
        szFT = ""
    End If
    
    szReq = SELECTFROM & TDB_EQPT & WHERE & COL_EQPT_INDEX & " = " & Me.cbEquipment.ListIndex
    Set rs = sDBActiveX.dbActiveX.OpenRecordset(szReq)
    Call rsCount(rs)
    szFile = rs(COL_EQPT_FILE)
    
    SaveParamEquipment = ARG_FILE_CONF & CH_SPACE & szFile & CH_SPACE & _
                        ARG_USER & CH_SPACE & Me.TextUser.Text & CH_SPACE & _
                        ARG_PWD & CH_SPACE & Me.TextPwd.Text
    
    SaveParamEquipment = ARG_MODBUS & CH_SPACE & Me.TextModbus.Text & CH_SPACE & ARG_FILE_CONF & CH_SPACE & szFile
    
    If Me.TextUser.Text <> "" Then
        SaveParamEquipment = SaveParamEquipment & CH_SPACE & ARG_USER & CH_SPACE & Me.TextUser.Text
    End If
    
    If Me.TextPwd.Text <> "" Then
        SaveParamEquipment = SaveParamEquipment & CH_SPACE & ARG_PWD & CH_SPACE & Me.TextPwd.Text
    End If
    
    If szFS <> "" Then
        SaveParamEquipment = SaveParamEquipment & CH_SPACE & ARG_FRAME_SIZE & CH_SPACE & szFS
    End If
    
    If szFT <> "" Then
        SaveParamEquipment = SaveParamEquipment & CH_SPACE & ARG_FRAME_TIME & CH_SPACE & szFT
    End If

End Function

Private Function CheckEquipment() As Boolean
Dim szMessage As String
Dim szReq As String
Dim rs As Recordset
Dim bCheckLogin As Boolean

    'init
    CheckEquipment = True
    szMessage = ""
    
    'verifications
    If Me.TextMnemo.Text = "" Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1221)
    End If
    
    If CheckDecimalText(Me.TextModbus.Text) = False Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1222)
    Else
        Me.TextModbus.Text = CInt(Me.TextModbus.Text)
        If CInt(Me.TextModbus.Text) < MIN_NAPBUS_EQPT_ADDRESS Or CInt(Me.TextModbus.Text) > MAX_NAPBUS_EQPT_ADDRESS Then
            szMessage = szMessage & Chr(13) & DllLoadResString(1230) & MIN_NAPBUS_EQPT_ADDRESS & DllLoadResString(1231) & MAX_NAPBUS_EQPT_ADDRESS
        End If
    End If
    
    If Me.cbEquipment.ListIndex = COMBO_NO_SELECTION Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1223)
    Else
        bCheckLogin = True
        
        szReq = SELECTFROM & TDB_EQPT & WHERE & COL_EQPT_INDEX & " = " & Me.cbEquipment.ListIndex
        Set rs = sDBActiveX.dbActiveX.OpenRecordset(szReq)
        
        If rsCount(rs) = 1 Then
            bCheckLogin = rs(COL_EQPT_LOGIN)
        End If
        
        If Me.TextUser.Text = "" Then
            If bCheckLogin = True Then
                szMessage = szMessage & Chr(13) & DllLoadResString(1224)
            End If
        Else
            If CheckSpace(Me.TextUser.Text) = False Then
                szMessage = szMessage & Chr(13) & DllLoadResString(1225)
            End If
        End If
        
        If Me.TextPwd.Text = "" Then
            If bCheckLogin = True Then
                szMessage = szMessage & Chr(13) & DllLoadResString(1232)
            End If
        Else
            If CheckSpace(Me.TextPwd.Text) = False Then
                szMessage = szMessage & Chr(13) & DllLoadResString(1233)
            End If
        End If
    End If
    
    If Me.TextName.Text = "" Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1234)
    Else
        If CheckSpace(Me.TextName.Text, CH_2COTES) = False Then
            szMessage = szMessage & Chr(13) & DllLoadResString(1240) & CH_2COTES
        End If
    End If
    
    If CheckDecimalText(Me.TextFS.Text, True) = False Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1236)
    Else
        If Me.TextFS.Text <> "" Then
            If CInt(Me.TextFS.Text) < MIN_NAPBUS_FRAME_SIZE Or CInt(Me.TextFS.Text) > MAX_NAPBUS_FRAME_SIZE Then
                szMessage = szMessage & Chr(13) & DllLoadResString(1236) & DllLoadResString(1238) & MIN_NAPBUS_FRAME_SIZE & DllLoadResString(1231) & MAX_NAPBUS_FRAME_SIZE
            End If
        End If
    End If
    
    If CheckDecimalText(Me.TextFT.Text, True) = False Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1237)
    Else
        If Me.TextFT.Text <> "" Then
            If CInt(Me.TextFT.Text) < MIN_NAPBUS_FRAME_TIME Then
                szMessage = szMessage & Chr(13) & DllLoadResString(1237) & DllLoadResString(1239) & MIN_NAPBUS_FRAME_TIME
            End If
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
