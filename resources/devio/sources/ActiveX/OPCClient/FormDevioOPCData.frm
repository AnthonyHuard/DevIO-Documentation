VERSION 5.00
Begin VB.Form FormDevioOPCData 
   BorderStyle     =   1  'Fixed Single
   Caption         =   "FormDevioOPCData"
   ClientHeight    =   6015
   ClientLeft      =   45
   ClientTop       =   435
   ClientWidth     =   7455
   Icon            =   "FormDevioOPCData.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   ScaleHeight     =   6015
   ScaleWidth      =   7455
   StartUpPosition =   1  'CenterOwner
   Tag             =   "1000"
   Begin VB.Frame Frame1 
      Caption         =   ".Adresse."
      Height          =   2175
      Left            =   240
      TabIndex        =   21
      Tag             =   "1019"
      Top             =   1800
      Width           =   6495
      Begin VB.TextBox TextAddress 
         Height          =   285
         Left            =   2040
         TabIndex        =   25
         Text            =   "TextAddress"
         Top             =   840
         Width           =   3495
      End
      Begin VB.CommandButton CmdOPC 
         Caption         =   "..."
         Height          =   255
         Left            =   5760
         TabIndex        =   24
         Top             =   840
         Width           =   495
      End
      Begin VB.Label Label12 
         Caption         =   "Adresse complète de la donnée.:."
         Height          =   255
         Left            =   240
         TabIndex        =   28
         Tag             =   "1018"
         Top             =   1320
         Width           =   2415
      End
      Begin VB.Label LabelAddress 
         BorderStyle     =   1  'Fixed Single
         Caption         =   "LabelBlocAddress"
         Height          =   285
         Left            =   480
         TabIndex        =   27
         Top             =   1680
         Width           =   5775
      End
      Begin VB.Label Label1 
         Caption         =   "Nom item serveur OPC.:."
         Height          =   255
         Left            =   240
         TabIndex        =   26
         Tag             =   "1005"
         Top             =   840
         Width           =   1815
      End
      Begin VB.Label LabelGroup 
         BorderStyle     =   1  'Fixed Single
         Caption         =   "LabelGroup"
         Height          =   285
         Left            =   1080
         TabIndex        =   23
         Top             =   360
         Width           =   3495
      End
      Begin VB.Label Label9 
         Caption         =   "Groupe.:."
         Height          =   255
         Left            =   240
         TabIndex        =   22
         Tag             =   "1017"
         Top             =   360
         Width           =   735
      End
   End
   Begin VB.TextBox TextElement 
      Alignment       =   1  'Right Justify
      Height          =   285
      Left            =   4200
      TabIndex        =   19
      Text            =   "TextElement"
      Top             =   4200
      Width           =   615
   End
   Begin VB.ComboBox cbFormat 
      Height          =   315
      Left            =   1320
      Style           =   2  'Dropdown List
      TabIndex        =   17
      Top             =   4200
      Width           =   1095
   End
   Begin VB.ComboBox cbTypeIO 
      Enabled         =   0   'False
      Height          =   315
      Left            =   5880
      Style           =   2  'Dropdown List
      TabIndex        =   14
      Top             =   360
      Width           =   1335
   End
   Begin VB.TextBox TextDelta 
      Alignment       =   1  'Right Justify
      Height          =   285
      Left            =   3720
      TabIndex        =   12
      Text            =   "TextDelta"
      Top             =   4680
      Width           =   1095
   End
   Begin VB.TextBox TextPeriode 
      Alignment       =   1  'Right Justify
      Height          =   285
      Left            =   1320
      TabIndex        =   11
      Text            =   "TextPeriode"
      Top             =   4680
      Width           =   735
   End
   Begin VB.ComboBox cbBloc 
      Height          =   315
      Left            =   1320
      Style           =   2  'Dropdown List
      TabIndex        =   8
      Top             =   1320
      Width           =   3495
   End
   Begin VB.TextBox TextMnemo 
      Height          =   285
      Left            =   1320
      TabIndex        =   6
      Text            =   "TextMnemo"
      Top             =   360
      Width           =   3495
   End
   Begin VB.CommandButton CmdMore 
      Caption         =   ".Avancé..."
      Height          =   375
      Left            =   2760
      TabIndex        =   4
      Tag             =   "99"
      Top             =   5520
      Width           =   1335
   End
   Begin VB.TextBox TextDescription 
      Height          =   285
      Left            =   1320
      TabIndex        =   3
      Text            =   "TextDescription"
      Top             =   840
      Width           =   5895
   End
   Begin VB.CommandButton CmdClose 
      Cancel          =   -1  'True
      Caption         =   ".Fermer"
      Height          =   375
      Left            =   5880
      TabIndex        =   1
      Tag             =   "3"
      Top             =   5520
      Width           =   1335
   End
   Begin VB.CommandButton CmdOK 
      Caption         =   ".Valider"
      Height          =   375
      Left            =   4320
      TabIndex        =   0
      Tag             =   "2"
      Top             =   5520
      Width           =   1335
   End
   Begin VB.Line Line1 
      X1              =   120
      X2              =   7320
      Y1              =   5280
      Y2              =   5280
   End
   Begin VB.Label Label3 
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
      TabIndex        =   20
      ToolTipText     =   "DevIOIEOPCClient"
      Top             =   5280
      Width           =   1365
   End
   Begin VB.Label LabelElement 
      Caption         =   "Nombre d'éléments.:."
      Height          =   255
      Left            =   2640
      TabIndex        =   18
      Tag             =   "1007"
      Top             =   4200
      Width           =   1575
   End
   Begin VB.Label Label2 
      Caption         =   "Format.:."
      Height          =   255
      Left            =   240
      TabIndex        =   16
      Tag             =   "1006"
      Top             =   4200
      Width           =   975
   End
   Begin VB.Label Label10 
      Caption         =   "Type ES.:."
      Height          =   255
      Left            =   5040
      TabIndex        =   15
      Tag             =   "1003"
      Top             =   360
      Width           =   855
   End
   Begin VB.Label Label6 
      AutoSize        =   -1  'True
      Caption         =   " (ms)"
      Height          =   195
      Left            =   2040
      TabIndex        =   13
      Top             =   4800
      Width           =   330
   End
   Begin VB.Label Label5 
      Caption         =   "Delta.:."
      Height          =   255
      Left            =   3120
      TabIndex        =   10
      Tag             =   "1009"
      Top             =   4680
      Width           =   615
   End
   Begin VB.Label Label4 
      Caption         =   "Périodicité.:."
      Height          =   255
      Left            =   240
      TabIndex        =   9
      Tag             =   "1008"
      Top             =   4680
      Width           =   975
   End
   Begin VB.Label Label11 
      Caption         =   "Bloc.:."
      Height          =   255
      Left            =   240
      TabIndex        =   7
      Tag             =   "1004"
      Top             =   1320
      Width           =   1095
   End
   Begin VB.Label Label8 
      Caption         =   "Mnémonique.:."
      Height          =   255
      Left            =   240
      TabIndex        =   5
      Tag             =   "1001"
      Top             =   360
      Width           =   1095
   End
   Begin VB.Label Label7 
      Caption         =   "Description.:."
      Height          =   255
      Left            =   240
      TabIndex        =   2
      Tag             =   "1002"
      Top             =   840
      Width           =   1095
   End
End
Attribute VB_Name = "FormDevioOPCData"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Dim bOK As Boolean
Dim bInit As Boolean

Dim iBlocId() As Integer
Dim iBlocIndex() As Integer

Dim szPathSeparator As String


Private Sub CmdOPC_Click()

    'type de browse: donnee
    G_sContextServer.iSelectionTypeIO = sDataWork.usIOType
    
    'memo de l'adresse (path)
    G_sContextServer.szAddress = Me.LabelGroup.Caption
    If G_sContextServer.szAddress <> "" Then
        G_sContextServer.szPath = G_sContextServer.szAddress & szPathSeparator & Me.TextAddress.Text
    Else
        G_sContextServer.szPath = Me.TextAddress.Text
    End If
    
    G_iIndexFormat = Me.cbFormat.ListIndex
    
    FormDevioOPCBrowse.Show vbModal
    
    Me.TextAddress.Text = G_sContextServer.szPath

    If Me.TextAddress.Text <> G_sContextServer.szAddress Then
        'adaptation de l'adresse de la donnée en fonction de celle du bloc
        Me.TextAddress.Text = AdaptAddress(G_sContextServer.szPath)
    End If
    
    Me.cbFormat.ListIndex = G_iIndexFormat
    
    'on a pas le nombre d'éléments pour un string donc forcer l'utilisateur a le saisir
    'si pas deja fait
    If G_iIndexFormat = IDX_STRING Then
        If Me.TextElement.Text <> "" Then
            If Me.TextElement.Text = SIMPLE_ELEMENT Then
                Me.TextElement.Text = ""
            End If
        End If
    End If
    
End Sub

Private Sub cbBloc_Click()

    If Me.cbBloc.ListIndex = COMBO_NO_BLOC Then
        Me.TextPeriode.Enabled = True
                
        If Me.TextAddress.Text <> "" Then
            Me.TextAddress.Text = Me.LabelAddress.Caption
        End If
        
        Me.LabelGroup.Caption = ""
        Me.LabelAddress.Caption = Me.TextAddress.Text
        
        sAdvanceWork.bSnmpEnable = EnableCheckSNMP(G_dbProject, sDataWork.usIDEq)
    Else
        Me.TextPeriode.Enabled = False
        Me.TextPeriode.Text = sDataWork.sBlocSelectionIHM(Me.cbBloc.ListIndex - 1).ulPeriode
        
        If sDataWork.sBlocSelectionIHM(Me.cbBloc.ListIndex - 1).szAddress = EMPTY_BLOC_ADDRESS Then
            Me.LabelGroup.Caption = ""
            If Me.TextAddress.Text <> "" Then
                Me.TextAddress.Text = Me.LabelAddress.Caption
            End If

        Else
            Me.LabelGroup.Caption = sDataWork.sBlocSelectionIHM(Me.cbBloc.ListIndex - 1).szAddress
        End If
        
        ' pas de controle possible a l'init !!!
        If bInit = False Then
            If Me.LabelGroup.Caption <> "" Then
                If Mid(Me.TextAddress.Text, 1, Len(Me.LabelGroup.Caption)) = Me.LabelGroup.Caption _
                And Mid(Me.TextAddress.Text, Len(Me.LabelGroup.Caption) + Len(szPathSeparator), 1) = szPathSeparator Then
                    Me.TextAddress.Text = Mid(Me.TextAddress.Text, Len(Me.LabelGroup.Caption) + Len(szPathSeparator) + 1)
                Else
                    If Me.TextAddress.Text <> "" Then
                        If Me.LabelAddress.Caption <> (Me.LabelGroup.Caption & szPathSeparator & Me.TextAddress.Text) Then
                            If Mid(Me.TextAddress.Text, 1, Len(Me.LabelGroup.Caption)) = Me.LabelGroup.Caption _
                            And Mid(Me.TextAddress.Text, Len(Me.LabelGroup.Caption) + Len(szPathSeparator), 1) = szPathSeparator Then
                                Me.TextAddress.Text = Mid(Me.TextAddress.Text, Len(Me.LabelGroup.Caption) + Len(szPathSeparator))
                                Me.LabelAddress.Caption = Me.LabelGroup.Caption & szPathSeparator & Me.TextAddress.Text
                            Else
                                Call MsgBox(DllLoadResString(1281), vbExclamation, DllLoadResString(1271))
                                Me.TextAddress.Text = ""
                            End If
                        End If
                    End If
                End If
            End If
        Else
            Call TextAddress_Change
        End If
        
        sAdvanceWork.bSnmpEnable = EnableCheckSNMP(G_dbProject, sDataWork.usIDEq, CLng(iBlocId(Me.cbBloc.ListIndex)))
        If sAdvanceWork.bSnmpEnable = False And sAdvanceWork.bSnmp = True Then
            sAdvanceWork.bSnmp = False
        End If
    End If
    
End Sub

Private Sub cbFormat_Click()

    If Me.cbFormat.ListIndex = IDX_STRING Then
        Me.LabelElement.Enabled = True
        Me.TextElement.Enabled = True
    Else
        Me.LabelElement.Enabled = False
        Me.TextElement.Enabled = False
        Me.TextElement.Text = SIMPLE_ELEMENT
    End If

End Sub

Private Sub TextAddress_Change()

    If Me.cbBloc.ListIndex = COMBO_NO_SELECTION Or Me.cbBloc.ListIndex = COMBO_NO_BLOC Then
        Me.LabelAddress.Caption = Me.TextAddress.Text
    Else
        If Me.LabelGroup.Caption = "" Then
            Me.LabelAddress.Caption = Me.TextAddress.Text
        Else
            Me.LabelAddress.Caption = Me.LabelGroup.Caption & szPathSeparator & Me.TextAddress.Text
        End If
    End If
    
End Sub

Private Sub TextPeriode_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextPeriode, KeyAscii)
End Sub

Private Sub TextDelta_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextDelta, KeyAscii, , 0)
End Sub

Private Sub TextElement_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextElement, KeyAscii)
End Sub

Private Sub CmdOK_Click()
        
    'verification des données
    If CheckData = True Then
        'renseignement struct
        
        'enregistrement a faire
        sCommonWork.bCancel = False
        'apres le 1er enregistrement, ce n'est plus un nouvel enregistrement (fenetre conserve les donnees)
        sCommonWork.bNew = False
        
        'struct de donnees
        'sDataWork.usIDDonnees
        'sDataWork.usIDEq
        sDataWork.szDescription = Me.TextDescription.Text
        sDataWork.szNom = Me.TextMnemo.Text
        sDataWork.usIDBloc = iBlocId(Me.cbBloc.ListIndex)
        sDataWork.szAdresse = Me.TextAddress.Text
        sDataWork.usTypeDonnees = SaveFormat(Me.cbFormat.ListIndex)
        sDataWork.usNbElt = CInt(Me.TextElement.Text)
        sDataWork.ulPeriode = Me.TextPeriode.Text
        sDataWork.fDelta = Me.TextDelta.Text
        sDataWork.usPriorite = 0
        sDataWork.szParameter = ""
        
        sDataWork.szEquationInput = ""
        sDataWork.szEquationOutput = ""
        
        'positionne la validation
        bOK = True
        
        'ferme fenetre
        Unload Me
    End If
    
End Sub

Private Sub CmdClose_Click()
    
    'ferme fenetre
    Unload Me
    
End Sub

Private Sub CmdMore_Click()

    'démarrage parametrable (remis par securite)
    sCommonWork.bStart = True
    
    Call GetFormAdvancePosition(Me.Top, Me.Left, Me.Width, Me.CmdMore.Top + Me.CmdMore.Height)
    
    FormDevioAdvance.Show vbModal
    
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
    Me.cbBloc.TabIndex = LoadTabIndex(G_iTab)
    Me.TextAddress.TabIndex = LoadTabIndex(G_iTab)
    Me.cbFormat.TabIndex = LoadTabIndex(G_iTab)
    Me.TextElement.TabIndex = LoadTabIndex(G_iTab)
    Me.TextPeriode.TabIndex = LoadTabIndex(G_iTab)
    Me.TextDelta.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdMore.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdOK.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdClose.TabIndex = LoadTabIndex(G_iTab)
    
    'tailles maxi
    Me.TextDescription.MaxLength = DEVIO_LEN_OBJECT_DESCRIPTION
    Me.TextMnemo.MaxLength = DEVIO_LEN_OBJECT_NAME
    Me.TextAddress.MaxLength = DEVIO_LEN_ADDRESS
    Me.TextElement.MaxLength = DEVIO_LEN_ELEMENT
    Me.TextPeriode.MaxLength = DEVIO_LEN_PERIODE
    Me.TextDelta.MaxLength = DEVIO_LEN_DELTA
    
    szPathSeparator = GetPathSeparator(sCommonWork.szParametersEqpt)
    
    'remplissage de la combo des blocs
    InitComboBloc
    
    'Type IO
    LoadComboIO Me.cbTypeIO
    Me.cbTypeIO.ListIndex = sDataWork.usIOType
    
    'format de donnee
    InitComboFormat
    cbFormat_Click
    
    'initialisation des donnees
    If sCommonWork.bNew = True Then
        Me.TextDescription.Text = ""
        Me.TextMnemo.Text = ""
        Me.TextAddress.Text = ""
        Me.TextPeriode.Text = INIT_NULL_VALUE
        Me.TextDelta.Text = INIT_NULL_VALUE
        
        'pas de bloc
        Me.cbBloc.ListIndex = COMBO_NO_BLOC
        
        sAdvanceWork.bSnmpEnable = EnableCheckSNMP(G_dbProject, sDataWork.usIDEq)
    Else
        Me.TextDescription.Text = sDataWork.szDescription
        Me.TextMnemo.Text = sDataWork.szNom
        Me.TextAddress.Text = sDataWork.szAdresse
        Me.TextPeriode.Text = sDataWork.ulPeriode
        Me.TextDelta.Text = sDataWork.fDelta
        
        Me.cbFormat.ListIndex = LoadFormat(sDataWork.usTypeDonnees, sDataWork.usNbElt, Me.TextElement)
        
        'bloc
        bInit = True
        Me.cbBloc.ListIndex = iBlocIndex(sDataWork.usIDBloc)
        bInit = False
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

Private Sub InitComboBloc()
Dim iIndex As Integer

    Me.cbBloc.Clear
    
    ReDim iBlocId(1)
    ReDim iBlocIndex(1)
    
    Me.cbBloc.AddItem DllLoadResString(1020), COMBO_NO_BLOC
    iBlocId(COMBO_NO_BLOC) = COMBO_NO_BLOC
    iBlocIndex(COMBO_NO_BLOC) = COMBO_NO_BLOC
    
    
    If sDataWork.usNumberBloc > 0 Then
        ReDim Preserve iBlocId(sDataWork.usNumberBloc)
        ReDim Preserve iBlocIndex(sDataWork.usMaxBlocId)
        
        For iIndex = 1 To sDataWork.usNumberBloc
            Me.cbBloc.AddItem sDataWork.sBlocSelectionIHM(iIndex - 1).szMnemo, iIndex
            iBlocId(iIndex) = sDataWork.sBlocSelectionIHM(iIndex - 1).usID
            iBlocIndex(sDataWork.sBlocSelectionIHM(iIndex - 1).usID) = iIndex
        Next iIndex
    End If
    
End Sub

Private Sub InitComboFormat()

    Me.cbFormat.Clear
    Me.cbFormat.AddItem FORMAT_BOOL, IDX_BOOL
    Me.cbFormat.AddItem FORMAT_BYTE, IDX_BYTE
    Me.cbFormat.AddItem FORMAT_CHAR, IDX_CHAR
    Me.cbFormat.AddItem FORMAT_UCHAR, IDX_UCHAR
    Me.cbFormat.AddItem FORMAT_SHORT, IDX_SHORT
    Me.cbFormat.AddItem FORMAT_USHORT, IDX_USHORT
    Me.cbFormat.AddItem FORMAT_INT, IDX_INT
    Me.cbFormat.AddItem FORMAT_UINT, IDX_UINT
    Me.cbFormat.AddItem FORMAT_LONG, IDX_LONG
    Me.cbFormat.AddItem FORMAT_ULONG, IDX_ULONG
    Me.cbFormat.AddItem FORMAT_FLOAT, IDX_FLOAT
    Me.cbFormat.AddItem FORMAT_DOUBLE, IDX_DOUBLE
    Me.cbFormat.AddItem FORMAT_STRING, IDX_STRING

    Me.cbFormat.ListIndex = COMBO_NO_SELECTION
    
End Sub

Private Function LoadFormat(iFormat As Integer, iElement As Integer, TextElement As TextBox) As Integer

    Select Case iFormat
        Case DEVIO_DATA_BOOL
            LoadFormat = IDX_BOOL
        Case DEVIO_DATA_BYTE
            LoadFormat = IDX_BYTE
        Case DEVIO_DATA_UCHAR
            LoadFormat = IDX_UCHAR
        Case DEVIO_DATA_CHAR
            LoadFormat = IDX_CHAR
        Case DEVIO_DATA_USHORT
            LoadFormat = IDX_USHORT
        Case DEVIO_DATA_SHORT
            LoadFormat = IDX_SHORT
        Case DEVIO_DATA_UINT
            LoadFormat = IDX_UINT
        Case DEVIO_DATA_INT
            LoadFormat = IDX_INT
        Case DEVIO_DATA_ULONG
            LoadFormat = IDX_ULONG
        Case DEVIO_DATA_LONG
            LoadFormat = IDX_LONG
        Case DEVIO_DATA_FLOAT
            LoadFormat = IDX_FLOAT
        Case DEVIO_DATA_DOUBLE
            LoadFormat = IDX_DOUBLE
        Case DEVIO_DATA_STRING
            LoadFormat = IDX_STRING
            TextElement.Text = iElement
        Case Else
            LoadFormat = COMBO_NO_SELECTION
    End Select
    
End Function

Private Function SaveFormat(iFormat As Integer) As Integer

    Select Case iFormat
        Case IDX_BOOL
            SaveFormat = DEVIO_DATA_BOOL
        Case IDX_BYTE
            SaveFormat = DEVIO_DATA_BYTE
        Case IDX_CHAR
            SaveFormat = DEVIO_DATA_CHAR
        Case IDX_UCHAR
            SaveFormat = DEVIO_DATA_UCHAR
        Case IDX_SHORT
            SaveFormat = DEVIO_DATA_SHORT
        Case IDX_USHORT
            SaveFormat = DEVIO_DATA_USHORT
        Case IDX_INT
            SaveFormat = DEVIO_DATA_INT
        Case IDX_UINT
            SaveFormat = DEVIO_DATA_UINT
        Case IDX_LONG
            SaveFormat = DEVIO_DATA_LONG
        Case IDX_ULONG
            SaveFormat = DEVIO_DATA_ULONG
        Case IDX_FLOAT
            SaveFormat = DEVIO_DATA_FLOAT
        Case IDX_DOUBLE
            SaveFormat = DEVIO_DATA_DOUBLE
        Case IDX_STRING
            SaveFormat = DEVIO_DATA_STRING
    End Select
    
End Function

Private Function CheckData() As Boolean
Dim szMessage As String

    'init
    CheckData = True
    szMessage = ""
    
    'verification
    If Me.TextMnemo.Text = "" Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1011)
    End If
    
    If Me.TextAddress.Text = "" Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1012)
    End If
    
    If Me.cbFormat.ListIndex = COMBO_NO_SELECTION Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1013)
    End If
    
    If CheckDecimalText(Me.TextElement.Text) = False Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1014)
    Else
        Me.TextElement.Text = CInt(Me.TextElement.Text)
        
        If CInt(Me.TextElement.Text) = 0 Then
            szMessage = szMessage & Chr(13) & DllLoadResString(1014)
        End If
    End If
    
    If CheckDecimalText(Me.TextPeriode.Text) = False Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1015)
    Else
        Me.TextPeriode.Text = CLng(Me.TextPeriode.Text)
    End If
    
    If CheckDecimalText(Me.TextDelta.Text) = False Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1016)
    Else
        Me.TextDelta.Text = CDbl(Me.TextDelta.Text)
    End If
    
    'affichage message d'erreur + retour
    If szMessage <> "" Then
        MsgBox szMessage, vbExclamation, DllLoadResString(1010)
        CheckData = False
    End If
    
End Function

Private Function AdaptAddress(szAddress As String) As String

    AdaptAddress = szAddress
    
    'si un bloc selectionne
    If Me.cbBloc.ListIndex > COMBO_NO_BLOC Then
        If sDataWork.sBlocSelectionIHM(Me.cbBloc.ListIndex - 1).szAddress <> EMPTY_BLOC_ADDRESS Then
            If Mid(szAddress, 1, Len(sDataWork.sBlocSelectionIHM(Me.cbBloc.ListIndex - 1).szAddress)) = sDataWork.sBlocSelectionIHM(Me.cbBloc.ListIndex - 1).szAddress _
            And Mid(szAddress, Len(sDataWork.sBlocSelectionIHM(Me.cbBloc.ListIndex - 1).szAddress) + Len(szPathSeparator), 1) = szPathSeparator Then
                AdaptAddress = Mid(szAddress, Len(sDataWork.sBlocSelectionIHM(Me.cbBloc.ListIndex - 1).szAddress) + Len(szPathSeparator) + 1)
            Else
                Call MsgBox(DllLoadResString(1281), vbExclamation, DllLoadResString(1271))
                Me.cbBloc.ListIndex = COMBO_NO_BLOC
            End If
        End If
    End If

End Function
