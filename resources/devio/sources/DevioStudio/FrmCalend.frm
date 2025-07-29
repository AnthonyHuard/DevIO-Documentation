VERSION 5.00
Object = "{8E27C92E-1264-101C-8A2F-040224009C02}#7.0#0"; "MSCAL.OCX"
Begin VB.Form FrmCalendar 
   BorderStyle     =   3  'Fixed Dialog
   Caption         =   "Calendar"
   ClientHeight    =   4545
   ClientLeft      =   45
   ClientTop       =   225
   ClientWidth     =   9045
   Icon            =   "FrmCalend.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   LockControls    =   -1  'True
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   4545
   ScaleWidth      =   9045
   ShowInTaskbar   =   0   'False
   StartUpPosition =   1  'CenterOwner
   Tag             =   "5188"
   Begin MSACAL.Calendar Calendrier 
      Height          =   3255
      Left            =   240
      TabIndex        =   2
      Top             =   360
      Width           =   8535
      _Version        =   524288
      _ExtentX        =   15055
      _ExtentY        =   5741
      _StockProps     =   1
      BackColor       =   12632256
      Year            =   2002
      Month           =   3
      Day             =   7
      DayLength       =   1
      MonthLength     =   2
      DayFontColor    =   0
      FirstDay        =   2
      GridCellEffect  =   1
      GridFontColor   =   10485760
      GridLinesColor  =   -2147483632
      ShowDateSelectors=   -1  'True
      ShowDays        =   -1  'True
      ShowHorizontalGrid=   -1  'True
      ShowTitle       =   0   'False
      ShowVerticalGrid=   -1  'True
      TitleFontColor  =   10485760
      ValueIsNull     =   0   'False
      BeginProperty DayFont {0BE35203-8F91-11CE-9DE3-00AA004BB851} 
         Name            =   "MS Sans Serif"
         Size            =   8.25
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      BeginProperty GridFont {0BE35203-8F91-11CE-9DE3-00AA004BB851} 
         Name            =   "MS Sans Serif"
         Size            =   8.25
         Charset         =   0
         Weight          =   400
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
      BeginProperty TitleFont {0BE35203-8F91-11CE-9DE3-00AA004BB851} 
         Name            =   "Arial"
         Size            =   12
         Charset         =   0
         Weight          =   700
         Underline       =   0   'False
         Italic          =   0   'False
         Strikethrough   =   0   'False
      EndProperty
   End
   Begin VB.CommandButton BtAnnuler 
      Caption         =   "Annuler"
      Height          =   375
      Left            =   7200
      TabIndex        =   1
      Tag             =   "5018"
      Top             =   3840
      Width           =   1455
   End
   Begin VB.CommandButton BtValider 
      Caption         =   "Valider"
      Height          =   375
      Left            =   5520
      TabIndex        =   0
      Tag             =   "5017"
      Top             =   3840
      Width           =   1455
   End
End
Attribute VB_Name = "FrmCalendar"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False


Private Sub BtAnnuler_Click()
    G_szDate = CHAINE_VIDE
    Unload Me
End Sub

Private Sub BtValider_Click()
    G_szDate = Me.Calendrier
    Unload Me
End Sub



Private Sub Form_KeyDown(KeyCode As Integer, Shift As Integer)
    'si c'est la touche ECHAP on ferme la fenetre
    If (KeyCode = vbKeyEscape) Then
        BtAnnuler_Click
    End If
    If (KeyCode = vbKeyReturn) Then
        'si version exploitation modif impossible
        'If (G_bFrmCalendarValider = True) Then
        If (G_usFctDevioStudio = FCT_EXPLOITATION) Then
           BtValider_Click
        End If
    End If

End Sub

Private Sub Form_Load()
    DllLoadResStrings Me
    Calendrier.Today
    G_szDate = CHAINE_VIDE
    'si version exploitation modif impossible
    'If (G_bFrmCalendarValider = False) Then
    'If (G_usFctDevioStudio = FCT_EXPLOITATION) Then
    '    Me.BtValider.Enabled = False
    'End If
    
End Sub
