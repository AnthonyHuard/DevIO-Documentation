VERSION 5.00
Begin VB.Form FormDevioAxBlocSofbusPL 
   BorderStyle     =   1  'Fixed Single
   Caption         =   "FormDevioSofBusPLBloc"
   ClientHeight    =   3495
   ClientLeft      =   45
   ClientTop       =   435
   ClientWidth     =   7575
   Icon            =   "FormDevioSofBusPLBloc.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   ScaleHeight     =   3495
   ScaleWidth      =   7575
   StartUpPosition =   1  'CenterOwner
   Begin VB.OptionButton OptionBit 
      Caption         =   "Bit.(B)"
      Enabled         =   0   'False
      Height          =   255
      Left            =   4560
      TabIndex        =   20
      Tag             =   "1309"
      Top             =   2280
      Width           =   855
   End
   Begin VB.OptionButton OptionWord 
      Caption         =   "Word.(W)"
      Enabled         =   0   'False
      Height          =   255
      Left            =   3360
      TabIndex        =   19
      Tag             =   "1308"
      Top             =   2280
      Width           =   1095
   End
   Begin VB.CheckBox CheckWrite 
      Caption         =   "Ecriture.unitaire"
      Height          =   255
      Left            =   240
      TabIndex        =   18
      Tag             =   "1313"
      Top             =   2280
      Width           =   1455
   End
   Begin VB.CheckBox CheckModBus 
      Caption         =   "Adresse ModBus.:."
      Height          =   255
      Left            =   3000
      TabIndex        =   17
      Tag             =   "1306"
      Top             =   1920
      Width           =   1695
   End
   Begin VB.ComboBox cbAddress 
      Height          =   315
      Left            =   4200
      Style           =   2  'Dropdown List
      TabIndex        =   15
      Top             =   1440
      Width           =   3135
   End
   Begin VB.TextBox TextAddress 
      Alignment       =   1  'Right Justify
      Enabled         =   0   'False
      Height          =   285
      Left            =   4680
      TabIndex        =   14
      Text            =   "TextAddress"
      Top             =   1920
      Width           =   615
   End
   Begin VB.ComboBox cbEquipment 
      Enabled         =   0   'False
      Height          =   315
      Left            =   1440
      Style           =   2  'Dropdown List
      TabIndex        =   12
      Top             =   1440
      Width           =   1095
   End
   Begin VB.ComboBox cbTypeIO 
      Height          =   315
      Left            =   6000
      Style           =   2  'Dropdown List
      TabIndex        =   10
      Top             =   2160
      Width           =   1335
   End
   Begin VB.TextBox TextPeriode 
      Alignment       =   1  'Right Justify
      Height          =   285
      Left            =   1440
      TabIndex        =   8
      Text            =   "TextPeriode"
      Top             =   1920
      Width           =   735
   End
   Begin VB.CommandButton CmdOK 
      Caption         =   ".Valider"
      Height          =   375
      Left            =   4440
      TabIndex        =   6
      Tag             =   "2"
      Top             =   3000
      Width           =   1335
   End
   Begin VB.CommandButton CmdClose 
      Cancel          =   -1  'True
      Caption         =   ".Fermer"
      Height          =   375
      Left            =   6000
      TabIndex        =   5
      Tag             =   "3"
      Top             =   3000
      Width           =   1335
   End
   Begin VB.CommandButton CmdMore 
      Caption         =   "Avancé..."
      Height          =   375
      Left            =   2880
      TabIndex        =   4
      Tag             =   "99"
      Top             =   3000
      Width           =   1335
   End
   Begin VB.TextBox TextMnemo 
      Height          =   285
      Left            =   1440
      TabIndex        =   3
      Tag             =   "1301"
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
   Begin VB.Label LabelType 
      Caption         =   "Type de bloc.:."
      Height          =   255
      Left            =   3000
      TabIndex        =   16
      Tag             =   "1305"
      Top             =   1440
      Width           =   1095
   End
   Begin VB.Image Image1 
      Height          =   390
      Left            =   120
      Picture         =   "FormDevioSofBusPLBloc.frx":030A
      Stretch         =   -1  'True
      Top             =   2760
      Width           =   1140
   End
   Begin VB.Label LabelFamily 
      Caption         =   "Type d'équipement.:."
      Height          =   495
      Left            =   240
      TabIndex        =   13
      Tag             =   "1304"
      Top             =   1320
      Width           =   1215
   End
   Begin VB.Line Line1 
      X1              =   120
      X2              =   7440
      Y1              =   2760
      Y2              =   2760
   End
   Begin VB.Label LabelTypeIO 
      Caption         =   "Type E/S.:."
      Height          =   255
      Left            =   5880
      TabIndex        =   11
      Tag             =   "1302"
      Top             =   1920
      Width           =   855
   End
   Begin VB.Label Label8 
      AutoSize        =   -1  'True
      Caption         =   " (ms)"
      Height          =   195
      Left            =   2160
      TabIndex        =   9
      Top             =   2040
      Width           =   330
   End
   Begin VB.Label LabelPeriod 
      Caption         =   "Périodicité.:."
      Height          =   255
      Left            =   240
      TabIndex        =   7
      Tag             =   "1303"
      Top             =   1920
      Width           =   975
   End
   Begin VB.Label LabelDesc 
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
      Tag             =   "1301"
      Top             =   360
      Width           =   1215
   End
End
Attribute VB_Name = "FormDevioAxBlocSofbusPL"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit


Dim bOK As Boolean


Private Sub cbAddress_Click()
Dim szReq As String
Dim rs As Recordset
Dim szColumn As String

    If Me.cbAddress.ListIndex <> COMBO_NO_SELECTION Then
        szReq = SELECTFROM & sSofbus.szTableBloc & WHERE & _
                COL_BLOC_ID & CStr(Me.cbEquipment.ListIndex) & " = " & Me.cbAddress.ListIndex
        Set rs = sDBActiveX.dbActiveX.OpenRecordset(szReq)
        Call rsCount(rs)
        
        Me.cbTypeIO.ListIndex = rs(COL_BLOC_IO)
        Me.cbTypeIO.Enabled = False
        
        'si creation et unicite
        If sBlocWork.usIDBloc = 0 Then
            If rs(COL_BLOC_UNIC) = True Then
                Me.TextMnemo.Text = rs(COL_BLOC_MNEMO)
                Me.TextDescription.Text = Me.cbAddress.Text
            End If
        End If
        
        If rs(COL_BLOC_PERIOD) = True Then
            Me.TextPeriode.Enabled = True
            Me.LabelPeriod.Enabled = True
        Else
            Me.TextPeriode.Enabled = False
            Me.LabelPeriod.Enabled = False
            Me.TextPeriode.Text = "0"
        End If
    End If
    
End Sub

Private Sub cbTypeIO_Click()

    If Me.cbTypeIO.ListIndex = DEVIO_INPUT Then
        Me.CheckWrite.Enabled = False
        Me.CheckWrite.Value = Unchecked
    Else
        Me.CheckWrite.Enabled = True
    End If
    
End Sub

Private Sub CheckModBus_Click()
    
    If Me.CheckModBus.Value = Checked Then
        Me.TextAddress.Enabled = True
        Me.cbAddress.ListIndex = COMBO_NO_SELECTION
        Me.cbAddress.Enabled = False
        Me.cbTypeIO.Enabled = True
        Me.OptionWord.Enabled = True
        Me.OptionBit.Enabled = True
    Else
        Me.TextAddress.Enabled = False
        Me.TextAddress.Text = ""
        Me.cbAddress.Enabled = True
        Me.OptionWord.Enabled = False
        Me.OptionBit.Enabled = False
    End If
    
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
Dim szReq As String
Dim rs As Recordset

    'verification des données
    If CheckBloc = True Then
        'renseignement struct
        
        'enregistrement a faire
        sCommonWork.bCancel = False
        'apres le 1er enregistrement, ce n'est plus un nouvel enregistrement (fenetre conserve les donnees)
        'sCommonWork.bNew = False
        
        'struct de donnees
        'sBlocWork.usIDBloc
        'sBlocWork.usIDEq
        sBlocWork.szNom = Me.TextMnemo.Text
        sBlocWork.szDescription = Me.TextDescription.Text
        sBlocWork.ulPeriode = CLng(Me.TextPeriode.Text)
        sBlocWork.usIOType = Me.cbTypeIO.ListIndex
        
        'sBlocWork.szParameter = ""
        If Me.CheckWrite.Value = Checked Then
            sBlocWork.szParameter = SINGLE_WRITE_PARAMETER
        Else
            sBlocWork.szParameter = ""
        End If
        
        'adresse
        If Me.CheckModBus.Value = Checked Then
            sBlocWork.szAdresse = Me.TextAddress.Text
            If Me.OptionBit.Value = True Then
                sBlocWork.szAdresse = CH_BLOCK_ADDRESS_BIT & sBlocWork.szAdresse
            Else
                sBlocWork.szAdresse = CH_BLOCK_ADDRESS_WORD & sBlocWork.szAdresse
            End If
        Else
            szReq = SELECTFROM & sSofbus.szTableBloc & WHERE & _
                    COL_BLOC_ID & CStr(Me.cbEquipment.ListIndex) & " = " & Me.cbAddress.ListIndex
            Set rs = sDBActiveX.dbActiveX.OpenRecordset(szReq)
            Call rsCount(rs)
            
            sBlocWork.szAdresse = rs(COL_BLOC_ADDRESS)
        End If
        
        'positionne la validation
        bOK = True
        
        'ferme fenetre
        Unload Me
    End If
    
End Sub

Private Sub TextPeriode_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextPeriode, KeyAscii)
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
Dim szFamily As String
    
    'libelles
    DllLoadResStrings Me
    Me.Caption = DllLoadResString(sSofbus.lTagBloc)
    
    'init
    bOK = False
    
    'tabulations: ordonancement dans le meme ordre que les lignes
    Me.TextMnemo.TabIndex = LoadTabIndex(G_iTab, True)
    Me.TextDescription.TabIndex = LoadTabIndex(G_iTab)
    Me.TextPeriode.TabIndex = LoadTabIndex(G_iTab)
    Me.cbAddress.TabIndex = LoadTabIndex(G_iTab)
    Me.CheckModBus.TabIndex = LoadTabIndex(G_iTab)
    Me.TextAddress.TabIndex = LoadTabIndex(G_iTab)
    Me.OptionWord.TabIndex = LoadTabIndex(G_iTab)
    Me.OptionBit.TabIndex = LoadTabIndex(G_iTab)
    Me.cbTypeIO.TabIndex = LoadTabIndex(G_iTab)
    Me.CheckWrite.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdMore.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdOK.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdClose.TabIndex = LoadTabIndex(G_iTab)
    
    'tailles maxi
    Me.TextMnemo.MaxLength = DEVIO_LEN_OBJECT_NAME
    Me.TextDescription.MaxLength = DEVIO_LEN_OBJECT_DESCRIPTION
    Me.TextPeriode.MaxLength = DEVIO_LEN_PERIODE
    Me.TextAddress.MaxLength = Len(CStr(MAX_SOFBUS_ADDRESS))
    
    'type IO
    LoadComboIO Me.cbTypeIO
    
    'chargement combo equipement, avec selection
    szFamily = GetFamilyEquipment(sCommonWork.szParametersEqpt)
    Me.cbEquipment.ListIndex = LoadComboEquipment(Me.cbEquipment, sSofbus.szTableEqpt, szFamily)
    
    If Me.cbEquipment.ListIndex <> COMBO_NO_SELECTION Then
        'initialisation des donnees
        If sCommonWork.bNew = True Then
            Me.cbTypeIO.ListIndex = COMBO_NO_SELECTION
            Me.OptionWord.Value = True
        Else
        End If
        
        Me.TextPeriode.Text = sBlocWork.ulPeriode
        
        Me.cbAddress.ListIndex = InitCbBlocs(Me.cbEquipment.ListIndex, sBlocWork.szAdresse)
        
        Me.TextMnemo.Text = sBlocWork.szNom
        Me.TextDescription.Text = sBlocWork.szDescription
        
        If sBlocWork.szParameter = SINGLE_WRITE_PARAMETER Then
            Me.CheckWrite.Value = Checked
        End If
        
        'si bloc ModBus
        If Me.cbAddress.ListIndex = COMBO_NO_SELECTION Then
            If sCommonWork.bNew = False Then
                Me.CheckModBus.Value = Checked
                'Me.TextAddress.Text = sBlocWork.szAdresse
                
                If Mid(sBlocWork.szAdresse, 1, Len(CH_BLOCK_ADDRESS_BIT)) = CH_BLOCK_ADDRESS_BIT Then
                    Me.OptionBit.Value = True
                    Me.TextAddress.Text = Mid(sBlocWork.szAdresse, Len(CH_BLOCK_ADDRESS_BIT) + 1)
                Else
                    Me.OptionWord.Value = True
                    Me.TextAddress.Text = Mid(sBlocWork.szAdresse, Len(CH_BLOCK_ADDRESS_WORD) + 1)
                End If
            Else
                Me.CheckModBus.Value = Unchecked
                Me.TextAddress.Text = ""
            End If
        Else
            Me.CheckModBus.Value = Unchecked
            Me.TextAddress.Text = ""
        End If
        
        If sCommonWork.bNew = True Then
            'Me.TextMnemo.Text = ""
            'Me.TextDescription.Text = ""
            'Me.cbTypeIO.ListIndex = COMBO_NO_SELECTION
            'Me.TextPeriode.Text = INIT_NULL_VALUE
            
            'chargement liste des blocs
            'Me.cbAddress.ListIndex = InitCbBlocs(Me.cbEquipment.ListIndex, "")
            'Me.TextAddress.Text = ""
        Else
            'Me.TextMnemo.Text = sBlocWork.szNom
            'Me.TextDescription.Text = sBlocWork.szDescription
            'Me.TextPeriode.Text = sBlocWork.ulPeriode
            
            'chargement liste des blocs
            'Me.cbAddress.ListIndex = InitCbBlocs(Me.cbEquipment.ListIndex, sBlocWork.szAdresse)
            
            'si bloc ModBus
            'If Me.cbAddress.ListIndex = COMBO_NO_SELECTION Then
            '    Me.CheckModBus.Value = Checked
            '    Me.TextAddress.Text = sBlocWork.szAdresse
            'Else
            '    Me.CheckModBus.Value = Unchecked
            '    Me.TextAddress.Text = ""
            'End If
    
           'impossible de changer le type
            Me.LabelTypeIO.Enabled = False
            Me.cbTypeIO.Enabled = False
            Me.cbTypeIO.ListIndex = sBlocWork.usIOType
            
            'ne plus changer le type de requête
            'Me.LabelType.Enabled = False
            Me.cbAddress.Enabled = False
            Me.CheckModBus.Enabled = False
            'If Me.CheckModBus.Value = Unchecked Then
            '    Me.TextAddress.Enabled = False
            'End If
        End If
        
        'si modif interdite
        If sCommonWork.bCancel = True Then
            Me.CmdOK.Enabled = False
        End If
    Else
        Me.CmdOK.Enabled = False
    
        Me.TextMnemo.Text = ""
        Me.TextDescription.Text = ""
        Me.cbTypeIO.ListIndex = COMBO_NO_SELECTION
        Me.TextPeriode.Text = INIT_NULL_VALUE
        Me.TextAddress.Text = ""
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

Private Function InitCbBlocs(iFamily As Integer, szBlocAddress As String) As Integer
Dim szReq As String
Dim rs As Recordset
Dim iCount As Integer
Dim iIndex As Integer

    InitCbBlocs = COMBO_NO_SELECTION
    
    If sDBActiveX.bConnect = True Then
        szReq = SELECTFROM & sSofbus.szTableBloc & WHERE & _
                COL_BLOC_ID & CStr(Me.cbEquipment.ListIndex) & ISNOTNUL & _
                ORDERBY & COL_BLOC_ID & CStr(Me.cbEquipment.ListIndex)
        Set rs = sDBActiveX.dbActiveX.OpenRecordset(szReq)
        iCount = rsCount(rs)
        
        If iCount > 0 Then
            For iIndex = 1 To iCount
                Me.cbAddress.AddItem DllLoadResString(rs(COL_BLOC_DESC)), rs(COL_BLOC_ID & CStr(Me.cbEquipment.ListIndex))
                
                If szBlocAddress = rs(COL_BLOC_ADDRESS) Then
                    InitCbBlocs = rs(COL_BLOC_ID & CStr(Me.cbEquipment.ListIndex))
                End If
                
                rs.MoveNext
            Next iIndex
        End If
    End If
    
End Function

Private Function CheckBloc() As Boolean
Dim szMessage As String

    'init
    CheckBloc = True
    szMessage = ""
    
    'verifications
    If Me.TextMnemo.Text = "" Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1321)
    End If
    
    If Me.cbTypeIO.ListIndex = COMBO_NO_SELECTION Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1322)
    End If
    
    If CheckDecimalText(Me.TextPeriode.Text) = False Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1323)
    Else
        Me.TextPeriode.Text = CLng(Me.TextPeriode.Text)
    End If
    
    If Me.CheckModBus.Value = Checked Then
        If CheckDecimalText(Me.TextAddress.Text) = False Then
            szMessage = szMessage & Chr(13) & DllLoadResString(1324)
        Else
            Me.TextAddress.Text = CLng(Me.TextAddress.Text)
            
            If CLng(Me.TextAddress.Text) < MIN_SOFBUS_ADDRESS Or CLng(Me.TextAddress.Text) > MAX_SOFBUS_ADDRESS Then
                szMessage = szMessage & Chr(13) & DllLoadResString(1325) & MIN_SOFBUS_ADDRESS & DllLoadResString(1327) & MAX_SOFBUS_ADDRESS
            End If
        End If
        
        'If Me.cbTypeIO.ListIndex = COMBO_NO_SELECTION Then
        '    szMessage = szMessage & Chr(13) & DllLoadResString(1322)
        'End If
    Else
        If Me.cbAddress.ListIndex = COMBO_NO_SELECTION Then
            szMessage = szMessage & Chr(13) & DllLoadResString(1326)
        End If
    End If
    
    'affichage message d'erreur + retour
    If szMessage <> "" Then
        MsgBox szMessage, vbExclamation, DllLoadResString(1320)
        CheckBloc = False
    End If
    
End Function

