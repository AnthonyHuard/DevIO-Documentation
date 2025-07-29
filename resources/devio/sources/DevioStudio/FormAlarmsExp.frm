VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
Begin VB.Form FormAlarmsExp 
   Caption         =   "Alarmes."
   ClientHeight    =   5655
   ClientLeft      =   120
   ClientTop       =   450
   ClientWidth     =   13335
   Icon            =   "FormAlarmsExp.frx":0000
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   5655
   ScaleWidth      =   13335
   ShowInTaskbar   =   0   'False
   StartUpPosition =   2  'CenterScreen
   Tag             =   "5819"
   Begin VB.Frame frameAlarm 
      BorderStyle     =   0  'None
      Height          =   615
      Left            =   120
      TabIndex        =   2
      Top             =   4920
      Width           =   9855
      Begin VB.CommandButton commandDel 
         Caption         =   "Supprimer"
         Height          =   375
         Left            =   8520
         TabIndex        =   12
         Tag             =   "5825"
         Top             =   120
         Width           =   1215
      End
      Begin VB.CommandButton commandSet 
         Caption         =   "Set"
         Height          =   375
         Left            =   7200
         TabIndex        =   11
         Tag             =   "5824"
         Top             =   120
         Width           =   1215
      End
      Begin VB.TextBox textValue 
         Height          =   285
         Left            =   5520
         TabIndex        =   9
         Top             =   120
         Width           =   1215
      End
      Begin VB.TextBox textStatus 
         Height          =   285
         Left            =   3960
         TabIndex        =   7
         Top             =   120
         Width           =   615
      End
      Begin VB.TextBox textInstance 
         Height          =   285
         Left            =   2400
         TabIndex        =   5
         Top             =   120
         Width           =   615
      End
      Begin VB.TextBox textID 
         Height          =   285
         Left            =   600
         TabIndex        =   3
         Top             =   120
         Width           =   615
      End
      Begin VB.Label labelValue 
         Alignment       =   1  'Right Justify
         Caption         =   "Valeur : "
         Height          =   255
         Left            =   4800
         TabIndex        =   10
         Tag             =   "5823"
         Top             =   120
         Width           =   615
      End
      Begin VB.Label labelStatus 
         Alignment       =   1  'Right Justify
         Caption         =   "Statut : "
         Height          =   255
         Left            =   3240
         TabIndex        =   8
         Tag             =   "5822"
         Top             =   120
         Width           =   615
      End
      Begin VB.Label labelInstance 
         Alignment       =   1  'Right Justify
         Caption         =   "Instance : "
         Height          =   255
         Left            =   1440
         TabIndex        =   6
         Tag             =   "5821"
         Top             =   120
         Width           =   855
      End
      Begin VB.Label labelID 
         Alignment       =   1  'Right Justify
         Caption         =   "ID : "
         Height          =   255
         Left            =   120
         TabIndex        =   4
         Tag             =   "5820"
         Top             =   120
         Width           =   375
      End
   End
   Begin MSComctlLib.ListView lvAlarms 
      Height          =   4695
      Left            =   120
      TabIndex        =   0
      Top             =   120
      Width           =   13095
      _ExtentX        =   23098
      _ExtentY        =   8281
      View            =   3
      Sorted          =   -1  'True
      LabelWrap       =   -1  'True
      HideSelection   =   -1  'True
      FullRowSelect   =   -1  'True
      _Version        =   393217
      ForeColor       =   -2147483640
      BackColor       =   -2147483643
      BorderStyle     =   1
      Appearance      =   1
      NumItems        =   0
   End
   Begin VB.Label labelCast 
      Caption         =   "ID : "
      Height          =   255
      Left            =   0
      TabIndex        =   1
      Top             =   0
      Visible         =   0   'False
      Width           =   855
   End
End
Attribute VB_Name = "FormAlarmsExp"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Const MIN_WIDTH = 10300
Const MIN_HEIGHT = 5000

Dim lWidth As Long
Dim lHeight As Long


Private Sub Form_Load()
Dim clmAdd As ColumnHeader

    DllLoadResStrings Me
    
    lWidth = Me.Width
    lHeight = Me.Height
    
    Set clmAdd = Me.lvAlarms.ColumnHeaders.Add(Text:=DllLoadResString(5826), Width:=500)
    Set clmAdd = Me.lvAlarms.ColumnHeaders.Add(Text:=DllLoadResString(5827), Width:=1100)
    Set clmAdd = Me.lvAlarms.ColumnHeaders.Add(Text:=DllLoadResString(5828), Width:=800)
    Set clmAdd = Me.lvAlarms.ColumnHeaders.Add(Text:=DllLoadResString(5829), Width:=600)
    Set clmAdd = Me.lvAlarms.ColumnHeaders.Add(Text:=DllLoadResString(5830), Width:=1000)
    Set clmAdd = Me.lvAlarms.ColumnHeaders.Add(Text:=DllLoadResString(5831), Width:=1100)
    Set clmAdd = Me.lvAlarms.ColumnHeaders.Add(Text:=DllLoadResString(5832), Width:=1100)
    Set clmAdd = Me.lvAlarms.ColumnHeaders.Add(Text:=DllLoadResString(5833), Width:=1100)
    Set clmAdd = Me.lvAlarms.ColumnHeaders.Add(Text:=DllLoadResString(5834), Width:=600)
    Set clmAdd = Me.lvAlarms.ColumnHeaders.Add(Text:=DllLoadResString(5835), Width:=600)
    Set clmAdd = Me.lvAlarms.ColumnHeaders.Add(Text:=DllLoadResString(5836), Width:=500)
    Set clmAdd = Me.lvAlarms.ColumnHeaders.Add(Text:="DllLoadResString(5837)", Width:=1000)
    Set clmAdd = Me.lvAlarms.ColumnHeaders.Add(Text:=" ", Width:=300)
    Set clmAdd = Me.lvAlarms.ColumnHeaders.Add(Text:=DllLoadResString(5838), Width:=500)
    Set clmAdd = Me.lvAlarms.ColumnHeaders.Add(Text:=DllLoadResString(5839), Width:=1000)
    Set clmAdd = Me.lvAlarms.ColumnHeaders.Add(Text:=DllLoadResString(5840), Width:=1100)
    
    Call ListAlarms
    
End Sub

Private Sub Form_Resize()

    If Me.Height < MIN_HEIGHT Then
        Me.Height = MIN_HEIGHT
    End If
    Me.lvAlarms.Height = Me.lvAlarms.Height + (Me.Height - lHeight)
    Me.frameAlarm.Top = Me.frameAlarm.Top + (Me.Height - lHeight)
    lHeight = Me.Height
    
    If Me.Width < MIN_WIDTH Then
        Me.Width = MIN_WIDTH
    End If
    Me.lvAlarms.Width = Me.lvAlarms.Width + (Me.Width - lWidth)
    lWidth = Me.Width
    
End Sub

Private Sub textID_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.textID, KeyAscii, False, -1)
End Sub

Private Sub textInstance_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.textInstance, KeyAscii, False, -1)
End Sub

Private Sub textStatus_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.textStatus, KeyAscii, False, -1)
End Sub

Private Sub textValue_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.textValue, KeyAscii, True, 0)
End Sub

Private Sub commandSet_Click()
Dim Error As Long

    If Me.textID.Text <> "" And Me.textInstance.Text <> "" And Me.textStatus.Text <> "" And Me.textValue.Text <> "" Then
        Error = DevIOEXPVBSetAlarm(CLng(Me.textID.Text), CLng(Me.textInstance.Text), CLng(Me.textStatus.Text), CDbl(Me.textValue.Text))
        
        Select Case Error
        Case DEVIO_OK
            'OK
        Case DEVIO_NO_DATA
             Call MsgBox(DllLoadResString(5841), vbExclamation + vbOKOnly, Me.commandSet.Caption)
        Case DEVIO_BAD_PARAMETERS
            Call MsgBox(DllLoadResString(5842), vbExclamation + vbOKOnly, Me.commandSet.Caption)
        Case Else
            Call MsgBox("DevIOEXPVBSetAlarm " & DllLoadResString(5844) & " " & Error, vbCritical + vbOKOnly, Me.commandSet.Caption)
        End Select
        
        Call ListAlarms
    Else
        Call MsgBox("DllLoadResString(5843)", vbExclamation + vbOKOnly, Me.commandSet.Caption)
    End If
    
End Sub

Private Sub commandDel_Click()
Dim Error As Long

    If Me.textID.Text <> "" And Me.textInstance.Text <> "" Then
        Error = DevIOEXPVBDeleteAlarmInstance(CLng(Me.textID.Text), CLng(Me.textInstance.Text))
        
        Select Case Error
        Case DEVIO_OK
            'OK
        Case DEVIO_NO_DATA
             Call MsgBox(DllLoadResString(5841), vbExclamation + vbOKOnly, Me.commandDel.Caption)
        Case DEVIO_NOT_FOUND
            Call MsgBox(DllLoadResString(5845), vbExclamation + vbOKOnly, Me.commandDel.Caption)
        Case DEVIO_BAD_PARAMETERS
            Call MsgBox(DllLoadResString(5846), vbExclamation + vbOKOnly, Me.commandDel.Caption)
        Case Else
            Call MsgBox("DevIOEXPVBSetAlarm " & DllLoadResString(5844) & " " & Error, vbCritical + vbOKOnly, Me.commandDel.Caption)
        End Select
        
        Call ListAlarms
    Else
        Call MsgBox(DllLoadResString(5847), vbExclamation + vbOKOnly, Me.commandDel.Caption)
    End If
    
End Sub

Private Sub lvAlarms_Click()
    
    Me.textID.Text = Me.lvAlarms.SelectedItem.Text
    Me.textInstance.Text = Me.lvAlarms.SelectedItem.SubItems(2)
    Me.textStatus.Text = Me.lvAlarms.SelectedItem.SubItems(3)
    Me.textValue.Text = Me.lvAlarms.SelectedItem.SubItems(4)
    
End Sub

Private Sub ListAlarms()
Dim NbAlarms As Long
Dim Address As Long
Dim Error As Long
Dim l As Long
Dim ID As Long, NbInstances As Long, Source As Long, Cycle As Long, Pulse As Long, Mask As Long, INF As Long, SUP As Long, Link As Long
Dim Name As String, Description As String, Equipment As String
Dim VInf As Double, VSup As Double, value As Double
Dim Instance As Long, State As Long
Dim i As Integer
Dim itmadd As ListItem
Dim iSubItem As Integer

    Me.lvAlarms.ListItems.Clear
    
    Error = DevIOEXPVBGetAlarmsList(NbAlarms, Address)
    Select Case Error
    Case 0
        If NbAlarms > 0 Then
            For l = 0 To NbAlarms - 1
                Name = String(DEVIO_LEN_OBJECT_NAME + 1, 0)
                Description = String(DEVIO_LEN_OBJECT_DESCRIPTION + 1, 0)
                Equipment = String(DEVIO_LEN_OBJECT_NAME + 1, 0)
            
                Error = DevIOEXPVBGetAlarmDetail(l, Address, ID, NbInstances, Name, Description, Equipment, Source, Cycle, Pulse, Mask, INF, VInf, SUP, VSup, Link)
                
                Me.labelCast.Caption = Name
                Name = Me.labelCast.Caption
                Me.labelCast.Caption = Description
                Description = Me.labelCast.Caption
                Me.labelCast.Caption = Equipment
                Equipment = Me.labelCast.Caption
                
                For i = 0 To NbInstances - 1
                    Error = DevIOEXPVBGetAlarmInstance(l, Address, i, Instance, State, value)
                    
                    Set itmadd = lvAlarms.ListItems.Add(Text:=ID)
                    Call itmadd.ListSubItems.Add(Text:=Name)
                    Call itmadd.ListSubItems.Add(Text:=Instance)
                    Call itmadd.ListSubItems.Add(Text:=State)
                    Call itmadd.ListSubItems.Add(Text:=value)
                    Call itmadd.ListSubItems.Add(Text:=Description)
                    Call itmadd.ListSubItems.Add(Text:=Equipment)
                    
                    Call itmadd.ListSubItems.Add(Text:=GetMnemoDico(Source))
                    
                    Call itmadd.ListSubItems.Add(Text:=Cycle)
                    
                    Select Case Pulse
                    Case 0
                        Call itmadd.ListSubItems.Add(Text:="")
                    Case 1
                        Call itmadd.ListSubItems.Add(Text:=DllLoadResString(5851))
                    Case 2
                        Call itmadd.ListSubItems.Add(Text:=DllLoadResString(5852))
                    Case 3
                        Call itmadd.ListSubItems.Add(Text:=DllLoadResString(5853))
                    Case Else
                        Call itmadd.ListSubItems.Add(Text:="??")
                    End Select
                    
                    Select Case INF
                    Case 0
                        Call itmadd.ListSubItems.Add(Text:="")
                    Case 1
                        Call itmadd.ListSubItems.Add(Text:="==")
                    Case 2
                        Call itmadd.ListSubItems.Add(Text:="<>")
                    Case 3
                        Call itmadd.ListSubItems.Add(Text:="??")
                    Case 4
                        Call itmadd.ListSubItems.Add(Text:="??")
                    Case 5
                        Call itmadd.ListSubItems.Add(Text:="<")
                    Case 6
                        Call itmadd.ListSubItems.Add(Text:="<=")
                    Case Else
                        Call itmadd.ListSubItems.Add(Text:="??")
                    End Select
                    
                    Call itmadd.ListSubItems.Add(Text:=VInf)
                    
                    Select Case Link
                    Case 0
                        Call itmadd.ListSubItems.Add(Text:="")
                    Case 1
                        Call itmadd.ListSubItems.Add(Text:=DllLoadResString(5849))
                    Case 2
                        Call itmadd.ListSubItems.Add(Text:=DllLoadResString(5850))
                    Case Else
                        Call itmadd.ListSubItems.Add(Text:="??")
                    End Select
                    
                    Select Case SUP
                    Case 0
                        Call itmadd.ListSubItems.Add(Text:="")
                    Case 1
                        Call itmadd.ListSubItems.Add(Text:="==")
                    Case 2
                        Call itmadd.ListSubItems.Add(Text:="<>")
                    Case 3
                        Call itmadd.ListSubItems.Add(Text:=">")
                    Case 4
                        Call itmadd.ListSubItems.Add(Text:=">=")
                    Case 5
                        Call itmadd.ListSubItems.Add(Text:="??")
                    Case 6
                        Call itmadd.ListSubItems.Add(Text:="??")
                    Case Else
                        Call itmadd.ListSubItems.Add(Text:="??")
                    End Select
                    
                    Call itmadd.ListSubItems.Add(Text:=VSup)
                    Call itmadd.ListSubItems.Add(Text:=GetMnemoDico(Mask))
                    
                Next i
            Next l
        End If
        
        Error = DevIOEXPVBFreeAlarmsList(NbAlarms, Address)
        
    Case DEVIO_NO_DATA
        Call MsgBox(DllLoadResString(5848), vbExclamation + vbOKOnly, "")
    Case Else
         Call MsgBox("DevIOEXPVBGetAlarmsList " & DllLoadResString(5844) & " " & Error, vbCritical + vbOKOnly, "")
    End Select
    
End Sub

