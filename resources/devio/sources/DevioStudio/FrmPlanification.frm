VERSION 5.00
Object = "{8E27C92E-1264-101C-8A2F-040224009C02}#7.0#0"; "MSCAL.OCX"
Begin VB.Form FrmPlanification 
   BorderStyle     =   3  'Fixed Dialog
   Caption         =   "Planification"
   ClientHeight    =   5655
   ClientLeft      =   45
   ClientTop       =   330
   ClientWidth     =   5670
   Icon            =   "FrmPlanification.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   5655
   ScaleWidth      =   5670
   ShowInTaskbar   =   0   'False
   StartUpPosition =   1  'CenterOwner
   Tag             =   "5256"
   Begin VB.ComboBox ComboPeriod 
      Height          =   315
      Left            =   1200
      Style           =   2  'Dropdown List
      TabIndex        =   37
      Top             =   240
      Width           =   1575
   End
   Begin VB.CheckBox CheckRange 
      Caption         =   ".Plage"
      Height          =   255
      Left            =   240
      TabIndex        =   26
      Tag             =   "5734"
      Top             =   600
      Width           =   855
   End
   Begin VB.Frame Frame1 
      Caption         =   "Fuseau horaire"
      Height          =   615
      Left            =   3240
      TabIndex        =   23
      Tag             =   "5731"
      Top             =   240
      Width           =   2175
      Begin VB.OptionButton OptionTimeZone 
         Caption         =   ".Local"
         Height          =   255
         Index           =   1
         Left            =   240
         TabIndex        =   25
         Tag             =   "5732"
         Top             =   240
         Width           =   855
      End
      Begin VB.OptionButton OptionTimeZone 
         Caption         =   ".GMT"
         Height          =   255
         Index           =   0
         Left            =   1200
         TabIndex        =   24
         Tag             =   "5733"
         Top             =   240
         Width           =   855
      End
   End
   Begin VB.Frame FrameTime 
      Caption         =   "Debut"
      Enabled         =   0   'False
      Height          =   1815
      Index           =   1
      Left            =   240
      TabIndex        =   12
      Tag             =   "5260"
      Top             =   3120
      Width           =   5175
      Begin VB.ComboBox ComboDay 
         Height          =   315
         Index           =   1
         Left            =   4320
         TabIndex        =   36
         Text            =   "Combo1"
         Top             =   360
         Width           =   615
      End
      Begin VB.ComboBox ComboMonth 
         Height          =   315
         Index           =   1
         Left            =   2640
         TabIndex        =   35
         Text            =   "Combo1"
         Top             =   360
         Width           =   630
      End
      Begin VB.ComboBox ComboSecond 
         Height          =   315
         Index           =   1
         Left            =   4320
         TabIndex        =   34
         Text            =   "Combo1"
         Top             =   840
         Width           =   615
      End
      Begin VB.ComboBox ComboMinute 
         Height          =   315
         Index           =   1
         Left            =   2640
         TabIndex        =   33
         Text            =   "Combo1"
         Top             =   840
         Width           =   615
      End
      Begin VB.ComboBox ComboHour 
         Height          =   315
         Index           =   1
         Left            =   960
         TabIndex        =   32
         Text            =   "Combo1"
         Top             =   840
         Width           =   615
      End
      Begin VB.TextBox TextYear 
         Alignment       =   1  'Right Justify
         Height          =   285
         Index           =   1
         Left            =   960
         TabIndex        =   14
         Top             =   360
         Width           =   615
      End
      Begin VB.ComboBox ComboWeekDay 
         Height          =   315
         Index           =   1
         Left            =   1800
         Style           =   2  'Dropdown List
         TabIndex        =   13
         Top             =   1320
         Width           =   1455
      End
      Begin VB.Label LabelDay 
         Caption         =   "Jour"
         Height          =   255
         Index           =   1
         Left            =   3600
         TabIndex        =   21
         Tag             =   "5264"
         Top             =   360
         Width           =   735
      End
      Begin VB.Label LabelHour 
         Caption         =   "Heure"
         Height          =   255
         Index           =   1
         Left            =   240
         TabIndex        =   20
         Tag             =   "5265"
         Top             =   840
         Width           =   735
      End
      Begin VB.Label LabelWeekDay 
         Caption         =   "Jour de la semaine"
         Height          =   255
         Index           =   1
         Left            =   240
         TabIndex        =   19
         Tag             =   "5268"
         Top             =   1320
         Width           =   1455
      End
      Begin VB.Label LabelMinute 
         Caption         =   "Minute"
         Height          =   255
         Index           =   1
         Left            =   1920
         TabIndex        =   18
         Tag             =   "5266"
         Top             =   840
         Width           =   735
      End
      Begin VB.Label LabelSecond 
         Caption         =   "Seconde"
         Height          =   255
         Index           =   1
         Left            =   3600
         TabIndex        =   17
         Tag             =   "5267"
         Top             =   840
         Width           =   735
      End
      Begin VB.Label LabelMonth 
         Caption         =   "Mois"
         Height          =   255
         Index           =   1
         Left            =   1920
         TabIndex        =   16
         Tag             =   "5263"
         Top             =   360
         Width           =   735
      End
      Begin VB.Label LabelYear 
         Caption         =   "Année"
         Height          =   255
         Index           =   1
         Left            =   240
         TabIndex        =   15
         Tag             =   "5262"
         Top             =   360
         Width           =   735
      End
   End
   Begin VB.Frame FrameTime 
      Caption         =   "Debut"
      Height          =   1815
      Index           =   0
      Left            =   240
      TabIndex        =   3
      Tag             =   "5260"
      Top             =   1080
      Width           =   5175
      Begin VB.ComboBox ComboMonth 
         Height          =   315
         Index           =   0
         Left            =   2640
         TabIndex        =   31
         Text            =   "Combo1"
         Top             =   360
         Width           =   630
      End
      Begin VB.ComboBox ComboDay 
         Height          =   315
         Index           =   0
         Left            =   4320
         TabIndex        =   30
         Text            =   "Combo1"
         Top             =   360
         Width           =   615
      End
      Begin VB.ComboBox ComboHour 
         Height          =   315
         Index           =   0
         Left            =   960
         TabIndex        =   29
         Text            =   "Combo1"
         Top             =   840
         Width           =   615
      End
      Begin VB.ComboBox ComboMinute 
         Height          =   315
         Index           =   0
         Left            =   2640
         TabIndex        =   28
         Text            =   "Combo1"
         Top             =   840
         Width           =   615
      End
      Begin VB.ComboBox ComboSecond 
         Height          =   315
         Index           =   0
         Left            =   4320
         TabIndex        =   27
         Text            =   "Combo1"
         Top             =   840
         Width           =   615
      End
      Begin VB.ComboBox ComboWeekDay 
         Height          =   315
         Index           =   0
         Left            =   1800
         Style           =   2  'Dropdown List
         TabIndex        =   11
         Top             =   1320
         Width           =   1455
      End
      Begin VB.TextBox TextYear 
         Alignment       =   1  'Right Justify
         Height          =   285
         Index           =   0
         Left            =   960
         TabIndex        =   0
         Top             =   360
         Width           =   615
      End
      Begin VB.Label LabelYear 
         Caption         =   "Année"
         Height          =   255
         Index           =   0
         Left            =   240
         TabIndex        =   10
         Tag             =   "5262"
         Top             =   360
         Width           =   735
      End
      Begin VB.Label LabelMonth 
         Caption         =   "Mois"
         Height          =   255
         Index           =   0
         Left            =   1920
         TabIndex        =   9
         Tag             =   "5263"
         Top             =   360
         Width           =   735
      End
      Begin VB.Label LabelSecond 
         Caption         =   "Seconde"
         Height          =   255
         Index           =   0
         Left            =   3600
         TabIndex        =   8
         Tag             =   "5267"
         Top             =   840
         Width           =   735
      End
      Begin VB.Label LabelMinute 
         Caption         =   "Minute"
         Height          =   255
         Index           =   0
         Left            =   1920
         TabIndex        =   7
         Tag             =   "5266"
         Top             =   840
         Width           =   735
      End
      Begin VB.Label LabelWeekDay 
         Caption         =   "Jour de la semaine"
         Height          =   255
         Index           =   0
         Left            =   240
         TabIndex        =   6
         Tag             =   "5268"
         Top             =   1320
         Width           =   1455
      End
      Begin VB.Label LabelHour 
         Caption         =   "Heure"
         Height          =   255
         Index           =   0
         Left            =   240
         TabIndex        =   5
         Tag             =   "5265"
         Top             =   840
         Width           =   735
      End
      Begin VB.Label LabelDay 
         Caption         =   "Jour"
         Height          =   255
         Index           =   0
         Left            =   3600
         TabIndex        =   4
         Tag             =   "5264"
         Top             =   360
         Width           =   735
      End
   End
   Begin VB.CommandButton BtAnnuler 
      Caption         =   "Annuler"
      Height          =   375
      Left            =   3960
      TabIndex        =   2
      Tag             =   "5018"
      Top             =   5160
      Width           =   1455
   End
   Begin VB.CommandButton BtValider 
      Caption         =   "Valider"
      Height          =   375
      Left            =   2280
      TabIndex        =   1
      Tag             =   "5017"
      Top             =   5160
      Width           =   1455
   End
   Begin MSACAL.Calendar Calendar 
      Height          =   375
      Left            =   0
      TabIndex        =   22
      Top             =   5040
      Visible         =   0   'False
      Width           =   615
      _Version        =   524288
      _ExtentX        =   1085
      _ExtentY        =   661
      _StockProps     =   1
      BackColor       =   -2147483633
      Year            =   2007
      Month           =   6
      Day             =   2
      DayLength       =   1
      MonthLength     =   2
      DayFontColor    =   0
      FirstDay        =   1
      GridCellEffect  =   1
      GridFontColor   =   10485760
      GridLinesColor  =   -2147483632
      ShowDateSelectors=   0   'False
      ShowDays        =   0   'False
      ShowHorizontalGrid=   0   'False
      ShowTitle       =   0   'False
      ShowVerticalGrid=   0   'False
      TitleFontColor  =   10485760
      ValueIsNull     =   0   'False
      BeginProperty DayFont {0BE35203-8F91-11CE-9DE3-00AA004BB851} 
         Name            =   "Arial"
         Size            =   8.24
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      BeginProperty GridFont {0BE35203-8F91-11CE-9DE3-00AA004BB851} 
         Name            =   "Arial"
         Size            =   8.24
         Charset         =   0
         Weight          =   400
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      BeginProperty TitleFont {0BE35203-8F91-11CE-9DE3-00AA004BB851} 
         Name            =   "Arial"
         Size            =   11.99
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
   End
   Begin VB.Label Label1 
      Caption         =   "Périodicité.:."
      Height          =   255
      Left            =   240
      TabIndex        =   38
      Tag             =   "5270"
      Top             =   240
      Width           =   975
   End
End
Attribute VB_Name = "FrmPlanification"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit


Const ID_START = 0
Const ID_STOP = 1

Const PERIOD_NO = 0
Const PERIOD_YEARLY = 1
Const PERIOD_MONTHLY = 2
Const PERIOD_DAYLY = 3
Const PERIOD_HOURLY = 4
Const PERIOD_MINUTLY = 5
Const PERIOD_WEEKLY = 6


Private Sub BtAnnuler_Click()
    Unload Me
End Sub


Private Sub BtValider_Click()

    If CheckPlanning = True Then
        'enregistrer la planification
        If Me.OptionTimeZone(TZ_GMT).Value = True Then
            sSchedule.iTimeZone = TZ_GMT
        Else
            sSchedule.iTimeZone = TZ_LOCAL
        End If
        
        If Me.ComboPeriod.ListIndex <> PERIOD_NO Then
            sSchedule.bPeriodic = True
        Else
            sSchedule.bPeriodic = False
        End If
        
        'demarrage
        If (Me.ComboSecond(ID_START).Text = "") Then
            sSchedule.usSecondStart = DEVIO_UNSIGNIFIANT
        Else
            sSchedule.usSecondStart = CLng(Me.ComboSecond(ID_START).Text)
        End If
        If (Me.ComboMinute(ID_START).Text = "") Then
            sSchedule.usMinuteStart = DEVIO_UNSIGNIFIANT
        Else
            sSchedule.usMinuteStart = CLng(Me.ComboMinute(ID_START).Text)
        End If
        If (Me.ComboHour(ID_START).Text = "") Then
            sSchedule.usHourStart = DEVIO_UNSIGNIFIANT
        Else
            sSchedule.usHourStart = CLng(Me.ComboHour(ID_START).Text)
        End If
        If (Me.ComboDay(ID_START).Text = "") Then
            sSchedule.usDayStart = DEVIO_UNSIGNIFIANT
        Else
            sSchedule.usDayStart = CLng(Me.ComboDay(ID_START).Text)
        End If
        If (Me.ComboMonth(ID_START).Text = "") Then
            sSchedule.usMonthStart = DEVIO_UNSIGNIFIANT
        Else
            sSchedule.usMonthStart = CLng(Me.ComboMonth(ID_START).Text)
        End If
        If (Me.TextYear(ID_START).Text = "") Then
            sSchedule.usYearStart = DEVIO_UNSIGNIFIANT
        Else
            sSchedule.usYearStart = CLng(Me.TextYear(ID_START).Text)
        End If
        
        If Me.ComboWeekDay(ID_START).ListIndex = wd_max Then
            sSchedule.usWeekDayStart = DEVIO_UNSIGNIFIANT
        Else
            sSchedule.usWeekDayStart = Me.ComboWeekDay(ID_START).ListIndex
        End If
        
        'arret
        'si plage
        If Me.CheckRange.Value = Checked Then
            sSchedule.bRange = True
            
            If (Me.ComboSecond(ID_STOP).Text = "") Then
                sSchedule.usSecondStop = DEVIO_UNSIGNIFIANT
            Else
                sSchedule.usSecondStop = CLng(Me.ComboSecond(ID_STOP).Text)
            End If
            If (Me.ComboMinute(ID_STOP).Text = "") Then
                sSchedule.usMinuteStop = DEVIO_UNSIGNIFIANT
            Else
                sSchedule.usMinuteStop = CLng(Me.ComboMinute(ID_STOP).Text)
            End If
            If (Me.ComboHour(ID_STOP).Text = "") Then
                sSchedule.usHourStop = DEVIO_UNSIGNIFIANT
            Else
                sSchedule.usHourStop = CLng(Me.ComboHour(ID_STOP).Text)
            End If
            If (Me.ComboDay(ID_STOP).Text = "") Then
                sSchedule.usDayStop = DEVIO_UNSIGNIFIANT
            Else
                sSchedule.usDayStop = CLng(Me.ComboDay(ID_STOP).Text)
            End If
            If (Me.ComboMonth(ID_STOP).Text = "") Then
                sSchedule.usMonthStop = DEVIO_UNSIGNIFIANT
            Else
                sSchedule.usMonthStop = CLng(Me.ComboMonth(ID_STOP).Text)
            End If
            If (Me.TextYear(ID_STOP).Text = "") Then
                sSchedule.usYearStop = DEVIO_UNSIGNIFIANT
            Else
                sSchedule.usYearStop = CLng(Me.TextYear(ID_STOP).Text)
            End If
        
            If Me.ComboWeekDay(ID_STOP).ListIndex = wd_max Then
                sSchedule.usWeekDayStop = DEVIO_UNSIGNIFIANT
            Else
                sSchedule.usWeekDayStop = Me.ComboWeekDay(ID_STOP).ListIndex
            End If
        
        'ponctuel
        Else
            sSchedule.bRange = False
            sSchedule.usSecondStop = sSchedule.usSecondStart
            sSchedule.usMinuteStop = sSchedule.usMinuteStart
            sSchedule.usHourStop = sSchedule.usHourStart
            sSchedule.usDayStop = sSchedule.usDayStart
            sSchedule.usMonthStop = sSchedule.usMonthStart
            sSchedule.usYearStop = sSchedule.usYearStart
            sSchedule.usWeekDayStop = sSchedule.usWeekDayStart
        End If
        
        Unload Me
    Else
        MsgBox "Renseignements incorrects", vbExclamation, ""
    End If
    
End Sub

Private Sub CheckRange_Click()

    If Me.CheckRange.Value = Checked Then
        Me.FrameTime(ID_STOP).Enabled = True
    Else
        Me.FrameTime(ID_STOP).Enabled = False
        Me.TextYear(ID_STOP).Text = ""
        Me.ComboMonth(ID_STOP).Text = ""
        Me.ComboDay(ID_STOP).Text = ""
        Me.ComboHour(ID_STOP).Text = ""
        Me.ComboMinute(ID_STOP).Text = ""
        Me.ComboSecond(ID_STOP).Text = ""
    End If
    
End Sub

Private Sub ComboPeriod_Click()
Dim bHour As Boolean
Dim bDay As Boolean
Dim bWeek As Boolean
Dim bMonth As Boolean
Dim bYear As Boolean
Dim bMinute As Boolean
Dim iIndex As Integer

    Select Case Me.ComboPeriod.ListIndex
    Case PERIOD_NO
        bHour = True
        bDay = True
        bMonth = True
        bYear = True
        bWeek = False
        bMinute = True
        
    Case PERIOD_HOURLY
        bHour = False
        bDay = False
        bMonth = False
        bYear = False
        bWeek = False
        bMinute = True
        
    Case PERIOD_DAYLY
        bHour = True
        bDay = False
        bMonth = False
        bYear = False
        bWeek = False
        bMinute = True
        
    Case PERIOD_WEEKLY
        bHour = True
        bDay = False
        bMonth = False
        bYear = False
        bWeek = True
        bMinute = True
        
    Case PERIOD_MONTHLY
        bHour = True
        bDay = True
        bMonth = False
        bYear = False
        bWeek = False
        bMinute = True
        
    Case PERIOD_YEARLY
        bHour = True
        bDay = True
        bMonth = True
        bYear = False
        bWeek = False
        bMinute = True
        
    Case PERIOD_MINUTLY
        bHour = False
        bDay = False
        bMonth = False
        bYear = False
        bWeek = False
        bMinute = False
    
    Case Else
        bHour = True
        bDay = True
        bMonth = True
        bYear = True
        bWeek = False
        bMinute = True
        
    End Select
    
    For iIndex = ID_START To ID_STOP
        Me.ComboHour(iIndex).Enabled = bHour
        Me.LabelHour(iIndex).Enabled = bHour
        Me.ComboDay(iIndex).Enabled = bDay
        Me.LabelDay(iIndex).Enabled = bDay
        Me.ComboMonth(iIndex).Enabled = bMonth
        Me.LabelMonth(iIndex).Enabled = bMonth
        Me.TextYear(iIndex).Enabled = bYear
        Me.LabelYear(iIndex).Enabled = bYear
        Me.ComboWeekDay(iIndex).Enabled = bWeek
        Me.LabelWeekDay(iIndex).Enabled = bWeek
        Me.ComboMinute(iIndex).Enabled = bMinute
        Me.LabelMinute(iIndex).Enabled = bMinute
        
        If bHour = False Then
            Me.ComboHour(iIndex).Text = ""
        End If
        If bDay = False Then
            Me.ComboDay(iIndex).Text = ""
        End If
        If bMonth = False Then
            Me.ComboMonth(iIndex).Text = ""
        End If
        If bYear = False Then
            Me.TextYear(iIndex).Text = ""
        End If
        If bWeek = False Then
            Me.ComboWeekDay(iIndex).ListIndex = wd_max
        End If
        If bMinute = False Then
            Me.ComboMinute(iIndex).Text = ""
        End If
        
    Next iIndex
    
    If Me.ComboPeriod.ListIndex = PERIOD_MINUTLY Then
        Me.CheckRange.Enabled = False
        Me.CheckRange.Value = Unchecked
    Else
        Me.CheckRange.Enabled = True
    End If
    
End Sub

Private Sub ComboSecond_Change(Index As Integer)
Dim iIndex As Integer
Dim iValue As Integer

    On Error GoTo Error
    Me.ComboSecond(Index).Text = CInt(Me.ComboSecond(Index).Text)
    On Error GoTo 0
    
    For iIndex = 0 To Me.ComboSecond(Index).ListCount - 1
        If Me.ComboSecond(Index).Text = Me.ComboSecond(Index).List(iIndex) Then
            GoTo NoError
        End If
    Next iIndex
    
Error:
    Me.ComboSecond(Index).Text = ""

NoError:


End Sub

Private Sub ComboMinute_Change(Index As Integer)
Dim iIndex As Integer
Dim iValue As Integer

    On Error GoTo Error
    Me.ComboMinute(Index).Text = CInt(Me.ComboMinute(Index).Text)
    On Error GoTo 0
    
    For iIndex = 0 To Me.ComboMinute(Index).ListCount - 1
        If Me.ComboMinute(Index).Text = Me.ComboMinute(Index).List(iIndex) Then
            GoTo NoError
        End If
    Next iIndex
    
Error:
    Me.ComboMinute(Index).Text = ""

NoError:


End Sub

Private Sub ComboHour_Change(Index As Integer)
Dim iIndex As Integer
Dim iValue As Integer

    On Error GoTo Error
    Me.ComboHour(Index).Text = CInt(Me.ComboHour(Index).Text)
    On Error GoTo 0
    
    For iIndex = 0 To Me.ComboHour(Index).ListCount - 1
        If Me.ComboHour(Index).Text = Me.ComboHour(Index).List(iIndex) Then
            GoTo NoError
        End If
    Next iIndex
    
Error:
    Me.ComboHour(Index).Text = ""

NoError:


End Sub

Private Sub ComboDay_Change(Index As Integer)
Dim iIndex As Integer
Dim iValue As Integer

    On Error GoTo Error
    Me.ComboDay(Index).Text = CInt(Me.ComboDay(Index).Text)
    On Error GoTo 0
    
    For iIndex = 0 To Me.ComboDay(Index).ListCount - 1
        If Me.ComboDay(Index).Text = Me.ComboDay(Index).List(iIndex) Then
            GoTo NoError
        End If
    Next iIndex
    
Error:
    Me.ComboDay(Index).Text = ""

NoError:


End Sub

Private Sub ComboMonth_Change(Index As Integer)
Dim iIndex As Integer
Dim iValue As Integer

    On Error GoTo Error
    Me.ComboMonth(Index).Text = CInt(Me.ComboMonth(Index).Text)
    On Error GoTo 0
    
    For iIndex = 0 To Me.ComboMonth(Index).ListCount - 1
        If Me.ComboMonth(Index).Text = Me.ComboMonth(Index).List(iIndex) Then
            GoTo NoError
        End If
    Next iIndex
    
Error:
    Me.ComboMonth(Index).Text = ""

NoError:


End Sub

Private Sub TextYear_KeyPress(Index As Integer, KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextYear(Index), KeyAscii)
End Sub

Private Sub TextYear_LostFocus(Index As Integer)
Dim iValue As Integer

    On Error GoTo ErreurSaisie
    iValue = CInt(Me.TextYear(Index).Text)
    On Error GoTo 0
    
    Me.Calendar.Today
    If ((iValue < Me.Calendar.Year) Or (iValue > MAX_YEAR)) Then
        Me.TextYear(Index).Text = ""
    End If
    
    GoTo fin
    
ErreurSaisie:
    Me.TextYear(Index).Text = ""
    
fin:

End Sub

Private Sub Form_KeyDown(KeyCode As Integer, Shift As Integer)
    'si c'est la touche ECHAP on ferme la fenetre
    If (KeyCode = vbKeyEscape) Then
        BtAnnuler_Click
    End If
    If (KeyCode = vbKeyReturn) Then
        'si version exploitation modif impossible
        If (G_usFctDevioStudio <> FCT_EXPLOITATION) Then
           BtValider_Click
        End If
    End If

End Sub

Private Sub Form_Load()
Dim iIndex As Integer
Dim iIncrement As Integer
Dim i As Integer
Dim bNoCheckPeriod As Boolean

    DllLoadResStrings Me
    
    iIncrement = 0
    
    Me.ComboPeriod.TabIndex = IncrementInteger(iIncrement, True)
    Me.CheckRange.TabIndex = IncrementInteger(iIncrement, True)
    Me.OptionTimeZone(TZ_LOCAL).TabIndex = IncrementInteger(iIncrement, True)
    Me.OptionTimeZone(TZ_GMT).TabIndex = IncrementInteger(iIncrement, True)
    
    For iIndex = ID_START To ID_STOP
        Me.FrameTime(iIndex).Caption = LoadResString(Me.FrameTime(ID_START).Tag + iIndex)
        
        Me.TextYear(iIndex).TabIndex = IncrementInteger(iIncrement, True)
        Me.ComboMonth(iIndex).TabIndex = IncrementInteger(iIncrement, True)
        Me.ComboDay(iIndex).TabIndex = IncrementInteger(iIncrement, True)
        Me.ComboHour(iIndex).TabIndex = IncrementInteger(iIncrement, True)
        Me.ComboMinute(iIndex).TabIndex = IncrementInteger(iIncrement, True)
        Me.ComboSecond(iIndex).TabIndex = IncrementInteger(iIncrement, True)
        Me.ComboWeekDay(iIndex).TabIndex = IncrementInteger(iIncrement, True)
        
        Me.TextYear(iIndex).MaxLength = Len(CStr(MAX_YEAR))
        
        Me.ComboWeekDay(iIndex).Clear
        Me.ComboWeekDay(iIndex).AddItem DllLoadResString(CLng(5421)), wd_sunday
        Me.ComboWeekDay(iIndex).AddItem DllLoadResString(CLng(5422)), wd_monday
        Me.ComboWeekDay(iIndex).AddItem DllLoadResString(CLng(5423)), wd_tuesday
        Me.ComboWeekDay(iIndex).AddItem DllLoadResString(CLng(5424)), wd_wednesday
        Me.ComboWeekDay(iIndex).AddItem DllLoadResString(CLng(5425)), wd_thursday
        Me.ComboWeekDay(iIndex).AddItem DllLoadResString(CLng(5426)), wd_friday
        Me.ComboWeekDay(iIndex).AddItem DllLoadResString(CLng(5427)), wd_saturday
        Me.ComboWeekDay(iIndex).AddItem CH_SPACE, wd_max
        
        Me.ComboSecond(iIndex).Clear
        Me.ComboMinute(iIndex).Clear
        Me.ComboHour(iIndex).Clear
        Me.ComboDay(iIndex).Clear
        Me.ComboMonth(iIndex).Clear
        
        For i = MIN_SECOND To MAX_SECOND
            Me.ComboSecond(iIndex).AddItem i
        Next i
        For i = MIN_MINUTE To MAX_MINUTE
            Me.ComboMinute(iIndex).AddItem i
        Next i
        For i = MIN_HOUR To MAX_HOUR
            Me.ComboHour(iIndex).AddItem i
        Next i
        For i = MIN_DAY To MAX_DAY
            Me.ComboDay(iIndex).AddItem i
        Next i
        For i = MIN_MONTH To MAX_MONTH
            Me.ComboMonth(iIndex).AddItem i
        Next i
    Next iIndex
    
    Me.ComboPeriod.Clear
    Me.ComboPeriod.AddItem LoadResString(5735), PERIOD_NO
    Me.ComboPeriod.AddItem LoadResString(5740), PERIOD_YEARLY
    Me.ComboPeriod.AddItem LoadResString(5739), PERIOD_MONTHLY
    Me.ComboPeriod.AddItem LoadResString(5737), PERIOD_DAYLY
    Me.ComboPeriod.AddItem LoadResString(5736), PERIOD_HOURLY
    Me.ComboPeriod.AddItem LoadResString(5779), PERIOD_MINUTLY
    Me.ComboPeriod.AddItem LoadResString(5738), PERIOD_WEEKLY
    
    'init default
    Me.ComboWeekDay(ID_START).ListIndex = wd_max
    Me.ComboWeekDay(ID_STOP).ListIndex = wd_max
    
    If (sSchedule.usYearStart = DEVIO_UNSIGNIFIANT) Then
        Me.TextYear(ID_START).Text = ""
    Else
        Me.TextYear(ID_START).Text = CStr(sSchedule.usYearStart)
    End If
    If (sSchedule.usYearStop = DEVIO_UNSIGNIFIANT) Then
        Me.TextYear(ID_STOP).Text = ""
    Else
        Me.TextYear(ID_STOP).Text = CStr(sSchedule.usYearStop)
    End If
    If (sSchedule.usMonthStart = DEVIO_UNSIGNIFIANT) Then
        Me.ComboMonth(ID_START).Text = ""
    Else
        Me.ComboMonth(ID_START).Text = CStr(sSchedule.usMonthStart)
    End If
    If (sSchedule.usMonthStop = DEVIO_UNSIGNIFIANT) Then
        Me.ComboMonth(ID_STOP).Text = ""
    Else
        Me.ComboMonth(ID_STOP).Text = CStr(sSchedule.usMonthStop)
    End If
    If (sSchedule.usDayStart = DEVIO_UNSIGNIFIANT) Then
        Me.ComboDay(ID_START).Text = ""
    Else
        Me.ComboDay(ID_START).Text = CStr(sSchedule.usDayStart)
    End If
    If (sSchedule.usDayStop = DEVIO_UNSIGNIFIANT) Then
        Me.ComboDay(ID_STOP).Text = ""
    Else
        Me.ComboDay(ID_STOP).Text = CStr(sSchedule.usDayStop)
    End If
    If (sSchedule.usHourStart = DEVIO_UNSIGNIFIANT) Then
        Me.ComboHour(ID_START).Text = ""
    Else
        Me.ComboHour(ID_START).Text = CStr(sSchedule.usHourStart)
    End If
    If (sSchedule.usHourStop = DEVIO_UNSIGNIFIANT) Then
        Me.ComboHour(ID_STOP).Text = ""
    Else
        Me.ComboHour(ID_STOP).Text = CStr(sSchedule.usHourStop)
    End If
    If (sSchedule.usMinuteStart = DEVIO_UNSIGNIFIANT) Then
        Me.ComboMinute(ID_START).Text = ""
    Else
        Me.ComboMinute(ID_START).Text = CStr(sSchedule.usMinuteStart)
    End If
    If (sSchedule.usMinuteStop = DEVIO_UNSIGNIFIANT) Then
        Me.ComboMinute(ID_STOP).Text = ""
    Else
        Me.ComboMinute(ID_STOP).Text = CStr(sSchedule.usMinuteStop)
    End If
    If (sSchedule.usSecondStart = DEVIO_UNSIGNIFIANT) Then
        Me.ComboSecond(ID_START).Text = ""
    Else
        Me.ComboSecond(ID_START).Text = CStr(sSchedule.usSecondStart)
    End If
    If (sSchedule.usSecondStop = DEVIO_UNSIGNIFIANT) Then
        Me.ComboSecond(ID_STOP).Text = ""
    Else
        Me.ComboSecond(ID_STOP).Text = CStr(sSchedule.usSecondStop)
    End If
    
    If (sSchedule.usWeekDayStart <> DEVIO_UNSIGNIFIANT) Then
        Me.ComboWeekDay(ID_START).ListIndex = sSchedule.usWeekDayStart
    End If
    If (sSchedule.usWeekDayStop <> DEVIO_UNSIGNIFIANT) Then
        Me.ComboWeekDay(ID_START).ListIndex = sSchedule.usWeekDayStop
    End If
    
    Me.OptionTimeZone(sSchedule.iTimeZone).Value = True
    
    'test si plage
    Me.CheckRange.Value = Checked
    
    If sSchedule.usSecondStart = sSchedule.usSecondStop _
    And sSchedule.usMinuteStart = sSchedule.usMinuteStop _
    And sSchedule.usHourStart = sSchedule.usHourStop _
    And sSchedule.usDayStart = sSchedule.usDayStop _
    And sSchedule.usMonthStart = sSchedule.usMonthStop _
    And sSchedule.usYearStart = sSchedule.usYearStop _
    And sSchedule.usWeekDayStart = sSchedule.usWeekDayStop _
    Then
        'si nouveau planing
        If sSchedule.usSecondStart = DEVIO_UNSIGNIFIANT _
        And sSchedule.usMinuteStart = DEVIO_UNSIGNIFIANT _
        And sSchedule.usHourStart = DEVIO_UNSIGNIFIANT _
        And sSchedule.usDayStart = DEVIO_UNSIGNIFIANT _
        And sSchedule.usMonthStart = DEVIO_UNSIGNIFIANT _
        And sSchedule.usYearStart = DEVIO_UNSIGNIFIANT _
        And sSchedule.usWeekDayStart = DEVIO_UNSIGNIFIANT _
        Then
            'depend du type de tache
            If sSchedule.bRange = False Then
                Me.CheckRange.Value = Unchecked
            'Else
                'Me.CheckRange.Value = Unchecked
            End If
            'ne pas verifier les champs pour la periodicite
            bNoCheckPeriod = True
        Else
            Me.CheckRange.Value = Unchecked
        End If
    'Else
        'Me.CheckRange.Value = Checked
    End If
    
    
    If bNoCheckPeriod = True Then
        Me.ComboPeriod.ListIndex = PERIOD_NO
    Else
        If sSchedule.usWeekDayStart = DEVIO_UNSIGNIFIANT Then
            If sSchedule.usMinuteStart = DEVIO_UNSIGNIFIANT Then
                Me.ComboPeriod.ListIndex = PERIOD_MINUTLY
            Else
                If sSchedule.usHourStart = DEVIO_UNSIGNIFIANT Then
                    Me.ComboPeriod.ListIndex = PERIOD_HOURLY
                Else
                    If sSchedule.usDayStart = DEVIO_UNSIGNIFIANT Then
                        Me.ComboPeriod.ListIndex = PERIOD_DAYLY
                    Else
                        If sSchedule.usMonthStart = DEVIO_UNSIGNIFIANT Then
                            Me.ComboPeriod.ListIndex = PERIOD_MONTHLY
                        Else
                            If sSchedule.usYearStart = DEVIO_UNSIGNIFIANT Then
                                Me.ComboPeriod.ListIndex = PERIOD_YEARLY
                            Else
                                Me.ComboPeriod.ListIndex = PERIOD_NO
                            End If
                        End If
                    End If
                End If
            End If
        Else
            Me.ComboPeriod.ListIndex = PERIOD_WEEKLY
        End If
    End If
    
    'si version exploitation modif impossible
    If (G_usFctDevioStudio = FCT_EXPLOITATION) Then
        Me.BtValider.Enabled = False
    End If
    
End Sub

Private Function CheckPlanning() As Boolean
Dim iControl As Integer
Dim iIndex As Integer
Dim iYear4 As Integer

    CheckPlanning = True
    
    If Me.CheckRange.Value = Checked Then
        iControl = ID_STOP
    Else
        iControl = ID_START
    End If
    
    'controles saisies
    For iIndex = ID_START To iControl
        If (Me.TextYear(iIndex).Enabled = True And Me.TextYear(iIndex).Text = "") _
        Or (Me.ComboMonth(iIndex).Enabled = True And Me.ComboMonth(iIndex).Text = "") _
        Or (Me.ComboDay(iIndex).Enabled = True And Me.ComboDay(iIndex).Text = "") _
        Or (Me.ComboHour(iIndex).Enabled = True And Me.ComboHour(iIndex).Text = "") _
        Or (Me.ComboMinute(iIndex).Enabled = True And Me.ComboMinute(iIndex).Text = "") _
        Or (Me.ComboSecond(iIndex).Enabled = True And Me.ComboSecond(iIndex).Text = "") _
        Or (Me.ComboWeekDay(iIndex).Enabled = True And Me.ComboWeekDay(iIndex).Text = "") _
        Then
            CheckPlanning = False
        End If
    
        'controles dates
        If Me.ComboDay(iIndex).Text <> "" Then
            Select Case CInt(Me.ComboDay(iIndex).Text)
            Case 31
                If Me.ComboMonth(iIndex).Text = "2" _
                Or Me.ComboMonth(iIndex).Text = "4" _
                Or Me.ComboMonth(iIndex).Text = "6" _
                Or Me.ComboMonth(iIndex).Text = "9" _
                Or Me.ComboMonth(iIndex).Text = "11" _
                Then
                    CheckPlanning = False
                End If
                
            Case 30
                If Me.ComboMonth(iIndex).Text = "2" Then
                    CheckPlanning = False
                End If
                
            Case 29
                If Me.ComboMonth(iIndex).Text = "2" Then
                    If Me.TextYear(iIndex).Text <> "" Then
                        iYear4 = (CInt(Me.TextYear(iIndex).Text)) Mod 4
                        If iYear4 <> 0 Then
                            CheckPlanning = False
                        Else
                            iYear4 = (CInt(Me.TextYear(iIndex).Text)) Mod 400
                            If iYear4 = 0 Then
                                CheckPlanning = False
                            End If
                        End If
                    End If
                End If
                
            End Select
            
        End If
    Next iIndex
    
End Function
