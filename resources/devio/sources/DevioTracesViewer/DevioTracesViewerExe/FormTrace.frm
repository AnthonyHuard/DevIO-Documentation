VERSION 5.00
Object = "{3B7C8863-D78F-101B-B9B5-04021C009402}#1.2#0"; "richtx32.ocx"
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
Begin VB.Form FormTrace 
   Caption         =   "FormTrace"
   ClientHeight    =   7275
   ClientLeft      =   60
   ClientTop       =   450
   ClientWidth     =   10095
   Icon            =   "FormTrace.frx":0000
   LinkTopic       =   "Form1"
   MDIChild        =   -1  'True
   NegotiateMenus  =   0   'False
   ScaleHeight     =   7275
   ScaleWidth      =   10095
   Begin VB.CommandButton CommandPrevious 
      Caption         =   "<<"
      Enabled         =   0   'False
      Height          =   255
      Left            =   960
      TabIndex        =   4
      Top             =   0
      Visible         =   0   'False
      Width           =   495
   End
   Begin VB.CommandButton CommandNext 
      Caption         =   ">>"
      Enabled         =   0   'False
      Height          =   255
      Left            =   1440
      TabIndex        =   3
      Top             =   0
      Visible         =   0   'False
      Width           =   495
   End
   Begin MSComctlLib.StatusBar StatusBarFile 
      Align           =   2  'Align Bottom
      Height          =   255
      Left            =   0
      TabIndex        =   1
      Top             =   7020
      Width           =   10095
      _ExtentX        =   17806
      _ExtentY        =   450
      _Version        =   393216
      BeginProperty Panels {8E3867A5-8586-11D1-B16A-00C0F0283628} 
         NumPanels       =   2
         BeginProperty Panel1 {8E3867AB-8586-11D1-B16A-00C0F0283628} 
            Alignment       =   2
            Bevel           =   0
            Text            =   "Fichiers type : "
            TextSave        =   "Fichiers type : "
         EndProperty
         BeginProperty Panel2 {8E3867AB-8586-11D1-B16A-00C0F0283628} 
            AutoSize        =   1
            Object.Width           =   14711
         EndProperty
      EndProperty
   End
   Begin RichTextLib.RichTextBox rtbTrace 
      Height          =   855
      Left            =   0
      TabIndex        =   0
      Top             =   480
      Width           =   975
      _ExtentX        =   1720
      _ExtentY        =   1508
      _Version        =   393217
      Enabled         =   -1  'True
      HideSelection   =   0   'False
      ReadOnly        =   -1  'True
      ScrollBars      =   3
      DisableNoScroll =   -1  'True
      TextRTF         =   $"FormTrace.frx":030A
   End
   Begin MSComctlLib.StatusBar StatusBarScroll 
      Align           =   1  'Align Top
      Height          =   255
      Left            =   0
      TabIndex        =   2
      Top             =   0
      Visible         =   0   'False
      Width           =   10095
      _ExtentX        =   17806
      _ExtentY        =   450
      _Version        =   393216
      BeginProperty Panels {8E3867A5-8586-11D1-B16A-00C0F0283628} 
         NumPanels       =   3
         BeginProperty Panel1 {8E3867AB-8586-11D1-B16A-00C0F0283628} 
            Alignment       =   1
            Bevel           =   0
         EndProperty
         BeginProperty Panel2 {8E3867AB-8586-11D1-B16A-00C0F0283628} 
            Alignment       =   1
            Bevel           =   0
         EndProperty
         BeginProperty Panel3 {8E3867AB-8586-11D1-B16A-00C0F0283628} 
            AutoSize        =   1
            Bevel           =   0
            Object.Width           =   12621
            Text            =   "Canal (/) : "
            TextSave        =   "Canal (/) : "
         EndProperty
      EndProperty
   End
End
Attribute VB_Name = "FormTrace"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit


Const STR_COMMAND_PREVIOUS = "Précédent"
Const STR_COMMAND_NEXT = "Suivant"

Enum PANEL_CHANNEL
    PANEL_CHANNEL_FIRST
    PANEL_CHANNEL_PREVIOUS
    PANEL_CHANNEL_NEXT
    PANEL_CHANNEL_NAME
End Enum


Dim iForm As Integer
Dim vCursor As Variant
Dim iChannel As Integer


Private Sub Form_Activate()
    gContext.iActiveForm = iForm
End Sub


Private Sub Form_Deactivate()
    gContext.iActiveForm = FORM_MAX
End Sub

Private Sub CommandPrevious_Click()
    Call ScrollChannel(-1)
End Sub

Private Sub CommandNext_Click()
    Call ScrollChannel(1)
End Sub

Private Sub StatusBarScroll_PanelClick(ByVal Panel As MSComctlLib.Panel)
    If Panel = STR_COMMAND_PREVIOUS Then
        Call ScrollChannel(-1)
    ElseIf Panel = STR_COMMAND_NEXT Then
        Call ScrollChannel(1)
    End If
End Sub

Private Sub Form_Load()
Dim iTab As Integer

    'memo de l'indice de Form
    iForm = gContext.iActiveForm
    iChannel = 0
    
    Select Case iForm
    Case FORM_CHANNEL
        Me.StatusBarScroll.Visible = True
        Me.rtbTrace.Top = Me.StatusBarScroll.Top + Me.StatusBarScroll.Height
        Me.rtbTrace.Left = 0
        Me.CommandPrevious.Enabled = True
        Me.CommandNext.Enabled = True
        Me.CommandPrevious.Visible = True
        Me.CommandNext.Visible = True
        
        iTab = 0
        Me.CommandPrevious.TabIndex = IncrementTabulation(iTab)
        Me.CommandNext.TabIndex = IncrementTabulation(iTab)
    Case Else
        Me.rtbTrace.Top = 0
        Me.rtbTrace.Left = 0
    End Select
    
    'Me.StatusBarScroll.Panels(PANEL_CHANNEL_PREVIOUS).Text = STR_COMMAND_PREVIOUS
    'Me.StatusBarScroll.Panels(PANEL_CHANNEL_NEXT).Text = STR_COMMAND_NEXT
    
End Sub

Private Sub Form_Resize()
Dim iHeight As Integer

    Me.rtbTrace.Width = Me.Width - 100
    
    If Me.StatusBarFile.Visible = False Then
        iHeight = Me.Height - 465
    Else
        iHeight = Me.Height - Me.StatusBarFile.Height - 465
    End If
    
    If iHeight > 0 Then
        Me.rtbTrace.Height = iHeight
    End If
   
End Sub


Private Sub Form_Unload(Cancel As Integer)
    If gbUnload = False Then
        Cancel = True
        Me.Visible = False
        MDIFormMain.menuTrace(iForm).Checked = False
        Call CheckUnicActiveForm
    End If
End Sub

Private Sub ScrollChannel(iStep As Integer)

    If gContext.iChannel > 1 Then
        giActiveChannel = giActiveChannel + iStep
        
        'bouclage
        If giActiveChannel < 0 Then
            giActiveChannel = gContext.iChannel - 1
        ElseIf giActiveChannel >= gContext.iChannel Then
            giActiveChannel = 0
        End If
        
        Call ViewChannelSelect(giActiveChannel)
    End If

End Sub

Public Sub ViewChannelSelect(iChannel As Integer)
    Me.StatusBarFile.Panels(PANEL_FILE_NAME).Text = gChannel(iChannel).szFileType
    Me.StatusBarScroll.Panels(PANEL_CHANNEL_NAME) = "Canal ( " & iChannel + 1 & " / " & gContext.iChannel & " ) : " & gChannel(iChannel).szChannel
    Call Me.rtbTrace.LoadFile(gContext.szPathFileView & "\" & gChannel(iChannel).szFilePrefix & EXT_FILE_CHANNEL, rtfText)
    Me.rtbTrace.SelStart = gChannel(giActiveChannel).vSelStart
    If gChannel(giActiveChannel).vSelLength > 0 Then
        Me.rtbTrace.SelLength = gChannel(giActiveChannel).vSelLength
    End If
End Sub

Public Function SearchText() As Boolean
Dim vSearch As Variant

    vSearch = -1
    
    If gSearch.bCasse = False And gSearch.bWord = False Then
        vSearch = Me.rtbTrace.Find(gSearch.szSearch, vCursor)
    ElseIf gSearch.bCasse = False And gSearch.bWord = True Then
        vSearch = Me.rtbTrace.Find(gSearch.szSearch, vCursor, , rtfWholeWord)
    ElseIf gSearch.bCasse = True And gSearch.bWord = False Then
        vSearch = Me.rtbTrace.Find(gSearch.szSearch, vCursor, , rtfMatchCase)
    ElseIf gSearch.bCasse = True And gSearch.bWord = True Then
        vSearch = Me.rtbTrace.Find(gSearch.szSearch, vCursor, , rtfMatchCase Or rtfWholeWord)
    End If
    
    If vSearch <> -1 Then
        Me.rtbTrace.SelStart = vSearch
        Me.rtbTrace.SelLength = Len(gSearch.szSearch)
        vCursor = vSearch + Len(gSearch.szSearch)
        SearchText = True
    Else
        SearchText = False
    End If

End Function

Public Function SearchDate(szTime As String) As Boolean
Dim vSearch As Variant

    vSearch = -1
    
    vSearch = Me.rtbTrace.Find(szTime, 0)
    
    If vSearch <> -1 Then
        Me.rtbTrace.SelStart = vSearch
        Me.rtbTrace.SelLength = Len(szTime)
        vCursor = vSearch
        SearchDate = True
    Else
        SearchDate = False
    End If

End Function

Private Sub rtbTrace_Click()
    'vCursor = Me.rtbTrace.SelStart + Me.rtbTrace.SelLength
    vCursor = Me.rtbTrace.SelStart
    
    If iForm = FORM_CHANNEL Then
        gChannel(giActiveChannel).vSelStart = Me.rtbTrace.SelStart
        gChannel(giActiveChannel).vSelLength = Me.rtbTrace.SelLength
    End If
    
End Sub

Public Sub InitCursor()
    vCursor = 0
End Sub
