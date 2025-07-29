VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
Object = "{F9043C88-F6F2-101A-A3C9-08002B2F49FB}#1.2#0"; "comdlg32.ocx"
Object = "{3B7C8863-D78F-101B-B9B5-04021C009402}#1.2#0"; "Richtx32.ocx"
Begin VB.Form FormDevioSnmpMib 
   BorderStyle     =   5  'Sizable ToolWindow
   Caption         =   "FormDevioSnmpMib"
   ClientHeight    =   7950
   ClientLeft      =   60
   ClientTop       =   330
   ClientWidth     =   6495
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   7950
   ScaleWidth      =   6495
   ShowInTaskbar   =   0   'False
   StartUpPosition =   2  'CenterScreen
   Tag             =   "1100"
   Begin VB.PictureBox PictureSelect 
      BorderStyle     =   0  'None
      Height          =   495
      Left            =   0
      ScaleHeight     =   495
      ScaleWidth      =   6375
      TabIndex        =   4
      Top             =   6960
      Width           =   6375
      Begin VB.Label LabelDescription 
         AutoSize        =   -1  'True
         Caption         =   "LabelDescription"
         Height          =   195
         Left            =   960
         TabIndex        =   8
         ToolTipText     =   "1127"
         Top             =   240
         Width           =   1185
      End
      Begin VB.Label LabelData 
         AutoSize        =   -1  'True
         Caption         =   "LabelData"
         Height          =   195
         Left            =   960
         TabIndex        =   7
         Top             =   0
         Width           =   735
      End
      Begin VB.Label Label1 
         Caption         =   "Sélection.:."
         Height          =   255
         Left            =   0
         TabIndex        =   6
         Tag             =   "1102"
         Top             =   0
         Width           =   975
      End
      Begin VB.Label Label2 
         Caption         =   "Description.:."
         Height          =   255
         Left            =   0
         TabIndex        =   5
         Tag             =   "1106"
         Top             =   240
         Width           =   975
      End
   End
   Begin RichTextLib.RichTextBox rtbFile 
      Height          =   375
      Left            =   4320
      TabIndex        =   3
      Top             =   120
      Visible         =   0   'False
      Width           =   615
      _ExtentX        =   1085
      _ExtentY        =   661
      _Version        =   393217
      Enabled         =   -1  'True
      TextRTF         =   $"FormDevioSnmpMib.frx":0000
   End
   Begin MSComctlLib.ImageList ilTree 
      Left            =   5640
      Top             =   120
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
            Picture         =   "FormDevioSnmpMib.frx":0086
            Key             =   "folder"
         EndProperty
         BeginProperty ListImage2 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "FormDevioSnmpMib.frx":03A0
            Key             =   "read-only"
         EndProperty
         BeginProperty ListImage3 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "FormDevioSnmpMib.frx":06BA
            Key             =   "write-only"
         EndProperty
         BeginProperty ListImage4 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "FormDevioSnmpMib.frx":09D4
            Key             =   "read-write"
         EndProperty
         BeginProperty ListImage5 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "FormDevioSnmpMib.frx":0CEE
            Key             =   "not-accessible"
         EndProperty
         BeginProperty ListImage6 {2C247F27-8591-11D1-B16A-00C0F0283628} 
            Picture         =   "FormDevioSnmpMib.frx":1008
            Key             =   "unknow"
         EndProperty
      EndProperty
   End
   Begin MSComDlg.CommonDialog cdFile 
      Left            =   5040
      Top             =   120
      _ExtentX        =   847
      _ExtentY        =   847
      _Version        =   393216
   End
   Begin MSComctlLib.StatusBar sbCommand 
      Align           =   2  'Align Bottom
      Height          =   375
      Left            =   0
      TabIndex        =   2
      Top             =   7575
      Width           =   6495
      _ExtentX        =   11456
      _ExtentY        =   661
      _Version        =   393216
      BeginProperty Panels {8E3867A5-8586-11D1-B16A-00C0F0283628} 
         NumPanels       =   4
         BeginProperty Panel1 {8E3867AB-8586-11D1-B16A-00C0F0283628} 
            Alignment       =   1
            AutoSize        =   2
            Bevel           =   0
         EndProperty
         BeginProperty Panel2 {8E3867AB-8586-11D1-B16A-00C0F0283628} 
            Alignment       =   1
            AutoSize        =   1
            Bevel           =   0
            Object.Width           =   3228
         EndProperty
         BeginProperty Panel3 {8E3867AB-8586-11D1-B16A-00C0F0283628} 
            Alignment       =   1
            AutoSize        =   2
            Bevel           =   2
            Text            =   ".Valider."
            TextSave        =   ".Valider."
            Object.Tag             =   "2"
         EndProperty
         BeginProperty Panel4 {8E3867AB-8586-11D1-B16A-00C0F0283628} 
            Alignment       =   1
            AutoSize        =   2
            Bevel           =   2
            Text            =   ".Annuler."
            TextSave        =   ".Annuler."
            Object.Tag             =   "4"
         EndProperty
      EndProperty
   End
   Begin MSComctlLib.StatusBar sbFile 
      Align           =   1  'Align Top
      Height          =   255
      Left            =   0
      TabIndex        =   1
      Top             =   0
      Width           =   6495
      _ExtentX        =   11456
      _ExtentY        =   450
      _Version        =   393216
      BeginProperty Panels {8E3867A5-8586-11D1-B16A-00C0F0283628} 
         NumPanels       =   2
         BeginProperty Panel1 {8E3867AB-8586-11D1-B16A-00C0F0283628} 
            Alignment       =   1
            AutoSize        =   2
            Bevel           =   2
            Text            =   "Fichier..."
            TextSave        =   "Fichier..."
            Object.Tag             =   "1101"
            Object.ToolTipText     =   "1130"
         EndProperty
         BeginProperty Panel2 {8E3867AB-8586-11D1-B16A-00C0F0283628} 
            AutoSize        =   1
            Object.Width           =   8837
         EndProperty
      EndProperty
   End
   Begin MSComctlLib.TreeView tvMIB 
      Height          =   6375
      Left            =   0
      TabIndex        =   0
      Top             =   360
      Width           =   6375
      _ExtentX        =   11245
      _ExtentY        =   11245
      _Version        =   393217
      Indentation     =   529
      LabelEdit       =   1
      Sorted          =   -1  'True
      Style           =   7
      ImageList       =   "ilTree"
      Appearance      =   1
   End
End
Attribute VB_Name = "FormDevioSnmpMib"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Const PANEL_LOAD = 1
Const PANEL_FILE = 2

Const MIN_HEIGHT = 6400
Const MIN_WIDTH = 6400
Const EDGE_WIDTH = 97

Const CH_RTF_BRACE_0 = CH_BACKSLASH & CH_BRACE_ON
Const CH_RTF_BRACE_C = CH_BACKSLASH & CH_BRACE_OFF
Const CH_2SPACE = "  "

Dim bTreeOK As Boolean
Dim bRtf As Boolean
Dim iNodeNumber As Integer
Dim sTree() As OID_TREE
Dim szPreviousLine As String
Dim szType As String
Dim sDataFile As DATA_MIB_FILE


Private Sub Form_Activate()
    
    If Me.tvMIB.Nodes.Count > 0 Then
        'selection racine par defaut
        Me.tvMIB.Nodes.Item(1).Selected = True
    End If
        
    Me.LabelData.Caption = ""
    Me.LabelDescription.Caption = ""
    
    'modalite de la fenetre
    'SetWindowPosTOPMOST Me.hWnd
    
End Sub

Private Sub Form_KeyDown(KeyCode As Integer, Shift As Integer)

    If KeyCode = vbKeyEscape Then
        CommandClose
    ElseIf KeyCode = vbKeyReturn Then
        CommandValid
    End If

End Sub

Private Sub LabelDescription_DblClick()

    If G_sDataSelected.szDescription <> "" Then
        MsgBox sTree(Me.tvMIB.SelectedItem.Index - 1).szDescription, vbInformation, DllLoadResString(1108)
    Else
        MsgBox DllLoadResString(1128), vbInformation, DllLoadResString(1108)
    End If

End Sub

Private Sub sbCommand_PanelClick(ByVal Panel As MSComctlLib.Panel)
    
    'chargement fichier
    If Panel = DllLoadResString(1101) Then
        CommandLoad
    End If

    'validation
    If Panel = DllLoadResString(2) Then
        CommandValid
    End If
    
    'annuler
    If Panel = DllLoadResString(4) Then
        CommandClose
    End If
    
End Sub

Private Sub sbFile_PanelClick(ByVal Panel As MSComctlLib.Panel)
    
    If Panel = DllLoadResString(1101) Then
        CommandLoad
    End If
    
End Sub

Private Sub tvMIB_NodeClick(ByVal Node As MSComctlLib.Node)
Dim szDescription As String
Dim iIndex As Integer

    G_sDataSelected.szName = sTree(Me.tvMIB.SelectedItem.Index - 1).szName
    
    'pas d'OID pour la racine
    If Me.tvMIB.SelectedItem.Index <> 1 Then
        G_sDataSelected.szOID = CH_POINT & GetOID(sTree(Me.tvMIB.SelectedItem.Index - 1).szFatherName, sTree(Me.tvMIB.SelectedItem.Index - 1).szID)
    Else
        G_sDataSelected.szOID = DllLoadResString(1110)
    End If
    
    'IO
    G_sDataSelected.iIO = sTree(Me.tvMIB.SelectedItem.Index - 1).iAccess
    
    If G_sDataSelected.iIO <> NUM_ICO_FOLDER Then
        'traitement du type
        szType = GetType(sTree(Me.tvMIB.SelectedItem.Index - 1).szSyntax, G_sDataSelected.iType, G_sDataSelected.iParameters, G_sDataSelected.iNumberElement)
        
        'traitement de la description
        szDescription = sTree(Me.tvMIB.SelectedItem.Index - 1).szDescription
        
        If szDescription <> "" Then
            'enleve les double cotes de la description
            If Mid(szDescription, 1, 1) = CH_2COTES Then
                szDescription = CH_SPACE & Mid(szDescription, 2)
            End If
            
            If Mid(szDescription, Len(szDescription), 1) = CH_2COTES Then
                szDescription = Mid(szDescription, 1, Len(szDescription) - 1) & CH_SPACE
            End If
            
            For iIndex = 1 To Len(szDescription)
                If Mid(szDescription, iIndex, 1) = CH_2COTES Then
                    'selon la position
                    Select Case iIndex
                        Case 1
                            szDescription = CH_SPACE & Mid(szDescription, 2)
                        Case Len(sDataFile.szDescription)
                            szDescription = Mid(szDescription, 1, Len(szDescription) - 1) & CH_SPACE
                        Case Else
                            szDescription = Mid(szDescription, 1, iIndex - 1) & CH_SPACE & Mid(szDescription, iIndex + 1)
                    End Select
                End If
            Next iIndex
            
            szDescription = Trim(szDescription)
            
        End If
        
        If szDescription <> "" Then
            'ne prend que les DEVIO_LEN_OBJECT_DESCRIPTION caracteres
            G_sDataSelected.szDescription = Mid(szDescription, 1, DEVIO_LEN_OBJECT_DESCRIPTION)
        Else
            G_sDataSelected.szDescription = ""
        End If
        
    Else
        G_sDataSelected.szDescription = ""
        szType = ""
    End If
    
    'affichages
    If G_sDataSelected.iIO <> NUM_ICO_FOLDER Then
        Me.LabelData.Caption = DllLoadResString(1104) & G_sDataSelected.szOID & DllLoadResString(1105) & szType & DllLoadResString(1103) & G_sDataSelected.iNumberElement
    Else
        Me.LabelData.Caption = DllLoadResString(1104) & G_sDataSelected.szOID
    End If
    
    Me.LabelDescription.Caption = G_sDataSelected.szDescription
    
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
    
    'ajustements largeur
    Me.tvMIB.Width = Me.Width - EDGE_WIDTH
    Me.PictureSelect.Width = Me.tvMIB.Width
    
    'hauteur de l'arbre
    Me.tvMIB.Height = Me.Height - Me.sbFile.Height - Me.sbCommand.Height - Me.PictureSelect.Height - 700
    
    'position
    Me.PictureSelect.Top = Me.tvMIB.Top + Me.tvMIB.Height + 100
    
End Sub

Private Sub Form_Load()
    
    DllLoadResStrings Me
    
    'init
    szType = ""
    Me.LabelData.Caption = ""
    Me.LabelDescription.Caption = ""
    
    Me.sbFile.Panels(PANEL_FILE).Text = ""
    
    'modalite de la fenetre
    'SetWindowPosTOPMOST Me.hWnd
    
    'ne pas appeler ici car pb de modalite
    'CommandLoad
    
End Sub

Private Sub Form_Unload(Cancel As Integer)
    
    'ne pas quitter la fenêtre tant que l'arret general n'est pas demande
    If G_bEnd = False Then
        Cancel = True
        'pour pouvoir reprendre un fichier deja charge (surtout si c'est long)
        Me.Visible = False
    End If
    
End Sub

Private Sub CommandClose()

    'quitte
    'Unload Me
    'pour pouvoir reprendre un fichier deja charge (surtout si c'est long)
    Me.Visible = False
    
End Sub

Private Sub CommandValid()
Dim szWaitAccess As String

    If G_sDataSelected.szName <> "" Then
        If G_sDataSelected.szOID <> "" And G_sDataSelected.szOID <> DllLoadResString(1110) Then
            If szType <> "" And szType <> DllLoadResString(1110) And szType <> DllLoadResString(1109) Then
                If G_sDataSelected.iWaitIO = TYPE_E Then
                    szWaitAccess = DllLoadResString(1115)
                ElseIf G_sDataSelected.iWaitIO = TYPE_S Then
                    szWaitAccess = DllLoadResString(1116)
                Else
                    szWaitAccess = DllLoadResString(1117)
                End If
            
                If G_sDataSelected.iIO = TYPE_E Or G_sDataSelected.iIO = TYPE_S Or G_sDataSelected.iIO = TYPE_ES Then
                    If G_sDataSelected.iIO = G_sDataSelected.iWaitIO Then
                        G_sDataSelected.bValid = True
                        
                        'quitte
                        'Unload Me
                        'pour pouvoir reprendre un fichier deja charge (surtout si c'est long)
                        Me.Visible = False
                    Else
                        MsgBox DllLoadResString(1114) & Chr(13) & DllLoadResString(1118) & szWaitAccess, vbExclamation, DllLoadResString(1111)
                    End If
                Else
                    MsgBox DllLoadResString(1114) & Chr(13) & DllLoadResString(1118) & szWaitAccess, vbExclamation, DllLoadResString(1111)
                End If
            Else
                MsgBox DllLoadResString(1119) & Chr(13) & sTree(Me.tvMIB.SelectedItem.Index).szSyntax, vbExclamation, DllLoadResString(1111)
            End If
        Else
            MsgBox DllLoadResString(1113), vbExclamation, DllLoadResString(1111)
        End If
    Else
        MsgBox DllLoadResString(1112), vbExclamation, DllLoadResString(1111)
    End If
    
End Sub

Private Sub DelFileMib()
Dim fso As Object
    
    Set fso = CreateObject("Scripting.FileSystemObject")
    
    On Error GoTo ErrorDelFileMib
    fso.DeleteFile (App.Path & CH_FILE_MIB)
    fso.Execute
    On Error GoTo 0
    GoTo EndDelFileMib

ErrorDelFileMib:


EndDelFileMib:


End Sub

Private Function CheckFileWriting(szFile As String) As Boolean
Dim szLine As String
Dim lIndex As Long

    'init
    CheckFileWriting = True

    'ouverture du fichier avec un RTB
    Me.rtbFile.LoadFile szFile, rtfText
    
    'ouverture du fichier pour lecture
    On Error GoTo ErrorOpenCheck
    Open szFile For Input Shared As #1
    On Error GoTo 0
    
    'lecture 1ere ligne
    On Error GoTo CloseCheck
    Line Input #1, szLine
    On Error GoTo 0
    
    'si la ligne lue est equivalente au texte (en termes de longueur),
    'c'est qu'il n'y a pas de CR
    If Len(szLine) = Len(Me.rtbFile.Text) And Len(szLine) > 0 Then
        'enregistrement du fichier en fichier temporaire RTF
        Me.rtbFile.SaveFile App.Path & CH_FILE_MIB, rtfRTF
        'analyse en mode RTF
        bRtf = True
    Else
        'enregistrement du fichier en fichier temporaire TEXTE
        Me.rtbFile.SaveFile App.Path & CH_FILE_MIB, rtfText
        'analyse en mode Texte
        bRtf = False
    End If
    

CloseCheck:
    'fermeture fichier
    Close #1
            
    GoTo EndCheck
    
ErrorOpenCheck:
    MsgBox DllLoadResString(1122) & szFile, vbCritical, "Error"

EndCheck:


End Function

Private Sub CommandLoad()
Dim szLine As String
Dim iIndex As Integer
Dim nodX As Node
Dim szIcon As String
Dim bRecord As Boolean
Dim bRetour As Boolean
Dim szFile As String
Dim bContinu As Boolean
Dim szFather As String

    'init
    bRecord = False
    szLine = ""
    
    'selection fichier
    Me.cdFile.Flags = cdlOFNFileMustExist & cdlOFNHideReadOnly
    Me.cdFile.DialogTitle = DllLoadResString(1107)
    Me.cdFile.InitDir = ""
    Me.cdFile.FileName = ""
    Me.cdFile.Filter = CH_FILE_FILTER
    Me.cdFile.ShowOpen
    
    If Me.cdFile.FileName <> "" Then
        'si fichier different
        If Me.cdFile.FileName <> Me.sbFile.Panels(PANEL_FILE).Text Then
            'Me.sbFile.Panels(PANEL_FILE).Text = Me.cdFile.FileName
            
            'init
            'bTreeOK = False
            'iNodeNumber = 0
            'Me.tvMIB.Nodes.Clear
            'ReDim sTree(iNodeNumber)
            
            'verification de la facon dont est ecrit le fichier:
            bContinu = CheckFileWriting(Me.cdFile.FileName)
            
            If bContinu = True Then
                Me.sbFile.Panels(PANEL_FILE).Text = Me.cdFile.FileName
                
                'init
                bTreeOK = False
                iNodeNumber = 0
                Me.tvMIB.Nodes.Clear
                ReDim sTree(iNodeNumber)
                
                'ouverture du fichier
                On Error GoTo ErrorOpenFile
                Open App.Path & CH_FILE_MIB For Input Shared As #1
                On Error GoTo 0
                
                'boucle infinie pour lire toutes les lignes (sortie a la fin du fichier)
                While Me.cdFile.FileName <> ""
                    On Error GoTo CloseFile
                    Line Input #1, szLine
                    On Error GoTo 0
                
                    'analyse de la ligne
                    'si pas vide
                    If Len(szLine) > 0 Then
                        szLine = CleanLine(szLine, bRtf, True)
                        
                        'si c'est pas une chaine de commentaires
                        If Mid(szLine, 1, Len(CH_BEGIN_COMMENT)) <> CH_BEGIN_COMMENT Then
                            bRetour = LineAnalysis(szLine)
                            
                            'si necessite d'analyser avec la ligne precedente
                            If bRetour = True Then
                                If szPreviousLine <> "" Then
                                    LineAnalysis CleanLine(szPreviousLine & CH_SPACE & szLine, False)
                                End If
                            Else
                                'memo de la ligne pour une eventuelle reprise
                                szPreviousLine = szLine
                            End If
                            
                            
                            bRecord = False
                            
                            Select Case sDataFile.iBloc
                                Case IDX_MODULE_IDENTITY
                                    'obligatoire: nom, pere, ID
                                    If sDataFile.szName <> "" And sDataFile.szFatherName <> "" And sDataFile.szID <> "" Then
                                        bRecord = True
                                    End If
                                Case IDX_OBJECT_IDENTITY
                                    'obligatoire: nom, pere, ID
                                    If sDataFile.szName <> "" And sDataFile.szFatherName <> "" And sDataFile.szID <> "" Then
                                        bRecord = True
                                    End If
                                Case IDX_OBJECT_IDENTIFIER
                                    'obligatoire: nom, pere, ID
                                    If sDataFile.szName <> "" And sDataFile.szFatherName <> "" And sDataFile.szID <> "" Then
                                        bRecord = True
                                    End If
                                Case IDX_OBJECT_TYPE
                                    'obligatoire: nom, pere, ID, synthaxe, acces
                                    If sDataFile.szName <> "" And sDataFile.szFatherName <> "" And sDataFile.szID <> "" And sDataFile.szSyntax <> "" And sDataFile.szAccess <> "" Then
                                        bRecord = True
                                    End If
                            End Select
                            
                            If bRecord = True Then
                                '1 noeud en plus
                                iNodeNumber = iNodeNumber + 1
                                ReDim Preserve sTree(iNodeNumber)
                                
                                sTree(iNodeNumber).szSyntax = sDataFile.szSyntax
                                sTree(iNodeNumber).iAccess = CInt(GetAccess(sDataFile.szAccess))
                                sTree(iNodeNumber).szName = sDataFile.szName
                                sTree(iNodeNumber).szID = sDataFile.szID
                                sTree(iNodeNumber).szFatherName = sDataFile.szFatherName
                                sTree(iNodeNumber).szDescription = sDataFile.szDescription
                                
                                'recuperation de la racine
                                If iNodeNumber = 1 Then
                                    sTree(iNodeNumber).szFatherIndex = "0"
                                    
                                    sTree(0).szFatherIndex = ""
                                    sTree(0).szFatherName = ""
                                    sTree(0).szFatherID = ""
                                    sTree(0).szName = sTree(iNodeNumber).szFatherName
                                    sTree(0).szID = ""
                                    sTree(0).szSyntax = ""
                                    sTree(0).iAccess = NUM_ICO_FOLDER
                                    sTree(0).szDescription = ""
                                Else
                                    'sTree(iNodeNumber).szFatherID = GetFatherID(sTree(iNodeNumber).szFatherName, sTree(iNodeNumber).szFatherIndex)
                                    szFather = sTree(iNodeNumber).szFatherName
                                    sTree(iNodeNumber).szFatherID = GetFatherID(sTree(iNodeNumber).szFatherName, sTree(iNodeNumber).szFatherIndex)
                                    
                                    'si le nom du pere a changer: devenu la racine
                                    If szFather <> sTree(iNodeNumber).szFatherName Then
                                        sTree(iNodeNumber).iAccess = NUM_ICO_UNKNOW
                                    End If
                                End If
                                
                                're init
                                sDataFile.iBloc = 0
                                sDataFile.szName = ""
                                sDataFile.szFatherName = ""
                                sDataFile.szID = ""
                                sDataFile.szSyntax = ""
                                sDataFile.szAccess = ""
                                sDataFile.szDescription = ""
                                sDataFile.szDefval = ""
                                sDataFile.szIndex = ""
                                sDataFile.szStatus = ""
                                
                            End If
                            
                        End If
                    End If
                    
                Wend
            Else
                Me.cdFile.FileName = ""
                GoTo EndLoadMib
            End If
            
        Else
            Me.cdFile.FileName = ""
            GoTo EndLoadMib
        End If
    Else
        GoTo EndLoadMib
    End If
    
    
CloseFile:
    'fermeture fichier
    Close #1
    
    'suppression du fichier
    
    'il n'y avait peut etre pas de données mais seulement un arbre
    'donc la détection de la fin de l'arbre n'a pas ete faite
    bTreeOK = True
            
    GoTo EndLoadMib
    
ErrorOpenFile:
    MsgBox DllLoadResString(1122) & Me.cdFile.FileName, vbCritical, "Error"

EndLoadMib:

    If Me.cdFile.FileName <> "" Then
        'construction de l'arbre
        If bTreeOK = True Then
            'racine
            If sTree(0).szName <> "" Then
                'Set nodX = Me.tvMIB.Nodes.Add(, tvwFirst, sTree(0).szName & "0", sTree(0).szName, ICO_FOLDER, ICO_FOLDER)
                Set nodX = Me.tvMIB.Nodes.Add(, , sTree(0).szName & "0", sTree(0).szName, ICO_FOLDER, ICO_FOLDER)
                
                If iNodeNumber > 0 Then
                    For iIndex = 1 To iNodeNumber
                        'icone selon le type d'acces
                        Select Case sTree(iIndex).iAccess
                        Case NUM_ICO_FOLDER
                            szIcon = ICO_FOLDER
                        Case TYPE_E
                            szIcon = ICO_READ
                        Case TYPE_S
                            szIcon = ICO_WRITE
                        Case TYPE_ES
                            szIcon = ICO_READ_WRITE
                        Case NUM_ICO_NOTACCESSIBLE
                            szIcon = ICO_NOT_ACCESSIBLE
                        Case NUM_ICO_UNKNOW
                            szIcon = ICO_UNKNOW
                        End Select
                        
                        'construction arbre
                        'Set nodX = Me.tvMIB.Nodes.Add(sTree(iIndex).szFatherName, tvwChild, sTree(iIndex).szName, sTree(iIndex).szName & " (" & sTree(iIndex).szID & ")", szIcon, szIcon)
                        'cle: non du noeud concatene avec son indice de structure
                        Set nodX = Me.tvMIB.Nodes.Add(sTree(iIndex).szFatherName & sTree(iIndex).szFatherIndex, tvwChild, sTree(iIndex).szName & CStr(iIndex), sTree(iIndex).szName & " (" & sTree(iIndex).szID & ")", szIcon, szIcon)
                        nodX.EnsureVisible
                        
                    Next iIndex
                End If
                
                'selection racine par defaut
                Me.tvMIB.Nodes.Item(1).Selected = True
            Else
                If iNodeNumber > 0 Then
                    MsgBox DllLoadResString(1120), vbCritical, "Error"
                Else
                    MsgBox DllLoadResString(1121), vbInformation, ""
                End If
            End If
            
            'init selection
            Me.LabelData.Caption = ""
            Me.LabelDescription.Caption = ""
            G_sDataSelected.iNumberElement = 0
            G_sDataSelected.szName = ""
            G_sDataSelected.szOID = ""
            G_sDataSelected.szDescription = ""
            G_sDataSelected.iIO = NUM_ICO_FOLDER
            G_sDataSelected.iType = COMBO_NO_SELECTION
            G_sDataSelected.iParameters = COMBO_NO_SELECTION
            szType = ""
            
        End If
    End If
    
    'suppression de l'eventuel fichier temporaire
    DelFileMib
    
End Sub

Private Function LineAnalysis(szLine As String) As Boolean
Dim iIndex As Integer
Dim szTmp As String
Dim bObjectIdentifier As Boolean
Dim sMemset As DATA_MIB_FILE

Dim bTemp As Boolean

    'init
    LineAnalysis = False
    
    If Right(szLine, Len(CH_MODULE_IDENTITY)) = CH_MODULE_IDENTITY Then
        If szLine = CH_MODULE_IDENTITY Then
            'il y a eu un saut de ligne: reprendre l'analyse avec ligne precedente
            LineAnalysis = True
        Else
            '"memset" structure
            sDataFile = sMemset
            
            sDataFile.iBloc = IDX_MODULE_IDENTITY
            sDataFile.szName = Mid(szLine, 1, Len(szLine) - Len(CH_MODULE_IDENTITY) - 1)
        End If
        
    ElseIf Right(szLine, Len(CH_OBJECT_IDENTITY)) = CH_OBJECT_IDENTITY Then
        If szLine = CH_OBJECT_IDENTITY Then
            'il y a eu un saut de ligne: reprendre l'analyse avec ligne precedente
            LineAnalysis = True
        Else
            '"memset" structure
            sDataFile = sMemset
            
            sDataFile.iBloc = IDX_OBJECT_IDENTITY
            sDataFile.szName = Mid(szLine, 1, Len(szLine) - Len(CH_OBJECT_IDENTITY) - 1)
        End If
        
    ElseIf Right(szLine, Len(CH_OBJECT_TYPE)) = CH_OBJECT_TYPE Then
        If szLine = CH_OBJECT_TYPE Then
            'il y a eu un saut de ligne: reprendre l'analyse avec ligne precedente
            LineAnalysis = True
        Else
            '"memset" structure
            sDataFile = sMemset
            
            'ne peut pas avoir ce texte tant qu'il n'y a pas d'arbre
            If iNodeNumber > 0 Then
                sDataFile.iBloc = IDX_OBJECT_TYPE
                sDataFile.szName = Mid(szLine, 1, Len(szLine) - Len(CH_OBJECT_TYPE) - 1)
            End If
        End If
        
    ElseIf Right(szLine, Len(CH_TRAP_TYPE)) = CH_TRAP_TYPE Then
        sDataFile.bDescription = False
        sDataFile.bSyntax = False
        sDataFile.bIndex = False
        
        'pas de traitement
        
    ElseIf Right(szLine, Len(CH_TEXTUAL_CONVENTION)) = CH_TEXTUAL_CONVENTION Then
        sDataFile.bDescription = False
        sDataFile.bSyntax = False
        sDataFile.bIndex = False
        
        'pas de traitement
    
    ElseIf Mid(szLine, 1, Len(CH_SYNTAX)) = CH_SYNTAX Then
        sDataFile.szSyntax = Mid(szLine, Len(CH_SYNTAX) + 2)
        
        'plusieurs lignes possible
        sDataFile.bSyntax = True
        sDataFile.bDescription = False
        sDataFile.bIndex = False
        
    ElseIf Mid(szLine, 1, Len(CH_ACCESS)) = CH_ACCESS Then
        sDataFile.szAccess = Mid(szLine, Len(CH_ACCESS) + 2)
        
        sDataFile.bDescription = False
        sDataFile.bSyntax = False
        sDataFile.bIndex = False
        
    ElseIf Mid(szLine, 1, Len(CH_MAX_ACCESS)) = CH_MAX_ACCESS Then
        sDataFile.szAccess = Mid(szLine, Len(CH_MAX_ACCESS) + 2)
        
        sDataFile.bDescription = False
        sDataFile.bSyntax = False
        sDataFile.bIndex = False
        
    ElseIf Mid(szLine, 1, Len(CH_STATUS)) = CH_STATUS Then
        sDataFile.szStatus = Mid(szLine, Len(CH_STATUS) + 2)
        
        sDataFile.bDescription = False
        sDataFile.bSyntax = False
        sDataFile.bIndex = False
        
    ElseIf Mid(szLine, 1, Len(CH_DESCRIPTION)) = CH_DESCRIPTION Then
        sDataFile.szDescription = Mid(szLine, Len(CH_DESCRIPTION) + 1)
        
        'plusieurs lignes possibles
        sDataFile.bDescription = True
        sDataFile.bIndex = False
        sDataFile.bSyntax = False
        
    ElseIf Mid(szLine, 1, Len(CH_INDEX)) = CH_INDEX Then
        sDataFile.szIndex = Mid(szLine, Len(CH_INDEX) + 2)
        
        'plusieurs lignes possibles
        sDataFile.bIndex = True
        sDataFile.bDescription = False
        sDataFile.bSyntax = False
    
    ElseIf Mid(szLine, 1, Len(CH_DEFVAL)) = CH_DEFVAL Then
        sDataFile.szDefval = Mid(szLine, Len(CH_DEFVAL) + 2)
        
        sDataFile.bDescription = False
        sDataFile.bSyntax = False
        sDataFile.bIndex = False
        
    ElseIf Mid(szLine, 1, Len(CH_END_BLOC)) = CH_END_BLOC Then
        sDataFile.bDescription = False
        sDataFile.bSyntax = False
        sDataFile.bIndex = False
        
        'si on a une variable en cours
        If sDataFile.szName <> "" Then
            GetFatherNameAndID Mid(szLine, Len(CH_END_BLOC) + 1), sDataFile.szFatherName, sDataFile.szID
        Else
            '"memset" structure
            sDataFile = sMemset
        End If
        
    Else
        If sDataFile.bDescription = True Then
            sDataFile.szDescription = sDataFile.szDescription & CH_SPACE & szLine
        ElseIf sDataFile.bSyntax = True Then
            sDataFile.szSyntax = sDataFile.szSyntax & CH_SPACE & szLine
        ElseIf sDataFile.bIndex = True Then
            sDataFile.szIndex = sDataFile.szIndex & CH_SPACE & szLine
        Else
            'recupere peut etre l'acces sur la ligne suivante
            If Mid(szLine, 1, Len(CH_ACCESS_READ)) = CH_ACCESS_READ Then
                sDataFile.szAccess = Mid(szLine, 1, Len(CH_ACCESS_READ))
            ElseIf Mid(szLine, 1, Len(CH_ACCESS_WRITE)) = CH_ACCESS_WRITE Then
                sDataFile.szAccess = Mid(szLine, 1, Len(CH_ACCESS_WRITE))
            ElseIf Mid(szLine, 1, Len(CH_ACCESS_READ_WRITE)) = CH_ACCESS_READ_WRITE Then
                sDataFile.szAccess = Mid(szLine, 1, Len(CH_ACCESS_READ_WRITE))
            ElseIf Mid(szLine, 1, Len(CH_ACCESS_NOT_ACCESSIBLE)) = CH_ACCESS_NOT_ACCESSIBLE Then
                sDataFile.szAccess = Mid(szLine, 1, Len(CH_ACCESS_NOT_ACCESSIBLE))
            ElseIf Mid(szLine, 1, Len(CH_ACCESS_READ_CREATE)) = CH_ACCESS_READ_CREATE Then
                sDataFile.szAccess = Mid(szLine, 1, Len(CH_ACCESS_READ_CREATE))
            ElseIf Mid(szLine, 1, Len(CH_ACCESS_ACCESSIBLE_FOR_NOTIFY)) = CH_ACCESS_ACCESSIBLE_FOR_NOTIFY Then
                sDataFile.szAccess = Mid(szLine, 1, Len(CH_ACCESS_ACCESSIBLE_FOR_NOTIFY))
            Else
                'init
                bObjectIdentifier = False
                
                For iIndex = 1 To Len(szLine) - Len(CH_OBJECT_IDENTIFIER)
                    If Mid(szLine, iIndex, Len(CH_OBJECT_IDENTIFIER)) = CH_OBJECT_IDENTIFIER Then
                        If iIndex = 1 Then
                            'il y a eu un saut de ligne: reprendre l'analyse avec ligne precedente
                            LineAnalysis = True
                        Else
                            sDataFile.iBloc = IDX_OBJECT_IDENTIFIER
                            
                            bObjectIdentifier = True
                            
                            sDataFile.bDescription = False
                            sDataFile.bSyntax = False
                            sDataFile.bIndex = False
                            
                            sDataFile.szName = Mid(szLine, 1, iIndex - 2)
                            
                            GetFatherNameAndID Mid(szLine, Len(sDataFile.szName) + Len(CH_OBJECT_IDENTIFIER) + 2), sDataFile.szFatherName, sDataFile.szID
                        End If
                        
                        'sortie du for
                        Exit For
                    End If
                    
                    'tout sur la meme ligne
                    If Mid(szLine, iIndex, Len(CH_OBJECT_TYPE)) = CH_OBJECT_TYPE Then
                        If Mid(szLine, iIndex, Len(CH_OBJECT_TYPE_FROM)) <> CH_OBJECT_TYPE_FROM Then
                            '"memset" structure
                            sDataFile = sMemset
                            
                            sDataFile.iBloc = IDX_OBJECT_TYPE
                            sDataFile.szName = Mid(szLine, 1, iIndex - 2)
                            
                            GetObjetTypeSameLine Mid(szLine, Len(sDataFile.szName) + Len(CH_OBJECT_TYPE) + Len(CH_SYNTAX) + 3), sDataFile.szFatherName, sDataFile.szID
                            
                            'sortie du for
                            Exit For
                        End If
                    End If
                    
                Next iIndex
                
                If bObjectIdentifier = False Then
                    'chaine non trouve: c'est alors une ligne non reconnue
                    
                    '"memset" structure
                    'sDataFile = sMemset
                    
                End If
                
            End If
        End If

    End If
    
End Function

Private Sub GetObjetTypeSameLine(szEndLine As String, szFatherName As String, szOID As String)
Dim iIndex As Integer

    If szEndLine <> "" Then
        szEndLine = Trim(szEndLine)
        
        'recherche de Access
        For iIndex = 1 To Len(szEndLine) - Len(CH_ACCESS)
            If Mid(szEndLine, iIndex, Len(CH_ACCESS)) = CH_ACCESS Then
                sDataFile.szSyntax = Trim(Mid(szEndLine, 1, iIndex - 1))
                szEndLine = Mid(szEndLine, iIndex + Len(CH_ACCESS))
                Exit For
            End If
        Next iIndex
    End If
    
    If szEndLine <> "" And sDataFile.szSyntax <> "" Then
        szEndLine = Trim(szEndLine)
        
        'recherche de Status
        For iIndex = 1 To Len(szEndLine) - Len(CH_STATUS)
            If Mid(szEndLine, iIndex, Len(CH_STATUS)) = CH_STATUS Then
                sDataFile.szAccess = Trim(Mid(szEndLine, 1, iIndex - 1))
                szEndLine = Mid(szEndLine, iIndex + Len(CH_STATUS))
                Exit For
            End If
        Next iIndex
    End If
        
    If szEndLine <> "" And sDataFile.szAccess <> "" Then
        szEndLine = Trim(szEndLine)
        
        'recherche de Description
        For iIndex = 1 To Len(szEndLine) - Len(CH_DESCRIPTION)
            If Mid(szEndLine, iIndex, Len(CH_DESCRIPTION)) = CH_DESCRIPTION Then
                sDataFile.szStatus = Trim(Mid(szEndLine, 1, iIndex - 1))
                szEndLine = Mid(szEndLine, iIndex + Len(CH_DESCRIPTION))
                Exit For
            End If
        Next iIndex
    End If
        
    If szEndLine <> "" And sDataFile.szStatus <> "" Then
        szEndLine = Trim(szEndLine)
    
        'recherche de Description
        For iIndex = 1 To Len(szEndLine) - Len(CH_END_BLOC)
            If Mid(szEndLine, iIndex, Len(CH_END_BLOC)) = CH_END_BLOC Then
                sDataFile.szDescription = Trim(Mid(szEndLine, 1, iIndex - 1))
                
                GetFatherNameAndID Mid(szEndLine, iIndex + Len(CH_END_BLOC)), sDataFile.szFatherName, sDataFile.szID
                
                Exit For
            End If
        Next iIndex
    End If
    
End Sub

Private Sub GetFatherNameAndID(szText As String, szFatherName As String, szOID As String)
Dim iIndex As Integer
Dim iIndex2 As Integer
Dim iMemoSpace As Integer

    
    szText = Trim(szText)
    'enleve les { }
    szText = Mid(szText, 2, Len(szText) - 2)
    szText = Trim(szText)
    
    For iIndex = Len(szText) To 1 Step -1
        'recherche du dernier espace
        If Mid(szText, iIndex, 1) = CH_SPACE Then
            szFatherName = Mid(szText, 1, iIndex - 1)
            szOID = Mid(szText, iIndex + 1)
            
            'sortie du for
            Exit For
        End If
    Next iIndex
    
    'lorque l'on construit le 1er noeud, il peut avoir une arborescence comme pere !
    'texte: {'nom racine' ... 'noeud i' ('indice noeud i') ... indice noeud}
    If iNodeNumber = 0 Then
        'rajout d'un espace pour le traiter et prendre en compte ce qu'il y a avant
        szText = szFatherName & CH_SPACE
        
        For iIndex = 1 To Len(szText)
            'recherche du 1er espace. s'il n'y en a pas,
            'szFatherName est correct et ce n'est pas une arborescence
            If Mid(szText, iIndex, 1) = CH_SPACE Then
                's'il n'y a pas de racine, la voila
                If sTree(0).szName = "" Then
                    sTree(0).szFatherIndex = ""
                    sTree(0).szFatherName = ""
                    sTree(0).szFatherID = ""
                    sTree(0).szName = Mid(szText, 1, iIndex - 1)
                    sTree(0).szID = ""
                    sTree(0).szSyntax = ""
                    sTree(0).iAccess = NUM_ICO_FOLDER
                    sTree(0).szDescription = ""
                    
                    'nouveau szFatherName
                    szFatherName = sTree(0).szName
                    
                    'memo du dernier espace trouve
                    iMemoSpace = iIndex
                Else
                    '1 noeud en plus
                    iNodeNumber = iNodeNumber + 1
                    ReDim Preserve sTree(iNodeNumber)
                    
                    sTree(iNodeNumber).szSyntax = ""
                    sTree(iNodeNumber).iAccess = NUM_ICO_FOLDER
                    
                    'on a recuperere l'espace separant le non et l'indice,
                    'ou l'espace se trouvant apres la concatenation du nom et de l'indice
                    If Mid(szText, iIndex + 1, 1) = CH_OPEN Then
                        sTree(iNodeNumber).szName = Mid(szText, iMemoSpace + 1, iIndex - iMemoSpace - 1)
                        
                        'memo de la parenthese ouvrante
                        iMemoSpace = iIndex + 1
                    Else
                        For iIndex2 = iMemoSpace To iIndex
                            If Mid(szText, iIndex2, 1) = CH_OPEN Then
                                sTree(iNodeNumber).szName = Mid(szText, iMemoSpace + 1, iIndex2 - iMemoSpace - 1)
                                
                                'memo de la parenthese ouvrante
                                iMemoSpace = iIndex2
                                
                                'sortie de ce for
                                Exit For
                            End If
                        Next iIndex2
                    End If
                    
                    For iIndex2 = iMemoSpace To Len(szText)
                        If Mid(szText, iIndex2, 1) = CH_CLOSE Then
                            sTree(iNodeNumber).szID = Mid(szText, iMemoSpace + 1, iIndex2 - iMemoSpace - 1)
                            
                            'memo espace apres parenthese fermante
                            iMemoSpace = iIndex2 + 1
                            
                            'decalage de l'espace (apres la parenthese)
                            'ne modifie rien lorsqu'on est passe dans le else precedent
                            iIndex = iMemoSpace
                            
                            'sortie de ce for
                            Exit For
                        End If
                    Next iIndex2
                        
                    sTree(iNodeNumber).szFatherName = sTree(iNodeNumber - 1).szName
                    sTree(iNodeNumber).szDescription = ""
                    sTree(iNodeNumber).szFatherID = GetFatherID(sTree(iNodeNumber).szFatherName, sTree(iNodeNumber).szFatherIndex)
                    
                    'nouveau szFatherName
                    szFatherName = sTree(iNodeNumber).szName
                End If
                
            End If
            
        Next iIndex
        
    End If

End Sub

Private Function GetAccess(szAccess As String)

    If szAccess = "" Then
        GetAccess = NUM_ICO_FOLDER
    ElseIf szAccess = CH_ACCESS_READ Then
        GetAccess = TYPE_E
    ElseIf szAccess = CH_ACCESS_WRITE Then
        GetAccess = TYPE_S
    ElseIf szAccess = CH_ACCESS_READ_WRITE Then
        GetAccess = TYPE_ES
    ElseIf szAccess = CH_ACCESS_NOT_ACCESSIBLE Then
        GetAccess = NUM_ICO_NOTACCESSIBLE
    ElseIf szAccess = CH_ACCESS_READ_CREATE Then
        GetAccess = TYPE_E
    ElseIf szAccess = CH_ACCESS_ACCESSIBLE_FOR_NOTIFY Then
        GetAccess = NUM_ICO_NOTACCESSIBLE
    Else
        GetAccess = NUM_ICO_UNKNOW
    End If

End Function

Private Function GetType(szSyntax As String, iType As Integer, iParameters As Integer, iNumberElement As Integer)
Dim dMaximum As Double
Dim szInteger As String
Dim iIndex As Integer

    If szSyntax <> "" Then
        'init par defaut
        iNumberElement = SIMPLE_ELEMENT
        
        If szSyntax = CH_TYPE_NULL Then
            'non supporte
            GetType = DllLoadResString(1109)
            iType = COMBO_NO_SELECTION
            iNumberElement = ELEMENT_NULL
            iParameters = COMBO_NO_SELECTION
            
        ElseIf szSyntax = CH_TYPE_COUNTER Then
            'uint32
            GetType = FORMAT_ULONG
            iType = DEVIO_DATA_ULONG
            iParameters = IDX_INTEGER32
            
        ElseIf szSyntax = CH_TYPE_GAUGE Then
            'uint32
            GetType = FORMAT_ULONG
            iType = DEVIO_DATA_ULONG
            iParameters = IDX_INTEGER32
            
        ElseIf szSyntax = CH_TYPE_COUNTER32 Then
            'uint32
            GetType = FORMAT_ULONG
            iType = DEVIO_DATA_ULONG
            iParameters = IDX_COUNTER32
        
        ElseIf szSyntax = CH_TYPE_GAUGE32 Then
            'uint32
            GetType = FORMAT_ULONG
            iType = DEVIO_DATA_ULONG
            iParameters = IDX_GAUGE32
            
        ElseIf szSyntax = CH_TYPE_UNSIGNED32 Then
            'uint32
            GetType = FORMAT_ULONG
            iType = DEVIO_DATA_ULONG
            iParameters = IDX_UNSIGNED32
            
        ElseIf szSyntax = CH_TYPE_INTEGER32 Then
            'sint32
            GetType = FORMAT_LONG
            iType = DEVIO_DATA_LONG
            iParameters = IDX_INTEGER32
            
        ElseIf szSyntax = CH_TYPE_COUNTER64 Then
            'uint64
            GetType = FORMAT_ULONG
            iType = DEVIO_DATA_ULONG
            iParameters = IDX_COUNTER64
            iNumberElement = ELEMENT_COUNTER64
            
        ElseIf szSyntax = CH_TYPE_TIMETICKS Then
            'uint32
            GetType = FORMAT_ULONG
            iType = DEVIO_DATA_ULONG
            iParameters = IDX_TIMETICKS
            
        ElseIf szSyntax = CH_TYPE_IPADDRESS Then
            'string
            GetType = DllLoadResString(1129)
            iType = DEVIO_DATA_BYTE
            iParameters = IDX_IPADDRESS
            iNumberElement = ELEMENT_IPADDRESS
            
        ElseIf szSyntax = CH_TYPE_OPAQUE Then
            'string
            GetType = DllLoadResString(1129)
            iType = DEVIO_DATA_BYTE
            iParameters = IDX_OPAQUE
            iNumberElement = ELEMENT_OPAQUE
            
        ElseIf szSyntax = CH_TYPE_NETWORKADDRESS Then
            'string
            GetType = DllLoadResString(1129)
            iType = DEVIO_DATA_BYTE
            iParameters = IDX_IPADDRESS
            iNumberElement = ELEMENT_NETWORKADDRESS
            
        ElseIf szSyntax = CH_TYPE_DATEANDTIME Then
            'string
            GetType = DllLoadResString(1129)
            iType = DEVIO_DATA_BYTE
            iParameters = IDX_OCTET_STRING
            iNumberElement = ELEMENT_DATEANDTIME
            
        ElseIf szSyntax = CH_TYPE_MACADDRESS Then
            'string
            GetType = DllLoadResString(1129)
            iType = DEVIO_DATA_BYTE
            iParameters = IDX_OCTET_STRING
            iNumberElement = ELEMENT_MACADDRESS
            
        ElseIf szSyntax = CH_TYPE_PHYSADDRESS Then
            'string
            GetType = DllLoadResString(1129)
            iType = DEVIO_DATA_BYTE
            iParameters = IDX_OCTET_STRING
            iNumberElement = ELEMENT_PHYADDRESS
            
        ElseIf szSyntax = CH_TYPE_SNMPUDPADDRESS Then
            'string
            GetType = DllLoadResString(1129)
            iType = DEVIO_DATA_BYTE
            iParameters = IDX_OCTET_STRING
            iNumberElement = ELEMENT_SNMPUDPADDRESS
            
        ElseIf szSyntax = CH_TYPE_SNMPOSIADDRESS Then
            'string
            GetType = DllLoadResString(1129)
            iType = DEVIO_DATA_BYTE
            iParameters = IDX_OCTET_STRING
            iNumberElement = ELEMENT_SNMPOSIADDRESS
            
        ElseIf szSyntax = CH_TYPE_SNMPIPXADDRESS Then
            'string
            GetType = DllLoadResString(1129)
            iType = DEVIO_DATA_BYTE
            iParameters = IDX_OCTET_STRING
            iNumberElement = ELEMENT_SNMPIPXADDRESS
            
        ElseIf szSyntax = CH_TYPE_OBJECT_IDENTIFIER Then
            'non supporte
            GetType = DllLoadResString(1109)
            iType = COMBO_NO_SELECTION
            iParameters = COMBO_NO_SELECTION
            iNumberElement = ELEMENT_NULL
            
        ElseIf szSyntax = CH_TYPE_INTEGER Then
            'sint32
            GetType = FORMAT_LONG
            iType = DEVIO_DATA_LONG
            iParameters = IDX_INTEGER32
            
        ElseIf szSyntax = CH_TYPE_DISPLAYSTRING Then
            GetType = DllLoadResString(1129)
            iType = DEVIO_DATA_BYTE
            iParameters = IDX_OCTET_STRING
            
            'nombre d'elements inconnu pour forcer l'utilisateur a saisir le nombre d'elements
            iNumberElement = ELEMENT_NULL
            
        ElseIf szSyntax = CH_TYPE_OCTET_STRING Then
            GetType = DllLoadResString(1129)
            iType = DEVIO_DATA_BYTE
            iParameters = IDX_OCTET_STRING
            
            'nombre d'elements inconnu pour forcer l'utilisateur a saisir le nombre d'elements
            iNumberElement = ELEMENT_NULL
            
        Else
            If Mid(szSyntax, 1, Len(CH_TYPE_INTEGER)) = CH_TYPE_INTEGER Then
                'plusieurs cas possible:
                szInteger = Trim(Mid(szSyntax, Len(CH_TYPE_INTEGER) + 2))
                
                'enumerations entre accolades
                If Mid(szInteger, 1, 1) = CH_BRACE_ON Then
                    GetType = DllLoadResString(1125)
                    iType = COMBO_NO_SELECTION
                    iParameters = IDX_INTEGER32
                    
                    iNumberElement = 0
                    'compte le nombre de "("
                    For iIndex = 2 To Len(szInteger) - 1
                        If Mid(szInteger, iIndex, 1) = CH_OPEN Then
                            iNumberElement = iNumberElement + 1
                        End If
                    Next iIndex
                
                Else
                    dMaximum = GetSizeMaxi(Mid(szSyntax, Len(CH_TYPE_INTEGER) + 2), False)
                    
                    If dMaximum = 0 Then
                        'nom d'une variable
                        GetType = DllLoadResString(1126)
                        iType = COMBO_NO_SELECTION
                        iParameters = COMBO_NO_SELECTION
                        
                        'nombre d'elements inconnu pour forcer l'utilisateur a saisir le nombre d'elements
                        iNumberElement = 0
                    Else
                        iParameters = IDX_INTEGER32
                        
                        If dMaximum > MAX_BYTE Then
                            If dMaximum > MAX_UCHAR Then
                                If dMaximum > MAX_SHORT Then
                                    If dMaximum > MAX_USHORT Then
                                        If dMaximum > MAX_LONG Then
                                            If dMaximum > MAX_ULONG Then
                                                GetType = DllLoadResString(1109)
                                                iType = COMBO_NO_SELECTION
                                                iParameters = COMBO_NO_SELECTION
                                            Else
                                                GetType = FORMAT_ULONG
                                                iType = DEVIO_DATA_ULONG
                                            End If
                                        Else
                                            GetType = FORMAT_LONG
                                            iType = DEVIO_DATA_LONG
                                        End If
                                    Else
                                        GetType = FORMAT_USHORT
                                        iType = DEVIO_DATA_USHORT
                                    End If
                                Else
                                    GetType = FORMAT_SHORT
                                    iType = DEVIO_DATA_SHORT
                                End If
                            Else
                                GetType = FORMAT_UCHAR
                                iType = DEVIO_DATA_UCHAR
                            End If
                        Else
                            GetType = FORMAT_BYTE
                            iType = DEVIO_DATA_BYTE
                        End If
                    
                    End If
                End If
                
                
            ElseIf Mid(szSyntax, 1, Len(CH_TYPE_DISPLAYSTRING)) = CH_TYPE_DISPLAYSTRING Then
                dMaximum = GetSizeMaxi(CleanLine(Mid(szSyntax, Len(CH_TYPE_DISPLAYSTRING) + 2), False), True)
                iNumberElement = CInt(dMaximum)
                GetType = DllLoadResString(1129)
                iType = DEVIO_DATA_BYTE
                iParameters = IDX_OCTET_STRING
                
            ElseIf Mid(szSyntax, 1, Len(CH_TYPE_OCTET_STRING)) = CH_TYPE_OCTET_STRING Then
                dMaximum = GetSizeMaxi(CleanLine(Mid(szSyntax, Len(CH_TYPE_OCTET_STRING) + 2), False), True)
                iNumberElement = CInt(dMaximum)
                GetType = DllLoadResString(1129)
                iType = DEVIO_DATA_BYTE
                iParameters = IDX_OCTET_STRING
                
            Else
                '"SEQUENCE OF" + nom d'une donnée
                If Mid(szSyntax, 1, Len(CH_SEQUENCE_OF)) = CH_SEQUENCE_OF Then
                    GetType = DllLoadResString(1126)
                    iType = COMBO_NO_SELECTION
                    iParameters = COMBO_NO_SELECTION
                    
                    'nombre d'elements inconnu pour forcer l'utilisateur a saisir le nombre d'elements
                    iNumberElement = 0
                Else
                    'nom d'une donnée a priori
                    GetType = DllLoadResString(1126)
                    iType = COMBO_NO_SELECTION
                    iParameters = COMBO_NO_SELECTION
                    
                    'nombre d'elements inconnu pour forcer l'utilisateur a saisir le nombre d'elements
                    iNumberElement = 0
                    
                End If
            End If
        End If
    Else
        GetType = DllLoadResString(1109)
        iType = COMBO_NO_SELECTION
        iNumberElement = 0
        iParameters = COMBO_NO_SELECTION
    End If

End Function

Private Function GetSizeMaxi(szText As String, bSize As Boolean) As Double
Dim iIndex As Integer
Dim szMaxi As String

    'plusieurs formats attendus:
    '(x) : taille -> Maximum = x
    '(x..y) : taille mini x / maxi y -> Maximum = y
    '(x|y) : fourchette mini x / maxi y -> Maximum = y
    '(x|y..z) : taille mini x / fourchette mini y / maxi z -> Maximum = z
    '{...} : enumerations
    
    'init
    GetSizeMaxi = 0
    
    'enleve les parentheses d'encadrement
    szText = Mid(szText, 2, Len(szText) - 2)
    
    If bSize = True Then
        'enleve les espaces d'encadrement
        szText = Trim(szText)
        'enleve le mot SIZE
        szText = Mid(szText, Len(CH_SIZE) + 1)
        'enleve les espaces d'encadrement
        szText = Trim(szText)
        'enleve les parentheses d'encadrement
        szText = Mid(szText, 2, Len(szText) - 2)
    End If
    
    'enleve les espaces d'encadrement
    szText = Trim(szText)
    
    'etudie la chaine en partant de la fin
    For iIndex = Len(szText) To 1 Step -1
        If Mid(szText, iIndex, 1) = CH_SEP Or Mid(szText, iIndex, 1) = CH_POINT Then
            szMaxi = Mid(szText, iIndex + 1)
            GetSizeMaxi = CDbl(szMaxi)
            'sortie du for
            Exit For
        End If
    Next iIndex
    
    
End Function

Private Function GetOID(szFatherName As String, szID As String)
Dim szSearchName As String
Dim iIndex As Integer
Dim szOID As String

    'init
    szOID = szID
    szSearchName = szFatherName
    
    While szSearchName <> sTree(0).szName
        For iIndex = 0 To iNodeNumber
            If sTree(iIndex).szName = szSearchName Then
                szOID = sTree(iIndex).szID & "." & szOID
                
                'pour la recherche du nouveau pere
                szSearchName = sTree(iIndex).szFatherName
                
                'sortie du for
                Exit For
            End If
        Next iIndex
    Wend
    
    GetOID = szOID

End Function

Private Function CleanLine(szLine As String, bFirstRTF As Boolean, Optional bFirstAnalyse As Boolean = False)
Dim iIndex As Integer

    'init
    CleanLine = szLine
    
    'si le fichier est en RTF
    If bFirstRTF = True Then
        'suppression de la constante en tete de chaque ligne
        If Mid(szLine, 1, Len(CH_BEGIN_RTF_LINE)) = CH_BEGIN_RTF_LINE Then
            szLine = Mid(szLine, Len(CH_BEGIN_RTF_LINE) + 1)
            
            For iIndex = 1 To Len(szLine) - 1
                If Mid(szLine, iIndex, 2) = CH_RTF_BRACE_0 Or Mid(szLine, iIndex, 2) = CH_RTF_BRACE_C Then
                    szLine = Mid(szLine, 1, iIndex - 1) & CH_SPACE & Mid(szLine, iIndex + 1)
                End If
            Next iIndex
        End If
    End If
    
    szLine = Trim(szLine)
    
    'si c'est pas un commentaire
    If Mid(szLine, 1, Len(CH_BEGIN_COMMENT)) <> CH_BEGIN_COMMENT Then
        'si 1ere analyse, suppression des commentaires en milieu de ligne
        If bFirstAnalyse = True Then
            For iIndex = 1 To Len(szLine) - 1
                If Mid(szLine, iIndex, 2) = CH_BEGIN_COMMENT Then
                    szLine = Mid(szLine, 1, iIndex - 1)
                    
                    'sortie une fois trouve
                    Exit For
                End If
            Next iIndex
        End If
        
        szLine = Trim(szLine)
        
        'pour une analyse plus simple:
        'remplace les tabulations par des espaces
        For iIndex = 1 To Len(szLine)
            If Mid(szLine, iIndex, 1) = Chr(9) Then
                szLine = Mid(szLine, 1, iIndex - 1) & CH_SPACE & Mid(szLine, iIndex + 1)
            End If
        Next iIndex
        
        szLine = Trim(szLine)
        
        'enleve les double espaces
        For iIndex = 1 To Len(szLine) - 1
            If Mid(szLine, iIndex, 2) = CH_2SPACE Then
                'nouvelle ligne
                szLine = Mid(szLine, 1, iIndex) & Mid(szLine, iIndex + 2)
                
                'recule d'1 indice
                iIndex = iIndex - 1
            End If
        Next iIndex
    End If
    
    
    'suppression de tous les espaces du debut
    'For iIndex = 1 To Len(szLine)
    '    If Mid(szLine, iIndex, 1) <> CH_SPACE Then
    '        szLine = Mid(szLine, iIndex)
    '        Exit For
    '    End If
    'Next iIndex
    
    'suppression de tous les espaces de la fin
    'For iIndex = Len(szLine) To 1 Step -1
    '    If Mid(szLine, iIndex, 1) <> CH_SPACE Then
    '        szLine = Mid(szLine, 1, iIndex)
    '        Exit For
    '    End If
    'Next iIndex
    
    szLine = Trim(szLine)
   
    'retour
    CleanLine = szLine

End Function

Private Function GetFatherID(szFatherName As String, szFatherIndex As String)
Dim iIndex As Integer

    'init
    GetFatherID = "0"
    szFatherIndex = ""
    
    'recherche du pere
    'en cas de non unicite des noeuds, le pere est le 1er noeud trouve en partant de la fin
    For iIndex = iNodeNumber - 1 To 0 Step -1
        If szFatherName = sTree(iIndex).szName Then
            GetFatherID = sTree(iIndex).szID
            szFatherIndex = CStr(iIndex)
            Exit For
        End If
    Next iIndex
    
    'si pere non trouve, rattacher le noeud a la racine
    'l'OID de l'arborescence amont ne sera pas connu mais la fin sera correcte
    If szFatherIndex = "" Then
        szFatherName = sTree(0).szName
        szFatherIndex = "0"
    End If

End Function

