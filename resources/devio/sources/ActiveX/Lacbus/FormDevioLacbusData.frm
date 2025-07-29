VERSION 5.00
Begin VB.Form FormDevioAxDataLacbus 
   BorderStyle     =   1  'Fixed Single
   Caption         =   "FormDevioLacbusData"
   ClientHeight    =   3615
   ClientLeft      =   45
   ClientTop       =   435
   ClientWidth     =   7575
   Icon            =   "FormDevioLacbusData.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   ScaleHeight     =   3615
   ScaleWidth      =   7575
   StartUpPosition =   1  'CenterOwner
   Tag             =   "1028"
   Begin VB.Frame FrameValue 
      Caption         =   "FrameValue"
      Height          =   1215
      Left            =   240
      TabIndex        =   34
      Tag             =   "1018"
      Top             =   3720
      Width           =   7095
      Begin VB.CommandButton CommandEquation 
         Caption         =   "..."
         Height          =   255
         Left            =   6120
         TabIndex        =   42
         Top             =   720
         Width           =   735
      End
      Begin VB.TextBox TextPmax 
         Alignment       =   1  'Right Justify
         Height          =   285
         Left            =   4560
         TabIndex        =   41
         Text            =   "TextPmax"
         Top             =   720
         Width           =   1095
      End
      Begin VB.TextBox TextPmin 
         Alignment       =   1  'Right Justify
         Height          =   285
         Left            =   2640
         TabIndex        =   40
         Text            =   "TextPmin"
         Top             =   720
         Width           =   1095
      End
      Begin VB.TextBox TextEmax 
         Alignment       =   1  'Right Justify
         Height          =   285
         Left            =   4560
         TabIndex        =   39
         Text            =   "TextEmax"
         Top             =   360
         Width           =   1095
      End
      Begin VB.TextBox TextEmin 
         Alignment       =   1  'Right Justify
         Enabled         =   0   'False
         Height          =   285
         Left            =   2640
         TabIndex        =   38
         Text            =   "TextEmin"
         Top             =   360
         Width           =   1095
      End
      Begin VB.Label Label12 
         Alignment       =   2  'Center
         Caption         =   "max..:."
         Height          =   255
         Left            =   4080
         TabIndex        =   45
         Tag             =   "1036"
         Top             =   720
         Width           =   495
      End
      Begin VB.Label Label5 
         Caption         =   "min..:."
         Height          =   255
         Left            =   2160
         TabIndex        =   44
         Tag             =   "1035"
         Top             =   720
         Width           =   495
      End
      Begin VB.Label Label9 
         Caption         =   "min..:."
         Enabled         =   0   'False
         Height          =   255
         Left            =   2160
         TabIndex        =   43
         Tag             =   "1035"
         Top             =   360
         Width           =   495
      End
      Begin VB.Label Label3 
         Caption         =   "Valeur physique (réelle)"
         Height          =   255
         Left            =   240
         TabIndex        =   37
         Tag             =   "1034"
         Top             =   720
         Width           =   1815
      End
      Begin VB.Label Label2 
         Alignment       =   2  'Center
         Caption         =   "max..:."
         Height          =   255
         Left            =   4080
         TabIndex        =   36
         Tag             =   "1036"
         Top             =   360
         Width           =   495
      End
      Begin VB.Label Label1 
         Caption         =   "Valeur électrique (brute)"
         Height          =   255
         Left            =   240
         TabIndex        =   35
         Tag             =   "1033"
         Top             =   360
         Width           =   1815
      End
   End
   Begin VB.Frame FrameEquation 
      Caption         =   "FrameEquation"
      Height          =   1335
      Left            =   240
      TabIndex        =   25
      Tag             =   "1014"
      Top             =   5040
      Width           =   7095
      Begin VB.CommandButton cmdData 
         Caption         =   "Donnée."
         Height          =   255
         Index           =   2
         Left            =   6120
         TabIndex        =   31
         Tag             =   "1017"
         Top             =   600
         Visible         =   0   'False
         Width           =   735
      End
      Begin VB.OptionButton OptionEquation 
         Height          =   255
         Index           =   2
         Left            =   5760
         TabIndex        =   30
         TabStop         =   0   'False
         Top             =   840
         Visible         =   0   'False
         Width           =   255
      End
      Begin VB.OptionButton OptionEquation 
         Height          =   255
         Index           =   1
         Left            =   5760
         TabIndex        =   29
         TabStop         =   0   'False
         Top             =   360
         Visible         =   0   'False
         Width           =   255
      End
      Begin VB.TextBox TextEquation 
         BackColor       =   &H00FFFFFF&
         Enabled         =   0   'False
         Height          =   285
         Index           =   1
         Left            =   1200
         TabIndex        =   28
         Text            =   "TextEquation"
         Top             =   360
         Width           =   4455
      End
      Begin VB.TextBox TextEquation 
         BackColor       =   &H00FFFFFF&
         Enabled         =   0   'False
         Height          =   285
         Index           =   2
         Left            =   1200
         TabIndex        =   27
         Text            =   "TextEquation"
         Top             =   840
         Width           =   4455
      End
      Begin VB.CommandButton cmdData 
         Caption         =   "Donnée."
         Height          =   255
         Index           =   1
         Left            =   6120
         TabIndex        =   26
         Tag             =   "1017"
         Top             =   600
         Visible         =   0   'False
         Width           =   735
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
      Begin VB.Label LabelEquation 
         Caption         =   "Sortie.:"
         Enabled         =   0   'False
         Height          =   255
         Index           =   2
         Left            =   240
         TabIndex        =   32
         Tag             =   "1016"
         Top             =   840
         Width           =   855
      End
   End
   Begin VB.CheckBox CheckSigned 
      Caption         =   "Valeur.signée"
      Enabled         =   0   'False
      Height          =   255
      Left            =   2520
      TabIndex        =   24
      Tag             =   "1013"
      Top             =   2280
      Visible         =   0   'False
      Width           =   1335
   End
   Begin VB.TextBox TextElement 
      Alignment       =   1  'Right Justify
      Enabled         =   0   'False
      Height          =   285
      Left            =   6000
      TabIndex        =   22
      Text            =   "TextElement"
      Top             =   2280
      Width           =   615
   End
   Begin VB.TextBox TextAddress 
      Alignment       =   1  'Right Justify
      Enabled         =   0   'False
      Height          =   285
      Left            =   1440
      TabIndex        =   17
      Text            =   "TextAddress"
      Top             =   2280
      Width           =   855
   End
   Begin VB.ComboBox cbFormat 
      Enabled         =   0   'False
      Height          =   315
      Left            =   4920
      Style           =   2  'Dropdown List
      TabIndex        =   16
      Top             =   2280
      Width           =   1095
   End
   Begin VB.ComboBox cbData 
      Enabled         =   0   'False
      Height          =   315
      Left            =   1440
      Style           =   2  'Dropdown List
      TabIndex        =   15
      Top             =   1800
      Width           =   3135
   End
   Begin VB.ComboBox cbEquipment 
      Enabled         =   0   'False
      Height          =   315
      Left            =   1440
      Style           =   2  'Dropdown List
      TabIndex        =   13
      TabStop         =   0   'False
      Top             =   1320
      Width           =   1095
   End
   Begin VB.ComboBox cbTypeIO 
      Enabled         =   0   'False
      Height          =   315
      Left            =   6000
      Style           =   2  'Dropdown List
      TabIndex        =   11
      TabStop         =   0   'False
      Top             =   360
      Width           =   1335
   End
   Begin VB.TextBox TextPeriode 
      Alignment       =   1  'Right Justify
      Height          =   285
      Left            =   6240
      TabIndex        =   10
      Text            =   "TextPeriode"
      Top             =   1800
      Width           =   735
   End
   Begin VB.ComboBox cbBloc 
      Height          =   315
      Left            =   3840
      Style           =   2  'Dropdown List
      TabIndex        =   8
      Top             =   1320
      Width           =   3495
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
      Top             =   3120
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
      Top             =   3120
      Width           =   1335
   End
   Begin VB.CommandButton CmdOK 
      Caption         =   ".Valider"
      Height          =   375
      Left            =   4440
      TabIndex        =   0
      Tag             =   "2"
      Top             =   3120
      Width           =   1335
   End
   Begin VB.Label LabelElement 
      Caption         =   ".élément(s)"
      Enabled         =   0   'False
      Height          =   255
      Left            =   6600
      TabIndex        =   23
      Tag             =   "1011"
      Top             =   2400
      Width           =   855
   End
   Begin VB.Label Label6 
      AutoSize        =   -1  'True
      Caption         =   " (ms)"
      Height          =   195
      Left            =   6960
      TabIndex        =   21
      Top             =   1920
      Width           =   330
   End
   Begin VB.Label LabelData 
      Caption         =   "Type donnée.:."
      Enabled         =   0   'False
      Height          =   255
      Left            =   240
      TabIndex        =   20
      Tag             =   "1007"
      Top             =   1800
      Width           =   1215
   End
   Begin VB.Label LabelAddress 
      Caption         =   "Adresse.:."
      Enabled         =   0   'False
      Height          =   375
      Left            =   240
      TabIndex        =   19
      Tag             =   "1005"
      Top             =   2280
      Width           =   1095
   End
   Begin VB.Label LabelFormat 
      Caption         =   "Format.:."
      Enabled         =   0   'False
      Height          =   255
      Left            =   4200
      TabIndex        =   18
      Tag             =   "1012"
      Top             =   2280
      Width           =   735
   End
   Begin VB.Image Image1 
      Height          =   390
      Left            =   120
      Picture         =   "FormDevioLacbusData.frx":014A
      Stretch         =   -1  'True
      Top             =   2880
      Width           =   1140
   End
   Begin VB.Label LabelFamily 
      Caption         =   "Type d'équipement.:."
      Height          =   495
      Left            =   240
      TabIndex        =   14
      Tag             =   "1006"
      Top             =   1200
      Width           =   1215
   End
   Begin VB.Line Line1 
      X1              =   120
      X2              =   7440
      Y1              =   2880
      Y2              =   2880
   End
   Begin VB.Label Label10 
      Caption         =   "Type ES.:."
      Height          =   255
      Left            =   5160
      TabIndex        =   12
      Tag             =   "1003"
      Top             =   360
      Width           =   855
   End
   Begin VB.Label Label4 
      Caption         =   "Périodicité.:."
      Height          =   255
      Left            =   5280
      TabIndex        =   9
      Tag             =   "1004"
      Top             =   1800
      Width           =   975
   End
   Begin VB.Label Label11 
      Caption         =   "Bloc.:."
      Height          =   255
      Left            =   3240
      TabIndex        =   7
      Tag             =   "1002"
      Top             =   1320
      Width           =   615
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
Attribute VB_Name = "FormDevioAxDataLacbus"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit


Dim bOK As Boolean

Dim bEditAddress As Boolean
Dim iBlocClic As Integer
Dim iDataClic As Integer
Dim bCharAddress As Boolean
Dim szMnemo As String


Private Sub cbBloc_Click()

    If bEditAddress = True Then
        Me.cbData.ListIndex = LoadComboData(sDataWork.szAdresse)
        
        If Me.cbBloc.ListIndex = 0 Then
            sAdvanceWork.bSnmpEnable = EnableCheckSNMP(G_dbProject, sDataWork.usIDEq)
        Else
            sAdvanceWork.bSnmpEnable = EnableCheckSNMP(G_dbProject, sDataWork.usIDEq, CLng(sDataWork.sBlocSelectionIHM(Me.cbBloc.ListIndex - 1).usID))
            If sAdvanceWork.bSnmpEnable = False And sAdvanceWork.bSnmp = True Then
                sAdvanceWork.bSnmp = False
            End If
        End If
    Else
        'si changement
        If iBlocClic <> Me.cbBloc.ListIndex Then
            szMnemo = ""
            
            Call LoadComboData("")
            
            If Me.cbBloc.ListIndex = 0 Then
                sAdvanceWork.bSnmpEnable = EnableCheckSNMP(G_dbProject, sDataWork.usIDEq)
            Else
                sAdvanceWork.bSnmpEnable = EnableCheckSNMP(G_dbProject, sDataWork.usIDEq, CLng(sDataWork.sBlocSelectionIHM(Me.cbBloc.ListIndex - 1).usID))
                If sAdvanceWork.bSnmpEnable = False And sAdvanceWork.bSnmp = True Then
                    sAdvanceWork.bSnmp = False
                End If
            End If
            
            'si creation
            If sDataWork.usIDDonnees = 0 Then
                Me.TextMnemo.Text = ""
            End If
        End If
    End If
    
    iBlocClic = Me.cbBloc.ListIndex
    
End Sub

Private Sub cbData_Click()
Dim szReq As String
Dim rs As Recordset

    If Me.cbData.ListIndex <> COMBO_NO_SELECTION Then
        'si changement
        If iDataClic <> Me.cbData.ListIndex Then
            szReq = SELECTFROM & sSofbus.szTableBloc & WHERE & _
                    COL_BLOC_ADDRESS & " = " & CH_2COTES & sDataWork.sBlocSelectionIHM(Me.cbBloc.ListIndex - 1).szAddress & CH_2COTES
            Set rs = sDBActiveX.dbActiveX.OpenRecordset(szReq)
            
            If rsCount(rs) > 0 Then
                'bloc SofBus
                szReq = SELECTFROM & TDB_DATA_L & WHERE & _
                        COL_DATA_ID & CStr(Me.cbEquipment.ListIndex) & " = " & Me.cbData.ListIndex & ET & _
                        COL_DATA_BLOCK & " = " & rs(COL_BLOC_ID) & ET & _
                        COL_DATA_IO & " = " & sDataWork.usIOType
                Set rs = sDBActiveX.dbActiveX.OpenRecordset(szReq)
                
                If rsCount(rs) = 1 Then
                    Me.CheckSigned.Enabled = rs(COL_DATA_SIGN)
                    Me.CheckSigned.Value = Unchecked
                    
                    Me.TextElement.Text = rs(COL_DATA_ELEMENT)
                    
                    Select Case rs(COL_DATA_TYPE)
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
                    Case DEVIO_DATA_STRING
                        Me.cbFormat.ListIndex = IDX_STRING
                    Case Else
                        Me.cbFormat.ListIndex = COMBO_NO_SELECTION
                    End Select
                    
                    If IsNull(rs(COL_DATA_MAX)) = False Then
                        Me.TextAddress.Enabled = True
                        Me.TextAddress.MaxLength = Len(CStr(rs(COL_DATA_MAX)))
                    Else
                        Me.TextAddress.Enabled = False
                        Me.TextAddress.Text = ""
                        Me.TextAddress.MaxLength = 0
                    End If
                    
                    'si creation
                    If sDataWork.usIDDonnees = 0 Then
                        'If Me.TextMnemo.Text = "" Then
                            szMnemo = rs(COL_DATA_MNEMO)
                            Me.TextMnemo.Text = szMnemo & Me.TextAddress.Text
                        'End If
                        
                        'If Me.TextDescription.Text = "" Then
                            Me.TextDescription.Text = Me.cbData.Text
                        'End If
                    End If
    
                Else
                    Me.cbFormat.ListIndex = COMBO_NO_SELECTION
                End If
            End If
        End If
    Else
        szMnemo = ""
    End If
    
    Me.LabelAddress.Enabled = Me.TextAddress.Enabled
    
    iDataClic = Me.cbData.ListIndex
    
End Sub

Private Sub cbFormat_Click()


    Select Case Me.cbFormat.ListIndex
    Case IDX_BOOL
        Me.FrameValue.Enabled = False
    Case IDX_STRING
        Me.FrameValue.Enabled = False
    Case Else
        Me.FrameValue.Enabled = True
    End Select
    
    If Me.FrameValue.Enabled = False Then
        Me.TextEmin.Text = ""
        Me.TextEmax.Text = ""
        Me.TextPmin.Text = ""
        Me.TextPmax.Text = ""
    End If
    
End Sub

Private Sub CheckSigned_Click()

    If bEditAddress = False Then
        If Me.CheckSigned.Enabled = True Then
            If Me.CheckSigned.Value = Checked Then
                Me.cbFormat.ListIndex = Me.cbFormat.ListIndex - DEVIO_DATA_UNSIGNED
            Else
                Me.cbFormat.ListIndex = Me.cbFormat.ListIndex + DEVIO_DATA_UNSIGNED
            End If
        End If
    End If
    
End Sub

Private Sub CommandEquation_Click()
Dim szMessage As String

    szMessage = CheckMinMax()
    If szMessage <> "" Then
        Call MsgBox(szMessage, vbExclamation, "")
    End If
    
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
    If bCharAddress = False Then
        KeyAscii = CheckInputChar(Me.TextAddress, KeyAscii)
    End If
End Sub

Private Sub TextEmin_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextEmin, KeyAscii, False, -1)
End Sub

Private Sub TextEmax_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextEmax, KeyAscii, False, -1)
End Sub

Private Sub TextPmin_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextPmin, KeyAscii, True, 0)
End Sub

Private Sub TextPmax_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextPmax, KeyAscii, True, 0)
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

Private Sub TextPeriode_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextPeriode, KeyAscii)
End Sub

Private Sub TextElement_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextElement, KeyAscii)
End Sub

Private Sub CmdOK_Click()
Dim szReq As String
Dim rs As Recordset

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
        sDataWork.fDelta = 0
        sDataWork.usPriorite = 0
        sDataWork.szEquationInput = Me.TextEquation(ID_EQUATION_I).Text
        sDataWork.szEquationOutput = Me.TextEquation(ID_EQUATION_O).Text
        
        If Me.cbBloc.ListIndex = COMBO_NO_BLOC Then
            sDataWork.usIDBloc = 0
            sDataWork.szAdresse = CH_BRAQUET_ON & Me.TextAddress.Text & CH_BRAQUET_OFF
        Else
            sDataWork.usIDBloc = sDataWork.sBlocSelectionIHM(Me.cbBloc.ListIndex - 1).usID
            
            szReq = SELECTFROM & sSofbus.szTableBloc & WHERE & _
                    COL_BLOC_ADDRESS & " = " & CH_2COTES & sDataWork.sBlocSelectionIHM(Me.cbBloc.ListIndex - 1).szAddress & CH_2COTES
            Set rs = sDBActiveX.dbActiveX.OpenRecordset(szReq)
            
            If rsCount(rs) > 0 Then
                'bloc SofBus
                szReq = SELECTFROM & TDB_DATA_L & WHERE & _
                        COL_DATA_ID & CStr(Me.cbEquipment.ListIndex) & " = " & Me.cbData.ListIndex & ET & _
                        COL_DATA_BLOCK & " = " & rs(COL_BLOC_ID) & ET & _
                        COL_DATA_IO & " = " & sDataWork.usIOType
                Set rs = sDBActiveX.dbActiveX.OpenRecordset(szReq)
                
                If rsCount(rs) = 1 Then
                    sDataWork.szAdresse = rs(COL_DATA_ADDRESS) & Me.TextAddress.Text
                Else
                    sDataWork.szAdresse = Me.TextAddress.Text
                End If
            Else
                'bloc ModBus
                sDataWork.szAdresse = CH_BRAQUET_ON & Me.TextAddress.Text & CH_BRAQUET_OFF
            End If
            
        End If
        
        sDataWork.szParameter = DataParametersSave
        sDataWork.usNbElt = Me.TextElement.Text
        
        Select Case Me.cbFormat.ListIndex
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
            Case IDX_STRING
                sDataWork.usTypeDonnees = DEVIO_DATA_STRING
        End Select
        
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
Dim szFamily As String
Dim iIndex As Integer

    'libelles
    DllLoadResStrings Me
    
    'init
    bOK = False
    iBlocClic = COMBO_NO_SELECTION
    bCharAddress = True
    szMnemo = ""
    
    'tabulations: ordonancement dans le meme ordre que les lignes
    byTab = 0
    Me.TextMnemo.TabIndex = TabIndex(byTab)
    Me.TextDescription.TabIndex = TabIndex(byTab)
    Me.cbBloc.TabIndex = TabIndex(byTab)
    Me.cbData.TabIndex = TabIndex(byTab)
    Me.TextAddress.TabIndex = TabIndex(byTab)
    Me.CheckSigned.TabIndex = TabIndex(byTab)
    Me.TextPeriode.TabIndex = TabIndex(byTab)
    Me.cbFormat.TabIndex = TabIndex(byTab)
    Me.TextElement.TabIndex = TabIndex(byTab)
    Me.TextEmin.TabIndex = TabIndex(byTab)
    Me.TextEmax.TabIndex = TabIndex(byTab)
    Me.TextPmin.TabIndex = TabIndex(byTab)
    Me.TextPmax.TabIndex = TabIndex(byTab)
    For iIndex = ID_EQUATION_I To ID_EQUATION_O
        Me.TextEquation(iIndex).TabIndex = TabIndex(byTab)
        Me.OptionEquation(iIndex).TabIndex = TabIndex(byTab)
        Me.cmdData(iIndex).TabIndex = TabIndex(byTab)
    Next iIndex
    Me.CmdMore.TabIndex = TabIndex(byTab)
    Me.CmdOK.TabIndex = TabIndex(byTab)
    Me.CmdClose.TabIndex = TabIndex(byTab)
    
    'tailles maxi
    Me.TextMnemo.MaxLength = DEVIO_LEN_OBJECT_NAME
    Me.TextDescription.MaxLength = DEVIO_LEN_OBJECT_DESCRIPTION
    Me.TextPeriode.MaxLength = DEVIO_LEN_PERIODE
    Me.TextElement.MaxLength = DEVIO_LEN_ELEMENT
    Me.TextAddress.MaxLength = 0
    Me.TextEmin.MaxLength = Len(CStr(MAX_USHORT))
    Me.TextEmax.MaxLength = Len(CStr(MAX_USHORT))
    Me.TextPmin.MaxLength = LEN_FLOAT
    Me.TextPmax.MaxLength = LEN_FLOAT
    
    'Type IO
    LoadComboIO Me.cbTypeIO
    Me.cbTypeIO.ListIndex = sDataWork.usIOType
    
    'accessibilite des equations selon le type IO
    Me.LabelEquation(ID_EQUATION_I).Enabled = EquationEnabledIn(sDataWork.usIOType, Me.TextEquation(ID_EQUATION_I), Me.OptionEquation(ID_EQUATION_I))
    Me.LabelEquation(ID_EQUATION_O).Enabled = EquationEnabledOut(sDataWork.usIOType, Me.TextEquation(ID_EQUATION_O), Me.OptionEquation(ID_EQUATION_O))
    
    'chargement combo equipement
    szFamily = GetFamilyEquipment(sCommonWork.szParametersEqpt)
    Me.cbEquipment.ListIndex = LoadComboEquipment(Me.cbEquipment, sSofbus.szTableEqpt, szFamily)
    
    Me.TextEmin.Text = "0"
    Me.TextEmax.Text = ""
    Me.TextPmin.Text = ""
    Me.TextPmax.Text = ""
    
    If Me.cbEquipment.ListIndex <> COMBO_NO_SELECTION Then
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
        
        'initialisation des donnees
        If sCommonWork.bNew = True Then
            Me.TextMnemo.Text = ""
            Me.TextDescription.Text = ""
            Me.TextPeriode.Text = INIT_NULL_VALUE
            Me.TextEquation(ID_EQUATION_I).Text = ""
            Me.TextEquation(ID_EQUATION_O).Text = ""
            'pas de bloc
            Me.cbBloc.ListIndex = LoadComboBloc(COMBO_NO_SELECTION)
            Me.TextAddress.Text = ""
            Me.TextElement.Text = SIMPLE_ELEMENT
            
            sAdvanceWork.bSnmpEnable = EnableCheckSNMP(G_dbProject, sDataWork.usIDEq)
        Else
            Me.TextPeriode.Text = sDataWork.ulPeriode
            Me.TextElement.Text = sDataWork.usNbElt
            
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
            Me.cbBloc.ListIndex = LoadComboBloc(sDataWork.usIDBloc)
            
            'type de donnee
            Select Case sDataWork.usTypeDonnees
                Case DEVIO_DATA_BYTE
                    Me.cbFormat.ListIndex = IDX_BYTE
                Case DEVIO_DATA_CHAR
                    Me.cbFormat.ListIndex = IDX_CHAR
                    Me.CheckSigned.Value = Checked
                Case DEVIO_DATA_UCHAR
                    Me.cbFormat.ListIndex = IDX_UCHAR
                Case DEVIO_DATA_USHORT
                    Me.cbFormat.ListIndex = IDX_USHORT
                Case DEVIO_DATA_SHORT
                    Me.cbFormat.ListIndex = IDX_SHORT
                    Me.CheckSigned.Value = Checked
                Case DEVIO_DATA_UINT
                    Me.cbFormat.ListIndex = IDX_UINT
                Case DEVIO_DATA_INT
                    Me.cbFormat.ListIndex = IDX_INT
                    Me.CheckSigned.Value = Checked
                Case DEVIO_DATA_ULONG
                    Me.cbFormat.ListIndex = IDX_ULONG
                Case DEVIO_DATA_LONG
                    Me.cbFormat.ListIndex = IDX_LONG
                    Me.CheckSigned.Value = Checked
                Case DEVIO_DATA_FLOAT
                    Me.cbFormat.ListIndex = IDX_FLOAT
                Case DEVIO_DATA_DOUBLE
                    Me.cbFormat.ListIndex = IDX_DOUBLE
                Case DEVIO_DATA_BOOL
                    Me.cbFormat.ListIndex = IDX_BOOL
                Case DEVIO_DATA_STRING
                    Me.cbFormat.ListIndex = IDX_STRING
                Case Else
                    Me.cbFormat.ListIndex = COMBO_NO_SELECTION
            End Select
            
            bEditAddress = False
            
            Me.TextMnemo.Text = sDataWork.szNom
            Me.TextDescription.Text = sDataWork.szDescription
            
            Call DataParametersLoad(sDataWork.szParameter)
        End If
        
        'si modif interdite
        If sCommonWork.bCancel = True Then
            Me.CmdOK.Enabled = False
        End If
    
    Else
        Me.CmdOK.Enabled = False
        
        Me.TextMnemo.Text = ""
        Me.TextDescription.Text = ""
        Me.TextPeriode.Text = INIT_NULL_VALUE
        Me.TextAddress.Text = ""
        Me.TextElement.Text = SIMPLE_ELEMENT
        Me.TextEquation(ID_EQUATION_I).Text = ""
        Me.TextEquation(ID_EQUATION_O).Text = ""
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

Private Function LoadComboBloc(iBlocId As Integer) As Integer
Dim iIndex As Integer

    LoadComboBloc = COMBO_NO_SELECTION
    
    Me.cbBloc.Clear
    Me.cbBloc.AddItem DllLoadResString(1010), COMBO_NO_BLOC
    
    If sDataWork.usNumberBloc > 0 Then
        
        For iIndex = 0 To sDataWork.usNumberBloc - 1
            Me.cbBloc.AddItem sDataWork.sBlocSelectionIHM(iIndex).szMnemo, iIndex + 1
            
            If sDataWork.sBlocSelectionIHM(iIndex).usID = iBlocId Then
                LoadComboBloc = iIndex + 1
            End If
            
        Next iIndex
    End If
    
    If iBlocId = COMBO_NO_BLOC Then
        LoadComboBloc = COMBO_NO_BLOC
    End If
    
End Function

Private Function LoadComboData(szAddress As String) As Integer
Dim szReq As String
Dim rs As Recordset
Dim iCount As Integer
Dim iIndex As Integer

    LoadComboData = COMBO_NO_SELECTION
    Me.cbData.Clear
    iDataClic = COMBO_NO_SELECTION

    Select Case Me.cbBloc.ListIndex
    Case COMBO_NO_SELECTION
        Me.CheckSigned.Visible = False
        Me.CheckSigned.Enabled = False
        Me.CheckSigned.Value = Unchecked
        
        Me.LabelAddress.Caption = LoadResString(1005)
        Me.TextPeriode.Enabled = True
        Me.TextAddress.Enabled = False
        Me.cbData.Enabled = False
        Me.cbFormat.Enabled = False
        Me.TextElement.Enabled = False
        
        Me.TextElement.Text = SIMPLE_ELEMENT
        Me.TextAddress.MaxLength = 0
        bCharAddress = True
        Me.TextAddress.Text = ""
        Me.cbFormat.ListIndex = COMBO_NO_SELECTION
        
    Case COMBO_NO_BLOC
        'donnee simple ModBus
        Me.CheckSigned.Visible = False
        Me.CheckSigned.Enabled = False
        Me.CheckSigned.Value = Unchecked
        
        Me.LabelAddress.Caption = LoadResString(1008)
        Me.TextPeriode.Enabled = True
        Me.TextAddress.Enabled = True
        Me.cbData.Enabled = False
        Me.cbFormat.Enabled = True
        Me.TextElement.Enabled = True
        
        Me.TextAddress.MaxLength = LEN_DATA_MODBUS
        bCharAddress = True
        
        If Left(szAddress, 1) = CH_BRAQUET_ON And Right(szAddress, 1) = CH_BRAQUET_OFF Then
            Me.TextAddress.Text = Mid(szAddress, 2, Len(szAddress) - 2)
        Else
            Me.TextAddress.Text = ""
        End If
        
    Case Else
        Me.TextPeriode.Enabled = False
        Me.TextPeriode.Text = sDataWork.sBlocSelectionIHM(Me.cbBloc.ListIndex - 1).ulPeriode
        
        szReq = SELECTFROM & sSofbus.szTableBloc & WHERE & _
                COL_BLOC_ADDRESS & " = " & CH_2COTES & sDataWork.sBlocSelectionIHM(Me.cbBloc.ListIndex - 1).szAddress & CH_2COTES
        Set rs = sDBActiveX.dbActiveX.OpenRecordset(szReq)
        
        If rsCount(rs) > 0 Then
            'bloc SofBus
            Me.CheckSigned.Visible = True
            Me.CheckSigned.Enabled = False
            Me.CheckSigned.Value = Unchecked
            
            Me.LabelAddress.Caption = LoadResString(1009)
            
            'pour l'instant:
            Me.TextAddress.Enabled = False
            Me.TextAddress.MaxLength = 0
            Me.TextAddress.Text = ""
            
            Me.cbData.Enabled = True
            Me.cbFormat.Enabled = False
            Me.TextElement.Enabled = False
            
            Me.TextElement.Text = SIMPLE_ELEMENT
            Me.cbFormat.ListIndex = COMBO_NO_SELECTION
            
            bCharAddress = False
            
            szReq = SELECTFROM & TDB_DATA_L & WHERE & _
                    COL_DATA_BLOCK & " = " & rs(COL_BLOC_ID) & ET & _
                    COL_DATA_IO & " = " & sDataWork.usIOType & ET & _
                    COL_DATA_ID & CStr(Me.cbEquipment.ListIndex) & ISNOTNUL & _
                    ORDERBY & COL_DATA_ID & CStr(Me.cbEquipment.ListIndex)
            Set rs = sDBActiveX.dbActiveX.OpenRecordset(szReq)
            iCount = rsCount(rs)
            
            If iCount > 0 Then
                For iIndex = 0 To iCount - 1
                    Me.cbData.AddItem LoadResString(rs(COL_DATA_DESC)), iIndex
                    
                    If szAddress <> "" Then
                        If Mid(szAddress, 1, Len(rs(COL_DATA_ADDRESS))) = rs(COL_DATA_ADDRESS) Then
                            LoadComboData = iIndex
                            
                            Me.TextAddress.MaxLength = Len(CStr(DbNull(rs(COL_DATA_MAX))))
                            Me.TextAddress.Text = Mid(szAddress, Len(rs(COL_DATA_ADDRESS)) + 1)
                            
                            Me.TextAddress.Enabled = True
                            bCharAddress = False
                        End If
                    End If
                    
                    rs.MoveNext
                Next iIndex
            End If
            
        Else
            'bloc ModBus
            Me.CheckSigned.Visible = False
            Me.CheckSigned.Enabled = False
            Me.CheckSigned.Value = Unchecked
            
            Me.LabelAddress.Caption = LoadResString(1008)
            Me.TextAddress.Enabled = True
            Me.cbData.Enabled = False
            Me.cbFormat.Enabled = True
            Me.TextElement.Enabled = True
            
            Me.TextAddress.MaxLength = LEN_DATA_MODBUS
            bCharAddress = True
            
            If Left(szAddress, 1) = CH_BRAQUET_ON And Right(szAddress, 1) = CH_BRAQUET_OFF Then
                Me.TextAddress.Text = Mid(szAddress, 2, Len(szAddress) - 2)
            Else
                Me.TextAddress.Text = ""
            End If
            
        End If
    End Select
        
    Me.LabelAddress.Enabled = Me.TextAddress.Enabled
    Me.LabelData.Enabled = Me.cbData.Enabled
    Me.LabelFormat.Enabled = Me.cbFormat.Enabled
    Me.LabelElement.Enabled = Me.TextElement.Enabled
    
End Function

Private Function DataParametersLoad(szParam As String)
Dim iIndex As Integer
Dim szWord() As String
Dim iArg As Integer

    iArg = 0
    ReDim szWord(0)
    szWord(0) = szParam
    iArg = GetArgLineKeyword(szWord())
    
    For iIndex = 1 To iArg
        If szWord(iIndex) = ARG_EMIN Then
            Me.TextEmin.Text = GetArgNextKeyword(szWord(), iIndex, iArg, True)
        ElseIf szWord(iIndex) = ARG_EMAX Then
            Me.TextEmax.Text = GetArgNextKeyword(szWord(), iIndex, iArg, True)
        ElseIf szWord(iIndex) = ARG_PMIN Then
            Me.TextPmin.Text = GetArgNextKeyword(szWord(), iIndex, iArg, True)
        ElseIf szWord(iIndex) = ARG_PMAX Then
            Me.TextPmax.Text = GetArgNextKeyword(szWord(), iIndex, iArg, True)
        End If
    Next iIndex

End Function

Private Function DataParametersSave() As String

    If Me.TextEmin.Text <> "" And Me.TextEmax.Text <> "" And Me.TextPmin.Text <> "" And Me.TextPmax.Text <> "" Then
        DataParametersSave = ARG_EMAX & " " & Me.TextEmax.Text & " " & ARG_PMIN & " " & Me.TextPmin.Text & " " & ARG_PMAX & " " & Me.TextPmax.Text
    End If

End Function

Private Function DoubleVB2StringEquation(dValue As Double) As String
Dim szDouble As String
Dim iIndex As Integer
Dim szDecimalSeparator As String

    szDouble = CStr(dValue)
    DoubleVB2StringEquation = szDouble
    
    szDecimalSeparator = GetDecimalSeparator
    
    If szDecimalSeparator <> CH_DEC_EQUATION Then
        For iIndex = 1 To Len(szDouble)
            If Mid(szDouble, iIndex, 1) = szDecimalSeparator Then
                DoubleVB2StringEquation = Mid(szDouble, 1, iIndex - 1) & CH_DEC_EQUATION & Mid(szDouble, iIndex + 1)
                Exit For
            End If
        Next iIndex
    End If
    
End Function

Private Function CheckMinMax() As String
Dim dA As Double
Dim DB As Double
Dim szA As String
Dim szInB As String
Dim szOutB As String
Dim szInput As String
Dim szOutput As String
Dim dEmin As Double
Dim dEmax As Double
Dim dPmin As Double
Dim dPmax As Double
Dim szMessage As String

    CheckMinMax = ""
    
    If Me.TextEmax.Text <> "" And Me.TextPmin.Text <> "" And Me.TextPmax.Text <> "" Then
        dEmin = CDbl(Me.TextEmin.Text)
        dEmax = CDbl(Me.TextEmax.Text)
        dPmin = CDbl(Me.TextPmin.Text)
        dPmax = CDbl(Me.TextPmax.Text)
        
        If dEmin <> dPmin Or dEmax <> dPmax Then
            If (dEmin <> dEmax) And (dPmin <> dPmax) Then
                'format des equations:
                'In: Y = AX  + B
                'Out: X = ( Y - B ) / A
                
                dA = (dPmax - dPmin) / (dEmax - dEmin)
                szA = DoubleVB2StringEquation(Abs(dA))
                If dA < 0 Then
                    szA = "-" & szA
                End If
                
                DB = ((dPmax + dPmin) - (dA * (dEmax + dEmin))) / 2
                szInB = DoubleVB2StringEquation(Abs(DB))
                szOutB = szInB
                If DB >= 0 Then
                    szInB = " + " & szInB
                    szOutB = " - " & szOutB
                Else
                    szInB = " - " & szInB
                    szOutB = " + " & szOutB
                End If
                
                
                If dA <> 0 And DB <> 0 Then
                    szInput = "= this_data * " & szA & szInB
                    szOutput = "= ( this_data" & szOutB & " ) / " & szA
                ElseIf dA <> 0 And DB = 0 Then
                    szInput = "= this_data * " & szA
                    szOutput = "= ( this_data ) / " & szA
                Else
                    szInput = ""
                    szOutput = ""
                End If
                
                Select Case Me.cbTypeIO.ListIndex
                Case DEVIO_INPUT
                    Me.TextEquation(ID_EQUATION_I).Text = szInput
                    Me.TextEquation(ID_EQUATION_O).Text = ""
                    Me.TextEquation(ID_EQUATION_I).Locked = False
                Case DEVIO_OUTPUT
                    Me.TextEquation(ID_EQUATION_I).Text = ""
                    Me.TextEquation(ID_EQUATION_O).Text = szOutput
                    Me.TextEquation(ID_EQUATION_O).Locked = False
                Case DEVIO_INPUT_OUTPUT
                    Me.TextEquation(ID_EQUATION_I).Text = szInput
                    Me.TextEquation(ID_EQUATION_O).Text = szOutput
                    Me.TextEquation(ID_EQUATION_I).Locked = False
                    Me.TextEquation(ID_EQUATION_O).Locked = False
                Case Else
                    Me.TextEquation(ID_EQUATION_I).Text = ""
                    Me.TextEquation(ID_EQUATION_O).Text = ""
                    Me.TextEquation(ID_EQUATION_I).Locked = False
                    Me.TextEquation(ID_EQUATION_O).Locked = False
                End Select
            Else
                CheckMinMax = CheckMinMax = LoadResString(1019)
            End If
        Else
            Me.TextEquation(ID_EQUATION_I).Text = ""
            Me.TextEquation(ID_EQUATION_O).Text = ""
            Me.TextEquation(ID_EQUATION_I).Locked = False
            Me.TextEquation(ID_EQUATION_O).Locked = False
            Call MsgBox(LoadResString(1025), vbInformation, "")
        End If
    Else
        CheckMinMax = LoadResString(1019)
    End If

End Function

Private Function CheckData() As Boolean
Dim szMessage As String
Dim szReq As String
Dim rs As Recordset

    'init
    CheckData = True
    szMessage = ""
    
    'pour la verif des min/max, un des 4 remplis suffit a realiser l'action
    If Me.TextEmax.Text <> "" Or Me.TextPmin.Text <> "" Or Me.TextPmax.Text <> "" Then
        szMessage = CheckMinMax()
    End If
    
    If szMessage = "" Then
        'verification
        If Me.TextMnemo.Text = "" Then
            szMessage = szMessage & Chr(13) & DllLoadResString(1021)
        End If
        
        Select Case Me.cbBloc.ListIndex
        Case COMBO_NO_SELECTION
            szMessage = szMessage & Chr(13) & DllLoadResString(1023)
            
        Case COMBO_NO_BLOC
            'donnee simple ModBus
            If Me.TextAddress.Text = "" Then
                szMessage = szMessage & Chr(13) & DllLoadResString(1030)
            End If
            
        Case Else
            szReq = SELECTFROM & sSofbus.szTableBloc & WHERE & _
                    COL_BLOC_ADDRESS & " = " & CH_2COTES & sDataWork.sBlocSelectionIHM(Me.cbBloc.ListIndex - 1).szAddress & CH_2COTES
            Set rs = sDBActiveX.dbActiveX.OpenRecordset(szReq)
            
            If rsCount(rs) > 0 Then
                'bloc SofBus
                If Me.cbData.ListIndex = COMBO_NO_SELECTION Then
                    szMessage = szMessage & Chr(13) & DllLoadResString(1024)
                Else
                    szReq = SELECTFROM & TDB_DATA_L & WHERE & _
                            COL_DATA_ID & CStr(Me.cbEquipment.ListIndex) & " = " & Me.cbData.ListIndex & ET & _
                            COL_DATA_BLOCK & " = " & rs(COL_BLOC_ID) & ET & _
                            COL_DATA_IO & " = " & sDataWork.usIOType
                    Set rs = sDBActiveX.dbActiveX.OpenRecordset(szReq)
                    
                    If rsCount(rs) = 1 Then
                        If IsNull(rs(COL_DATA_MAX)) = False Then
                            If CheckDecimalText(Me.TextAddress.Text) = False Then
                                szMessage = szMessage & Chr(13) & DllLoadResString(1031)
                            Else
                                Me.TextAddress.Text = CLng(Me.TextAddress.Text)
                        
                                If CLng(Me.TextAddress.Text) < 1 Or CLng(Me.TextAddress.Text) > rs(COL_DATA_MAX) Then
                                    szMessage = szMessage & Chr(13) & DllLoadResString(1032) & rs(COL_DATA_MAX)
                                End If
                            End If
                        End If
                    End If
                End If
            Else
                'bloc ModBus
                If Me.TextAddress.Text = "" Then
                    szMessage = szMessage & Chr(13) & DllLoadResString(1030)
                End If
            End If
            
        End Select
        
        If CheckDecimalText(Me.TextPeriode.Text) = False Then
            szMessage = szMessage & Chr(13) & DllLoadResString(1022)
        Else
            Me.TextPeriode.Text = CLng(Me.TextPeriode.Text)
        End If
        
        If Me.cbFormat.ListIndex = COMBO_NO_SELECTION Then
            szMessage = szMessage & Chr(13) & DllLoadResString(1027)
        End If
        
        If CheckDecimalText(Me.TextElement.Text) = False Then
            szMessage = szMessage & Chr(13) & DllLoadResString(1026)
        Else
            Me.TextElement.Text = CLng(Me.TextElement.Text)
        End If
        
        'affichage message d'erreur + retour
        If szMessage <> "" Then
            Call MsgBox(szMessage, vbExclamation, DllLoadResString(1020))
            CheckData = False
        End If
    Else
        Call MsgBox(szMessage, vbExclamation, DllLoadResString(1020))
        CheckData = False
    End If
    
End Function

