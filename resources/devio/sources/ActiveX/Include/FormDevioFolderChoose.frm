VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
Begin VB.Form FormDevioFolderChoose 
   BorderStyle     =   5  'Sizable ToolWindow
   Caption         =   "FormDevioFolderChoose"
   ClientHeight    =   3615
   ClientLeft      =   60
   ClientTop       =   330
   ClientWidth     =   3180
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   3615
   ScaleWidth      =   3180
   ShowInTaskbar   =   0   'False
   StartUpPosition =   1  'CenterOwner
   Tag             =   "80"
   Begin MSComctlLib.StatusBar sbFolder 
      Align           =   2  'Align Bottom
      Height          =   375
      Left            =   0
      TabIndex        =   2
      Top             =   3240
      Width           =   3180
      _ExtentX        =   5609
      _ExtentY        =   661
      _Version        =   393216
      BeginProperty Panels {8E3867A5-8586-11D1-B16A-00C0F0283628} 
         NumPanels       =   3
         BeginProperty Panel1 {8E3867AB-8586-11D1-B16A-00C0F0283628} 
            Alignment       =   1
            AutoSize        =   1
            Bevel           =   0
         EndProperty
         BeginProperty Panel2 {8E3867AB-8586-11D1-B16A-00C0F0283628} 
            Alignment       =   1
            Bevel           =   2
            Text            =   "OK"
            TextSave        =   "OK"
         EndProperty
         BeginProperty Panel3 {8E3867AB-8586-11D1-B16A-00C0F0283628} 
            Alignment       =   1
            AutoSize        =   1
            Bevel           =   0
         EndProperty
      EndProperty
   End
   Begin VB.DriveListBox Drive 
      Height          =   315
      Left            =   0
      TabIndex        =   1
      Top             =   0
      Width           =   3135
   End
   Begin VB.DirListBox Dir 
      Height          =   2565
      Left            =   0
      TabIndex        =   0
      Top             =   480
      Width           =   3135
   End
End
Attribute VB_Name = "FormDevioFolderChoose"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Const MIN_HEIGHT = 4000
Const MIN_WIDTH = 3300
Const EDGE_WIDTH = 130


Private Sub Drive_Change()
    
    Me.Dir.Path = Me.Drive.Drive
    
End Sub

Private Sub Form_Load()

    DllLoadResStrings Me
    
    'dimensions
    Me.Width = MIN_WIDTH
    Me.Height = MIN_HEIGHT
    
    'init
    'Me.Drive.Drive = G_szPath
    Me.Dir.Path = G_szFolderChoose
    
    'pour la sortie
    G_szFolderChoose = ""
    
    'modalite de la fenetre
    SetWindowPosTOPMOST Me.hWnd
    
End Sub

Private Sub Form_Resize()
    
    'taille mini largeur
    If Me.Width < MIN_WIDTH Then
        'repassera dans "Resize" !
        Me.Width = MIN_WIDTH
    End If
    
    'taille mini hauteur
    If Me.Height < MIN_HEIGHT Then
        'repassera dans "Resize" !
        Me.Height = MIN_HEIGHT
    End If
    
    'ajustements
    Me.Dir.Width = Me.Width - EDGE_WIDTH
    Me.Drive.Width = Me.Dir.Width
    Me.Dir.Height = Me.Height - 1300

End Sub

Private Sub sbFolder_PanelClick(ByVal Panel As MSComctlLib.Panel)

    If Panel = "OK" Then
        G_szFolderChoose = Me.Dir.Path
        
        'quitte
        Unload Me
    End If
    
End Sub
