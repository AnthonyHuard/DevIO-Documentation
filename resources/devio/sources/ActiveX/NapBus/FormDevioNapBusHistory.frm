VERSION 5.00
Begin VB.Form FormDevioAxHistory 
   BorderStyle     =   1  'Fixed Single
   Caption         =   "FormDevioNapBusHistory"
   ClientHeight    =   6855
   ClientLeft      =   45
   ClientTop       =   435
   ClientWidth     =   7575
   Icon            =   "FormDevioNapBusHistory.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   ScaleHeight     =   6855
   ScaleWidth      =   7575
   StartUpPosition =   1  'CenterOwner
   Tag             =   "1150"
   Begin VB.CheckBox CheckClass 
      Caption         =   ".Classification des alarmes"
      Height          =   255
      Left            =   240
      TabIndex        =   34
      Tag             =   "1168"
      Top             =   4560
      Width           =   2175
   End
   Begin VB.CheckBox CheckAlarm 
      Caption         =   ".Acquittement automatique des alarmes dans l'historique des alarmes"
      Height          =   255
      Left            =   240
      TabIndex        =   33
      Tag             =   "1167"
      Top             =   4200
      Width           =   5175
   End
   Begin VB.ComboBox cbEquipment 
      Enabled         =   0   'False
      Height          =   315
      Left            =   6000
      Style           =   2  'Dropdown List
      TabIndex        =   28
      Top             =   3720
      Width           =   1335
   End
   Begin VB.Frame FrameHisto 
      Caption         =   ".Numéros de colonne dans le fichier"
      Height          =   1215
      Left            =   240
      TabIndex        =   15
      Tag             =   "1155"
      Top             =   2280
      Width           =   7095
      Begin VB.OptionButton OptionField 
         Caption         =   ".champs"
         Height          =   255
         Left            =   5880
         TabIndex        =   32
         Tag             =   "1166"
         Top             =   840
         Width           =   975
      End
      Begin VB.OptionButton OptionByte 
         Caption         =   ".octets"
         Height          =   255
         Left            =   4800
         TabIndex        =   31
         Tag             =   "1165"
         Top             =   840
         Width           =   975
      End
      Begin VB.TextBox TextValue 
         Alignment       =   1  'Right Justify
         Height          =   285
         Left            =   6240
         TabIndex        =   18
         Text            =   "TextHnt"
         Top             =   360
         Width           =   495
      End
      Begin VB.TextBox TextTime 
         Alignment       =   1  'Right Justify
         Height          =   285
         Left            =   1440
         TabIndex        =   17
         Text            =   "TextHti"
         Top             =   360
         Width           =   495
      End
      Begin VB.TextBox TextName 
         Alignment       =   1  'Right Justify
         Height          =   285
         Left            =   3720
         TabIndex        =   16
         Text            =   "TextHpi"
         Top             =   360
         Width           =   495
      End
      Begin VB.Label LabelOffset 
         Alignment       =   1  'Right Justify
         Caption         =   "Unités de décalage pour le 1er enregistrement.:."
         Height          =   255
         Left            =   360
         TabIndex        =   30
         Tag             =   "1164"
         Top             =   840
         Width           =   4215
      End
      Begin VB.Label LabelValue 
         Caption         =   "Valeur variable.:."
         Height          =   255
         Left            =   4920
         TabIndex        =   21
         Tag             =   "1158"
         Top             =   360
         Width           =   1335
      End
      Begin VB.Label LabelTime 
         Caption         =   "Horodatage.:."
         Height          =   255
         Left            =   360
         TabIndex        =   20
         Tag             =   "1156"
         Top             =   360
         Width           =   1095
      End
      Begin VB.Label LabelName 
         Caption         =   "Nom variable.:."
         Height          =   255
         Left            =   2520
         TabIndex        =   19
         Tag             =   "1157"
         Top             =   360
         Width           =   1215
      End
   End
   Begin VB.Frame Frame1 
      Caption         =   ".Paramètres fichier équipement"
      Height          =   855
      Left            =   240
      TabIndex        =   22
      Tag             =   "1162"
      Top             =   1320
      Width           =   7095
      Begin VB.CheckBox CheckDump 
         Caption         =   ".Image de la structure"
         CausesValidation=   0   'False
         Height          =   255
         Left            =   4920
         TabIndex        =   27
         Tag             =   "1160"
         Top             =   360
         Width           =   2055
      End
      Begin VB.ComboBox cbFile 
         Height          =   315
         Left            =   960
         Style           =   2  'Dropdown List
         TabIndex        =   26
         Top             =   360
         Width           =   1455
      End
      Begin VB.TextBox TextAddress 
         Alignment       =   1  'Right Justify
         Height          =   285
         Left            =   3720
         TabIndex        =   23
         Text            =   "TextAddress"
         Top             =   360
         Width           =   495
      End
      Begin VB.Label Label7 
         Caption         =   "Type.:."
         Height          =   255
         Left            =   360
         TabIndex        =   25
         Tag             =   "1161"
         Top             =   360
         Width           =   615
      End
      Begin VB.Label LabelNumber 
         Caption         =   "Numéro.:."
         Height          =   255
         Left            =   2880
         TabIndex        =   24
         Tag             =   "1159"
         Top             =   360
         Width           =   855
      End
   End
   Begin VB.CommandButton cmdData 
      Caption         =   "..."
      Height          =   255
      Left            =   3600
      TabIndex        =   14
      Top             =   5640
      Width           =   495
   End
   Begin VB.TextBox TextPath 
      Height          =   285
      Left            =   1440
      TabIndex        =   11
      Text            =   "TextPath"
      Top             =   5160
      Width           =   5175
   End
   Begin VB.CommandButton CmdDir 
      Caption         =   "..."
      Height          =   255
      Left            =   6840
      TabIndex        =   10
      Top             =   5160
      Width           =   495
   End
   Begin VB.TextBox TextPeriode 
      Alignment       =   1  'Right Justify
      Height          =   285
      Left            =   1440
      TabIndex        =   8
      Text            =   "TextPeriode"
      Top             =   3720
      Width           =   735
   End
   Begin VB.CommandButton CmdOK 
      Caption         =   ".Valider"
      Height          =   375
      Left            =   4440
      TabIndex        =   6
      Tag             =   "2"
      Top             =   6360
      Width           =   1335
   End
   Begin VB.CommandButton CmdClose 
      Cancel          =   -1  'True
      Caption         =   ".Fermer"
      Height          =   375
      Left            =   6000
      TabIndex        =   5
      Tag             =   "3"
      Top             =   6360
      Width           =   1335
   End
   Begin VB.CommandButton CmdMore 
      Caption         =   ".Avancé..."
      Height          =   375
      Left            =   2880
      TabIndex        =   4
      Tag             =   "99"
      Top             =   6360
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
   Begin VB.Label LabelFamily 
      Alignment       =   1  'Right Justify
      Caption         =   "Type d'équipement.:."
      Height          =   255
      Left            =   4320
      TabIndex        =   29
      Tag             =   "1304"
      Top             =   3720
      Width           =   1575
   End
   Begin VB.Image Image1 
      Height          =   555
      Left            =   120
      Picture         =   "FormDevioNapBusHistory.frx":0442
      Stretch         =   -1  'True
      Top             =   6120
      Width           =   930
   End
   Begin VB.Label Label5 
      Caption         =   "Paramétrage des données dans l'historique.:."
      Height          =   255
      Left            =   240
      TabIndex        =   13
      Tag             =   "200"
      Top             =   5640
      Width           =   3255
   End
   Begin VB.Line Line1 
      X1              =   120
      X2              =   7440
      Y1              =   6120
      Y2              =   6120
   End
   Begin VB.Label Label4 
      Caption         =   "Répertoire de stockage.:."
      Height          =   495
      Left            =   240
      TabIndex        =   12
      Tag             =   "1154"
      Top             =   5040
      Width           =   1095
   End
   Begin VB.Label Label8 
      Caption         =   " (ms)"
      Height          =   255
      Left            =   2160
      TabIndex        =   9
      Top             =   3840
      Width           =   375
   End
   Begin VB.Label Label3 
      Caption         =   "Périodicité.:."
      Height          =   255
      Left            =   240
      TabIndex        =   7
      Tag             =   "1153"
      Top             =   3720
      Width           =   1095
   End
   Begin VB.Label Label2 
      Caption         =   "Description.:."
      Height          =   255
      Left            =   240
      TabIndex        =   1
      Tag             =   "1152"
      Top             =   840
      Width           =   1095
   End
   Begin VB.Label Label1 
      Caption         =   "Mnémonique.:. "
      Height          =   255
      Left            =   240
      TabIndex        =   0
      Tag             =   "1151"
      Top             =   360
      Width           =   1095
   End
End
Attribute VB_Name = "FormDevioAxHistory"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit


Dim bOK As Boolean


Private Sub cbEquipment_Click()

    'Call LoadComboFile
    
End Sub

Private Sub cbFile_Click()
Dim szReq As String
Dim rs As Recordset

    If Me.cbFile.ListIndex <> COMBO_NO_SELECTION And Me.cbFile.ListIndex <> IDX_NAPBUS_NOTABLE Then
        szReq = SELECTFROM & TDB_TABLE_HISTORY & WHERE & _
                COL_HISTORY_ORDER & CStr(Me.cbEquipment.ListIndex) & " = " & Me.cbFile.ListIndex
        Set rs = sDBActiveX.dbActiveX.OpenRecordset(szReq)
        
        If rsCount(rs) = 1 Then
            Me.TextAddress.Enabled = CBool(rs(COL_HISTORY_NUMBER))
            Me.TextTime.Text = DbNull(rs(COL_HISTORY_TIME))
            Me.TextName.Text = DbNull(rs(COL_HISTORY_NAME))
            Me.TextValue.Text = DbNull(rs(COL_HISTORY_VALUE))
            Me.OptionByte.Value = CBool(rs(COL_HISTORY_OFFSET))
            Me.OptionField.Value = Not CBool(rs(COL_HISTORY_OFFSET))
            Me.TextTime.Enabled = False
            Me.TextName.Enabled = False
            Me.TextValue.Enabled = False
            Me.LabelOffset.Enabled = False
            
            Me.CheckAlarm.Enabled = CBool(rs(COL_HISTORY_ALARM))
            Me.CheckClass.Enabled = CBool(rs(COL_HISTORY_ALARM))
        Else
            Me.TextAddress.Enabled = True
            Me.TextTime.Enabled = True
            Me.TextName.Enabled = True
            Me.TextValue.Enabled = True
            Me.LabelOffset.Enabled = True
            Me.CheckAlarm.Enabled = False
        End If
    Else
        Me.TextAddress.Enabled = True
        Me.TextTime.Enabled = True
        Me.TextName.Enabled = True
        Me.TextValue.Enabled = True
        Me.LabelOffset.Enabled = True
        Me.CheckAlarm.Enabled = False
    End If
    
    Me.LabelNumber.Enabled = Me.TextAddress.Enabled
    Me.LabelTime.Enabled = Me.TextTime.Enabled
    Me.LabelName.Enabled = Me.TextName.Enabled
    Me.LabelValue.Enabled = Me.TextValue.Enabled
    Me.OptionByte.Enabled = Me.LabelOffset.Enabled
    Me.OptionField.Enabled = Me.LabelOffset.Enabled
    
    Me.CheckClass.Enabled = Me.CheckAlarm.Enabled
    
    If Me.CheckAlarm.Enabled = False Then
        Me.CheckAlarm.Value = Unchecked
        Me.CheckClass.Value = Unchecked
    End If
    
    If Me.TextAddress.Enabled = False Then
        Me.TextAddress.Text = ""
    End If
    
End Sub

Private Sub cmdData_Click()
    
    FormDevioDataHistory.Show vbModal
    
End Sub

Private Sub CmdDir_Click()
    
    G_szFolderChoose = App.Path
    
    FormDevioFolderChoose.Show vbModal
    
    If G_szFolderChoose <> "" Then
        Me.TextPath.Text = G_szFolderChoose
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
Dim lIndex As Long
Dim bChange As Boolean

    'verification des données
    If CheckHistory = True Then
        'renseignement struct
        
        'enregistrement a faire
        sCommonWork.bCancel = False
        'apres le 1er enregistrement, ce n'est plus un nouvel enregistrement (fenetre conserve les donnees)
        sCommonWork.bNew = False
        
        'struct de donnees
        'sHistoryWork.usIDHisto
        'sHistoryWork.usIDEq
        sHistoryWork.szNom = Me.TextMnemo.Text
        sHistoryWork.szDescription = Me.TextDescription.Text
        sHistoryWork.ulPeriode = Me.TextPeriode.Text
        sHistoryWork.usPriorite = 0
        sHistoryWork.szDirFichier = Me.TextPath.Text
        sHistoryWork.szHeureFixe = ""
        sHistoryWork.usIOType = TYPE_E
        If Me.TextAddress.Enabled = True Then
            sHistoryWork.szAdresse = Me.TextAddress.Text
        Else
            sHistoryWork.szAdresse = ARG_UNSOLICITED_ALARM
        End If
        sHistoryWork.szParameter = SaveParamHistory(Me.TextTime.Text, Me.TextName.Text, Me.TextValue.Text, Me.OptionByte.Value, Me.CheckDump.Value, Me.CheckAlarm.Value, Me.CheckClass.Value)
        
        bChange = False
        
        For lIndex = 1 To G_lDataEquipment
            If FormDevioDataHistory.lvData.ListItems(lIndex).Checked = True Then
                'selon le type de donnee de l'historique (histo, data ou alarme)
                If Mid(G_sDataHistory(lIndex).szDataAddress, 1, 1) = "-" Then
                    'supprime les addresses des blocs de l'historique lorsque l'adresse change
                    If FormDevioDataHistory.lvData.ListItems(lIndex).ListSubItems(IDX_ADH_DATA).Text <> G_sDataHistory(lIndex).szDataAddress Then
                        If FormDevioDataHistory.lvData.ListItems(lIndex).ListSubItems(IDX_ADH_BLOC).Text <> "" Then
                            FormDevioDataHistory.lvData.ListItems(lIndex).ListSubItems(IDX_ADH_BLOC).Text = ""
                            bChange = True
                        End If
                    End If
                Else
                    'en cas de changement, restaure les adresses d'origine pour les donnees de type histo
                    If FormDevioDataHistory.lvData.ListItems(lIndex).ListSubItems(IDX_ADH_DATA).Text <> G_sDataHistory(lIndex).szDataAddress Then
                        FormDevioDataHistory.lvData.ListItems(lIndex).ListSubItems(IDX_ADH_DATA).Text = G_sDataHistory(lIndex).szDataAddress
                        bChange = True
                    End If
                    If FormDevioDataHistory.lvData.ListItems(lIndex).ListSubItems(IDX_ADH_BLOC).Text <> "" Then
                        FormDevioDataHistory.lvData.ListItems(lIndex).ListSubItems(IDX_ADH_BLOC).Text = ""
                        bChange = True
                    End If
                End If
            End If
        Next lIndex
        
        If bChange = True Then
            Call MsgBox(DllLoadResString(1185) & Chr(13) & _
                        Chr(13) & DllLoadResString(1186) & _
                        Chr(13) & DllLoadResString(1187) & _
                        Chr(13) & DllLoadResString(1188), _
                        vbInformation, DllLoadResString(200))
        End If
        
        'positionne la validation
        bOK = True
        
        'ferme fenetre
        Unload Me
    End If
    
End Sub

Private Sub TextTime_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextTime, KeyAscii)
End Sub

Private Sub TextName_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextName, KeyAscii)
End Sub

Private Sub TextValue_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextValue, KeyAscii)
End Sub

Private Sub TextAddress_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextAddress, KeyAscii)
End Sub

Private Sub TextPeriode_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextPeriode, KeyAscii)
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
Dim szTime As String
Dim szName As String
Dim szValue As String
Dim bOffset As Boolean
Dim iDump As Integer
Dim iAlarmAcq As Integer
Dim iAlarmClass As Integer

    'libelles
    DllLoadResStrings Me
    
    'init
    bOK = False
    
    'tabulations: ordonancement dans le meme ordre que les lignes
    byTab = 0
    Me.TextMnemo.TabIndex = TabIndex(byTab)
    Me.TextDescription.TabIndex = TabIndex(byTab)
    Me.cbFile.TabIndex = TabIndex(byTab)
    Me.TextAddress.TabIndex = TabIndex(byTab)
    Me.CheckDump.TabIndex = TabIndex(byTab)
    Me.TextTime.TabIndex = TabIndex(byTab)
    Me.TextName.TabIndex = TabIndex(byTab)
    Me.TextValue.TabIndex = TabIndex(byTab)
    Me.TextPeriode.TabIndex = TabIndex(byTab)
    Me.CheckAlarm.TabIndex = TabIndex(byTab)
    Me.CheckClass.TabIndex = TabIndex(byTab)
    Me.TextPath.TabIndex = TabIndex(byTab)
    Me.cmdData.TabIndex = TabIndex(byTab)
    Me.CmdMore.TabIndex = TabIndex(byTab)
    Me.CmdOK.TabIndex = TabIndex(byTab)
    Me.CmdClose.TabIndex = TabIndex(byTab)
    
    'tailles maxi
    Me.TextMnemo.MaxLength = DEVIO_LEN_OBJECT_NAME
    Me.TextDescription.MaxLength = DEVIO_LEN_OBJECT_DESCRIPTION
    Me.TextTime.MaxLength = LEN_NAPBUS_PARAM_NUMBER
    Me.TextName.MaxLength = LEN_NAPBUS_PARAM_NUMBER
    Me.TextValue.MaxLength = LEN_NAPBUS_PARAM_NUMBER
    Me.TextPath.MaxLength = MAX_PATH
    Me.TextPeriode.MaxLength = DEVIO_LEN_PERIODE
    
    'chargement combo equipement, avec selection
    Call LoadParamEquipment(sCommonWork.szParametersEqpt, szFamily)
    Me.cbEquipment.ListIndex = LoadComboEquipment(Me.cbEquipment, szFamily)
    
    If Me.cbEquipment.ListIndex <> COMBO_NO_SELECTION Then
        Me.TextMnemo.Text = sHistoryWork.szNom
        Me.TextDescription.Text = sHistoryWork.szDescription
        If sHistoryWork.szAdresse = ARG_UNSOLICITED_ALARM Then
            Me.TextAddress.Enabled = False
            Me.TextAddress.Text = ""
        Else
            Me.TextAddress.Text = sHistoryWork.szAdresse
        End If
        Me.TextPath.Text = sHistoryWork.szDirFichier
        
        'initialisation des donnees
        If sCommonWork.bNew = True Then
            Me.TextPeriode.Text = INIT_NULL_VALUE
            szTime = ""
            szName = ""
            szValue = ""
            iDump = Unchecked
            bOffset = True
        Else
            Me.TextPeriode.Text = sHistoryWork.ulPeriode
            
            Call LoadParamHistory(sHistoryWork.szParameter, szTime, szName, szValue, bOffset, iDump, iAlarmAcq, iAlarmClass)
        End If
        
        Me.TextTime.Text = szTime
        Me.TextName.Text = szName
        Me.TextValue.Text = szValue
        Me.CheckDump.Value = iDump
        Me.OptionByte.Value = bOffset
        Me.OptionField.Value = Not bOffset
        Me.CheckAlarm.Value = iAlarmAcq
        Me.CheckClass.Value = iAlarmClass
        
        Me.cbFile.ListIndex = LoadComboFile(szTime, szName, szValue)
        
        'si modif interdite
        If sCommonWork.bCancel = True Then
            Me.CmdOK.Enabled = False
        End If
        
    Else
        Me.CmdOK.Enabled = False
        
        Me.TextMnemo.Text = ""
        Me.TextDescription.Text = ""
        Me.TextPeriode.Text = INIT_NULL_VALUE
        Me.cmdData.Enabled = False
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

Private Function LoadComboFile(szTime As String, szName As String, szValue As String) As Integer
Dim szReq As String
Dim rs As Recordset
Dim iCount As Integer
Dim iIndex As Integer

    Me.cbFile.Clear
    Me.cbFile.AddItem DllLoadResString(1190), IDX_NAPBUS_NOTABLE
    
    If sCommonWork.bNew = True Then
        LoadComboFile = COMBO_NO_SELECTION
    Else
        LoadComboFile = IDX_NAPBUS_NOTABLE
    End If
    
    szReq = SELECTFROM & TDB_TABLE_HISTORY & WHERE & _
            COL_HISTORY_ORDER & CStr(Me.cbEquipment.ListIndex) & " <> 0 " & _
            ORDERBY & COL_HISTORY_ORDER & CStr(Me.cbEquipment.ListIndex)
    Set rs = sDBActiveX.dbActiveX.OpenRecordset(szReq)
    iCount = rsCount(rs)
    
    If iCount > 0 Then
        For iIndex = 1 To iCount
            Me.cbFile.AddItem DllLoadResString(rs(COL_HISTORY_MNEMO)), rs(COL_HISTORY_ORDER & CStr(Me.cbEquipment.ListIndex))
            
            If DbNull(rs(COL_HISTORY_TIME)) = szTime And DbNull(rs(COL_HISTORY_NAME)) = szName And DbNull(rs(COL_HISTORY_VALUE)) = szValue _
            And CBool(rs(COL_HISTORY_NUMBER)) = Me.TextAddress.Enabled Then
                LoadComboFile = rs(COL_HISTORY_ORDER & CStr(Me.cbEquipment.ListIndex))
            End If
            
            rs.MoveNext
        Next iIndex
    End If
    
End Function

Private Sub LoadParamHistory(szParam As String, szTime As String, szName As String, szValue As String, bOffset As Boolean, iCheckDump As Integer, iAlarmAcq As Integer, iAlarmClass As Integer)
Dim iIndex As Integer
Dim szWord() As String
Dim iArg As Integer

    iArg = 0
    ReDim szWord(0)
    szWord(0) = szParam
    iArg = GetArgLineKeyword(szWord())
    
    For iIndex = 0 To iArg
        If UCase(szWord(iIndex)) = ARG_DUMP_STRUCT Then
            iCheckDump = Checked
        ElseIf UCase(szWord(iIndex)) = ARG_TIME_HI Then
            szTime = GetArgNextKeyword(szWord(), iIndex, iArg)
        ElseIf UCase(szWord(iIndex)) = ARG_NAME_HI Then
            szName = GetArgNextKeyword(szWord(), iIndex, iArg)
        ElseIf UCase(szWord(iIndex)) = ARG_VALUE_HI Then
            szValue = GetArgNextKeyword(szWord(), iIndex, iArg)
        ElseIf UCase(szWord(iIndex)) = ARG_OFFSET_HISTO Then
            bOffset = True
        ElseIf UCase(szWord(iIndex)) = ARG_ALARM_ACQ Then
            iAlarmAcq = Checked
        ElseIf UCase(szWord(iIndex)) = ARG_ALARM_CLASS Then
            iAlarmClass = Checked
        End If
    Next iIndex

End Sub

Private Function SaveParamHistory(szTime As String, szName As String, szValue As String, bOffset As Boolean, iCheckDump As Integer, iAlarmAcq As Integer, iAlarmClass As Integer) As String

    If szTime <> "" Then
        SaveParamHistory = ARG_TIME_HI & CH_SPACE & szTime
    End If
    
    If szName <> "" Then
        SaveParamHistory = SaveParamHistory & CH_SPACE & ARG_NAME_HI & CH_SPACE & szName
    End If
    
    If szValue <> "" Then
        SaveParamHistory = SaveParamHistory & CH_SPACE & ARG_VALUE_HI & CH_SPACE & szValue
    End If
    
    If bOffset = True Then
        SaveParamHistory = SaveParamHistory & CH_SPACE & ARG_OFFSET_HISTO
    End If
    
    If iCheckDump = Checked Then
        SaveParamHistory = SaveParamHistory & CH_SPACE & ARG_DUMP_STRUCT
    End If

    If iAlarmAcq = Checked Then
        SaveParamHistory = SaveParamHistory & CH_SPACE & ARG_ALARM_ACQ
    End If
    
    If iAlarmClass = Checked Then
        SaveParamHistory = SaveParamHistory & CH_SPACE & ARG_ALARM_CLASS
    End If
    
    If Me.CheckAlarm.Enabled = True Or Me.CheckClass.Enabled = True Then
        SaveParamHistory = SaveParamHistory & CH_SPACE & ARG_ALARMS
    End If
    
    SaveParamHistory = Trim(SaveParamHistory)
    
End Function

Private Function CheckHistory() As Boolean
Dim szMessage As String
Dim lIndex As Integer

    'init
    CheckHistory = True
    szMessage = ""
    
    'verifications
    If Me.TextMnemo.Text = "" Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1171)
    End If
    
    'If Me.TextPath.Text = "" Then
    '    szMessage = szMessage & Chr(13) & DllLoadResString(1172)
    'End If
    
    If Me.TextAddress.Enabled = True Then
        If CheckDecimalText(Me.TextAddress.Text) = False Then
            szMessage = szMessage & Chr(13) & DllLoadResString(1175)
        Else
            Me.TextPeriode.Text = CLng(Me.TextPeriode.Text)
        End If
    End If
    
    If Me.cbFile.ListIndex = COMBO_NO_SELECTION Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1180)
    End If
    
    If Me.TextTime.Text <> "" Then
        If CheckDecimalText(Me.TextTime.Text, True) = False Then
            szMessage = szMessage & Chr(13) & DllLoadResString(1174)
        Else
            Me.TextTime.Text = CLng(Me.TextTime.Text)
        End If
    End If
    
    'If (Me.TextName.Text = "" And Me.TextValue.Text <> "") _
    'Or (Me.TextName.Text <> "" And Me.TextValue.Text = "") Then
    '    szMessage = szMessage & Chr(13) & DllLoadResString(1176)
    'End If
    
    If Me.TextName.Text <> "" Then
        If CheckDecimalText(Me.TextName.Text, True) = False Then
            szMessage = szMessage & Chr(13) & DllLoadResString(1177)
        Else
            Me.TextName.Text = CLng(Me.TextName.Text)
        End If
    End If
    
    If Me.TextValue.Text <> "" Then
        If CheckDecimalText(Me.TextValue.Text, True) = False Then
            szMessage = szMessage & Chr(13) & DllLoadResString(1178)
        Else
            Me.TextValue.Text = CLng(Me.TextValue.Text)
        End If
    End If
    
    If CheckDecimalText(Me.TextPeriode.Text) = False Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1173)
    Else
        Me.TextPeriode.Text = CLng(Me.TextPeriode.Text)
    End If
    
    'adresses des donnees de l'historique doivent exister
    For lIndex = 1 To G_lDataEquipment
        If FormDevioDataHistory.lvData.ListItems(lIndex).Checked = True Then
            'supprime l'adresse du bloc
            'FormDevioDataHistory.lvData.ListItems(lIndex).ListSubItems(IDX_ADH_BLOC).Text = ""
            
            'l'adresse de la donnee doit exister et on s'attend a un non
            'donc different de la donnee temps reel
            'If FormDevioDataHistory.lvData.ListItems(lIndex).ListSubItems(IDX_ADH_DATA).Text = "" _
            'Or FormDevioDataHistory.lvData.ListItems(lIndex).ListSubItems(IDX_ADH_DATA).Text = G_sDataHistory(lIndex).szDataAddress Then
            If FormDevioDataHistory.lvData.ListItems(lIndex).ListSubItems(IDX_ADH_DATA).Text = "" Then
                szMessage = szMessage & Chr(13) & DllLoadResString(1179)
                '1 suffit: sortie du for
                Exit For
            End If
        End If
    Next lIndex
    
    'affichage message d'erreur + retour
    If szMessage <> "" Then
        MsgBox szMessage, vbExclamation, DllLoadResString(1170)
        CheckHistory = False
    End If
    
End Function

