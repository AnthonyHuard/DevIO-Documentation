VERSION 5.00
Begin VB.Form FormDevioWitNetData 
   BorderStyle     =   1  'Fixed Single
   Caption         =   "FormDevioWitNetData"
   ClientHeight    =   6015
   ClientLeft      =   45
   ClientTop       =   435
   ClientWidth     =   7575
   Icon            =   "FormDevioWitNetData.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   ScaleHeight     =   6015
   ScaleWidth      =   7575
   StartUpPosition =   1  'CenterOwner
   Tag             =   "1000"
   Begin VB.Frame FrameEquation 
      Caption         =   "FrameEquation"
      Height          =   1335
      Left            =   240
      TabIndex        =   26
      Tag             =   "1014"
      Top             =   3720
      Width           =   7095
      Begin VB.CommandButton cmdData 
         Caption         =   "Donnée."
         Height          =   255
         Index           =   1
         Left            =   6120
         TabIndex        =   31
         Tag             =   "1017"
         Top             =   600
         Visible         =   0   'False
         Width           =   735
      End
      Begin VB.TextBox TextEquation 
         BackColor       =   &H00FFFFFF&
         Enabled         =   0   'False
         Height          =   285
         Index           =   2
         Left            =   1200
         TabIndex        =   30
         Text            =   "TextEquation"
         Top             =   840
         Width           =   4455
      End
      Begin VB.TextBox TextEquation 
         BackColor       =   &H00FFFFFF&
         Enabled         =   0   'False
         Height          =   285
         Index           =   1
         Left            =   1200
         TabIndex        =   29
         Text            =   "TextEquation"
         Top             =   360
         Width           =   4455
      End
      Begin VB.OptionButton OptionEquation 
         Height          =   255
         Index           =   1
         Left            =   5760
         TabIndex        =   28
         TabStop         =   0   'False
         Top             =   360
         Visible         =   0   'False
         Width           =   255
      End
      Begin VB.OptionButton OptionEquation 
         Height          =   255
         Index           =   2
         Left            =   5760
         TabIndex        =   27
         TabStop         =   0   'False
         Top             =   840
         Visible         =   0   'False
         Width           =   255
      End
      Begin VB.CommandButton cmdData 
         Caption         =   "Donnée."
         Height          =   255
         Index           =   2
         Left            =   6120
         TabIndex        =   32
         Tag             =   "1017"
         Top             =   600
         Visible         =   0   'False
         Width           =   735
      End
      Begin VB.Label LabelEquation 
         Caption         =   "Sortie.:"
         Enabled         =   0   'False
         Height          =   255
         Index           =   2
         Left            =   240
         TabIndex        =   34
         Tag             =   "1016"
         Top             =   840
         Width           =   855
      End
      Begin VB.Label LabelEquation 
         Caption         =   "Entrée.:"
         Enabled         =   0   'False
         Height          =   255
         Index           =   1
         Left            =   240
         TabIndex        =   33
         Tag             =   "1015"
         Top             =   360
         Width           =   855
      End
   End
   Begin VB.Frame Frame1 
      Caption         =   ".Donnée."
      Height          =   1335
      Left            =   240
      TabIndex        =   18
      Tag             =   "1007"
      Top             =   2280
      Width           =   7095
      Begin VB.ComboBox cbFormat 
         Enabled         =   0   'False
         Height          =   315
         Left            =   1200
         Style           =   2  'Dropdown List
         TabIndex        =   23
         Top             =   840
         Width           =   1095
      End
      Begin VB.TextBox TextElement 
         Alignment       =   1  'Right Justify
         Enabled         =   0   'False
         Height          =   285
         Left            =   2280
         TabIndex        =   22
         Text            =   "TextElement"
         Top             =   840
         Width           =   615
      End
      Begin VB.TextBox TextAddress 
         Enabled         =   0   'False
         Height          =   285
         Left            =   4800
         TabIndex        =   20
         Text            =   "TextAddress"
         Top             =   600
         Width           =   1455
      End
      Begin VB.ComboBox cbAddress 
         Height          =   315
         Left            =   360
         Style           =   2  'Dropdown List
         TabIndex        =   19
         Top             =   360
         Width           =   3855
      End
      Begin VB.Label LabelFormat 
         Caption         =   "Format.:."
         Enabled         =   0   'False
         Height          =   255
         Left            =   360
         TabIndex        =   25
         Tag             =   "1030"
         Top             =   840
         Width           =   735
      End
      Begin VB.Label LabelElement 
         Caption         =   "Elements."
         Enabled         =   0   'False
         Height          =   255
         Left            =   2880
         TabIndex        =   24
         Tag             =   "1031"
         Top             =   960
         Width           =   855
      End
      Begin VB.Label LabelAddress 
         Caption         =   "Adressage direct.:."
         Enabled         =   0   'False
         Height          =   255
         Left            =   4800
         TabIndex        =   21
         Tag             =   "1008"
         Top             =   360
         Width           =   1935
      End
   End
   Begin VB.ComboBox cbEquipment 
      Enabled         =   0   'False
      Height          =   315
      Left            =   5880
      Style           =   2  'Dropdown List
      TabIndex        =   16
      TabStop         =   0   'False
      Top             =   1800
      Width           =   1455
   End
   Begin VB.ComboBox cbTypeIO 
      Enabled         =   0   'False
      Height          =   315
      Left            =   6000
      Style           =   2  'Dropdown List
      TabIndex        =   14
      TabStop         =   0   'False
      Top             =   360
      Width           =   1335
   End
   Begin VB.TextBox TextDelta 
      Alignment       =   1  'Right Justify
      Height          =   285
      Left            =   1560
      TabIndex        =   12
      Text            =   "TextDelta"
      Top             =   5520
      Visible         =   0   'False
      Width           =   1095
   End
   Begin VB.TextBox TextPeriode 
      Alignment       =   1  'Right Justify
      Height          =   285
      Left            =   1440
      TabIndex        =   11
      Text            =   "TextPeriode"
      Top             =   1800
      Width           =   735
   End
   Begin VB.ComboBox cbBloc 
      Height          =   315
      Left            =   1440
      Style           =   2  'Dropdown List
      TabIndex        =   8
      Top             =   1320
      Width           =   3735
   End
   Begin VB.TextBox TextMnemo 
      Height          =   285
      Left            =   1440
      TabIndex        =   6
      Text            =   "TextMnemo"
      Top             =   360
      Width           =   3495
   End
   Begin VB.CommandButton CmdMore 
      Caption         =   ".Avancé..."
      Height          =   375
      Left            =   2880
      TabIndex        =   4
      Tag             =   "99"
      Top             =   5520
      Width           =   1335
   End
   Begin VB.TextBox TextDescription 
      Height          =   285
      Left            =   1440
      TabIndex        =   3
      Text            =   "TextDescription"
      Top             =   840
      Width           =   5895
   End
   Begin VB.CommandButton CmdClose 
      Cancel          =   -1  'True
      Caption         =   ".Fermer"
      Height          =   375
      Left            =   6000
      TabIndex        =   1
      Tag             =   "3"
      Top             =   5520
      Width           =   1335
   End
   Begin VB.CommandButton CmdOK 
      Caption         =   ".Valider"
      Height          =   375
      Left            =   4440
      TabIndex        =   0
      Tag             =   "2"
      Top             =   5520
      Width           =   1335
   End
   Begin VB.Label LabelFamily 
      Alignment       =   1  'Right Justify
      Caption         =   "Famille d'équipement.:."
      Height          =   255
      Left            =   4200
      TabIndex        =   17
      Tag             =   "1006"
      Top             =   1800
      Width           =   1695
   End
   Begin VB.Image Image1 
      Height          =   570
      Left            =   120
      Picture         =   "FormDevioWitNetData.frx":014A
      Stretch         =   -1  'True
      Top             =   5280
      Width           =   735
   End
   Begin VB.Line Line1 
      X1              =   120
      X2              =   7440
      Y1              =   5280
      Y2              =   5280
   End
   Begin VB.Label Label10 
      Caption         =   "Type ES.:."
      Height          =   255
      Left            =   5160
      TabIndex        =   15
      Tag             =   "1003"
      Top             =   360
      Width           =   855
   End
   Begin VB.Label Label6 
      AutoSize        =   -1  'True
      Caption         =   " (ms)"
      Height          =   195
      Left            =   2160
      TabIndex        =   13
      Top             =   1920
      Width           =   330
   End
   Begin VB.Label Label5 
      Caption         =   "Delta.:."
      Height          =   255
      Left            =   960
      TabIndex        =   10
      Tag             =   "1005"
      Top             =   5520
      Visible         =   0   'False
      Width           =   615
   End
   Begin VB.Label Label4 
      Caption         =   "Périodicité.:."
      Height          =   255
      Left            =   240
      TabIndex        =   9
      Tag             =   "1004"
      Top             =   1800
      Width           =   975
   End
   Begin VB.Label Label11 
      Caption         =   "Bloc.:."
      Height          =   255
      Left            =   240
      TabIndex        =   7
      Tag             =   "1002"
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
      Tag             =   "5"
      Top             =   840
      Width           =   1095
   End
End
Attribute VB_Name = "FormDevioWitNetData"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit


Dim bOK As Boolean

Dim bEditAddress As Boolean

Dim iBlockClick As Integer
Dim iAddressClick As Integer

Dim iBlocIndex() As Integer
Dim iBlocId() As Integer
Dim iBlocIO() As Integer
Dim sBlocData() As S_BLOC_DATA
Dim sDataAddress() As S_DATA_ADDRESS

Dim bControlAddress As Boolean
Dim bDecimalAddress As Boolean
Dim bNegativeAddress As Boolean

Dim szMnemo As String

Dim szFamily As String



Private Sub cbAddress_Click()
Dim vMin As Variant
Dim vMax As Variant

    'si changement
    If iAddressClick <> Me.cbAddress.ListIndex Then
        'remplissage mnemo
        If Me.TextMnemo.Text = "" Then
            'mnemo non renseigne
            Me.TextMnemo.Text = sDataAddress(Me.cbAddress.ListIndex).szAddress
            szMnemo = Me.TextMnemo.Text
        Else
            If iAddressClick <> COMBO_NO_SELECTION Then
                If Me.TextMnemo.Text = sDataAddress(iAddressClick).szAddress Then
                    'mnemo automatiquement renseigne
                    Me.TextMnemo.Text = sDataAddress(Me.cbAddress.ListIndex).szAddress
                    szMnemo = Me.TextMnemo.Text
                End If
            End If
        End If
        
        If Right(Me.TextMnemo.Text, 1) = CH_SEPARATOR Then
            Me.TextMnemo.Text = Left(Me.TextMnemo.Text, Len(Me.TextMnemo.Text) - 1) & CH_USCORE
            szMnemo = Me.TextMnemo.Text
        End If
        
        'remplissage description en creation
        'If Me.TextDescription.Text = "" Then
        '    'mnemo non renseigne
        '    Me.TextDescription.Text = sDataAddress(Me.cbAddress.ListIndex).szDescription
        'Else
        '    If iAddressClick <> COMBO_NO_SELECTION Then
        '        If Me.TextDescription.Text = sDataAddress(iAddressClick).szDescription Then
        '           'mnemo automatiquement renseigne
        '            Me.TextDescription.Text = sDataAddress(Me.cbAddress.ListIndex).szDescription
        '        End If
        '    End If
        'End If
        
        If sDataAddress(Me.cbAddress.ListIndex).szField <> "" Then
            Me.LabelAddress.Enabled = True
            Me.LabelAddress.Caption = sDataAddress(Me.cbAddress.ListIndex).szField & " " & CH_2POINTS & " "
            Me.TextAddress.Enabled = True
            
            'si restrictions
            If sDataAddress(Me.cbAddress.ListIndex).szRegex <> "" Then
                'Me.TextAddress.MaxLength = Len(sDataAddress(Me.cbAddress.ListIndex).szRegex) - Len(CH_BRAQUET_ON) - SIZE_MIN_REGEX - Len(CH_MINUS) - Len(CH_BRAQUET_OFF)
                Call CheckRegex(sDataAddress(Me.cbAddress.ListIndex).szRegex, "", vMin, vMax)
                Me.TextAddress.MaxLength = Len(vMax)
                
                'le controle depend du 1er caractere
                If Mid(sDataAddress(Me.cbAddress.ListIndex).szRegex, 1 + Len(CH_BRAQUET_ON), SIZE_MIN_REGEX) = "0" _
                Or Mid(sDataAddress(Me.cbAddress.ListIndex).szRegex, 1 + Len(CH_BRAQUET_ON), SIZE_MIN_REGEX) = "1" _
                Or Mid(sDataAddress(Me.cbAddress.ListIndex).szRegex, 1 + Len(CH_BRAQUET_ON), SIZE_MIN_REGEX) = "2" _
                Or Mid(sDataAddress(Me.cbAddress.ListIndex).szRegex, 1 + Len(CH_BRAQUET_ON), SIZE_MIN_REGEX) = "3" _
                Or Mid(sDataAddress(Me.cbAddress.ListIndex).szRegex, 1 + Len(CH_BRAQUET_ON), SIZE_MIN_REGEX) = "4" _
                Or Mid(sDataAddress(Me.cbAddress.ListIndex).szRegex, 1 + Len(CH_BRAQUET_ON), SIZE_MIN_REGEX) = "5" _
                Or Mid(sDataAddress(Me.cbAddress.ListIndex).szRegex, 1 + Len(CH_BRAQUET_ON), SIZE_MIN_REGEX) = "6" _
                Or Mid(sDataAddress(Me.cbAddress.ListIndex).szRegex, 1 + Len(CH_BRAQUET_ON), SIZE_MIN_REGEX) = "7" _
                Or Mid(sDataAddress(Me.cbAddress.ListIndex).szRegex, 1 + Len(CH_BRAQUET_ON), SIZE_MIN_REGEX) = "8" _
                Or Mid(sDataAddress(Me.cbAddress.ListIndex).szRegex, 1 + Len(CH_BRAQUET_ON), SIZE_MIN_REGEX) = "9" _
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
                If sDataAddress(Me.cbAddress.ListIndex).iElements > SIMPLE_ELEMENT Then
                    Me.TextAddress.MaxLength = sDataAddress(Me.cbAddress.ListIndex).iElements - 1
                    bControlAddress = False
                    bNegativeAddress = True
                    bDecimalAddress = True
                Else
                    'taille du type
                    Select Case sDataAddress(Me.cbAddress.ListIndex).iType
                        Case DEVIO_DATA_BOOL
                            Me.cbFormat.ListIndex = Len(CStr(MAX_BOOL))
                            bControlAddress = True
                            bNegativeAddress = False
                            bDecimalAddress = False
                            
                        Case DEVIO_DATA_BYTE
                            Me.cbFormat.ListIndex = Len(CStr(MAX_BYTE))
                            bControlAddress = True
                            bNegativeAddress = False
                            bDecimalAddress = False
                            
                        Case DEVIO_DATA_UCHAR
                            Me.TextAddress.MaxLength = Len(CStr(MAX_UCHAR))
                            bControlAddress = True
                            bNegativeAddress = False
                            bDecimalAddress = False
                            
                        Case DEVIO_DATA_CHAR
                            Me.TextAddress.MaxLength = Len(CStr(MAX_CHAR))
                            bControlAddress = True
                            bNegativeAddress = True
                            bDecimalAddress = False
                            
                        Case DEVIO_DATA_USHORT
                            Me.TextAddress.MaxLength = Len(CStr(MAX_USHORT))
                            bControlAddress = True
                            bNegativeAddress = False
                            bDecimalAddress = False
                            
                        Case DEVIO_DATA_SHORT
                            Me.TextAddress.MaxLength = Len(CStr(MAX_SHORT))
                            bControlAddress = True
                            bNegativeAddress = True
                            bDecimalAddress = False
                            
                        Case DEVIO_DATA_UINT
                            Me.TextAddress.MaxLength = Len(CStr(MAX_UINT))
                            bControlAddress = True
                            bNegativeAddress = False
                            bDecimalAddress = False
                            
                        Case DEVIO_DATA_INT
                            Me.TextAddress.MaxLength = Len(CStr(MAX_INT))
                            bControlAddress = True
                            bNegativeAddress = True
                            bDecimalAddress = False
                            
                        Case DEVIO_DATA_ULONG
                            Me.TextAddress.MaxLength = Len(CStr(MAX_ULONG))
                            bControlAddress = True
                            bNegativeAddress = False
                            bDecimalAddress = False
                            
                        Case DEVIO_DATA_LONG
                            Me.TextAddress.MaxLength = Len(CStr(MAX_LONG))
                            bControlAddress = True
                            bNegativeAddress = True
                            bDecimalAddress = False
                            
                        Case DEVIO_DATA_FLOAT
                            Me.TextAddress.MaxLength = DEVIO_LEN_ADDRESS
                            bControlAddress = True
                            bNegativeAddress = True
                            bDecimalAddress = True
                            
                        Case DEVIO_DATA_DOUBLE
                            Me.TextAddress.MaxLength = DEVIO_LEN_ADDRESS
                            bControlAddress = True
                            bNegativeAddress = True
                            bDecimalAddress = True
                            
                        Case Else
                            Me.TextAddress.MaxLength = DEVIO_LEN_ADDRESS
                            bControlAddress = False
                            bNegativeAddress = True
                            bDecimalAddress = True
                            
                    End Select
                    
                End If
                
            End If
        Else
            Me.LabelAddress.Enabled = False
            Me.LabelAddress.Caption = DllLoadResString(1008)
            Me.TextAddress.Enabled = False
            Me.TextAddress.Text = ""
            
            bControlAddress = False
            bNegativeAddress = True
            bDecimalAddress = True
        End If
        
        Me.LabelFormat.Enabled = False
        Me.cbFormat.Enabled = False
        Me.LabelElement.Enabled = False
        Me.TextElement.Enabled = False
        Me.TextElement.Text = sDataAddress(Me.cbAddress.ListIndex).iElements
        
        Select Case sDataAddress(Me.cbAddress.ListIndex).iType
            Case DEVIO_DATA_BOOL
                Me.cbFormat.ListIndex = IDX_BOOL
            Case DEVIO_DATA_BYTE
                Me.cbFormat.ListIndex = IDX_BYTE
            Case DEVIO_DATA_UCHAR
                Me.cbFormat.ListIndex = IDX_UCHAR
            Case DEVIO_DATA_CHAR
                Me.cbFormat.ListIndex = IDX_CHAR
            Case DEVIO_DATA_USHORT
                Me.cbFormat.ListIndex = IDX_USHORT
            Case DEVIO_DATA_SHORT
                Me.cbFormat.ListIndex = IDX_SHORT
            Case DEVIO_DATA_UINT
                Me.cbFormat.ListIndex = IDX_UINT
            Case DEVIO_DATA_INT
                Me.cbFormat.ListIndex = IDX_INT
            Case DEVIO_DATA_ULONG
                Me.cbFormat.ListIndex = IDX_ULONG
            Case DEVIO_DATA_LONG
                Me.cbFormat.ListIndex = IDX_LONG
            Case DEVIO_DATA_FLOAT
                Me.cbFormat.ListIndex = IDX_FLOAT
            Case DEVIO_DATA_DOUBLE
                Me.cbFormat.ListIndex = IDX_DOUBLE
            Case DEVIO_DATA_STRING
                Me.cbFormat.ListIndex = IDX_STRING
                
            Case DEVIO_MAX_OBJECTS
                Me.LabelFormat.Enabled = True
                Me.cbFormat.Enabled = True
                Me.LabelElement.Enabled = True
                Me.TextElement.Enabled = True
                'Me.TextElement.Text = ""
                
            Case Else
                Me.cbFormat.ListIndex = COMBO_NO_SELECTION
                Me.TextElement.Text = ""
                
        End Select
            
        'memo indice
        iAddressClick = Me.cbAddress.ListIndex
    End If
    
End Sub

Private Sub cbBloc_Click()

    'si changement
    If iBlockClick <> Me.cbBloc.ListIndex Then
        szMnemo = ""
        
        If Me.cbBloc.ListIndex = COMBO_NO_BLOC Then
            Me.TextPeriode.Enabled = True
            sAdvanceWork.bSnmpEnable = EnableCheckSNMP(G_dbProject, sDataWork.usIDEq)
        Else
            Me.TextPeriode.Enabled = False
            Me.TextPeriode.Text = sDataWork.sBlocSelectionIHM(Me.cbBloc.ListIndex - 1).ulPeriode
            Me.cbFormat.ListIndex = COMBO_NO_SELECTION
            
            sAdvanceWork.bSnmpEnable = EnableCheckSNMP(G_dbProject, sDataWork.usIDEq, CLng(sBlocData(Me.cbBloc.ListIndex).iDevioID))
            If sAdvanceWork.bSnmpEnable = False And sAdvanceWork.bSnmp = True Then
                sAdvanceWork.bSnmp = False
            End If
        End If
        
        'chargement de la combo des adresses
        If bEditAddress = True Then
            Me.cbAddress.ListIndex = LoadComboAddress(sBlocData(Me.cbBloc.ListIndex).iID)
        Else
            LoadComboAddress sBlocData(Me.cbBloc.ListIndex).iID
            
            're init des autres champs
            Me.LabelAddress.Enabled = False
            Me.LabelAddress.Caption = DllLoadResString(1008)
            Me.TextAddress.Enabled = False
            Me.TextAddress.Text = ""
        End If
        
        'memo indice
        iBlockClick = Me.cbBloc.ListIndex
    End If
    
End Sub

Private Sub TextEquation_GotFocus(Index As Integer)
    Me.OptionEquation(Index).Value = True
End Sub

Private Sub cmdData_Click(Index As Integer)

    If Me.TextEquation(Index).Locked = True Then
        Me.TextEquation(Index).Text = ""
        Me.TextEquation(Index).Locked = False
    Else
        'si debut de ligne
        If (Me.TextEquation(Index) = "") Then
            Me.TextEquation(Index) = Me.TextEquation(Index) & WORD_EQUATION_DATA & CH_SPACE
        Else
            Me.TextEquation(Index) = Me.TextEquation(Index) & CH_SPACE & WORD_EQUATION_DATA & CH_SPACE
        End If
    End If
    
    'faire perdre le focus du bouton et eviter que le bouton espace reexecute la commande
    Me.TextEquation(Index).SetFocus
    Me.TextEquation(Index).SelStart = Len(Me.TextEquation(Index).Text)
    
End Sub

Private Sub OptionEquation_Click(Index As Integer)

    'Me.cbInstruction(Index).Visible = True
    Me.cmdData(Index).Visible = True
    
    Select Case Index
        Case ID_EQUATION_I
            'Me.cbInstruction(ID_EQUATION_O).Visible = False
            Me.cmdData(ID_EQUATION_O).Visible = False
        Case ID_EQUATION_O
            'Me.cbInstruction(ID_EQUATION_I).Visible = False
            Me.cmdData(ID_EQUATION_I).Visible = False
    End Select
    
End Sub

Private Sub TextAddress_Change()
    
    'si creation
    If sDataWork.usIDDonnees = 0 Then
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

Private Sub TextElement_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextElement, KeyAscii)
End Sub

Private Sub TextPeriode_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextPeriode, KeyAscii)
End Sub

Private Sub TextDelta_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextDelta, KeyAscii, , 0)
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
        sDataWork.ulPeriode = Me.TextPeriode.Text
        sDataWork.fDelta = Me.TextDelta.Text
        sDataWork.usPriorite = 0
        sDataWork.usIDBloc = sBlocData(Me.cbBloc.ListIndex).iDevioID
        sDataWork.szParameter = ""
        sDataWork.usNbElt = Me.TextElement.Text
        sDataWork.szEquationInput = Me.TextEquation(ID_EQUATION_I).Text
        sDataWork.szEquationOutput = Me.TextEquation(ID_EQUATION_O).Text
        
        Select Case Me.cbFormat.ListIndex
            Case IDX_STRING
                sDataWork.usTypeDonnees = DEVIO_DATA_STRING
            Case IDX_BYTE
                sDataWork.usTypeDonnees = DEVIO_DATA_BYTE
            Case IDX_CHAR
                sDataWork.usTypeDonnees = DEVIO_DATA_CHAR
            Case IDX_UCHAR
                sDataWork.usTypeDonnees = DEVIO_DATA_UCHAR
            Case IDX_SHORT
                sDataWork.usTypeDonnees = DEVIO_DATA_SHORT
            Case IDX_USHORT
                sDataWork.usTypeDonnees = DEVIO_DATA_USHORT
            Case IDX_INT
                sDataWork.usTypeDonnees = DEVIO_DATA_INT
            Case IDX_UINT
                sDataWork.usTypeDonnees = DEVIO_DATA_UINT
            Case IDX_LONG
                sDataWork.usTypeDonnees = DEVIO_DATA_LONG
            Case IDX_ULONG
                sDataWork.usTypeDonnees = DEVIO_DATA_ULONG
            Case IDX_FLOAT
                sDataWork.usTypeDonnees = DEVIO_DATA_FLOAT
            Case IDX_DOUBLE
                sDataWork.usTypeDonnees = DEVIO_DATA_DOUBLE
            Case IDX_BOOL
                sDataWork.usTypeDonnees = DEVIO_DATA_BOOL
        End Select
        
        'adresse
        'si le champ a renseigner est de type numerique
        If Me.TextAddress.Text <> "" And bControlAddress = True Then
            Me.TextAddress.Text = CLng(Me.TextAddress.Text)
        End If
        
        If sDataAddress(Me.cbAddress.ListIndex).szField <> "" Then
            If sDataAddress(Me.cbAddress.ListIndex).szAddress = "" Then
                sDataWork.szAdresse = Me.TextAddress.Text
            Else
                'sDataWork.szAdresse = sDataAddress(Me.cbAddress.ListIndex).szAddress & CH_SEPARATOR & Me.TextAddress.Text
                sDataWork.szAdresse = sDataAddress(Me.cbAddress.ListIndex).szAddress & Me.TextAddress.Text
            End If
        Else
            If Me.TextAddress.Text = "" Then
                sDataWork.szAdresse = sDataAddress(Me.cbAddress.ListIndex).szAddress
            Else
               sDataWork.szAdresse = Me.TextAddress.Text
            End If
        End If
        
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
Dim byTab As Byte
Dim iIndex As Integer

    'libelles
    DllLoadResStrings Me
    
    'init
    bOK = False
    
    iBlockClick = COMBO_NO_SELECTION
    szMnemo = ""
    
    bControlAddress = False
    bNegativeAddress = True
    bDecimalAddress = True
    
    'tabulations: ordonancement dans le meme ordre que les lignes
    byTab = 0
    Me.TextMnemo.TabIndex = TabIndex(byTab)
    Me.TextDescription.TabIndex = TabIndex(byTab)
    Me.TextDelta.TabIndex = TabIndex(byTab)
    Me.cbBloc.TabIndex = TabIndex(byTab)
    Me.TextPeriode.TabIndex = TabIndex(byTab)
    Me.cbAddress.TabIndex = TabIndex(byTab)
    Me.TextAddress.TabIndex = TabIndex(byTab)
    Me.cbFormat.TabIndex = TabIndex(byTab)
    Me.TextElement.TabIndex = TabIndex(byTab)
    For iIndex = ID_EQUATION_I To ID_EQUATION_O
        Me.TextEquation(iIndex).TabIndex = TabIndex(byTab)
        Me.OptionEquation(iIndex).TabIndex = TabIndex(byTab)
        Me.cmdData(iIndex).TabIndex = TabIndex(byTab)
    Next iIndex
    Me.CmdMore.TabIndex = TabIndex(byTab)
    Me.CmdOK.TabIndex = TabIndex(byTab)
    Me.CmdClose.TabIndex = TabIndex(byTab)
    
    'tailles maxi
    Me.TextDescription.MaxLength = DEVIO_LEN_OBJECT_DESCRIPTION
    Me.TextMnemo.MaxLength = DEVIO_LEN_OBJECT_NAME
    Me.TextPeriode.MaxLength = DEVIO_LEN_PERIODE
    Me.TextDelta.MaxLength = DEVIO_LEN_DELTA
    
    'Type IO
    LoadComboIO Me.cbTypeIO
    Me.cbTypeIO.ListIndex = sDataWork.usIOType
    
    'accessibilite des equations selon le type IO
    Me.LabelEquation(ID_EQUATION_I).Enabled = EquationEnabledIn(sDataWork.usIOType, Me.TextEquation(ID_EQUATION_I), Me.OptionEquation(ID_EQUATION_I))
    Me.LabelEquation(ID_EQUATION_O).Enabled = EquationEnabledOut(sDataWork.usIOType, Me.TextEquation(ID_EQUATION_O), Me.OptionEquation(ID_EQUATION_O))
    
    'chargement combo equipement
    szFamily = EquipmentParametersLoad(sCommonWork.szParametersEqpt)
    Me.cbEquipment.ListIndex = LoadComboEquipment(Me.cbEquipment, szFamily)
    
    'chargement des formats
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
    
    'remplissage de la combo des blocs
    InitComboBloc
    
    'initialisation des donnees
    If sCommonWork.bNew = True Then
        Me.TextDescription.Text = ""
        Me.TextMnemo.Text = ""
        Me.TextPeriode.Text = INIT_NULL_VALUE
        Me.TextDelta.Text = INIT_NULL_VALUE
        Me.TextEquation(ID_EQUATION_I).Text = ""
        Me.TextEquation(ID_EQUATION_O).Text = ""
        
        'pas de bloc
        Me.cbBloc.ListIndex = COMBO_NO_BLOC
        
        Me.TextElement.Text = SIMPLE_ELEMENT
        
        sAdvanceWork.bSnmpEnable = EnableCheckSNMP(G_dbProject, sDataWork.usIDEq)
    Else
        Me.TextDescription.Text = sDataWork.szDescription
        Me.TextMnemo.Text = sDataWork.szNom
        Me.TextPeriode.Text = sDataWork.ulPeriode
        Me.TextDelta.Text = sDataWork.fDelta
        
        Me.TextEquation(ID_EQUATION_I).Text = sDataWork.szEquationInput
        If Mid(sDataWork.szEquationInput, 1, Len(EXT_PSD)) = EXT_PSD Then
            Me.TextEquation(ID_EQUATION_I).Locked = True
        End If
        
        Me.TextEquation(ID_EQUATION_O).Text = sDataWork.szEquationOutput
        If Mid(sDataWork.szEquationOutput, 1, Len(EXT_PSD)) = EXT_PSD Then
            Me.TextEquation(ID_EQUATION_O).Locked = True
        End If
        
        bEditAddress = True

        'bloc
        Me.cbBloc.ListIndex = iBlocIndex(sDataWork.usIDBloc)
        
        'type de donnee
        Me.TextElement.Text = sDataWork.usNbElt
        
        Select Case sDataWork.usTypeDonnees
            Case DEVIO_DATA_STRING
                Me.cbFormat.ListIndex = IDX_STRING
            Case DEVIO_DATA_BYTE
                Me.cbFormat.ListIndex = IDX_BYTE
            Case DEVIO_DATA_CHAR
                Me.cbFormat.ListIndex = IDX_CHAR
            Case DEVIO_DATA_UCHAR
                Me.cbFormat.ListIndex = IDX_UCHAR
            Case DEVIO_DATA_USHORT
                Me.cbFormat.ListIndex = IDX_USHORT
            Case DEVIO_DATA_SHORT
                Me.cbFormat.ListIndex = IDX_SHORT
            Case DEVIO_DATA_UINT
                Me.cbFormat.ListIndex = IDX_UINT
            Case DEVIO_DATA_INT
                Me.cbFormat.ListIndex = IDX_INT
            Case DEVIO_DATA_ULONG
                Me.cbFormat.ListIndex = IDX_ULONG
            Case DEVIO_DATA_LONG
                Me.cbFormat.ListIndex = IDX_LONG
            Case DEVIO_DATA_FLOAT
                Me.cbFormat.ListIndex = IDX_FLOAT
            Case DEVIO_DATA_DOUBLE
                Me.cbFormat.ListIndex = IDX_DOUBLE
            Case DEVIO_DATA_BOOL
                Me.cbFormat.ListIndex = IDX_BOOL
            Case Else
                Me.cbFormat.ListIndex = COMBO_NO_SELECTION
        End Select
        
        bEditAddress = False
        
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

Private Sub InitComboBloc()
Dim iIndex As Integer
Dim iIndice As Integer
Dim szAddress As String
Dim szReq As String
Dim rs As Recordset
Dim iCount As Integer
Dim iIndex2 As Integer

    Me.cbBloc.Clear
    
    ReDim iBlocIndex(1)
    ReDim sBlocData(1)
    
    Me.cbBloc.AddItem DllLoadResString(1010), COMBO_NO_BLOC
    iBlocIndex(COMBO_NO_BLOC) = COMBO_NO_BLOC
    sBlocData(COMBO_NO_BLOC).iDevioID = COMBO_NO_BLOC
    sBlocData(COMBO_NO_BLOC).iDevioIO = TYPE_ALL
    sBlocData(COMBO_NO_BLOC).iID = COMBO_NO_BLOC
    
    If sDataWork.usNumberBloc > 0 Then
        If Me.cbEquipment.ListIndex <> COMBO_NO_SELECTION Then
            'connection a la base
            'ne sert a rien puisque la combo des familles l'a deja fait
            'sDBActiveX.bConnect = DBConnectActiveX(App.Path & CH_BACKSLASH & App.EXEName & EXT_MDB)
            
            If sDBActiveX.bConnect = True Then
                'ReDim Preserve iBlocIndex(GetMaxBlocId(sDataWork))
                ReDim Preserve iBlocIndex(sDataWork.usMaxBlocId)
                ReDim Preserve sBlocData(sDataWork.usMaxBlocId)
                
                'init
                iIndex2 = 0
                
                For iIndex = 1 To sDataWork.usNumberBloc
                    'ATTENTION: par rapport a DevIO,
                    'une E/S ne peut appartenir qu'a un bloc E/S
                    If Me.cbTypeIO.ListIndex = TYPE_E Or Me.cbTypeIO.ListIndex = TYPE_S _
                    Or (Me.cbTypeIO.ListIndex = TYPE_ES And sDataWork.sBlocSelectionIHM(iIndex - 1).usIOType = TYPE_ES) Then
                        If Me.cbTypeIO.ListIndex = TYPE_E Or Me.cbTypeIO.ListIndex = TYPE_S Then
                            'recupere tout ce qu'envoie DevIO
                            iIndex2 = iIndex
                        Else
                            'ne recupere que les blocs E/S
                            iIndex2 = iIndex2 + 1
                        End If
                        
                        Me.cbBloc.AddItem sDataWork.sBlocSelectionIHM(iIndex - 1).szMnemo, iIndex2
                        iBlocIndex(sDataWork.sBlocSelectionIHM(iIndex - 1).usID) = iIndex2
                        sBlocData(iIndex2).iDevioID = sDataWork.sBlocSelectionIHM(iIndex - 1).usID
                        sBlocData(iIndex2).iDevioIO = sDataWork.sBlocSelectionIHM(iIndex - 1).usIOType
                        
                        'recherche de l'id interne par rapport au champ adresse (jusqu'au 1er slash)
                        szAddress = sDataWork.sBlocSelectionIHM(iIndex - 1).szAddress
                        
                        For iIndice = 1 To Len(szAddress)
                            If Mid(szAddress, iIndice, 1) = CH_SEPARATOR Then
                                szAddress = Mid(szAddress, 1, iIndice)
                                'sortie
                                Exit For
                            End If
                        Next iIndice
                        
                        szReq = "SELECT * FROM " & TDB_BLOC & " WHERE " & COL_BLOC_ADDRESS & " = '" & szAddress & "'"
                        Set rs = sDBActiveX.dbActiveX.OpenRecordset(szReq)
                        
                        iCount = rsCount(rs)
                        If iCount > 0 Then
                            sBlocData(iIndex2).iID = rs(COL_BLOC_ID)
                        Else
                            sBlocData(iIndex2).iID = 0
                        End If
                        
                    End If
                Next iIndex
            End If
        End If
    End If
    
End Sub

Private Function LoadComboAddress(iBlocId As Integer) As Integer
Dim szReq As String
Dim rs As Recordset
Dim iCount As Integer
Dim iIndex As Integer
Dim szRestrictionIO As String
Dim szLanguageTable As String

    iAddressClick = COMBO_NO_SELECTION
    
    LoadComboAddress = COMBO_NO_SELECTION
    
    Me.cbAddress.Clear
    
    'selon le type IO
    szRestrictionIO = " AND (" & COL_DATA_IO & " = " & TYPE_ALL & " OR " & COL_DATA_IO & " = "
    Select Case Me.cbTypeIO.ListIndex
        Case TYPE_E
            szRestrictionIO = szRestrictionIO & TYPE_E & " OR " & COL_DATA_IO & " = " & WIT_TYPE_E_OU_ES
        Case TYPE_S
            szRestrictionIO = szRestrictionIO & TYPE_S & " OR " & COL_DATA_IO & " = " & WIT_TYPE_S_OU_ES
        Case TYPE_ES
            szRestrictionIO = szRestrictionIO & TYPE_ES & " OR " & COL_DATA_IO & " = " & WIT_TYPE_E_OU_ES & " OR " & COL_DATA_IO & " = " & WIT_TYPE_S_OU_ES
        Case Else
            szRestrictionIO = ""
    End Select
    
    If szRestrictionIO <> "" Then
        szRestrictionIO = szRestrictionIO & ")"
    End If
    
    'si une langue chargee
    If G_szCurrentLanguage <> "" Then
        'table de la langue
        szLanguageTable = TDB_DATA & CH_USCORE & G_szCurrentLanguage
        
        'si table existe
        If DbTableExist(sDBActiveX.dbActiveX, szLanguageTable) = True Then
            'requete de jointure
            szReq = "SELECT * FROM " & TDB_DATA & ", " & szLanguageTable & _
                    " WHERE " & TDB_DATA & "." & COL_DATA_ID & " = " & szLanguageTable & "." & COL_DATA_ID & _
                    " AND " & COL_DATA_BLOCK & " = " & iBlocId & _
                    " AND " & COL_DATA_REGEX & szFamily & " <> '" & WIT_DATA_UNUSED & "'" & _
                    szRestrictionIO & _
                    " ORDER BY " & szLanguageTable & "." & COL_DATA_DESCRIPTION
            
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
        szReq = "SELECT * FROM " & TDB_DATA & _
                " WHERE " & COL_DATA_BLOCK & " = " & iBlocId & _
                " AND " & COL_DATA_REGEX & szFamily & " <> '" & WIT_DATA_UNUSED & "'" & _
                szRestrictionIO & _
                " ORDER BY " & COL_DATA_DESCRIPTION
    End If
    
    Set rs = sDBActiveX.dbActiveX.OpenRecordset(szReq)
    iCount = rsCount(rs)
    
    If iCount > 0 Then
        ReDim sDataAddress(iCount)
        
        For iIndex = 0 To iCount - 1
            sDataAddress(iIndex).szDescription = DbNull(rs(szLanguageTable & COL_DATA_DESCRIPTION))
            sDataAddress(iIndex).szAddress = DbNull(rs(COL_DATA_ADDRESS))
            sDataAddress(iIndex).szField = DbNull(rs(szLanguageTable & COL_DATA_FIELD))
            sDataAddress(iIndex).iIO = rs(COL_DATA_IO)
            sDataAddress(iIndex).iType = rs(COL_DATA_TYPE)
            sDataAddress(iIndex).iElements = rs(COL_DATA_ELEMENTS)
            sDataAddress(iIndex).szRegex = DbNull(rs(COL_DATA_REGEX & Me.cbEquipment.ListIndex))
            
            Me.cbAddress.AddItem sDataAddress(iIndex).szDescription
            
            If bEditAddress = True Then
                'par defaut, le champ adresse prend la valeur de l'adresse (adresses particulieres)
                Me.TextAddress.Text = sDataWork.szAdresse
                
                If sDataAddress(iIndex).szField <> "" Then
                    LoadComboAddress = iIndex
                End If
                
                If sDataAddress(iIndex).szAddress <> "" Then
                    If Len(sDataWork.szAdresse) >= Len(sDataAddress(iIndex).szAddress) Then
                        If sDataWork.szAdresse = sDataAddress(iIndex).szAddress Then
                            LoadComboAddress = iIndex
                            'indice adresse trouve
                            bEditAddress = False
                            Me.TextAddress.Text = ""
                        Else
                            If sDataAddress(iIndex).szAddress = Mid(sDataWork.szAdresse, 1, Len(sDataAddress(iIndex).szAddress)) _
                            And Mid(sDataWork.szAdresse, Len(sDataAddress(iIndex).szAddress), 1) = CH_SEPARATOR Then
                                LoadComboAddress = iIndex
                                'indice adresse trouve
                                bEditAddress = False
                                
                                If Len(sDataWork.szAdresse) = Len(sDataAddress(iIndex).szAddress) Then
                                    Me.TextAddress.Text = ""
                                Else
                                    If sDataAddress(iIndex).szAddress <> "" Then
                                        'attention au /
                                        Me.TextAddress.Text = Mid(sDataWork.szAdresse, Len(sDataAddress(iIndex).szAddress) + 1)
                                    End If
                                End If
                                
                            End If
                        End If
                    End If
                End If
            End If
            
            rs.MoveNext
        Next iIndex
    Else
    End If
    
End Function

Private Function CheckData() As Boolean
Dim szMessage As String
Dim vMin As Variant
Dim vMax As Variant

    'init
    CheckData = True
    szMessage = ""
    
    'verification
    If Me.TextMnemo.Text = "" Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1021)
    End If
    
    If CheckDecimalText(Me.TextPeriode.Text) = False Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1022)
    Else
        Me.TextPeriode.Text = CLng(Me.TextPeriode.Text)
    End If
    
    If CheckDecimalText(Me.TextDelta.Text) = False Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1023)
    Else
        Me.TextDelta.Text = CDbl(Me.TextDelta.Text)
    End If
    
    If Me.cbAddress.ListIndex <> COMBO_NO_SELECTION Then
        If bDecimalAddress = True Then
            If CheckDecimalText(Me.TextAddress.Text) = False Then
            End If
        End If
        
        If sDataAddress(Me.cbAddress.ListIndex).szField <> "" Then
            'If Me.TextAddress.Text = "" Then
            If (bControlAddress = True And CheckDecimalText(Me.TextAddress.Text) = False) _
            Or (bControlAddress = False And Me.TextAddress.Text = "") Then
                szMessage = szMessage & Chr(13) & DllLoadResString(1025) & sDataAddress(Me.cbAddress.ListIndex).szField
            Else
                If bControlAddress = True Then
                    Me.TextAddress.Text = CDbl(Me.TextAddress.Text)
                End If
                
                If sDataAddress(Me.cbAddress.ListIndex).szRegex <> "" Then
                    If (CheckRegex(sDataAddress(Me.cbAddress.ListIndex).szRegex, Me.TextAddress.Text, vMin, vMax)) = False Then
                        szMessage = szMessage & Chr(13) & DllLoadResString(1028) & sDataAddress(Me.cbAddress.ListIndex).szField & DllLoadResString(1029) & sDataAddress(Me.cbAddress.ListIndex).szRegex
                    End If
                End If
            End If
        Else
            If Me.TextAddress.Text <> "" And sDataAddress(Me.cbAddress.ListIndex).szRegex <> "" Then
                If (CheckRegex(sDataAddress(Me.cbAddress.ListIndex).szRegex, Me.TextAddress.Text, vMin, vMax)) = False Then
                    szMessage = szMessage & Chr(13) & DllLoadResString(1028) & sDataAddress(Me.cbAddress.ListIndex).szField & DllLoadResString(1029) & sDataAddress(Me.cbAddress.ListIndex).szRegex
                End If
            End If
        End If
    Else
        szMessage = szMessage & Chr(13) & DllLoadResString(1024)
    End If
    
    If Me.cbFormat.ListIndex = COMBO_NO_SELECTION Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1027)
    End If
    
    If Me.TextElement.Text = "" Or Me.TextElement.Text = "0" Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1026)
    Else
        Me.TextElement.Text = CInt(Me.TextElement.Text)
    End If
    
    'affichage message d'erreur + retour
    If szMessage <> "" Then
        MsgBox szMessage, vbExclamation, DllLoadResString(1020)
        CheckData = False
    End If
    
End Function

