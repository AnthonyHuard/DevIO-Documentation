VERSION 5.00
Begin VB.Form FormDevioAxData 
   BorderStyle     =   1  'Fixed Single
   Caption         =   "FormDevioSofBusPLData"
   ClientHeight    =   8655
   ClientLeft      =   45
   ClientTop       =   435
   ClientWidth     =   7575
   Icon            =   "FormDevioNapBusData.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   ScaleHeight     =   8655
   ScaleWidth      =   7575
   StartUpPosition =   1  'CenterOwner
   Tag             =   "1000"
   Begin VB.OptionButton OptionUnsollicited 
      Caption         =   ".Historique non sollicité"
      Height          =   195
      Left            =   240
      TabIndex        =   59
      Tag             =   "1052"
      Top             =   4800
      Width           =   2055
   End
   Begin VB.Frame FrameUnsollicited 
      Enabled         =   0   'False
      Height          =   855
      Left            =   240
      TabIndex        =   54
      Top             =   4800
      Width           =   5295
      Begin VB.TextBox TextChannel 
         Alignment       =   1  'Right Justify
         Height          =   285
         Left            =   4440
         TabIndex        =   58
         Text            =   "TextChannel"
         Top             =   360
         Width           =   495
      End
      Begin VB.ComboBox ComboUAT 
         Height          =   315
         Left            =   840
         Style           =   2  'Dropdown List
         TabIndex        =   55
         Top             =   360
         Width           =   1815
      End
      Begin VB.Label Label5 
         Caption         =   "Voie alarme :."
         Height          =   255
         Left            =   3240
         TabIndex        =   57
         Tag             =   "1054"
         Top             =   360
         Width           =   1215
      End
      Begin VB.Label Label3 
         Caption         =   "Type.:."
         Height          =   255
         Left            =   240
         TabIndex        =   56
         Tag             =   "1053"
         Top             =   360
         Width           =   615
      End
   End
   Begin VB.CheckBox CheckCA 
      Caption         =   ".Alarmes converties"
      Height          =   375
      Left            =   5880
      TabIndex        =   53
      Tag             =   "1028"
      Top             =   5880
      Width           =   1215
   End
   Begin VB.CheckBox CheckBI 
      Caption         =   ".Booléen inversé"
      Height          =   375
      Left            =   4440
      TabIndex        =   52
      Tag             =   "1025"
      Top             =   5880
      Width           =   1215
   End
   Begin VB.OptionButton OptionHisto 
      Caption         =   ".Historique"
      Height          =   255
      Left            =   240
      TabIndex        =   51
      Tag             =   "1050"
      Top             =   3360
      Width           =   2055
   End
   Begin VB.Frame FrameHisto 
      Enabled         =   0   'False
      Height          =   1215
      Left            =   240
      TabIndex        =   48
      Top             =   3360
      Width           =   5295
      Begin VB.TextBox TextHVI 
         Alignment       =   1  'Right Justify
         Height          =   285
         Left            =   4440
         TabIndex        =   61
         Text            =   "TextHVI"
         Top             =   840
         Width           =   495
      End
      Begin VB.TextBox TextHisto 
         Height          =   285
         Left            =   1440
         TabIndex        =   50
         Text            =   "TextHisto"
         Top             =   360
         Width           =   3495
      End
      Begin VB.Label Label9 
         Alignment       =   1  'Right Justify
         Caption         =   "Numéro de colonne contenant la valeur de la variable.: "
         Height          =   255
         Left            =   240
         TabIndex        =   60
         Tag             =   "1058"
         Top             =   840
         Width           =   4095
      End
      Begin VB.Label Label2 
         Caption         =   "Nom variable.:."
         Height          =   255
         Left            =   240
         TabIndex        =   49
         Tag             =   "1051"
         Top             =   360
         Width           =   1215
      End
   End
   Begin VB.OptionButton OptionAlarm 
      Caption         =   ".Alarme"
      Height          =   255
      Left            =   240
      TabIndex        =   45
      Tag             =   "1017"
      Top             =   8760
      Width           =   2055
   End
   Begin VB.OptionButton OptionData 
      Caption         =   ".Adressage donnée"
      Height          =   255
      Left            =   240
      TabIndex        =   44
      Tag             =   "1011"
      Top             =   1800
      Width           =   2055
   End
   Begin VB.Frame FrameAlarm 
      Enabled         =   0   'False
      Height          =   855
      Left            =   240
      TabIndex        =   40
      Top             =   8760
      Width           =   7095
      Begin VB.TextBox TextAlarm 
         Alignment       =   1  'Right Justify
         Height          =   285
         Left            =   2160
         TabIndex        =   47
         Text            =   "TextAlarm"
         Top             =   360
         Width           =   615
      End
      Begin VB.ComboBox cbParam 
         Height          =   315
         Left            =   3960
         Style           =   2  'Dropdown List
         TabIndex        =   43
         Top             =   360
         Width           =   2895
      End
      Begin VB.ComboBox cbAlarm 
         Height          =   315
         Left            =   240
         Style           =   2  'Dropdown List
         TabIndex        =   41
         Top             =   360
         Width           =   975
      End
      Begin VB.Label LabelAlarm 
         Alignment       =   1  'Right Justify
         Caption         =   "N°.:."
         Height          =   255
         Left            =   1680
         TabIndex        =   46
         Tag             =   "1038"
         Top             =   360
         Width           =   375
      End
      Begin VB.Label Label1 
         Alignment       =   1  'Right Justify
         Caption         =   "Type.:."
         Height          =   255
         Left            =   3240
         TabIndex        =   42
         Tag             =   "1039"
         Top             =   360
         Width           =   615
      End
   End
   Begin VB.TextBox TextPeriode 
      Alignment       =   1  'Right Justify
      Height          =   285
      Left            =   6360
      TabIndex        =   37
      Text            =   "TextPeriode"
      Top             =   1320
      Width           =   735
   End
   Begin VB.ComboBox cbEquipment 
      Enabled         =   0   'False
      Height          =   315
      Left            =   5880
      Style           =   2  'Dropdown List
      TabIndex        =   35
      Top             =   3720
      Width           =   1335
   End
   Begin VB.Frame FrameData 
      Enabled         =   0   'False
      Height          =   1335
      Left            =   240
      TabIndex        =   24
      Top             =   1800
      Width           =   7095
      Begin VB.TextBox TextTi 
         Alignment       =   1  'Right Justify
         Enabled         =   0   'False
         Height          =   285
         Left            =   2160
         TabIndex        =   29
         Text            =   "TextTi"
         Top             =   840
         Width           =   495
      End
      Begin VB.TextBox TextCi 
         Alignment       =   1  'Right Justify
         Height          =   285
         Left            =   3960
         TabIndex        =   28
         Text            =   "TextCi"
         Top             =   360
         Width           =   495
      End
      Begin VB.ComboBox cbType 
         Height          =   315
         Left            =   3960
         Style           =   2  'Dropdown List
         TabIndex        =   27
         Top             =   840
         Width           =   1935
      End
      Begin VB.TextBox TextLi 
         Alignment       =   1  'Right Justify
         Height          =   285
         Left            =   6360
         TabIndex        =   26
         Text            =   "TextLi"
         Top             =   360
         Width           =   495
      End
      Begin VB.ComboBox cbTable 
         Height          =   315
         Left            =   960
         Style           =   2  'Dropdown List
         TabIndex        =   25
         Top             =   360
         Width           =   1695
      End
      Begin VB.Label LabelCi 
         Alignment       =   1  'Right Justify
         Caption         =   "Colonne.:."
         Height          =   255
         Left            =   3000
         TabIndex        =   34
         Tag             =   "1014"
         Top             =   360
         Width           =   855
      End
      Begin VB.Label LabelType 
         Alignment       =   1  'Right Justify
         Caption         =   "Type.:."
         Height          =   255
         Left            =   3240
         TabIndex        =   33
         Tag             =   "1015"
         Top             =   840
         Width           =   615
      End
      Begin VB.Label LabelTi 
         Alignment       =   1  'Right Justify
         Caption         =   "Numéro table.:."
         Enabled         =   0   'False
         Height          =   255
         Left            =   720
         TabIndex        =   32
         Tag             =   "1013"
         Top             =   840
         Width           =   1335
      End
      Begin VB.Label LabelLi 
         Alignment       =   1  'Right Justify
         Caption         =   "Ligne.:."
         Height          =   255
         Left            =   5640
         TabIndex        =   31
         Tag             =   "1016"
         Top             =   360
         Width           =   615
      End
      Begin VB.Label LabelTable 
         Caption         =   "Table.:."
         Height          =   255
         Left            =   240
         TabIndex        =   30
         Tag             =   "1012"
         Top             =   360
         Width           =   615
      End
   End
   Begin VB.Frame FrameEquation 
      Caption         =   "FrameEquation"
      Height          =   1335
      Left            =   240
      TabIndex        =   15
      Tag             =   "1019"
      Top             =   6360
      Width           =   7095
      Begin VB.CommandButton cmdData 
         Caption         =   "Donnée."
         Height          =   255
         Index           =   2
         Left            =   6120
         TabIndex        =   21
         Tag             =   "1018"
         Top             =   600
         Visible         =   0   'False
         Width           =   735
      End
      Begin VB.OptionButton OptionEquation 
         Height          =   255
         Index           =   2
         Left            =   5760
         TabIndex        =   20
         TabStop         =   0   'False
         Top             =   840
         Visible         =   0   'False
         Width           =   255
      End
      Begin VB.OptionButton OptionEquation 
         Height          =   255
         Index           =   1
         Left            =   5760
         TabIndex        =   19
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
         TabIndex        =   18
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
         TabIndex        =   17
         Text            =   "TextEquation"
         Top             =   840
         Width           =   4455
      End
      Begin VB.CommandButton cmdData 
         Caption         =   "Donnée."
         Height          =   255
         Index           =   1
         Left            =   6120
         TabIndex        =   16
         Tag             =   "1018"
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
         TabIndex        =   23
         Tag             =   "1008"
         Top             =   360
         Width           =   855
      End
      Begin VB.Label LabelEquation 
         Caption         =   "Sortie.:"
         Enabled         =   0   'False
         Height          =   255
         Index           =   2
         Left            =   240
         TabIndex        =   22
         Tag             =   "1009"
         Top             =   840
         Width           =   855
      End
   End
   Begin VB.TextBox TextElement 
      Alignment       =   1  'Right Justify
      Enabled         =   0   'False
      Height          =   285
      Left            =   2280
      TabIndex        =   13
      Text            =   "TextElement"
      Top             =   5880
      Width           =   615
   End
   Begin VB.ComboBox cbFormat 
      Height          =   315
      Left            =   1200
      Style           =   2  'Dropdown List
      TabIndex        =   11
      Top             =   5880
      Width           =   1095
   End
   Begin VB.ComboBox cbTypeIO 
      Enabled         =   0   'False
      Height          =   315
      Left            =   6000
      Style           =   2  'Dropdown List
      TabIndex        =   9
      TabStop         =   0   'False
      Top             =   360
      Width           =   1335
   End
   Begin VB.ComboBox cbBloc 
      Height          =   315
      Left            =   1440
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
      Top             =   8160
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
      Top             =   8160
      Width           =   1335
   End
   Begin VB.CommandButton CmdOK 
      Caption         =   ".Valider"
      Height          =   375
      Left            =   4440
      TabIndex        =   0
      Tag             =   "2"
      Top             =   8160
      Width           =   1335
   End
   Begin VB.Label Label6 
      AutoSize        =   -1  'True
      Caption         =   " (ms)"
      Height          =   195
      Left            =   7080
      TabIndex        =   39
      Top             =   1440
      Width           =   330
   End
   Begin VB.Label Label4 
      Caption         =   "Périodicité.:."
      Height          =   255
      Left            =   5160
      TabIndex        =   38
      Tag             =   "1003"
      Top             =   1320
      Width           =   975
   End
   Begin VB.Label LabelFamily 
      Alignment       =   1  'Right Justify
      Caption         =   "Type d'équipement.:."
      Height          =   255
      Left            =   5760
      TabIndex        =   36
      Tag             =   "1304"
      Top             =   3480
      Width           =   1575
   End
   Begin VB.Image Image1 
      Height          =   555
      Left            =   120
      Picture         =   "FormDevioNapBusData.frx":014A
      Stretch         =   -1  'True
      Top             =   7920
      Width           =   930
   End
   Begin VB.Label LabelElement 
      Caption         =   ".élément(s)"
      Enabled         =   0   'False
      Height          =   255
      Left            =   2880
      TabIndex        =   14
      Tag             =   "1007"
      Top             =   6000
      Width           =   855
   End
   Begin VB.Label LabelFormat 
      Caption         =   "Format.:."
      Height          =   255
      Left            =   240
      TabIndex        =   12
      Tag             =   "1006"
      Top             =   5880
      Width           =   735
   End
   Begin VB.Line Line1 
      X1              =   120
      X2              =   7440
      Y1              =   7920
      Y2              =   7920
   End
   Begin VB.Label Label10 
      Caption         =   "Type ES.:."
      Height          =   255
      Left            =   5160
      TabIndex        =   10
      Tag             =   "1002"
      Top             =   360
      Width           =   855
   End
   Begin VB.Label Label11 
      Caption         =   "Bloc.:."
      Height          =   255
      Left            =   240
      TabIndex        =   7
      Tag             =   "1005"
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
Attribute VB_Name = "FormDevioAxData"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit


Dim sFileEquipment As S_NAPBUS_PARAM_EQPT_FILE

Dim bOK As Boolean

Dim iBlocClic As Integer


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
    
End Sub

Private Sub cbBloc_Click()
Dim szTi As String
Dim szCi As String
Dim szLi As String
Dim szCT As String
Dim iCT As Integer
Dim iBI As Integer
Dim iCA As Integer

    If Me.cbBloc.ListIndex <> COMBO_NO_SELECTION Then
        'si changement
        If iBlocClic <> Me.cbBloc.ListIndex Then
            szTi = sFileEquipment.szTi
            szCi = sFileEquipment.szCi
            szLi = sFileEquipment.szLi
            szCT = sFileEquipment.szCT
            
            iCT = MAX_SHORT
            If IsNumeric(szCT) = True Then
                iCT = CInt(szCT)
            End If
            
            If Me.cbBloc.ListIndex <> COMBO_NO_BLOC Then
                Me.TextPeriode.Enabled = False
                Me.TextPeriode.Text = sDataWork.sBlocSelectionIHM(Me.cbBloc.ListIndex - 1).ulPeriode
                
                If sDataWork.sBlocSelectionIHM(Me.cbBloc.ListIndex - 1).szAddress = ARG_BLOC_NO_ADDRESS Then
                    Me.OptionData.Value = False
                    Me.OptionData.Enabled = False
                    Me.FrameData.Enabled = False
                    Me.OptionAlarm.Enabled = True
                    Me.OptionHisto.Enabled = True
                    Me.OptionUnsollicited.Enabled = True
                    Me.CheckCA.Enabled = True
                Else
                    iCT = LoadParamBlockAndData(sDataWork.sBlocSelectionIHM(Me.cbBloc.ListIndex - 1).szParameters, szCT, iBI, iCA)
                    Me.cbTable.ListIndex = LoadAddressBlockAndData(sDataWork.sBlocSelectionIHM(Me.cbBloc.ListIndex - 1).szAddress, szTi, szCi, szLi, Me.cbEquipment.ListIndex, iCT)
                    
                    Me.OptionData.Value = True
                    Me.OptionAlarm.Enabled = False
                    Me.OptionHisto.Enabled = False
                    Me.OptionUnsollicited.Enabled = False
                    
                    Me.CheckBI.Value = iBI
                    Me.CheckCA.Value = iCA
                End If
                
                sAdvanceWork.bSnmpEnable = EnableCheckSNMP(G_dbProject, sDataWork.usIDEq, CLng(sDataWork.sBlocSelectionIHM(Me.cbBloc.ListIndex - 1).usID))
                If sAdvanceWork.bSnmpEnable = False And sAdvanceWork.bSnmp = True Then
                    sAdvanceWork.bSnmp = False
                End If

            Else
                Me.cbTable.ListIndex = LoadAddressBlockAndData("", szTi, szCi, szLi, Me.cbEquipment.ListIndex, iCT)
                Me.TextPeriode.Enabled = True
                
                Me.OptionAlarm.Enabled = CheckOptionAlarmEnabled(COL_EQPT_ALARM)
                Me.OptionHisto.Enabled = CheckOptionHistoEnabled
                Me.OptionUnsollicited.Enabled = CheckOptionAlarmEnabled(COL_EQPT_UNSOLLICITED)
                
                sAdvanceWork.bSnmpEnable = EnableCheckSNMP(G_dbProject, sDataWork.usIDEq)
            End If
            
            Me.TextTi.Text = szTi
            Me.TextCi.Text = szCi
            Me.TextLi.Text = szLi
            Me.cbType.ListIndex = LoadComboTypeNapBus(Me.cbType, iCT)
            
            'blocage des parametres fixes par le bloc
            If Me.cbBloc.ListIndex <> COMBO_NO_BLOC Then
                If Me.FrameData.Enabled = True Then
                    If Me.cbTable.ListIndex = IDX_NAPBUS_NOTABLE Or Me.cbTable.ListIndex = COMBO_NO_SELECTION Then
                        If Me.TextTi.Text <> sFileEquipment.szTi Then
                            Me.cbTable.Enabled = False
                            Me.TextTi.Enabled = False
                        Else
                            Me.cbTable.Enabled = True
                            Me.TextTi.Enabled = True
                        End If
                        If Me.TextCi.Text <> sFileEquipment.szCi Then
                            Me.TextCi.Enabled = False
                        Else
                            Me.TextCi.Enabled = True
                        End If
                        If iCT <> MAX_SHORT Then
                            Me.cbType.Enabled = False
                        Else
                            Me.cbType.Enabled = True
                        End If
                    Else
                        Me.TextTi.Enabled = False
                        Me.TextCi.Enabled = False
                        Me.cbType.Enabled = False
                        'la table est imposee par le bloc
                        Me.cbTable.Enabled = False
                    End If
                
                    If Me.TextLi.Text <> sFileEquipment.szLi Then
                        Me.TextLi.Enabled = False
                    Else
                        Me.TextLi.Enabled = True
                    End If
                    
                    If Me.CheckBI.Value = Checked Or Me.CheckCA.Value = Checked Then
                        Me.CheckBI.Enabled = False
                    Else
                        Me.CheckBI.Enabled = True
                    End If
                    Me.CheckCA.Enabled = Me.CheckBI.Enabled
                End If
            Else
                Me.cbTable.Enabled = True
                
                If Me.cbTable.ListIndex = IDX_NAPBUS_NOTABLE Or Me.cbTable.ListIndex = COMBO_NO_SELECTION Then
                    Me.TextTi.Enabled = True
                    Me.TextCi.Enabled = True
                    Me.cbType.Enabled = True
                Else
                    Me.TextTi.Enabled = False
                    Me.TextCi.Enabled = False
                    Me.cbType.Enabled = False
                End If
                
                Me.TextLi.Enabled = True
                
                Me.CheckBI.Enabled = True
                Me.CheckCA.Enabled = True

            End If
            
            Me.LabelTi.Enabled = Me.TextTi.Enabled
            Me.LabelTable.Enabled = Me.cbTable.Enabled
            Me.LabelCi.Enabled = Me.TextCi.Enabled
            Me.LabelLi.Enabled = Me.TextLi.Enabled
            Me.LabelType.Enabled = Me.cbType.Enabled
        End If
        
        iBlocClic = Me.cbBloc.ListIndex
    End If
    
End Sub

Private Sub cbFormat_Click()
Dim bElements As Boolean
    
    bElements = False
    
    If Me.cbFormat.ListIndex = IDX_CHAR Or Me.cbFormat.ListIndex = IDX_UCHAR Then
        If Me.OptionData.Value = True Or Me.OptionHisto.Value = True Or Me.OptionUnsollicited.Value = True Then
            Me.TextElement.Enabled = True
        Else
            Me.TextElement.Enabled = False
            Me.TextElement.Text = SIMPLE_ELEMENT
        End If
    Else
        Me.TextElement.Enabled = False
        Me.TextElement.Text = SIMPLE_ELEMENT
    End If
    
    If Me.cbFormat.ListIndex = IDX_BOOL Then
        'Me.CheckBI.Enabled = True
    Else
        'Me.CheckBI.Enabled = False
        'Me.CheckBI.Value = Unchecked
    End If
    
    Me.LabelElement.Enabled = Me.TextElement.Enabled
    
End Sub

Private Sub cbType_Click()
Dim szReq As String
Dim rs As Recordset

    'selection auto du format si pas de selection
    If Me.cbFormat.ListIndex = COMBO_NO_SELECTION Then
        szReq = SELECTFROM & TDB_TYPE_NAPBUS & WHERE & COL_TYPE_INDEX & " = " & Me.cbType.ListIndex
        Set rs = sDBActiveX.dbActiveX.OpenRecordset(szReq)
        
        If rsCount(rs) = 1 Then
            Me.cbFormat.ListIndex = rs(COL_TYPE_DEVIO)
        End If
        
    End If
    
End Sub

Private Sub cbParam_Click()
Dim szReq As String
Dim rs As Recordset

    If Me.cbParam.ListIndex <> COMBO_NO_SELECTION Then
        szReq = SELECTFROM & TDB_TYPE_ALARM & WHERE & COL_ALARM_INDEX & " = " & Me.cbParam.ListIndex
        Set rs = sDBActiveX.dbActiveX.OpenRecordset(szReq)
        
        If rsCount(rs) = 1 Then
            Me.cbFormat.ListIndex = rs(COL_ALARM_DEVIO)
        End If
    Else
        Me.cbFormat.ListIndex = COMBO_NO_SELECTION
    End If
    
End Sub

Private Sub ComboUAT_Click()
Dim szReq As String
Dim rs As Recordset

    If Me.ComboUAT.ListIndex <> COMBO_NO_SELECTION Then
        szReq = SELECTFROM & TDB_TYPE_UNSOLLICITED & WHERE & COL_ALARM_INDEX & " = " & Me.ComboUAT.ListIndex
        Set rs = sDBActiveX.dbActiveX.OpenRecordset(szReq)
        
        If rsCount(rs) = 1 Then
            Me.cbFormat.ListIndex = rs(COL_ALARM_DEVIO)
        End If
    Else
        Me.cbFormat.ListIndex = COMBO_NO_SELECTION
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

Private Sub OptionData_Click()
    If Me.OptionData.Value = True Then
        Me.FrameData.Enabled = True
        Me.FrameAlarm.Enabled = False
        Me.FrameHisto.Enabled = False
        Me.FrameUnsollicited.Enabled = False
        
        Me.LabelFormat.Enabled = True
        Me.cbFormat.Enabled = True
        Call cbType_Click
        Call cbFormat_Click
        
        Me.CheckBI.Enabled = True
    End If
End Sub

Private Sub OptionAlarm_Click()
    If Me.OptionAlarm.Value = True Then
        Me.FrameData.Enabled = False
        Me.FrameAlarm.Enabled = True
        Me.FrameHisto.Enabled = False
        Me.FrameUnsollicited.Enabled = False
        
        Me.LabelFormat.Enabled = False
        Me.cbFormat.Enabled = False
        Me.TextElement.Enabled = False
        Me.LabelElement.Enabled = False
        Call cbParam_Click
    End If
End Sub

Private Sub OptionHisto_Click()
    If Me.OptionHisto.Value = True Then
        Me.FrameAlarm.Enabled = False
        Me.FrameData.Enabled = False
        Me.FrameHisto.Enabled = True
        Me.FrameUnsollicited.Enabled = False
        
        Me.LabelFormat.Enabled = True
        Me.cbFormat.Enabled = True
        Call cbFormat_Click
        
        Me.CheckBI.Enabled = False
    End If
End Sub

Private Sub OptionUnsollicited_Click()
    If Me.OptionUnsollicited.Value = True Then
        Me.FrameAlarm.Enabled = False
        Me.FrameData.Enabled = False
        Me.FrameHisto.Enabled = False
        Me.FrameUnsollicited.Enabled = True
        
        Me.LabelFormat.Enabled = True
        Me.cbFormat.Enabled = True
        Call cbFormat_Click
        
        Me.CheckBI.Enabled = False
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

Private Sub TextPeriode_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextPeriode, KeyAscii)
End Sub

Private Sub TextElement_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextElement, KeyAscii)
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

Private Sub TextAlarm_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextAlarm, KeyAscii)
End Sub

Private Sub TextChannel_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextChannel, KeyAscii)
End Sub

Private Sub TextHVI_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextHVI, KeyAscii)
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
        Else
            sDataWork.usIDBloc = sDataWork.sBlocSelectionIHM(Me.cbBloc.ListIndex - 1).usID
        End If
        
        If Me.OptionData.Value = True Then
            sDataWork.szAdresse = SaveAddressBlockAndData(sFileEquipment, Me.TextTi, Me.TextCi, Me.TextLi, Me.cbTable.Enabled)
            sDataWork.szParameter = SaveParamBlockAndData(sFileEquipment, Me.cbType, Me.cbTable.Enabled, Me.CheckBI, Me.CheckCA)
        Else
            sDataWork.szAdresse = ""
            sDataWork.szParameter = ""
            
            If Me.OptionHisto.Value = True Then
                If InStr(1, Me.TextHisto.Text, " ", vbTextCompare) Then
                    If Left(Me.TextHisto.Text, 1) <> CH_2COTES Then
                        Me.TextHisto.Text = CH_2COTES & Me.TextHisto.Text
                    End If
                End If
                
                If Left(Me.TextHisto.Text, 1) = CH_2COTES And Right(Me.TextHisto.Text, 1) <> CH_2COTES Then
                    Me.TextHisto.Text = Me.TextHisto.Text & CH_2COTES
                End If
                If Left(Me.TextHisto.Text, 1) <> CH_2COTES And Right(Me.TextHisto.Text, 1) = CH_2COTES Then
                    Me.TextHisto.Text = CH_2COTES & Me.TextHisto.Text
                End If
                
                sDataWork.szAdresse = ARG_DATA_HISTO & " " & Me.TextHisto.Text
                If Me.TextHVI.Text <> "" Then
                    sDataWork.szAdresse = sDataWork.szAdresse & " " & ARG_VALUE_HI & " " & Me.TextHVI.Text
                End If
                
                If Me.CheckCA.Value = Checked Then
                    sDataWork.szAdresse = sDataWork.szAdresse & " " & ARG_CONVERT_ALARM
                End If
                
            ElseIf Me.OptionUnsollicited.Value = True Then
                szReq = SELECTFROM & TDB_TYPE_UNSOLLICITED & WHERE & COL_ALARM_INDEX & " = " & Me.ComboUAT.ListIndex
                Set rs = sDBActiveX.dbActiveX.OpenRecordset(szReq)
                
                If rsCount(rs) = 1 Then
                    sDataWork.szAdresse = ARG_UA_TYPE & " " & rs(COL_ALARM_PARAM) & " " & ARG_UA_NUMBER & " " & Me.TextChannel.Text
                End If
                
                If Me.CheckCA.Value = Checked Then
                    sDataWork.szAdresse = sDataWork.szAdresse & " " & ARG_CONVERT_ALARM
                End If
            Else
                szReq = SELECTFROM & TDB_TABLE_ALARM & WHERE & COL_ALARM_ID & " = " & Me.cbAlarm.ListIndex
                Set rs = sDBActiveX.dbActiveX.OpenRecordset(szReq)
                
                If rsCount(rs) = 1 Then
                    sDataWork.szAdresse = rs(COL_ALARM_ADDRESS) & CH_SPACE & Me.TextAlarm.Text
                End If
                
                szReq = SELECTFROM & TDB_TYPE_ALARM & WHERE & COL_ALARM_INDEX & " = " & Me.cbParam.ListIndex
                Set rs = sDBActiveX.dbActiveX.OpenRecordset(szReq)
                
                If rsCount(rs) = 1 Then
                    sDataWork.szParameter = ARG_PARAM_DATA_ALARM & rs(COL_ALARM_PARAM)
                End If
            End If
        End If
        
        sDataWork.usNbElt = Me.TextElement.Text
        
        Select Case Me.cbFormat.ListIndex
            Case IDX_BOOL
                sDataWork.usTypeDonnees = DEVIO_DATA_BOOL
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
Dim szTi As String
Dim szCi As String
Dim szLi As String
Dim szCT As String
Dim iCT As Integer
Dim szReq As String
Dim rs As Recordset
Dim iCount As Integer
Dim iIndex As Integer
Dim iBI As Integer
Dim iCA As Integer

    'libelles
    DllLoadResStrings Me
    
    'init
    bOK = False
    iBlocClic = COMBO_NO_SELECTION
    
    'tabulations: ordonancement dans le meme ordre que les lignes
    byTab = 0
    Me.TextMnemo.TabIndex = TabIndex(byTab)
    Me.TextDescription.TabIndex = TabIndex(byTab)
    Me.cbBloc.TabIndex = TabIndex(byTab)
    Me.TextPeriode.TabIndex = TabIndex(byTab)
    Me.OptionData.TabIndex = TabIndex(byTab)
    Me.cbTable.TabIndex = TabIndex(byTab)
    Me.TextTi.TabIndex = TabIndex(byTab)
    Me.TextCi.TabIndex = TabIndex(byTab)
    Me.cbType.TabIndex = TabIndex(byTab)
    Me.TextLi.TabIndex = TabIndex(byTab)
    Me.OptionAlarm.TabIndex = TabIndex(byTab)
    Me.cbAlarm.TabIndex = TabIndex(byTab)
    Me.TextAlarm.TabIndex = TabIndex(byTab)
    Me.cbParam.TabIndex = TabIndex(byTab)
    Me.OptionHisto.TabIndex = TabIndex(byTab)
    Me.TextHisto.TabIndex = TabIndex(byTab)
    Me.TextHVI.TabIndex = TabIndex(byTab)
    Me.OptionUnsollicited.TabIndex = TabIndex(byTab)
    Me.ComboUAT.TabIndex = TabIndex(byTab)
    Me.TextChannel.TabIndex = TabIndex(byTab)
    Me.cbFormat.TabIndex = TabIndex(byTab)
    Me.TextElement.TabIndex = TabIndex(byTab)
    Me.CheckBI.TabIndex = TabIndex(byTab)
    Me.CheckCA.TabIndex = TabIndex(byTab)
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
    Me.TextTi.MaxLength = LEN_NAPBUS_PARAM_NUMBER
    Me.TextCi.MaxLength = LEN_NAPBUS_PARAM_NUMBER
    Me.TextLi.MaxLength = LEN_NAPBUS_PARAM_NUMBER
    Me.TextAlarm.MaxLength = Len(CStr(MAX_USHORT)) - 1
    Me.TextHisto.MaxLength = DEVIO_LEN_OBJECT_NAME
    Me.TextChannel.MaxLength = LEN_NAPBUS_PARAM_NUMBER
    Me.TextHVI.MaxLength = LEN_NAPBUS_PARAM_NUMBER
    
    Me.TextTi.Text = ""
    Me.TextCi.Text = ""
    Me.TextLi.Text = ""
    Me.TextAlarm.Text = ""
    Me.TextHisto.Text = ""
    Me.TextChannel.Text = ""
    Me.TextHVI.Text = ""
    
    'Type IO
    Me.cbTypeIO.ListIndex = LoadComboIO(Me.cbTypeIO, sDataWork.usIOType)
    
    'accessibilite des equations selon le type IO
    Me.LabelEquation(ID_EQUATION_I).Enabled = EquationEnabledIn(sDataWork.usIOType, Me.TextEquation(ID_EQUATION_I), Me.OptionEquation(ID_EQUATION_I))
    Me.LabelEquation(ID_EQUATION_O).Enabled = EquationEnabledOut(sDataWork.usIOType, Me.TextEquation(ID_EQUATION_O), Me.OptionEquation(ID_EQUATION_O))
    
    'chargement combo equipement, avec selection
    Call LoadParamEquipment(sCommonWork.szParametersEqpt, szFamily)
    Me.cbEquipment.ListIndex = LoadComboEquipment(Me.cbEquipment, szFamily)
    
    'combos pour alarme
    Me.cbAlarm.Clear
    szReq = SELECTFROM & TDB_TABLE_ALARM & ORDERBY & COL_ALARM_ID
    Set rs = sDBActiveX.dbActiveX.OpenRecordset(szReq)
    iCount = rsCount(rs)
    
    If iCount > 0 Then
        For iIndex = 1 To iCount
            Me.cbAlarm.AddItem DllLoadResString(rs(COL_ALARM_MNEMO)), rs(COL_ALARM_ID)
            rs.MoveNext
        Next iIndex
    End If
    
    'chargement type alarme
    Me.cbParam.Clear
    szReq = SELECTFROM & TDB_TYPE_ALARM & ORDERBY & COL_ALARM_INDEX
    Set rs = sDBActiveX.dbActiveX.OpenRecordset(szReq)
    iCount = rsCount(rs)
    If iCount > 0 Then
        For iIndex = 1 To iCount
            Me.cbParam.AddItem DllLoadResString(rs(COL_ALARM_MNEMO)), rs(COL_ALARM_INDEX)
            rs.MoveNext
        Next iIndex
    End If
    
    'chargement type non sollicite
    Me.ComboUAT.Clear
    szReq = SELECTFROM & TDB_TYPE_UNSOLLICITED & ORDERBY & COL_ALARM_INDEX
    Set rs = sDBActiveX.dbActiveX.OpenRecordset(szReq)
    iCount = rsCount(rs)
    If iCount > 0 Then
        For iIndex = 1 To iCount
            Me.ComboUAT.AddItem DllLoadResString(rs(COL_ALARM_MNEMO)), rs(COL_ALARM_INDEX)
            rs.MoveNext
        Next iIndex
    End If
    
    If Me.cbEquipment.ListIndex <> COMBO_NO_SELECTION Then
        Me.OptionAlarm.Enabled = CheckOptionAlarmEnabled(COL_EQPT_ALARM)
        Me.OptionHisto.Enabled = CheckOptionHistoEnabled
        Me.OptionUnsollicited.Enabled = CheckOptionAlarmEnabled(COL_EQPT_UNSOLLICITED)
        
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
        
        Call ReadParamEquipmentFile(Me.cbEquipment.ListIndex, sFileEquipment)
        
        szTi = sFileEquipment.szTi
        szCi = sFileEquipment.szCi
        szLi = sFileEquipment.szLi
        szCT = sFileEquipment.szCT
        
        Me.TextTi.Text = szTi
        Me.TextCi.Text = szCi
        Me.TextLi.Text = szLi
        
        iCT = MAX_SHORT
        If IsNumeric(szCT) = True Then
            iCT = CInt(szCT)
        End If
        Me.cbType.ListIndex = LoadComboTypeNapBus(Me.cbType, iCT)
        
        'initialisation des donnees
        If sCommonWork.bNew = True Then
            Me.TextElement.Text = SIMPLE_ELEMENT
            Me.cbBloc.ListIndex = LoadComboBloc(COMBO_NO_BLOC)
            Me.TextPeriode.Text = INIT_NULL_VALUE
            
            sAdvanceWork.bSnmpEnable = EnableCheckSNMP(G_dbProject, sDataWork.usIDEq)
        Else
            Me.cbBloc.ListIndex = LoadComboBloc(sDataWork.usIDBloc)
            Me.TextPeriode.Text = sDataWork.ulPeriode
            
            szTi = Me.TextTi.Text
            szCi = Me.TextCi.Text
            szLi = Me.TextLi.Text
            
            szReq = SELECTFROM & TDB_TYPE_NAPBUS & WHERE & COL_TYPE_INDEX & " = " & Me.cbType.ListIndex
            Set rs = sDBActiveX.dbActiveX.OpenRecordset(szReq)
            
            If rsCount(rs) = 1 Then
                szCT = CStr(rs(COL_TYPE_NAPBUS))
            Else
                szCT = ""
            End If
            
            'si type Alarm
            If Mid(sDataWork.szParameter, 1, Len(ARG_PARAM_DATA_ALARM)) = ARG_PARAM_DATA_ALARM Then
                Me.OptionAlarm.Value = True
                
                szReq = SELECTFROM & TDB_TYPE_ALARM & WHERE & _
                        COL_ALARM_PARAM & " = " & CH_2COTES & Mid(sDataWork.szParameter, Len(ARG_PARAM_DATA_ALARM) + 1) & CH_2COTES
                Set rs = sDBActiveX.dbActiveX.OpenRecordset(szReq)
                
                If rsCount(rs) = 1 Then
                    Me.cbParam.ListIndex = rs(COL_ALARM_INDEX)
                End If
                
                Set rs = sDBActiveX.dbActiveX.OpenRecordset(TDB_TABLE_ALARM)
                iCount = rsCount(rs)
                
                If iCount > 0 Then
                    For iIndex = 1 To iCount
                        If Mid(sDataWork.szAdresse, 1, Len(rs(COL_ALARM_ADDRESS))) = rs(COL_ALARM_ADDRESS) Then
                            Me.cbAlarm.ListIndex = rs(COL_ALARM_ID)
                            Me.TextAlarm.Text = Mid(sDataWork.szAdresse, Len(rs(COL_ALARM_ADDRESS)) + Len(CH_SPACE) + 1)
                            Exit For
                        End If
                        rs.MoveNext
                    Next iIndex
                End If
            
            'si type Histo
            ElseIf InStr(1, sDataWork.szAdresse, ARG_DATA_HISTO, vbTextCompare) Then
                Me.OptionHisto.Value = True
                Call LoadAddressHisto(sDataWork.szAdresse)
                
            ElseIf InStr(1, sDataWork.szAdresse, ARG_UA_TYPE, vbTextCompare) Or InStr(1, sDataWork.szAdresse, ARG_UA_NUMBER, vbTextCompare) Then
                Me.OptionUnsollicited.Value = True
                Call LoadAddressUnsollicited(sDataWork.szAdresse)
            Else
                Me.OptionData.Value = True
                'si on s'attend a un type propre a la donnee
                iCT = LoadParamBlockAndData(sDataWork.szParameter, szCT, iBI, iCA)
                If Me.cbType.Enabled = True Then
                    Me.cbType.ListIndex = LoadComboTypeNapBus(Me.cbType, iCT)
                End If
                
                If Me.cbBloc.ListIndex > COMBO_NO_BLOC Then
                    Call LoadAddressBlockAndData(sDataWork.szAdresse, szTi, szCi, szLi, Me.cbEquipment.ListIndex, iCT)
                Else
                    Me.cbTable.ListIndex = LoadAddressBlockAndData(sDataWork.szAdresse, szTi, szCi, szLi, Me.cbEquipment.ListIndex, iCT)
                End If
                
                If Me.CheckBI.Enabled = True Then
                    Me.CheckBI.Value = iBI
                End If
                If Me.CheckCA.Enabled = True Then
                    Me.CheckCA.Value = iCA
                End If
                
                Me.TextTi.Text = szTi
                Me.TextCi.Text = szCi
                Me.TextLi.Text = szLi
            End If
            
            'type de donnee
            Select Case sDataWork.usTypeDonnees
                Case DEVIO_DATA_BOOL
                    Me.cbFormat.ListIndex = IDX_BOOL
                Case DEVIO_DATA_BYTE
                    Me.cbFormat.ListIndex = IDX_BYTE
                Case DEVIO_DATA_CHAR
                    Me.cbFormat.ListIndex = IDX_CHAR
                Case DEVIO_DATA_UCHAR
                    Me.cbFormat.ListIndex = IDX_UCHAR
                Case DEVIO_DATA_SHORT
                    Me.cbFormat.ListIndex = IDX_SHORT
                Case DEVIO_DATA_USHORT
                    Me.cbFormat.ListIndex = IDX_USHORT
                Case DEVIO_DATA_INT
                    Me.cbFormat.ListIndex = IDX_INT
                Case DEVIO_DATA_UINT
                    Me.cbFormat.ListIndex = IDX_UINT
                Case DEVIO_DATA_LONG
                    Me.cbFormat.ListIndex = IDX_LONG
                Case DEVIO_DATA_ULONG
                    Me.cbFormat.ListIndex = IDX_ULONG
                Case DEVIO_DATA_FLOAT
                    Me.cbFormat.ListIndex = IDX_FLOAT
                Case DEVIO_DATA_DOUBLE
                    Me.cbFormat.ListIndex = IDX_DOUBLE
                Case Else
                    Me.cbFormat.ListIndex = COMBO_NO_SELECTION
            End Select
            
            Me.TextElement.Text = sDataWork.usNbElt
            
        End If
        
        Me.TextMnemo.Text = sDataWork.szNom
        Me.TextDescription.Text = sDataWork.szDescription
        
        Me.TextEquation(ID_EQUATION_I).Text = sDataWork.szEquationInput
        If Mid(sDataWork.szEquationInput, 1, Len(EXT_PSD)) = EXT_PSD Then
            Me.TextEquation(ID_EQUATION_I).Locked = True
        End If
        
        Me.TextEquation(ID_EQUATION_O).Text = sDataWork.szEquationOutput
        If Mid(sDataWork.szEquationOutput, 1, Len(EXT_PSD)) = EXT_PSD Then
            Me.TextEquation(ID_EQUATION_O).Locked = True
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
        Me.TextElement.Text = SIMPLE_ELEMENT
        Me.TextEquation(ID_EQUATION_I).Text = ""
        Me.TextEquation(ID_EQUATION_O).Text = ""
        
        Me.OptionData.Enabled = False
        Me.OptionAlarm.Enabled = False
        Me.OptionHisto.Enabled = False
        Me.OptionUnsollicited.Enabled = False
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

Private Function CheckOptionAlarmEnabled(szColumn As String) As Boolean
Dim szReq As String
Dim rs As Recordset

    If Me.cbTypeIO.ListIndex <> DEVIO_OUTPUT Then
        szReq = SELECTFROM & TDB_EQPT & WHERE & COL_EQPT_INDEX & EQUAL & Me.cbEquipment.ListIndex
        Set rs = sDBActiveX.dbActiveX.OpenRecordset(szReq)
        Call rsCount(rs)
        
        CheckOptionAlarmEnabled = rs(szColumn)
    Else
        CheckOptionAlarmEnabled = False
    End If

End Function

Private Function CheckOptionHistoEnabled() As Boolean
Dim szReq As String
Dim rs As Recordset

    If Me.cbTypeIO.ListIndex <> DEVIO_OUTPUT Then
        CheckOptionHistoEnabled = True
    Else
        CheckOptionHistoEnabled = False
    End If

End Function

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

Private Sub LoadAddressHisto(szParam As String)
Dim iIndex As Integer
Dim szWord() As String
Dim iArg As Integer

    iArg = 0
    ReDim szWord(0)
    szWord(0) = szParam
    iArg = GetArgLineKeyword(szWord())
    
    For iIndex = 1 To iArg
        If UCase(szWord(iIndex)) = ARG_DATA_HISTO Then
            Me.TextHisto.Text = GetArgNextKeyword(szWord(), iIndex, iArg)
        ElseIf UCase(szWord(iIndex)) = ARG_VALUE_HI Then
            Me.TextHVI.Text = a2i(GetArgNextKeyword(szWord(), iIndex, iArg), Me.TextHVI.MaxLength)
        ElseIf UCase(szWord(iIndex)) = ARG_CONVERT_ALARM Then
            Me.CheckCA.Value = Checked
        End If
    Next iIndex

End Sub

Private Sub LoadAddressUnsollicited(szParam As String)
Dim iIndex As Integer
Dim szWord() As String
Dim iArg As Integer

Dim szReq As String
Dim rs As Recordset

    Me.ComboUAT.ListIndex = COMBO_NO_SELECTION
    
    iArg = 0
    ReDim szWord(0)
    szWord(0) = szParam
    iArg = GetArgLineKeyword(szWord())
    
    For iIndex = 1 To iArg
        If UCase(szWord(iIndex)) = ARG_UA_TYPE Then
            szReq = SELECTFROM & TDB_TYPE_UNSOLLICITED & WHERE & _
                    COL_ALARM_PARAM & ISLIKE & GetArgNextKeyword(szWord(), iIndex, iArg) & CH_2COTES
            Set rs = sDBActiveX.dbActiveX.OpenRecordset(szReq)
            If rsCount(rs) = 1 Then
                Me.ComboUAT.ListIndex = rs(COL_ALARM_INDEX)
            End If
        ElseIf UCase(szWord(iIndex)) = ARG_UA_NUMBER Then
            Me.TextChannel.Text = a2i(GetArgNextKeyword(szWord(), iIndex, iArg), Me.TextChannel.MaxLength)
        ElseIf UCase(szWord(iIndex)) = ARG_CONVERT_ALARM Then
            Me.CheckCA.Value = Checked
        End If
    Next iIndex

End Sub

Private Function CheckData() As Boolean
Dim szMessage As String
Dim szReq As String
Dim rs As Recordset
Dim vInstr As Variant

    'init
    CheckData = True
    szMessage = ""
    
    'verification
    If Me.TextMnemo.Text = "" Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1021)
    End If
    
    If Me.cbBloc.ListIndex = COMBO_NO_SELECTION Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1023)
    End If
    
    If Me.OptionData.Value = True Then
        If CheckTypeIO(Me.cbTypeIO.ListIndex, Me.cbEquipment.ListIndex, Me.cbTable.ListIndex) = False Then
            szMessage = szMessage & Chr(13) & DllLoadResString(1029)
        End If
    End If
    
    If Me.OptionData.Value = True Then
        If Me.TextTi.Text = "" Or Me.TextCi.Text = "" Or Me.TextLi.Text = "" _
        Or Me.cbType.ListIndex = COMBO_NO_SELECTION Or Me.cbType.ListIndex = IDX_NAPBUS_NOTYPE Then
            szMessage = szMessage & Chr(13) & DllLoadResString(1024)
        End If
        
    ElseIf Me.OptionAlarm.Value = True Then
        If CheckDecimalText(Me.TextAlarm.Text) = False Then
            szMessage = szMessage & Chr(13) & DllLoadResString(1031)
        Else
            Me.TextAlarm.Text = CLng(Me.TextAlarm.Text)
        End If
        
        If Me.cbParam.ListIndex = COMBO_NO_SELECTION Or Me.cbAlarm.ListIndex = COMBO_NO_SELECTION Then
            szMessage = szMessage & Chr(13) & DllLoadResString(1032)
        End If
        
    ElseIf Me.OptionHisto.Value = True Then
        If Me.TextHisto.Text = "" Then
            szMessage = szMessage & Chr(13) & DllLoadResString(1033)
        Else
            vInstr = InStr(2, Me.TextHisto.Text, CH_2COTES, vbTextCompare)
            If vInstr <> Len(Me.TextHisto.Text) Then
                If vInstr <> 0 Or (vInstr = 0 And Len(Me.TextHisto.Text) = 1) Then
                    szMessage = szMessage & Chr(13) & DllLoadResString(1059)
                End If
            Else
                If Len(Me.TextHisto.Text) = 2 Then
                    szMessage = szMessage & Chr(13) & DllLoadResString(1059)
                End If
            End If
        End If
        If Me.TextHVI.Text <> "" Then
            If CheckDecimalText(Me.TextHVI.Text) = False Then
                szMessage = szMessage & Chr(13) & DllLoadResString(1057)
            Else
                Me.TextHVI.Text = CLng(Me.TextHVI.Text)
            End If
        End If
        
    ElseIf Me.OptionUnsollicited.Value = True Then
        If CheckDecimalText(Me.TextChannel.Text) = False Then
            szMessage = szMessage & Chr(13) & DllLoadResString(1055)
        Else
            Me.TextChannel.Text = CLng(Me.TextChannel.Text)
        End If
        If Me.ComboUAT.ListIndex = COMBO_NO_SELECTION Then
            szMessage = szMessage & Chr(13) & DllLoadResString(1056)
        End If
        
    Else
        szMessage = szMessage & Chr(13) & DllLoadResString(1030)
    End If
    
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
        MsgBox szMessage, vbExclamation, DllLoadResString(1020)
        CheckData = False
    End If
    
End Function

