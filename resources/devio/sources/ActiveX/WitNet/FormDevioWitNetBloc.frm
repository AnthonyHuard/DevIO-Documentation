VERSION 5.00
Begin VB.Form FormDevioWitNetBloc 
   BorderStyle     =   1  'Fixed Single
   Caption         =   "FormDevioWitNetBloc"
   ClientHeight    =   4335
   ClientLeft      =   45
   ClientTop       =   435
   ClientWidth     =   7455
   Icon            =   "FormDevioWitNetBloc.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   ScaleHeight     =   4335
   ScaleWidth      =   7455
   StartUpPosition =   1  'CenterOwner
   Tag             =   "1300"
   Begin VB.Frame FrameIO 
      Height          =   1575
      Left            =   5520
      TabIndex        =   20
      Top             =   1800
      Visible         =   0   'False
      Width           =   1695
      Begin VB.OptionButton OptionI 
         Caption         =   "OptionI"
         Height          =   255
         Left            =   240
         TabIndex        =   23
         Tag             =   "90"
         Top             =   360
         Width           =   1335
      End
      Begin VB.OptionButton OptionO 
         Caption         =   "OptionO"
         Height          =   255
         Left            =   240
         TabIndex        =   22
         Tag             =   "91"
         Top             =   720
         Width           =   1335
      End
      Begin VB.OptionButton OptionIO 
         Caption         =   "OptionIO"
         Height          =   255
         Left            =   240
         TabIndex        =   21
         Tag             =   "92"
         Top             =   1080
         Width           =   1335
      End
   End
   Begin VB.ComboBox cbEquipment 
      Enabled         =   0   'False
      Height          =   315
      Left            =   5760
      Style           =   2  'Dropdown List
      TabIndex        =   17
      Top             =   1320
      Width           =   1455
   End
   Begin VB.Frame FrameRequest 
      Caption         =   ".Requête."
      Height          =   1575
      Left            =   240
      TabIndex        =   12
      Tag             =   "1307"
      Top             =   1800
      Width           =   6975
      Begin VB.CheckBox CheckWrite 
         Caption         =   "Ecriture.unitaire"
         Enabled         =   0   'False
         Height          =   255
         Left            =   240
         TabIndex        =   24
         Tag             =   "1313"
         Top             =   1200
         Visible         =   0   'False
         Width           =   1455
      End
      Begin VB.CommandButton CmdHelp 
         Caption         =   "?"
         Enabled         =   0   'False
         Height          =   255
         Left            =   4440
         TabIndex        =   19
         Top             =   840
         Width           =   495
      End
      Begin VB.TextBox TextAddress 
         Enabled         =   0   'False
         Height          =   285
         Left            =   3360
         TabIndex        =   15
         Text            =   "TextAddress"
         Top             =   840
         Width           =   855
      End
      Begin VB.ComboBox cbAddress 
         Height          =   315
         Left            =   1080
         Style           =   2  'Dropdown List
         TabIndex        =   13
         Top             =   360
         Width           =   3855
      End
      Begin VB.Label LabelAddress 
         Alignment       =   1  'Right Justify
         Caption         =   "Type de variables (/N° carte).:."
         Enabled         =   0   'False
         Height          =   255
         Left            =   240
         TabIndex        =   16
         Tag             =   "1306"
         Top             =   840
         Width           =   3135
      End
      Begin VB.Label LabelType 
         Caption         =   "Type.:."
         Height          =   255
         Left            =   240
         TabIndex        =   14
         Tag             =   "1305"
         Top             =   360
         Width           =   615
      End
   End
   Begin VB.ComboBox cbTypeIO 
      Height          =   315
      Left            =   5880
      Style           =   2  'Dropdown List
      TabIndex        =   10
      Top             =   360
      Width           =   1335
   End
   Begin VB.TextBox TextPeriode 
      Alignment       =   1  'Right Justify
      Height          =   285
      Left            =   1320
      TabIndex        =   8
      Text            =   "TextPeriode"
      Top             =   1320
      Width           =   735
   End
   Begin VB.CommandButton CmdOK 
      Caption         =   ".Valider"
      Height          =   375
      Left            =   4320
      TabIndex        =   6
      Tag             =   "2"
      Top             =   3840
      Width           =   1335
   End
   Begin VB.CommandButton CmdClose 
      Cancel          =   -1  'True
      Caption         =   ".Fermer"
      Height          =   375
      Left            =   5880
      TabIndex        =   5
      Tag             =   "3"
      Top             =   3840
      Width           =   1335
   End
   Begin VB.CommandButton CmdMore 
      Caption         =   ".Avancé..."
      Height          =   375
      Left            =   2760
      TabIndex        =   4
      Tag             =   "99"
      Top             =   3840
      Width           =   1335
   End
   Begin VB.TextBox TextMnemo 
      Height          =   285
      Left            =   1320
      TabIndex        =   3
      Tag             =   "1301"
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
   Begin VB.Label LabelFamily 
      Alignment       =   1  'Right Justify
      Caption         =   "Famille d'équipement.:."
      Height          =   255
      Left            =   4080
      TabIndex        =   18
      Tag             =   "1304"
      Top             =   1320
      Width           =   1695
   End
   Begin VB.Image Image1 
      Height          =   570
      Left            =   120
      Picture         =   "FormDevioWitNetBloc.frx":030A
      Stretch         =   -1  'True
      Top             =   3600
      Width           =   735
   End
   Begin VB.Line Line1 
      X1              =   120
      X2              =   7320
      Y1              =   3600
      Y2              =   3600
   End
   Begin VB.Label LabelTypeIO 
      Caption         =   "Type E/S.:."
      Height          =   255
      Left            =   5040
      TabIndex        =   11
      Tag             =   "1302"
      Top             =   360
      Width           =   855
   End
   Begin VB.Label Label8 
      AutoSize        =   -1  'True
      Caption         =   " (ms)"
      Height          =   195
      Left            =   2040
      TabIndex        =   9
      Top             =   1440
      Width           =   330
   End
   Begin VB.Label Label3 
      Caption         =   "Périodicité.:."
      Height          =   255
      Left            =   240
      TabIndex        =   7
      Tag             =   "1303"
      Top             =   1320
      Width           =   975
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
      Tag             =   "1301"
      Top             =   360
      Width           =   1095
   End
End
Attribute VB_Name = "FormDevioWitNetBloc"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit


Dim bOK As Boolean

Dim iRequestClick As Integer

Dim sBloc() As S_BLOC_WITNET

Dim bControlAddress As Boolean
Dim bDecimalAddress As Boolean
Dim bNegativeAddress As Boolean

Dim szMnemo As String

Private Sub cbAddress_Click()
Dim vMin As Variant
Dim vMax As Variant
Dim szReq As String
Dim rs As Recordset

    'If sCommonWork.bNew = True Then
        'si changement d'indice
        If Me.cbAddress.ListIndex <> iRequestClick Then
            'remplissage mnemo
            If Me.TextMnemo.Text = "" Then
                'mnemo non renseigne
                Me.TextMnemo.Text = sBloc(Me.cbAddress.ListIndex).szAddress
                szMnemo = Me.TextMnemo.Text
            Else
                If iRequestClick <> COMBO_NO_SELECTION Then
                    If Me.TextMnemo.Text = sBloc(iRequestClick).szAddress Then
                        'mnemo automatiquement renseigne
                        Me.TextMnemo.Text = sBloc(Me.cbAddress.ListIndex).szAddress
                        szMnemo = Me.TextMnemo.Text
                    End If
                End If
            End If
            
            If Right(Me.TextMnemo.Text, 1) = CH_SEPARATOR Then
                Me.TextMnemo.Text = Left(Me.TextMnemo.Text, Len(Me.TextMnemo.Text) - 1) & CH_USCORE
                szMnemo = Me.TextMnemo.Text
            End If
            
            'pb du bloc E
            If Me.TextMnemo.Text = "E" Then
                Me.TextMnemo.Text = "EE"
            End If
            
            'remplissage description
            If Me.TextDescription.Text = "" Then
                'mnemo non renseigne
                Me.TextDescription.Text = sBloc(Me.cbAddress.ListIndex).szDescription
            Else
                If iRequestClick <> COMBO_NO_SELECTION Then
                    If Me.TextDescription.Text = sBloc(iRequestClick).szDescription Then
                        'mnemo automatiquement renseigne
                        Me.TextDescription.Text = sBloc(Me.cbAddress.ListIndex).szDescription
                    End If
                End If
            End If
            
            If sBloc(Me.cbAddress.ListIndex).szField <> "" Then
                Me.LabelAddress.Caption = sBloc(Me.cbAddress.ListIndex).szField & " " & CH_2POINTS & " "
                Me.LabelAddress.Enabled = True
                Me.TextAddress.Enabled = True
                If sBloc(Me.cbAddress.ListIndex).szHelp <> "" Then
                    Me.CmdHelp.Enabled = True
                Else
                    Me.CmdHelp.Enabled = False
                End If
                
                'si restrictions
                If sBloc(Me.cbAddress.ListIndex).szRegex <> "" Then
                    'Me.TextAddress.MaxLength = Len(sBloc(Me.cbAddress.ListIndex).szRegex) - Len(CH_BRAQUET_ON) - SIZE_MIN_REGEX - Len(CH_MINUS) - Len(CH_BRAQUET_OFF)
                    Call CheckRegex(sBloc(Me.cbAddress.ListIndex).szRegex, "", vMin, vMax)
                    Me.TextAddress.MaxLength = Len(vMax)
                    
                    'le controle depend du 1er caractere
                    If Mid(sBloc(Me.cbAddress.ListIndex).szRegex, 1 + Len(CH_BRAQUET_ON), SIZE_MIN_REGEX) = "0" _
                    Or Mid(sBloc(Me.cbAddress.ListIndex).szRegex, 1 + Len(CH_BRAQUET_ON), SIZE_MIN_REGEX) = "1" _
                    Or Mid(sBloc(Me.cbAddress.ListIndex).szRegex, 1 + Len(CH_BRAQUET_ON), SIZE_MIN_REGEX) = "2" _
                    Or Mid(sBloc(Me.cbAddress.ListIndex).szRegex, 1 + Len(CH_BRAQUET_ON), SIZE_MIN_REGEX) = "3" _
                    Or Mid(sBloc(Me.cbAddress.ListIndex).szRegex, 1 + Len(CH_BRAQUET_ON), SIZE_MIN_REGEX) = "4" _
                    Or Mid(sBloc(Me.cbAddress.ListIndex).szRegex, 1 + Len(CH_BRAQUET_ON), SIZE_MIN_REGEX) = "5" _
                    Or Mid(sBloc(Me.cbAddress.ListIndex).szRegex, 1 + Len(CH_BRAQUET_ON), SIZE_MIN_REGEX) = "6" _
                    Or Mid(sBloc(Me.cbAddress.ListIndex).szRegex, 1 + Len(CH_BRAQUET_ON), SIZE_MIN_REGEX) = "7" _
                    Or Mid(sBloc(Me.cbAddress.ListIndex).szRegex, 1 + Len(CH_BRAQUET_ON), SIZE_MIN_REGEX) = "9" _
                    Or Mid(sBloc(Me.cbAddress.ListIndex).szRegex, 1 + Len(CH_BRAQUET_ON), SIZE_MIN_REGEX) = "9" _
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
                Me.CmdHelp.Enabled = False
                
                bControlAddress = False
                bNegativeAddress = True
                bDecimalAddress = True
            End If
            
            'type IO possibles
            If sCommonWork.bNew = True Then
                Select Case sBloc(Me.cbAddress.ListIndex).iIO
                    Case TYPE_ES
                        'options dispo
                        Me.OptionI.Enabled = False
                        Me.OptionO.Enabled = False
                        Me.OptionIO.Enabled = True
                        
                        'coche
                        Me.OptionIO.Value = True
                        
                    Case TYPE_E
                        'options dispo
                        Me.OptionI.Enabled = True
                        Me.OptionO.Enabled = False
                        Me.OptionIO.Enabled = False
                        
                        'coche
                        Me.OptionI.Value = True
                        
                    Case TYPE_S
                        'options dispo
                        Me.OptionI.Enabled = False
                        Me.OptionO.Enabled = True
                        Me.OptionIO.Enabled = False
                        
                        'coche
                        Me.OptionO.Value = True
                        
                    Case TYPE_ALL
                        'options dispo
                        Me.OptionI.Enabled = True
                        Me.OptionO.Enabled = True
                        Me.OptionIO.Enabled = True
                        
                        'coche
                        'aucune
                        
                    Case WIT_TYPE_E_OU_ES
                        'options dispo
                        Me.OptionI.Enabled = True
                        Me.OptionO.Enabled = False
                        Me.OptionIO.Enabled = True
                        
                        'decoche
                        Me.OptionO.Value = False
                        If Me.cbTypeIO.ListIndex = TYPE_S Then
                            Me.cbTypeIO.ListIndex = COMBO_NO_SELECTION
                        End If
                        
                    Case WIT_TYPE_S_OU_ES
                        'options dispo
                        Me.OptionI.Enabled = False
                        Me.OptionO.Enabled = True
                        Me.OptionIO.Enabled = True
                        
                        'decoche
                        Me.OptionI.Value = False
                        If Me.cbTypeIO.ListIndex = TYPE_E Then
                            Me.cbTypeIO.ListIndex = COMBO_NO_SELECTION
                        End If
                        
                    Case Else
                        'options dispo
                        'E/S par defaut
                        Me.OptionI.Enabled = False
                        Me.OptionO.Enabled = False
                        Me.OptionIO.Enabled = True
                        
                        'coche
                        Me.OptionIO.Value = True
                        
                End Select
                
            End If
            
            szReq = SELECTFROM & TDB_BLOC & WHERE & COL_BLOC_ID & " = " & sBloc(Me.cbAddress.ListIndex).iID
            Set rs = sDBActiveX.dbActiveX.OpenRecordset(szReq)
            
            If rsCount(rs) = 1 Then
                Me.CheckWrite.Visible = rs(COL_BLOC_SINGLEWRITE)
            Else
                Me.CheckWrite.Visible = False
            End If
            
        End If
    'End If
    
    'champ supplementaire
    'If sBloc(Me.cbAddress.ListIndex).szField <> "" Then
    '    Me.LabelAddress.Caption = sBloc(Me.cbAddress.ListIndex).szField & " " & CH_2POINTS & " "
    '    Me.LabelAddress.Enabled = True
    '    Me.TextAddress.Enabled = True
    '    Me.CmdHelp.Enabled = True
    'Else
    '    Me.LabelAddress.Caption = DllLoadResString(1306)
    '    Me.LabelAddress.Enabled = False
    '    Me.TextAddress.Enabled = False
    '    Me.CmdHelp.Enabled = False
    'End If
    
    'memo indice
    iRequestClick = Me.cbAddress.ListIndex
    
End Sub

Private Sub cbTypeIO_Click()

    If Me.cbTypeIO.ListIndex = DEVIO_INPUT Then
        Me.CheckWrite.Enabled = False
        Me.CheckWrite.Value = Unchecked
    Else
        Me.CheckWrite.Enabled = True
    End If

End Sub

Private Sub Check1_Click()

End Sub

Private Sub CmdClose_Click()
    
    'ferme fenetre
    Unload Me
    
End Sub

Private Sub CmdHelp_Click()
Dim szMessage As String
Dim iMessage As Integer
Dim iIndex As Integer

    szMessage = ""
    iMessage = 0
    
    'contient la resspource indiquant le nombre de ressources consecutives forment le message
    If sBloc(Me.cbAddress.ListIndex).szHelp <> "" Then
        szMessage = DllLoadResString(CLng(sBloc(Me.cbAddress.ListIndex).szHelp))
        
        If szMessage <> "" Then
            On Error GoTo HelpError
            iMessage = CInt(szMessage)
            On Error GoTo 0
            
            szMessage = ""
            
            For iIndex = 1 To iMessage
                If DllLoadResString(CLng(sBloc(Me.cbAddress.ListIndex).szHelp) + iIndex) <> "CRLF" Then
                    szMessage = szMessage & Chr(13) & DllLoadResString(CLng(sBloc(Me.cbAddress.ListIndex).szHelp) + iIndex)
                Else
                    szMessage = szMessage & Chr(13)
                End If
            Next iIndex
            
        Else
            szMessage = ""
        End If
    End If
    
HelpError:
    If szMessage <> "" And iMessage <> 0 Then
        MsgBox szMessage & Chr(13), vbQuestion, sBloc(Me.cbAddress.ListIndex).szField
        
    Else
        MsgBox DllLoadResString(1310), vbExclamation, sBloc(Me.cbAddress.ListIndex).szField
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
    If CheckBloc = True Then
        'renseignement struct
        
        'enregistrement a faire
        sCommonWork.bCancel = False
        'apres le 1er enregistrement, ce n'est plus un nouvel enregistrement (fenetre conserve les donnees)
        sCommonWork.bNew = False
        
        'struct de donnees
        'sBlocWork.usIDBloc
        'sBlocWork.usIDEq
        sBlocWork.szNom = Me.TextMnemo.Text
        sBlocWork.szDescription = Me.TextDescription.Text
        sBlocWork.ulPeriode = CLng(Me.TextPeriode.Text)
        sBlocWork.usIOType = Me.cbTypeIO.ListIndex
        
        'sBlocWork.szParameter = ""
        'Bien verifier qu'il est visible et accessible
        If Me.CheckWrite.Visible = True And Me.CheckWrite.Enabled = True And Me.CheckWrite.Value = Checked Then
            sBlocWork.szParameter = SINGLE_WRITE_PARAMETER
        Else
            sBlocWork.szParameter = ""
        End If
        
        'adresse
        sBlocWork.szAdresse = sBloc(Me.cbAddress.ListIndex).szAddress
        If sBloc(Me.cbAddress.ListIndex).szField <> "" Then
            'sBlocWork.szAdresse = sBlocWork.szAdresse & CH_SEPARATOR & Me.TextAddress.Text
            sBlocWork.szAdresse = sBlocWork.szAdresse & Me.TextAddress.Text
        End If
      
        'positionne la validation
        bOK = True
        
        'ferme fenetre
        Unload Me
    End If
    
End Sub

Private Sub OptionI_Click()
    If Me.OptionI.Value = True Then
        Me.cbTypeIO.ListIndex = TYPE_E
        Me.CheckWrite.Enabled = False
    End If
End Sub

Private Sub OptionO_Click()
    If Me.OptionO.Value = True Then
        Me.cbTypeIO.ListIndex = TYPE_S
        Me.CheckWrite.Enabled = True
    End If
End Sub

Private Sub OptionIO_Click()
    If Me.OptionIO.Value = True Then
        Me.cbTypeIO.ListIndex = TYPE_ES
        Me.CheckWrite.Enabled = True
    End If
End Sub

Private Sub TextAddress_Change()
    
    'si creation
    If sBlocWork.usIDBloc = 0 Then
        If szMnemo <> "" Then
            Me.TextMnemo.Text = szMnemo & Me.TextAddress.Text
        End If
    End If
    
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
Dim szFamily As String

    'libelles
    DllLoadResStrings Me
    
    'init
    bOK = False
    szMnemo = ""
    
    iRequestClick = COMBO_NO_SELECTION
    
    bControlAddress = False
    bNegativeAddress = True
    bDecimalAddress = True
    
    'tabulations: ordonancement dans le meme ordre que les lignes
    Me.TextMnemo.TabIndex = LoadTabIndex(G_iTab, True)
    Me.cbTypeIO.TabIndex = LoadTabIndex(G_iTab)
    Me.TextDescription.TabIndex = LoadTabIndex(G_iTab)
    Me.TextPeriode.TabIndex = LoadTabIndex(G_iTab)
    Me.cbAddress.TabIndex = LoadTabIndex(G_iTab)
    Me.TextAddress.TabIndex = LoadTabIndex(G_iTab)
    Me.CheckWrite.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdMore.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdOK.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdClose.TabIndex = LoadTabIndex(G_iTab)
    
    'tailles maxi
    Me.TextDescription.MaxLength = DEVIO_LEN_OBJECT_DESCRIPTION
    Me.TextMnemo.MaxLength = DEVIO_LEN_OBJECT_NAME
    Me.TextPeriode.MaxLength = DEVIO_LEN_PERIODE
    Me.TextAddress.MaxLength = LEN_BLOC_ADDRESS
    
    'type IO
    LoadComboIO Me.cbTypeIO
    
    'chargement combo equipement, avec selection
    szFamily = EquipmentParametersLoad(sCommonWork.szParametersEqpt)
    Me.cbEquipment.ListIndex = LoadComboEquipment(Me.cbEquipment, szFamily)
    
    'initialisation des donnees
    If sCommonWork.bNew = True Then
        Me.OptionI.Enabled = True
        Me.OptionO.Enabled = True
        Me.OptionIO.Enabled = True
        
        Me.TextDescription.Text = ""
        Me.TextMnemo.Text = ""
        Me.cbTypeIO.ListIndex = COMBO_NO_SELECTION
        Me.TextPeriode.Text = INIT_NULL_VALUE
        
        'chargement liste des blocs
        Me.cbAddress.ListIndex = InitCbBlocs(Me.cbEquipment.ListIndex, "")
        Me.TextAddress.Text = ""
    
        'invisibilite de la combo des type IO
        Me.LabelTypeIO.Visible = False
        Me.cbTypeIO.Visible = False
        Me.FrameIO.Visible = True
    Else
        'Me.TextDescription.Text = sBlocWork.szDescription
        'Me.TextMnemo.Text = sBlocWork.szNom
        Me.TextPeriode.Text = sBlocWork.ulPeriode
        
        'chargement liste des blocs
        Me.cbAddress.ListIndex = InitCbBlocs(Me.cbEquipment.ListIndex, sBlocWork.szAdresse)
        If Me.cbAddress.ListIndex <> COMBO_NO_SELECTION Then
            If Len(sBlocWork.szAdresse) > (Len(sBloc(Me.cbAddress.ListIndex).szAddress)) Then
                Me.TextAddress.Text = Mid(sBlocWork.szAdresse, Len(sBloc(Me.cbAddress.ListIndex).szAddress) + 1)
            Else
                Me.TextAddress.Text = ""
            End If
        Else
            Me.TextAddress.Text = sBlocWork.szAdresse
        End If
        
        Me.TextDescription.Text = sBlocWork.szDescription
        Me.TextMnemo.Text = sBlocWork.szNom
        
        If sBlocWork.szParameter = SINGLE_WRITE_PARAMETER Then
            Me.CheckWrite.Value = Checked
        End If
          
       'impossible de changer le type
        Me.LabelTypeIO.Enabled = False
        Me.cbTypeIO.Enabled = False
        Me.cbTypeIO.ListIndex = sBlocWork.usIOType
        
        'ne plus changer le type de requête
        Me.LabelType.Enabled = False
        'Me.LabelAddress.Enabled = False
        Me.cbAddress.Enabled = False
        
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

Private Function InitCbBlocs(iFamily As Integer, szBlocAddress As String) As Integer
Dim szReq As String
Dim rs As Recordset
Dim iCount As Integer
Dim iIndex As Integer
Dim szAddress As String
Dim szLanguageTable As String

    InitCbBlocs = COMBO_NO_SELECTION
    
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
        
        Me.cbAddress.Clear
        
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
                        " ORDER BY " & COL_BLOC_ADDRESS & DESC
            End If
            
            Set rs = sDBActiveX.dbActiveX.OpenRecordset(szReq)
            iCount = rsCount(rs)
            
            If iCount > 0 Then
                ReDim sBloc(iCount)
                
                For iIndex = 0 To iCount - 1
                    sBloc(iIndex).iID = rs(szLanguageTable & COL_BLOC_ID)
                    sBloc(iIndex).szAddress = rs(COL_BLOC_ADDRESS)
                    sBloc(iIndex).szField = DbNull(rs(szLanguageTable & COL_BLOC_FIELD))
                    sBloc(iIndex).szDescription = rs(szLanguageTable & COL_BLOC_DESCRIPTION)
                    sBloc(iIndex).iIO = rs(COL_BLOC_IO)
                    sBloc(iIndex).szHelp = DbNull(rs(COL_BLOC_HELP))
                    sBloc(iIndex).szRegex = DbNull(rs(COL_BLOC_REGEX & Me.cbEquipment.ListIndex))
                    
                    Me.cbAddress.AddItem sBloc(iIndex).szDescription
                    
                    If sBloc(iIndex).szAddress = szAddress Then
                        'adresses correspondent: retourne l'indice de selection
                        InitCbBlocs = iIndex
                    End If
                    
                    rs.MoveNext
                Next iIndex
            End If
        End If
    End If

    'memo indice de selection
    'iRequestClick = InitCbBlocs
    
End Function

Private Function CheckBloc() As Boolean
Dim szMessage As String
Dim vMin As Variant
Dim vMax As Variant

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
    
    If Me.cbAddress.ListIndex = COMBO_NO_SELECTION Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1324)
    Else
        'champ complementaire
        'If sBloc(Me.cbAddress.ListIndex).szField <> "" And Me.TextAddress.Text = "" Then
        '    szMessage = szMessage & Chr(13) & CH_MINUS & " " & sBloc(Me.cbAddress.ListIndex).szField & DllLoadResString(1319)
        'End If
        
        If sBloc(Me.cbAddress.ListIndex).szField <> "" Then
            'If Me.TextAddress.Text = "" Then
            If (bControlAddress = True And CheckDecimalText(Me.TextAddress.Text) = False) _
            Or (bControlAddress = False And Me.TextAddress.Text = "") Then
                szMessage = szMessage & Chr(13) & DllLoadResString(1327) & sBloc(Me.cbAddress.ListIndex).szField
            Else
                If bControlAddress = True Then
                    Me.TextAddress.Text = CDbl(Me.TextAddress.Text)
                End If
                
                If sBloc(Me.cbAddress.ListIndex).szRegex <> "" Then
                    If (CheckRegex(sBloc(Me.cbAddress.ListIndex).szRegex, Me.TextAddress.Text, vMin, vMax)) = False Then
                        szMessage = szMessage & Chr(13) & DllLoadResString(1328) & sBloc(Me.cbAddress.ListIndex).szField & DllLoadResString(1329) & sBloc(Me.cbAddress.ListIndex).szRegex
                    End If
                End If
            End If
        Else
            If Me.TextAddress.Text <> "" And sBloc(Me.cbAddress.ListIndex).szRegex <> "" Then
                If (CheckRegex(sBloc(Me.cbAddress.ListIndex).szRegex, Me.TextAddress.Text, vMin, vMax)) = False Then
                    szMessage = szMessage & Chr(13) & DllLoadResString(1328) & sBloc(Me.cbAddress.ListIndex).szField & DllLoadResString(1329) & sBloc(Me.cbAddress.ListIndex).szRegex
                End If
            End If
        End If
        
        'compatibilité IO
        'If (sBloc(Me.cbAddress.ListIndex).usIO = TYPE_E And (Me.cbTypeIO.ListIndex = TYPE_E Or Me.cbTypeIO.ListIndex = TYPE_ES)) _
        'Or (sBloc(Me.cbAddress.ListIndex).usIO = TYPE_S And (Me.cbTypeIO.ListIndex = TYPE_S Or Me.cbTypeIO.ListIndex = TYPE_ES)) _
        'Or (sBloc(Me.cbAddress.ListIndex).usIO = TYPE_ES) _
        'If (sBloc(Me.cbAddress.ListIndex).iIO = TYPE_E And Me.cbTypeIO.ListIndex = TYPE_E) _
        'Or (sBloc(Me.cbAddress.ListIndex).iIO = TYPE_S And Me.cbTypeIO.ListIndex = TYPE_S) _
        'Or (sBloc(Me.cbAddress.ListIndex).iIO = TYPE_ES) _
        'then
        'If (Me.cbTypeIO.ListIndex = TYPE_E And (sBloc(Me.cbAddress.ListIndex).iIO = TYPE_E Or sBloc(Me.cbAddress.ListIndex).iIO = TYPE_ALL)) _
        'Or (Me.cbTypeIO.ListIndex = TYPE_S And (sBloc(Me.cbAddress.ListIndex).iIO = TYPE_S Or sBloc(Me.cbAddress.ListIndex).iIO = TYPE_ALL)) _
        'Or (Me.cbTypeIO.ListIndex = TYPE_ES And (sBloc(Me.cbAddress.ListIndex).iIO = TYPE_ES Or sBloc(Me.cbAddress.ListIndex).iIO = TYPE_ALL)) _
        'Then
        If sBloc(Me.cbAddress.ListIndex).iIO = TYPE_E And Me.cbTypeIO.ListIndex = TYPE_E _
        Or sBloc(Me.cbAddress.ListIndex).iIO = TYPE_S And Me.cbTypeIO.ListIndex = TYPE_S _
        Or sBloc(Me.cbAddress.ListIndex).iIO = TYPE_ES And Me.cbTypeIO.ListIndex = TYPE_ES _
        Or sBloc(Me.cbAddress.ListIndex).iIO = TYPE_ALL _
        Or sBloc(Me.cbAddress.ListIndex).iIO = WIT_TYPE_E_OU_ES And (Me.cbTypeIO.ListIndex = TYPE_E Or Me.cbTypeIO.ListIndex = TYPE_ES) _
        Or sBloc(Me.cbAddress.ListIndex).iIO = WIT_TYPE_S_OU_ES And (Me.cbTypeIO.ListIndex = TYPE_S Or Me.cbTypeIO.ListIndex = TYPE_ES) _
        Then
            'ok
        Else
            szMessage = szMessage & Chr(13) & DllLoadResString(1326)
        End If
    End If
    
    'affichage message d'erreur + retour
    If szMessage <> "" Then
        MsgBox szMessage, vbExclamation, DllLoadResString(1320)
        CheckBloc = False
    End If
    
End Function

