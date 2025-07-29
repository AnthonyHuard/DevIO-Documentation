VERSION 5.00
Begin VB.Form frmVarAlarm 
   BorderStyle     =   3  'Fixed Dialog
   Caption         =   "frmVarAlarm"
   ClientHeight    =   9855
   ClientLeft      =   2145
   ClientTop       =   405
   ClientWidth     =   8655
   FillColor       =   &H00808080&
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   9855
   ScaleWidth      =   8655
   ShowInTaskbar   =   0   'False
   StartUpPosition =   1  'CenterOwner
   Tag             =   "5112"
   Visible         =   0   'False
   WhatsThisHelp   =   -1  'True
   Begin VB.CommandButton buttonMaskDel 
      Caption         =   "X"
      Height          =   255
      Left            =   7680
      TabIndex        =   54
      Top             =   5880
      Width           =   495
   End
   Begin VB.ComboBox comboTSource 
      Enabled         =   0   'False
      Height          =   315
      Left            =   7320
      Style           =   2  'Dropdown List
      TabIndex        =   47
      Top             =   1320
      Visible         =   0   'False
      Width           =   1095
   End
   Begin VB.Frame frameAlarm 
      Caption         =   ".Conditions d'alarme"
      Enabled         =   0   'False
      Height          =   2295
      Left            =   240
      TabIndex        =   28
      Tag             =   "5784"
      Top             =   1800
      Width           =   8175
      Begin VB.ComboBox comboEnd 
         Height          =   315
         Left            =   6960
         Style           =   2  'Dropdown List
         TabIndex        =   35
         Top             =   720
         Width           =   855
      End
      Begin VB.ComboBox comboState 
         Height          =   315
         Left            =   1200
         Style           =   2  'Dropdown List
         TabIndex        =   46
         Top             =   360
         Width           =   735
      End
      Begin VB.ComboBox comboAck 
         Height          =   315
         Left            =   6960
         Style           =   2  'Dropdown List
         TabIndex        =   36
         Top             =   360
         Width           =   855
      End
      Begin VB.CheckBox checkBack 
         Caption         =   ".descendant"
         Height          =   195
         Left            =   3360
         TabIndex        =   32
         Tag             =   "5788"
         Top             =   720
         Width           =   1215
      End
      Begin VB.CheckBox checkFront 
         Caption         =   ".montant"
         Height          =   255
         Left            =   3360
         TabIndex        =   31
         Tag             =   "5787"
         Top             =   360
         Width           =   975
      End
      Begin VB.OptionButton optionPulse 
         Caption         =   ".Front"
         Height          =   255
         Left            =   2520
         TabIndex        =   30
         Tag             =   "5786"
         Top             =   360
         Width           =   735
      End
      Begin VB.OptionButton optionState 
         Caption         =   ".Etat"
         Height          =   255
         Left            =   360
         TabIndex        =   29
         Tag             =   "5785"
         Top             =   360
         Value           =   -1  'True
         Width           =   735
      End
      Begin VB.Frame frameAna 
         BorderStyle     =   0  'None
         Height          =   1095
         Left            =   240
         TabIndex        =   48
         Top             =   1080
         Width           =   7815
         Begin VB.ComboBox comboOperator 
            Height          =   315
            Left            =   120
            Style           =   2  'Dropdown List
            TabIndex        =   59
            Top             =   600
            Width           =   735
         End
         Begin VB.ComboBox comboTBound 
            Enabled         =   0   'False
            Height          =   315
            Index           =   2
            Left            =   6720
            Style           =   2  'Dropdown List
            TabIndex        =   58
            Top             =   720
            Visible         =   0   'False
            Width           =   1095
         End
         Begin VB.ComboBox comboTBound 
            Enabled         =   0   'False
            Height          =   315
            Index           =   1
            Left            =   6720
            Style           =   2  'Dropdown List
            TabIndex        =   57
            Top             =   240
            Visible         =   0   'False
            Width           =   1095
         End
         Begin VB.CommandButton buttonBound 
            Caption         =   "..."
            Enabled         =   0   'False
            Height          =   255
            Index           =   2
            Left            =   6240
            TabIndex        =   56
            Top             =   720
            Width           =   375
         End
         Begin VB.CommandButton buttonBound 
            Caption         =   "..."
            Enabled         =   0   'False
            Height          =   255
            Index           =   1
            Left            =   6240
            TabIndex        =   55
            Top             =   240
            Width           =   375
         End
         Begin VB.TextBox textBound 
            Enabled         =   0   'False
            Height          =   285
            Index           =   2
            Left            =   1680
            TabIndex        =   53
            Top             =   720
            Width           =   4455
         End
         Begin VB.TextBox textBound 
            Enabled         =   0   'False
            Height          =   285
            Index           =   1
            Left            =   1680
            TabIndex        =   52
            Top             =   240
            Width           =   4455
         End
         Begin VB.ComboBox comboBound 
            Enabled         =   0   'False
            Height          =   315
            Index           =   2
            Left            =   960
            Style           =   2  'Dropdown List
            TabIndex        =   51
            Top             =   720
            Width           =   615
         End
         Begin VB.ComboBox comboBound 
            Enabled         =   0   'False
            Height          =   315
            Index           =   1
            Left            =   960
            Style           =   2  'Dropdown List
            TabIndex        =   50
            Top             =   240
            Width           =   615
         End
         Begin VB.Label labelOperator 
            Caption         =   "Opérateur."
            Height          =   255
            Left            =   120
            TabIndex        =   60
            Tag             =   "5858"
            Top             =   360
            Width           =   735
         End
         Begin VB.Label labelAlarm 
            Caption         =   "Source analogique, alarme si.: "
            Height          =   255
            Left            =   0
            TabIndex        =   49
            Tag             =   "5791"
            Top             =   0
            Width           =   2295
         End
      End
      Begin VB.Label labelEnd 
         Caption         =   "Fin d'intervention.: "
         Height          =   255
         Left            =   5520
         TabIndex        =   33
         Tag             =   "5790"
         Top             =   720
         Width           =   1335
      End
      Begin VB.Label labelAck 
         Caption         =   "Acquittement.: "
         Height          =   255
         Left            =   5520
         TabIndex        =   34
         Tag             =   "5789"
         Top             =   360
         Width           =   1335
      End
   End
   Begin VB.CommandButton buttonMaskAdd 
      Caption         =   "..."
      Height          =   255
      Left            =   7080
      TabIndex        =   45
      Top             =   5880
      Width           =   495
   End
   Begin VB.TextBox textMask 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   2280
      Locked          =   -1  'True
      TabIndex        =   44
      Top             =   5880
      Width           =   4695
   End
   Begin VB.TextBox textDelay 
      Alignment       =   1  'Right Justify
      Height          =   285
      Index           =   1
      Left            =   6360
      TabIndex        =   40
      Top             =   4440
      Width           =   1215
   End
   Begin VB.TextBox textDelay 
      Alignment       =   1  'Right Justify
      Height          =   285
      Index           =   0
      Left            =   2280
      TabIndex        =   38
      Top             =   4440
      Width           =   1215
   End
   Begin VB.CommandButton buttonSource 
      Caption         =   "..."
      Height          =   255
      Left            =   6840
      TabIndex        =   27
      Top             =   1320
      Width           =   375
   End
   Begin VB.TextBox textSource 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   1920
      Locked          =   -1  'True
      TabIndex        =   26
      Top             =   1320
      Width           =   4815
   End
   Begin VB.ComboBox comboMessage 
      Height          =   315
      Index           =   1
      Left            =   2280
      TabIndex        =   24
      Text            =   "Combo1"
      Top             =   5400
      Width           =   6135
   End
   Begin VB.ComboBox comboMessage 
      Height          =   315
      Index           =   0
      Left            =   2280
      TabIndex        =   22
      Text            =   "Combo1"
      Top             =   4920
      Width           =   6135
   End
   Begin VB.Frame Frame1 
      Caption         =   "Frame1"
      Height          =   1215
      Left            =   240
      TabIndex        =   11
      Top             =   8160
      Width           =   8175
      Begin VB.CheckBox Check4 
         Caption         =   "Check4"
         Height          =   375
         Left            =   6600
         TabIndex        =   20
         Top             =   480
         Width           =   1455
      End
      Begin VB.TextBox chValeurDem 
         BackColor       =   &H80000003&
         Height          =   285
         Left            =   6720
         TabIndex        =   19
         Top             =   480
         Width           =   1095
      End
      Begin VB.CheckBox Check3 
         Caption         =   "Check3"
         Height          =   375
         Left            =   4680
         TabIndex        =   18
         Top             =   480
         Width           =   1455
      End
      Begin VB.CheckBox Check2 
         Caption         =   "Check2"
         Height          =   375
         Left            =   2760
         TabIndex        =   17
         Top             =   480
         Width           =   1455
      End
      Begin VB.CheckBox Check1 
         Caption         =   "Check1"
         Height          =   375
         Left            =   840
         TabIndex        =   16
         Top             =   480
         Width           =   1455
      End
      Begin VB.TextBox ChValeurEvt 
         BackColor       =   &H00C0C0C0&
         BeginProperty DataFormat 
            Type            =   0
            Format          =   "0"
            HaveTrueFalseNull=   0
            FirstDayOfWeek  =   0
            FirstWeekOfYear =   0
            LCID            =   1036
            SubFormatType   =   0
         EndProperty
         Height          =   285
         Left            =   6720
         TabIndex        =   15
         Top             =   480
         Width           =   1095
      End
      Begin VB.OptionButton Option3 
         Caption         =   "Option3"
         Height          =   375
         Left            =   4560
         TabIndex        =   14
         Top             =   480
         Width           =   1815
      End
      Begin VB.OptionButton Option2 
         Caption         =   "Option2"
         Height          =   375
         Left            =   2580
         TabIndex        =   13
         Top             =   480
         Width           =   1455
      End
      Begin VB.OptionButton Option1 
         Caption         =   "Option1"
         Height          =   375
         Left            =   600
         TabIndex        =   12
         Top             =   480
         Width           =   1455
      End
   End
   Begin VB.CommandButton BtDemarrage 
      Caption         =   "dem"
      Height          =   375
      Left            =   6720
      TabIndex        =   8
      Tag             =   "5013"
      Top             =   6720
      Width           =   1455
   End
   Begin VB.CommandButton BtEvt 
      Caption         =   "evt"
      Height          =   375
      Left            =   5160
      TabIndex        =   7
      Tag             =   "5012"
      Top             =   6720
      Width           =   1455
   End
   Begin VB.CommandButton BtDoc 
      BackColor       =   &H00C0C0C0&
      Caption         =   "doc"
      Height          =   375
      Left            =   480
      TabIndex        =   4
      Tag             =   "5014"
      Top             =   6720
      Width           =   1455
   End
   Begin VB.CommandButton BtInterv 
      Caption         =   "interv"
      Height          =   375
      Left            =   2040
      TabIndex        =   5
      Tag             =   "5015"
      Top             =   6720
      Width           =   1455
   End
   Begin VB.CommandButton BtAbonne 
      Caption         =   "abonne"
      Height          =   375
      Left            =   3600
      TabIndex        =   6
      Tag             =   "5011"
      Top             =   6720
      Width           =   1455
   End
   Begin VB.CommandButton BtValider 
      Caption         =   "Valider"
      Height          =   375
      Left            =   5160
      TabIndex        =   2
      Tag             =   "5017"
      Top             =   7320
      Width           =   1455
   End
   Begin VB.CommandButton BtAnnuler 
      BackColor       =   &H00C0C0C0&
      Caption         =   "Annuler"
      DownPicture     =   "frmVarAlarm.frx":0000
      Height          =   375
      Left            =   6720
      TabIndex        =   3
      Tag             =   "5018"
      Top             =   7320
      Width           =   1455
   End
   Begin VB.TextBox ChDescription 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   1920
      TabIndex        =   1
      Top             =   840
      Width           =   6495
   End
   Begin VB.TextBox ChMnemo 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   1920
      TabIndex        =   0
      Top             =   360
      Width           =   2655
   End
   Begin VB.Line lineHeightExtend 
      Visible         =   0   'False
      X1              =   120
      X2              =   720
      Y1              =   9720
      Y2              =   9720
   End
   Begin VB.Line lineHeightNormal 
      Visible         =   0   'False
      X1              =   120
      X2              =   720
      Y1              =   8040
      Y2              =   8040
   End
   Begin VB.Label labelMask 
      Caption         =   "Source masquage.: "
      Height          =   255
      Left            =   360
      TabIndex        =   43
      Tag             =   "5796"
      Top             =   5880
      Width           =   1935
   End
   Begin VB.Label labelS 
      Caption         =   " s"
      Height          =   255
      Index           =   1
      Left            =   7560
      TabIndex        =   42
      Top             =   4560
      Width           =   135
   End
   Begin VB.Label labelS 
      Caption         =   " s"
      Height          =   255
      Index           =   0
      Left            =   3480
      TabIndex        =   41
      Top             =   4560
      Width           =   135
   End
   Begin VB.Label labelDelay 
      Caption         =   "Retard désactivation alarme.: "
      Height          =   255
      Index           =   1
      Left            =   4200
      TabIndex        =   39
      Tag             =   "5793"
      Top             =   4440
      Width           =   2175
   End
   Begin VB.Label labelDelay 
      Caption         =   "Retard activation alarme.: "
      Height          =   255
      Index           =   0
      Left            =   360
      TabIndex        =   37
      Tag             =   "5792"
      Top             =   4440
      Width           =   1935
   End
   Begin VB.Label labelSource 
      Caption         =   "Source alarme.: "
      Height          =   255
      Left            =   360
      TabIndex        =   25
      Tag             =   "5783"
      Top             =   1320
      Width           =   1455
   End
   Begin VB.Label labelMessage 
      Caption         =   "Message alarme inactive.: "
      Height          =   255
      Index           =   1
      Left            =   360
      TabIndex        =   23
      Tag             =   "5795"
      Top             =   5400
      Width           =   1935
   End
   Begin VB.Label labelMessage 
      Caption         =   "Message alarme active.: "
      Height          =   255
      Index           =   0
      Left            =   360
      TabIndex        =   21
      Tag             =   "5794"
      Top             =   4920
      Width           =   1935
   End
   Begin VB.Label labelMnemo 
      Caption         =   "Mnemonique.: "
      Height          =   255
      Left            =   360
      TabIndex        =   9
      Tag             =   "5781"
      Top             =   360
      Width           =   1455
   End
   Begin VB.Line Line5 
      BorderWidth     =   2
      X1              =   480
      X2              =   5160
      Y1              =   7680
      Y2              =   7680
   End
   Begin VB.Line Line1 
      BorderColor     =   &H00E0E0E0&
      X1              =   240
      X2              =   8400
      Y1              =   7800
      Y2              =   7800
   End
   Begin VB.Line Line4 
      BorderColor     =   &H00E0E0E0&
      X1              =   8400
      X2              =   8400
      Y1              =   2280
      Y2              =   3600
   End
   Begin VB.Line Line3 
      BorderColor     =   &H00808080&
      X1              =   240
      X2              =   240
      Y1              =   6480
      Y2              =   7800
   End
   Begin VB.Line Line2 
      BorderColor     =   &H00808080&
      X1              =   240
      X2              =   8400
      Y1              =   6480
      Y2              =   6480
   End
   Begin VB.Label labelDescription 
      Caption         =   "Description.: "
      Height          =   255
      Left            =   360
      TabIndex        =   10
      Tag             =   "5782"
      Top             =   840
      Width           =   1455
   End
   Begin VB.Shape Shape1 
      FillColor       =   &H00E0E0E0&
      FillStyle       =   0  'Solid
      Height          =   1335
      Left            =   240
      Top             =   6480
      Width           =   8175
   End
End
Attribute VB_Name = "frmVarAlarm"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Const HEIGHT_OFFSET = 420

Const HEIGHT_OFFSET_SUBSCRIBE = -1
Const HEIGHT_OFFSET_EVENT = 0
Const HEIGHT_OFFSET_START = 1


Const LEN_ALARM_MESSAGE = 128

Dim heightNormal As Long
Dim heightExtend As Long


Const ALARM_ON = 0
Const ALARM_OFF = 1

Const BOUND_INF = 1
Const BOUND_SUP = 2

Const STATE_LOW = "0"
Const STATE_HIGH = "1"

Const COMBO_NO = 0
Const COMBO_YES = 1

Enum e_BOUND_SIGN
    SIGN_NO
    SIGN_EQUAL
    SIGN_NOTEQUAL
    SIGN_STRICT
    SIGN_STRICTEQUAL
    SIGN_MAX
End Enum

Enum e_TOTAL
    TOTAL_CURRENT
    TOTAL_SECOND
    TOTAL_MINUTE
    TOTAL_HOUR
    TOTAL_DAY
    TOTAL_WEEK
    TOTAL_MONTH
    TOTAL_YEAR
    TOTAL_INFINITE
    TOTAL_MAX
End Enum

Enum DEVIO_LINK_OPERATOR
        LINK_NO = 0
        LINK_AND
        LINK_OR
End Enum

Const OPERATOR_AND = "AND"
Const OPERATOR_OR = "OR"

Private Type S_BOUND_VALUE
    iType As Integer
    dValue As Variant
End Type

Dim M_bEvt As Boolean
Dim M_usEvt As Integer
Dim M_usDem As Integer
Dim M_dValInit As Double
Dim M_usID As Long
Dim M_bVerifValEvt As Boolean
Dim M_bSnmpOri  As Boolean
Dim M_bGlobal As Boolean
Dim M_InfoDico As INFO_DICO

Dim M_MaskID As Long
Dim M_MaskType As Integer



Private Sub Form_Load()
Dim imgX As ListImage
Dim szReq As String
Dim rs As Recordset
Dim i As Integer

    'association de l'icone avec celui de l'arbre
    Set imgX = imIcones.Item(12)
    Me.Icon = imgX.Picture
    
    heightNormal = Me.lineHeightNormal.Y1 + HEIGHT_OFFSET
    heightExtend = Me.lineHeightExtend.Y1 + HEIGHT_OFFSET
    Me.Height = heightNormal
    
    Call DllLoadResStrings(Me)
    
    Me.BtEvt.Enabled = False
    
    'tabulations
    i = 0
    Me.ChMnemo.TabIndex = i
    Me.ChDescription.TabIndex = IncrementInteger(i)
    Me.textSource.TabIndex = IncrementInteger(i)
    Me.buttonSource.TabIndex = IncrementInteger(i)
    Me.comboTSource.TabIndex = IncrementInteger(i)
    Me.optionState.TabIndex = IncrementInteger(i)
    Me.comboState.TabIndex = IncrementInteger(i)
    Me.optionPulse.TabIndex = IncrementInteger(i)
    Me.checkBack.TabIndex = IncrementInteger(i)
    Me.checkFront.TabIndex = IncrementInteger(i)
    Me.comboAck.TabIndex = IncrementInteger(i)
    Me.comboEnd.TabIndex = IncrementInteger(i)
    Me.comboBound(BOUND_INF).TabIndex = IncrementInteger(i)
    Me.textBound(BOUND_INF).TabIndex = IncrementInteger(i)
    Me.buttonBound(BOUND_INF).TabIndex = IncrementInteger(i)
    Me.comboTBound(BOUND_INF).TabIndex = IncrementInteger(i)
    Me.comboOperator.TabIndex = IncrementInteger(i)
    Me.comboBound(BOUND_SUP).TabIndex = IncrementInteger(i)
    Me.textBound(BOUND_SUP).TabIndex = IncrementInteger(i)
    Me.buttonBound(BOUND_SUP).TabIndex = IncrementInteger(i)
    Me.comboTBound(BOUND_SUP).TabIndex = IncrementInteger(i)
    Me.textDelay(ALARM_ON).TabIndex = IncrementInteger(i)
    Me.textDelay(ALARM_OFF).TabIndex = IncrementInteger(i)
    Me.comboMessage(ALARM_ON).TabIndex = IncrementInteger(i)
    Me.comboMessage(ALARM_OFF).TabIndex = IncrementInteger(i)
    Me.textMask.TabIndex = IncrementInteger(i)
    Me.buttonMaskAdd.TabIndex = IncrementInteger(i)
    Me.buttonMaskDel.TabIndex = IncrementInteger(i)
    Me.BtDoc.TabIndex = IncrementInteger(i)
    Me.BtInterv.TabIndex = IncrementInteger(i)
    Me.BtAbonne.TabIndex = IncrementInteger(i)
    Me.Check1.TabIndex = IncrementInteger(i)
    Me.Check2.TabIndex = IncrementInteger(i)
    Me.Check3.TabIndex = IncrementInteger(i)
    Me.Check4.TabIndex = IncrementInteger(i)
    Me.BtEvt.TabIndex = IncrementInteger(i)
    Me.Option1.TabIndex = IncrementInteger(i)
    Me.Option2.TabIndex = IncrementInteger(i)
    Me.Option3.TabIndex = IncrementInteger(i)
    Me.ChValeurEvt.TabIndex = IncrementInteger(i)
    Me.BtDemarrage.TabIndex = IncrementInteger(i)
    Me.chValeurDem.TabIndex = IncrementInteger(i)
    Me.BtValider.TabIndex = IncrementInteger(i)
    Me.BtAnnuler.TabIndex = IncrementInteger(i)
    
    'limite des champs
    Me.ChMnemo.MaxLength = DEVIO_LEN_OBJECT_NAME
    Me.ChDescription.MaxLength = DEVIO_LEN_OBJECT_DESCRIPTION
    Me.textSource.MaxLength = DEVIO_LEN_OBJECT_LONG_NAME
    Me.textBound(BOUND_INF).MaxLength = DEVIO_LEN_OBJECT_LONG_NAME
    Me.textBound(BOUND_SUP).MaxLength = Me.textBound(BOUND_INF).MaxLength
    Me.textDelay(ALARM_ON).MaxLength = Len(CStr(MAX_ULONG))
    Me.textDelay(ALARM_OFF).MaxLength = Me.textDelay(ALARM_ON).MaxLength
    
    'affectation de l'ID entite
    G_TabProjets(G_IndProjetSelect).usIDEntite = ID_ENTITE_VAR_ALARM
    
    'renseigne le nom Eq
    If ((G_TabProjets(G_IndProjetSelect).szNomEq = "" Or G_TabProjets(G_IndProjetSelect).lIDEq = 0) _
    And (G_TabProjets(G_IndProjetSelect).lIDVarAlarm > 0)) Then
        'recupere l'id de l'eq
        szReq = SELECTFROM & TABLE_VARALARM & WHERE & COL_ID_VARALARM & " = " & G_TabProjets(G_IndProjetSelect).lIDVarAlarm
        Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
        If rsCount(rs) = 1 Then
            G_TabProjets(G_IndProjetSelect).lIDEq = rs(COL_IDEQ_VARALARM)
        Else
            G_TabProjets(G_IndProjetSelect).lIDEq = 0
        End If
        'recupere le nom de l'eq
        G_TabProjets(G_IndProjetSelect).szNomEq = RenseigneNomEq(G_TabProjets(G_IndProjetSelect).lIDEq)
    End If
    
    If (G_TabProjets(G_IndProjetSelect).szNomEq <> "") Then
        Me.Caption = Me.Caption & " " & DllLoadResString(5072) & " " & G_TabProjets(G_IndProjetSelect).szNomEq
    End If
    
    'si nom eq pas renseigne alors var global
    If (G_TabProjets(G_IndProjetSelect).szNomEq <> "") Then
        M_bGlobal = False
    Else
        M_bGlobal = True
    End If
    
    'disponibilite SNMP
    Me.Check4.Enabled = EnableCheckSNMP(G_TabProjets(G_IndProjetSelect).DbProjet, G_TabProjets(G_IndProjetSelect).lIDEq)
    
    'id de l'entite
    M_usID = G_TabProjets(G_IndProjetSelect).lIDVarAlarm
    
    M_MaskID = 0
    M_MaskType = 0
        
    'valeurs par defaut
    Me.chValeurDem.Text = 0
    
    Me.comboBound(BOUND_INF).ListIndex = comboAddItemSigns(Me.comboBound(BOUND_INF), BOUND_INF)
    Me.comboBound(BOUND_SUP).ListIndex = comboAddItemSigns(Me.comboBound(BOUND_SUP), BOUND_SUP)
    
    Me.comboOperator.Clear
    Call Me.comboOperator.AddItem("", DEVIO_LINK_OPERATOR.LINK_NO)
    Call Me.comboOperator.AddItem(OPERATOR_AND, DEVIO_LINK_OPERATOR.LINK_AND)
    Call Me.comboOperator.AddItem(OPERATOR_OR, DEVIO_LINK_OPERATOR.LINK_OR)
    
    Me.comboEnd.ListIndex = comboAddItemYesNo(Me.comboEnd)
    Me.comboAck.ListIndex = comboAddItemYesNo(Me.comboAck)
    
    Me.comboState.Clear
    Me.comboState.AddItem STATE_LOW
    Me.comboState.AddItem STATE_HIGH
    
    Me.comboMessage(ALARM_ON).ListIndex = comboAddItemMessage(Me.comboMessage(ALARM_ON), COL_MESSAGEON_VARALARM)
    Me.comboMessage(ALARM_OFF).ListIndex = comboAddItemMessage(Me.comboMessage(ALARM_OFF), COL_MESSAGEOFF_VARALARM)
    
    Me.comboTSource.ListIndex = comboAddItemTotal(Me.comboTSource)
    For i = BOUND_INF To BOUND_SUP
        Me.comboTBound(i).ListIndex = comboAddItemTotal(Me.comboTBound(i))
    Next i
    
    'si existant
    If (M_usID > 0) Then
        Call DataLoad(M_usID)
        If ExistSourceAlarm = True Then
            Me.buttonSource.Visible = False
            Call AlarmSourceTypeChange(sAlarmSource.Type)
        Else
            Call MsgBox(DllLoadResString(5797), vbOKOnly + vbExclamation, DllLoadResString(5112))
        End If
        
        Me.textMask.Text = ExistSourceMask
        
        M_InfoDico.szMnemo = Me.ChMnemo.Text
        M_InfoDico.lNumEq = G_TabProjets(G_IndProjetSelect).lIDEq
        Call RechercheInfoDico(M_InfoDico)
        
        G_TabProjets(G_IndProjetSelect).szMnemoOld = ChMnemo.Text
        If G_TabProjets(G_IndProjetSelect).szNomEq <> "" Then
            G_TabProjets(G_IndProjetSelect).szMnemoOld = G_TabProjets(G_IndProjetSelect).szNomEq & SEPARATEUR_NOMLONG & G_TabProjets(G_IndProjetSelect).szMnemoOld
        End If
        
        'correction eventuelle
        If (Me.Check4.Enabled = False And Me.Check4.value = Checked) Then
            Me.Check4.value = Unchecked
        End If
    Else
        Me.textDelay(ALARM_ON) = "0"
        Me.textDelay(ALARM_OFF) = "0"
    
        Me.BtDoc.Enabled = False
        Me.BtInterv.Enabled = False
        M_bSnmpOri = False
        Call FctInitLoadFrmEntite(Me, M_usEvt, M_bVerifValEvt)
        Me.ChValeurEvt.Text = EVT_DATA_ALARM
        
        If sAlarmSource.Type = DEVIO_DATA_STRING Or sAlarmSource.Elements > 1 Then
            sAlarmSource.Mnemo = ""
            sAlarmSource.ID = 0
            sAlarmSource.Type = 0
            sAlarmSource.Elements = 0
            Call MsgBox(DllLoadResString(5798), vbOKOnly + vbExclamation, DllLoadResString(5112))
        End If
        
        Me.textSource.Text = sAlarmSource.Mnemo
        If Me.textSource.Text <> "" Then
            If sAlarmSource.EquipmentID > 0 Then
                Me.textSource.Text = RenseigneNomEq(sAlarmSource.EquipmentID) & SEPARATEUR_NOMLONG & Me.textSource.Text
            End If
            
            Me.buttonSource.Visible = False
            Call AlarmSourceTypeChange(sAlarmSource.Type)
        End If
    End If
    
    'si version exploitation modif impossible
    If (G_usFctDevioStudio = FCT_EXPLOITATION) Then
        Me.BtValider.Enabled = False
    End If
    
End Sub

Private Sub Form_Unload(Cancel As Integer)
    Call ExitFctConstruitTabVarDonnees
End Sub

Private Sub Form_KeyDown(KeyCode As Integer, Shift As Integer)
Dim objHelp As CHelp

    If KeyCode = vbKeyF1 Then
        'Créer un objet de la classe CHelp
        Set objHelp = New CHelp
        'Appel de la méthode show avec tous ses arguments
        '@@ BG attention mettre la propriete WhatsThisHelp de la fenetre a TRUE
        Call objHelp.Show(App.HelpFile, "W1", 66)
        'Destruction de l'objet
        Set objHelp = Nothing
    ElseIf KeyCode = vbKeyEscape Then
        Call ExitFctConstruitTabVarDonnees
        Unload Me
    ElseIf KeyCode = vbKeyReturn Then
        If Me.BtValider.Enabled = True Then
            Call BtValider_Click
        End If
    End If

End Sub

Private Sub chValeurDem_Change()
    Call FctchValeurDem_Change(Me, M_dValInit)
End Sub

Private Sub ChValeurEvt_Change()
    Call FctChValeurEvt_Change(Me, M_usEvt, M_bVerifValEvt)
End Sub

Private Sub Option3_Click()
    Call FctOption3_Click(Me, M_bEvt, M_usEvt, M_bVerifValEvt, M_usDem)
End Sub
Private Sub Option2_Click()
    Call FctOption2_Click(Me, M_bEvt, M_usEvt, M_bVerifValEvt, M_usDem)
End Sub
Private Sub Option1_Click()
    Call FctOption1_Click(Me, M_bEvt, M_usEvt, M_bVerifValEvt, M_usDem)
End Sub

Private Sub BtAnnuler_Click()
    Call ExitFctConstruitTabVarDonnees
    Unload Me
End Sub

Private Sub BtDoc_Click()
    'appel de la liste des docs de cet elts
    G_TabProjets(G_IndProjetSelect).usIDXEntite = M_usID
    FrmListeDoc.Show vbModal
End Sub

Private Sub BtInterv_Click()
    'appel de la liste des intervs de cet elts
    G_TabProjets(G_IndProjetSelect).usIDXEntite = M_usID
    FrmListeInterv.Show vbModal
End Sub

Private Sub BtAbonne_Click()
    If Me.Height <> (heightExtend + HEIGHT_OFFSET_SUBSCRIBE) Then
        Me.Height = heightExtend + HEIGHT_OFFSET_SUBSCRIBE
        Me.Frame1.Enabled = True
        Call FctBtAbonne(Me)
    Else
        Me.Height = heightNormal
        Me.Frame1.Enabled = False
    End If
End Sub

Private Sub BtEvt_Click()
    If Me.Height <> (heightExtend + HEIGHT_OFFSET_EVENT) Then
        Me.Height = heightExtend + HEIGHT_OFFSET_EVENT
        Me.Frame1.Enabled = True
        Call FctBtEvt(Me, M_usID, M_usEvt, M_bEvt, M_bVerifValEvt)
    Else
        Me.Height = heightNormal
        Me.Frame1.Enabled = False
    End If
End Sub

Private Sub BtDemarrage_Click()
    If Me.Height <> (heightExtend + HEIGHT_OFFSET_START) Then
        Me.Height = heightExtend + HEIGHT_OFFSET_START
        Me.Frame1.Enabled = True
        Call FctBtDemarrage(Me, M_usID, M_usDem, M_dValInit, M_bEvt)
    Else
        Me.Height = heightNormal
        Me.Frame1.Enabled = False
    End If
End Sub

Private Sub BtValider_Click()
Dim szReq As String
Dim rs As Recordset
Dim lenMnemo As Long
Dim szMnemo As String
Dim lNumType As Long
Dim lIDSnmp  As Long
Dim szAdrSnmp  As String
Dim NomEq As String
Dim bUnload As Boolean
Dim strError As String
Dim equation As String
Dim operator As Integer
Dim szMnemoLong As String
Dim sBound(2) As S_BOUND_VALUE

    fMainForm.sbStatusBar.Panels(4).Visible = True
    bUnload = False
    
    'verifier si le champ mnemo est renseigné
    If Me.ChMnemo.Text <> CHAINE_VIDE Then
        'verifier si le champ mnemo ne comporte pas de carac interdit
        szMnemo = Me.ChMnemo.Text
        lenMnemo = Len(szMnemo)
        If (VerifCaracMnemo(szMnemo, lenMnemo)) Then
            'verifier que le mnemo est unique
            If (VerifMnemoUniqueBD(Me.ChMnemo.Text, M_usID, ID_ENTITE_VAR_ALARM)) Then
                strError = DataCorrect(equation, operator, sBound)
                If strError = "" Then
                    'si var global
                    If M_bGlobal = True Then
                        G_TabProjets(G_IndProjetSelect).lIDEq = 0
                        szMnemoLong = Me.ChMnemo.Text
                    Else
                        szMnemoLong = G_TabProjets(G_IndProjetSelect).szNomEq & SEPARATEUR_NOMLONG & Me.ChMnemo.Text
                    End If
                    G_TabProjets(G_IndProjetSelect).szMnemoNew = szMnemoLong
                    
                    'creation nouvel enregistrement
                    If M_usID = 0 Then
                        Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_VARALARM)
                        rs.AddNew
                        lNumType = rs(COL_ID_VARALARM)
                        rs.Update
                    Else
                        lNumType = M_usID
                    End If
                    
                    'edition
                    szReq = SELECTFROM & TABLE_VARALARM & WHERE & COL_ID_VARALARM & " = " & lNumType
                    Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
                    If rsCount(rs) = 1 Then
                        rs.Edit
                        rs(COL_MNEMO_VARALARM) = Me.ChMnemo.Text
                        rs(COL_DESCRIPTION_VARALARM) = Me.ChDescription.Text
                        rs(COL_EQUATION_VARALARM) = equation
                        rs(COL_OPC_VARALARM) = Me.Check1.value
                        rs(COL_DDE_VARALARM) = Me.Check2.value
                        rs(COL_ARCHIVE_VARALARM) = Me.Check3.value
                        rs(COL_SNMP_VARALARM) = Me.Check4.value
                        rs(COL_EVT_VARALARM) = M_usEvt
                        rs(COL_DEM_VARALARM) = M_usDem
                        rs(COL_DEMVALINIT_VARALARM) = M_dValInit
                        rs(COL_IDEQ_VARALARM) = G_TabProjets(G_IndProjetSelect).lIDEq
                        
                        rs(COL_SOURCEID_VARALARM) = sAlarmSource.ID
                        rs(COL_SOURCETYPE_VARALARM) = sAlarmSource.Type
                        rs(COL_ONSTATE_VARALARM) = Me.comboState.ListIndex
                        rs(COL_PULSEFRONT_VARALARM) = ConvertCheck2Option(Me.checkFront.value)
                        rs(COL_PULSEBACK_VARALARM) = ConvertCheck2Option(Me.checkBack.value)
                        rs(COL_ACK_VARALARM) = Me.comboAck.ListIndex
                        rs(COL_END_VARALARM) = Me.comboEnd.ListIndex
                        
                        rs(COL_SIGNINF_VARALARM) = Me.comboBound(BOUND_INF).ListIndex
                        rs(COL_SIGNSUP_VARALARM) = Me.comboBound(BOUND_SUP).ListIndex
                        
                        Select Case sAlarmSource.Type
                        Case DEVIO_DATA_BOOL, DEVIO_DATA_LOGICAL, DEVIO_DATA_ALARM
                            'mettre des valeurs pour le ficher binaire
                            If Me.comboState.Text = STATE_LOW Then
                                rs(COL_VALUEINF_VARALARM) = 0
                                rs(COL_VALUESUP_VARALARM) = 0
                            ElseIf Me.comboState.Text = STATE_HIGH Then
                                rs(COL_VALUEINF_VARALARM) = 1
                                rs(COL_VALUESUP_VARALARM) = 1
                            Else
                                If Me.checkFront.value = Checked Then
                                    rs(COL_VALUEINF_VARALARM) = 1
                                Else
                                    rs(COL_VALUEINF_VARALARM) = 0
                                End If
                                If Me.checkBack.value = Checked Then
                                    rs(COL_VALUESUP_VARALARM) = 1
                                Else
                                    rs(COL_VALUESUP_VARALARM) = 0
                                End If
                            End If
                            
                        Case Else
                            'analogique, le remplissage des champs est valide
                            'la base doit contenir des valeurs meme si une borne n'est pas renseignee
                            If Me.textBound(BOUND_INF).Text = "" Then
                                rs(COL_VALUEINF_VARALARM) = sBound(BOUND_SUP).dValue
                                rs(COL_TYPEINF_VARALARM) = DEVIO_UNSIGNIFIANT_VBINT
                            Else
                                rs(COL_VALUEINF_VARALARM) = sBound(BOUND_INF).dValue
                                rs(COL_TYPEINF_VARALARM) = sBound(BOUND_INF).iType
                            End If
                            If Me.textBound(BOUND_SUP).Text = "" Then
                                rs(COL_VALUESUP_VARALARM) = sBound(BOUND_INF).dValue
                                rs(COL_TYPESUP_VARALARM) = DEVIO_UNSIGNIFIANT_VBINT
                            Else
                                rs(COL_VALUESUP_VARALARM) = sBound(BOUND_SUP).dValue
                                rs(COL_TYPESUP_VARALARM) = sBound(BOUND_SUP).iType
                            End If
                            
                        End Select
                        
                        rs(COL_OPERATOR_VARALARM) = operator
                        rs(COL_DELAYON_VARALARM) = Me.textDelay(ALARM_ON).Text
                        rs(COL_DELAYOFF_VARALARM) = Me.textDelay(ALARM_OFF).Text
                        rs(COL_MESSAGEON_VARALARM) = Me.comboMessage(ALARM_ON).Text
                        rs(COL_MESSAGEOFF_VARALARM) = Me.comboMessage(ALARM_OFF).Text
                        
                        rs(COL_MASKID_VARALARM) = M_MaskID
                        rs(COL_MASKTYPE_VARALARM) = M_MaskType
                        rs.Update
                        
                        'maj dico
                        M_InfoDico.bSnmp = Me.Check4.value
                        M_InfoDico.lNumBloc = 0
                        M_InfoDico.lNumTypeInterne = lNumType
                        M_InfoDico.szMnemo = Me.ChMnemo.Text
                        M_InfoDico.szDescription = Me.ChDescription.Text
                        M_InfoDico.usType = DEVIO_DATA_ALARM
                        M_InfoDico.lNumEq = G_TabProjets(G_IndProjetSelect).lIDEq
    
                        If M_usID > 0 Then
                            Call MajInfoDico(M_InfoDico, False)
                            bUnload = True
                        Else
                            If (RechercheIndiceDico(M_InfoDico)) Then
                                Call MajInfoDico(M_InfoDico, True)
                            Else
                                Call MajInfoDico(M_InfoDico, False)
                            End If
                        End If
                    End If
                    
                    'maj bd bin
                    Call MajBDBinVarAlarm(M_InfoDico)
                    
                    'mise a jour de la liste view
                    If G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_VAR_ALARM Then
                        G_TabProjets(G_IndProjetSelect).frmD.MajListeVarAlarm
                    End If
                    
                    'si type snmp
                    If Me.Check4.value = Checked Then
                        'si nouveau SNMP
                        If M_bSnmpOri = False Then
                            'recup l ID Snmp
                            lIDSnmp = RecupIDSnmp()
                            'affectation de l'adr snmp
                            szAdrSnmp = CStr(lIDSnmp)
                            
                            Call MajTableSnmp(lNumType, DEVIO_DATA_ALARM, szAdrSnmp)
                            M_bSnmpOri = True
                        End If
                    Else
                        'si existant
                        If M_usID > 0 Then
                            Call SupprimeAdrSnmp(M_usID, DEVIO_DATA_ALARM)
                            M_bSnmpOri = False
                        End If
                    End If
                    
                    Call IncrementeVersion
                    bUnload = True
                Else
                    Call MsgBox(strError, vbOKOnly + vbCritical, DllLoadResString(5112))
                End If
            Else
                'message d'erreur mnemo non unique
                Call MsgBox(DllLoadResString(5035), vbOKOnly + vbCritical, DllLoadResString(5112))
                ChMnemo.SetFocus
            End If
        Else
            'message d'erreur caract autorisés
            Call MsgBox(DllLoadResString(5033), vbOKOnly + vbCritical, DllLoadResString(5112))
            ChMnemo.SetFocus
        End If
    Else
        'message d'erreur champ doit etre renseigné
        Call MsgBox(DllLoadResString(5032), vbOKOnly + vbCritical, DllLoadResString(5112))
        ChMnemo.SetFocus
    End If
    
    fMainForm.sbStatusBar.Panels(4).Visible = False
    
    'quitte si modification OK
    If bUnload = True Then
        Unload Me
    End If
    
End Sub

Private Sub buttonSource_Click()
    If Me.buttonSource.Enabled = True Then
        Call SelectSource
    End If
End Sub

Private Sub buttonBound_Click(Index As Integer)
    If Me.buttonBound(Index).Enabled = True Then
        Call SelectBound(Index)
    End If
End Sub

Private Sub buttonMaskAdd_Click()
Dim lIDEqSave As Long
Dim lID As Long
Dim iType As Integer
Dim iReturn As Integer

    G_usModeListeEntite = MODE_LISTE_MASK
    G_szFiltreSup = " AND " & COL_TYPE_DONNEES & " = " & DEVIO_DATA_BOOL
    G_szDonneesSel = ""
    
    'recuperer le nom de l'eq
    G_TabProjets(G_IndProjetSelect).szNomEqSelectListeEntite = RenseigneNomEq(G_TabProjets(G_IndProjetSelect).lIDEq)
    
    ' Mémorisation, si double click sur l'entité lIDEq est changé
    lIDEqSave = G_TabProjets(G_IndProjetSelect).lIDEq
    
    FrmListeEntite.Show vbModal
    
    'Restauration
    G_TabProjets(G_IndProjetSelect).lIDEq = lIDEqSave
   
    If G_szDonneesSel <> "" Then
        Call RechercheIDType(lID, iType, G_szDonneesSel, G_lIDEqListeEntite)
        M_MaskID = lID
        M_MaskType = iType
        
        If G_lIDEqListeEntite > 0 Then
            Me.textMask.Text = RenseigneNomEq(G_lIDEqListeEntite) & SEPARATEUR_NOMLONG & G_szDonneesSel
        Else
            Me.textMask.Text = G_szDonneesSel
        End If
    End If

End Sub

Private Sub buttonMaskDel_Click()
    Me.textMask.Text = ""
    M_MaskID = 0
    M_MaskType = 0
End Sub

Private Sub textBound_KeyPress(Index As Integer, KeyAscii As Integer)
Dim szDecimalSeparator As String
Dim iKeyAscii As Integer

    'remplacement d'un séparateur décimal par le vrai séparateur
    iKeyAscii = KeyAscii
    szDecimalSeparator = GetDecimalSeparator
    
    'si "." saisi: remplace par vrai separateur
    If iKeyAscii = 46 Then iKeyAscii = Asc(szDecimalSeparator)
    'si "," saisie: remplace par vrai separateur
    If iKeyAscii = 44 Then iKeyAscii = Asc(szDecimalSeparator)
    
    KeyAscii = iKeyAscii
    
End Sub

Private Sub textDelay_KeyPress(Index As Integer, KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.textDelay(Index), KeyAscii, False, -1)
End Sub

Private Sub textSource_DblClick()
    If Me.buttonSource.Visible = True Then
        Call SelectSource
    End If
End Sub

Private Sub textMask_DblClick()
    Call buttonMaskAdd_Click
End Sub

Private Sub comboMessage_Change(Index As Integer)
    Me.comboMessage(Index).Text = Mid(Me.comboMessage(Index).Text, 1, LEN_ALARM_MESSAGE)
    Me.comboMessage(Index).SelStart = Len(Me.comboMessage(Index).Text)
End Sub

Private Sub optionPulse_Click()
    If Me.optionPulse.value = True Then
        If Me.checkFront.value <> Checked And Me.checkBack.value <> Checked Then
            Me.checkFront.value = Checked
        End If
        Me.comboState.ListIndex = COMBO_NO_SELECTION
        
        'ACK
        Me.comboAck.Enabled = False
        Me.comboAck.ListIndex = COMBO_YES
        Me.labelAck.Enabled = Me.comboAck.Enabled
    End If
End Sub

Private Sub optionState_Click()
    If Me.optionState.value = True Then
        Me.checkFront.value = Unchecked
        Me.checkBack.value = Unchecked
        If Me.comboState.ListIndex = COMBO_NO_SELECTION Then
            Me.comboState.ListIndex = Me.comboState.ListCount - 1
        End If
        
        'ACK
        Me.comboAck.Enabled = True
        Me.labelAck.Enabled = Me.comboAck.Enabled
        If Me.comboAck.ListIndex = COMBO_NO_SELECTION Then
            Me.comboAck.ListIndex = COMBO_NO
        End If
    End If
End Sub

Private Sub checkFront_Click()
    If Me.checkFront.value = Checked Then
        If Me.optionPulse.value = False Then
            Me.optionPulse.value = True
        End If
    End If
End Sub

Private Sub checkBack_Click()
    If Me.checkBack.value = Checked Then
        If Me.optionPulse.value = False Then
            Me.optionPulse.value = True
        End If
    End If
End Sub

Private Sub comboState_Click()
    If Me.comboState.ListIndex <> COMBO_NO_SELECTION Then
        Me.optionState.value = True
    End If
End Sub

Private Sub comboAck_Click()
    If Me.comboAck.ListIndex = COMBO_NO Then
        Me.comboEnd.Enabled = False
        Me.labelEnd.Enabled = False
        Me.comboEnd.ListIndex = COMBO_NO_SELECTION
    Else
        Me.comboEnd.Enabled = True
        Me.labelEnd.Enabled = True
        If Me.comboEnd.ListIndex = COMBO_NO_SELECTION Then
            Me.comboEnd.ListIndex = COMBO_NO
        End If
    End If
End Sub

Private Sub comboBound_Click(Index As Integer)

    Select Case Me.comboBound(Index).ListIndex
    Case COMBO_NO_SELECTION
        Me.comboBound(Index).ListIndex = SIGN_NO
    Case SIGN_NO
        Me.textBound(Index).Enabled = False
        Me.buttonBound(Index).Enabled = False
        Me.textBound(Index).Text = ""
    Case Else
        Me.textBound(Index).Enabled = True
        Me.buttonBound(Index).Enabled = True
    End Select
    
End Sub

Private Sub DataLoadBound(Index As Integer, iType As Integer, dValue As Double)

    If Me.comboBound(Index).ListIndex = SIGN_NO Or Me.comboBound(Index).ListIndex = COMBO_NO_SELECTION Then
        Me.textBound(Index).Text = ""
    Else
        Me.textBound(Index).Text = ExistSourceBound(Index, iType, dValue)
        If iType = DEVIO_DATA_COUNTER Or iType = DEVIO_DATA_CHRONOMETER Then
            Me.comboTBound(Index).ListIndex = e_TOTAL.TOTAL_INFINITE
            Me.comboTBound(Index).Enabled = True
        End If
    End If

End Sub

Sub DataLoad(ByVal usID As Long)
Dim szReq As String
Dim rs As Recordset

    szReq = SELECTFROM & TABLE_VARALARM & WHERE & COL_ID_VARALARM & " = " & usID
    Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
    If rsCount(rs) = 1 Then
        Me.ChMnemo.Text = rs(COL_MNEMO_VARALARM)
        Me.ChDescription.Text = rs(COL_DESCRIPTION_VARALARM)
        M_usDem = rs(COL_DEM_VARALARM)
        M_dValInit = rs(COL_DEMVALINIT_VARALARM)
        M_usEvt = rs(COL_EVT_VARALARM)
        
        If rs(COL_OPC_VARALARM) = True Then
            Me.Check1.value = Checked
        Else
            Me.Check1.value = Unchecked
        End If
        If rs(COL_DDE_VARALARM) = True Then
            Me.Check2.value = Checked
        Else
            Me.Check2.value = Unchecked
        End If
        If rs(COL_ARCHIVE_VARALARM) = True Then
            Me.Check3.value = Checked
        Else
            Me.Check3.value = Unchecked
        End If
        If rs(COL_SNMP_VARALARM) = True Then
            Me.Check4.value = Checked
            M_bSnmpOri = True
        Else
            Me.Check4.value = Unchecked
            M_bSnmpOri = False
        End If
        
        Me.textDelay(ALARM_ON).Text = rs(COL_DELAYON_VARALARM)
        Me.textDelay(ALARM_OFF).Text = rs(COL_DELAYOFF_VARALARM)
        Me.comboMessage(ALARM_ON).Text = rs(COL_MESSAGEON_VARALARM)
        Me.comboMessage(ALARM_OFF).Text = rs(COL_MESSAGEOFF_VARALARM)
        Me.comboAck.ListIndex = rs(COL_ACK_VARALARM)
        Me.comboEnd.ListIndex = rs(COL_END_VARALARM)
        Me.checkFront.value = ConvertOption2Check(rs(COL_PULSEFRONT_VARALARM))
        Me.checkBack.value = ConvertOption2Check(rs(COL_PULSEBACK_VARALARM))
        Me.comboState.ListIndex = rs(COL_ONSTATE_VARALARM)
        
        sAlarmSource.ID = rs(COL_SOURCEID_VARALARM)
        sAlarmSource.Type = rs(COL_SOURCETYPE_VARALARM)
        
        Select Case sAlarmSource.Type
        Case DEVIO_DATA_BOOL, DEVIO_DATA_LOGICAL, DEVIO_DATA_ALARM
            Me.comboBound(BOUND_INF).ListIndex = SIGN_NO
            Me.comboBound(BOUND_SUP).ListIndex = SIGN_NO
        Case Else
            'analogique
            Me.comboBound(BOUND_INF).ListIndex = rs(COL_SIGNINF_VARALARM)
            Me.comboBound(BOUND_SUP).ListIndex = rs(COL_SIGNSUP_VARALARM)
            
            Call DataLoadBound(BOUND_INF, rs(COL_TYPEINF_VARALARM), rs(COL_VALUEINF_VARALARM))
            Call DataLoadBound(BOUND_SUP, rs(COL_TYPESUP_VARALARM), rs(COL_VALUESUP_VARALARM))
            
            If sAlarmSource.Type = DEVIO_DATA_COUNTER Or sAlarmSource.Type = DEVIO_DATA_CHRONOMETER Then
                Me.comboTSource.ListIndex = e_TOTAL.TOTAL_INFINITE
            End If
        End Select
        
        Me.comboOperator.ListIndex = rs(COL_OPERATOR_VARALARM)
        
        M_MaskID = rs(COL_MASKID_VARALARM)
        M_MaskType = rs(COL_MASKTYPE_VARALARM)
    End If
    
End Sub

Private Function CheckBoundValueAna(iType As Integer, iEquipment As Integer, szEntity As String, sBound As S_BOUND_VALUE) As Boolean
Dim szReq As String
Dim rs As Recordset
Dim szTable As String, szMnemo As String, szEquipment As String, szID As String

    Select Case iType
    Case DEVIO_DATA_COUNTER
        szTable = TABLE_VARCOMPTEUR
        szMnemo = COL_MNEMO_VARCOMPTEUR
        szEquipment = COL_IDEQ_VARCOMPTEUR
        szID = COL_ID_VARCOMPTEUR
    Case DEVIO_DATA_CHRONOMETER
        szTable = TABLE_VARCHRONO
        szMnemo = COL_MNEMO_VARCHRONO
        szEquipment = COL_IDEQ_VARCHRONO
        szID = COL_ID_VARCHRONO
    Case Else
        'analogique
        szTable = TABLE_VARPHYSI
        szMnemo = COL_MNEMO_VARPHYSI
        szEquipment = COL_IDEQ_VARPHYSI
        szID = COL_ID_VARPHYSI
    End Select
    
    szReq = SELECTFROM & szTable & WHERE & szEquipment & " = " & iEquipment & ET & _
            szMnemo & " = " & CH_2COTES & szEntity & CH_2COTES
    Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
    If rsCount(rs) = 1 Then
        sBound.dValue = rs(szID)
        sBound.iType = iType
        CheckBoundValueAna = True
    End If

End Function

Private Function CheckBoundValue(sBound As S_BOUND_VALUE, tbBound As TextBox) As Boolean
Dim szReq As String
Dim rs As Recordset
Dim szEquipment As String, szEntity As String
Dim iPosition As Integer
Dim iEquipment As Integer

    CheckBoundValue = False
    
    If tbBound.Text <> "" Then
        If IsNumeric(tbBound.Text) Then
            sBound.dValue = CDbl(tbBound.Text)
            sBound.iType = DEVIO_UNSIGNIFIANT_VBINT
            CheckBoundValue = True
        Else
            iPosition = InStr(1, tbBound.Text, SEPARATEUR_NOMLONG, vbTextCompare)
            If iPosition > 0 Then
                szEquipment = Mid(tbBound.Text, 1, iPosition - 1)
                szEntity = Mid(tbBound.Text, iPosition + 1)
            Else
                szEquipment = ""
                szEntity = tbBound.Text
            End If
            
            If szEquipment <> "" Then
                'si variable locale: l'équipement doit être le même
                If (G_TabProjets(G_IndProjetSelect).szNomEq <> "" And G_TabProjets(G_IndProjetSelect).szNomEq = szEquipment) Or G_TabProjets(G_IndProjetSelect).szNomEq = "" Then
                    szReq = SELECTFROM & TABLE_EQ & WHERE & COL_MNEMO_EQ & " = " & CH_2COTES & szEquipment & CH_2COTES
                    Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
                    If rsCount(rs) = 1 Then
                        iEquipment = rs(COL_ID_EQ)
                        szReq = SELECTFROM & TABLE_DONNEES & WHERE & _
                                COL_MNEMO_DONNEES & " = " & CH_2COTES & szEntity & CH_2COTES & ET & _
                                COL_IDEQ_DONNEES & " = " & iEquipment & ET & _
                                COL_TYPE_DONNEES & " <> " & DEVIO_DATA_BOOL & ET & _
                                COL_TYPE_DONNEES & " <> " & DEVIO_DATA_STRING & ET & _
                                COL_NBELT_DONNEES & " = 1"
                        Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
                        If rsCount(rs) = 1 Then
                            sBound.dValue = rs(COL_ID_DONNEES)
                            sBound.iType = rs(COL_TYPE_DONNEES)
                            CheckBoundValue = True
                        End If
                    End If
                End If
            Else
                iEquipment = 0
            End If
            
            If CheckBoundValue = False Then
                CheckBoundValue = CheckBoundValueAna(DEVIO_DATA_PHYSICAL, iEquipment, szEntity, sBound)
                If CheckBoundValue = False Then
                    CheckBoundValue = CheckBoundValueAna(DEVIO_DATA_COUNTER, iEquipment, szEntity, sBound)
                End If
                If CheckBoundValue = False Then
                    CheckBoundValue = CheckBoundValueAna(DEVIO_DATA_CHRONOMETER, iEquipment, szEntity, sBound)
                End If
            End If
            
        End If
        
        If CheckBoundValue = True And sBound.iType = DEVIO_UNSIGNIFIANT_VBINT Then
            tbBound.Text = sBound.dValue
        End If
    Else
        sBound.dValue = ""
        sBound.iType = DEVIO_UNSIGNIFIANT_VBINT
        CheckBoundValue = True
    End If
    
End Function

Private Function DataCorrect(equation As String, operator As Integer, sBound() As S_BOUND_VALUE) As String
Dim i As Integer

    DataCorrect = ""
    
    'corrections
    For i = ALARM_ON To ALARM_OFF
        If Me.textDelay(i).Text = "" Then
            Me.textDelay(i).Text = 0
        End If
        Me.comboMessage(i).Text = Trim(Me.comboMessage(i).Text)
    Next i
    
    If Me.frameAna.Enabled = True Then
        'remonte la comparaison/difference de la borne 2 seule, sur la borne 1
        If (Me.comboBound(BOUND_INF).ListIndex = SIGN_NO Or Me.comboBound(BOUND_INF).ListIndex = COMBO_NO_SELECTION) _
        And Me.textBound(BOUND_INF).Text = "" Then
            If (Me.comboBound(BOUND_SUP).ListIndex = SIGN_EQUAL Or Me.comboBound(BOUND_SUP).ListIndex = SIGN_NOTEQUAL) Then
                Me.textBound(BOUND_INF).Text = Me.textBound(BOUND_SUP).Text
                Me.comboBound(BOUND_INF).ListIndex = Me.comboBound(BOUND_SUP).ListIndex
                Me.comboTBound(BOUND_INF).ListIndex = Me.comboTBound(BOUND_SUP).ListIndex
                Me.comboTBound(BOUND_INF).Enabled = Me.comboTBound(BOUND_SUP).Enabled
                Me.textBound(BOUND_SUP).Text = ""
                Me.comboBound(BOUND_SUP).ListIndex = SIGN_NO
                Call AlarmBoundTypeChange(BOUND_SUP, 0)
            End If
        End If
    End If
    
    If Me.textSource.Text <> "" Then
        'vérifications
        If Me.optionState.value = True Then
            If Me.comboState.ListIndex = COMBO_NO_SELECTION Then
                DataCorrect = DataCorrect & DllLoadResString(5800) & vbCrLf
            End If
        End If
        
        If Me.optionPulse.value = True Then
            If Me.checkFront.value <> Checked And Me.checkBack.value <> Checked Then
                DataCorrect = DataCorrect & DllLoadResString(5801) & vbCrLf
            End If
        End If
        
        If Me.comboAck.ListIndex = COMBO_NO_SELECTION And Me.comboEnd.ListIndex = COMBO_NO_SELECTION Then
            DataCorrect = DataCorrect & DllLoadResString(5802) & vbCrLf
        End If
        
        If Me.frameAna.Enabled = True Then
            If (Me.comboBound(BOUND_INF).ListIndex <> SIGN_NO And Me.comboBound(BOUND_INF).ListIndex <> COMBO_NO_SELECTION) _
            Or (Me.comboBound(BOUND_SUP).ListIndex <> SIGN_NO And Me.comboBound(BOUND_SUP).ListIndex <> COMBO_NO_SELECTION) Then
                For i = BOUND_INF To BOUND_SUP
                    If Me.textBound(i).Text = "" _
                    And (Me.comboBound(i).ListIndex <> COMBO_NO_SELECTION And Me.comboBound(i).ListIndex <> SIGN_NO) Then
                        DataCorrect = DataCorrect & DllLoadResString(5803) & i & DllLoadResString(5804) & vbCrLf
                    End If
                Next i
            Else
                DataCorrect = DataCorrect & DllLoadResString(5805) & vbCrLf
            End If
        End If
        
        If DataCorrect = "" Then
            If Me.frameAna.Enabled = True Then
                For i = BOUND_INF To BOUND_SUP
                    If CheckBoundValue(sBound(i), Me.textBound(i)) = False Then
                        DataCorrect = DataCorrect & Me.textBound(i).Text & DllLoadResString(5856) & vbCrLf
                    End If
                Next i
            End If
        End If
        
        'maintenant que le type des bornes est connu, l'opérateur est obligatoire si au moins une des bornes n'est pas une constante
        If DataCorrect = "" Then
            If Me.frameAna.Enabled = True Then
                If Me.comboOperator.Text = "" Then
                    If (Me.textBound(BOUND_INF).Text <> "" And sBound(BOUND_INF).iType <> DEVIO_UNSIGNIFIANT_VBINT) _
                    And (Me.textBound(BOUND_SUP).Text <> "" And sBound(BOUND_SUP).iType <> DEVIO_UNSIGNIFIANT_VBINT) Then
                        DataCorrect = DataCorrect & DllLoadResString(5857)
                    End If
                End If
            End If
        End If
        
        If DataCorrect = "" Then
            equation = EquationWrite(sBound, operator)
            If equation = "" Then
                DataCorrect = DataCorrect & DllLoadResString(5806) & vbCrLf
            End If
        End If
    Else
        'variable message forcement vide !!!
        DataCorrect = DllLoadResString(5807)
    End If
    
End Function

Private Function EquationWrite(sBound() As S_BOUND_VALUE, operator As Integer) As String
Dim compare1 As String
Dim compare2 As String

    EquationWrite = ""
    operator = DEVIO_LINK_OPERATOR.LINK_NO
    
    Select Case sAlarmSource.Type
    Case DEVIO_DATA_BOOL, DEVIO_DATA_LOGICAL, DEVIO_DATA_ALARM
        If Me.optionPulse.value = True Then
            EquationWrite = "= " & Me.textSource.Text
        ElseIf Me.optionState.value = True Then
            If Me.comboState.Text = STATE_LOW Then
                EquationWrite = "= NOT " & Me.textSource.Text
            ElseIf Me.comboState.Text = STATE_HIGH Then
                EquationWrite = "= " & Me.textSource.Text
            End If
        End If
        
    Case Else
        'analogique
        If Me.textBound(BOUND_INF).Text <> "" Then
            If sBound(BOUND_INF).iType = DEVIO_UNSIGNIFIANT_VBINT Then
                compare1 = Str(Me.textBound(BOUND_INF).Text)
            Else
                compare1 = Me.textBound(BOUND_INF).Text
            End If
            compare1 = " " & Me.textSource.Text & Me.comboTSource.Text & Me.comboBound(BOUND_INF).Text & compare1 & Me.comboTBound(BOUND_INF).Text & " "
        End If
        
        If Me.textBound(BOUND_SUP).Text <> "" Then
            If sBound(BOUND_SUP).iType = DEVIO_UNSIGNIFIANT_VBINT Then
                compare2 = Str(Me.textBound(BOUND_SUP).Text)
            Else
                compare2 = Me.textBound(BOUND_SUP).Text
            End If
            compare2 = " " & Me.textSource.Text & Me.comboTSource.Text & Me.comboBound(BOUND_SUP).Text & compare2 & Me.comboTBound(BOUND_SUP).Text & " "
        End If

        Select Case Me.comboBound(BOUND_INF).ListIndex
        Case SIGN_NO, COMBO_NO_SELECTION
            Select Case Me.comboBound(BOUND_SUP).ListIndex
            Case SIGN_EQUAL, SIGN_NOTEQUAL
                ' alarme si = V2 (borne 1 non parametree)
                ' report en borne 1 par la fonction appelante
                
            Case SIGN_STRICT, SIGN_STRICTEQUAL
                ' alarme si dans la gamme ]V2,infini[
                EquationWrite = compare2
                
            End Select
            
        Case SIGN_EQUAL
            Select Case Me.comboBound(BOUND_SUP).ListIndex
            Case SIGN_NO, COMBO_NO_SELECTION
                ' alarme si = V1
                EquationWrite = compare1
                
            Case SIGN_EQUAL
                ' alarme si = V1 ou V2
                operator = DEVIO_LINK_OPERATOR.LINK_OR
                
            Case SIGN_NOTEQUAL
                'incompatible
                
            Case SIGN_STRICT, SIGN_STRICTEQUAL
                ' alarme si = V1 ou dans la gamme ]V2,infini[
                ' si V1 > V2, pas de probleme
                operator = DEVIO_LINK_OPERATOR.LINK_OR
                
            End Select
        
        Case SIGN_NOTEQUAL
            Select Case Me.comboBound(BOUND_SUP).ListIndex
            Case SIGN_NO, COMBO_NO_SELECTION
                ' alarme si <> V1
                EquationWrite = compare1
                
            Case SIGN_EQUAL
                'incompatible
                
            Case SIGN_NOTEQUAL
                ' alarme si <> V1 et <> V2
                operator = DEVIO_LINK_OPERATOR.LINK_AND
                
            Case SIGN_STRICT, SIGN_STRICTEQUAL
                ' alarme si <> V1 et dans la gamme ]V2,infini[
                ' V1 doit etre > V2 !!! si constantes
                If sBound(BOUND_INF).iType = DEVIO_UNSIGNIFIANT_VBINT And sBound(BOUND_SUP).iType = DEVIO_UNSIGNIFIANT_VBINT Then
                    If sBound(BOUND_INF).dValue > sBound(BOUND_SUP).dValue Then
                        operator = DEVIO_LINK_OPERATOR.LINK_AND
                    End If
                Else
                    operator = Me.comboOperator.ListIndex
                End If
                
            End Select
        
        Case SIGN_STRICT, SIGN_STRICTEQUAL
            Select Case Me.comboBound(BOUND_SUP).ListIndex
            Case SIGN_NO, COMBO_NO_SELECTION
                ' alarme si dans la gamme ]infini,V1[
                EquationWrite = compare1
                
            Case SIGN_EQUAL
                ' alarme si = V2 ou dans la gamme ]infini,V1[
                ' si V2 < V1, pas de probleme
                operator = DEVIO_LINK_OPERATOR.LINK_OR
                
            Case SIGN_NOTEQUAL
                ' alarme si <> V2 et dans la gamme ]infini,V1[
                ' V2 doit etre < V1 si constantes
                If sBound(BOUND_INF).iType = DEVIO_UNSIGNIFIANT_VBINT And sBound(BOUND_SUP).iType = DEVIO_UNSIGNIFIANT_VBINT Then
                    If sBound(BOUND_SUP).dValue < sBound(BOUND_INF).dValue Then
                        operator = DEVIO_LINK_OPERATOR.LINK_AND
                    End If
                Else
                    operator = Me.comboOperator.ListIndex
                End If
                

            Case SIGN_STRICT, SIGN_STRICTEQUAL
                'depend des valeurs: alarme si source < V1 et alarme si source > V2
                ' si V1 < V2 => OU (alarme sauf dans la gamme [V1,V2]
                ' si V1 > V2 => ET (alarme dans la gamme [V1,V2]
                If sBound(BOUND_INF).iType = DEVIO_UNSIGNIFIANT_VBINT And sBound(BOUND_SUP).iType = DEVIO_UNSIGNIFIANT_VBINT Then
                    If sBound(BOUND_INF).dValue < sBound(BOUND_SUP).dValue Then
                        operator = DEVIO_LINK_OPERATOR.LINK_OR
                    ElseIf sBound(BOUND_INF).dValue > sBound(BOUND_SUP).dValue Then
                        operator = DEVIO_LINK_OPERATOR.LINK_AND
                    Else
                        'bornes identiques
                    End If
                Else
                    operator = Me.comboOperator.ListIndex
                End If
                
            End Select
        
        End Select
        
        'si equation pas encore ecrite alors qu'un opérateur a été positionné => 2 parties
        If EquationWrite = "" And operator <> DEVIO_LINK_OPERATOR.LINK_NO Then
            EquationWrite = compare1 & Me.comboOperator.List(operator) & compare2
        End If
        
        If EquationWrite <> "" Then
            EquationWrite = "IF (" & EquationWrite
            If Me.comboState.Text = STATE_LOW Then
                EquationWrite = EquationWrite & ") THEN = FALSE ELSE = TRUE ENDIF"
            Else
                EquationWrite = EquationWrite & ") THEN = TRUE ELSE = FALSE ENDIF"
            End If
            
            'corrige automatiquement l'opérateur quand c'est possible
            Me.comboOperator.ListIndex = operator
        End If
    End Select

End Function

Private Function ExistSourceAlarm() As Boolean
Dim szReq As String
Dim rs As Recordset

    ExistSourceAlarm = False
    
    szReq = SELECTFROM & TABLE_DICO & WHERE & _
            COL_TYPE_DICO & " = " & sAlarmSource.Type & ET & _
            COL_NUMTYPEINTERNE_DICO & " = " & sAlarmSource.ID
    Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
    If rsCount(rs) = 1 Then
        If rs(COL_MNEMO_DICO) <> MNEMO_DICO_SUPPRIME Then
            ExistSourceAlarm = True
            sAlarmSource.Mnemo = rs(COL_MNEMO_DICO)
            sAlarmSource.EquipmentID = rs(COL_NUMEQ_DICO)
            
            Me.textSource.Text = sAlarmSource.Mnemo
            If sAlarmSource.EquipmentID > 0 Then
                Me.textSource.Text = RenseigneNomEq(sAlarmSource.EquipmentID) & SEPARATEUR_NOMLONG & Me.textSource.Text
            End If
        End If
    End If

End Function

Private Function ExistSourceBound(Index As Integer, iType As Integer, dValue As Double) As String
Dim szReq As String
Dim rs As Recordset

    If iType = DEVIO_UNSIGNIFIANT_VBINT Then
        ExistSourceBound = dValue
    Else
        szReq = SELECTFROM & TABLE_DICO & WHERE & _
                COL_TYPE_DICO & " = " & iType & ET & _
                COL_NUMTYPEINTERNE_DICO & " = " & dValue
        Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
        If rsCount(rs) = 1 Then
            If rs(COL_MNEMO_DICO) <> MNEMO_DICO_SUPPRIME Then
                If rs(COL_NUMEQ_DICO) > 0 Then
                    ExistSourceBound = RenseigneNomEq(rs(COL_NUMEQ_DICO)) & SEPARATEUR_NOMLONG & rs(COL_MNEMO_DICO)
                Else
                    ExistSourceBound = rs(COL_MNEMO_DICO)
                End If
            End If
        End If
    End If
    
End Function

Private Function ExistSourceMask() As String
Dim Table As String
Dim fieldID As String
Dim fieldMnemo As String
Dim fieldEquipment As String
Dim szReq As String
Dim rs As Recordset

    ExistSourceMask = ""
    
    If M_MaskType <> 0 And M_MaskID <> 0 Then
        Select Case M_MaskType
        Case DEVIO_DATA_LOGICAL
            Table = TABLE_VARLOG
            fieldID = COL_ID_VARLOG
            fieldMnemo = COL_MNEMO_VARLOG
            fieldEquipment = COL_IDEQ_VARLOG
        Case DEVIO_DATA_ALARM
            Table = TABLE_VARALARM
            fieldID = COL_ID_VARALARM
            fieldMnemo = COL_MNEMO_VARALARM
            fieldEquipment = COL_IDEQ_VARALARM
        Case Else
            Table = TABLE_DONNEES
            fieldID = COL_ID_DONNEES
            fieldMnemo = COL_MNEMO_DONNEES
            fieldEquipment = COL_IDEQ_DONNEES
        End Select
        
        szReq = SELECTFROM & Table & WHERE & fieldID & " = " & M_MaskID
        Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
        If rsCount(rs) = 1 Then
            ExistSourceMask = rs(fieldMnemo)
            If rs(fieldEquipment) > 0 Then
                ExistSourceMask = RenseigneNomEq(rs(fieldEquipment)) & SEPARATEUR_NOMLONG & ExistSourceMask
            End If
        Else
            Call MsgBox(DllLoadResString(5799), vbOKOnly + vbExclamation, DllLoadResString(5112))
            M_MaskID = 0
            M_MaskType = 0
        End If
    Else
        M_MaskID = 0
        M_MaskType = 0
    End If
    
End Function

Private Function comboAddItemSigns(cb As ComboBox, bound As Integer, Optional VAR As String = "") As Integer
Dim i As Integer
Dim Item As String

    cb.Clear
    For i = 0 To SIGN_MAX - 1
        Select Case i
        Case SIGN_NO
            Item = ""
        Case SIGN_EQUAL
            Item = " == "
        Case SIGN_NOTEQUAL
            Item = " <> "
        Case SIGN_STRICT
            If bound = BOUND_INF Then
                Item = " < "
            ElseIf bound = BOUND_SUP Then
                Item = " > "
            Else
                Item = ""
            End If
        Case SIGN_STRICTEQUAL
            If bound = BOUND_INF Then
                Item = " <= "
            ElseIf bound = BOUND_SUP Then
                Item = " >= "
            Else
                Item = ""
            End If
        Case Else
            Item = ""
        End Select
        
        Call cb.AddItem(Item, i)
    Next i
    
    comboAddItemSigns = comboTextSelect(cb, VAR)
    
End Function

Private Function comboAddItemYesNo(cb As ComboBox, Optional VAR As Integer = COMBO_NO_SELECTION) As Integer

    cb.Clear
    cb.AddItem DllLoadResString(5808), COMBO_NO
    cb.AddItem DllLoadResString(5809), COMBO_YES
    
    comboAddItemYesNo = VAR
    
End Function

Private Function comboAddItemMessage(cb As ComboBox, field As String, Optional VAR As String = "") As Integer
Dim szReq As String
Dim rs As Recordset
Dim iCount As Integer
Dim i As Integer

    cb.Clear
    cb.AddItem ""
    
    szReq = SELECTDISTINCT & field & FROM & TABLE_VARALARM & WHERE & field & "<>''" & ORDERBY & field
    Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
    iCount = rsCount(rs)
    If iCount > 0 Then
        For i = 1 To iCount
            cb.AddItem rs(field)
            rs.MoveNext
        Next i
    End If
    
    comboAddItemMessage = comboTextSelect(cb, VAR)
    
End Function

Private Function comboAddItemTotal(cb As ComboBox, Optional VAR As String = "") As Integer
Dim i As Integer
Dim Item As String

    cb.Clear
    For i = 0 To TOTAL_MAX - 1
        Select Case i
        Case TOTAL_CURRENT
            Item = "current"
        Case TOTAL_SECOND
            Item = "second"
        Case TOTAL_MINUTE
            Item = "minute"
        Case TOTAL_HOUR
            Item = "hour"
        Case TOTAL_DAY
            Item = "day"
        Case TOTAL_WEEK
            Item = "week"
        Case TOTAL_MONTH
            Item = "month"
        Case TOTAL_YEAR
            Item = "year"
        Case TOTAL_INFINITE
            Item = "infinite"
        Case Else
            Item = ""
        End Select
        
        Call cb.AddItem(CH_SEP_TOTAL & Item, i)
    Next i
    
    If VAR <> "" Then
        comboAddItemTotal = comboTextSelect(cb, VAR)
    Else
        comboAddItemTotal = COMBO_NO_SELECTION
    End If
    
End Function

Private Sub EnabledLogAna(enabledAna As Boolean)
Dim i As Integer

    Me.frameAna.Enabled = enabledAna
    Me.labelAlarm.Enabled = enabledAna
    
    For i = BOUND_INF To BOUND_SUP
        Me.comboBound(i).Enabled = enabledAna
    Next i
    
    Me.labelOperator.Enabled = Me.comboOperator.Enabled
    
    If enabledAna = False Then
        For i = BOUND_INF To BOUND_SUP
            Me.comboBound(i).ListIndex = COMBO_NO_SELECTION
        Next i
        Me.comboOperator.ListIndex = DEVIO_LINK_OPERATOR.LINK_NO
    End If
    
    If Me.optionPulse.value = True And enabledAna = True Then
        Me.optionState.value = True
    End If
    
    Me.optionPulse.Enabled = Not enabledAna
    Me.checkBack.Enabled = Not enabledAna
    Me.checkFront.Enabled = Not enabledAna

    'source analogique: alarme sur Etat 1 (pour l'instant)
    Me.comboState.Enabled = Not enabledAna
    If Me.comboState.Enabled = False Then
        Me.comboState.Text = STATE_HIGH
    End If
    
End Sub

Private Sub CheckSelectTotal(cb As ComboBox)

    If cb.Enabled = False Then
        cb.ListIndex = COMBO_NO_SELECTION
    Else
        If cb.ListIndex = COMBO_NO_SELECTION Then
            cb.ListIndex = TOTAL_INFINITE
        End If
    End If

End Sub

Private Sub AlarmSourceTypeChange(iType As Integer)

    'par défaut
    Me.comboTSource.Enabled = False
    Me.frameAlarm.Enabled = True
    
    Select Case iType
    Case DEVIO_EQUIPMENT
        Call EnabledLogAna(True)
    Case DEVIO_DATA_BOOL, DEVIO_DATA_LOGICAL, DEVIO_DATA_ALARM
        Call EnabledLogAna(False)
    Case DEVIO_DATA_BYTE To DEVIO_DATA_DOUBLE, DEVIO_DATA_PHYSICAL
        Call EnabledLogAna(True)
    Case DEVIO_DATA_COUNTER, DEVIO_DATA_CHRONOMETER
        Call EnabledLogAna(True)
        Me.comboTSource.Enabled = True
    Case Else
        Me.frameAlarm.Enabled = False
        Call EnabledLogAna(False)
    End Select
    
    Call CheckSelectTotal(Me.comboTSource)
    
End Sub

Private Sub AlarmBoundTypeChange(Index As Integer, iType As Integer)

    Select Case iType
    Case DEVIO_DATA_COUNTER, DEVIO_DATA_CHRONOMETER
        Me.comboTBound(Index).Enabled = True
    Case Else
        Me.comboTBound(Index).Enabled = False
    End Select
    
    Call CheckSelectTotal(Me.comboTBound(Index))

End Sub

Private Sub SelectSource()
Dim lIDEqSave As Long
Dim lID As Long
Dim iType As Integer
Dim iReturn As Integer

    G_usModeListeEntite = MODE_LISTE_EQUATION
    G_szFiltreSup = ""
    G_szDonneesSel = ""
    
    'recuperer le nom de l'eq
    G_TabProjets(G_IndProjetSelect).szNomEqSelectListeEntite = RenseigneNomEq(G_TabProjets(G_IndProjetSelect).lIDEq)
    
    ' Mémorisation, si double click sur l'entité lIDEq est changé
    lIDEqSave = G_TabProjets(G_IndProjetSelect).lIDEq
    
    FrmListeEntite.Show vbModal
    
    'Restauration
    G_TabProjets(G_IndProjetSelect).lIDEq = lIDEqSave
   
    If G_szDonneesSel <> "" Then
        iReturn = RechercheIDType(lID, iType, G_szDonneesSel, G_lIDEqListeEntite)
        Select Case iReturn
        Case 0
        
        Case 1
            If iType <> DEVIO_DATA_STRING Then
                sAlarmSource.Mnemo = G_szDonneesSel
                sAlarmSource.ID = lID
                sAlarmSource.Type = iType
                Call AlarmSourceTypeChange(sAlarmSource.Type)
                
                If G_lIDEqListeEntite > 0 Then
                    Me.textSource.Text = RenseigneNomEq(G_lIDEqListeEntite) & SEPARATEUR_NOMLONG & G_szDonneesSel
                Else
                    Me.textSource.Text = G_szDonneesSel
                End If
            Else
                Call MsgBox(DllLoadResString(5798), vbOKOnly + vbExclamation, DllLoadResString(5112))
            End If
        Case Else
            Call MsgBox(DllLoadResString(5798), vbOKOnly + vbExclamation, DllLoadResString(5112))
        End Select
        
    End If
    
End Sub

Private Sub SelectBound(Index As Integer)
Dim lIDEqSave As Long
Dim lID As Long
Dim iType As Integer
Dim iReturn As Integer

    G_usModeListeEntite = MODE_LISTE_BOUND_ANA
    G_szFiltreSup = ET & COL_TYPE_DONNEES & " <> " & DEVIO_DATA_BOOL & ET & COL_TYPE_DONNEES & " <> " & DEVIO_DATA_STRING & ET & COL_NBELT_DONNEES & " = 1"
    G_szDonneesSel = ""
    
    'recuperer le nom de l'eq
    G_TabProjets(G_IndProjetSelect).szNomEqSelectListeEntite = RenseigneNomEq(G_TabProjets(G_IndProjetSelect).lIDEq)
    
    ' Mémorisation, si double click sur l'entité lIDEq est changé
    lIDEqSave = G_TabProjets(G_IndProjetSelect).lIDEq
    
    FrmListeEntite.Show vbModal
    
    'Restauration
    G_TabProjets(G_IndProjetSelect).lIDEq = lIDEqSave
   
    If G_szDonneesSel <> "" Then
        iReturn = RechercheIDType(lID, iType, G_szDonneesSel, G_lIDEqListeEntite)
        Select Case iReturn
        Case 0
        
        Case 1
            If iType <> DEVIO_DATA_STRING Then
                Call AlarmBoundTypeChange(Index, iType)
                
                If G_lIDEqListeEntite > 0 Then
                    Me.textBound(Index).Text = RenseigneNomEq(G_lIDEqListeEntite) & SEPARATEUR_NOMLONG & G_szDonneesSel
                Else
                    Me.textBound(Index).Text = G_szDonneesSel
                End If
            Else
                Call MsgBox(DllLoadResString(5798), vbOKOnly + vbExclamation, DllLoadResString(5112))
            End If
        Case Else
            Call MsgBox(DllLoadResString(5798), vbOKOnly + vbExclamation, DllLoadResString(5112))
        End Select
        
    End If
    
End Sub

Sub ExitFctConstruitTabVarDonnees()
    If Me.BtValider.Enabled = False Then
        G_TabProjets(G_IndProjetSelect).bAnnulerVariable = True
        DoEvents
    Else
        DevIODBVBTRDeleteTabMemDonnees
    End If
End Sub

