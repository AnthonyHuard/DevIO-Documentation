VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
Begin VB.Form FormDevioOPCBrowse 
   BorderStyle     =   5  'Sizable ToolWindow
   Caption         =   "FormDevioOPCBrowse"
   ClientHeight    =   5895
   ClientLeft      =   60
   ClientTop       =   330
   ClientWidth     =   6135
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   5895
   ScaleWidth      =   6135
   ShowInTaskbar   =   0   'False
   StartUpPosition =   1  'CenterOwner
   Begin MSComctlLib.TreeView tvOPC 
      Height          =   3735
      Left            =   0
      TabIndex        =   1
      Top             =   0
      Width           =   5895
      _ExtentX        =   10398
      _ExtentY        =   6588
      _Version        =   393217
      Indentation     =   529
      LabelEdit       =   1
      Sorted          =   -1  'True
      Style           =   7
      SingleSel       =   -1  'True
      ImageList       =   "ilOPC"
      Appearance      =   1
   End
   Begin MSComctlLib.ImageList ilOPC 
      Left            =   2040
      Top             =   5280
      _ExtentX        =   1005
      _ExtentY        =   1005
      BackColor       =   -2147483643
      ImageWidth      =   16
      ImageHeight     =   16
      MaskColor       =   12632256
      _Version        =   393216
      BeginProperty Images {2C247F25-8591-11D1-B16A-00C0F0283628} 
         NumListImages   =   6
         BeginProperty ListImage1 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "FormDevioOPCBrowse.frx":0000
            Key             =   ""
         EndProperty
         BeginProperty ListImage2 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "FormDevioOPCBrowse.frx":031A
            Key             =   ""
         EndProperty
         BeginProperty ListImage3 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "FormDevioOPCBrowse.frx":0634
            Key             =   ""
         EndProperty
         BeginProperty ListImage4 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "FormDevioOPCBrowse.frx":094E
            Key             =   ""
         EndProperty
         BeginProperty ListImage5 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "FormDevioOPCBrowse.frx":0C68
            Key             =   ""
         EndProperty
         BeginProperty ListImage6 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "FormDevioOPCBrowse.frx":0DC2
            Key             =   ""
         EndProperty
      EndProperty
   End
   Begin MSComctlLib.StatusBar StatusBar 
      Align           =   2  'Align Bottom
      Height          =   375
      Left            =   0
      TabIndex        =   0
      Top             =   5520
      Width           =   6135
      _ExtentX        =   10821
      _ExtentY        =   661
      _Version        =   393216
      BeginProperty Panels {8E3867A5-8586-11D1-B16A-00C0F0283628} 
         NumPanels       =   4
         BeginProperty Panel1 {8E3867AB-8586-11D1-B16A-00C0F0283628} 
            Alignment       =   1
            Bevel           =   2
            Text            =   ".Effacer."
            TextSave        =   ".Effacer."
            Object.Tag             =   "1235"
         EndProperty
         BeginProperty Panel2 {8E3867AB-8586-11D1-B16A-00C0F0283628} 
            AutoSize        =   1
            Bevel           =   0
            Object.Width           =   2593
         EndProperty
         BeginProperty Panel3 {8E3867AB-8586-11D1-B16A-00C0F0283628} 
            Alignment       =   1
            Bevel           =   2
            Text            =   ".Valider."
            TextSave        =   ".Valider."
            Object.Tag             =   "1232"
         EndProperty
         BeginProperty Panel4 {8E3867AB-8586-11D1-B16A-00C0F0283628} 
            Alignment       =   1
            Bevel           =   2
            Text            =   ".Annuler."
            TextSave        =   ".Annuler."
            Object.Tag             =   "1233"
         EndProperty
      EndProperty
   End
End
Attribute VB_Name = "FormDevioOPCBrowse"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit


Const MIN_HEIGHT = 6405
Const MIN_WIDTH = 6375

Const PANEL_CLEAR = 1
Const PANEL_LOAD = 2
Const PANEL_OK = 3
Const PANEL_QUIT = 4

Dim szRemote As String
Dim szServer As String


Dim bBrowse As Boolean


Private Sub Form_Activate()
    
    'chargement
    If Me.Visible = True Then
        LoadBrowser
    End If

End Sub

Private Sub Form_KeyDown(KeyCode As Integer, Shift As Integer)

    If KeyCode = vbKeyEscape Then
        CommandCancel
    ElseIf KeyCode = vbKeyReturn Then
        CommandOK
    End If

End Sub

Private Sub Form_Load()
Dim NodX As Node

    DllLoadResStrings Me
    
    Call ClearTree
   
    'chargement
    LoadBrowser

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
    Me.tvOPC.Width = Me.Width - 300
    Me.tvOPC.Height = Me.Height - 900

End Sub

Private Sub Form_Unload(Cancel As Integer)
    
    'ne pas quitter la fenêtre tant que l'arret general n'est pas demande
    If G_bEnd = False Then
        Cancel = True
        
        If bBrowse = False Then
            Me.Visible = False
        Else
            MsgBox DllLoadResString(1268), vbExclamation, DllLoadResString(1269)
        End If
    End If
    
End Sub

Private Sub StatusBar_PanelClick(ByVal Panel As MSComctlLib.Panel)
    
    If bBrowse = False Then
        If Panel.Index = PANEL_OK Then
            CommandOK
        ElseIf Panel.Index = PANEL_QUIT Then
            CommandCancel
        ElseIf Panel.Index = PANEL_CLEAR Then
            Call ClearTree
        End If
    Else
        MsgBox DllLoadResString(1268), vbExclamation, DllLoadResString(1269)
    End If
    
End Sub

Private Sub CommandCancel()

    'Unload Me
    'pour pouvoir reprendre les donnees deja charge (surtout si c'est long)
    Me.Visible = False
    
End Sub

Private Sub CommandOK()
Dim szSelectionIO As String
Dim szSelectionOK As String
Dim iSelectionTypeIO As Integer

    szSelectionIO = ""
    
    'si selection possible
    If Me.tvOPC.SelectedItem.Text <> "" Then
        Select Case Me.tvOPC.SelectedItem.Index
        Case 0
            MsgBox DllLoadResString(1265), vbExclamation, DllLoadResString(1271)
        Case 1
            MsgBox DllLoadResString(1280), vbExclamation, DllLoadResString(1271)
        Case Else
            'si donnee
            If G_sContextServer.iSelectionTypeIO <> TYPE_ALL Then
                'If G_sContextServer.iSelectionTypeIO = G_sTree(Me.tvOPC.SelectedItem.Index - 1).iIO Then
                If (G_sContextServer.iSelectionTypeIO = TYPE_E And G_sTree(Me.tvOPC.SelectedItem.Index - 1).iIO = TYPE_E) _
                Or (G_sContextServer.iSelectionTypeIO = TYPE_S And G_sTree(Me.tvOPC.SelectedItem.Index - 1).iIO = TYPE_S) _
                Or G_sTree(Me.tvOPC.SelectedItem.Index - 1).iIO = TYPE_ES Then
                    G_sContextServer.szPath = G_sTree(Me.tvOPC.SelectedItem.Index - 1).szPath
                    G_iIndexFormat = GetIndexDevioType(G_sTree(Me.tvOPC.SelectedItem.Index - 1).iType)
                    Me.Visible = False
                Else
                    If Me.tvOPC.SelectedItem.Image = IDX_ICO_GROUP Then
                        MsgBox DllLoadResString(1279), vbExclamation, DllLoadResString(1271)
                    Else
                        If G_sTree(Me.tvOPC.SelectedItem.Index - 1).iIO = TYPE_ES Then
                            szSelectionIO = DllLoadResString(92)
                        ElseIf G_sTree(Me.tvOPC.SelectedItem.Index - 1).iIO = TYPE_E Then
                            szSelectionIO = DllLoadResString(90)
                        ElseIf G_sTree(Me.tvOPC.SelectedItem.Index - 1).iIO = TYPE_S Then
                            szSelectionIO = DllLoadResString(91)
                        Else
                            'szSelectionIO = DllLoadResString(1273)
                            szSelectionIO = DllLoadResString(92)
                        End If
                
                        If G_sContextServer.iSelectionTypeIO = TYPE_ES Then
                            szSelectionOK = DllLoadResString(92)
                        ElseIf G_sContextServer.iSelectionTypeIO = TYPE_E Then
                            szSelectionOK = DllLoadResString(90)
                        ElseIf G_sContextServer.iSelectionTypeIO = TYPE_S Then
                            szSelectionOK = DllLoadResString(91)
                        End If
                        
                        'prend les acces inconnus en entree sortie "pur"
                        If G_sContextServer.iSelectionTypeIO = TYPE_ES And G_sTree(Me.tvOPC.SelectedItem.Index - 1).iIO = TYPE_ALL Then
                            G_sContextServer.szPath = G_sTree(Me.tvOPC.SelectedItem.Index - 1).szPath
                            G_iIndexFormat = GetIndexDevioType(G_sTree(Me.tvOPC.SelectedItem.Index - 1).iType)
                            Me.Visible = False
                        Else
                            MsgBox DllLoadResString(1270) & szSelectionIO & Chr(13) & DllLoadResString(1272) & szSelectionOK, vbExclamation, DllLoadResString(1271)
                        End If
                    End If
                End If
            Else
                'si selection d'une donnee, prend son dernier sous groupe !
                If G_sTree(Me.tvOPC.SelectedItem.Index - 1).iIO = TYPE_ES _
                Or G_sTree(Me.tvOPC.SelectedItem.Index - 1).iIO = TYPE_E _
                Or G_sTree(Me.tvOPC.SelectedItem.Index - 1).iIO = TYPE_S Then
                    G_sContextServer.szPath = Mid(G_sTree(Me.tvOPC.SelectedItem.Index - 1).szPath, 1, Len(G_sTree(Me.tvOPC.SelectedItem.Index - 1).szPath) - Len(G_sTree(Me.tvOPC.SelectedItem.Index - 1).szName) - Len(Me.tvOPC.PathSeparator))
                Else
                    G_sContextServer.szPath = G_sTree(Me.tvOPC.SelectedItem.Index - 1).szPath
                End If
                
                Me.Visible = False
                
            End If
        End Select
    Else
        MsgBox DllLoadResString(1265), vbExclamation, DllLoadResString(1271)
    End If
    
End Sub

Public Sub BrowseOPC(lIndex As Long)
Dim bRetour As Integer

    If bBrowse = False Then
        'browse en cours
        bBrowse = True
        
        Me.StatusBar.Panels(PANEL_LOAD).Text = DllLoadResString(1277)
        
        Me.MousePointer = vbHourglass
        
        'If szName = "" Then
            bRetour = BrowseServer(szRemote, szServer, Me.tvOPC.PathSeparator, G_sTree(lIndex))
            'bRetour = BrowseServer(Me.LabelRemote.Caption, Me.LabelServer, szPath, szName, lParam, Me.LabelCast)
        'Else
        '    bRetour = BrowseServer(szRemote, szServer, "", szName, lParam, Me.LabelCast)
            'bRetour = BrowseServer(Me.LabelRemote.Caption, Me.LabelServer, "", szName, lParam, Me.LabelCast)
        'End If
        
        Me.MousePointer = vbDefault
        
        If bRetour = True Then
            LoadList
            
            'memo du path browse
            'G_sContextServer.szBrowsePath = szPath
            G_sContextServer.szBrowsePath = G_sTree(lIndex).szPath
        Else
            Me.StatusBar.Panels(PANEL_LOAD).Text = ""
        End If
        
        'browse termine
        bBrowse = False
    Else
        MsgBox DllLoadResString(1268), vbExclamation, DllLoadResString(1269)
    End If
    
End Sub

Public Sub LoadBrowser()

    'init
    bBrowse = False
    
    GetRemoteAndServer sCommonWork.szAddressEqpt, szRemote, szServer
    
    If G_sContextServer.iSelectionTypeIO = TYPE_ALL Then
        Me.Caption = DllLoadResString(1262)
    Else
        Me.Caption = DllLoadResString(1261)
    End If
    
    Me.StatusBar.Panels(PANEL_LOAD).Text = ""
    
    'si changement de serveur
    If G_sContextServer.szRemote <> szRemote Or G_sContextServer.szServer <> szServer Then
        ClearTree
    End If
    
    'memo du path (adresse) pour retour
    'G_sContextServer.szPath = G_sContextServer.szAddress
    
    'Me.LabelPath.Caption = G_sContextServer.szAddress
    
    'modalite de la fenetre
    SetWindowPosTOPMOST Me.hWnd

End Sub

Private Sub LoadList()
Dim lIndex As Long
Dim NodX As Node
    
    Me.MousePointer = vbHourglass
    
    If G_sContextServer.lNbrGrpsItems > 0 Then
        ReDim Preserve G_sTree(G_sContextServer.lIndexTree + G_sContextServer.lNbrGrpsItems - 1)
        For lIndex = 1 To G_sContextServer.lNbrGrpsItems
            If G_sBrowseItem(lIndex).bItem = False Then
                Set NodX = Me.tvOPC.Nodes.Add(CH_KEY_TV & G_sBrowseItem(0).lParam, tvwChild, CH_KEY_TV & G_sBrowseItem(lIndex).lParam, G_sBrowseItem(lIndex).szName, IDX_ICO_GROUP, IDX_ICO_GROUP)
            Else
                If G_sBrowseItem(lIndex).iIO = TYPE_ES Then
                    Set NodX = Me.tvOPC.Nodes.Add(CH_KEY_TV & G_sBrowseItem(0).lParam, tvwChild, CH_KEY_TV & G_sBrowseItem(lIndex).lParam, G_sBrowseItem(lIndex).szName, IDX_ICO_IO, IDX_ICO_IO)
                ElseIf G_sBrowseItem(lIndex).iIO = TYPE_E Then
                    Set NodX = Me.tvOPC.Nodes.Add(CH_KEY_TV & G_sBrowseItem(0).lParam, tvwChild, CH_KEY_TV & G_sBrowseItem(lIndex).lParam, G_sBrowseItem(lIndex).szName, IDX_ICO_INPUT, IDX_ICO_INPUT)
                ElseIf G_sBrowseItem(lIndex).iIO = TYPE_S Then
                    Set NodX = Me.tvOPC.Nodes.Add(CH_KEY_TV & G_sBrowseItem(0).lParam, tvwChild, CH_KEY_TV & G_sBrowseItem(lIndex).lParam, G_sBrowseItem(lIndex).szName, IDX_ICO_OUTPUT, IDX_ICO_OUTPUT)
                Else
                    Set NodX = Me.tvOPC.Nodes.Add(CH_KEY_TV & G_sBrowseItem(0).lParam, tvwChild, CH_KEY_TV & G_sBrowseItem(lIndex).lParam, G_sBrowseItem(lIndex).szName, IDX_ICO_ITEM, IDX_ICO_ITEM)
                End If
            End If
            NodX.EnsureVisible
            G_sTree(G_sContextServer.lIndexTree) = G_sBrowseItem(lIndex)
            G_sContextServer.lIndexTree = G_sContextServer.lIndexTree + 1
        Next lIndex
    End If
    
    Me.StatusBar.Panels(PANEL_LOAD).Text = ""
    Me.MousePointer = vbDefault

End Sub

Private Sub tvOPC_DblClick()
    
    If Me.tvOPC.Nodes.COUNT > 0 Then
        'si group
        If Me.tvOPC.SelectedItem.Image = IDX_ICO_GROUP Or Me.tvOPC.SelectedItem.Image = IDX_ICO_EQPT Then
            'si jamais browse
            If Me.tvOPC.SelectedItem.Children = 0 Then
                Call BrowseOPC(Me.tvOPC.SelectedItem.Index - 1)
            End If
        Else
            CommandOK
        End If
    Else
        MsgBox DllLoadResString(1265), vbExclamation, DllLoadResString(1271)
    End If
    
    
End Sub

Public Sub ClearTree()
Dim NodX As Node

    G_sContextServer.lIndexTree = 0
    
    ReDim G_sTree(G_sContextServer.lIndexTree)
    G_sTree(G_sContextServer.lIndexTree).szName = ""
    G_sTree(G_sContextServer.lIndexTree).szPath = ""
    G_sTree(G_sContextServer.lIndexTree).lParam = 0
    G_sTree(G_sContextServer.lIndexTree).bItem = False
    G_sTree(G_sContextServer.lIndexTree).iType = 0
    G_sTree(G_sContextServer.lIndexTree).iIO = TYPE_ALL
    
    Me.tvOPC.PathSeparator = GetPathSeparator(sCommonWork.szParametersEqpt)
    Me.tvOPC.Nodes.Clear
    Set NodX = Me.tvOPC.Nodes.Add(, tvwFirst, CH_KEY_TV & G_sTree(G_sContextServer.lIndexTree).lParam, sCommonWork.szAddressEqpt, IDX_ICO_EQPT, IDX_ICO_EQPT)
    NodX.EnsureVisible
    
    G_sContextServer.lIndexTree = 1

End Sub
