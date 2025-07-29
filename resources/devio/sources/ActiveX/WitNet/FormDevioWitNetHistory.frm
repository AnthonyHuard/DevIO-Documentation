VERSION 5.00
Begin VB.Form FormDevioWitNetHistory 
   BorderStyle     =   1  'Fixed Single
   Caption         =   "FormDevioWitNetHistory"
   ClientHeight    =   5055
   ClientLeft      =   45
   ClientTop       =   435
   ClientWidth     =   7590
   Icon            =   "FormDevioWitNetHistory.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   ScaleHeight     =   5055
   ScaleWidth      =   7590
   StartUpPosition =   1  'CenterOwner
   Tag             =   "1150"
   Begin VB.Frame FrameHisto 
      Caption         =   "Type.d'historique"
      Height          =   855
      Left            =   240
      TabIndex        =   19
      Tag             =   "1158"
      Top             =   2760
      Width           =   7095
      Begin VB.TextBox TextAddress 
         Alignment       =   1  'Right Justify
         Enabled         =   0   'False
         Height          =   285
         Left            =   6000
         TabIndex        =   21
         Text            =   "TextAddress"
         Top             =   360
         Width           =   855
      End
      Begin VB.ComboBox cbHisto 
         Height          =   315
         Left            =   240
         Style           =   2  'Dropdown List
         TabIndex        =   20
         Top             =   360
         Width           =   3735
      End
      Begin VB.Label LabelAddress 
         Alignment       =   1  'Right Justify
         Caption         =   "Numéro de ressource.:."
         Enabled         =   0   'False
         Height          =   255
         Left            =   4200
         TabIndex        =   22
         Tag             =   "1155"
         Top             =   360
         Width           =   1815
      End
   End
   Begin VB.ComboBox cbEquipment 
      Enabled         =   0   'False
      Height          =   315
      Left            =   5880
      Style           =   2  'Dropdown List
      TabIndex        =   16
      Top             =   1800
      Width           =   1455
   End
   Begin VB.ComboBox cbBloc 
      Height          =   315
      Left            =   1440
      Style           =   2  'Dropdown List
      TabIndex        =   15
      Top             =   2280
      Width           =   3735
   End
   Begin VB.CommandButton cmdData 
      Caption         =   "..."
      Height          =   255
      Left            =   3480
      TabIndex        =   14
      Top             =   3840
      Width           =   495
   End
   Begin VB.TextBox TextPath 
      Height          =   285
      Left            =   1440
      TabIndex        =   11
      Text            =   "TextPath"
      Top             =   1320
      Width           =   5175
   End
   Begin VB.CommandButton CmdDir 
      Caption         =   "..."
      Height          =   255
      Left            =   6840
      TabIndex        =   10
      Top             =   1320
      Width           =   495
   End
   Begin VB.TextBox TextPeriode 
      Alignment       =   1  'Right Justify
      Height          =   285
      Left            =   1440
      TabIndex        =   8
      Text            =   "TextPeriode"
      Top             =   1800
      Width           =   735
   End
   Begin VB.CommandButton CmdOK 
      Caption         =   ".Valider"
      Height          =   375
      Left            =   4440
      TabIndex        =   6
      Tag             =   "2"
      Top             =   4560
      Width           =   1335
   End
   Begin VB.CommandButton CmdClose 
      Cancel          =   -1  'True
      Caption         =   ".Fermer"
      Height          =   375
      Left            =   6000
      TabIndex        =   5
      Tag             =   "3"
      Top             =   4560
      Width           =   1335
   End
   Begin VB.CommandButton CmdMore 
      Caption         =   ".Avancé..."
      Height          =   375
      Left            =   2880
      TabIndex        =   4
      Tag             =   "99"
      Top             =   4560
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
   Begin VB.Label Label7 
      Caption         =   "Historical block.:."
      Height          =   375
      Left            =   240
      TabIndex        =   18
      Tag             =   "1157"
      Top             =   2160
      Width           =   855
   End
   Begin VB.Label LabelFamily 
      Alignment       =   1  'Right Justify
      Caption         =   "Famille d'équipement.:."
      Height          =   255
      Left            =   4200
      TabIndex        =   17
      Tag             =   "1304"
      Top             =   1800
      Width           =   1695
   End
   Begin VB.Image Image1 
      Height          =   570
      Left            =   120
      Picture         =   "FormDevioWitNetHistory.frx":0442
      Stretch         =   -1  'True
      Top             =   4320
      Width           =   735
   End
   Begin VB.Label Label5 
      Caption         =   "Paramétrage des données dans l'historique.:."
      Height          =   255
      Left            =   240
      TabIndex        =   13
      Tag             =   "200"
      Top             =   3840
      Width           =   3255
   End
   Begin VB.Line Line1 
      X1              =   120
      X2              =   7440
      Y1              =   4320
      Y2              =   4320
   End
   Begin VB.Label Label4 
      Caption         =   "Répertoire de stockage.:."
      Height          =   495
      Left            =   240
      TabIndex        =   12
      Tag             =   "1154"
      Top             =   1200
      Width           =   1095
   End
   Begin VB.Label Label8 
      Caption         =   " (ms)"
      Height          =   255
      Left            =   2160
      TabIndex        =   9
      Top             =   1920
      Width           =   375
   End
   Begin VB.Label Label3 
      Caption         =   "Périodicité.:."
      Height          =   255
      Left            =   240
      TabIndex        =   7
      Tag             =   "1153"
      Top             =   1800
      Width           =   975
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
Attribute VB_Name = "FormDevioWitNetHistory"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit


Dim bOK As Boolean

Dim iHistoClick As Integer
Dim iBlocClick As Integer

Dim sBloc() As S_BLOC_WITNET

Dim bControlAddress As Boolean
Dim bDecimalAddress As Boolean
Dim bNegativeAddress As Boolean

Dim szAddressHisto As String


Private Sub cbBloc_Click()
Dim iIndex As Integer

    If Me.cbBloc.ListIndex = COMBO_NO_BLOC Then
        Me.FrameHisto.Enabled = True
        
    Else
        Me.FrameHisto.Enabled = False
    
        For iIndex = 0 To Me.cbHisto.ListCount - 1
            If Mid(G_sDataBlocHisto(Me.cbBloc.ListIndex).szAddress, 1, Len(sBloc(iIndex).szAddress)) = sBloc(iIndex).szAddress Then
                Me.cbHisto.ListIndex = iIndex
                
                If sBloc(iIndex).szField <> "" Then
                    Me.TextAddress.Text = Mid(G_sDataBlocHisto(Me.cbBloc.ListIndex).szAddress, Len(sBloc(iIndex).szAddress) + 1)
                Else
                    Me.TextAddress.Text = ""
                End If
                
                Exit For
            End If
        Next iIndex
    End If

End Sub

Private Sub cbHisto_Click()
Dim vMin As Variant
Dim vMax As Variant
    
    'si changement d'indice
    If Me.cbHisto.ListIndex <> iHistoClick Then
        If sBloc(Me.cbHisto.ListIndex).szField <> "" Then
            Me.LabelAddress.Caption = sBloc(Me.cbHisto.ListIndex).szField & " " & CH_2POINTS & " "
            Me.LabelAddress.Enabled = True
            Me.TextAddress.Enabled = True
            
            'si restrictions
            If sBloc(Me.cbHisto.ListIndex).szRegex <> "" Then
                'Me.TextAddress.MaxLength = Len(sBloc(Me.cbhisto.ListIndex).szRegex) - Len(CH_BRAQUET_ON) - SIZE_MIN_REGEX - Len(CH_MINUS) - Len(CH_BRAQUET_OFF)
                Call CheckRegex(sBloc(Me.cbHisto.ListIndex).szRegex, "", vMin, vMax)
                Me.TextAddress.MaxLength = Len(vMax)
                
                'le controle depend du 1er caractere
                If Mid(sBloc(Me.cbHisto.ListIndex).szRegex, 1 + Len(CH_BRAQUET_ON), SIZE_MIN_REGEX) = "0" _
                Or Mid(sBloc(Me.cbHisto.ListIndex).szRegex, 1 + Len(CH_BRAQUET_ON), SIZE_MIN_REGEX) = "1" _
                Or Mid(sBloc(Me.cbHisto.ListIndex).szRegex, 1 + Len(CH_BRAQUET_ON), SIZE_MIN_REGEX) = "2" _
                Or Mid(sBloc(Me.cbHisto.ListIndex).szRegex, 1 + Len(CH_BRAQUET_ON), SIZE_MIN_REGEX) = "3" _
                Or Mid(sBloc(Me.cbHisto.ListIndex).szRegex, 1 + Len(CH_BRAQUET_ON), SIZE_MIN_REGEX) = "4" _
                Or Mid(sBloc(Me.cbHisto.ListIndex).szRegex, 1 + Len(CH_BRAQUET_ON), SIZE_MIN_REGEX) = "5" _
                Or Mid(sBloc(Me.cbHisto.ListIndex).szRegex, 1 + Len(CH_BRAQUET_ON), SIZE_MIN_REGEX) = "6" _
                Or Mid(sBloc(Me.cbHisto.ListIndex).szRegex, 1 + Len(CH_BRAQUET_ON), SIZE_MIN_REGEX) = "7" _
                Or Mid(sBloc(Me.cbHisto.ListIndex).szRegex, 1 + Len(CH_BRAQUET_ON), SIZE_MIN_REGEX) = "9" _
                Or Mid(sBloc(Me.cbHisto.ListIndex).szRegex, 1 + Len(CH_BRAQUET_ON), SIZE_MIN_REGEX) = "9" _
                Then
                    'champ numerique (entier forcement)
                    bControlAddress = True
                    bNegativeAddress = False
                    bDecimalAddress = False
                Else
                    bControlAddress = False
                    bNegativeAddress = True
                    bDecimalAddress = True
                End If
            Else
                'on a que des tableaux de CHAR
                Me.TextAddress.MaxLength = 0
                bControlAddress = False
                bNegativeAddress = True
                bDecimalAddress = True
            End If
            
        Else
            Me.LabelAddress.Caption = DllLoadResString(1306)
            Me.LabelAddress.Enabled = False
            Me.TextAddress.Enabled = False
            
            bControlAddress = False
            bNegativeAddress = True
            bDecimalAddress = True
        End If
        
    End If
    
    'memo indice
    iHistoClick = Me.cbHisto.ListIndex

End Sub

Private Sub cmdData_Click()
Dim lIndex As Long
Dim lBloc As Long
Dim szAddress As String

    If Me.cbHisto.ListIndex <> COMBO_NO_SELECTION Then
        szAddress = sBloc(Me.cbHisto.ListIndex).szAddress & Me.TextAddress.Text
    Else
        szAddress = ""
    End If
    
    lBloc = CheckHistoryBlocExists(szAddress)
    
    If lBloc <> Me.cbBloc.ListIndex Then
        Me.cbBloc.ListIndex = lBloc
    End If
    
    'verif si changement
    If szAddressHisto <> szAddress Then
        
        'decharge la precedente fenetre
        G_bEnd = True
        Unload FormDevioDataHistory
        G_bEnd = False
        
        If lBloc = COMBO_NO_BLOC Then
            'toutes les donnees par defaut
            G_sDataHistory = G_sDataAllEquipment
            G_lDataEquipment = G_lDataAllEquipment
            
            'adresses modifiables
            G_bAddressDataBlockHistoryModify = True
            
            FormDevioDataHistory.Visible = False
        Else
            G_sDataHistory = G_sDataBlocHisto(lBloc).sDataHisto
            G_lDataEquipment = G_sDataBlocHisto(lBloc).lDataBloc
            
            'adresses non modifiables
            G_bAddressDataBlockHistoryModify = False
            
            FormDevioDataHistory.Visible = False
        End If
        
        If Me.cbHisto.ListIndex <> COMBO_NO_SELECTION Then
            szAddressHisto = sBloc(Me.cbHisto.ListIndex).szAddress & Me.TextAddress.Text
        Else
            szAddressHisto = ""
        End If
    End If
    
    FormDevioDataHistory.Show vbModal
    
    'memo des renseignements
    For lIndex = 1 To G_lDataEquipment
        G_sDataHistory(lIndex).bHistory = FormDevioDataHistory.lvData.ListItems(lIndex).Checked
    Next lIndex
    
    If lBloc = COMBO_NO_BLOC Then
        G_sDataAllEquipment = G_sDataHistory
        G_lDataAllEquipment = G_lDataEquipment
    Else
        G_sDataBlocHisto(lBloc).sDataHisto = G_sDataHistory
        G_sDataBlocHisto(lBloc).lDataBloc = G_lDataEquipment
    End If
    
    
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
Dim lBloc As Long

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
        sHistoryWork.szDescription = Me.TextDescription.Text
        sHistoryWork.szNom = Me.TextMnemo.Text
        sHistoryWork.ulPeriode = Me.TextPeriode.Text
        sHistoryWork.usPriorite = 0
        sHistoryWork.szDirFichier = Me.TextPath.Text
        sHistoryWork.szHeureFixe = ""
        sHistoryWork.usIOType = TYPE_E
        
        'adresse
        sHistoryWork.szAdresse = sBloc(Me.cbHisto.ListIndex).szAddress
        If sBloc(Me.cbHisto.ListIndex).szField <> "" Then
            sHistoryWork.szAdresse = sHistoryWork.szAdresse & Me.TextAddress.Text
        End If
        
        lBloc = CheckHistoryBlocExists(sHistoryWork.szAdresse)
        If lBloc = COMBO_NO_BLOC Then
            G_sDataHistory = G_sDataAllEquipment
            G_lDataEquipment = G_lDataAllEquipment
        Else
            G_sDataHistory = G_sDataBlocHisto(lBloc).sDataHisto
            G_lDataEquipment = G_sDataBlocHisto(lBloc).lDataBloc
        End If
        
        'les histo J ont pour parametres -ALARMS
        If sHistoryWork.szAdresse = "J" Then
            sHistoryWork.szParameter = ARG_ALARMS
        Else
            sHistoryWork.szParameter = ""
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
    If bControlAddress = True Then
        If bDecimalAddress = True Then
            KeyAscii = CheckInputChar(Me.TextAddress, KeyAscii, bNegativeAddress, 0)
        Else
            KeyAscii = CheckInputChar(Me.TextAddress, KeyAscii, bNegativeAddress, -1)
        End If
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
Dim szFamily As String

    'libelles
    DllLoadResStrings Me
    
    'init
    bOK = False
    
    iHistoClick = COMBO_NO_SELECTION
    iBlocClick = COMBO_NO_SELECTION
    
    'tabulations: ordonancement dans le meme ordre que les lignes
    Me.TextMnemo.TabIndex = LoadTabIndex(G_iTab, True)
    Me.TextDescription.TabIndex = LoadTabIndex(G_iTab)
    Me.TextPath.TabIndex = LoadTabIndex(G_iTab)
    Me.TextPeriode.TabIndex = LoadTabIndex(G_iTab)
    Me.cbEquipment.TabIndex = LoadTabIndex(G_iTab)
    Me.cbBloc.TabIndex = LoadTabIndex(G_iTab)
    Me.cbHisto.TabIndex = LoadTabIndex(G_iTab)
    Me.TextAddress.TabIndex = LoadTabIndex(G_iTab)
    Me.cmdData.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdMore.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdOK.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdClose.TabIndex = LoadTabIndex(G_iTab)
    
    'tailles maxi
    Me.TextDescription.MaxLength = DEVIO_LEN_OBJECT_DESCRIPTION
    Me.TextMnemo.MaxLength = DEVIO_LEN_OBJECT_NAME
    Me.TextPath.MaxLength = MAX_PATH
    Me.TextPeriode.MaxLength = DEVIO_LEN_PERIODE
    Me.TextAddress.MaxLength = LEN_HISTORY_ADDRESS
    
    'chargement combo equipement, avec selection
    szFamily = EquipmentParametersLoad(sCommonWork.szParametersEqpt)
    Me.cbEquipment.ListIndex = LoadComboEquipment(Me.cbEquipment, szFamily)
    
    'init de la combo des blocs histo crees
    Me.cbHisto.ListIndex = InitComboTypeHisto(Me.cbEquipment.ListIndex, sHistoryWork.szAdresse)
    Me.cbBloc.ListIndex = InitComboTypeBloc(sHistoryWork.szAdresse)
    
    'initialisation des donnees
    If sCommonWork.bNew = True Then
        Me.TextDescription.Text = ""
        Me.TextMnemo.Text = ""
        Me.TextPath.Text = ""
        Me.TextPeriode.Text = INIT_NULL_VALUE
        Me.TextAddress.Text = ""
        
        'toutes les donnees par defaut
        FormDevioDataHistory.Visible = False
        szAddressHisto = ""
    Else
        Me.TextDescription.Text = sHistoryWork.szDescription
        Me.TextMnemo.Text = sHistoryWork.szNom
        Me.TextPath.Text = sHistoryWork.szDirFichier
        Me.TextPeriode.Text = sHistoryWork.ulPeriode
        
        If Len(sHistoryWork.szAdresse) > (Len(sBloc(Me.cbHisto.ListIndex).szAddress)) Then
            Me.TextAddress.Text = Mid(sHistoryWork.szAdresse, Len(sBloc(Me.cbHisto.ListIndex).szAddress) + 1)
        Else
            Me.TextAddress.Text = ""
        End If
        
        szAddressHisto = ""
    End If
    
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

Private Function InitComboTypeHisto(iFamily As Integer, szBlocAddress As String) As Integer
Dim szReq As String
Dim rs As Recordset
Dim iCount As Integer
Dim iIndex As Integer
Dim szAddress As String
Dim szLanguageTable As String

    InitComboTypeHisto = COMBO_NO_SELECTION
    
    'si edition
    If szBlocAddress <> "" Then
        szAddress = szBlocAddress
        
        For iIndex = 1 To Len(szAddress)
            If Mid(szAddress, iIndex, 1) = CH_SEPARATOR Then
                'complement d'adresse existe
                szAddress = Mid(szBlocAddress, 1, iIndex)
                Exit For
            End If
        Next iIndex
    End If
    
    If iFamily <> COMBO_NO_SELECTION Then
        'connection a la base
        'ne sert a rien puisque la combo des familles l'a deja fait
        'sDBActiveX.bConnect = DBConnectActiveX(App.Path & CH_BACKSLASH & App.EXEName & EXT_MDB)
        
        Me.cbHisto.Clear
        
        If sDBActiveX.bConnect = True Then
            'si une langue chargee
            If G_szCurrentLanguage <> "" Then
                'table de la langue
                szLanguageTable = TDB_BLOC & CH_USCORE & G_szCurrentLanguage
                
                'si table existe
                If DbTableExist(sDBActiveX.dbActiveX, szLanguageTable) = True Then
                    'requete de jointure
                    szReq = "SELECT * FROM " & TDB_BLOC & ", " & szLanguageTable & _
                            " WHERE " & TDB_BLOC & "." & COL_BLOC_ID & " = " & szLanguageTable & "." & COL_BLOC_ID & _
                            " AND " & COL_BLOC_FAMILY & CStr(iFamily) & " = True" & _
                            " AND " & COL_BLOC_HISTO & " = True" & _
                            " ORDER BY " & COL_BLOC_ADDRESS & DESC
                    
                    'table de recup des champs
                    szLanguageTable = szLanguageTable & "."
                Else
                    'table de recup des champs par defaut
                    szLanguageTable = ""
                End If
                
            Else
                'table de recup des champs par defaut
                szLanguageTable = ""
            End If
            
            'si on est sur la table par defaut
            If szLanguageTable = "" Then
                'requete sur la table par defaut
                szReq = "SELECT * FROM " & TDB_BLOC & _
                        " WHERE " & COL_BLOC_FAMILY & iFamily & " = True" & _
                        " AND " & COL_BLOC_HISTO & " = True" & _
                        " ORDER BY " & COL_BLOC_ADDRESS & DESC
            End If
            
            Set rs = sDBActiveX.dbActiveX.OpenRecordset(szReq)
            iCount = rsCount(rs)
            
            If iCount > 0 Then
                ReDim sBloc(iCount)
                
                For iIndex = 0 To iCount - 1
                    sBloc(iIndex).iID = rs(szLanguageTable & COL_BLOC_ID)
                    sBloc(iIndex).szField = DbNull(rs(szLanguageTable & COL_BLOC_FIELD))
                    sBloc(iIndex).szAddress = rs(COL_BLOC_ADDRESS)
                    sBloc(iIndex).szDescription = rs(szLanguageTable & COL_BLOC_DESCRIPTION)
                    sBloc(iIndex).iIO = rs(COL_BLOC_IO)
                    sBloc(iIndex).szHelp = DbNull(rs(COL_BLOC_HELP))
                    sBloc(iIndex).szRegex = DbNull(rs(COL_BLOC_REGEX & Me.cbEquipment.ListIndex))
                    
                    Me.cbHisto.AddItem sBloc(iIndex).szDescription
                    
                    If sBloc(iIndex).szAddress = szAddress Then
                        'adresses correspondent: retourne l'indice de selection
                        InitComboTypeHisto = iIndex
                    End If
                    
                    rs.MoveNext
                Next iIndex
            End If
        End If
    End If

End Function

Private Function InitComboTypeBloc(szAddress As String) As Integer
Dim iIndex As Integer

    'init
    InitComboTypeBloc = COMBO_NO_BLOC
    Me.cbBloc.Clear
    
    Me.cbBloc.AddItem DllLoadResString(1010), COMBO_NO_BLOC
    
    For iIndex = 1 To G_lDataBlocHisto
        Me.cbBloc.AddItem G_sDataBlocHisto(iIndex).szMnemo
        
        If G_sDataBlocHisto(iIndex).szAddress = szAddress Then
            InitComboTypeBloc = iIndex
        End If
    Next iIndex

End Function

Private Function CheckHistoryBlocExists(szAddress As String) As Long
Dim lIndex As Long

    CheckHistoryBlocExists = COMBO_NO_BLOC
    
    For lIndex = 1 To G_lDataBlocHisto
        If G_sDataBlocHisto(lIndex).szAddress = szAddress Then
            CheckHistoryBlocExists = lIndex
            Exit For
        End If
    Next lIndex

End Function

Private Function CheckHistory() As Boolean
Dim szMessage As String
Dim lIndex As Integer
Dim vMin As Variant
Dim vMax As Variant

    'init
    CheckHistory = True
    szMessage = ""
    
    'verifications
    If Me.TextMnemo.Text = "" Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1161)
    End If
    
    'If Me.TextPath.Text = "" Then
    '    szMessage = szMessage & Chr(13) & DllLoadResString(1162)
    'End If
    
    If CheckDecimalText(Me.TextPeriode.Text) = False Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1163)
    Else
        Me.TextPeriode.Text = CLng(Me.TextPeriode.Text)
    End If
    
    If Me.cbHisto.ListIndex = COMBO_NO_SELECTION Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1165)
    Else
        If sBloc(Me.cbHisto.ListIndex).szField <> "" Then
            'If Me.TextAddress.Text = "" Then
            If (bControlAddress = True And CheckDecimalText(Me.TextAddress.Text) = False) _
            Or (bControlAddress = False And Me.TextAddress.Text = "") Then
                szMessage = szMessage & Chr(13) & DllLoadResString(1166) & sBloc(Me.cbHisto.ListIndex).szField
            Else
                If bControlAddress = True Then
                    Me.TextAddress.Text = CDbl(Me.TextAddress.Text)
                End If
                
                If sBloc(Me.cbHisto.ListIndex).szRegex <> "" Then
                    If (CheckRegex(sBloc(Me.cbHisto.ListIndex).szRegex, Me.TextAddress.Text, vMin, vMax)) = False Then
                        szMessage = szMessage & Chr(13) & DllLoadResString(1167) & sBloc(Me.cbHisto.ListIndex).szField & DllLoadResString(1168) & sBloc(Me.cbHisto.ListIndex).szRegex
                    End If
                End If
            End If
        Else
            If Me.TextAddress.Text <> "" And sBloc(Me.cbHisto.ListIndex).szRegex <> "" Then
                If (CheckRegex(sBloc(Me.cbHisto.ListIndex).szRegex, Me.TextAddress.Text, vMin, vMax)) = False Then
                    szMessage = szMessage & Chr(13) & DllLoadResString(1167) & sBloc(Me.cbHisto.ListIndex).szField & DllLoadResString(1168) & sBloc(Me.cbHisto.ListIndex).szRegex
                End If
            End If
        End If
    
    End If
    
    'adresses des donnees de l'historique doivent exister
    'For lIndex = 1 To G_lDataEquipment
    '    If FormDevioDataHistory.lvData.ListItems(lIndex).ListSubItems(IDX_ADH_DATA).Text = "" _
    '    And FormDevioDataHistory.lvData.ListItems(lIndex).Checked = True Then
    '        szMessage = szMessage & Chr(13) & DllLoadResString(204)
    '        '1 suffit: sortie du for
    '        Exit For
    '    End If
    'Next lIndex
    
    'affichage message d'erreur + retour
    If szMessage <> "" Then
        MsgBox szMessage, vbExclamation, DllLoadResString(1160)
        CheckHistory = False
    End If
    
End Function

