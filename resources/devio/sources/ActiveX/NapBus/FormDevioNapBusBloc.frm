VERSION 5.00
Begin VB.Form FormDevioAxBloc 
   BorderStyle     =   1  'Fixed Single
   Caption         =   "FormDevioNapBusBloc"
   ClientHeight    =   4575
   ClientLeft      =   45
   ClientTop       =   435
   ClientWidth     =   7575
   Icon            =   "FormDevioNapBusBloc.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   ScaleHeight     =   4575
   ScaleWidth      =   7575
   StartUpPosition =   1  'CenterOwner
   Tag             =   "1300"
   Begin VB.CheckBox CheckAddress 
      Height          =   255
      Left            =   360
      TabIndex        =   28
      Top             =   1320
      Value           =   1  'Checked
      Width           =   255
   End
   Begin VB.CheckBox CheckWrite 
      Caption         =   "Ecriture.unitaire"
      Height          =   255
      Left            =   240
      TabIndex        =   25
      Tag             =   "1305"
      Top             =   3240
      Width           =   1455
   End
   Begin VB.Frame FrameData 
      Caption         =   "     .Adressage des données "
      Height          =   1695
      Left            =   240
      TabIndex        =   14
      Tag             =   "1311"
      Top             =   1320
      Width           =   7095
      Begin VB.CheckBox CheckCA 
         Caption         =   ".Alarmes converties"
         Height          =   375
         Left            =   3120
         TabIndex        =   27
         Tag             =   "1028"
         Top             =   1200
         Width           =   1815
      End
      Begin VB.CheckBox CheckBI 
         Caption         =   ".Booléen inversé"
         Height          =   375
         Left            =   960
         TabIndex        =   26
         Tag             =   "1025"
         Top             =   1200
         Width           =   1815
      End
      Begin VB.ComboBox cbTable 
         Height          =   315
         Left            =   960
         Style           =   2  'Dropdown List
         TabIndex        =   19
         Top             =   360
         Width           =   1695
      End
      Begin VB.TextBox TextLi 
         Alignment       =   1  'Right Justify
         Height          =   285
         Left            =   6360
         TabIndex        =   18
         Text            =   "TextLi"
         Top             =   360
         Width           =   495
      End
      Begin VB.ComboBox cbType 
         Height          =   315
         Left            =   3960
         Style           =   2  'Dropdown List
         TabIndex        =   17
         Top             =   840
         Width           =   1935
      End
      Begin VB.TextBox TextCi 
         Alignment       =   1  'Right Justify
         Height          =   285
         Left            =   3960
         TabIndex        =   16
         Text            =   "TextCi"
         Top             =   360
         Width           =   495
      End
      Begin VB.TextBox TextTi 
         Alignment       =   1  'Right Justify
         Enabled         =   0   'False
         Height          =   285
         Left            =   2160
         TabIndex        =   15
         Text            =   "TextTi"
         Top             =   840
         Width           =   495
      End
      Begin VB.Label LabelTable 
         Caption         =   "Table.:."
         Height          =   255
         Left            =   240
         TabIndex        =   24
         Tag             =   "1312"
         Top             =   360
         Width           =   615
      End
      Begin VB.Label LabelLi 
         Alignment       =   1  'Right Justify
         Caption         =   "Ligne.:."
         Height          =   255
         Left            =   5640
         TabIndex        =   23
         Tag             =   "1316"
         Top             =   360
         Width           =   615
      End
      Begin VB.Label LabelTi 
         Alignment       =   1  'Right Justify
         Caption         =   "Numéro table.:."
         Enabled         =   0   'False
         Height          =   255
         Left            =   720
         TabIndex        =   22
         Tag             =   "1313"
         Top             =   840
         Width           =   1335
      End
      Begin VB.Label LabelType 
         Alignment       =   1  'Right Justify
         Caption         =   "Type.:."
         Height          =   255
         Left            =   3240
         TabIndex        =   21
         Tag             =   "1315"
         Top             =   840
         Width           =   615
      End
      Begin VB.Label LabelCi 
         Alignment       =   1  'Right Justify
         Caption         =   "Colonne.:."
         Height          =   255
         Left            =   3000
         TabIndex        =   20
         Tag             =   "1314"
         Top             =   360
         Width           =   855
      End
   End
   Begin VB.ComboBox cbEquipment 
      Enabled         =   0   'False
      Height          =   315
      Left            =   6000
      Style           =   2  'Dropdown List
      TabIndex        =   12
      Top             =   3240
      Width           =   1335
   End
   Begin VB.ComboBox cbTypeIO 
      Height          =   315
      Left            =   6000
      Style           =   2  'Dropdown List
      TabIndex        =   10
      Top             =   360
      Width           =   1335
   End
   Begin VB.TextBox TextPeriode 
      Alignment       =   1  'Right Justify
      Height          =   285
      Left            =   3000
      TabIndex        =   8
      Text            =   "TextPeriode"
      Top             =   3240
      Width           =   735
   End
   Begin VB.CommandButton CmdOK 
      Caption         =   ".Valider"
      Height          =   375
      Left            =   4440
      TabIndex        =   6
      Tag             =   "2"
      Top             =   4080
      Width           =   1335
   End
   Begin VB.CommandButton CmdClose 
      Cancel          =   -1  'True
      Caption         =   ".Fermer"
      Height          =   375
      Left            =   6000
      TabIndex        =   5
      Tag             =   "3"
      Top             =   4080
      Width           =   1335
   End
   Begin VB.CommandButton CmdMore 
      Caption         =   "Avancé..."
      Height          =   375
      Left            =   2880
      TabIndex        =   4
      Tag             =   "99"
      Top             =   4080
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
   Begin VB.Image Image1 
      Height          =   555
      Left            =   120
      Picture         =   "FormDevioNapBusBloc.frx":030A
      Stretch         =   -1  'True
      Top             =   3840
      Width           =   930
   End
   Begin VB.Label LabelFamily 
      Alignment       =   1  'Right Justify
      Caption         =   "Type d'équipement.:."
      Height          =   255
      Left            =   4320
      TabIndex        =   13
      Tag             =   "1304"
      Top             =   3240
      Width           =   1575
   End
   Begin VB.Line Line1 
      X1              =   120
      X2              =   7440
      Y1              =   3840
      Y2              =   3840
   End
   Begin VB.Label LabelTypeIO 
      Caption         =   "Type E/S.:."
      Height          =   255
      Left            =   5160
      TabIndex        =   11
      Tag             =   "1302"
      Top             =   360
      Width           =   855
   End
   Begin VB.Label Label8 
      AutoSize        =   -1  'True
      Caption         =   " (ms)"
      Height          =   195
      Left            =   3720
      TabIndex        =   9
      Top             =   3360
      Width           =   330
   End
   Begin VB.Label Label3 
      Caption         =   "Périodicité.:."
      Height          =   255
      Left            =   2040
      TabIndex        =   7
      Tag             =   "1303"
      Top             =   3240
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
Attribute VB_Name = "FormDevioAxBloc"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit


Dim sFileEquipment As S_NAPBUS_PARAM_EQPT_FILE

Dim bOK As Boolean


Private Sub cbEquipment_Click()

    Me.FrameData.Enabled = True
            
    Call LoadComboTable(Me.cbTable, Me.cbEquipment.ListIndex, Me.cbTypeIO.ListIndex)
    
End Sub

Private Sub cbTable_Click()
Dim szTi As String
Dim szCi As String
Dim szCT As String
Dim bEnabled As Boolean

    bEnabled = CheckTableNumber(Me.cbEquipment.ListIndex, Me.cbTable, szTi, szCi, szCT)
    
    Me.TextTi.Enabled = bEnabled
    Me.TextCi.Enabled = bEnabled
    Me.cbType.Enabled = bEnabled
    Me.LabelTi.Enabled = Me.TextTi.Enabled
    Me.LabelCi.Enabled = Me.TextCi.Enabled
    Me.LabelType.Enabled = Me.cbType.Enabled
    
    If szTi <> "" Then
        Me.TextTi.Text = szTi
    End If
    If szCi <> "" Then
        Me.TextCi.Text = szCi
    End If
    If szCT <> "" Then
        Me.cbType.ListIndex = LoadComboTypeNapBus(Me.cbType, CInt(szCT))
    End If
    
    'specific pour les blocs
    If szTi <> "" And szCi <> "" Then
        Me.TextLi.Text = ""
        Me.TextLi.Enabled = False
    Else
        Me.TextLi.Enabled = True
    End If
    
    Me.LabelLi.Enabled = Me.TextLi.Enabled
    
End Sub

Private Sub cbTypeIO_Click()

    If Me.cbTypeIO.ListIndex = DEVIO_INPUT Then
        Me.CheckWrite.Enabled = False
        Me.CheckWrite.Value = Unchecked
    Else
        Me.CheckWrite.Enabled = True
    End If
    
End Sub

Private Sub CheckAddress_Click()
    If Me.CheckAddress.Value = Unchecked Then
        Me.FrameData.Enabled = False
    Else
        Me.FrameData.Enabled = True
    End If
End Sub

Private Sub CheckBI_Click()
    If Me.CheckBI.Value = Checked Then
        Me.CheckCA.Value = Unchecked
    End If
End Sub

Private Sub CheckCA_Click()
    If Me.CheckCA.Value = Checked Then
        Me.CheckBI.Value = Unchecked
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
        If Me.CheckAddress.Value = Unchecked Then
            sBlocWork.szAdresse = ARG_BLOC_NO_ADDRESS
            sBlocWork.szParameter = ""
        Else
            sBlocWork.szAdresse = SaveAddressBlockAndData(sFileEquipment, Me.TextTi, Me.TextCi, Me.TextLi, Me.cbTable.Enabled)
            sBlocWork.szParameter = SaveParamBlockAndData(sFileEquipment, Me.cbType, Me.cbTable.Enabled, Me.CheckBI, Me.CheckCA)
        End If
        
        'parametre single write en dernier!
        If Me.CheckWrite.Value = Checked Then
            If sBlocWork.szParameter <> "" Then
                sBlocWork.szParameter = sBlocWork.szParameter & CH_SPACE
            End If
            sBlocWork.szParameter = sBlocWork.szParameter & SINGLE_WRITE_PARAMETER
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

Private Sub TextTi_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextTi, KeyAscii)
End Sub

Private Sub TextCi_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextCi, KeyAscii)
End Sub

Private Sub TextLi_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextLi, KeyAscii)
End Sub

Private Sub Form_KeyDown(KeyCode As Integer, Shift As Integer)

    If KeyCode = vbKeyEscape Then
        CmdClose_Click
    ElseIf KeyCode = vbKeyReturn Then
        CmdOK_Click
    End If

End Sub

Private Sub Form_Load()
Dim byTab As Byte
Dim szFamily As String
Dim szTi As String
Dim szCi As String
Dim szLi As String
Dim szCT As String
Dim iCT As Integer
Dim iBI As Integer
Dim iCA As Integer

    'libelles
    DllLoadResStrings Me
    
    'init
    bOK = False
    
    'tabulations: ordonancement dans le meme ordre que les lignes
    byTab = 0
    Me.TextMnemo.TabIndex = TabIndex(byTab)
    Me.cbTypeIO.TabIndex = TabIndex(byTab)
    Me.TextDescription.TabIndex = TabIndex(byTab)
    Me.CheckAddress.TabIndex = TabIndex(byTab)
    Me.cbTable.TabIndex = LoadTabIndex(G_iTab)
    Me.TextTi.TabIndex = TabIndex(byTab)
    Me.TextCi.TabIndex = TabIndex(byTab)
    Me.cbType.TabIndex = TabIndex(byTab)
    Me.TextLi.TabIndex = TabIndex(byTab)
    Me.CheckWrite.TabIndex = TabIndex(byTab)
    Me.TextPeriode.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdMore.TabIndex = TabIndex(byTab)
    Me.CmdOK.TabIndex = TabIndex(byTab)
    Me.CmdClose.TabIndex = TabIndex(byTab)
    
    Me.TextTi.Text = ""
    Me.TextCi.Text = ""
    Me.TextLi.Text = ""
    
    'tailles maxi
    Me.TextMnemo.MaxLength = DEVIO_LEN_OBJECT_NAME
    Me.TextDescription.MaxLength = DEVIO_LEN_OBJECT_DESCRIPTION
    Me.TextPeriode.MaxLength = DEVIO_LEN_PERIODE
    Me.TextTi.MaxLength = LEN_NAPBUS_PARAM_NUMBER
    Me.TextCi.MaxLength = LEN_NAPBUS_PARAM_NUMBER
    Me.TextLi.MaxLength = LEN_NAPBUS_PARAM_NUMBER
    
    'type IO
    Call LoadComboIO(Me.cbTypeIO)
    
    'chargement combo equipement, avec selection
    Call LoadParamEquipment(sCommonWork.szParametersEqpt, szFamily)
    Me.cbEquipment.ListIndex = LoadComboEquipment(Me.cbEquipment, szFamily)
    
    If Me.cbEquipment.ListIndex <> COMBO_NO_SELECTION Then
        If sBlocWork.szAdresse = ARG_BLOC_NO_ADDRESS Then
            Me.CheckAddress.Value = Unchecked
        Else
            Call ReadParamEquipmentFile(Me.cbEquipment.ListIndex, sFileEquipment)
            
            szTi = sFileEquipment.szTi
            szCi = sFileEquipment.szCi
            szLi = sFileEquipment.szLi
            szCT = sFileEquipment.szCT
            
            iCT = LoadParamBlockAndData(sBlocWork.szParameter, szCT, iBI, iCA)
            Me.cbTable.ListIndex = LoadAddressBlockAndData(sBlocWork.szAdresse, szTi, szCi, szLi, Me.cbEquipment.ListIndex, iCT)
            
            Me.TextTi.Text = szTi
            Me.TextCi.Text = szCi
            Me.TextLi.Text = szLi
            Me.cbType.ListIndex = LoadComboTypeNapBus(Me.cbType, iCT)
            
            Me.CheckBI.Value = iBI
            Me.CheckCA.Value = iCA
        End If
        
        'initialisation des donnees
        If sCommonWork.bNew = True Then
            Me.cbTypeIO.ListIndex = COMBO_NO_SELECTION
        Else
            Me.cbTypeIO.ListIndex = sBlocWork.usIOType
            
           'impossible de changer le type
            Me.LabelTypeIO.Enabled = False
            Me.cbTypeIO.Enabled = False
            Me.cbTypeIO.ListIndex = sBlocWork.usIOType
            
            'parametre single write en dernier!
            If Me.cbTypeIO.ListIndex <> DEVIO_INPUT Then
                If Len(sBlocWork.szParameter) >= Len(SINGLE_WRITE_PARAMETER) Then
                    If Right(sBlocWork.szParameter, Len(SINGLE_WRITE_PARAMETER)) = SINGLE_WRITE_PARAMETER Then
                        Me.CheckWrite.Value = Checked
                    End If
                End If
            End If
        End If
        
        Me.TextPeriode.Text = sBlocWork.ulPeriode
        
        Me.TextMnemo.Text = sBlocWork.szNom
        Me.TextDescription.Text = sBlocWork.szDescription
        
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
    Else
        If CheckTypeIO(Me.cbTypeIO.ListIndex, Me.cbEquipment.ListIndex, Me.cbTable.ListIndex) = False Then
            szMessage = szMessage & Chr(13) & DllLoadResString(1329)
        End If
    End If
    
    If CheckDecimalText(Me.TextPeriode.Text) = False Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1323)
    Else
        Me.TextPeriode.Text = CLng(Me.TextPeriode.Text)
    End If
    
    If Me.CheckAddress.Value = Checked Then
        If CheckDecimalText(Me.TextTi.Text) = False Then
            szMessage = szMessage & Chr(13) & DllLoadResString(1324)
        End If
    End If
    
    If CheckDecimalText(Me.TextCi.Text, True) = False Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1325)
    End If
    
    If CheckDecimalText(Me.TextLi.Text, True) = False Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1326)
    End If
    
    If Me.TextCi.Text <> "" And Me.TextCi.Text <> sFileEquipment.szCi Then
        If Me.cbType.ListIndex = COMBO_NO_SELECTION Or Me.cbType.ListIndex = IDX_NAPBUS_NOTYPE Then
            szMessage = szMessage & Chr(13) & DllLoadResString(1327)
        End If
    End If
    
    If Me.TextTi.Text <> "" And Me.TextCi.Text <> "" And Me.TextLi.Text <> "" Then
        If Me.TextTi.Text <> sFileEquipment.szTi And Me.TextCi.Text <> sFileEquipment.szCi And Me.TextLi.Text <> sFileEquipment.szLi Then
            szMessage = szMessage & Chr(13) & DllLoadResString(1328)
        End If
    End If
    
    'affichage message d'erreur + retour
    If szMessage <> "" Then
        MsgBox szMessage, vbExclamation, DllLoadResString(1320)
        CheckBloc = False
    End If
    
End Function

