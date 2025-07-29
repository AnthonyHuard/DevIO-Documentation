VERSION 5.00
Object = "{F9043C88-F6F2-101A-A3C9-08002B2F49FB}#1.2#0"; "comdlg32.ocx"
Begin VB.Form formApplExt 
   BorderStyle     =   3  'Fixed Dialog
   Caption         =   "frmApplExt"
   ClientHeight    =   2535
   ClientLeft      =   2145
   ClientTop       =   405
   ClientWidth     =   8055
   FillColor       =   &H00808080&
   Icon            =   "formApplExt.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   2535
   ScaleWidth      =   8055
   ShowInTaskbar   =   0   'False
   StartUpPosition =   1  'CenterOwner
   Tag             =   "5607"
   Begin VB.TextBox TextAx 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   1560
      Locked          =   -1  'True
      TabIndex        =   8
      Text            =   "TextAx"
      Top             =   1320
      Width           =   3855
   End
   Begin VB.CommandButton cmdReg 
      Caption         =   "Registre..."
      Height          =   255
      Left            =   6480
      TabIndex        =   7
      Top             =   1320
      Width           =   1335
   End
   Begin VB.CommandButton cmdFile 
      Caption         =   "..."
      Height          =   255
      Left            =   5640
      TabIndex        =   6
      Top             =   1320
      Width           =   495
   End
   Begin MSComDlg.CommonDialog cdAx 
      Left            =   5040
      Top             =   120
      _ExtentX        =   847
      _ExtentY        =   847
      _Version        =   393216
   End
   Begin VB.CommandButton cmdCancel 
      BackColor       =   &H00C0C0C0&
      Caption         =   "Annuler"
      DownPicture     =   "formApplExt.frx":030A
      Height          =   375
      Left            =   6480
      TabIndex        =   5
      Tag             =   "5018"
      Top             =   2040
      Width           =   1335
   End
   Begin VB.CommandButton cmdOK 
      Caption         =   "Valider"
      Height          =   375
      Left            =   4920
      TabIndex        =   4
      Tag             =   "5017"
      Top             =   2040
      Width           =   1335
   End
   Begin VB.TextBox TextDesc 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   1560
      TabIndex        =   1
      Text            =   "TextDesc"
      Top             =   840
      Width           =   6255
   End
   Begin VB.TextBox TextName 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   1560
      TabIndex        =   0
      Text            =   "TextName"
      Top             =   360
      Width           =   2655
   End
   Begin VB.Line Line1 
      X1              =   120
      X2              =   7920
      Y1              =   1920
      Y2              =   1920
   End
   Begin VB.Label Label2 
      Caption         =   "Active X.:."
      Height          =   255
      Left            =   360
      TabIndex        =   9
      Tag             =   "5610"
      Top             =   1320
      Width           =   975
   End
   Begin VB.Label LabMnemo 
      Caption         =   "Mnémonique.:."
      Height          =   255
      Left            =   360
      TabIndex        =   2
      Tag             =   "5608"
      Top             =   360
      Width           =   1215
   End
   Begin VB.Line Line4 
      BorderColor     =   &H00E0E0E0&
      X1              =   8400
      X2              =   8400
      Y1              =   2520
      Y2              =   3840
   End
   Begin VB.Label LabDescription 
      Caption         =   "Description.:."
      Height          =   255
      Left            =   360
      TabIndex        =   3
      Tag             =   "5609"
      Top             =   840
      Width           =   1215
   End
End
Attribute VB_Name = "formApplExt"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Dim bNew As Boolean
Dim bUndo As Boolean


Private Sub Form_KeyDown(KeyCode As Integer, Shift As Integer)

    If KeyCode = vbKeyEscape Then
        cmdCancel_Click
    ElseIf KeyCode = vbKeyReturn Then
        CmdOK_Click
    End If

End Sub

Private Sub CmdOK_Click()
Dim rs As Recordset
Dim szReq As String

    If CheckApplExt = True Then
            
        If bNew = True Then
            Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TDB_APPLEXT)
            rs.AddNew
        Else
            szReq = "SELECT * FROM " & TDB_APPLEXT & " WHERE " & _
                    COL_APPL_AUTO & " = " & G_TabProjets(G_IndProjetSelect).lIDApplExt
            Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
            
            rs.Edit
        End If
        
        G_TabProjets(G_IndProjetSelect).lIDApplExt = rs(COL_APPL_AUTO)
        G_TabProjets(G_IndProjetSelect).szNomApplExt = Me.TextName.Text
        
        rs(COL_APPL_MNEMO) = Me.TextName.Text
        rs(COL_APPL_DESC) = Me.TextDesc.Text
        rs(COL_APPL_ACTIVEX) = Me.TextAx.Text
        rs.Update
        
        'mise a jour de la liste view
        G_TabProjets(G_IndProjetSelect).frmD.MajListeApplExt
        
        bUndo = False
        Unload Me
        
    End If
    
End Sub

Private Sub cmdCancel_Click()
    
    Unload Me
    
End Sub

Private Sub cmdReg_Click()
Dim szCommand As String
Dim iAnswer As Integer

    If Me.TextAx.Text <> CHAINE_VIDE Then
        'depend du type de fichier
        szCommand = App.Path & CH_BACKSLASH & Me.TextAx.Text
        If fsoFileExists(szCommand) Then
            If Right(Me.TextAx.Text, LEN_EXT_ACTIVEX) = EXT_EXE Then
                iAnswer = MsgBox(szCommand & Chr(13) & DllLoadResString(5611), vbYesNo + vbQuestion, DllLoadResString(5612))
                If iAnswer = vbYes Then
                    szCommand = CH_GUILEMET & szCommand & CH_GUILEMET
                    Shell szCommand, vbHide
                    MsgBox DllLoadResString(5623), vbInformation, DllLoadResString(5613)
                End If
            ElseIf Right(Me.TextAx.Text, LEN_EXT_ACTIVEX) = EXT_DLL Then
                iAnswer = MsgBox(szCommand & Chr(13) & DllLoadResString(5611), vbYesNo + vbQuestion, CH_REGISTERFILE)
                If iAnswer = vbYes Then
                    szCommand = CH_REGISTERFILE & CHAINE_ESPACE & CH_GUILEMET & szCommand & CH_GUILEMET
                    Shell szCommand, vbHide
                End If
            Else
                MsgBox DllLoadResString(5620) & DllLoadResString(5622), vbExclamation, DllLoadResString(5613)
            End If
        Else
            MsgBox DllLoadResString(5620) & DllLoadResString(5621) & Chr(13) & szCommand, vbExclamation, DllLoadResString(5613)
        End If
        
    Else
        MsgBox DllLoadResString(5619), vbExclamation, DllLoadResString(5613)
    End If
    
End Sub

Private Sub cmdFile_Click()
Dim iIndex As Integer
Dim szFilter As String

    szFilter = CH_ETOILE & EXT_DLL & CH_POINTVIRGULE & CH_ETOILE & EXT_EXE
    
    Me.cdAx.Flags = cdlOFNFileMustExist & cdlOFNHideReadOnly
    Me.cdAx.DialogTitle = DllLoadResString(5617)
    Me.cdAx.InitDir = App.Path
    Me.cdAx.FileName = ""
    Me.cdAx.Filter = CH_ACTIVEX_FILTER & szFilter & ")" & CH_SEPARATEUR & szFilter
    Me.cdAx.ShowOpen
    
    If Me.cdAx.FileName <> "" Then
        If Mid(Me.cdAx.FileName, 1, Len(Me.cdAx.FileName) - Len(Me.cdAx.FileTitle) - 1) = App.Path Then
            If Right(Me.cdAx.FileTitle, LEN_EXT_ACTIVEX) = EXT_EXE Or Right(Me.cdAx.FileTitle, LEN_EXT_ACTIVEX) = EXT_DLL Then
                Me.TextAx.Text = Me.cdAx.FileTitle
            Else
                MsgBox DllLoadResString(5622), vbExclamation, DllLoadResString(5617)
            End If
        Else
            MsgBox DllLoadResString(5618), vbExclamation, DllLoadResString(5617)
        End If
    End If

End Sub

Private Sub Form_Unload(Cancel As Integer)
    
    If bUndo = True Then
        G_TabProjets(G_IndProjetSelect).szNomApplExt = CHAINE_VIDE
    End If
    
End Sub

Private Sub Form_Load()
Dim iIncrement As Integer
Dim szReq As String
Dim iCount As Integer
Dim rs As Recordset

    DllLoadResStrings Me
    
    'init
    bNew = True
    bUndo = True
    
    'tabulations
    iIncrement = 0
    Me.TextName.TabIndex = iIncrement
    Me.TextDesc.TabIndex = IncrementInteger(iIncrement)
    Me.TextAx.TabIndex = IncrementInteger(iIncrement)
    Me.cmdFile.TabIndex = IncrementInteger(iIncrement)
    Me.cmdReg.TabIndex = IncrementInteger(iIncrement)
    Me.CmdOK.TabIndex = IncrementInteger(iIncrement)
    Me.cmdCancel.TabIndex = IncrementInteger(iIncrement)
    
    'limite des champs
    Me.TextName.MaxLength = MAX_CAR_MNEMO
    Me.TextDesc.MaxLength = MAX_CAR_DESCRIPTION
    Me.TextAx.MaxLength = ((LEN_CLASS_ACTIVEX - Len(CH_POINT) - Len(CLASS_NAME_AX_APPLEXT)) / 2) + LEN_EXT_ACTIVEX
    
    'int des champs
    Me.TextName.Text = CHAINE_VIDE
    Me.TextDesc.Text = CHAINE_VIDE
    Me.TextAx.Text = CHAINE_VIDE
  
    'affectation de l'ID entite
    G_TabProjets(G_IndProjetSelect).usIDEntite = ID_ENTITE_APPLEXT
    
    If G_TabProjets(G_IndProjetSelect).lIDApplExt <> 0 Then
        szReq = "SELECT * FROM " & TDB_APPLEXT & " WHERE " & _
                COL_APPL_AUTO & " = " & G_TabProjets(G_IndProjetSelect).lIDApplExt
        Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
        
        iCount = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        
        If (iCount > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            
            Me.TextName.Text = rs(COL_APPL_MNEMO)
            Me.TextDesc.Text = rs(COL_APPL_DESC)
            Me.TextAx.Text = rs(COL_APPL_ACTIVEX)
            
            bNew = False
        End If
    End If
        
    'si version exploitation modif impossible
    If (G_usFctDevioStudio = FCT_EXPLOITATION) Then
        Me.CmdOK.Enabled = False
    End If
        
End Sub

Private Function CheckApplExt() As Boolean

    'init
    CheckApplExt = False
    
    'verification
    If Me.TextName.Text <> "" And Me.TextAx.Text <> "" Then
        If (VerifCaracMnemo(Me.TextName.Text, Len(Me.TextName.Text))) Then
            'verif de l'unicite
            If CheckUnicApplExt(Me.TextName.Text, CInt(G_TabProjets(G_IndProjetSelect).lIDApplExt)) = True Then
                CheckApplExt = True
            Else
                MsgBox Me.TextName.Text & DllLoadResString(5626), vbExclamation, DllLoadResString(5624)
            End If
        Else
            MsgBox DllLoadResString(5033), vbExclamation, DllLoadResString(5614)
        End If
    Else
        MsgBox DllLoadResString(5625), vbExclamation, DllLoadResString(5624)
    End If
    
    
End Function

