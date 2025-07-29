VERSION 5.00
Object = "{3B7C8863-D78F-101B-B9B5-04021C009402}#1.2#0"; "richtx32.ocx"
Begin VB.Form FormDvoImport 
   BorderStyle     =   3  'Fixed Dialog
   Caption         =   "FormDvoImport"
   ClientHeight    =   6855
   ClientLeft      =   45
   ClientTop       =   435
   ClientWidth     =   6615
   Icon            =   "FormDvoImport.frx":0000
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   6855
   ScaleWidth      =   6615
   ShowInTaskbar   =   0   'False
   StartUpPosition =   1  'CenterOwner
   Tag             =   "5750"
   Begin VB.CommandButton CmdClose 
      Caption         =   ".Fermer"
      Height          =   375
      Left            =   5280
      TabIndex        =   3
      Tag             =   "5753"
      Top             =   6360
      Width           =   1095
   End
   Begin VB.CommandButton CmdImport 
      Caption         =   ".Import"
      Height          =   375
      Left            =   3960
      TabIndex        =   2
      Tag             =   "5752"
      Top             =   6360
      Width           =   1095
   End
   Begin VB.CheckBox CheckReport 
      Caption         =   ".Création d'un rapport de l'importation"
      Height          =   255
      Left            =   120
      TabIndex        =   1
      Tag             =   "5751"
      Top             =   120
      Value           =   1  'Checked
      Width           =   3015
   End
   Begin RichTextLib.RichTextBox rtbReport 
      Height          =   5655
      Left            =   120
      TabIndex        =   0
      Top             =   480
      Width           =   6375
      _ExtentX        =   11245
      _ExtentY        =   9975
      _Version        =   393217
      ScrollBars      =   3
      TextRTF         =   $"FormDvoImport.frx":000C
   End
End
Attribute VB_Name = "FormDvoImport"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Const CH_FILE_REPORT = "DevioImportDvo.log"

Dim bDeleteDvo As Boolean
Dim szFileImport As String



Private Sub CmdClose_Click()

    Unload Me
    
End Sub

Private Sub CmdImport_Click()
Dim bReport As Boolean
Dim iReturn As Integer
Dim iAnswer As Integer

    'copie de la base en base temporaire de travail
    sDvoImport.szFileImport = sDvoImport.NomProjet & EXT_DVO & EXT_MDB
    If (fsoCopyFile(sDvoImport.szRepCompile & CH_BACKSLASH & sDvoImport.NomProjet & EXT_MDB, sDvoImport.szRepCompile & CH_BACKSLASH & sDvoImport.szFileImport) = True) Then
        If Me.CheckReport.Value = Checked Then
            bReport = True
            Me.rtbReport.Text = DllLoadResString(5756)
        Else
            bReport = False
            Me.rtbReport.Text = DllLoadResString(5755)
        End If
        
        Me.CmdClose.Enabled = False
        Me.CmdImport.Enabled = Me.CmdClose.Enabled
        Me.MousePointer = vbHourglass
        fMainForm.sbStatusBar.Panels(4).Visible = True
        
        DoEvents
        
        iReturn = VBDevioImportDvoMain(sDvoImport.szRepCompile, sDvoImport.szFileImport, bReport)
        
        Me.CmdClose.Enabled = True
        Me.MousePointer = vbDefault
        fMainForm.sbStatusBar.Panels(4).Visible = False
        
        If bReport = True Then
            Call Me.rtbReport.LoadFile(sDvoImport.szRepCompile & CH_BACKSLASH & CH_FILE_REPORT, rtfText)
        End If
        
        If iReturn = 0 Then
            Call MsgBox(DllLoadResString(5759) & DllLoadResString(5766), vbInformation + vbOKOnly, DllLoadResString(5750))
            
            iAnswer = MsgBox(DllLoadResString(5760) & Chr(13) & DllLoadResString(5761), vbQuestion + vbYesNo, DllLoadResString(5750))
            If iAnswer = vbYes Then
                bDeleteDvo = False
            Else
                bDeleteDvo = True
            End If
        Else
            Call MsgBox(DllLoadResString(5758), vbExclamation, DllLoadResString(5750))
            bDeleteDvo = True
        End If
        
    Else
        Call MsgBox(DllLoadResString(5757), vbCritical, DllLoadResString(5750))
    End If
    
    
    
End Sub

Private Sub Form_Load()

    DllLoadResStrings Me
    
    If sDvoImport.bOpen = False Then
        Me.rtbReport.Text = DllLoadResString(5754)
        Me.rtbReport.Locked = True
    Else
        Call Me.rtbReport.LoadFile(sDvoImport.szRepCompile & CH_BACKSLASH & CH_FILE_REPORT, rtfText)
        Me.CmdImport.Visible = False
        Me.CheckReport.Visible = False
        bDeleteDvo = True
    End If

End Sub

Private Sub Form_Unload(Cancel As Integer)

    If bDeleteDvo = True Then
        Call fsoDeleteFile(sDvoImport.szRepCompile & CH_BACKSLASH & sDvoImport.szFileImport)
    End If
    
    Call fsoDeleteFile(sDvoImport.szRepCompile & CH_BACKSLASH & CH_FILE_REPORT)

End Sub
