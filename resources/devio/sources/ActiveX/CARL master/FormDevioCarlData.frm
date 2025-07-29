VERSION 5.00
Begin VB.Form FormDevioCarlData 
   BorderStyle     =   1  'Fixed Single
   Caption         =   "FormDevioCarlData"
   ClientHeight    =   5055
   ClientLeft      =   45
   ClientTop       =   435
   ClientWidth     =   6495
   Icon            =   "FormDevioCarlData.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   ScaleHeight     =   5055
   ScaleWidth      =   6495
   ShowInTaskbar   =   0   'False
   StartUpPosition =   1  'CenterOwner
   Tag             =   "1004"
   Begin VB.CommandButton CmdMore 
      Caption         =   ".Avancé..."
      Height          =   375
      Left            =   360
      TabIndex        =   22
      Tag             =   "99"
      Top             =   4560
      Width           =   1335
   End
   Begin VB.TextBox TextDescription 
      Height          =   285
      Left            =   360
      TabIndex        =   21
      Text            =   "TextDescription"
      Top             =   1680
      Width           =   5895
   End
   Begin VB.CommandButton CmdClose 
      Cancel          =   -1  'True
      Caption         =   ".Fermer"
      Height          =   375
      Left            =   4920
      TabIndex        =   19
      Tag             =   "3"
      Top             =   4560
      Width           =   1335
   End
   Begin VB.CommandButton CmdOK 
      Caption         =   ".Valider"
      Height          =   375
      Left            =   3360
      TabIndex        =   18
      Tag             =   "2"
      Top             =   4560
      Width           =   1335
   End
   Begin VB.OptionButton OptionMeasure 
      Caption         =   ".Mesure"
      Height          =   255
      Left            =   1920
      TabIndex        =   1
      Tag             =   "1006"
      Top             =   720
      Width           =   975
   End
   Begin VB.OptionButton OptionAlarm 
      Caption         =   ".Alarme"
      Height          =   255
      Left            =   1920
      TabIndex        =   0
      Tag             =   "1005"
      Top             =   360
      Width           =   975
   End
   Begin VB.Frame FrameAlarm 
      Caption         =   "FrameAlarm"
      Height          =   2055
      Left            =   240
      TabIndex        =   3
      Tag             =   "1008"
      Top             =   2160
      Visible         =   0   'False
      Width           =   6135
      Begin VB.TextBox TextPointAlarm 
         Height          =   285
         Left            =   2160
         TabIndex        =   9
         Text            =   "TextPointAlarm"
         Top             =   480
         Width           =   3495
      End
      Begin VB.TextBox TextCodeAlarm 
         Height          =   285
         Left            =   2160
         TabIndex        =   7
         Text            =   "TextCodeAlarm"
         Top             =   1440
         Width           =   3495
      End
      Begin VB.TextBox TextMatricule 
         Height          =   285
         Left            =   2160
         TabIndex        =   6
         Text            =   "TextMatricule"
         Top             =   960
         Width           =   3495
      End
      Begin VB.Label Label4 
         Caption         =   "Code point principal.:."
         Height          =   255
         Left            =   360
         TabIndex        =   8
         Tag             =   "1012"
         Top             =   480
         Width           =   1695
      End
      Begin VB.Label Label3 
         Caption         =   "Code de l'alarme.:."
         Height          =   255
         Left            =   360
         TabIndex        =   5
         Tag             =   "1014"
         Top             =   1440
         Width           =   1695
      End
      Begin VB.Label Label2 
         Caption         =   "Matricule.:."
         Height          =   255
         Left            =   360
         TabIndex        =   4
         Tag             =   "1013"
         Top             =   960
         Width           =   1695
      End
   End
   Begin VB.Frame FrameData 
      Height          =   2055
      Left            =   240
      TabIndex        =   23
      Top             =   2160
      Width           =   6135
   End
   Begin VB.Frame FrameMeasure 
      Caption         =   "FrameMeasure"
      Height          =   2055
      Left            =   240
      TabIndex        =   10
      Tag             =   "1009"
      Top             =   2160
      Visible         =   0   'False
      Width           =   6135
      Begin VB.CheckBox CheckLinks 
         Caption         =   ".Mise à jour des liens"
         Height          =   255
         Left            =   3120
         TabIndex        =   17
         Tag             =   "1018"
         Top             =   1440
         Width           =   2175
      End
      Begin VB.CheckBox CheckCorrection 
         Caption         =   ".Mouvement de correction"
         Height          =   255
         Left            =   360
         TabIndex        =   16
         Tag             =   "1017"
         Top             =   1440
         Width           =   2175
      End
      Begin VB.OptionButton OptionVariation 
         Caption         =   ".En variation"
         Height          =   255
         Left            =   3720
         TabIndex        =   15
         Tag             =   "1016"
         Top             =   960
         Width           =   1455
      End
      Begin VB.OptionButton OptionValue 
         Caption         =   ".En valeur"
         Height          =   255
         Left            =   2160
         TabIndex        =   14
         Tag             =   "1015"
         Top             =   960
         Width           =   1215
      End
      Begin VB.TextBox TextPointMeasure 
         Height          =   285
         Left            =   2160
         TabIndex        =   12
         Text            =   "TextPointMeasure"
         Top             =   480
         Width           =   3495
      End
      Begin VB.Label Label6 
         Caption         =   "Type de mesure.:."
         Height          =   255
         Left            =   360
         TabIndex        =   13
         Tag             =   "1011"
         Top             =   960
         Width           =   1695
      End
      Begin VB.Label Label5 
         Caption         =   "Code point de mesure.:."
         Height          =   255
         Left            =   360
         TabIndex        =   11
         Tag             =   "1010"
         Top             =   480
         Width           =   1695
      End
   End
   Begin VB.Line Line1 
      X1              =   120
      X2              =   6360
      Y1              =   4440
      Y2              =   4440
   End
   Begin VB.Label Label7 
      Caption         =   "Description.:."
      Height          =   255
      Left            =   240
      TabIndex        =   20
      Top             =   1320
      Width           =   975
   End
   Begin VB.Image Image1 
      Height          =   1365
      Left            =   4200
      Picture         =   "FormDevioCarlData.frx":014A
      Top             =   0
      Width           =   2220
   End
   Begin VB.Label Label1 
      Caption         =   "Type de donnée.:."
      Height          =   255
      Left            =   240
      TabIndex        =   2
      Tag             =   "1007"
      Top             =   360
      Width           =   1335
   End
End
Attribute VB_Name = "FormDevioCarlData"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Dim bOK As Boolean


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

Private Sub CmdOK_Click()
        
    'verification des données
    If CheckData = True Then
        'renseignement struct
        
        'enregistrement a faire
        sCommonWork.bCancel = False
        'apres le 1er enregistrement, ce n'est plus un nouvel enregistrement (fenetre conserve les donnees)
        sCommonWork.bNew = False
        
        'struct de donnees
        sDataWork.szDescription = Me.TextDescription.Text
        
        If Me.OptionAlarm.Value = True Then
            sDataWork.usTypeDonnees = DEVIO_DATA_BOOL
            'sDataWork.szNom = DEF_MNEMO_ALARM & Me.TextPointAlarm.Text
            'sDataWork.szAdresse = Me.TextMatricule.Text
            'sDataWork.szParameter = Me.TextCodeAlarm.Text
            sDataWork.szNom = DEF_MNEMO_ALARM & CheckMnemoCarl(Me.TextPointAlarm.Text)
            sDataWork.szAdresse = Me.TextPointAlarm.Text
            sDataWork.szParameter = Me.TextMatricule.Text & CH_SEP & Me.TextCodeAlarm.Text
        Else
            sDataWork.usTypeDonnees = DEVIO_DATA_DOUBLE
            'sDataWork.szNom = DEF_MNEMO_MEASURE & Me.TextPointMeasure.Text
            sDataWork.szNom = DEF_MNEMO_MEASURE & CheckMnemoCarl(Me.TextPointMeasure.Text)
            
            If Me.OptionValue.Value = True Then
                'sDataWork.szAdresse = MEASURE_VALUE
                sDataWork.szAdresse = Me.TextPointMeasure.Text
                sDataWork.szParameter = MEASURE_VALUE
            Else
                'sDataWork.szAdresse = MEASURE_VARIATION
                sDataWork.szAdresse = Me.TextPointMeasure.Text
                sDataWork.szParameter = MEASURE_VARIATION
            End If
            
            If Me.CheckCorrection.Value = Unchecked Then
                If Me.CheckLinks.Value = Unchecked Then
                    'sDataWork.szParameter = NO_CORRECTION_AND_NO_LINK
                    sDataWork.szParameter = sDataWork.szParameter & CH_SEP & NO_CORRECTION_AND_NO_LINK
                Else
                    'sDataWork.szParameter = NO_CORRECTION_AND_LINK
                    sDataWork.szParameter = sDataWork.szParameter & CH_SEP & NO_CORRECTION_AND_LINK
                End If
            Else
                If Me.CheckLinks.Value = Unchecked Then
                    'sDataWork.szParameter = NO_CORRECTION_AND_LINK
                    sDataWork.szParameter = sDataWork.szParameter & CH_SEP & NO_CORRECTION_AND_LINK
                Else
                    'sDataWork.szParameter = CORRECTION_AND_LINK
                    sDataWork.szParameter = sDataWork.szParameter & CH_SEP & CORRECTION_AND_LINK
                End If
            End If
            
        End If
        
        'donnees par defaut
        DefaultDataStruct sDataWork
        
        'positionne la validation
        bOK = True
        
        'ferme fenetre
        Unload Me
    End If
    
End Sub

Private Sub Form_KeyDown(KeyCode As Integer, Shift As Integer)

    If KeyCode = vbKeyEscape Then
        CmdClose_Click
    ElseIf KeyCode = vbKeyReturn Then
        CmdOK_Click
    End If

End Sub

Private Sub Form_Load()
Dim szMatriculeAlarm As String
Dim szCodeAlarm As String

    'libelles
    DllLoadResStrings Me
    
    'init
    bOK = False
    
    'tabulations: ordonancement dans le meme ordre que les lignes
    Me.TextPointAlarm.TabIndex = LoadTabIndex(G_iTab, True)
    Me.TextMatricule.TabIndex = LoadTabIndex(G_iTab)
    Me.TextCodeAlarm.TabIndex = LoadTabIndex(G_iTab)
    Me.TextPointMeasure.TabIndex = LoadTabIndex(G_iTab)
    Me.OptionValue.TabIndex = LoadTabIndex(G_iTab)
    Me.OptionVariation.TabIndex = LoadTabIndex(G_iTab)
    Me.CheckCorrection.TabIndex = LoadTabIndex(G_iTab)
    Me.CheckLinks.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdMore.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdOK.TabIndex = LoadTabIndex(G_iTab)
    Me.CmdClose.TabIndex = LoadTabIndex(G_iTab)
    Me.OptionAlarm.TabIndex = LoadTabIndex(G_iTab)
    Me.OptionMeasure.TabIndex = LoadTabIndex(G_iTab)
    
    Me.TextPointAlarm.TabStop = False
    Me.TextMatricule.TabStop = False
    Me.TextCodeAlarm.TabStop = False
    Me.TextPointMeasure.TabStop = False
    Me.OptionValue.TabStop = False
    Me.OptionVariation.TabStop = False
    Me.CheckCorrection.TabStop = False
    Me.CheckLinks.TabStop = False
    
    'tailles maxi
    Me.TextDescription.MaxLength = DEVIO_LEN_OBJECT_DESCRIPTION
    Me.TextPointAlarm.MaxLength = LEN_POINT
    Me.TextMatricule.MaxLength = LEN_MATRICULE
    Me.TextCodeAlarm.MaxLength = LEN_CODE_ALARM
    Me.TextPointMeasure.MaxLength = LEN_POINT
    
    'initialisation des donnees
    If sCommonWork.bNew = True Then
        Me.OptionAlarm.Value = False
        Me.OptionMeasure.Value = False
        Me.TextDescription.Text = ""
        Me.TextPointAlarm.Text = ""
        Me.TextMatricule.Text = ""
        Me.TextCodeAlarm.Text = ""
        Me.TextPointMeasure.Text = ""
        Me.OptionValue.Value = False
        Me.OptionVariation.Value = False
        Me.CheckCorrection.Value = Unchecked
        Me.CheckLinks.Value = Unchecked
    Else
        Me.TextDescription.Text = sDataWork.szDescription
        
        If sDataWork.usTypeDonnees = DEVIO_DATA_BOOL Then
            Me.OptionAlarm.Value = True
            
            'frame alarme
            'Me.TextPointAlarm.Text = Mid(sDataWork.szNom, Len(DEF_MNEMO_ALARM) + 1)
            'Me.TextMatricule.Text = sDataWork.szAdresse
            'Me.TextCodeAlarm.Text = sDataWork.szParameter
            GetAlarmParameter sDataWork.szParameter, szMatriculeAlarm, szCodeAlarm
            Me.TextMatricule.Text = szMatriculeAlarm
            Me.TextCodeAlarm.Text = szCodeAlarm
            
            'frame mesure
            'Me.TextPointMeasure.Text = Mid(sDataWork.szNom, Len(DEF_MNEMO_ALARM) + 1)
            Me.OptionValue.Value = False
            Me.OptionVariation.Value = False
            Me.CheckCorrection.Value = Unchecked
            Me.CheckLinks.Value = Unchecked
        Else
            Me.OptionMeasure.Value = True
            
            'frame mesure
            'Me.TextPointMeasure.Text = Mid(sDataWork.szNom, Len(DEF_MNEMO_MEASURE) + 1)
            
            'If sDataWork.szAdresse = MEASURE_VALUE Then
            If Mid(sDataWork.szParameter, 1, 1) = MEASURE_VALUE Then
                Me.OptionValue.Value = True
            Else
                Me.OptionVariation.Value = True
            End If
            
            'Select Case CInt(sDataWork.szParameter)
            Select Case CInt(Mid(sDataWork.szParameter, POS_LINK_CORRECTION, 2))
            Case CInt(NO_CORRECTION_AND_NO_LINK)
                Me.CheckCorrection.Value = Unchecked
                Me.CheckLinks.Value = Unchecked
                
            Case CInt(NO_CORRECTION_AND_LINK)
                Me.CheckCorrection.Value = Unchecked
                Me.CheckLinks.Value = Checked
                
            Case CInt(CORRECTION_AND_NO_LINK)
                Me.CheckCorrection.Value = Checked
                Me.CheckLinks.Value = Unchecked
                
            Case CInt(CORRECTION_AND_LINK)
                Me.CheckCorrection.Value = Checked
                Me.CheckLinks.Value = Checked
                
            End Select
            
            'frame alarme
            'Me.TextPointAlarm.Text = Mid(sDataWork.szNom, Len(DEF_MNEMO_MEASURE) + 1)
            Me.TextMatricule.Text = ""
            Me.TextCodeAlarm.Text = ""
        End If
        
        Me.TextPointAlarm.Text = sDataWork.szAdresse
        Me.TextPointMeasure.Text = sDataWork.szAdresse
        
    End If
    
    'modalite de la fenetre
    SetWindowPosTOPMOST Me.hWnd
    
    'si modif interdite
    If sCommonWork.bCancel = True Then
        Me.CmdOK.Enabled = False
    End If
    
End Sub

Private Sub Form_Unload(Cancel As Integer)
'Dim sTemp As DEVIO_DATA_IHM

    If bOK = False Then
        'pas d'enregistrement a faire
        sCommonWork.bCancel = True
        'apres le 1er enregistrement, ce n'est plus un nouvel enregistrement (fenetre conserve les donnees)
        sCommonWork.bNew = False
        
        '"memset" de la struct
        'DefaultDataStruct sTemp
        'sDataWork = sTemp
    End If

End Sub

Private Sub OptionAlarm_Click()
    
    If Me.OptionAlarm.Value = True Then
        Me.FrameData.Visible = False
        Me.FrameMeasure.Visible = False
        Me.FrameAlarm.Visible = True
        
        'tabulations
        Me.TextPointAlarm.TabStop = True
        Me.TextMatricule.TabStop = True
        Me.TextCodeAlarm.TabStop = True
    
        Me.TextPointMeasure.TabStop = False
        Me.OptionValue.TabStop = False
        Me.OptionVariation.TabStop = False
        Me.CheckCorrection.TabStop = False
        Me.CheckLinks.TabStop = False
    Else
        Me.FrameAlarm.Visible = False
    End If
    
End Sub

Private Sub OptionMeasure_Click()

    If Me.OptionMeasure.Value = True Then
        Me.FrameData.Visible = False
        Me.FrameAlarm.Visible = False
        Me.FrameMeasure.Visible = True
        
        'tabulations
        Me.TextPointAlarm.TabStop = False
        Me.TextMatricule.TabStop = False
        Me.TextCodeAlarm.TabStop = False
        
        Me.TextPointMeasure.TabStop = True
        Me.OptionValue.TabStop = True
        Me.OptionVariation.TabStop = True
        Me.CheckCorrection.TabStop = True
        Me.CheckLinks.TabStop = True
    Else
        Me.FrameMeasure.Visible = False
    End If
    
End Sub


Private Function CheckData() As Boolean

    'init
    CheckData = True
    
    If Me.OptionAlarm.Value = True Then
        If Me.TextPointAlarm.Text = "" Or Me.TextMatricule.Text = "" Or Me.TextCodeAlarm.Text = "" Then
            CheckData = False
            MsgBox DllLoadResString(1019), vbExclamation, "Error"
        End If
        
    ElseIf Me.OptionMeasure.Value = True Then
        If Me.TextPointMeasure.Text = "" Or (Me.OptionValue.Value = False And Me.OptionVariation.Value = False) Then
            CheckData = False
            MsgBox DllLoadResString(1020), vbExclamation, "Error"
        End If
    Else
        CheckData = False
        MsgBox DllLoadResString(1021), vbExclamation, "Error"
    End If

End Function

'Private Sub DefaultDataStruct(sStruct As DEVIO_DATA_IHM)
Private Sub DefaultDataStruct(sStruct As S_IHM_DATA)

    'sStruct.usIDDonnees
    'sStruct.usIDEq
    sStruct.fDelta = 0
    sStruct.ulPeriode = 0
    sStruct.usIDBloc = 0
    sStruct.usIOType = TYPE_S
    sStruct.usNbElt = 1
    sStruct.usPriorite = 0
    sStruct.szEquationInput = ""
    sStruct.szEquationOutput = ""
    
End Sub

Private Sub GetAlarmParameter(szParameter As String, szMatricule As String, szCode As String)
Dim c As String
Dim iIndex As Integer

    'init
    szMatricule = ""
    szCode = ""

    For iIndex = 1 To Len(szParameter)
        c = Mid(szParameter, iIndex, 1)
        
        If c = CH_SEP Then
            'sortie
            Exit For
        End If
    Next iIndex
    
    'caractere separateur trouve
    If iIndex < Len(szParameter) Then
        szMatricule = Mid(szParameter, 1, iIndex - 1)
        szCode = Mid(szParameter, iIndex + 1)
    End If
    
End Sub

