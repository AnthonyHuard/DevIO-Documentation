VERSION 5.00
Begin VB.Form FormDevioCarlEquipment 
   BorderStyle     =   1  'Fixed Single
   Caption         =   "FormDevioCarlEquipment"
   ClientHeight    =   3855
   ClientLeft      =   45
   ClientTop       =   435
   ClientWidth     =   6495
   Icon            =   "FormDevioCarlEquipment.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   ScaleHeight     =   3855
   ScaleWidth      =   6495
   ShowInTaskbar   =   0   'False
   StartUpPosition =   1  'CenterOwner
   Tag             =   "1000"
   Begin VB.CommandButton CmdDir 
      Caption         =   "..."
      Height          =   255
      Left            =   5880
      TabIndex        =   9
      Top             =   2640
      Width           =   495
   End
   Begin VB.TextBox TextFilesPath 
      Height          =   285
      Left            =   360
      TabIndex        =   8
      Text            =   "TextFilesPath"
      Top             =   2640
      Width           =   5295
   End
   Begin VB.CommandButton CmdOK 
      Caption         =   ".Valider"
      Height          =   375
      Left            =   3360
      TabIndex        =   7
      Tag             =   "2"
      Top             =   3360
      Width           =   1335
   End
   Begin VB.CommandButton CmdClose 
      Cancel          =   -1  'True
      Caption         =   ".Fermer"
      Height          =   375
      Left            =   4920
      TabIndex        =   6
      Tag             =   "3"
      Top             =   3360
      Width           =   1335
   End
   Begin VB.CommandButton CmdMore 
      Caption         =   ".Avancé..."
      Height          =   375
      Left            =   360
      TabIndex        =   5
      Tag             =   "99"
      Top             =   3360
      Width           =   1335
   End
   Begin VB.TextBox TextEquipment 
      Height          =   285
      Left            =   360
      TabIndex        =   4
      Text            =   "TextEquipment"
      Top             =   720
      Width           =   3495
   End
   Begin VB.TextBox TextDescription 
      Height          =   285
      Left            =   360
      TabIndex        =   3
      Text            =   "TextDescription"
      Top             =   1680
      Width           =   5895
   End
   Begin VB.Line Line1 
      X1              =   120
      X2              =   6360
      Y1              =   3240
      Y2              =   3240
   End
   Begin VB.Label Label3 
      Caption         =   "Répertoire de scrutation des fichiers d'échanges pour la GMAO.:."
      Height          =   255
      Left            =   240
      TabIndex        =   2
      Tag             =   "1023"
      Top             =   2280
      Width           =   4695
   End
   Begin VB.Label Label2 
      Caption         =   "Description.:."
      Height          =   255
      Left            =   240
      TabIndex        =   1
      Tag             =   "5"
      Top             =   1320
      Width           =   975
   End
   Begin VB.Label Label1 
      Caption         =   "Nom de l'équipement GMAO dans DevIO.:. "
      Height          =   255
      Left            =   240
      TabIndex        =   0
      Tag             =   "1022"
      Top             =   360
      Width           =   3135
   End
   Begin VB.Image Image1 
      Height          =   1365
      Left            =   4200
      Picture         =   "FormDevioCarlEquipment.frx":0442
      Top             =   0
      Width           =   2220
   End
End
Attribute VB_Name = "FormDevioCarlEquipment"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Dim bOK As Boolean


Private Sub CmdClose_Click()
    
    'ferme fenetre
    Unload Me
    
End Sub

Private Sub CmdDir_Click()
    
    G_szFolderChoose = App.Path
    
    FormDevioFolderChoose.Show vbModal
    
    If G_szFolderChoose <> "" Then
        Me.TextFilesPath.Text = G_szFolderChoose
    End If
    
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
        sEquipmentWork.szNom = CheckMnemoCarl(Me.TextEquipment.Text)
        Me.TextEquipment.Text = sEquipmentWork.szNom
        sEquipmentWork.szDescription = Me.TextDescription.Text
        
        'prend les 128 1ers caracteres
        sEquipmentWork.szAdresse = Mid(Me.TextFilesPath.Text, 1, DEVIO_LEN_ADDRESS_EQUIPMENT)
        If Len(Me.TextFilesPath.Text) > DEVIO_LEN_ADDRESS_EQUIPMENT Then
            'prend la suite
            sEquipmentWork.szParameter = Mid(Me.TextFilesPath.Text, DEVIO_LEN_ADDRESS_EQUIPMENT + 1)
        Else
            sEquipmentWork.szParameter = ""
        End If
        
        'donnees par defaut
        DefaultEquipmentStruct sEquipmentWork
        
        'positionne la validation
        bOK = True
        
        'ferme fenetre
        Unload Me
    End If
    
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
    Me.TextEquipment.TabIndex = LoadTabIndex(G_iTab, True)
    Me.TextDescription.TabIndex = LoadTabIndex(G_iTab)
    Me.TextFilesPath.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdMore.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdOK.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdClose.TabIndex = LoadTabIndex(G_iTab)
    
    'tailles maxi
    Me.TextDescription.MaxLength = DEVIO_LEN_OBJECT_DESCRIPTION
    Me.TextEquipment.MaxLength = DEVIO_LEN_OBJECT_NAME
    Me.TextFilesPath.MaxLength = LEN_FILES_PATH
    
    'initialisation des donnees
    If sCommonWork.bNew = True Then
        Me.TextDescription.Text = ""
        Me.TextEquipment.Text = ""
        Me.TextFilesPath.Text = ""
    Else
        Me.TextDescription.Text = sEquipmentWork.szDescription
        Me.TextEquipment.Text = sEquipmentWork.szNom
        Me.TextFilesPath.Text = sEquipmentWork.szAdresse & sEquipmentWork.szParameter
    End If
    
    'modalite de la fenetre
    SetWindowPosTOPMOST Me.hWnd
    
    'si modif interdite
    If sCommonWork.bCancel = True Then
        Me.CmdOK.Enabled = False
    End If
    
End Sub

Private Sub Form_Unload(Cancel As Integer)
'Dim sTemp As DEVIO_EQUIPMENT_IHM

    If bOK = False Then
        'pas d'enregistrement a faire
        sCommonWork.bCancel = True
        'apres le 1er enregistrement, ce n'est plus un nouvel enregistrement (fenetre conserve les donnees)
        sCommonWork.bNew = False
        
        '"memset" de la struct
        'DefaultEquipmentStruct sTemp
        'sEquipmentWork = sTemp
    End If

End Sub


Private Function CheckEquipment() As Boolean

    'init
    CheckEquipment = True
    
    If Me.TextEquipment.Text = "" Or Me.TextFilesPath.Text = "" Then
        CheckEquipment = False
        MsgBox DllLoadResString(1024), vbExclamation, "Error"
    End If
    
End Function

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

    sStruct.bModel = False
    sStruct.szModel = ""
    sStruct.szPrefixe = ""

End Sub

