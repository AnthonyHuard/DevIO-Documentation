VERSION 5.00
Begin VB.Form FormDevioSnmpEquipment 
   BorderStyle     =   1  'Fixed Single
   Caption         =   "FormDevioSnmpEquipment"
   ClientHeight    =   6150
   ClientLeft      =   45
   ClientTop       =   435
   ClientWidth     =   7455
   Icon            =   "FormDevioSnmpEquipment.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   ScaleHeight     =   6150
   ScaleWidth      =   7455
   ShowInTaskbar   =   0   'False
   StartUpPosition =   1  'CenterOwner
   Tag             =   "1200"
   Begin VB.CommandButton CmdChanel 
      Caption         =   "..."
      Height          =   255
      Left            =   3720
      TabIndex        =   27
      Top             =   4800
      Width           =   495
   End
   Begin VB.Frame Frame1 
      Caption         =   ".Paramètres."
      Height          =   2655
      Left            =   240
      TabIndex        =   9
      Tag             =   "1203"
      Top             =   1920
      Width           =   6975
      Begin VB.PictureBox Picture3 
         BorderStyle     =   0  'None
         Height          =   735
         Left            =   360
         ScaleHeight     =   735
         ScaleWidth      =   6495
         TabIndex        =   20
         Top             =   1800
         Width           =   6495
         Begin VB.OptionButton OptionRetriesDefault 
            Caption         =   ".3 (valeur par défaut)."
            Height          =   255
            Left            =   240
            TabIndex        =   23
            Tag             =   "1209"
            Top             =   240
            Width           =   1815
         End
         Begin VB.OptionButton OptionRetriesOther 
            Caption         =   "Autre.:."
            Height          =   255
            Left            =   3000
            TabIndex        =   22
            Tag             =   "1220"
            Top             =   240
            Width           =   855
         End
         Begin VB.TextBox TextRetries 
            Alignment       =   1  'Right Justify
            Height          =   285
            Left            =   3840
            TabIndex        =   21
            Text            =   "TextRetries"
            Top             =   240
            Width           =   615
         End
         Begin VB.Label Label7 
            Caption         =   "Nombre de reprises d'une requête.:."
            Height          =   255
            Left            =   0
            TabIndex        =   24
            Tag             =   "1206"
            Top             =   0
            Width           =   3015
         End
      End
      Begin VB.PictureBox Picture2 
         BorderStyle     =   0  'None
         Height          =   735
         Left            =   360
         ScaleHeight     =   735
         ScaleWidth      =   6495
         TabIndex        =   15
         Top             =   1080
         Width           =   6495
         Begin VB.OptionButton OptionTimeoutDefault 
            Caption         =   ".6000 (valeur par défaut)."
            Height          =   255
            Left            =   240
            TabIndex        =   18
            Tag             =   "1208"
            Top             =   240
            Width           =   2175
         End
         Begin VB.OptionButton OptionTimeoutOther 
            Caption         =   "Autre.:."
            Height          =   255
            Left            =   3000
            TabIndex        =   17
            Tag             =   "1220"
            Top             =   240
            Width           =   855
         End
         Begin VB.TextBox TextTimeout 
            Alignment       =   1  'Right Justify
            Height          =   285
            Left            =   3840
            TabIndex        =   16
            Text            =   "TextTimeout"
            Top             =   240
            Width           =   975
         End
         Begin VB.Label Label3 
            Caption         =   " (ms)"
            Height          =   255
            Left            =   4800
            TabIndex        =   25
            Top             =   360
            Width           =   375
         End
         Begin VB.Label Label6 
            Caption         =   "Temps d'attente maximal réponse agent.:."
            Height          =   255
            Left            =   0
            TabIndex        =   19
            Tag             =   "1205"
            Top             =   0
            Width           =   3015
         End
      End
      Begin VB.PictureBox Picture1 
         BorderStyle     =   0  'None
         Height          =   735
         Left            =   360
         ScaleHeight     =   735
         ScaleWidth      =   6495
         TabIndex        =   10
         Top             =   360
         Width           =   6495
         Begin VB.OptionButton OptionCommunityDefault 
            Caption         =   ".""public"" (valeur par défaut)."
            Height          =   255
            Left            =   240
            TabIndex        =   13
            Tag             =   "1207"
            Top             =   240
            Width           =   2295
         End
         Begin VB.OptionButton OptionCommunityOther 
            Caption         =   "Autre.:."
            Height          =   255
            Left            =   3000
            TabIndex        =   12
            Tag             =   "1220"
            Top             =   240
            Width           =   855
         End
         Begin VB.TextBox TextCommunity 
            Height          =   285
            Left            =   3840
            TabIndex        =   11
            Text            =   "TextCommunity"
            Top             =   240
            Width           =   2535
         End
         Begin VB.Label Label5 
            Caption         =   "Communauté.:."
            Height          =   255
            Left            =   0
            TabIndex        =   14
            Tag             =   "1204"
            Top             =   0
            Width           =   1095
         End
      End
   End
   Begin VB.TextBox TextAddress 
      Height          =   285
      Left            =   3360
      TabIndex        =   8
      Text            =   "TextAddress"
      Top             =   1320
      Width           =   3855
   End
   Begin VB.CommandButton CmdOK 
      Caption         =   ".Valider"
      Height          =   375
      Left            =   4320
      TabIndex        =   6
      Tag             =   "2"
      Top             =   5640
      Width           =   1335
   End
   Begin VB.CommandButton CmdClose 
      Cancel          =   -1  'True
      Caption         =   ".Fermer"
      Height          =   375
      Left            =   5880
      TabIndex        =   5
      Tag             =   "3"
      Top             =   5640
      Width           =   1335
   End
   Begin VB.CommandButton CmdMore 
      Caption         =   ".Avancé..."
      Height          =   375
      Left            =   2760
      TabIndex        =   4
      Tag             =   "99"
      Top             =   5640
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
      TabIndex        =   28
      Tag             =   "120"
      Top             =   4800
      Width           =   3375
   End
   Begin VB.Label Label15 
      AutoSize        =   -1  'True
      BackColor       =   &H80000017&
      Caption         =   " SNMP  "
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
      TabIndex        =   26
      ToolTipText     =   "DevIOIESNMP"
      Top             =   5400
      Width           =   1755
   End
   Begin VB.Label Label4 
      Caption         =   "Nom réseau agent SNMP ou adresse IP.:."
      Height          =   255
      Left            =   240
      TabIndex        =   7
      Tag             =   "1202"
      Top             =   1320
      Width           =   3015
   End
   Begin VB.Line Line1 
      X1              =   120
      X2              =   7320
      Y1              =   5400
      Y2              =   5400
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
      Tag             =   "1201"
      Top             =   360
      Width           =   1095
   End
End
Attribute VB_Name = "FormDevioSnmpEquipment"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Const MAX_WORD_PARAMETER = 6
Const IDX_KEYWORD_1 = 0
Const IDX_KEYWORD_2 = 2
Const IDX_KEYWORD_3 = 4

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
    
    'quelque soit la valeur de SNMP, ce parametre n'a pas de sens pour SNMP
    'sAdvanceWork.bSNMP = False
    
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
        sEquipmentWork.szAdresse = Me.TextAddress.Text
        sEquipmentWork.szParameter = SaveParameters(sEquipmentWork.ulTimeOut, sEquipmentWork.usMaxTentatives)
        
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

Private Sub OptionCommunityDefault_Click()

    If Me.OptionCommunityDefault.Value = True Then
        Me.TextCommunity.Enabled = False
    End If
    
End Sub

Private Sub OptionCommunityOther_Click()

    If Me.OptionCommunityOther.Value = True Then
        Me.TextCommunity.Enabled = True
    End If
    
End Sub

Private Sub OptionRetriesDefault_Click()

    If Me.OptionRetriesDefault.Value = True Then
        Me.TextRetries.Enabled = False
        Me.TextRetries.Text = ""
    End If
    
End Sub

Private Sub OptionRetriesOther_Click()

    If Me.OptionRetriesOther.Value = True Then
        Me.TextRetries.Enabled = True
    End If
    
End Sub

Private Sub OptionTimeoutDefault_Click()

    If Me.OptionTimeoutDefault.Value = True Then
        Me.TextTimeout.Enabled = False
        Me.TextTimeout.Text = ""
    End If
    
End Sub

Private Sub OptionTimeoutOther_Click()

    If Me.OptionTimeoutOther.Value = True Then
        Me.TextTimeout.Enabled = True
    End If
    
End Sub

Private Sub TextRetries_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextRetries, KeyAscii)
End Sub

Private Sub TextTimeout_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextTimeout, KeyAscii)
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
    Me.OptionCommunityDefault.TabIndex = LoadTabIndex(G_iTab)
    Me.OptionCommunityOther.TabIndex = LoadTabIndex(G_iTab)
    Me.TextCommunity.TabIndex = LoadTabIndex(G_iTab)
    Me.OptionTimeoutDefault.TabIndex = LoadTabIndex(G_iTab)
    Me.OptionTimeoutOther.TabIndex = LoadTabIndex(G_iTab)
    Me.TextTimeout.TabIndex = LoadTabIndex(G_iTab)
    Me.OptionRetriesDefault.TabIndex = LoadTabIndex(G_iTab)
    Me.OptionRetriesOther.TabIndex = LoadTabIndex(G_iTab)
    Me.TextRetries.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdMore.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdOK.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdClose.TabIndex = LoadTabIndex(G_iTab)
    
    'tailles maxi
    Me.TextDescription.MaxLength = DEVIO_LEN_OBJECT_DESCRIPTION
    Me.TextMnemo.MaxLength = DEVIO_LEN_OBJECT_NAME
    Me.TextAddress.MaxLength = DEVIO_LEN_ADDRESS_EQUIPMENT
    Me.TextCommunity.MaxLength = DEVIO_LEN_PARAMETERS - (LEN_TIMEOUT + LEN_RETRIES + Len(CH_COMMUNITY) + 1 + Len(CH_TIMEOUT) + 1 + Len(CH_RETRIES) + 1)
    Me.TextTimeout.MaxLength = LEN_TIMEOUT
    Me.TextRetries.MaxLength = LEN_RETRIES
    
    'initialisation des donnees
    Me.OptionCommunityDefault.Value = True
    Me.OptionTimeoutDefault.Value = True
    Me.OptionRetriesDefault.Value = True
    Me.TextCommunity.Text = ""
    Me.TextTimeout.Text = ""
    Me.TextRetries.Text = ""
        
    If sCommonWork.bNew = True Then
        Me.TextDescription.Text = ""
        Me.TextMnemo.Text = ""
        Me.TextAddress.Text = ""
        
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
        Me.TextAddress.Text = sEquipmentWork.szAdresse
        LoadParameters sEquipmentWork.ulTimeOut, sEquipmentWork.usMaxTentatives
        
    End If
    
    'modalite de la fenetre
    'SetWindowPosTOPMOST Me.hWnd
    
    'si modif interdite
    If sCommonWork.bCancel = True Then
        Me.CmdOK.Enabled = False
    End If
    
End Sub

Private Sub Form_Unload(Cancel As Integer)
'Dim sTemp As S_IHM_EQUIPMENT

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
    sStruct.ulInactivite = 0
    sStruct.ulTimeOutSession = 0
    sStruct.usTypeLink = 0

    sStruct.bModel = False
    sStruct.szModel = ""
    sStruct.szPrefixe = ""

End Sub

Private Sub LoadParameters(ulTimeOut As Long, usRetries As Integer)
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
        
        
        'recherche de -COMMUNITY
        Me.OptionCommunityDefault.Value = True
        Me.TextCommunity.Text = ""
        
        If szWord(IDX_KEYWORD_1) = CH_COMMUNITY Then
            If szWord(IDX_KEYWORD_1 + 1) <> DEF_COMMUNITY Then
                Me.OptionCommunityOther.Value = True
                Me.TextCommunity.Text = szWord(IDX_KEYWORD_1 + 1)
            End If
        ElseIf szWord(IDX_KEYWORD_2) = CH_COMMUNITY Then
            If szWord(IDX_KEYWORD_2 + 1) <> DEF_COMMUNITY Then
                Me.OptionCommunityOther.Value = True
                Me.TextCommunity.Text = szWord(IDX_KEYWORD_2 + 1)
            End If
        ElseIf szWord(IDX_KEYWORD_3) = CH_COMMUNITY Then
            If szWord(IDX_KEYWORD_3 + 1) <> DEF_COMMUNITY Then
                Me.OptionCommunityOther.Value = True
                Me.TextCommunity.Text = szWord(IDX_KEYWORD_3 + 1)
            End If
        End If
        
        'recherche de -TIMEOUT
        Me.OptionTimeoutDefault.Value = True
        Me.TextTimeout.Text = ""
        
        If ulTimeOut <> CLng(DEF_TIMEOUT) Then
            Me.OptionTimeoutOther.Value = True
            Me.TextTimeout.Text = CStr(ulTimeOut)
        End If
        
        'If szWord(IDX_KEYWORD_1) = CH_TIMEOUT Then
        '    If szWord(IDX_KEYWORD_1 + 1) <> DEF_TIMEOUT Then
        '        Me.OptionTimeoutOther.Value = True
        '        Me.TextTimeout.Text = szWord(IDX_KEYWORD_1 + 1)
        '    End If
        'ElseIf szWord(IDX_KEYWORD_2) = CH_TIMEOUT Then
        '    If szWord(IDX_KEYWORD_2 + 1) <> DEF_TIMEOUT Then
        '        Me.OptionTimeoutOther.Value = True
        '        Me.TextTimeout.Text = szWord(IDX_KEYWORD_2 + 1)
        '    End If
        'ElseIf szWord(IDX_KEYWORD_3) = CH_TIMEOUT Then
        '    If szWord(IDX_KEYWORD_3 + 1) <> DEF_TIMEOUT Then
        '        Me.OptionTimeoutOther.Value = True
        '        Me.TextTimeout.Text = szWord(IDX_KEYWORD_3 + 1)
        '    End If
        'End If
        
         'recherche de -RETRIES
        Me.OptionRetriesDefault.Value = True
        Me.TextRetries.Text = ""
        
        If usRetries <> CLng(DEF_RETRIES) Then
            Me.OptionRetriesOther.Value = True
            Me.TextRetries.Text = CStr(usRetries)
        End If
        
        'If szWord(IDX_KEYWORD_1) = CH_RETRIES Then
        '    If szWord(IDX_KEYWORD_1 + 1) <> DEF_RETRIES Then
        '        Me.OptionRetriesOther.Value = True
        '        Me.TextRetries.Text = szWord(IDX_KEYWORD_1 + 1)
        '    End If
        'ElseIf szWord(IDX_KEYWORD_2) = CH_RETRIES Then
        '    If szWord(IDX_KEYWORD_2 + 1) <> DEF_RETRIES Then
        '        Me.OptionRetriesOther.Value = True
        '        Me.TextRetries.Text = szWord(IDX_KEYWORD_2 + 1)
        '    End If
        'ElseIf szWord(IDX_KEYWORD_3) = CH_RETRIES Then
        '    If szWord(IDX_KEYWORD_3 + 1) <> DEF_RETRIES Then
        '        Me.OptionRetriesOther.Value = True
        '        Me.TextRetries.Text = szWord(IDX_KEYWORD_3 + 1)
        '    End If
        'End If
        
    Else
        'tous les parametres sont par défaut
        Me.OptionCommunityDefault.Value = True
        Me.OptionTimeoutDefault.Value = True
        Me.OptionRetriesDefault.Value = True
        Me.TextCommunity.Text = ""
        Me.TextTimeout.Text = ""
        Me.TextRetries.Text = ""
    End If
    
End Sub

Public Function SaveParameters(ulTimeOut As Long, usRetries As Integer) As String
Dim szParameters As String
    
    'init
    szParameters = ""
    
    If Me.OptionCommunityOther.Value = True Then
        If Me.TextCommunity.Text <> DEF_COMMUNITY Then
            szParameters = CH_COMMUNITY & CH_SPACE & Me.TextCommunity.Text
        End If
    End If
    
    If Me.OptionTimeoutOther.Value = True Then
        If Me.TextTimeout.Text <> DEF_TIMEOUT Then
            ulTimeOut = CLng(Me.TextTimeout.Text)
            If szParameters = "" Then
                szParameters = CH_TIMEOUT & CH_SPACE & Me.TextTimeout.Text
            Else
                szParameters = szParameters & CH_SPACE & CH_TIMEOUT & CH_SPACE & Me.TextTimeout.Text
            End If
        Else
            ulTimeOut = CLng(DEF_TIMEOUT)
        End If
    Else
        ulTimeOut = CLng(DEF_TIMEOUT)
    End If
    
    If Me.OptionRetriesOther.Value = True Then
        usRetries = CInt(Me.TextRetries.Text)
        If Me.TextRetries.Text <> DEF_RETRIES Then
            If szParameters = "" Then
                szParameters = CH_RETRIES & CH_SPACE & Me.TextRetries.Text
            Else
                szParameters = szParameters & CH_SPACE & CH_RETRIES & CH_SPACE & Me.TextRetries.Text
            End If
        Else
            usRetries = CInt(DEF_RETRIES)
        End If
    Else
        usRetries = CInt(DEF_RETRIES)
    End If
    
    'return
    SaveParameters = szParameters
    
End Function

Private Function CheckEquipment() As Boolean
Dim szMessage As String
Dim bCheckSpace As Boolean

    'init
    CheckEquipment = True
    szMessage = ""
    
    'corrections
    If Me.OptionCommunityDefault.Value = True Then
        Me.TextCommunity.Text = ""
    End If
    
    If Me.OptionTimeoutDefault.Value = True Then
        Me.TextTimeout.Text = ""
    End If
    
    If Me.OptionRetriesDefault.Value = True Then
        Me.TextRetries.Text = ""
    End If
    
    'verifications
    If Me.TextMnemo.Text = "" Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1211)
    End If
    
    If Me.TextAddress.Text = "" Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1212)
    End If
    
    If Me.OptionCommunityOther.Value = True Then
        bCheckSpace = CheckSpace(Me.TextCommunity.Text)
        If bCheckSpace = False Then
            szMessage = szMessage & Chr(13) & DllLoadResString(1221)
        End If
        
        If Me.TextCommunity.Text = "" Then
            szMessage = szMessage & Chr(13) & DllLoadResString(1213)
        End If
    End If

    If Me.OptionTimeoutOther.Value = True Then
        If CheckDecimalText(Me.TextTimeout.Text) = False Then
            szMessage = szMessage & Chr(13) & DllLoadResString(1214)
        Else
            Me.TextTimeout.Text = CLng(Me.TextTimeout.Text)
        End If
    End If
    
    If Me.OptionRetriesOther.Value = True Then
        If CheckDecimalText(Me.TextRetries.Text) = False Then
            szMessage = szMessage & Chr(13) & DllLoadResString(1215)
        Else
            Me.TextRetries.Text = CInt(Me.TextRetries.Text)
        End If
    End If
    
    'affichage message d'erreur + retour
    If szMessage <> "" Then
        MsgBox szMessage, vbExclamation, DllLoadResString(1210)
        CheckEquipment = False
    End If
    
End Function

