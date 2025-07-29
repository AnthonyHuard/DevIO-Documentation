VERSION 5.00
Begin VB.Form FormDevioWitNetTime 
   BorderStyle     =   1  'Fixed Single
   Caption         =   "FormDevioWitNetTime"
   ClientHeight    =   2655
   ClientLeft      =   45
   ClientTop       =   435
   ClientWidth     =   7575
   Icon            =   "FormDevioWitNetTime.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   ScaleHeight     =   2655
   ScaleWidth      =   7575
   StartUpPosition =   1  'CenterOwner
   Tag             =   "1100"
   Begin VB.CommandButton CmdOK 
      Caption         =   ".Valider"
      Height          =   375
      Left            =   4440
      TabIndex        =   11
      Tag             =   "2"
      Top             =   2160
      Width           =   1335
   End
   Begin VB.ComboBox cbTypeIO 
      Height          =   315
      Left            =   6000
      Style           =   2  'Dropdown List
      TabIndex        =   9
      Top             =   360
      Width           =   1335
   End
   Begin VB.TextBox TextPeriode 
      Alignment       =   1  'Right Justify
      Height          =   285
      Left            =   1440
      TabIndex        =   7
      Text            =   "TextPeriode"
      Top             =   1320
      Width           =   735
   End
   Begin VB.TextBox TextMnemo 
      Height          =   285
      Left            =   1440
      TabIndex        =   5
      Text            =   "TextMnemo"
      Top             =   360
      Width           =   3495
   End
   Begin VB.CommandButton CmdMore 
      Caption         =   ".Avancé..."
      Height          =   375
      Left            =   2880
      TabIndex        =   3
      Tag             =   "99"
      Top             =   2160
      Width           =   1335
   End
   Begin VB.TextBox TextDescription 
      Height          =   285
      Left            =   1440
      TabIndex        =   2
      Text            =   "TextDescription"
      Top             =   840
      Width           =   5895
   End
   Begin VB.CommandButton CmdClose 
      Cancel          =   -1  'True
      Caption         =   ".Fermer"
      Height          =   375
      Left            =   6000
      TabIndex        =   0
      Tag             =   "3"
      Top             =   2160
      Width           =   1335
   End
   Begin VB.Image Image1 
      Height          =   570
      Left            =   120
      Picture         =   "FormDevioWitNetTime.frx":0442
      Stretch         =   -1  'True
      Top             =   1920
      Width           =   735
   End
   Begin VB.Line Line1 
      X1              =   120
      X2              =   7440
      Y1              =   1920
      Y2              =   1920
   End
   Begin VB.Label Label10 
      Caption         =   "Type ES.:."
      Height          =   255
      Left            =   5160
      TabIndex        =   10
      Tag             =   "1103"
      Top             =   360
      Width           =   855
   End
   Begin VB.Label Label6 
      Caption         =   " (ms)"
      Height          =   255
      Left            =   2160
      TabIndex        =   8
      Top             =   1440
      Width           =   375
   End
   Begin VB.Label Label4 
      Caption         =   "Périodicité.:."
      Height          =   255
      Left            =   240
      TabIndex        =   6
      Tag             =   "1104"
      Top             =   1320
      Width           =   975
   End
   Begin VB.Label Label8 
      Caption         =   "Mnémonique.:."
      Height          =   255
      Left            =   240
      TabIndex        =   4
      Tag             =   "1101"
      Top             =   360
      Width           =   1095
   End
   Begin VB.Label Label7 
      Caption         =   "Description.:."
      Height          =   255
      Left            =   240
      TabIndex        =   1
      Tag             =   "1102"
      Top             =   840
      Width           =   1095
   End
End
Attribute VB_Name = "FormDevioWitNetTime"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Dim bOK As Boolean

Dim bInit As Boolean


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
    
    'tabulations: ordonancement dans le meme ordre que les lignes
    Me.TextMnemo.TabIndex = LoadTabIndex(G_iTab, True)
    Me.cbTypeIO.TabIndex = LoadTabIndex(G_iTab)
    Me.TextDescription.TabIndex = LoadTabIndex(G_iTab)
    Me.TextPeriode.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdMore.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdOK.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdClose.TabIndex = LoadTabIndex(G_iTab)
    
    'tailles maxi
    Me.TextDescription.MaxLength = DEVIO_LEN_OBJECT_DESCRIPTION
    Me.TextMnemo.MaxLength = DEVIO_LEN_OBJECT_NAME
    Me.TextPeriode.MaxLength = DEVIO_LEN_PERIODE
    
    'Type IO
    LoadComboIO Me.cbTypeIO
    
    'initialisation des donnees
    If sCommonWork.bNew = True Then
        Me.TextDescription.Text = ""
        Me.TextMnemo.Text = ""
        Me.TextPeriode.Text = INIT_NULL_VALUE
    Else
        Me.TextDescription.Text = sTimeWork.szDescription
        Me.TextMnemo.Text = sTimeWork.szNom
        Me.TextPeriode.Text = sTimeWork.ulPeriode
        Me.cbTypeIO.ListIndex = sTimeWork.usIOType
    End If
    
    bInit = False
    
    'si modif interdite
    If sCommonWork.bCancel = True Then
        Me.CmdOK.Enabled = False
    End If
    
End Sub

Private Sub Form_Unload(Cancel As Integer)

    If bOK = False Then
        'pas d'enregistrement a faire
        sCommonWork.bCancel = True
        'apres le 1er enregistrement, ce n'est plus un nouvel enregistrement (fenetre conserve les donnees)
        sCommonWork.bNew = False
    End If

End Sub

Private Sub DefaultTimeStruct(sStruct As S_IHM_DATE)

    'sStruct.usIDDatation
    'sStruct.usIDEq
    sStruct.szAdresseAnnee = WIT_ADR_DATE_ANNEE
    sStruct.szAdresseHeure = WIT_ADR_DATE_HEURE
    sStruct.szAdresseJour = WIT_ADR_DATE_JOUR
    sStruct.szAdresseMinute = WIT_ADR_DATE_MINUTE
    sStruct.szAdresseMois = WIT_ADR_DATE_MOIS
    sStruct.szAdresseNumJour = WIT_ADR_DATE
    sStruct.szAdresseNumSemaine = WIT_ADR_DATE
    sStruct.szAdresseSeconde = WIT_ADR_DATE_SECONDE
    sStruct.szParameter = ""
    sStruct.usPriorite = 0
    sStruct.usIDBloc = COMBO_NO_BLOC

End Sub

Private Function CheckTime() As Boolean
Dim szMessage As String

    'init
    CheckTime = True
    szMessage = ""
    
    'verification
    If Me.TextMnemo.Text = "" Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1111)
    End If
    
    If Me.cbTypeIO.ListIndex = COMBO_NO_SELECTION Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1112)
    End If
    
    If CheckDecimalText(Me.TextPeriode.Text) = False Then
        szMessage = szMessage & Chr(13) & DllLoadResString(1113)
    Else
        Me.TextPeriode.Text = CLng(Me.TextPeriode.Text)
    End If
    
    'affichage message d'erreur + retour
    If szMessage <> "" Then
        MsgBox szMessage, vbExclamation, DllLoadResString(1110)
        CheckTime = False
    End If
    
End Function
