VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
Begin VB.Form FormDevioDataHistory 
   BorderStyle     =   5  'Sizable ToolWindow
   Caption         =   "FormDevioDataHistory"
   ClientHeight    =   8070
   ClientLeft      =   60
   ClientTop       =   330
   ClientWidth     =   5895
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   8070
   ScaleWidth      =   5895
   ShowInTaskbar   =   0   'False
   StartUpPosition =   1  'CenterOwner
   Tag             =   "200"
   Begin VB.Frame FrameAddress 
      Caption         =   ".Adresses dans l'historique."
      Height          =   1335
      Left            =   0
      TabIndex        =   2
      Tag             =   "201"
      Top             =   6240
      Width           =   5895
      Begin VB.TextBox TextBlocAddress 
         Height          =   285
         Left            =   1080
         Locked          =   -1  'True
         TabIndex        =   4
         Text            =   "TextBlocAddress"
         Top             =   360
         Width           =   4575
      End
      Begin VB.TextBox TextDataAddress 
         Height          =   285
         Left            =   1080
         Locked          =   -1  'True
         TabIndex        =   3
         Text            =   "TextDataAddress"
         Top             =   840
         Width           =   4575
      End
      Begin VB.Label LabelBloc 
         Caption         =   "Bloc.:."
         Height          =   255
         Left            =   240
         TabIndex        =   6
         Tag             =   "202"
         Top             =   360
         Width           =   855
      End
      Begin VB.Label LabelData 
         Caption         =   "Donnée.:."
         Height          =   255
         Left            =   240
         TabIndex        =   5
         Tag             =   "203"
         Top             =   840
         Width           =   855
      End
   End
   Begin MSComctlLib.StatusBar sbDataHistory 
      Align           =   2  'Align Bottom
      Height          =   375
      Left            =   0
      TabIndex        =   1
      Top             =   7695
      Width           =   5895
      _ExtentX        =   10398
      _ExtentY        =   661
      _Version        =   393216
      BeginProperty Panels {8E3867A5-8586-11D1-B16A-00C0F0283628} 
         NumPanels       =   2
         BeginProperty Panel1 {8E3867AB-8586-11D1-B16A-00C0F0283628} 
            AutoSize        =   1
            Bevel           =   0
            Object.Width           =   7303
         EndProperty
         BeginProperty Panel2 {8E3867AB-8586-11D1-B16A-00C0F0283628} 
            Alignment       =   1
            Bevel           =   2
            Text            =   ".Fermer."
            TextSave        =   ".Fermer."
            Object.Tag             =   "3"
         EndProperty
      EndProperty
   End
   Begin MSComctlLib.ListView lvData 
      Height          =   5895
      Left            =   0
      TabIndex        =   0
      Top             =   120
      Width           =   5895
      _ExtentX        =   10398
      _ExtentY        =   10398
      View            =   3
      LabelEdit       =   1
      MultiSelect     =   -1  'True
      LabelWrap       =   -1  'True
      HideSelection   =   -1  'True
      Checkboxes      =   -1  'True
      FullRowSelect   =   -1  'True
      _Version        =   393217
      ForeColor       =   -2147483640
      BackColor       =   -2147483643
      BorderStyle     =   1
      Appearance      =   1
      NumItems        =   0
   End
End
Attribute VB_Name = "FormDevioDataHistory"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Const MIN_HEIGHT = 6000
Const MIN_WIDTH = 6000
Const EDGE_WIDTH = 120

Dim bWrite As Boolean


Private Sub Form_Load()

    DllLoadResStrings Me
    
    bWrite = True
    
    Me.lvData.ColumnHeaders.Add , , DllLoadResString(205), MIN_WIDTH / 3
    Me.lvData.ColumnHeaders.Add , , DllLoadResString(206), MIN_WIDTH / 3 - EDGE_WIDTH
    Me.lvData.ColumnHeaders.Add , , DllLoadResString(207), MIN_WIDTH / 3 - EDGE_WIDTH
    
    LoadDataEquipment
    
    If Me.lvData.ListItems.Count > 0 Then
        Me.lvData.ListItems.Item(1).Selected = True
        lvData_Click
    Else
        Me.FrameAddress.Enabled = False
        Me.LabelBloc.Enabled = False
        Me.LabelData.Enabled = False
        
        bWrite = False
        Me.TextBlocAddress.Text = ""
        Me.TextDataAddress.Text = ""
        bWrite = True
    End If
    
    If G_bAddressDataBlockHistoryModify = True Then
        Me.TextBlocAddress.Locked = False
        Me.TextDataAddress.Locked = False
    End If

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
    Me.lvData.Width = Me.Width - Me.lvData.Left - EDGE_WIDTH
    Me.FrameAddress.Width = Me.lvData.Width
    Me.TextBlocAddress.Width = Me.FrameAddress.Width - Me.LabelBloc.Width - Me.LabelBloc.Left - EDGE_WIDTH
    Me.TextDataAddress.Width = Me.FrameAddress.Width - Me.LabelData.Width - Me.LabelData.Left - EDGE_WIDTH
    Me.lvData.Height = Me.Height - Me.FrameAddress.Height - Me.sbDataHistory.Height - 800
    Me.FrameAddress.Top = Me.lvData.Height + 240
    
End Sub

Private Sub Form_Unload(Cancel As Integer)

    If G_bEnd = False Then
        Cancel = True
        Me.Visible = False
    End If
    
End Sub

Private Sub lvData_Click()

    'remet le surlignage de la ligne selectionnée, qui disparait lors d'un clic dans une checkbox
    Me.lvData.SelectedItem.Selected = True
    
    If Me.lvData.ListItems.Item(Me.lvData.SelectedItem.Index).Checked = True Then
        Me.FrameAddress.Enabled = True
        Me.LabelBloc.Enabled = True
        Me.LabelData.Enabled = True
        Me.TextBlocAddress.Text = Me.lvData.ListItems.Item(Me.lvData.SelectedItem.Index).ListSubItems(IDX_ADH_BLOC).Text
        Me.TextDataAddress.Text = Me.lvData.ListItems.Item(Me.lvData.SelectedItem.Index).ListSubItems(IDX_ADH_DATA).Text
    Else
        Me.FrameAddress.Enabled = False
        Me.LabelBloc.Enabled = False
        Me.LabelData.Enabled = False
        bWrite = False
        Me.TextBlocAddress.Text = ""
        Me.TextDataAddress.Text = ""
        bWrite = True
    End If

End Sub

Private Sub sbDataHistory_PanelClick(ByVal Panel As MSComctlLib.Panel)
    
    If Panel = DllLoadResString(3) Then
        Me.Visible = False
    End If
    
End Sub

Private Sub LoadDataEquipment()
Dim lIndex As Long
Dim itemEquipment As ListItem

    If G_lDataEquipment > 0 Then
        For lIndex = 1 To G_lDataEquipment
            Set itemEquipment = Me.lvData.ListItems.Add(, , G_sDataHistory(lIndex).szMnemo)
            
            itemEquipment.SubItems(IDX_ADH_BLOC) = G_sDataHistory(lIndex).szBlocAddress
            itemEquipment.SubItems(IDX_ADH_DATA) = G_sDataHistory(lIndex).szDataAddress
            
            itemEquipment.Checked = G_sDataHistory(lIndex).bHistory
        Next lIndex
    End If
    
End Sub

Private Sub TextBlocAddress_Change()
    If bWrite = True Then
        Me.lvData.ListItems.Item(Me.lvData.SelectedItem.Index).ListSubItems(IDX_ADH_BLOC).Text = Me.TextBlocAddress.Text
    End If
End Sub

Private Sub TextDataAddress_Change()
    If bWrite = True Then
        Me.lvData.ListItems.Item(Me.lvData.SelectedItem.Index).ListSubItems(IDX_ADH_DATA).Text = Me.TextDataAddress.Text
    End If
End Sub
