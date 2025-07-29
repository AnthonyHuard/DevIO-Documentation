VERSION 5.00
Object = "{BDC217C8-ED16-11CD-956C-0000C04E4C0A}#1.1#0"; "TABCTL32.OCX"
Begin VB.Form FormChannelSelect 
   BorderStyle     =   4  'Fixed ToolWindow
   Caption         =   "FormDevioChanel"
   ClientHeight    =   4815
   ClientLeft      =   45
   ClientTop       =   315
   ClientWidth     =   8775
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   4815
   ScaleWidth      =   8775
   ShowInTaskbar   =   0   'False
   StartUpPosition =   1  'CenterOwner
   Tag             =   "120"
   Begin VB.ComboBox cbCount 
      Height          =   315
      Left            =   2160
      Style           =   2  'Dropdown List
      TabIndex        =   1
      Top             =   120
      Width           =   615
   End
   Begin VB.CommandButton CmdOK 
      Caption         =   "CmdOK"
      Height          =   375
      Left            =   7080
      TabIndex        =   0
      Tag             =   "130"
      Top             =   4320
      Width           =   1335
   End
   Begin TabDlg.SSTab sstabChannel 
      Height          =   3615
      Left            =   120
      TabIndex        =   3
      Top             =   600
      Width           =   8535
      _ExtentX        =   15055
      _ExtentY        =   6376
      _Version        =   393216
      Tabs            =   8
      TabsPerRow      =   4
      TabHeight       =   520
      TabCaption(0)   =   "Channel.1"
      TabPicture(0)   =   "FormChannelSelect.frx":0000
      Tab(0).ControlEnabled=   -1  'True
      Tab(0).Control(0)=   "LabelDesc(0)"
      Tab(0).Control(0).Enabled=   0   'False
      Tab(0).Control(1)=   "LabelChanel(0)"
      Tab(0).Control(1).Enabled=   0   'False
      Tab(0).Control(2)=   "LabelParameter(0)"
      Tab(0).Control(2).Enabled=   0   'False
      Tab(0).Control(3)=   "cbChanel(0)"
      Tab(0).Control(3).Enabled=   0   'False
      Tab(0).Control(4)=   "cbParam(0)"
      Tab(0).Control(4).Enabled=   0   'False
      Tab(0).Control(5)=   "FrameConnection(0)"
      Tab(0).Control(5).Enabled=   0   'False
      Tab(0).ControlCount=   6
      TabCaption(1)   =   "Channel.2"
      TabPicture(1)   =   "FormChannelSelect.frx":001C
      Tab(1).ControlEnabled=   0   'False
      Tab(1).Control(0)=   "LabelDesc(1)"
      Tab(1).Control(0).Enabled=   0   'False
      Tab(1).Control(1)=   "LabelParameter(1)"
      Tab(1).Control(1).Enabled=   0   'False
      Tab(1).Control(2)=   "LabelChanel(1)"
      Tab(1).Control(2).Enabled=   0   'False
      Tab(1).Control(3)=   "LabelP2(1)"
      Tab(1).Control(3).Enabled=   0   'False
      Tab(1).Control(4)=   "LabelP3(1)"
      Tab(1).Control(4).Enabled=   0   'False
      Tab(1).Control(5)=   "LabelP1(1)"
      Tab(1).Control(5).Enabled=   0   'False
      Tab(1).Control(6)=   "FrameConnection(1)"
      Tab(1).Control(6).Enabled=   0   'False
      Tab(1).Control(7)=   "cbParam(1)"
      Tab(1).Control(7).Enabled=   0   'False
      Tab(1).Control(8)=   "cbChanel(1)"
      Tab(1).Control(8).Enabled=   0   'False
      Tab(1).Control(9)=   "CheckUDP(1)"
      Tab(1).Control(9).Enabled=   0   'False
      Tab(1).Control(10)=   "TextIp1(1)"
      Tab(1).Control(10).Enabled=   0   'False
      Tab(1).Control(11)=   "TextIp2(1)"
      Tab(1).Control(11).Enabled=   0   'False
      Tab(1).Control(12)=   "TextIp3(1)"
      Tab(1).Control(12).Enabled=   0   'False
      Tab(1).Control(13)=   "TextIp4(1)"
      Tab(1).Control(13).Enabled=   0   'False
      Tab(1).ControlCount=   14
      TabCaption(2)   =   "Channel.3"
      TabPicture(2)   =   "FormChannelSelect.frx":0038
      Tab(2).ControlEnabled=   0   'False
      Tab(2).Control(0)=   "LabelDesc(2)"
      Tab(2).Control(0).Enabled=   0   'False
      Tab(2).Control(1)=   "LabelParameter(2)"
      Tab(2).Control(1).Enabled=   0   'False
      Tab(2).Control(2)=   "LabelChanel(2)"
      Tab(2).Control(2).Enabled=   0   'False
      Tab(2).Control(3)=   "LabelP1(2)"
      Tab(2).Control(3).Enabled=   0   'False
      Tab(2).Control(4)=   "LabelP2(2)"
      Tab(2).Control(4).Enabled=   0   'False
      Tab(2).Control(5)=   "LabelP3(2)"
      Tab(2).Control(5).Enabled=   0   'False
      Tab(2).Control(6)=   "FrameConnection(2)"
      Tab(2).Control(6).Enabled=   0   'False
      Tab(2).Control(7)=   "cbParam(2)"
      Tab(2).Control(7).Enabled=   0   'False
      Tab(2).Control(8)=   "cbChanel(2)"
      Tab(2).Control(8).Enabled=   0   'False
      Tab(2).Control(9)=   "CheckUDP(2)"
      Tab(2).Control(9).Enabled=   0   'False
      Tab(2).Control(10)=   "TextIp1(2)"
      Tab(2).Control(10).Enabled=   0   'False
      Tab(2).Control(11)=   "TextIp2(2)"
      Tab(2).Control(11).Enabled=   0   'False
      Tab(2).Control(12)=   "TextIp3(2)"
      Tab(2).Control(12).Enabled=   0   'False
      Tab(2).Control(13)=   "TextIp4(2)"
      Tab(2).Control(13).Enabled=   0   'False
      Tab(2).ControlCount=   14
      TabCaption(3)   =   "Channel.4"
      TabPicture(3)   =   "FormChannelSelect.frx":0054
      Tab(3).ControlEnabled=   0   'False
      Tab(3).Control(0)=   "LabelDesc(3)"
      Tab(3).Control(0).Enabled=   0   'False
      Tab(3).Control(1)=   "LabelParameter(3)"
      Tab(3).Control(1).Enabled=   0   'False
      Tab(3).Control(2)=   "LabelChanel(3)"
      Tab(3).Control(2).Enabled=   0   'False
      Tab(3).Control(3)=   "LabelP1(3)"
      Tab(3).Control(3).Enabled=   0   'False
      Tab(3).Control(4)=   "LabelP2(3)"
      Tab(3).Control(4).Enabled=   0   'False
      Tab(3).Control(5)=   "LabelP3(3)"
      Tab(3).Control(5).Enabled=   0   'False
      Tab(3).Control(6)=   "FrameConnection(3)"
      Tab(3).Control(6).Enabled=   0   'False
      Tab(3).Control(7)=   "cbParam(3)"
      Tab(3).Control(7).Enabled=   0   'False
      Tab(3).Control(8)=   "cbChanel(3)"
      Tab(3).Control(8).Enabled=   0   'False
      Tab(3).Control(9)=   "CheckUDP(3)"
      Tab(3).Control(9).Enabled=   0   'False
      Tab(3).Control(10)=   "TextIp1(3)"
      Tab(3).Control(10).Enabled=   0   'False
      Tab(3).Control(11)=   "TextIp2(3)"
      Tab(3).Control(11).Enabled=   0   'False
      Tab(3).Control(12)=   "TextIp3(3)"
      Tab(3).Control(12).Enabled=   0   'False
      Tab(3).Control(13)=   "TextIp4(3)"
      Tab(3).Control(13).Enabled=   0   'False
      Tab(3).ControlCount=   14
      TabCaption(4)   =   "Channel.5"
      TabPicture(4)   =   "FormChannelSelect.frx":0070
      Tab(4).ControlEnabled=   0   'False
      Tab(4).Control(0)=   "LabelDesc(4)"
      Tab(4).Control(0).Enabled=   0   'False
      Tab(4).Control(1)=   "LabelParameter(4)"
      Tab(4).Control(1).Enabled=   0   'False
      Tab(4).Control(2)=   "LabelChanel(4)"
      Tab(4).Control(2).Enabled=   0   'False
      Tab(4).Control(3)=   "LabelP1(4)"
      Tab(4).Control(3).Enabled=   0   'False
      Tab(4).Control(4)=   "LabelP2(4)"
      Tab(4).Control(4).Enabled=   0   'False
      Tab(4).Control(5)=   "LabelP3(4)"
      Tab(4).Control(5).Enabled=   0   'False
      Tab(4).Control(6)=   "FrameConnection(4)"
      Tab(4).Control(6).Enabled=   0   'False
      Tab(4).Control(7)=   "cbParam(4)"
      Tab(4).Control(7).Enabled=   0   'False
      Tab(4).Control(8)=   "cbChanel(4)"
      Tab(4).Control(8).Enabled=   0   'False
      Tab(4).Control(9)=   "CheckUDP(4)"
      Tab(4).Control(9).Enabled=   0   'False
      Tab(4).Control(10)=   "TextIp1(4)"
      Tab(4).Control(10).Enabled=   0   'False
      Tab(4).Control(11)=   "TextIp2(4)"
      Tab(4).Control(11).Enabled=   0   'False
      Tab(4).Control(12)=   "TextIp3(4)"
      Tab(4).Control(12).Enabled=   0   'False
      Tab(4).Control(13)=   "TextIp4(4)"
      Tab(4).Control(13).Enabled=   0   'False
      Tab(4).ControlCount=   14
      TabCaption(5)   =   "Channel.6"
      TabPicture(5)   =   "FormChannelSelect.frx":008C
      Tab(5).ControlEnabled=   0   'False
      Tab(5).Control(0)=   "LabelDesc(5)"
      Tab(5).Control(0).Enabled=   0   'False
      Tab(5).Control(1)=   "LabelParameter(5)"
      Tab(5).Control(1).Enabled=   0   'False
      Tab(5).Control(2)=   "LabelChanel(5)"
      Tab(5).Control(2).Enabled=   0   'False
      Tab(5).Control(3)=   "LabelP1(5)"
      Tab(5).Control(3).Enabled=   0   'False
      Tab(5).Control(4)=   "LabelP2(5)"
      Tab(5).Control(4).Enabled=   0   'False
      Tab(5).Control(5)=   "LabelP3(5)"
      Tab(5).Control(5).Enabled=   0   'False
      Tab(5).Control(6)=   "FrameConnection(5)"
      Tab(5).Control(6).Enabled=   0   'False
      Tab(5).Control(7)=   "cbParam(5)"
      Tab(5).Control(7).Enabled=   0   'False
      Tab(5).Control(8)=   "cbChanel(5)"
      Tab(5).Control(8).Enabled=   0   'False
      Tab(5).Control(9)=   "CheckUDP(5)"
      Tab(5).Control(9).Enabled=   0   'False
      Tab(5).Control(10)=   "TextIp1(5)"
      Tab(5).Control(10).Enabled=   0   'False
      Tab(5).Control(11)=   "TextIp2(5)"
      Tab(5).Control(11).Enabled=   0   'False
      Tab(5).Control(12)=   "TextIp3(5)"
      Tab(5).Control(12).Enabled=   0   'False
      Tab(5).Control(13)=   "TextIp4(5)"
      Tab(5).Control(13).Enabled=   0   'False
      Tab(5).ControlCount=   14
      TabCaption(6)   =   "Channel.7"
      TabPicture(6)   =   "FormChannelSelect.frx":00A8
      Tab(6).ControlEnabled=   0   'False
      Tab(6).Control(0)=   "LabelDesc(6)"
      Tab(6).Control(0).Enabled=   0   'False
      Tab(6).Control(1)=   "LabelParameter(6)"
      Tab(6).Control(1).Enabled=   0   'False
      Tab(6).Control(2)=   "LabelChanel(6)"
      Tab(6).Control(2).Enabled=   0   'False
      Tab(6).Control(3)=   "LabelP1(6)"
      Tab(6).Control(3).Enabled=   0   'False
      Tab(6).Control(4)=   "LabelP2(6)"
      Tab(6).Control(4).Enabled=   0   'False
      Tab(6).Control(5)=   "LabelP3(6)"
      Tab(6).Control(5).Enabled=   0   'False
      Tab(6).Control(6)=   "FrameConnection(6)"
      Tab(6).Control(6).Enabled=   0   'False
      Tab(6).Control(7)=   "cbParam(6)"
      Tab(6).Control(7).Enabled=   0   'False
      Tab(6).Control(8)=   "cbChanel(6)"
      Tab(6).Control(8).Enabled=   0   'False
      Tab(6).Control(9)=   "CheckUDP(6)"
      Tab(6).Control(9).Enabled=   0   'False
      Tab(6).Control(10)=   "TextIp1(6)"
      Tab(6).Control(10).Enabled=   0   'False
      Tab(6).Control(11)=   "TextIp2(6)"
      Tab(6).Control(11).Enabled=   0   'False
      Tab(6).Control(12)=   "TextIp3(6)"
      Tab(6).Control(12).Enabled=   0   'False
      Tab(6).Control(13)=   "TextIp4(6)"
      Tab(6).Control(13).Enabled=   0   'False
      Tab(6).ControlCount=   14
      TabCaption(7)   =   "Channel.8"
      TabPicture(7)   =   "FormChannelSelect.frx":00C4
      Tab(7).ControlEnabled=   0   'False
      Tab(7).Control(0)=   "LabelDesc(7)"
      Tab(7).Control(0).Enabled=   0   'False
      Tab(7).Control(1)=   "LabelParameter(7)"
      Tab(7).Control(1).Enabled=   0   'False
      Tab(7).Control(2)=   "LabelChanel(7)"
      Tab(7).Control(2).Enabled=   0   'False
      Tab(7).Control(3)=   "LabelP1(7)"
      Tab(7).Control(3).Enabled=   0   'False
      Tab(7).Control(4)=   "LabelP2(7)"
      Tab(7).Control(4).Enabled=   0   'False
      Tab(7).Control(5)=   "LabelP3(7)"
      Tab(7).Control(5).Enabled=   0   'False
      Tab(7).Control(6)=   "FrameConnection(7)"
      Tab(7).Control(6).Enabled=   0   'False
      Tab(7).Control(7)=   "cbParam(7)"
      Tab(7).Control(7).Enabled=   0   'False
      Tab(7).Control(8)=   "cbChanel(7)"
      Tab(7).Control(8).Enabled=   0   'False
      Tab(7).Control(9)=   "CheckUDP(7)"
      Tab(7).Control(9).Enabled=   0   'False
      Tab(7).Control(10)=   "TextIp1(7)"
      Tab(7).Control(10).Enabled=   0   'False
      Tab(7).Control(11)=   "TextIp2(7)"
      Tab(7).Control(11).Enabled=   0   'False
      Tab(7).Control(12)=   "TextIp3(7)"
      Tab(7).Control(12).Enabled=   0   'False
      Tab(7).Control(13)=   "TextIp4(7)"
      Tab(7).Control(13).Enabled=   0   'False
      Tab(7).ControlCount=   14
      Begin VB.TextBox TextIp4 
         Alignment       =   2  'Center
         Height          =   285
         Index           =   7
         Left            =   -69105
         TabIndex        =   200
         TabStop         =   0   'False
         Text            =   "Ip4"
         Top             =   2880
         Width           =   500
      End
      Begin VB.TextBox TextIp3 
         Alignment       =   2  'Center
         Height          =   285
         Index           =   7
         Left            =   -69705
         TabIndex        =   199
         TabStop         =   0   'False
         Text            =   "Ip3"
         Top             =   2880
         Width           =   500
      End
      Begin VB.TextBox TextIp2 
         Alignment       =   2  'Center
         Height          =   285
         Index           =   7
         Left            =   -70320
         TabIndex        =   198
         TabStop         =   0   'False
         Text            =   "Ip2"
         Top             =   2880
         Width           =   500
      End
      Begin VB.TextBox TextIp1 
         Alignment       =   2  'Center
         Height          =   285
         Index           =   7
         Left            =   -70920
         TabIndex        =   197
         TabStop         =   0   'False
         Text            =   "Ip1"
         Top             =   2880
         Width           =   500
      End
      Begin VB.TextBox TextIp4 
         Alignment       =   2  'Center
         Height          =   285
         Index           =   6
         Left            =   -69105
         TabIndex        =   193
         TabStop         =   0   'False
         Text            =   "Ip4"
         Top             =   2880
         Width           =   500
      End
      Begin VB.TextBox TextIp3 
         Alignment       =   2  'Center
         Height          =   285
         Index           =   6
         Left            =   -69705
         TabIndex        =   192
         TabStop         =   0   'False
         Text            =   "Ip3"
         Top             =   2880
         Width           =   500
      End
      Begin VB.TextBox TextIp2 
         Alignment       =   2  'Center
         Height          =   285
         Index           =   6
         Left            =   -70320
         TabIndex        =   191
         TabStop         =   0   'False
         Text            =   "Ip2"
         Top             =   2880
         Width           =   500
      End
      Begin VB.TextBox TextIp1 
         Alignment       =   2  'Center
         Height          =   285
         Index           =   6
         Left            =   -70920
         TabIndex        =   190
         TabStop         =   0   'False
         Text            =   "Ip1"
         Top             =   2880
         Width           =   500
      End
      Begin VB.TextBox TextIp4 
         Alignment       =   2  'Center
         Height          =   285
         Index           =   5
         Left            =   -69105
         TabIndex        =   186
         TabStop         =   0   'False
         Text            =   "Ip4"
         Top             =   2880
         Width           =   500
      End
      Begin VB.TextBox TextIp3 
         Alignment       =   2  'Center
         Height          =   285
         Index           =   5
         Left            =   -69705
         TabIndex        =   185
         TabStop         =   0   'False
         Text            =   "Ip3"
         Top             =   2880
         Width           =   500
      End
      Begin VB.TextBox TextIp2 
         Alignment       =   2  'Center
         Height          =   285
         Index           =   5
         Left            =   -70320
         TabIndex        =   184
         TabStop         =   0   'False
         Text            =   "Ip2"
         Top             =   2880
         Width           =   500
      End
      Begin VB.TextBox TextIp1 
         Alignment       =   2  'Center
         Height          =   285
         Index           =   5
         Left            =   -70920
         TabIndex        =   183
         TabStop         =   0   'False
         Text            =   "Ip1"
         Top             =   2880
         Width           =   500
      End
      Begin VB.TextBox TextIp4 
         Alignment       =   2  'Center
         Height          =   285
         Index           =   4
         Left            =   -69105
         TabIndex        =   179
         TabStop         =   0   'False
         Text            =   "Ip4"
         Top             =   2880
         Width           =   500
      End
      Begin VB.TextBox TextIp3 
         Alignment       =   2  'Center
         Height          =   285
         Index           =   4
         Left            =   -69705
         TabIndex        =   178
         TabStop         =   0   'False
         Text            =   "Ip3"
         Top             =   2880
         Width           =   500
      End
      Begin VB.TextBox TextIp2 
         Alignment       =   2  'Center
         Height          =   285
         Index           =   4
         Left            =   -70320
         TabIndex        =   177
         TabStop         =   0   'False
         Text            =   "Ip2"
         Top             =   2880
         Width           =   500
      End
      Begin VB.TextBox TextIp1 
         Alignment       =   2  'Center
         Height          =   285
         Index           =   4
         Left            =   -70920
         TabIndex        =   176
         TabStop         =   0   'False
         Text            =   "Ip1"
         Top             =   2880
         Width           =   500
      End
      Begin VB.TextBox TextIp4 
         Alignment       =   2  'Center
         Height          =   285
         Index           =   3
         Left            =   -69105
         TabIndex        =   172
         TabStop         =   0   'False
         Text            =   "Ip4"
         Top             =   2880
         Width           =   500
      End
      Begin VB.TextBox TextIp3 
         Alignment       =   2  'Center
         Height          =   285
         Index           =   3
         Left            =   -69705
         TabIndex        =   171
         TabStop         =   0   'False
         Text            =   "Ip3"
         Top             =   2880
         Width           =   500
      End
      Begin VB.TextBox TextIp2 
         Alignment       =   2  'Center
         Height          =   285
         Index           =   3
         Left            =   -70320
         TabIndex        =   170
         TabStop         =   0   'False
         Text            =   "Ip2"
         Top             =   2880
         Width           =   500
      End
      Begin VB.TextBox TextIp1 
         Alignment       =   2  'Center
         Height          =   285
         Index           =   3
         Left            =   -70920
         TabIndex        =   169
         TabStop         =   0   'False
         Text            =   "Ip1"
         Top             =   2880
         Width           =   500
      End
      Begin VB.TextBox TextIp4 
         Alignment       =   2  'Center
         Height          =   285
         Index           =   2
         Left            =   -69105
         TabIndex        =   165
         TabStop         =   0   'False
         Text            =   "Ip4"
         Top             =   2880
         Width           =   500
      End
      Begin VB.TextBox TextIp3 
         Alignment       =   2  'Center
         Height          =   285
         Index           =   2
         Left            =   -69705
         TabIndex        =   164
         TabStop         =   0   'False
         Text            =   "Ip3"
         Top             =   2880
         Width           =   500
      End
      Begin VB.TextBox TextIp2 
         Alignment       =   2  'Center
         Height          =   285
         Index           =   2
         Left            =   -70320
         TabIndex        =   163
         TabStop         =   0   'False
         Text            =   "Ip2"
         Top             =   2880
         Width           =   500
      End
      Begin VB.TextBox TextIp1 
         Alignment       =   2  'Center
         Height          =   285
         Index           =   2
         Left            =   -70920
         TabIndex        =   162
         TabStop         =   0   'False
         Text            =   "Ip1"
         Top             =   2880
         Width           =   500
      End
      Begin VB.TextBox TextIp4 
         Alignment       =   2  'Center
         Height          =   285
         Index           =   1
         Left            =   -69105
         TabIndex        =   158
         TabStop         =   0   'False
         Text            =   "Ip4"
         Top             =   2880
         Width           =   500
      End
      Begin VB.TextBox TextIp3 
         Alignment       =   2  'Center
         Height          =   285
         Index           =   1
         Left            =   -69705
         TabIndex        =   157
         TabStop         =   0   'False
         Text            =   "Ip3"
         Top             =   2880
         Width           =   500
      End
      Begin VB.TextBox TextIp2 
         Alignment       =   2  'Center
         Height          =   285
         Index           =   1
         Left            =   -70320
         TabIndex        =   156
         TabStop         =   0   'False
         Text            =   "Ip2"
         Top             =   2880
         Width           =   500
      End
      Begin VB.TextBox TextIp1 
         Alignment       =   2  'Center
         Height          =   285
         Index           =   1
         Left            =   -70920
         TabIndex        =   155
         TabStop         =   0   'False
         Text            =   "Ip1"
         Top             =   2880
         Width           =   500
      End
      Begin VB.CheckBox CheckUDP 
         Alignment       =   1  'Right Justify
         Caption         =   "Udp"
         Height          =   255
         Index           =   7
         Left            =   -68280
         TabIndex        =   154
         Top             =   2880
         Width           =   735
      End
      Begin VB.CheckBox CheckUDP 
         Alignment       =   1  'Right Justify
         Caption         =   "Udp"
         Height          =   255
         Index           =   6
         Left            =   -68280
         TabIndex        =   153
         Top             =   2880
         Width           =   735
      End
      Begin VB.CheckBox CheckUDP 
         Alignment       =   1  'Right Justify
         Caption         =   "Udp"
         Height          =   255
         Index           =   5
         Left            =   -68280
         TabIndex        =   152
         Top             =   2880
         Width           =   735
      End
      Begin VB.CheckBox CheckUDP 
         Alignment       =   1  'Right Justify
         Caption         =   "Udp"
         Height          =   255
         Index           =   4
         Left            =   -68280
         TabIndex        =   151
         Top             =   2880
         Width           =   735
      End
      Begin VB.CheckBox CheckUDP 
         Alignment       =   1  'Right Justify
         Caption         =   "Udp"
         Height          =   255
         Index           =   3
         Left            =   -68280
         TabIndex        =   150
         Top             =   2880
         Width           =   735
      End
      Begin VB.CheckBox CheckUDP 
         Alignment       =   1  'Right Justify
         Caption         =   "Udp"
         Height          =   255
         Index           =   2
         Left            =   -68280
         TabIndex        =   149
         Top             =   2880
         Width           =   735
      End
      Begin VB.CheckBox CheckUDP 
         Alignment       =   1  'Right Justify
         Caption         =   "Udp"
         Height          =   255
         Index           =   1
         Left            =   -68280
         TabIndex        =   148
         Top             =   2880
         Width           =   735
      End
      Begin VB.Frame FrameConnection 
         Caption         =   "Connexion."
         Enabled         =   0   'False
         Height          =   1695
         Index           =   0
         Left            =   240
         TabIndex        =   104
         Tag             =   "134"
         Top             =   1680
         Width           =   7935
         Begin VB.CheckBox CheckUDP 
            Alignment       =   1  'Right Justify
            Caption         =   "Udp"
            Height          =   255
            Index           =   0
            Left            =   6480
            TabIndex        =   147
            Top             =   1200
            Width           =   735
         End
         Begin VB.TextBox TextSocket 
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
            Index           =   0
            Left            =   1440
            TabIndex        =   113
            TabStop         =   0   'False
            Text            =   "TextSocket"
            Top             =   840
            Width           =   615
         End
         Begin VB.TextBox TextIp1 
            Alignment       =   2  'Center
            Height          =   285
            Index           =   0
            Left            =   3840
            TabIndex        =   112
            TabStop         =   0   'False
            Text            =   "Ip1"
            Top             =   1200
            Width           =   500
         End
         Begin VB.TextBox TextIp2 
            Alignment       =   2  'Center
            Height          =   285
            Index           =   0
            Left            =   4445
            TabIndex        =   111
            TabStop         =   0   'False
            Text            =   "Ip2"
            Top             =   1200
            Width           =   500
         End
         Begin VB.TextBox TextIp3 
            Alignment       =   2  'Center
            Height          =   285
            Index           =   0
            Left            =   5050
            TabIndex        =   110
            TabStop         =   0   'False
            Text            =   "Ip3"
            Top             =   1200
            Width           =   500
         End
         Begin VB.TextBox TextIp4 
            Alignment       =   2  'Center
            Height          =   285
            Index           =   0
            Left            =   5655
            TabIndex        =   109
            TabStop         =   0   'False
            Text            =   "Ip4"
            Top             =   1200
            Width           =   500
         End
         Begin VB.CheckBox CheckClient 
            Alignment       =   1  'Right Justify
            Caption         =   ".Equipement client"
            Height          =   255
            Index           =   0
            Left            =   360
            TabIndex        =   108
            TabStop         =   0   'False
            Tag             =   "163"
            Top             =   1200
            Width           =   1695
         End
         Begin VB.TextBox TextPhone 
            Height          =   285
            Index           =   0
            Left            =   1440
            TabIndex        =   107
            TabStop         =   0   'False
            Text            =   "TextPhone"
            Top             =   360
            Width           =   1335
         End
         Begin VB.TextBox TextName 
            Height          =   285
            Index           =   0
            Left            =   3840
            TabIndex        =   106
            TabStop         =   0   'False
            Text            =   "TextName"
            Top             =   840
            Width           =   3375
         End
         Begin VB.TextBox TextRas 
            Height          =   285
            Index           =   0
            Left            =   4320
            TabIndex        =   105
            TabStop         =   0   'False
            Text            =   "TextRas"
            Top             =   360
            Width           =   3375
         End
         Begin VB.Label LabelSocket 
            Caption         =   "Port TCP.:."
            Height          =   255
            Index           =   0
            Left            =   240
            TabIndex        =   122
            Tag             =   "162"
            Top             =   840
            Width           =   855
         End
         Begin VB.Label LabelIp 
            Caption         =   "Adresse IP.:."
            Height          =   255
            Index           =   0
            Left            =   2640
            TabIndex        =   121
            Tag             =   "161"
            Top             =   1200
            Width           =   975
         End
         Begin VB.Label LabelP1 
            Alignment       =   2  'Center
            Caption         =   "."
            Height          =   255
            Index           =   0
            Left            =   4325
            TabIndex        =   120
            Top             =   1320
            Width           =   135
         End
         Begin VB.Label LabelP2 
            Alignment       =   2  'Center
            Caption         =   "."
            Height          =   255
            Index           =   0
            Left            =   4930
            TabIndex        =   119
            Top             =   1320
            Width           =   135
         End
         Begin VB.Label LabelP3 
            Alignment       =   2  'Center
            Caption         =   "."
            Height          =   255
            Index           =   0
            Left            =   5535
            TabIndex        =   118
            Top             =   1320
            Width           =   135
         End
         Begin VB.Label LabelPhone 
            Caption         =   "Phone number.:."
            Height          =   255
            Index           =   0
            Left            =   240
            TabIndex        =   117
            Tag             =   "160"
            Top             =   360
            Width           =   1215
         End
         Begin VB.Label LabelName 
            Caption         =   "Network name.:."
            Height          =   255
            Index           =   0
            Left            =   2640
            TabIndex        =   116
            Tag             =   "164"
            Top             =   840
            Width           =   1215
         End
         Begin VB.Label LabelOr 
            Caption         =   ".ou."
            Height          =   255
            Index           =   0
            Left            =   7320
            TabIndex        =   115
            Tag             =   "166"
            Top             =   960
            Width           =   255
         End
         Begin VB.Label LabelRas 
            Caption         =   "Entrée RAS.:."
            Height          =   255
            Index           =   0
            Left            =   3240
            TabIndex        =   114
            Tag             =   "165"
            Top             =   360
            Width           =   1095
         End
      End
      Begin VB.ComboBox cbParam 
         Enabled         =   0   'False
         Height          =   315
         Index           =   0
         Left            =   5280
         Style           =   2  'Dropdown List
         TabIndex        =   103
         TabStop         =   0   'False
         Top             =   960
         Width           =   2655
      End
      Begin VB.ComboBox cbChanel 
         Enabled         =   0   'False
         Height          =   315
         Index           =   0
         Left            =   1200
         Style           =   2  'Dropdown List
         TabIndex        =   102
         TabStop         =   0   'False
         Top             =   960
         Width           =   2655
      End
      Begin VB.ComboBox cbChanel 
         Enabled         =   0   'False
         Height          =   315
         Index           =   1
         Left            =   -73800
         Style           =   2  'Dropdown List
         TabIndex        =   101
         TabStop         =   0   'False
         Top             =   960
         Width           =   2655
      End
      Begin VB.ComboBox cbParam 
         Enabled         =   0   'False
         Height          =   315
         Index           =   1
         Left            =   -69720
         Style           =   2  'Dropdown List
         TabIndex        =   100
         TabStop         =   0   'False
         Top             =   960
         Width           =   2655
      End
      Begin VB.ComboBox cbChanel 
         Enabled         =   0   'False
         Height          =   315
         Index           =   2
         Left            =   -73800
         Style           =   2  'Dropdown List
         TabIndex        =   99
         TabStop         =   0   'False
         Top             =   960
         Width           =   2655
      End
      Begin VB.ComboBox cbParam 
         Enabled         =   0   'False
         Height          =   315
         Index           =   2
         Left            =   -69720
         Style           =   2  'Dropdown List
         TabIndex        =   98
         TabStop         =   0   'False
         Top             =   960
         Width           =   2655
      End
      Begin VB.ComboBox cbChanel 
         Enabled         =   0   'False
         Height          =   315
         Index           =   3
         Left            =   -73800
         Style           =   2  'Dropdown List
         TabIndex        =   97
         TabStop         =   0   'False
         Top             =   960
         Width           =   2655
      End
      Begin VB.ComboBox cbParam 
         Enabled         =   0   'False
         Height          =   315
         Index           =   3
         Left            =   -69720
         Style           =   2  'Dropdown List
         TabIndex        =   96
         TabStop         =   0   'False
         Top             =   960
         Width           =   2655
      End
      Begin VB.ComboBox cbChanel 
         Enabled         =   0   'False
         Height          =   315
         Index           =   4
         Left            =   -73800
         Style           =   2  'Dropdown List
         TabIndex        =   95
         TabStop         =   0   'False
         Top             =   960
         Width           =   2655
      End
      Begin VB.ComboBox cbParam 
         Enabled         =   0   'False
         Height          =   315
         Index           =   4
         Left            =   -69720
         Style           =   2  'Dropdown List
         TabIndex        =   94
         TabStop         =   0   'False
         Top             =   960
         Width           =   2655
      End
      Begin VB.ComboBox cbChanel 
         Enabled         =   0   'False
         Height          =   315
         Index           =   5
         Left            =   -73800
         Style           =   2  'Dropdown List
         TabIndex        =   93
         TabStop         =   0   'False
         Top             =   960
         Width           =   2655
      End
      Begin VB.ComboBox cbParam 
         Enabled         =   0   'False
         Height          =   315
         Index           =   5
         Left            =   -69720
         Style           =   2  'Dropdown List
         TabIndex        =   92
         TabStop         =   0   'False
         Top             =   960
         Width           =   2655
      End
      Begin VB.ComboBox cbChanel 
         Enabled         =   0   'False
         Height          =   315
         Index           =   6
         Left            =   -73800
         Style           =   2  'Dropdown List
         TabIndex        =   91
         TabStop         =   0   'False
         Top             =   960
         Width           =   2655
      End
      Begin VB.ComboBox cbParam 
         Enabled         =   0   'False
         Height          =   315
         Index           =   6
         Left            =   -69720
         Style           =   2  'Dropdown List
         TabIndex        =   90
         TabStop         =   0   'False
         Top             =   960
         Width           =   2655
      End
      Begin VB.ComboBox cbChanel 
         Enabled         =   0   'False
         Height          =   315
         Index           =   7
         Left            =   -73800
         Style           =   2  'Dropdown List
         TabIndex        =   89
         TabStop         =   0   'False
         Top             =   960
         Width           =   2655
      End
      Begin VB.ComboBox cbParam 
         Enabled         =   0   'False
         Height          =   315
         Index           =   7
         Left            =   -69720
         Style           =   2  'Dropdown List
         TabIndex        =   88
         TabStop         =   0   'False
         Top             =   960
         Width           =   2655
      End
      Begin VB.Frame FrameConnection 
         Caption         =   "Connexion."
         Enabled         =   0   'False
         Height          =   1695
         Index           =   1
         Left            =   -74760
         TabIndex        =   76
         Tag             =   "134"
         Top             =   1680
         Width           =   7935
         Begin VB.TextBox TextRas 
            Height          =   285
            Index           =   1
            Left            =   4320
            TabIndex        =   81
            TabStop         =   0   'False
            Text            =   "TextRas"
            Top             =   360
            Width           =   3375
         End
         Begin VB.TextBox TextPhone 
            Height          =   285
            Index           =   1
            Left            =   1440
            TabIndex        =   80
            TabStop         =   0   'False
            Text            =   "TextPhone"
            Top             =   360
            Width           =   1335
         End
         Begin VB.CheckBox CheckClient 
            Alignment       =   1  'Right Justify
            Caption         =   ".Equipement client"
            Height          =   255
            Index           =   1
            Left            =   360
            TabIndex        =   79
            TabStop         =   0   'False
            Tag             =   "163"
            Top             =   1200
            Width           =   1695
         End
         Begin VB.TextBox TextSocket 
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
            Index           =   1
            Left            =   1440
            TabIndex        =   78
            TabStop         =   0   'False
            Text            =   "TextSocket"
            Top             =   840
            Width           =   615
         End
         Begin VB.TextBox TextName 
            Height          =   285
            Index           =   1
            Left            =   3840
            TabIndex        =   77
            TabStop         =   0   'False
            Text            =   "TextName"
            Top             =   840
            Width           =   3375
         End
         Begin VB.Label LabelRas 
            Caption         =   "Entrée RAS.:."
            Height          =   255
            Index           =   1
            Left            =   3240
            TabIndex        =   87
            Tag             =   "165"
            Top             =   360
            Width           =   1095
         End
         Begin VB.Label LabelPhone 
            Caption         =   "Phone number.:."
            Height          =   255
            Index           =   1
            Left            =   240
            TabIndex        =   86
            Tag             =   "160"
            Top             =   360
            Width           =   1215
         End
         Begin VB.Label LabelSocket 
            Caption         =   "Port TCP.:."
            Height          =   255
            Index           =   1
            Left            =   240
            TabIndex        =   85
            Tag             =   "162"
            Top             =   840
            Width           =   855
         End
         Begin VB.Label LabelOr 
            Caption         =   ".ou."
            Height          =   255
            Index           =   1
            Left            =   7320
            TabIndex        =   84
            Tag             =   "166"
            Top             =   960
            Width           =   255
         End
         Begin VB.Label LabelName 
            Caption         =   "Network name.:."
            Height          =   255
            Index           =   1
            Left            =   2640
            TabIndex        =   83
            Tag             =   "164"
            Top             =   840
            Width           =   1215
         End
         Begin VB.Label LabelIp 
            Caption         =   "Adresse IP.:."
            Height          =   255
            Index           =   1
            Left            =   2640
            TabIndex        =   82
            Tag             =   "161"
            Top             =   1200
            Width           =   975
         End
      End
      Begin VB.Frame FrameConnection 
         Caption         =   "Connexion."
         Enabled         =   0   'False
         Height          =   1695
         Index           =   2
         Left            =   -74760
         TabIndex        =   64
         Tag             =   "134"
         Top             =   1680
         Width           =   7935
         Begin VB.TextBox TextRas 
            Height          =   285
            Index           =   2
            Left            =   4320
            TabIndex        =   69
            TabStop         =   0   'False
            Text            =   "TextRas"
            Top             =   360
            Width           =   3375
         End
         Begin VB.TextBox TextPhone 
            Height          =   285
            Index           =   2
            Left            =   1440
            TabIndex        =   68
            TabStop         =   0   'False
            Text            =   "TextPhone"
            Top             =   360
            Width           =   1335
         End
         Begin VB.CheckBox CheckClient 
            Alignment       =   1  'Right Justify
            Caption         =   ".Equipement client"
            Height          =   255
            Index           =   2
            Left            =   360
            TabIndex        =   67
            TabStop         =   0   'False
            Tag             =   "163"
            Top             =   1200
            Width           =   1695
         End
         Begin VB.TextBox TextSocket 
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
            Index           =   2
            Left            =   1440
            TabIndex        =   66
            TabStop         =   0   'False
            Text            =   "TextSocket"
            Top             =   840
            Width           =   615
         End
         Begin VB.TextBox TextName 
            Height          =   285
            Index           =   2
            Left            =   3840
            TabIndex        =   65
            TabStop         =   0   'False
            Text            =   "TextName"
            Top             =   840
            Width           =   3375
         End
         Begin VB.Label LabelRas 
            Caption         =   "Entrée RAS.:."
            Height          =   255
            Index           =   2
            Left            =   3240
            TabIndex        =   75
            Tag             =   "165"
            Top             =   360
            Width           =   1095
         End
         Begin VB.Label LabelPhone 
            Caption         =   "Phone number.:."
            Height          =   255
            Index           =   2
            Left            =   240
            TabIndex        =   74
            Tag             =   "160"
            Top             =   360
            Width           =   1215
         End
         Begin VB.Label LabelSocket 
            Caption         =   "Port TCP.:."
            Height          =   255
            Index           =   2
            Left            =   240
            TabIndex        =   73
            Tag             =   "162"
            Top             =   840
            Width           =   855
         End
         Begin VB.Label LabelOr 
            Caption         =   ".ou."
            Height          =   255
            Index           =   2
            Left            =   7320
            TabIndex        =   72
            Tag             =   "166"
            Top             =   960
            Width           =   255
         End
         Begin VB.Label LabelName 
            Caption         =   "Network name.:."
            Height          =   255
            Index           =   2
            Left            =   2640
            TabIndex        =   71
            Tag             =   "164"
            Top             =   840
            Width           =   1215
         End
         Begin VB.Label LabelIp 
            Caption         =   "Adresse IP.:."
            Height          =   255
            Index           =   2
            Left            =   2640
            TabIndex        =   70
            Tag             =   "161"
            Top             =   1200
            Width           =   975
         End
      End
      Begin VB.Frame FrameConnection 
         Caption         =   "Connexion."
         Enabled         =   0   'False
         Height          =   1695
         Index           =   3
         Left            =   -74760
         TabIndex        =   52
         Tag             =   "134"
         Top             =   1680
         Width           =   7935
         Begin VB.TextBox TextRas 
            Height          =   285
            Index           =   3
            Left            =   4320
            TabIndex        =   57
            TabStop         =   0   'False
            Text            =   "TextRas"
            Top             =   360
            Width           =   3375
         End
         Begin VB.TextBox TextPhone 
            Height          =   285
            Index           =   3
            Left            =   1440
            TabIndex        =   56
            TabStop         =   0   'False
            Text            =   "TextPhone"
            Top             =   360
            Width           =   1335
         End
         Begin VB.CheckBox CheckClient 
            Alignment       =   1  'Right Justify
            Caption         =   ".Equipement client"
            Height          =   255
            Index           =   3
            Left            =   360
            TabIndex        =   55
            TabStop         =   0   'False
            Tag             =   "163"
            Top             =   1200
            Width           =   1695
         End
         Begin VB.TextBox TextSocket 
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
            Index           =   3
            Left            =   1440
            TabIndex        =   54
            TabStop         =   0   'False
            Text            =   "TextSocket"
            Top             =   840
            Width           =   615
         End
         Begin VB.TextBox TextName 
            Height          =   285
            Index           =   3
            Left            =   3840
            TabIndex        =   53
            TabStop         =   0   'False
            Text            =   "TextName"
            Top             =   840
            Width           =   3375
         End
         Begin VB.Label LabelRas 
            Caption         =   "Entrée RAS.:."
            Height          =   255
            Index           =   3
            Left            =   3240
            TabIndex        =   63
            Tag             =   "165"
            Top             =   360
            Width           =   1095
         End
         Begin VB.Label LabelPhone 
            Caption         =   "Phone number.:."
            Height          =   255
            Index           =   3
            Left            =   240
            TabIndex        =   62
            Tag             =   "160"
            Top             =   360
            Width           =   1215
         End
         Begin VB.Label LabelSocket 
            Caption         =   "Port TCP.:."
            Height          =   255
            Index           =   3
            Left            =   240
            TabIndex        =   61
            Tag             =   "162"
            Top             =   840
            Width           =   855
         End
         Begin VB.Label LabelOr 
            Caption         =   ".ou."
            Height          =   255
            Index           =   3
            Left            =   7320
            TabIndex        =   60
            Tag             =   "166"
            Top             =   960
            Width           =   255
         End
         Begin VB.Label LabelName 
            Caption         =   "Network name.:."
            Height          =   255
            Index           =   3
            Left            =   2640
            TabIndex        =   59
            Tag             =   "164"
            Top             =   840
            Width           =   1215
         End
         Begin VB.Label LabelIp 
            Caption         =   "Adresse IP.:."
            Height          =   255
            Index           =   3
            Left            =   2640
            TabIndex        =   58
            Tag             =   "161"
            Top             =   1200
            Width           =   975
         End
      End
      Begin VB.Frame FrameConnection 
         Caption         =   "Connexion."
         Enabled         =   0   'False
         Height          =   1695
         Index           =   4
         Left            =   -74760
         TabIndex        =   40
         Tag             =   "134"
         Top             =   1680
         Width           =   7935
         Begin VB.TextBox TextRas 
            Height          =   285
            Index           =   4
            Left            =   4320
            TabIndex        =   45
            TabStop         =   0   'False
            Text            =   "TextRas"
            Top             =   360
            Width           =   3375
         End
         Begin VB.TextBox TextPhone 
            Height          =   285
            Index           =   4
            Left            =   1440
            TabIndex        =   44
            TabStop         =   0   'False
            Text            =   "TextPhone"
            Top             =   360
            Width           =   1335
         End
         Begin VB.CheckBox CheckClient 
            Alignment       =   1  'Right Justify
            Caption         =   ".Equipement client"
            Height          =   255
            Index           =   4
            Left            =   360
            TabIndex        =   43
            TabStop         =   0   'False
            Tag             =   "163"
            Top             =   1200
            Width           =   1695
         End
         Begin VB.TextBox TextSocket 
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
            Index           =   4
            Left            =   1440
            TabIndex        =   42
            TabStop         =   0   'False
            Text            =   "TextSocket"
            Top             =   840
            Width           =   615
         End
         Begin VB.TextBox TextName 
            Height          =   285
            Index           =   4
            Left            =   3840
            TabIndex        =   41
            TabStop         =   0   'False
            Text            =   "TextName"
            Top             =   840
            Width           =   3375
         End
         Begin VB.Label LabelRas 
            Caption         =   "Entrée RAS.:."
            Height          =   255
            Index           =   4
            Left            =   3240
            TabIndex        =   51
            Tag             =   "165"
            Top             =   360
            Width           =   1095
         End
         Begin VB.Label LabelPhone 
            Caption         =   "Phone number.:."
            Height          =   255
            Index           =   4
            Left            =   240
            TabIndex        =   50
            Tag             =   "160"
            Top             =   360
            Width           =   1215
         End
         Begin VB.Label LabelSocket 
            Caption         =   "Port TCP.:."
            Height          =   255
            Index           =   4
            Left            =   240
            TabIndex        =   49
            Tag             =   "162"
            Top             =   840
            Width           =   855
         End
         Begin VB.Label LabelOr 
            Caption         =   ".ou."
            Height          =   255
            Index           =   4
            Left            =   7320
            TabIndex        =   48
            Tag             =   "166"
            Top             =   960
            Width           =   255
         End
         Begin VB.Label LabelName 
            Caption         =   "Network name.:."
            Height          =   255
            Index           =   4
            Left            =   2640
            TabIndex        =   47
            Tag             =   "164"
            Top             =   840
            Width           =   1215
         End
         Begin VB.Label LabelIp 
            Caption         =   "Adresse IP.:."
            Height          =   255
            Index           =   4
            Left            =   2640
            TabIndex        =   46
            Tag             =   "161"
            Top             =   1200
            Width           =   975
         End
      End
      Begin VB.Frame FrameConnection 
         Caption         =   "Connexion."
         Enabled         =   0   'False
         Height          =   1695
         Index           =   5
         Left            =   -74760
         TabIndex        =   28
         Tag             =   "134"
         Top             =   1680
         Width           =   7935
         Begin VB.TextBox TextRas 
            Height          =   285
            Index           =   5
            Left            =   4320
            TabIndex        =   33
            TabStop         =   0   'False
            Text            =   "TextRas"
            Top             =   360
            Width           =   3375
         End
         Begin VB.TextBox TextPhone 
            Height          =   285
            Index           =   5
            Left            =   1440
            TabIndex        =   32
            TabStop         =   0   'False
            Text            =   "TextPhone"
            Top             =   360
            Width           =   1335
         End
         Begin VB.CheckBox CheckClient 
            Alignment       =   1  'Right Justify
            Caption         =   ".Equipement client"
            Height          =   255
            Index           =   5
            Left            =   360
            TabIndex        =   31
            TabStop         =   0   'False
            Tag             =   "163"
            Top             =   1200
            Width           =   1695
         End
         Begin VB.TextBox TextSocket 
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
            Index           =   5
            Left            =   1440
            TabIndex        =   30
            TabStop         =   0   'False
            Text            =   "TextSocket"
            Top             =   840
            Width           =   615
         End
         Begin VB.TextBox TextName 
            Height          =   285
            Index           =   5
            Left            =   3840
            TabIndex        =   29
            TabStop         =   0   'False
            Text            =   "TextName"
            Top             =   840
            Width           =   3375
         End
         Begin VB.Label LabelRas 
            Caption         =   "Entrée RAS.:."
            Height          =   255
            Index           =   5
            Left            =   3240
            TabIndex        =   39
            Tag             =   "165"
            Top             =   360
            Width           =   1095
         End
         Begin VB.Label LabelPhone 
            Caption         =   "Phone number.:."
            Height          =   255
            Index           =   5
            Left            =   240
            TabIndex        =   38
            Tag             =   "160"
            Top             =   360
            Width           =   1215
         End
         Begin VB.Label LabelSocket 
            Caption         =   "Port TCP.:."
            Height          =   255
            Index           =   5
            Left            =   240
            TabIndex        =   37
            Tag             =   "162"
            Top             =   840
            Width           =   855
         End
         Begin VB.Label LabelOr 
            Caption         =   ".ou."
            Height          =   255
            Index           =   5
            Left            =   7320
            TabIndex        =   36
            Tag             =   "166"
            Top             =   960
            Width           =   255
         End
         Begin VB.Label LabelName 
            Caption         =   "Network name.:."
            Height          =   255
            Index           =   5
            Left            =   2640
            TabIndex        =   35
            Tag             =   "164"
            Top             =   840
            Width           =   1215
         End
         Begin VB.Label LabelIp 
            Caption         =   "Adresse IP.:."
            Height          =   255
            Index           =   5
            Left            =   2640
            TabIndex        =   34
            Tag             =   "161"
            Top             =   1200
            Width           =   975
         End
      End
      Begin VB.Frame FrameConnection 
         Caption         =   "Connexion."
         Enabled         =   0   'False
         Height          =   1695
         Index           =   6
         Left            =   -74760
         TabIndex        =   16
         Tag             =   "134"
         Top             =   1680
         Width           =   7935
         Begin VB.TextBox TextRas 
            Height          =   285
            Index           =   6
            Left            =   4320
            TabIndex        =   21
            TabStop         =   0   'False
            Text            =   "TextRas"
            Top             =   360
            Width           =   3375
         End
         Begin VB.TextBox TextPhone 
            Height          =   285
            Index           =   6
            Left            =   1440
            TabIndex        =   20
            TabStop         =   0   'False
            Text            =   "TextPhone"
            Top             =   360
            Width           =   1335
         End
         Begin VB.CheckBox CheckClient 
            Alignment       =   1  'Right Justify
            Caption         =   ".Equipement client"
            Height          =   255
            Index           =   6
            Left            =   360
            TabIndex        =   19
            TabStop         =   0   'False
            Tag             =   "163"
            Top             =   1200
            Width           =   1695
         End
         Begin VB.TextBox TextSocket 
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
            Index           =   6
            Left            =   1440
            TabIndex        =   18
            TabStop         =   0   'False
            Text            =   "TextSocket"
            Top             =   840
            Width           =   615
         End
         Begin VB.TextBox TextName 
            Height          =   285
            Index           =   6
            Left            =   3840
            TabIndex        =   17
            TabStop         =   0   'False
            Text            =   "TextName"
            Top             =   840
            Width           =   3375
         End
         Begin VB.Label LabelRas 
            Caption         =   "Entrée RAS.:."
            Height          =   255
            Index           =   6
            Left            =   3240
            TabIndex        =   27
            Tag             =   "165"
            Top             =   360
            Width           =   1095
         End
         Begin VB.Label LabelPhone 
            Caption         =   "Phone number.:."
            Height          =   255
            Index           =   6
            Left            =   240
            TabIndex        =   26
            Tag             =   "160"
            Top             =   360
            Width           =   1215
         End
         Begin VB.Label LabelSocket 
            Caption         =   "Port TCP.:."
            Height          =   255
            Index           =   6
            Left            =   240
            TabIndex        =   25
            Tag             =   "162"
            Top             =   840
            Width           =   855
         End
         Begin VB.Label LabelOr 
            Caption         =   ".ou."
            Height          =   255
            Index           =   6
            Left            =   7320
            TabIndex        =   24
            Tag             =   "166"
            Top             =   960
            Width           =   255
         End
         Begin VB.Label LabelName 
            Caption         =   "Network name.:."
            Height          =   255
            Index           =   6
            Left            =   2640
            TabIndex        =   23
            Tag             =   "164"
            Top             =   840
            Width           =   1215
         End
         Begin VB.Label LabelIp 
            Caption         =   "Adresse IP.:."
            Height          =   255
            Index           =   6
            Left            =   2640
            TabIndex        =   22
            Tag             =   "161"
            Top             =   1200
            Width           =   975
         End
      End
      Begin VB.Frame FrameConnection 
         Caption         =   "Connexion."
         Enabled         =   0   'False
         Height          =   1695
         Index           =   7
         Left            =   -74760
         TabIndex        =   4
         Tag             =   "134"
         Top             =   1680
         Width           =   7935
         Begin VB.TextBox TextRas 
            Height          =   285
            Index           =   7
            Left            =   4320
            TabIndex        =   9
            TabStop         =   0   'False
            Text            =   "TextRas"
            Top             =   360
            Width           =   3375
         End
         Begin VB.TextBox TextPhone 
            Height          =   285
            Index           =   7
            Left            =   1440
            TabIndex        =   8
            TabStop         =   0   'False
            Text            =   "TextPhone"
            Top             =   360
            Width           =   1335
         End
         Begin VB.CheckBox CheckClient 
            Alignment       =   1  'Right Justify
            Caption         =   ".Equipement client"
            Height          =   255
            Index           =   7
            Left            =   360
            TabIndex        =   7
            TabStop         =   0   'False
            Tag             =   "163"
            Top             =   1200
            Width           =   1695
         End
         Begin VB.TextBox TextSocket 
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
            Index           =   7
            Left            =   1440
            TabIndex        =   6
            TabStop         =   0   'False
            Text            =   "TextSocket"
            Top             =   840
            Width           =   615
         End
         Begin VB.TextBox TextName 
            Height          =   285
            Index           =   7
            Left            =   3840
            TabIndex        =   5
            TabStop         =   0   'False
            Text            =   "TextName"
            Top             =   840
            Width           =   3375
         End
         Begin VB.Label LabelRas 
            Caption         =   "Entrée RAS.:."
            Height          =   255
            Index           =   7
            Left            =   3240
            TabIndex        =   15
            Tag             =   "165"
            Top             =   360
            Width           =   1095
         End
         Begin VB.Label LabelPhone 
            Caption         =   "Phone number.:."
            Height          =   255
            Index           =   7
            Left            =   240
            TabIndex        =   14
            Tag             =   "160"
            Top             =   360
            Width           =   1215
         End
         Begin VB.Label LabelSocket 
            Caption         =   "Port TCP.:."
            Height          =   255
            Index           =   7
            Left            =   240
            TabIndex        =   13
            Tag             =   "162"
            Top             =   840
            Width           =   855
         End
         Begin VB.Label LabelOr 
            Caption         =   ".ou."
            Height          =   255
            Index           =   7
            Left            =   7320
            TabIndex        =   12
            Tag             =   "166"
            Top             =   960
            Width           =   255
         End
         Begin VB.Label LabelName 
            Caption         =   "Network name.:."
            Height          =   255
            Index           =   7
            Left            =   2640
            TabIndex        =   11
            Tag             =   "164"
            Top             =   840
            Width           =   1215
         End
         Begin VB.Label LabelIp 
            Caption         =   "Adresse IP.:."
            Height          =   255
            Index           =   7
            Left            =   2640
            TabIndex        =   10
            Tag             =   "161"
            Top             =   1200
            Width           =   975
         End
      End
      Begin VB.Label LabelP1 
         Alignment       =   2  'Center
         Caption         =   "."
         Height          =   255
         Index           =   1
         Left            =   -70440
         TabIndex        =   159
         Top             =   3000
         Width           =   135
      End
      Begin VB.Label LabelP3 
         Alignment       =   2  'Center
         Caption         =   "."
         Height          =   255
         Index           =   7
         Left            =   -69225
         TabIndex        =   203
         Top             =   3000
         Width           =   135
      End
      Begin VB.Label LabelP2 
         Alignment       =   2  'Center
         Caption         =   "."
         Height          =   255
         Index           =   7
         Left            =   -69825
         TabIndex        =   202
         Top             =   3000
         Width           =   135
      End
      Begin VB.Label LabelP1 
         Alignment       =   2  'Center
         Caption         =   "."
         Height          =   255
         Index           =   7
         Left            =   -70440
         TabIndex        =   201
         Top             =   3000
         Width           =   135
      End
      Begin VB.Label LabelP3 
         Alignment       =   2  'Center
         Caption         =   "."
         Height          =   255
         Index           =   6
         Left            =   -69225
         TabIndex        =   196
         Top             =   3000
         Width           =   135
      End
      Begin VB.Label LabelP2 
         Alignment       =   2  'Center
         Caption         =   "."
         Height          =   255
         Index           =   6
         Left            =   -69825
         TabIndex        =   195
         Top             =   3000
         Width           =   135
      End
      Begin VB.Label LabelP1 
         Alignment       =   2  'Center
         Caption         =   "."
         Height          =   255
         Index           =   6
         Left            =   -70440
         TabIndex        =   194
         Top             =   3000
         Width           =   135
      End
      Begin VB.Label LabelP3 
         Alignment       =   2  'Center
         Caption         =   "."
         Height          =   255
         Index           =   5
         Left            =   -69225
         TabIndex        =   189
         Top             =   3000
         Width           =   135
      End
      Begin VB.Label LabelP2 
         Alignment       =   2  'Center
         Caption         =   "."
         Height          =   255
         Index           =   5
         Left            =   -69825
         TabIndex        =   188
         Top             =   3000
         Width           =   135
      End
      Begin VB.Label LabelP1 
         Alignment       =   2  'Center
         Caption         =   "."
         Height          =   255
         Index           =   5
         Left            =   -70440
         TabIndex        =   187
         Top             =   3000
         Width           =   135
      End
      Begin VB.Label LabelP3 
         Alignment       =   2  'Center
         Caption         =   "."
         Height          =   255
         Index           =   4
         Left            =   -69225
         TabIndex        =   182
         Top             =   3000
         Width           =   135
      End
      Begin VB.Label LabelP2 
         Alignment       =   2  'Center
         Caption         =   "."
         Height          =   255
         Index           =   4
         Left            =   -69825
         TabIndex        =   181
         Top             =   3000
         Width           =   135
      End
      Begin VB.Label LabelP1 
         Alignment       =   2  'Center
         Caption         =   "."
         Height          =   255
         Index           =   4
         Left            =   -70440
         TabIndex        =   180
         Top             =   3000
         Width           =   135
      End
      Begin VB.Label LabelP3 
         Alignment       =   2  'Center
         Caption         =   "."
         Height          =   255
         Index           =   3
         Left            =   -69225
         TabIndex        =   175
         Top             =   3000
         Width           =   135
      End
      Begin VB.Label LabelP2 
         Alignment       =   2  'Center
         Caption         =   "."
         Height          =   255
         Index           =   3
         Left            =   -69825
         TabIndex        =   174
         Top             =   3000
         Width           =   135
      End
      Begin VB.Label LabelP1 
         Alignment       =   2  'Center
         Caption         =   "."
         Height          =   255
         Index           =   3
         Left            =   -70440
         TabIndex        =   173
         Top             =   3000
         Width           =   135
      End
      Begin VB.Label LabelP3 
         Alignment       =   2  'Center
         Caption         =   "."
         Height          =   255
         Index           =   2
         Left            =   -69225
         TabIndex        =   168
         Top             =   3000
         Width           =   135
      End
      Begin VB.Label LabelP2 
         Alignment       =   2  'Center
         Caption         =   "."
         Height          =   255
         Index           =   2
         Left            =   -69825
         TabIndex        =   167
         Top             =   3000
         Width           =   135
      End
      Begin VB.Label LabelP1 
         Alignment       =   2  'Center
         Caption         =   "."
         Height          =   255
         Index           =   2
         Left            =   -70440
         TabIndex        =   166
         Top             =   3000
         Width           =   135
      End
      Begin VB.Label LabelP3 
         Alignment       =   2  'Center
         Caption         =   "."
         Height          =   255
         Index           =   1
         Left            =   -69225
         TabIndex        =   161
         Top             =   3000
         Width           =   135
      End
      Begin VB.Label LabelP2 
         Alignment       =   2  'Center
         Caption         =   "."
         Height          =   255
         Index           =   1
         Left            =   -69825
         TabIndex        =   160
         Top             =   3000
         Width           =   135
      End
      Begin VB.Label LabelParameter 
         Caption         =   "Paramètres.:."
         Height          =   255
         Index           =   0
         Left            =   4200
         TabIndex        =   146
         Tag             =   "133"
         Top             =   960
         Width           =   1095
      End
      Begin VB.Label LabelChanel 
         Caption         =   "Channel.:."
         Height          =   255
         Index           =   0
         Left            =   360
         TabIndex        =   145
         Tag             =   "132"
         Top             =   960
         Width           =   855
      End
      Begin VB.Label LabelChanel 
         Caption         =   "Channel.:."
         Height          =   255
         Index           =   1
         Left            =   -74640
         TabIndex        =   144
         Tag             =   "132"
         Top             =   960
         Width           =   855
      End
      Begin VB.Label LabelParameter 
         Caption         =   "Paramètres.:."
         Height          =   255
         Index           =   1
         Left            =   -70800
         TabIndex        =   143
         Tag             =   "133"
         Top             =   960
         Width           =   1095
      End
      Begin VB.Label LabelChanel 
         Caption         =   "Channel.:."
         Height          =   255
         Index           =   2
         Left            =   -74640
         TabIndex        =   142
         Tag             =   "132"
         Top             =   960
         Width           =   855
      End
      Begin VB.Label LabelParameter 
         Caption         =   "Paramètres.:."
         Height          =   255
         Index           =   2
         Left            =   -70800
         TabIndex        =   141
         Tag             =   "133"
         Top             =   960
         Width           =   1095
      End
      Begin VB.Label LabelChanel 
         Caption         =   "Channel.:."
         Height          =   255
         Index           =   3
         Left            =   -74640
         TabIndex        =   140
         Tag             =   "132"
         Top             =   960
         Width           =   855
      End
      Begin VB.Label LabelParameter 
         Caption         =   "Paramètres.:."
         Height          =   255
         Index           =   3
         Left            =   -70800
         TabIndex        =   139
         Tag             =   "133"
         Top             =   960
         Width           =   1095
      End
      Begin VB.Label LabelChanel 
         Caption         =   "Channel.:."
         Height          =   255
         Index           =   4
         Left            =   -74640
         TabIndex        =   138
         Tag             =   "132"
         Top             =   960
         Width           =   855
      End
      Begin VB.Label LabelParameter 
         Caption         =   "Paramètres.:."
         Height          =   255
         Index           =   4
         Left            =   -70800
         TabIndex        =   137
         Tag             =   "133"
         Top             =   960
         Width           =   1095
      End
      Begin VB.Label LabelChanel 
         Caption         =   "Channel.:."
         Height          =   255
         Index           =   5
         Left            =   -74640
         TabIndex        =   136
         Tag             =   "132"
         Top             =   960
         Width           =   855
      End
      Begin VB.Label LabelParameter 
         Caption         =   "Paramètres.:."
         Height          =   255
         Index           =   5
         Left            =   -70800
         TabIndex        =   135
         Tag             =   "133"
         Top             =   960
         Width           =   1095
      End
      Begin VB.Label LabelChanel 
         Caption         =   "Channel.:."
         Height          =   255
         Index           =   6
         Left            =   -74640
         TabIndex        =   134
         Tag             =   "132"
         Top             =   960
         Width           =   855
      End
      Begin VB.Label LabelParameter 
         Caption         =   "Paramètres.:."
         Height          =   255
         Index           =   6
         Left            =   -70800
         TabIndex        =   133
         Tag             =   "133"
         Top             =   960
         Width           =   1095
      End
      Begin VB.Label LabelChanel 
         Caption         =   "Channel.:."
         Height          =   255
         Index           =   7
         Left            =   -74640
         TabIndex        =   132
         Tag             =   "132"
         Top             =   960
         Width           =   855
      End
      Begin VB.Label LabelParameter 
         Caption         =   "Paramètres.:."
         Height          =   255
         Index           =   7
         Left            =   -70800
         TabIndex        =   131
         Tag             =   "133"
         Top             =   960
         Width           =   1095
      End
      Begin VB.Label LabelDesc 
         Caption         =   "LabelDesc"
         Height          =   255
         Index           =   0
         Left            =   1200
         TabIndex        =   130
         Top             =   1320
         Width           =   6615
      End
      Begin VB.Label LabelDesc 
         Caption         =   "LabelDesc"
         Height          =   255
         Index           =   1
         Left            =   -73800
         TabIndex        =   129
         Top             =   1320
         Width           =   6615
      End
      Begin VB.Label LabelDesc 
         Caption         =   "LabelDesc"
         Height          =   255
         Index           =   2
         Left            =   -73800
         TabIndex        =   128
         Top             =   1320
         Width           =   6615
      End
      Begin VB.Label LabelDesc 
         Caption         =   "LabelDesc"
         Height          =   255
         Index           =   3
         Left            =   -73800
         TabIndex        =   127
         Top             =   1320
         Width           =   6615
      End
      Begin VB.Label LabelDesc 
         Caption         =   "LabelDesc"
         Height          =   255
         Index           =   4
         Left            =   -73800
         TabIndex        =   126
         Top             =   1320
         Width           =   6615
      End
      Begin VB.Label LabelDesc 
         Caption         =   "LabelDesc"
         Height          =   255
         Index           =   5
         Left            =   -73800
         TabIndex        =   125
         Top             =   1320
         Width           =   6615
      End
      Begin VB.Label LabelDesc 
         Caption         =   "LabelDesc"
         Height          =   255
         Index           =   6
         Left            =   -73800
         TabIndex        =   124
         Top             =   1320
         Width           =   6615
      End
      Begin VB.Label LabelDesc 
         Caption         =   "LabelDesc"
         Height          =   255
         Index           =   7
         Left            =   -73800
         TabIndex        =   123
         Top             =   1320
         Width           =   6615
      End
   End
   Begin VB.Label Label1 
      Caption         =   "Nombre de canaux utilisés.:."
      Height          =   255
      Left            =   120
      TabIndex        =   2
      Tag             =   "129"
      Top             =   120
      Width           =   2055
   End
End
Attribute VB_Name = "FormChannelSelect"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Const LEN_IP_ADDRESS = 3
Const LEN_IP_SOCKET = 5
'Const LEN_PHONE = 13
Const LEN_PHONE = 50
Const LEN_NETWORK = 50
Const LEN_RAS = 50

Const CH_PHONE_KEYWORD = "-PSTN"
Const CH_TCP_KEYWORD = "-TCP"
Const CH_UDP_KEYWORD = "-UDP"
Const CH_RAS_KEYWORD = "-RAS"
Const CH_CLIENT_KEYWORD = "C"
Const CH_SERVER_KEYWORD = "S"

Dim bActiveX As Boolean

Dim bLoading As Boolean

Dim iIChanelId() As Long
Dim iPChanelId() As Long
Dim iDefParamId() As Integer

Private Sub cbChanel_Click(Index As Integer)
Dim iIndex As Integer
Dim iPhone As Integer
Dim iRas As Integer
Dim iTCP As Integer

    If Me.cbChanel(Index).ListIndex < 0 Then
        Me.LabelDesc(Index).Caption = ""
        Me.cbParam(Index).ListIndex = COMBO_NO_SELECTION
        Me.TextPhone(Index).Text = ""
        Me.TextRas(Index).Text = ""
        Me.TextSocket(Index).Text = ""
        Me.CheckClient(Index).value = Unchecked
        Me.CheckUDP(Index).value = Unchecked
        Me.TextIp1(Index).Text = ""
        Me.TextIp2(Index).Text = ""
        Me.TextIp3(Index).Text = ""
        Me.TextIp4(Index).Text = ""
        Me.TextName(Index).Text = ""
    Else
        Call InitComboParam(Index, Me.cbChanel(Index).ListIndex)
        
        'selection des parametres par defaut
        Me.cbParam(Index).ListIndex = SearchParamId(Me.cbChanel(Index).ListIndex, sEquipmentWork.usDevioChanelParamID(Me.cbChanel(Index).ListIndex))
    
        'CANAL_NULL ne peut utiliser que PARAM_NULL
        If sEquipmentWork.sDevioIChanelIhm(Me.cbChanel(Index).ListIndex).usID = ID_NULL_ENTITY Then
            Me.cbParam(Index).Enabled = False
        Else
            Me.cbParam(Index).Enabled = True
        End If
        
        Me.LabelDesc(Index).Caption = sEquipmentWork.sDevioChannelLinkIC(sEquipmentWork.usDevioChanneLinkID(Me.cbChanel(Index).ListIndex)).szDesc
        iPhone = sEquipmentWork.sDevioChannelLinkIC(sEquipmentWork.usDevioChanneLinkID(Me.cbChanel(Index).ListIndex)).iPhone
        iRas = sEquipmentWork.sDevioChannelLinkIC(sEquipmentWork.usDevioChanneLinkID(Me.cbChanel(Index).ListIndex)).iRas
        iTCP = sEquipmentWork.sDevioChannelLinkIC(sEquipmentWork.usDevioChanneLinkID(Me.cbChanel(Index).ListIndex)).iTCP
        
        Me.LabelPhone(Index).Enabled = CBool(iPhone)
        Me.TextPhone(Index).Enabled = CBool(iPhone)
        Me.LabelRas(Index).Enabled = CBool(iRas)
        Me.TextRas(Index).Enabled = CBool(iRas)
        Me.LabelSocket(Index).Enabled = CBool(iTCP)
        Me.TextSocket(Index).Enabled = CBool(iTCP)
        Me.CheckClient(Index).Enabled = CBool(iTCP)
        Me.CheckUDP(Index).Enabled = CBool(iTCP)
        
        If CBool(iTCP) = True Then
            'double coche de la case pour rendre dispo ou non les autres
            If Me.CheckClient(Index).value = Checked Then
                Me.CheckClient(Index).value = Unchecked
                Me.CheckClient(Index).value = Checked
            Else
                Me.CheckClient(Index).value = Checked
                Me.CheckClient(Index).value = Unchecked
            End If
        Else
            Me.LabelIp(Index).Enabled = CBool(iTCP)
            Me.TextIp1(Index).Enabled = CBool(iTCP)
            Me.TextIp2(Index).Enabled = CBool(iTCP)
            Me.TextIp3(Index).Enabled = CBool(iTCP)
            Me.TextIp4(Index).Enabled = CBool(iTCP)
            Me.LabelP1(Index).Enabled = CBool(iTCP)
            Me.LabelP2(Index).Enabled = CBool(iTCP)
            Me.LabelP3(Index).Enabled = CBool(iTCP)
            Me.LabelOr(Index).Enabled = CBool(iTCP)
            Me.LabelName(Index).Enabled = CBool(iTCP)
            Me.TextName(Index).Enabled = CBool(iTCP)
        End If
        
        Me.FrameConnection(Index).Enabled = True
        
    End If

End Sub

Private Sub cbCount_Click()
Dim iIndex As Integer
    
    'liste disponible
    For iIndex = 0 To Me.cbCount.ListIndex - 1
        Me.cbChanel(iIndex).Enabled = True
        
        'Me.cbParam(iIndex).Enabled = True
        If Me.cbChanel(iIndex).ListIndex = COMBO_NO_SELECTION Then
            Me.cbParam(iIndex).Enabled = False
        Else
            If sEquipmentWork.sDevioIChanelIhm(Me.cbChanel(iIndex).ListIndex).usID = ID_NULL_ENTITY Then
                Me.cbParam(iIndex).Enabled = False
            Else
                Me.cbParam(iIndex).Enabled = True
            End If
        End If
        
        'Me.FrameConnection(iIndex).Enabled = True
        
        If Me.sstabChannel.TabEnabled(iIndex) = False Then
            'nouvel onglet visible: prend les parametres de connexion du 1er onglet
            If iIndex <> 0 And bLoading = False Then
                Me.TextPhone(iIndex).Text = Me.TextPhone(0).Text
                Me.TextRas(iIndex).Text = Me.TextRas(0).Text
                Me.TextSocket(iIndex).Text = Me.TextSocket(0).Text
                Me.CheckClient(iIndex).value = Me.CheckClient(0).value
                Me.CheckUDP(iIndex).value = Me.CheckUDP(0).value
                Me.TextIp1(iIndex).Text = Me.TextIp1(0).Text
                Me.TextIp2(iIndex).Text = Me.TextIp2(0).Text
                Me.TextIp3(iIndex).Text = Me.TextIp3(0).Text
                Me.TextIp4(iIndex).Text = Me.TextIp4(0).Text
                Me.TextName(iIndex).Text = Me.TextName(0).Text
            End If
        End If
        Me.sstabChannel.TabEnabled(iIndex) = True
    Next iIndex
    
    'liste indisponible
    For iIndex = Me.cbCount.ListIndex To MAX_CHANNEL - 1
        Me.cbChanel(iIndex).Enabled = False
        Me.cbParam(iIndex).Enabled = False
        Me.FrameConnection(iIndex).Enabled = False
        Me.sstabChannel.TabEnabled(iIndex) = False
        
        Me.cbChanel(iIndex).ListIndex = COMBO_NO_SELECTION
    Next iIndex
    
    If Me.sstabChannel.Tab >= Me.cbCount.ListIndex Then
        Me.sstabChannel.Tab = 0
    End If

End Sub

Private Sub CheckClient_Click(Index As Integer)

'    If Me.CheckClient(Index).Value = Checked Then
'        Me.LabelIp(Index).Enabled = False
'        Me.TextIp1(Index).Enabled = False
'        Me.TextIp2(Index).Enabled = False
'        Me.TextIp3(Index).Enabled = False
'        Me.TextIp4(Index).Enabled = False
'        Me.LabelP1(Index).Enabled = False
'        Me.LabelP2(Index).Enabled = False
'        Me.LabelP3(Index).Enabled = False
'        Me.LabelOr(Index).Enabled = False
'        Me.LabelName(Index).Enabled = False
'        Me.TextName(Index).Enabled = False
'    Else
        Me.LabelIp(Index).Enabled = True
        Me.TextIp1(Index).Enabled = True
        Me.TextIp2(Index).Enabled = True
        Me.TextIp3(Index).Enabled = True
        Me.TextIp4(Index).Enabled = True
        Me.LabelP1(Index).Enabled = True
        Me.LabelP2(Index).Enabled = True
        Me.LabelP3(Index).Enabled = True
        Me.LabelOr(Index).Enabled = True
        Me.LabelName(Index).Enabled = True
        Me.TextName(Index).Enabled = True
'    End If
    
End Sub

Private Sub CmdOK_Click()
Dim iIndex As Integer

    If CheckSelection = True Then
        'pas de canaux: CANAL_NULL en 1
            If Me.cbCount.ListIndex < 1 Then
                sEquipmentWork.sIhmChannelSelect(0).usIDCanal = ID_NULL_ENTITY
                sEquipmentWork.sIhmChannelSelect(0).usIDParamCanal = ID_NULL_ENTITY
                sEquipmentWork.sIhmChannelSelect(0).szConnection = ""
                For iIndex = 1 To DEVIO_MAX_CHANNEL_EQ - 1
                    sEquipmentWork.sIhmChannelSelect(iIndex).usIDCanal = 0
                    sEquipmentWork.sIhmChannelSelect(iIndex).usIDParamCanal = 0
                    sEquipmentWork.sIhmChannelSelect(iIndex).szConnection = ""
                Next iIndex
            Else
                For iIndex = 0 To DEVIO_MAX_CHANNEL_EQ - 1
                    sEquipmentWork.sIhmChannelSelect(iIndex).usIDCanal = GetIChanelId(Me.cbChanel(iIndex).ListIndex)
                    sEquipmentWork.sIhmChannelSelect(iIndex).usIDParamCanal = GetPChanelId(Me.cbChanel(iIndex).ListIndex, Me.cbParam(iIndex).ListIndex)
                    sEquipmentWork.sIhmChannelSelect(iIndex).szConnection = SaveConnection(iIndex)
                Next iIndex
            End If
        
        Unload Me
    End If
    
End Sub

Private Sub Form_KeyDown(KeyCode As Integer, Shift As Integer)

    If KeyCode = vbKeyEscape Then
        Unload Me
    ElseIf KeyCode = vbKeyReturn Then
        CmdOK_Click
    End If

End Sub

Private Sub Form_Load()
Dim iIndex As Integer

    DllLoadResStrings Me
    
    bLoading = False
    
    For iIndex = 0 To MAX_CHANNEL - 1
        'pas de tag pour le sstab!
        Me.sstabChannel.TabCaption(iIndex) = DllLoadResString(121 + iIndex)
        'onglets non accessibles
        Me.sstabChannel.TabEnabled(iIndex) = False
        'limite champs connexion
        Me.TextIp1(iIndex).MaxLength = LEN_IP_ADDRESS
        Me.TextIp2(iIndex).MaxLength = LEN_IP_ADDRESS
        Me.TextIp3(iIndex).MaxLength = LEN_IP_ADDRESS
        Me.TextIp4(iIndex).MaxLength = LEN_IP_ADDRESS
        Me.TextSocket(iIndex).MaxLength = LEN_IP_SOCKET
        Me.TextPhone(iIndex).MaxLength = LEN_PHONE
        Me.TextName(iIndex).MaxLength = LEN_NETWORK
        Me.TextRas(iIndex).MaxLength = LEN_RAS
    Next iIndex
    
    'nombre de canaux
    Me.cbCount.Clear
    For iIndex = 0 To MAX_CHANNEL
        Me.cbCount.AddItem iIndex, iIndex
    Next iIndex
    
    'affichage 1er onglet
    Me.sstabChannel.Tab = 0
    sstabChannel_Click (0)
    
    'init des combos
    InitCombos
    
    'chargement de la conf
    LoadChanel
    
    If App.EXEName = "DevioStudio" Then
        bActiveX = False
    Else
        bActiveX = True
        
        'modalite de la fenetre
        SetWindowPosTOPMOST Me.hWnd
    End If
    
End Sub

Private Sub TextIp1_Change(Index As Integer)
    If Me.TextIp1(Index).SelStart = LEN_IP_ADDRESS Then
        Me.TextIp2(Index).SetFocus
    End If
End Sub

Private Sub TextIp1_KeyPress(Index As Integer, KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextIp1(Index), KeyAscii)
End Sub

Private Sub TextIp2_Change(Index As Integer)
    If Me.TextIp2(Index).SelStart = LEN_IP_ADDRESS Then
        Me.TextIp3(Index).SetFocus
    End If
End Sub

Private Sub TextIp2_KeyPress(Index As Integer, KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextIp2(Index), KeyAscii)
End Sub

Private Sub TextIp3_Change(Index As Integer)
    If Me.TextIp3(Index).SelStart = LEN_IP_ADDRESS Then
        Me.TextIp4(Index).SetFocus
    End If
End Sub

Private Sub TextIp3_KeyPress(Index As Integer, KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextIp3(Index), KeyAscii)
End Sub

Private Sub TextIp4_Change(Index As Integer)
    If Me.TextIp4(Index).SelStart = LEN_IP_ADDRESS Then
        Me.cmdOK.SetFocus
    End If
End Sub

Private Sub TextIp4_KeyPress(Index As Integer, KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextIp4(Index), KeyAscii)
End Sub

Private Sub TextPhone_KeyPress(Index As Integer, KeyAscii As Integer)
    'KeyAscii = CheckInputChar(Me.TextPhone(Index), KeyAscii)
End Sub

Private Sub TextSocket_Change(Index As Integer)
    
    If Me.TextSocket(Index).Text <> "" Then
        Me.CheckClient(Index).Enabled = True
        'double coche de la case
        If Me.CheckClient(Index).value = Checked Then
            Me.CheckClient(Index).value = Unchecked
            Me.CheckClient(Index).value = Checked
        Else
            Me.CheckClient(Index).value = Checked
            Me.CheckClient(Index).value = Unchecked
        End If
    Else
        Me.CheckClient(Index).Enabled = False
        Me.CheckUDP(Index).Enabled = False
        Me.LabelIp(Index).Enabled = False
        Me.TextIp1(Index).Enabled = False
        Me.TextIp2(Index).Enabled = False
        Me.TextIp3(Index).Enabled = False
        Me.TextIp4(Index).Enabled = False
        Me.LabelP1(Index).Enabled = False
        Me.LabelP2(Index).Enabled = False
        Me.LabelP3(Index).Enabled = False
        Me.LabelOr(Index).Enabled = False
        Me.LabelName(Index).Enabled = False
        Me.TextName(Index).Enabled = False
    End If
    
End Sub

Private Sub TextSocket_KeyPress(Index As Integer, KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextSocket(Index), KeyAscii)
End Sub

Private Sub sstabChannel_Click(PreviousTab As Integer)
Dim iIndex As Integer
Dim iIncrement As Integer

    For iIndex = 0 To MAX_CHANNEL - 1
        If Me.sstabChannel.Tab = iIndex Then
            Me.cbChanel(iIndex).TabStop = True
            Me.cbParam(iIndex).TabStop = True
            Me.TextPhone(iIndex).TabStop = True
            Me.TextRas(iIndex).TabStop = True
            Me.TextSocket(iIndex).TabStop = True
            Me.CheckClient(iIndex).TabStop = True
            Me.CheckUDP(iIndex).TabStop = True
            Me.TextName(iIndex).TabStop = True
            Me.TextIp1(iIndex).TabStop = True
            Me.TextIp2(iIndex).TabStop = True
            Me.TextIp3(iIndex).TabStop = True
            Me.TextIp4(iIndex).TabStop = True
            
            iIncrement = 0
            
            Me.cbCount.TabIndex = iIncrement
            Me.sstabChannel.TabIndex = IncrementInteger(iIncrement)
            Me.cbChanel(iIndex).TabIndex = IncrementInteger(iIncrement)
            Me.cbParam(iIndex).TabIndex = IncrementInteger(iIncrement)
            Me.TextPhone(iIndex).TabIndex = IncrementInteger(iIncrement)
            Me.TextRas(iIndex).TabIndex = IncrementInteger(iIncrement)
            Me.TextSocket(iIndex).TabIndex = IncrementInteger(iIncrement)
            Me.CheckClient(iIndex).TabIndex = IncrementInteger(iIncrement)
            Me.CheckUDP(iIndex).TabIndex = IncrementInteger(iIncrement)
            Me.TextName(iIndex).TabIndex = IncrementInteger(iIncrement)
            Me.TextIp1(iIndex).TabIndex = IncrementInteger(iIncrement)
            Me.TextIp2(iIndex).TabIndex = IncrementInteger(iIncrement)
            Me.TextIp3(iIndex).TabIndex = IncrementInteger(iIncrement)
            Me.TextIp4(iIndex).TabIndex = IncrementInteger(iIncrement)
            Me.cmdOK.TabIndex = IncrementInteger(iIncrement)
            
        Else
            Me.cbChanel(iIndex).TabStop = False
            Me.cbParam(iIndex).TabStop = False
            Me.TextPhone(iIndex).TabStop = False
            Me.TextRas(iIndex).TabStop = False
            Me.TextSocket(iIndex).TabStop = False
            Me.CheckClient(iIndex).TabStop = False
            Me.CheckUDP(iIndex).TabStop = False
            Me.TextName(iIndex).TabStop = False
            Me.TextIp1(iIndex).TabStop = False
            Me.TextIp2(iIndex).TabStop = False
            Me.TextIp3(iIndex).TabStop = False
            Me.TextIp4(iIndex).TabStop = False
        End If
    Next iIndex

End Sub

Private Sub InitCombos()
Dim iIndex As Integer
Dim iIndexChannel As Integer

    'tableau des ID
    ReDim iIChanelId(sEquipmentWork.usNumberIChanel)
    ReDim iPChanelId(sEquipmentWork.usNumberIChanel, sEquipmentWork.usNumberPChanel)
    ReDim iDefParamId(sEquipmentWork.usNumberIChanel)
    
    'effacement
    For iIndexChannel = 0 To DEVIO_MAX_CHANNEL_EQ - 1
        Me.cbChanel(iIndexChannel).Clear
        Me.LabelDesc(iIndexChannel).Caption = ""
        Me.cbParam(iIndexChannel).Clear
        Me.TextPhone(iIndexChannel).Text = ""
        Me.TextRas(iIndexChannel).Text = ""
        Me.TextSocket(iIndexChannel).Text = ""
        'Me.CheckClient(iIndexChannel).Value = Unchecked
        'Me.CheckUDP(iIndexChannel).Value = Unchecked
        Me.TextIp1(iIndexChannel).Text = ""
        Me.TextIp2(iIndexChannel).Text = ""
        Me.TextIp3(iIndexChannel).Text = ""
        Me.TextIp4(iIndexChannel).Text = ""
        Me.TextName(iIndexChannel).Text = ""
    Next iIndexChannel
    
    'remplissage combos canaux
    For iIndex = 0 To sEquipmentWork.usNumberIChanel - 1
        For iIndexChannel = 0 To DEVIO_MAX_CHANNEL_EQ - 1
            Me.cbChanel(iIndexChannel).AddItem sEquipmentWork.sDevioIChanelIhm(iIndex).szMnemo, iIndex
        Next iIndexChannel
        
        iIChanelId(iIndex) = sEquipmentWork.sDevioIChanelIhm(iIndex).usID
        iDefParamId(iIndex) = sEquipmentWork.usDevioChanelParamID(iIndex)
    Next iIndex
    
End Sub

Private Sub InitComboParam(iTab As Integer, iChannel As Integer)
Dim iIndex As Integer

    Me.cbParam(iTab).Clear
    
    For iIndex = 0 To sEquipmentWork.usNumberPCIC(iChannel) - 1
        Me.cbParam(iTab).AddItem sEquipmentWork.sDevioPCICIhm(iChannel).sDevioPChanelIhm(iIndex).szMnemo, iIndex
        
        iPChanelId(iChannel, iIndex) = sEquipmentWork.sDevioPCICIhm(iChannel).sDevioPChanelIhm(iIndex).usID
    Next iIndex

End Sub

Private Sub LoadChanel()
Dim iIndex As Integer
Dim szIP1 As String
Dim szIP2 As String
Dim szIP3 As String
Dim szIP4 As String
Dim szName As String

    For iIndex = 0 To DEVIO_MAX_CHANNEL_EQ - 1
        'si creation
        If sEquipmentWork.sIhmChannelSelect(iIndex).usIDCanal >= ID_NULL_ENTITY Then
            Me.cbChanel(iIndex).ListIndex = SearchChanelId(sEquipmentWork.sIhmChannelSelect(iIndex).usIDCanal)
            Me.cbParam(iIndex).ListIndex = SearchParamId(Me.cbChanel(iIndex).ListIndex, sEquipmentWork.sIhmChannelSelect(iIndex).usIDParamCanal)
            LoadConnection sEquipmentWork.sIhmChannelSelect(iIndex).szConnection, Me.TextPhone(iIndex), Me.TextRas(iIndex), Me.TextSocket(iIndex), Me.CheckClient(iIndex), Me.CheckUDP(iIndex), szIP1, szIP2, szIP3, szIP4, szName
            
            Me.TextName(iIndex).Text = szName
            
            If szIP1 <> "" And szIP2 <> "" And szIP3 <> "" And szIP4 <> "" Then
                Me.TextIp1(iIndex).Text = szIP1
                Me.TextIp2(iIndex).Text = szIP2
                Me.TextIp3(iIndex).Text = szIP3
                Me.TextIp4(iIndex).Text = szIP4
                
                On Error GoTo IpError
                Me.TextIp1(iIndex).Text = CInt(Me.TextIp1(iIndex).Text)
                Me.TextIp2(iIndex).Text = CInt(Me.TextIp2(iIndex).Text)
                Me.TextIp3(iIndex).Text = CInt(Me.TextIp3(iIndex).Text)
                Me.TextIp4(iIndex).Text = CInt(Me.TextIp4(iIndex).Text)
                On Error GoTo 0
                
                Me.TextName(iIndex).Text = ""
                
                GoTo IpNext
                
IpError:
                Me.TextIp1(iIndex).Text = ""
                Me.TextIp2(iIndex).Text = ""
                Me.TextIp3(iIndex).Text = ""
                Me.TextIp4(iIndex).Text = ""
                
IpNext:

            End If
            'si le canal est CANAL_NULL et si il n'y a aucun parametres de connexion:
            'il n'y a plus de canaux de communication utilises
            If (sEquipmentWork.sIhmChannelSelect(iIndex).usIDCanal = ID_NULL_ENTITY _
            And Me.TextPhone(iIndex).Text = "" And Me.TextRas(iIndex).Text = "" And Me.TextSocket(iIndex).Text = "" _
            And Me.TextIp1(iIndex).Text = "" And Me.TextIp2(iIndex).Text = "" And Me.TextIp3(iIndex).Text = "" And Me.TextIp4(iIndex).Text = "") _
            Then
                'nombre de canaux configure = 0
                bLoading = True
                Me.cbCount.ListIndex = iIndex
                bLoading = False
                'plus d'autres canaux
                Exit For
            Else
                bLoading = True
                Me.cbCount.ListIndex = iIndex + 1
                bLoading = False
            End If
            
        Else
            'nombre de canaux configure
            'Me.cbCount.ListIndex = iIndex
            
            If (iIndex > 0 And sEquipmentWork.sIhmChannelSelect(iIndex).usIDCanal = 0) Then
                'nombre de canaux configure
                bLoading = True
                Me.cbCount.ListIndex = iIndex
                bLoading = False
            End If
            
            'plus d'autres canaux
            Exit For
        End If
    Next iIndex
    
End Sub

Private Function SearchChanelId(lChanelId As Long)
Dim iIndex As Integer

    'init (pas de selection)
    SearchChanelId = COMBO_NO_SELECTION
    
    For iIndex = 0 To sEquipmentWork.usNumberIChanel - 1
        If iIChanelId(iIndex) = lChanelId Then
            SearchChanelId = iIndex
            'sortie
            Exit For
        End If
    Next iIndex

End Function

Private Function SearchParamId(iChannel As Integer, lParamId As Long)
Dim iIndex As Integer

    'init (pas de selection)
    SearchParamId = COMBO_NO_SELECTION
    
    For iIndex = 0 To sEquipmentWork.usNumberPChanel - 1
        If iPChanelId(iChannel, iIndex) = lParamId Then
            SearchParamId = iIndex
            'sortie
            Exit For
        End If
    Next iIndex

End Function

Private Function GetIChanelId(iIndex As Integer) As Integer
    
    If iIndex = COMBO_NO_SELECTION Then
        GetIChanelId = 0
    Else
        GetIChanelId = iIChanelId(iIndex)
    End If
    
End Function

Private Function GetPChanelId(iChannel As Integer, iIndex As Integer) As Integer
    
    If iIndex = COMBO_NO_SELECTION Then
        GetPChanelId = 0
    Else
        GetPChanelId = iPChanelId(iChannel, iIndex)
    End If
    
End Function

Private Sub LoadConnection(szConnectionAddress As String, tbPhone As TextBox, tbRas As TextBox, tbSocket As TextBox, cbClient As CheckBox, cbUdp As CheckBox, szIP1 As String, szIP2 As String, szIP3 As String, szIP4 As String, szName As String)
Dim iIndex As Integer
Dim szWord() As String
Dim iWord As Integer
Dim iPosition As Integer
Dim iIndice As Integer

    'init
    iWord = 0
    iPosition = 1
    
    tbPhone.Text = ""
    tbRas.Text = ""
    tbSocket.Text = ""
    cbClient.value = Unchecked
    cbUdp.value = Unchecked
    szIP1 = ""
    szIP2 = ""
    szIP3 = ""
    szIP4 = ""
    szName = ""
    
    If szConnectionAddress <> "" Then
        ReDim szWord(0)
        iWord = 0
        
        'recup de tous les mots de l'adresse
        For iIndex = 1 To Len(szConnectionAddress)
            If Mid(szConnectionAddress, iIndex, 1) = " " Then
                '1 mot en plus (n'utilise pas la position 0)
                iWord = iWord + 1
                ReDim Preserve szWord(iWord)
                
                szWord(iWord) = Mid(szConnectionAddress, iPosition, iIndex - iPosition)
                
                'nouvelle position de l'indice
                iPosition = iIndex + 1
            End If
        Next iIndex
        
        'recup du dernier mot
        iWord = iWord + 1
        ReDim Preserve szWord(iWord)
        szWord(iWord) = Mid(szConnectionAddress, iPosition)
    
        For iIndex = 1 To iWord
            'si mot cle PSTN suivi d'au moins 1 mot
            If szWord(iIndex) = CH_PHONE_KEYWORD And iWord >= (iIndex + 1) Then
                tbPhone.Text = szWord(iIndex + 1)
            End If
            
            'si mot cle RAS suivi d'au moins 1 mot
            If szWord(iIndex) = CH_RAS_KEYWORD And iWord >= (iIndex + 1) Then
                tbRas.Text = szWord(iIndex + 1)
            End If
            
            'si mot cle TCP suivi d'au moins 2 ou 3 mots
            If szWord(iIndex) = CH_TCP_KEYWORD And iWord >= (iIndex + 2) _
            Or szWord(iIndex) = CH_TCP_KEYWORD And iWord >= (iIndex + 3) _
            Or szWord(iIndex) = CH_UDP_KEYWORD And iWord >= (iIndex + 2) _
            Or szWord(iIndex) = CH_UDP_KEYWORD And iWord >= (iIndex + 3) Then
                'Si UDP
                If szWord(iIndex) = CH_UDP_KEYWORD Then
                    cbUdp.value = Checked
                End If

                'Si serveur
                If szWord(iIndex + 1) = CH_SERVER_KEYWORD Then
                    '3 mots doivent definir TCP
                    If iWord >= (iIndex + 3) Then
                        cbClient.value = Unchecked
                        tbSocket.Text = szWord(iIndex + 3)
                        szName = szWord(iIndex + 2)
                    Else
                        cbClient.value = Checked
                        tbSocket.Text = szWord(iIndex + 2)
                        szName = ""
                    End If
                Else
                    '3 mots peuvent definir TCP
                    If iWord >= (iIndex + 3) Then
                        tbSocket.Text = szWord(iIndex + 3)
                        szName = szWord(iIndex + 2)
                    Else
                        tbSocket.Text = szWord(iIndex + 2)
                        szName = ""
                    End If
                    cbClient.value = Checked
                End If
                
                szIP1 = szName
                    
                If szIP1 <> "" Then
                    For iIndice = 1 To Len(szIP1)
                        If Mid(szIP1, iIndice, 1) = "." Then
                            If iIndice <= LEN_IP_ADDRESS + 1 Then
                                szIP2 = Mid(szIP1, iIndice + 1)
                                szIP1 = Mid(szIP1, 1, iIndice - 1)
                            Else
                                szIP1 = ""
                            End If
                            
                            If szIP1 = "" Then
                                szIP2 = ""
                            End If
                            
                            Exit For
                        End If
                    Next iIndice
                    
                    If iIndice = (Len(szIP1) + 1) And szIP2 = "" Then
                        szIP1 = ""
                    End If
                End If
                
                If szIP2 <> "" Then
                    For iIndice = 1 To Len(szIP2)
                        If Mid(szIP2, iIndice, 1) = "." Then
                            If iIndice <= LEN_IP_ADDRESS + 1 Then
                                szIP3 = Mid(szIP2, iIndice + 1)
                                szIP2 = Mid(szIP2, 1, iIndice - 1)
                            Else
                                szIP2 = ""
                                szIP1 = ""
                            End If
                            
                            If szIP2 = "" Then
                                szIP3 = ""
                                szIP1 = ""
                            End If
                            
                            Exit For
                        End If
                    Next iIndice
                    
                    If iIndice = (Len(szIP2) + 1) And szIP3 = "" Then
                        szIP2 = ""
                        szIP1 = ""
                    End If
                End If
                
                If szIP3 <> "" Then
                    For iIndice = 1 To Len(szIP3)
                        If Mid(szIP3, iIndice, 1) = "." Then
                            If iIndice <= LEN_IP_ADDRESS + 1 Then
                                szIP4 = Mid(szIP3, iIndice + 1)
                                szIP3 = Mid(szIP3, 1, iIndice - 1)
                            Else
                                szIP3 = ""
                                szIP2 = ""
                                szIP1 = ""
                            End If
                            
                            If szIP3 = "" Then
                                szIP4 = ""
                                szIP2 = ""
                                szIP1 = ""
                            End If
                            
                            Exit For
                        End If
                    Next iIndice
                    
                    If iIndice = (Len(szIP3) + 1) And szIP4 = "" Then
                        szIP3 = ""
                        szIP2 = ""
                        szIP1 = ""
                    End If
                End If
                
                If szIP4 <> "" Then
                    If Len(szIP4) <= LEN_IP_ADDRESS Then
                        'szName = ""
                    Else
                        szIP4 = ""
                        szIP2 = ""
                        szIP3 = ""
                        szIP4 = ""
                    End If
                End If
                
            End If
        Next iIndex
        
    End If
    
    
End Sub

Private Function SaveConnection(iIndexTab As Integer) As String
Dim szConnectionAddress As String

    'init
    szConnectionAddress = ""
    
    If Me.TextSocket(iIndexTab).Text <> "" And Me.TextSocket(iIndexTab).Enabled = True Then

        If Me.CheckUDP(iIndexTab).value = Checked Then
            szConnectionAddress = szConnectionAddress & CH_UDP_KEYWORD & " "
        Else
            szConnectionAddress = szConnectionAddress & CH_TCP_KEYWORD & " "
        End If

        If Me.CheckClient(iIndexTab).value = Checked Then
            szConnectionAddress = szConnectionAddress & CH_CLIENT_KEYWORD & " "
        Else
            szConnectionAddress = szConnectionAddress & CH_SERVER_KEYWORD & " "
        End If

        If Me.TextName(iIndexTab).Text <> "" Then
            szConnectionAddress = szConnectionAddress & Me.TextName(iIndexTab).Text & " "
        Else
            szConnectionAddress = szConnectionAddress & CStr(CInt(Me.TextIp1(iIndexTab).Text)) & "." & CStr(CInt(Me.TextIp2(iIndexTab).Text)) & "." & CStr(CInt(Me.TextIp3(iIndexTab).Text)) & "." & CStr(CInt(Me.TextIp4(iIndexTab).Text)) & " "
        End If

        szConnectionAddress = szConnectionAddress & CStr(CLng(Me.TextSocket(iIndexTab).Text))
    End If
    
    If Me.TextPhone(iIndexTab).Text <> "" And Me.TextPhone(iIndexTab).Enabled = True Then
        If szConnectionAddress <> "" Then
            szConnectionAddress = szConnectionAddress & " "
        End If
        
        szConnectionAddress = szConnectionAddress & CH_PHONE_KEYWORD & " " & Me.TextPhone(iIndexTab).Text
    End If
    
    If Me.TextRas(iIndexTab).Text <> "" And Me.TextRas(iIndexTab).Enabled = True Then
        If szConnectionAddress <> "" Then
            szConnectionAddress = szConnectionAddress & " "
        End If
        
        szConnectionAddress = szConnectionAddress & CH_RAS_KEYWORD & " " & Me.TextRas(iIndexTab).Text
    End If
    
    'retour
    SaveConnection = szConnectionAddress
    
End Function

Private Function CheckSelection() As Boolean
Dim iIndex As Integer
Dim bExit As Integer
Dim szMessage As String
Dim szCheckPhone As String
Dim szCheckRAS As String
Dim szCheckTCP As String
Dim iPhone As Integer
Dim iRas As Integer
Dim iTCP As Integer

    'init
    CheckSelection = True
    bExit = False
    szMessage = ""
    szCheckPhone = ""
    szCheckRAS = ""
    szCheckTCP = ""
    
    If Me.cbCount.ListIndex > 0 Then
        For iIndex = 0 To Me.cbCount.ListIndex - 1
            If Me.cbChanel(iIndex).Text = "" Then
                szMessage = szMessage & Chr(13) & DllLoadResString(136)
                bExit = True
            End If
            
            If Me.cbParam(iIndex).Text = "" Then
                szMessage = szMessage & Chr(13) & DllLoadResString(137)
                bExit = True
            End If
            
            'impossible d'avoir CANAL_NULL, PARAM_NULL, sans IP ailleurs qu'en dernier
            If iIndex <> (Me.cbCount.ListIndex - 1) _
            And GetIChanelId(Me.cbChanel(iIndex).ListIndex) = ID_NULL_ENTITY _
            And GetPChanelId(Me.cbChanel(iIndex).ListIndex, Me.cbParam(iIndex).ListIndex) = ID_NULL_ENTITY _
            And Me.TextSocket(iIndex).Text = "" _
            Then
                szMessage = szMessage & DllLoadResString(139)
                bExit = True
            End If
            
            iPhone = sEquipmentWork.sDevioChannelLinkIC(sEquipmentWork.usDevioChanneLinkID(Me.cbChanel(iIndex).ListIndex + 1)).iPhone
            iRas = sEquipmentWork.sDevioChannelLinkIC(sEquipmentWork.usDevioChanneLinkID(Me.cbChanel(iIndex).ListIndex + 1)).iRas
            iTCP = sEquipmentWork.sDevioChannelLinkIC(sEquipmentWork.usDevioChanneLinkID(Me.cbChanel(iIndex).ListIndex + 1)).iTCP
            
            'telephone seul
            If Me.TextPhone(iIndex).Enabled = True And Me.TextRas(iIndex).Enabled = False And Me.TextSocket(iIndex).Enabled = False Then
                szCheckPhone = CheckPhone(Me.TextPhone(iIndex).Text, CBool(iPhone - MANDATORY_LINKIC))
                If szCheckPhone <> "" Then
                    szMessage = szMessage & Chr(13) & szCheckPhone
                    bExit = True
                End If
            End If
            
            'RAS seul
            If Me.TextPhone(iIndex).Enabled = False And Me.TextRas(iIndex).Enabled = True And Me.TextSocket(iIndex).Enabled = False Then
                szCheckRAS = CheckRAS(Me.TextRas(iIndex).Text, CBool(iRas - MANDATORY_LINKIC))
                If szCheckRAS <> "" Then
                    szMessage = szMessage & Chr(13) & szCheckRAS
                    bExit = True
                End If
            End If
            
            'TCP seul
            If Me.TextPhone(iIndex).Enabled = False And Me.TextRas(iIndex).Enabled = False And Me.TextSocket(iIndex).Enabled = True Then
                szCheckTCP = CheckTCP(Me.TextSocket(iIndex).Text, CBool(iTCP - MANDATORY_LINKIC), Me.CheckClient(iIndex).value, Me.TextName(iIndex).Text, Me.TextIp1(iIndex).Text, Me.TextIp2(iIndex).Text, Me.TextIp3(iIndex).Text, Me.TextIp4(iIndex).Text)
                If szCheckTCP <> "" Then
                    szMessage = szMessage & Chr(13) & szCheckTCP
                    bExit = True
                End If
            End If
            
            'telephone + RAS
            If Me.TextPhone(iIndex).Enabled = True And Me.TextRas(iIndex).Enabled = True And Me.TextSocket(iIndex).Enabled = False Then
                szCheckPhone = CheckPhone(Me.TextPhone(iIndex).Text, CBool(iPhone - MANDATORY_LINKIC))
                szCheckRAS = CheckRAS(Me.TextRas(iIndex).Text, CBool(iRas - MANDATORY_LINKIC))
                
                If szCheckPhone = "" And szCheckRAS = "" Then
                    If Me.TextPhone(iIndex).Text = "" And Me.TextRas(iIndex).Text = "" Then
                        szMessage = szMessage & Chr(13) & DllLoadResString(138)
                        bExit = True
                    End If
                Else
                    bExit = True
                        
                    If szCheckPhone <> "" Then
                        szMessage = szMessage & Chr(13) & szCheckPhone
                    End If
                    If szCheckRAS <> "" Then
                        szMessage = szMessage & Chr(13) & szCheckRAS
                    End If
                End If
            End If
            
            'telephone + TCP
            If Me.TextPhone(iIndex).Enabled = True And Me.TextRas(iIndex).Enabled = False And Me.TextSocket(iIndex).Enabled = True Then
                szCheckPhone = CheckPhone(Me.TextPhone(iIndex).Text, CBool(iPhone - MANDATORY_LINKIC))
                szCheckTCP = CheckTCP(Me.TextSocket(iIndex).Text, CBool(iTCP - MANDATORY_LINKIC), Me.CheckClient(iIndex).value, Me.TextName(iIndex).Text, Me.TextIp1(iIndex).Text, Me.TextIp2(iIndex).Text, Me.TextIp3(iIndex).Text, Me.TextIp4(iIndex).Text)
                
                If szCheckPhone = "" And szCheckTCP = "" Then
                    If Me.TextPhone(iIndex).Text = "" And Me.TextSocket(iIndex).Text = "" Then
                        szMessage = szMessage & Chr(13) & DllLoadResString(138)
                        bExit = True
                    End If
                Else
                    bExit = True
                    
                    If szCheckPhone <> "" Then
                        szMessage = szMessage & Chr(13) & szCheckPhone
                    End If
                    If szCheckTCP <> "" Then
                        szMessage = szMessage & Chr(13) & szCheckTCP
                    End If
                End If
            End If
            
            'RAS + TCP
            If Me.TextPhone(iIndex).Enabled = False And Me.TextRas(iIndex).Enabled = True And Me.TextSocket(iIndex).Enabled = True Then
                szCheckRAS = CheckRAS(Me.TextRas(iIndex).Text, CBool(iRas - MANDATORY_LINKIC))
                szCheckTCP = CheckTCP(Me.TextSocket(iIndex).Text, CBool(iTCP - MANDATORY_LINKIC), Me.CheckClient(iIndex).value, Me.TextName(iIndex).Text, Me.TextIp1(iIndex).Text, Me.TextIp2(iIndex).Text, Me.TextIp3(iIndex).Text, Me.TextIp4(iIndex).Text)
                
                If szCheckRAS = "" And szCheckTCP = "" Then
                    If Me.TextRas(iIndex).Text = "" And Me.TextSocket(iIndex).Text = "" Then
                        szMessage = szMessage & Chr(13) & DllLoadResString(138)
                        bExit = True
                    End If
                Else
                    bExit = True
                    
                    If szCheckRAS <> "" Then
                        szMessage = szMessage & Chr(13) & szCheckRAS
                    End If
                    If szCheckTCP <> "" Then
                        szMessage = szMessage & Chr(13) & szCheckTCP
                    End If
                End If
            End If
            
            'tous
            If Me.TextPhone(iIndex).Enabled = True And Me.TextRas(iIndex).Enabled = True And Me.TextSocket(iIndex).Enabled = True Then
                szCheckPhone = CheckPhone(Me.TextPhone(iIndex).Text, CBool(iPhone - MANDATORY_LINKIC))
                szCheckRAS = CheckRAS(Me.TextRas(iIndex).Text, CBool(iRas - MANDATORY_LINKIC))
                szCheckTCP = CheckTCP(Me.TextSocket(iIndex).Text, CBool(iTCP - MANDATORY_LINKIC), Me.CheckClient(iIndex).value, Me.TextName(iIndex).Text, Me.TextIp1(iIndex).Text, Me.TextIp2(iIndex).Text, Me.TextIp3(iIndex).Text, Me.TextIp4(iIndex).Text)
                
                If szCheckPhone = "" And szCheckRAS = "" And szCheckTCP = "" Then
                    If Me.TextPhone(iIndex).Text = "" And Me.TextRas(iIndex).Text = "" And Me.TextSocket(iIndex).Text = "" Then
                        szMessage = szMessage & Chr(13) & DllLoadResString(138)
                        bExit = True
                    End If
                Else
                    bExit = True
                    
                    If szCheckPhone <> "" Then
                        szMessage = szMessage & Chr(13) & szCheckPhone
                    End If
                    If szCheckRAS <> "" Then
                        szMessage = szMessage & Chr(13) & szCheckRAS
                    End If
                    If szCheckTCP <> "" Then
                        szMessage = szMessage & Chr(13) & szCheckTCP
                    End If
                End If
            End If
            
            If bExit = True Then
                CheckSelection = False
                MsgBox szMessage, vbExclamation, DllLoadResString(131) & CStr(iIndex + 1)
                Exit For
            End If
        Next iIndex
    Else
        If Me.cbCount.ListIndex < 0 Then
            CheckSelection = False
            MsgBox DllLoadResString(135), vbExclamation, ""
        End If
    End If
    
End Function

Private Function CheckPhone(szText As String, bEmptyOK As Boolean) As String

    CheckPhone = ""
    
    If szText = "" Then
        If bEmptyOK = False Then
            CheckPhone = DllLoadResString(180)
        End If
    End If

End Function

Private Function CheckRAS(szText As String, bEmptyOK As Boolean) As String
Dim iIndex As Integer

    CheckRAS = ""
    
    If szText = "" Then
        If bEmptyOK = False Then
            CheckRAS = DllLoadResString(181)
        End If
    Else
        For iIndex = 1 To Len(szText)
            If Mid(szText, iIndex, 1) = " " Then
                CheckRAS = DllLoadResString(182)
                Exit For
            End If
        Next iIndex
    End If
    
End Function

Private Function CheckTCP(szText As String, bEmptyOK As Boolean, iClient As Integer, szName As String, szIP1 As String, szIP2 As String, szIP3 As String, szIP4 As String) As String
Dim iIndex As Integer

    CheckTCP = ""
    
    If szText = "" Then
        If bEmptyOK = False Then
            CheckTCP = DllLoadResString(183)
        End If
    Else
        If iClient = Unchecked Then
            If szName = "" Then
                If szIP1 = "" And szIP2 = "" And szIP3 = "" And szIP4 = "" Then
                    CheckTCP = DllLoadResString(186)
                Else
                    If szIP1 = "" Or szIP2 = "" Or szIP3 = "" Or szIP4 = "" Then
                        CheckTCP = DllLoadResString(185)
                    End If
                End If
            Else
                For iIndex = 1 To Len(szName)
                    If Mid(szName, iIndex, 1) = " " Then
                        CheckTCP = DllLoadResString(184)
                        Exit For
                    End If
                Next iIndex
            End If
        End If
    End If
    
End Function

