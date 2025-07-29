VERSION 5.00
Begin VB.Form FormDevioOPCEquipment 
   BorderStyle     =   1  'Fixed Single
   Caption         =   "FormDevioOPCEquipment"
   ClientHeight    =   5295
   ClientLeft      =   45
   ClientTop       =   435
   ClientWidth     =   7455
   Icon            =   "FormDevioOPCEquipment.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   ScaleHeight     =   5295
   ScaleWidth      =   7455
   StartUpPosition =   1  'CenterOwner
   Tag             =   "1200"
   Begin VB.CommandButton CmdChanel 
      Caption         =   "..."
      Height          =   255
      Left            =   3720
      TabIndex        =   19
      Top             =   3480
      Width           =   495
   End
   Begin VB.Frame Frame1 
      Caption         =   ".Serveur OPC."
      Height          =   1935
      Left            =   240
      TabIndex        =   11
      Tag             =   "1207"
      Top             =   1320
      Width           =   6975
      Begin VB.TextBox TextSeparator 
         Alignment       =   2  'Center
         Height          =   285
         Left            =   1320
         TabIndex        =   21
         Text            =   "Text1"
         Top             =   1440
         Width           =   375
      End
      Begin VB.CommandButton CmdOPC 
         Caption         =   ".Charger..."
         Height          =   375
         Left            =   5040
         TabIndex        =   14
         Tag             =   "1206"
         Top             =   360
         Width           =   1335
      End
      Begin VB.TextBox TextRemote 
         Height          =   285
         Left            =   1320
         TabIndex        =   13
         Text            =   "TextRemote"
         Top             =   360
         Width           =   3495
      End
      Begin VB.ComboBox cbServer 
         Height          =   315
         Left            =   1320
         TabIndex        =   12
         Text            =   "cbServer"
         Top             =   960
         Width           =   5055
      End
      Begin VB.Label Label10 
         Caption         =   "Séparateur.:."
         Height          =   255
         Left            =   240
         TabIndex        =   20
         Tag             =   "1208"
         Top             =   1440
         Width           =   1095
      End
      Begin VB.Label Label3 
         Caption         =   "Poste distant.:."
         Height          =   255
         Left            =   240
         TabIndex        =   16
         Tag             =   "1202"
         Top             =   360
         Width           =   1095
      End
      Begin VB.Label Label4 
         Caption         =   "Serveur OPC.:."
         Height          =   255
         Left            =   240
         TabIndex        =   15
         Tag             =   "1203"
         Top             =   960
         Width           =   1095
      End
   End
   Begin VB.TextBox TextDelay 
      Alignment       =   1  'Right Justify
      Height          =   285
      Left            =   1560
      TabIndex        =   10
      Text            =   "TextDelay"
      Top             =   3960
      Width           =   735
   End
   Begin VB.TextBox TextRetries 
      Alignment       =   1  'Right Justify
      Height          =   285
      Left            =   4560
      TabIndex        =   7
      Text            =   "TextRetries"
      Top             =   3960
      Width           =   615
   End
   Begin VB.CommandButton CmdOK 
      Caption         =   ".Valider"
      Height          =   375
      Left            =   4320
      TabIndex        =   6
      Tag             =   "2"
      Top             =   4800
      Width           =   1335
   End
   Begin VB.CommandButton CmdClose 
      Cancel          =   -1  'True
      Caption         =   ".Fermer"
      Height          =   375
      Left            =   5880
      TabIndex        =   5
      Tag             =   "3"
      Top             =   4800
      Width           =   1335
   End
   Begin VB.CommandButton CmdMore 
      Caption         =   ".Avancé..."
      Height          =   375
      Left            =   2760
      TabIndex        =   4
      Tag             =   "99"
      Top             =   4800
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
   Begin VB.Label Label13 
      Caption         =   "Paramétrage des canaux de communication.:."
      Height          =   255
      Left            =   240
      TabIndex        =   22
      Tag             =   "120"
      Top             =   3480
      Width           =   3375
   End
   Begin VB.Label Label9 
      AutoSize        =   -1  'True
      Caption         =   " (ms)"
      Height          =   195
      Left            =   2280
      TabIndex        =   18
      Top             =   4080
      Width           =   330
   End
   Begin VB.Label Label8 
      AutoSize        =   -1  'True
      BackColor       =   &H80000017&
      Caption         =   " OPC  "
      BeginProperty Font 
         Name            =   "Comic Sans MS"
         Size            =   20.25
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   -1  'True
         Strikethrough   =   0   'False
      EndProperty
      ForeColor       =   &H80000018&
      Height          =   570
      Left            =   120
      TabIndex        =   17
      ToolTipText     =   "DevIOIEOPCClient"
      Top             =   4560
      Width           =   1365
   End
   Begin VB.Label Label5 
      Caption         =   "Attente réponse.:."
      Height          =   255
      Left            =   240
      TabIndex        =   9
      Tag             =   "1204"
      Top             =   3960
      Width           =   1335
   End
   Begin VB.Label Label7 
      Caption         =   "Nombre de reprises.:."
      Height          =   255
      Left            =   3000
      TabIndex        =   8
      Tag             =   "1205"
      Top             =   3960
      Width           =   1575
   End
   Begin VB.Line Line1 
      X1              =   120
      X2              =   7320
      Y1              =   4560
      Y2              =   4560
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
Attribute VB_Name = "FormDevioOPCEquipment"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Private Declare Function OPCClientBrowseServerIHMVB Lib "DevIOIEOPCClient_DLLIHM.dll" (psServerOPC As S_SERVER_OPC, ByRef pshNumber As Integer, ppsaServer() As String) As Integer


Dim bOK As Boolean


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
        sEquipmentWork.usMaxTentatives = CInt(Me.TextRetries.Text)
        sEquipmentWork.ulTimeOut = CLng(Me.TextDelay.Text)
        
        'adresse/parametres
        sEquipmentWork.szAdresse = SaveAddress
        sEquipmentWork.szParameter = ARG_OPC_SEP & " " & CH_2COTES & Me.TextSeparator.Text & CH_2COTES
        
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

Private Sub CmdOPC_Click()
Dim bReturn As Boolean
Dim iReturn As Integer
Dim iIndex As Integer
Dim sServerOPC As S_SERVER_OPC
Dim iNumber As Integer
Dim ppsaServer() As String

    Me.Enabled = False
    Me.MousePointer = vbHourglass
    
    bReturn = OPCClientInit
    
    If bReturn = True Then
        'prepa de la struct
        sServerOPC.ulServerVersion = SOCLT_BROWSE_SERVER_LOCAL_REMOTE_V20
        sServerOPC.ulTimeRefresh = TIME_REFRESH_SERVER
        sServerOPC.acNameServer2Connect = ""
        sServerOPC.acNameGroup = ""
        sServerOPC.acRemoteAdr = CPointerNotNull(Me.TextRemote.Text)
        
        'rajouter \\ si nom machine reseau
        'If sServerOPC.acRemoteAdr <> "" Then
        '    sServerOPC.acRemoteAdr = "\\" & sServerOPC.acRemoteAdr
        'End If
        
        ReDim ppsaServer(1) As String
        
        iReturn = OPCClientBrowseServerIHMVB(sServerOPC, iNumber, ppsaServer)
        If iReturn = 0 Then
            If iNumber > 0 Then
                G_szSelection = Me.cbServer.Text
                'remplissage combo
                Me.cbServer.Clear
                For iIndex = 0 To iNumber - 1
                    Me.cbServer.AddItem ppsaServer(iIndex)
                Next iIndex
                
                Me.cbServer.Text = G_szSelection
            End If
            
            Call MsgBox(iNumber & DllLoadResString(1219), vbInformation, DllLoadResString(1207))
        Else
            Call MsgBox(DllLoadResString(1252), vbCritical, "OPCClientBrowseServer " & iReturn)
        End If
    End If
    
    Me.MousePointer = vbDefault
    Me.Enabled = True
    
End Sub

Private Sub TextRemote_Change()
    G_szSelection = Me.cbServer.Text
    Me.cbServer.Clear
    Me.cbServer.Text = G_szSelection
End Sub

Private Sub TextRetries_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextRetries, KeyAscii)
End Sub

Private Sub TextDelay_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextDelay, KeyAscii)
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
Dim szRemote As String
Dim szServer As String

    'libelles
    DllLoadResStrings Me
    
    'init
    bOK = False
    
    'tabulations: ordonancement dans le meme ordre que les lignes
    Me.TextMnemo.TabIndex = LoadTabIndex(G_iTab, True)
    Me.TextDescription.TabIndex = LoadTabIndex(G_iTab)
    Me.TextRemote.TabIndex = LoadTabIndex(G_iTab)
    Me.cbServer.TabIndex = LoadTabIndex(G_iTab)
    Me.TextSeparator.TabIndex = LoadTabIndex(G_iTab)
    Me.TextDelay.TabIndex = LoadTabIndex(G_iTab)
    Me.TextRetries.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdMore.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdOK.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdClose.TabIndex = LoadTabIndex(G_iTab)
    
    'tailles maxi
    Me.TextDescription.MaxLength = DEVIO_LEN_OBJECT_DESCRIPTION
    Me.TextMnemo.MaxLength = DEVIO_LEN_OBJECT_NAME
    Me.TextRemote.MaxLength = DEVIO_LEN_PARAMETERS
    Me.TextSeparator.MaxLength = Len(DEF_OPC_PATH_SEP)
    Me.TextDelay.MaxLength = LEN_INACTIVITY
    Me.TextRetries.MaxLength = LEN_RETRIES
    
    'initialisation des donnees
    If sCommonWork.bNew = True Then
        Me.TextDescription.Text = ""
        Me.TextMnemo.Text = ""
        Me.TextRemote.Text = ""
        Me.TextSeparator.Text = ""
        Me.TextDelay.Text = DEF_TIMEOUT_EQUIPMENT
        Me.TextRetries.Text = INIT_NULL_VALUE
        Me.cbServer.Clear
    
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
        Me.TextDelay.Text = sEquipmentWork.ulTimeOut
        Me.TextRetries.Text = sEquipmentWork.usMaxTentatives
        GetRemoteAndServer sEquipmentWork.szAdresse, szRemote, szServer
        Me.TextSeparator.Text = GetPathSeparator(sEquipmentWork.szParameter)
        Me.TextRemote.Text = szRemote
        Me.cbServer.Text = szServer
    End If
    
    'modalite de la fenetre
    SetWindowPosTOPMOST Me.hWnd
    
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
    sStruct.ulInactivite = 0
    sStruct.ulTimeOutSession = 0

    sStruct.bModel = False
    sStruct.szModel = ""
    sStruct.szPrefixe = ""

End Sub

Private Function SaveAddress() As String

    If Me.TextRemote <> "" Then
        SaveAddress = CH_BACKSLASH & CH_BACKSLASH & Me.TextRemote.Text & CH_BACKSLASH & Me.cbServer.Text
    Else
        SaveAddress = Me.cbServer.Text
    End If
    
End Function

Private Function CheckEquipment() As Boolean
Dim szMessage As String
Dim iIndex As Integer

    'init
    CheckEquipment = True
    szMessage = ""
    
    'verifications
    If Me.TextMnemo.Text = "" Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1211)
    End If
    
    If Me.TextRemote.Text <> "" Then
        For iIndex = 1 To Len(Me.TextRemote.Text)
            If Mid(Me.TextRemote.Text, iIndex, 1) = CH_BACKSLASH Then
                szMessage = szMessage & Chr(13) & DllLoadResString(1215)
                'sortie du for
                Exit For
            End If
        Next iIndex
    End If
    
    If Me.cbServer.Text = "" Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1212)
    Else
        For iIndex = 1 To Len(Me.cbServer.Text)
            If Mid(Me.cbServer.Text, iIndex, 1) = CH_BACKSLASH Then
                szMessage = szMessage & Chr(13) & DllLoadResString(1216)
                'sortie du for
                Exit For
            End If
        Next iIndex
    End If
    
    If (Len(Me.TextRemote.Text) + Len(Me.cbServer.Text)) + 3 > DEVIO_LEN_ADDRESS_EQUIPMENT Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1217) & DEVIO_LEN_ADDRESS_EQUIPMENT & DllLoadResString(1218)
    End If
    
    If Me.TextSeparator.Text = "" Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1220)
    End If
    
    If CheckDecimalText(Me.TextDelay.Text) = False Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1213)
    Else
        Me.TextDelay.Text = CInt(Me.TextDelay.Text)
    End If
    
    If CheckDecimalText(Me.TextRetries.Text) = False Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1214)
    Else
        Me.TextRetries.Text = CInt(Me.TextRetries.Text)
    End If
    
    'affichage message d'erreur (sauf famille d'equipement si c'est le seul probleme)
    If szMessage <> "" And szMessage <> (Chr(13) & DllLoadResString(1214)) Then
        MsgBox szMessage, vbExclamation, DllLoadResString(1210)
        CheckEquipment = False
    End If
    
End Function

