VERSION 5.00
Begin VB.Form FormDevioTboxTime 
   BorderStyle     =   1  'Fixed Single
   Caption         =   "FormDevioTboxTime"
   ClientHeight    =   2655
   ClientLeft      =   45
   ClientTop       =   435
   ClientWidth     =   7455
   Icon            =   "FormDevioTboxTime.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   ScaleHeight     =   2655
   ScaleWidth      =   7455
   StartUpPosition =   1  'CenterOwner
   Tag             =   "1100"
   Begin VB.ComboBox cbTypeIO 
      Height          =   315
      Left            =   5880
      Style           =   2  'Dropdown List
      TabIndex        =   11
      Top             =   360
      Width           =   1335
   End
   Begin VB.TextBox TextPeriode 
      Alignment       =   1  'Right Justify
      Height          =   285
      Left            =   6240
      TabIndex        =   10
      Text            =   "TextPeriode"
      Top             =   1320
      Width           =   735
   End
   Begin VB.ComboBox cbBloc 
      Height          =   315
      Left            =   1320
      Style           =   2  'Dropdown List
      TabIndex        =   8
      Top             =   1320
      Width           =   3495
   End
   Begin VB.TextBox TextMnemo 
      Height          =   285
      Left            =   1320
      TabIndex        =   6
      Text            =   "TextMnemo"
      Top             =   360
      Width           =   3495
   End
   Begin VB.CommandButton CmdMore 
      Caption         =   ".Avancé..."
      Height          =   375
      Left            =   2760
      TabIndex        =   4
      Tag             =   "99"
      Top             =   2160
      Width           =   1335
   End
   Begin VB.TextBox TextDescription 
      Height          =   285
      Left            =   1320
      TabIndex        =   3
      Text            =   "TextDescription"
      Top             =   840
      Width           =   5895
   End
   Begin VB.CommandButton CmdClose 
      Cancel          =   -1  'True
      Caption         =   ".Fermer"
      Height          =   375
      Left            =   5880
      TabIndex        =   1
      Tag             =   "3"
      Top             =   2160
      Width           =   1335
   End
   Begin VB.CommandButton CmdOK 
      Caption         =   ".Valider"
      Height          =   375
      Left            =   4320
      TabIndex        =   0
      Tag             =   "2"
      Top             =   2160
      Width           =   1335
   End
   Begin VB.Label Label9 
      Alignment       =   1  'Right Justify
      AutoSize        =   -1  'True
      Caption         =   "ms"
      Height          =   195
      Left            =   6960
      TabIndex        =   13
      Top             =   1440
      Width           =   255
   End
   Begin VB.Line Line1 
      X1              =   120
      X2              =   7320
      Y1              =   1920
      Y2              =   1920
   End
   Begin VB.Image Image1 
      Height          =   555
      Left            =   120
      Picture         =   "FormDevioTboxTime.frx":0442
      Top             =   1920
      Width           =   1815
   End
   Begin VB.Label Label10 
      Caption         =   "Type ES.:."
      Height          =   255
      Left            =   5040
      TabIndex        =   12
      Tag             =   "1103"
      Top             =   360
      Width           =   855
   End
   Begin VB.Label Label4 
      Caption         =   "Périodicité.:."
      Height          =   255
      Left            =   5160
      TabIndex        =   9
      Tag             =   "1105"
      Top             =   1320
      Width           =   975
   End
   Begin VB.Label Label11 
      Caption         =   "Bloc.:."
      Height          =   255
      Left            =   240
      TabIndex        =   7
      Tag             =   "1104"
      Top             =   1320
      Width           =   1095
   End
   Begin VB.Label Label8 
      Caption         =   "Mnémonique.:."
      Height          =   255
      Left            =   240
      TabIndex        =   5
      Tag             =   "1101"
      Top             =   360
      Width           =   1095
   End
   Begin VB.Label Label7 
      Caption         =   "Description.:."
      Height          =   255
      Left            =   240
      TabIndex        =   2
      Tag             =   "1102"
      Top             =   840
      Width           =   1095
   End
End
Attribute VB_Name = "FormDevioTboxTime"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Dim bOK As Boolean

Dim bInit As Boolean

Dim iBlocId() As Integer
Dim iBlocIndex() As Integer
Dim ulBlocPeriode() As Integer


Private Sub cbTypeIO_Click()

    InitComboBloc (Me.cbTypeIO.ListIndex)
    
End Sub

Private Sub cbBloc_Click()
Dim szOffset As String

    If Me.cbBloc.ListIndex = COMBO_NO_BLOC Then
        Me.TextPeriode.Enabled = True
        'Me.TextPeriode.Text = ulBlocPeriode(Me.cbBloc.ListIndex)
        
        sAdvanceWork.bSnmpEnable = EnableCheckSNMP(G_dbProject, sTimeWork.usIDEq)
    Else
        Me.TextPeriode.Enabled = False
        Me.TextPeriode.Text = ulBlocPeriode(Me.cbBloc.ListIndex)
            
        sAdvanceWork.bSnmpEnable = EnableCheckSNMP(G_dbProject, sTimeWork.usIDEq, CLng(iBlocId(Me.cbBloc.ListIndex)))
        If sAdvanceWork.bSnmpEnable = False And sAdvanceWork.bSnmp = True Then
            sAdvanceWork.bSnmp = False
        End If
    End If
    
End Sub

Private Sub TextPeriode_KeyPress(KeyAscii As Integer)
    KeyAscii = CheckInputChar(Me.TextPeriode, KeyAscii)
End Sub

Private Sub CmdOK_Click()
        
    'verification des données
    If CheckTime = True Then
        'renseignement struct
        
        'enregistrement a faire
        sCommonWork.bCancel = False
        'apres le 1er enregistrement, ce n'est plus un nouvel enregistrement (fenetre conserve les donnees)
        sCommonWork.bNew = False
        
        'struct de donnees
        DefaultTimeStruct sTimeWork
        
        sTimeWork.szDescription = Me.TextDescription.Text
        sTimeWork.szNom = Me.TextMnemo.Text
        sTimeWork.ulPeriode = Me.TextPeriode.Text
        sTimeWork.usIDBloc = iBlocId(Me.cbBloc.ListIndex)
        sTimeWork.usIOType = Me.cbTypeIO.ListIndex
        
        'positionne la validation
        bOK = True
        
        'ferme fenetre
        Unload Me
    End If
    
End Sub

Private Sub CmdClose_Click()
    
    'ferme fenetre
    Unload Me
    
End Sub

Private Sub CmdMore_Click()

    'démarrage parametrable (remis par securite)
    sCommonWork.bStart = True
    
    Call GetFormAdvancePosition(Me.Top, Me.Left, Me.Width, Me.CmdMore.Top + Me.CmdMore.Height)
    
    FormDevioAdvance.Show vbModal
    
End Sub

Private Sub Form_KeyDown(KeyCode As Integer, Shift As Integer)

    If KeyCode = vbKeyEscape Then
        CmdClose_Click
    ElseIf KeyCode = vbKeyReturn Then
        CmdOK_Click
    End If

End Sub

Private Sub Form_Load()

    'libelles
    DllLoadResStrings Me
    
    'init
    bOK = False
    bInit = True
    
    'pour 1er passage dans initcombobloc
    ReDim iBlocId(1)
    iBlocId(COMBO_NO_BLOC) = COMBO_NO_BLOC
    
    'tabulations: ordonancement dans le meme ordre que les lignes
    Me.TextMnemo.TabIndex = LoadTabIndex(G_iTab, True)
    Me.cbTypeIO.TabIndex = LoadTabIndex(G_iTab)
    Me.TextDescription.TabIndex = LoadTabIndex(G_iTab)
    Me.cbBloc.TabIndex = LoadTabIndex(G_iTab)
    Me.TextPeriode.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdMore.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdOK.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdClose.TabIndex = LoadTabIndex(G_iTab)
    
    'tailles maxi
    Me.TextDescription.MaxLength = DEVIO_LEN_OBJECT_DESCRIPTION
    Me.TextMnemo.MaxLength = DEVIO_LEN_OBJECT_NAME
    Me.TextPeriode.MaxLength = DEVIO_LEN_PERIODE
    
    'remplissage de la combo des blocs
    'InitComboBloc
    
    'Type IO
    LoadComboIO Me.cbTypeIO
    
    'initialisation des donnees
    If sCommonWork.bNew = True Then
        Me.TextDescription.Text = ""
        Me.TextMnemo.Text = ""
        Me.TextPeriode.Text = INIT_NULL_VALUE
        
        'obligatoire pour lancer un chargement de bloc (sans rien)
        cbTypeIO_Click
        
        'pas de bloc
        Me.cbBloc.ListIndex = COMBO_NO_BLOC
        
        sAdvanceWork.bSnmpEnable = EnableCheckSNMP(G_dbProject, sTimeWork.usIDEq)
    Else
        Me.TextDescription.Text = sTimeWork.szDescription
        Me.TextMnemo.Text = sTimeWork.szNom
        Me.TextPeriode.Text = sTimeWork.ulPeriode
        Me.cbTypeIO.ListIndex = sTimeWork.usIOType
        
        'bloc
        Me.cbBloc.ListIndex = iBlocIndex(sTimeWork.usIDBloc)
        
    End If
    
    bInit = False
    
    'modalite de la fenetre
    'SetWindowPosTOPMOST Me.hWnd
    
    'si modif interdite
    If sCommonWork.bCancel = True Then
        Me.CmdOK.Enabled = False
    End If
    
End Sub

Private Sub Form_Unload(Cancel As Integer)
'Dim sTemp As S_IHM_DATE

    If bOK = False Then
        'pas d'enregistrement a faire
        sCommonWork.bCancel = True
        'apres le 1er enregistrement, ce n'est plus un nouvel enregistrement (fenetre conserve les donnees)
        sCommonWork.bNew = False
        
        '"memset" de la struct
        'DefaultTimeStruct sTemp
        'sTimeWork = sTemp
    End If

End Sub

'Private Sub DefaultTimeStruct(sStruct As DEVIO_DATE_IHM)
Private Sub DefaultTimeStruct(sStruct As S_IHM_DATE)

    'sStruct.usIDDatation
    'sStruct.usIDEq
    sStruct.szAdresseAnnee = ADR_TIME
    sStruct.szAdresseHeure = ADR_TIME
    sStruct.szAdresseJour = ADR_TIME
    sStruct.szAdresseMinute = ADR_TIME
    sStruct.szAdresseMois = ADR_TIME
    sStruct.szAdresseNumJour = ADR_TIME
    sStruct.szAdresseNumSemaine = ADR_TIME
    sStruct.szAdresseSeconde = ADR_TIME
    sStruct.szParameter = ""
    sStruct.usPriorite = 0

End Sub

Private Sub InitComboBloc(iTypeIO As Integer)
Dim iIndex As Integer
Dim bAdd As Boolean
Dim iIndice As Integer
Dim iMemoID As Integer
Dim iIndexSelection As Integer

    'init
    bAdd = False
    iIndice = 1
    iIndexSelection = COMBO_NO_BLOC
    
    'memo pour eventuelle reselection
    If bInit = False Then
        iMemoID = iBlocId(Me.cbBloc.ListIndex)
    End If
    
    Me.cbBloc.Clear
    
    ReDim iBlocId(1)
    ReDim iBlocIndex(1)
    ReDim ulBlocPeriode(1)
    
    Me.cbBloc.AddItem DllLoadResString(1019), COMBO_NO_BLOC
    iBlocId(COMBO_NO_BLOC) = COMBO_NO_BLOC
    iBlocIndex(COMBO_NO_BLOC) = COMBO_NO_BLOC
    ulBlocPeriode(COMBO_NO_BLOC) = INIT_NULL_VALUE
    
    If sTimeWork.usNumberBloc > 0 Then
        ReDim Preserve iBlocId(sTimeWork.usNumberBloc)
        'ReDim Preserve iBlocIndex(GetMaxBlocId(sTimeWork))
        ReDim Preserve iBlocIndex(sTimeWork.usMaxBlocId)
        ReDim Preserve ulBlocPeriode(sTimeWork.usNumberBloc)
        
        For iIndex = 1 To sTimeWork.usNumberBloc
            Select Case Me.cbTypeIO.ListIndex
            Case COMBO_NO_SELECTION
                'exit for
                Exit For
            Case TYPE_E
                'E et ES
                If sTimeWork.sBlocSelectionIHM(iIndex - 1).usIOType = TYPE_E _
                Or sTimeWork.sBlocSelectionIHM(iIndex - 1).usIOType = TYPE_ES Then
                    bAdd = True
                End If
                
            Case TYPE_S
                'S et ES
                If sTimeWork.sBlocSelectionIHM(iIndex - 1).usIOType = TYPE_S _
                Or sTimeWork.sBlocSelectionIHM(iIndex - 1).usIOType = TYPE_ES Then
                    bAdd = True
                End If
            
            Case TYPE_ES
                'ES
                bAdd = True
                
            End Select
            
            If bAdd = True Then
                Me.cbBloc.AddItem sTimeWork.sBlocSelectionIHM(iIndex - 1).szMnemo, iIndice
                iBlocId(iIndice) = sTimeWork.sBlocSelectionIHM(iIndex - 1).usID
                iBlocIndex(sTimeWork.sBlocSelectionIHM(iIndex - 1).usID) = iIndice
                ulBlocPeriode(iIndice) = sTimeWork.sBlocSelectionIHM(iIndex - 1).ulPeriode
                
                If iMemoID = sTimeWork.sBlocSelectionIHM(iIndex - 1).usID Then
                    iIndexSelection = iIndice
                End If
                
                're init
                bAdd = False
                iIndice = iIndice + 1
            End If
            
        Next iIndex
        
        Me.cbBloc.ListIndex = iIndexSelection
        
    End If
    
End Sub

Private Function CheckTime() As Boolean
Dim szMessage As String

    'init
    CheckTime = True
    szMessage = ""
    
    'verification
    If Me.TextMnemo.Text = "" Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1106)
    End If
    
    If Me.cbTypeIO.ListIndex = COMBO_NO_SELECTION Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1107)
    End If
    
    If CheckDecimalText(Me.TextPeriode.Text) = False Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1108)
    Else
        Me.TextPeriode.Text = CLng(Me.TextPeriode.Text)
    End If
    
    'affichage message d'erreur + retour
    If szMessage <> "" Then
        MsgBox szMessage, vbExclamation, DllLoadResString(1109)
        CheckTime = False
    End If
    
End Function
