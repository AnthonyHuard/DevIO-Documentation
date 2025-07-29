VERSION 5.00
Object = "{F9043C88-F6F2-101A-A3C9-08002B2F49FB}#1.2#0"; "COMDLG32.OCX"
Begin VB.Form frmTask 
   BorderStyle     =   3  'Fixed Dialog
   Caption         =   "Form1"
   ClientHeight    =   6135
   ClientLeft      =   2145
   ClientTop       =   510
   ClientWidth     =   8655
   FillColor       =   &H00808080&
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   6135
   ScaleWidth      =   8655
   ShowInTaskbar   =   0   'False
   StartUpPosition =   1  'CenterOwner
   Tag             =   "5259"
   WhatsThisHelp   =   -1  'True
   Begin VB.CommandButton CmdParam 
      Caption         =   "CmdParam"
      Height          =   315
      Left            =   6840
      TabIndex        =   25
      Top             =   1320
      Visible         =   0   'False
      Width           =   1455
   End
   Begin VB.CommandButton CmdSchedule 
      Caption         =   "Planification"
      Height          =   315
      Left            =   5160
      TabIndex        =   24
      Top             =   1320
      Width           =   1455
   End
   Begin VB.ComboBox ComboType 
      Height          =   315
      Left            =   2040
      Style           =   2  'Dropdown List
      TabIndex        =   22
      Top             =   1320
      Width           =   1695
   End
   Begin MSComDlg.CommonDialog dlgCommonDialog 
      Left            =   5040
      Top             =   135
      _ExtentX        =   847
      _ExtentY        =   847
      _Version        =   393216
   End
   Begin VB.Frame Frame1 
      Caption         =   "Frame1"
      Height          =   1215
      Left            =   240
      TabIndex        =   11
      Top             =   6270
      Width           =   8175
      Begin VB.CheckBox Check4 
         Caption         =   "Check4"
         Height          =   375
         Left            =   6600
         TabIndex        =   20
         Top             =   480
         Width           =   1455
      End
      Begin VB.TextBox chValeurDem 
         BackColor       =   &H80000003&
         Height          =   285
         Left            =   6720
         TabIndex        =   19
         Top             =   480
         Width           =   1095
      End
      Begin VB.CheckBox Check3 
         Caption         =   "Check3"
         Height          =   375
         Left            =   4760
         TabIndex        =   18
         Top             =   480
         Width           =   1455
      End
      Begin VB.CheckBox Check2 
         Caption         =   "Check2"
         Height          =   375
         Left            =   2800
         TabIndex        =   17
         Top             =   480
         Width           =   1455
      End
      Begin VB.CheckBox Check1 
         Caption         =   "Check1"
         Height          =   375
         Left            =   840
         TabIndex        =   16
         Top             =   480
         Width           =   1455
      End
      Begin VB.TextBox ChValeurEvt 
         BackColor       =   &H00C0C0C0&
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
         Left            =   6720
         TabIndex        =   15
         Top             =   480
         Width           =   1095
      End
      Begin VB.OptionButton Option3 
         Caption         =   "Option3"
         Height          =   375
         Left            =   4560
         TabIndex        =   14
         Top             =   480
         Width           =   1815
      End
      Begin VB.OptionButton Option2 
         Caption         =   "Option2"
         Height          =   375
         Left            =   2580
         TabIndex        =   13
         Top             =   480
         Width           =   1455
      End
      Begin VB.OptionButton Option1 
         Caption         =   "Option1"
         Height          =   375
         Left            =   600
         TabIndex        =   12
         Top             =   480
         Width           =   1455
      End
   End
   Begin VB.CommandButton BtDemarrage 
      Caption         =   "dem"
      Height          =   375
      Left            =   6720
      TabIndex        =   8
      Tag             =   "5013"
      Top             =   4800
      Width           =   1455
   End
   Begin VB.CommandButton BtEvt 
      Caption         =   "evt"
      Height          =   375
      Left            =   5160
      TabIndex        =   7
      Tag             =   "5012"
      Top             =   4800
      Width           =   1455
   End
   Begin VB.CommandButton BtDoc 
      BackColor       =   &H00C0C0C0&
      Caption         =   "doc"
      Height          =   375
      Left            =   480
      TabIndex        =   4
      Tag             =   "5014"
      Top             =   4800
      Width           =   1455
   End
   Begin VB.CommandButton BtInterv 
      Caption         =   "interv"
      Height          =   375
      Left            =   2040
      TabIndex        =   5
      Tag             =   "5015"
      Top             =   4800
      Width           =   1455
   End
   Begin VB.CommandButton BtAbonne 
      Caption         =   "abonne"
      Height          =   375
      Left            =   3600
      TabIndex        =   6
      Tag             =   "5011"
      Top             =   4800
      Width           =   1455
   End
   Begin VB.CommandButton BtValider 
      Caption         =   "Valider"
      Height          =   375
      Left            =   5145
      TabIndex        =   2
      Tag             =   "5017"
      Top             =   5430
      Width           =   1455
   End
   Begin VB.CommandButton BtAnnuler 
      BackColor       =   &H00C0C0C0&
      Caption         =   "Annuler"
      DownPicture     =   "frmTask.frx":0000
      Height          =   375
      Left            =   6720
      TabIndex        =   3
      Tag             =   "5018"
      Top             =   5430
      Width           =   1455
   End
   Begin VB.TextBox ChDescription 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   2040
      TabIndex        =   1
      Top             =   840
      Width           =   5895
   End
   Begin VB.TextBox ChMnemo 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   2040
      TabIndex        =   0
      Top             =   360
      Width           =   2655
   End
   Begin VB.Frame FrameParam 
      Caption         =   "Paramètres"
      Height          =   2295
      Left            =   240
      TabIndex        =   21
      Tag             =   "5009"
      Top             =   1920
      Width           =   8175
      Begin VB.CommandButton BtCheminexe 
         Caption         =   "..."
         Enabled         =   0   'False
         Height          =   255
         Left            =   7320
         TabIndex        =   33
         Top             =   1800
         Width           =   450
      End
      Begin VB.TextBox chCheminExe 
         Enabled         =   0   'False
         Height          =   300
         Left            =   1800
         TabIndex        =   32
         Top             =   1800
         Width           =   5415
      End
      Begin VB.TextBox chArg 
         Enabled         =   0   'False
         Height          =   300
         Left            =   1800
         TabIndex        =   31
         Top             =   1335
         Width           =   5415
      End
      Begin VB.CommandButton BtChemin 
         Caption         =   "..."
         Enabled         =   0   'False
         Height          =   255
         Left            =   7320
         TabIndex        =   30
         Top             =   840
         Width           =   450
      End
      Begin VB.TextBox chFichier 
         Enabled         =   0   'False
         Height          =   300
         Left            =   1800
         TabIndex        =   29
         Top             =   840
         Width           =   5415
      End
      Begin VB.CheckBox CheckSynchrone 
         Alignment       =   1  'Right Justify
         Caption         =   "Synchronous.mode"
         Enabled         =   0   'False
         Height          =   270
         Left            =   5880
         TabIndex        =   28
         Tag             =   "5258"
         Top             =   360
         Width           =   1815
      End
      Begin VB.ComboBox ComboScript 
         Enabled         =   0   'False
         Height          =   315
         Left            =   1800
         Style           =   2  'Dropdown List
         TabIndex        =   26
         Top             =   360
         Width           =   3120
      End
      Begin VB.Label LabelPath 
         Caption         =   "Chemin d'execution"
         Enabled         =   0   'False
         Height          =   255
         Left            =   240
         TabIndex        =   36
         Tag             =   "5429"
         Top             =   1830
         Width           =   1455
      End
      Begin VB.Label LabelArg 
         Caption         =   "Arguments"
         Enabled         =   0   'False
         Height          =   255
         Left            =   240
         TabIndex        =   35
         Tag             =   "5040"
         Top             =   1365
         Width           =   1455
      End
      Begin VB.Label LabelFile 
         Caption         =   "Fichier"
         Enabled         =   0   'False
         Height          =   300
         Left            =   240
         TabIndex        =   34
         Tag             =   "5443"
         Top             =   870
         Width           =   1455
      End
      Begin VB.Label LabelScript 
         Caption         =   "Script"
         Enabled         =   0   'False
         Height          =   300
         Left            =   240
         TabIndex        =   27
         Tag             =   "5254"
         Top             =   360
         Width           =   1455
      End
   End
   Begin VB.Label Label6 
      Caption         =   "Type : "
      Height          =   255
      Left            =   360
      TabIndex        =   23
      Tag             =   "5010"
      Top             =   1320
      Width           =   1455
   End
   Begin VB.Label LabMnemo 
      Caption         =   "Label1"
      Height          =   255
      Left            =   360
      TabIndex        =   9
      Tag             =   "5006"
      Top             =   360
      Width           =   1455
   End
   Begin VB.Line Line5 
      BorderWidth     =   2
      X1              =   480
      X2              =   5160
      Y1              =   5790
      Y2              =   5790
   End
   Begin VB.Line Line1 
      BorderColor     =   &H00E0E0E0&
      X1              =   240
      X2              =   8400
      Y1              =   5910
      Y2              =   5910
   End
   Begin VB.Line Line4 
      BorderColor     =   &H00E0E0E0&
      X1              =   8400
      X2              =   8400
      Y1              =   4590
      Y2              =   5910
   End
   Begin VB.Line Line3 
      BorderColor     =   &H00808080&
      X1              =   240
      X2              =   240
      Y1              =   4590
      Y2              =   5910
   End
   Begin VB.Line Line2 
      BorderColor     =   &H00808080&
      X1              =   240
      X2              =   8400
      Y1              =   4590
      Y2              =   4590
   End
   Begin VB.Label LabDescription 
      Caption         =   "Label1"
      Height          =   255
      Left            =   360
      TabIndex        =   10
      Tag             =   "5007"
      Top             =   840
      Width           =   1455
   End
   Begin VB.Shape Shape1 
      BackColor       =   &H0000FF00&
      BorderColor     =   &H0000FF00&
      FillColor       =   &H00E0E0E0&
      FillStyle       =   0  'Solid
      Height          =   1335
      Left            =   240
      Top             =   4590
      Width           =   8175
   End
End
Attribute VB_Name = "frmTask"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Dim M_bEvt As Boolean
Dim M_usEvt As Integer
Dim M_usDem As Integer
Dim M_dValInit As Double
Dim M_usID As Long
Dim M_Type As Integer
Dim M_TabScript() As TableType
Dim M_CptScript As Long
Dim M_bSynchrone As Boolean
Dim M_bVerifValEvt As Boolean
Dim M_bSnmpOri As Boolean
Dim M_lIdEntiteAcq As Long
Dim M_usTypeEntiteAcq As Integer
Dim M_lIdEqEntiteAcq As Long
Dim M_InfoDico As INFO_DICO


Private Sub BtAnnuler_Click()
    Unload Me
End Sub


Private Sub BtChemin_Click()
Dim sFile As String

    With dlgCommonDialog
        .DialogTitle = DllLoadResString(CLng(5041))
        .CancelError = False
        .ShowOpen
        If Len(.FileName) = 0 Then
            Exit Sub
        End If
        chFichier.Text = .FileName
    End With

End Sub

Private Sub BtCheminexe_Click()
    FrmDir.Show vbModal
    chCheminExe.Text = G_szDir
End Sub

Private Sub BtDoc_Click()
    'appel de la liste des docs de cet elts
    G_TabProjets(G_IndProjetSelect).usIDXEntite = M_usID
    FrmListeDoc.Show vbModal
End Sub

Private Sub BtEvt_Click()
    'Me.Height = 8490
    Me.Height = Me.Frame1.Top + Me.Frame1.Height + 525
    Call FctBtEvt(Me, M_usID, M_usEvt, M_bEvt, M_bVerifValEvt)
End Sub
Private Sub BtDemarrage_Click()
    'Me.Height = 8490
    Me.Height = Me.Frame1.Top + Me.Frame1.Height + 525
    Call FctBtDemarrage(Me, M_usID, M_usDem, M_dValInit, M_bEvt)
End Sub
Private Sub BtAbonne_Click()
    'Me.Height = 8490
    Me.Height = Me.Frame1.Top + Me.Frame1.Height + 525
    Call FctBtAbonne(Me)
End Sub

Private Sub BtInterv_Click()
    'appel de la liste des intervs de cet elts
    G_TabProjets(G_IndProjetSelect).usIDXEntite = M_usID
    FrmListeInterv.Show vbModal
End Sub

Private Sub BtValider_Click()
Dim chTmp As String
Dim lng As Integer
Dim MnemoVar As String
Dim TypeVar As Integer
Dim Formule As String
Dim Retour As Integer
Dim bConstuit As Boolean
Dim usIdTache As Long
Dim lNumType As Long
Dim lIDSnmp  As Long
Dim szAdrSnmp  As String
Dim bUnload As Boolean
Dim Texte As String
Dim cpt As Long

    If Me.ComboType.ListIndex <> COMBO_NO_SELECTION Then
        fMainForm.sbStatusBar.Panels(4).Visible = True
    
        bUnload = False
        
        Retour = 0
        'verifier si le champ mnemo est renseigné
        If (ChMnemo.Text <> CHAINE_VIDE) Then
            'verifier si le champ mnemo ne comporte pas de carac interdit
            chTmp = ChMnemo.Text
            lng = Len(chTmp)
            If (VerifCaracMnemo(chTmp, lng)) Then
                ' verifier que le mnemo est unique
                If (VerifMnemoUniqueBD(ChMnemo.Text, M_usID, ID_ENTITE_TACHE)) Then
                    'attention lorsque l'on cree la table dynamiquement
                    ' les champs de text ne peuvent être vide
                    'If (chDescription.Text = CHAINE_VIDE) Then
                    '    chDescription.Text = " "
                    'End If
                    'If (chFichier.Text = CHAINE_VIDE) Then
                    '    chFichier.Text = " "
                    'End If
                    
                    'si existant
                    If (M_usID > 0) Then
                        'maj de la table
                        Texte = "SELECT * FROM " & TABLE_TACHES & " WHERE " _
                                & COL_ID_TACHES & "= " & M_usID
                        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                        If cpt > 0 Then
                            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                            G_TabProjets(G_IndProjetSelect).RstProjet.Edit
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_TACHES) = ChMnemo.Text
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_TACHES) = ChDescription.Text
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_TACHES) = M_Type
                            
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_PERIODE_TACHES) = sSchedule.bPeriodic
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_ANNEEDEB_TACHES) = sSchedule.usYearStart
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_ANNEEFIN_TACHES) = sSchedule.usYearStop
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_MOISDEB_TACHES) = sSchedule.usMonthStart
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_MOISFIN_TACHES) = sSchedule.usMonthStop
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_JOURDEB_TACHES) = sSchedule.usDayStart
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_JOURFIN_TACHES) = sSchedule.usDayStop
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_HEUREDEB_TACHES) = sSchedule.usHourStart
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_HEUREFIN_TACHES) = sSchedule.usHourStop
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_MINUTEDEB_TACHES) = sSchedule.usMinuteStart
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_MINUTEFIN_TACHES) = sSchedule.usMinuteStop
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_SECONDEDEB_TACHES) = sSchedule.usSecondStart
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_SECONDEFIN_TACHES) = sSchedule.usSecondStop
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_JOURSEMDEB_TACHES) = sSchedule.usWeekDayStart
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_JOURSEMFIN_TACHES) = sSchedule.usWeekDayStop
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_GMT_TACHES) = sSchedule.iTimeZone
                            
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_TACHES) = Check1.Value
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_TACHES) = Check2.Value
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_TACHES) = Check3.Value
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_TACHES) = Check4.Value
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_TACHES) = M_usEvt
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEM_TACHES) = M_usDem
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEMVALINIT_TACHES) = M_dValInit
                            
                            If M_Type = TACHE_PROG Or M_Type = TACHE_SCRIPT Then
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_FICHIER_TACHES) = chFichier.Text
                                'If (chArg = CHAINE_VIDE) Then
                                '    chArg = CHAINE_ESPACE
                                'End If
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_SYNCHRONE_TACHES) = M_bSynchrone
                            Else
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_FICHIER_TACHES) = ""
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_SYNCHRONE_TACHES) = False
                            End If
                            
                            If M_Type = TACHE_PROG Then
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARG_TACHES) = chArg.Text
                                'If (chCheminExe = CHAINE_VIDE) Then
                                '    chCheminExe = CHAINE_ESPACE
                                'End If
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_CHEXE_TACHES) = chCheminExe.Text
                            Else
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARG_TACHES) = ""
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_CHEXE_TACHES) = ""
                            End If
                            
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDENTITE_TACHES) = M_lIdEntiteAcq
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPEENTITE_TACHES) = M_usTypeEntiteAcq
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDENTITEEQ_TACHES) = M_lIdEqEntiteAcq
                            
                            G_TabProjets(G_IndProjetSelect).RstProjet.Update
                            
                            'maj dico
                            M_InfoDico.szDescription = ChDescription.Text
                            M_InfoDico.szMnemo = ChMnemo.Text
                            M_InfoDico.bSnmp = Check4.Value
                            M_InfoDico.lNumBloc = 0
                            M_InfoDico.lNumTypeInterne = M_usID
                            Retour = MajInfoDico(M_InfoDico, False)
                            
                            bUnload = True
                            
                        End If
                        usIdTache = M_usID
                    Else
                        'recuperer le Id du dernier tache
                        'Texte = "Select * from " & TABLE_TACHES
                        'Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                        'G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                        'cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                        'If (cpt > 0) Then
                        '    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                        '    usIdTache = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_TACHES)
                        '    G_TabProjets(G_IndProjetSelect).RstProjet.Close
                        '    usIdTache = usIdTache + 1
                        'Else
                        '    usIdTache = 1
                        'End If
                        
                        usIdTache = SearchFirstFreeIndexTable(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_TACHES, COL_ID_TACHES, 1)
                        
                        'On enregistre le nouveau
                        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_TACHES)
                        G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_TACHES) = usIdTache
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_TACHES) = ChMnemo.Text
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_TACHES) = ChDescription.Text
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_TACHES) = M_Type
                        
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_PERIODE_TACHES) = sSchedule.bPeriodic
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ANNEEDEB_TACHES) = sSchedule.usYearStart
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ANNEEFIN_TACHES) = sSchedule.usYearStop
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_MOISDEB_TACHES) = sSchedule.usMonthStart
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_MOISFIN_TACHES) = sSchedule.usMonthStop
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_JOURDEB_TACHES) = sSchedule.usDayStart
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_JOURFIN_TACHES) = sSchedule.usDayStop
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_HEUREDEB_TACHES) = sSchedule.usHourStart
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_HEUREFIN_TACHES) = sSchedule.usHourStop
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_MINUTEDEB_TACHES) = sSchedule.usMinuteStart
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_MINUTEFIN_TACHES) = sSchedule.usMinuteStop
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_SECONDEDEB_TACHES) = sSchedule.usSecondStart
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_SECONDEFIN_TACHES) = sSchedule.usSecondStop
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_JOURSEMDEB_TACHES) = sSchedule.usWeekDayStart
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_JOURSEMFIN_TACHES) = sSchedule.usWeekDayStop
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_GMT_TACHES) = sSchedule.iTimeZone
                        
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_TACHES) = Check1.Value
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_TACHES) = Check2.Value
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_TACHES) = Check3.Value
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_TACHES) = Check4.Value
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_TACHES) = M_usEvt
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEM_TACHES) = M_usDem
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEMVALINIT_TACHES) = M_dValInit
                        
                        If M_Type = TACHE_PROG Or M_Type = TACHE_SCRIPT Then
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_FICHIER_TACHES) = chFichier.Text
                            'If (chArg = CHAINE_VIDE) Then
                            '    chArg = CHAINE_ESPACE
                            'End If
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_SYNCHRONE_TACHES) = M_bSynchrone
                        Else
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_FICHIER_TACHES) = ""
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_SYNCHRONE_TACHES) = False
                        End If
                        
                        If M_Type = TACHE_PROG Then
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARG_TACHES) = chArg.Text
                            'If (chCheminExe = CHAINE_VIDE) Then
                            '    chCheminExe = CHAINE_ESPACE
                            'End If
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_CHEXE_TACHES) = chCheminExe.Text
                        Else
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARG_TACHES) = ""
                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_CHEXE_TACHES) = ""
                        End If
                        
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDENTITE_TACHES) = M_lIdEntiteAcq
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPEENTITE_TACHES) = M_usTypeEntiteAcq
                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDENTITEEQ_TACHES) = M_lIdEqEntiteAcq
                        
                        'plus de creation a la volee
                        M_usID = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_TACHES)
                        bUnload = False
                        
                        'type non modifiable
                        Me.ComboType.Enabled = False
    
                        G_TabProjets(G_IndProjetSelect).RstProjet.Update
                        
                        '=========================================
                        'Maj DICO
                        M_InfoDico.bSnmp = Check4.Value
                        M_InfoDico.lNumBloc = 0
                        M_InfoDico.lNumTypeInterne = usIdTache
                        
                        M_InfoDico.szMnemo = ChMnemo.Text
                        M_InfoDico.szDescription = ChDescription.Text
                        M_InfoDico.usType = DEVIO_TASK
                        M_InfoDico.lNumEq = 0
                        If (RechercheIndiceDico(M_InfoDico)) Then
                            Retour = MajInfoDico(M_InfoDico, True)
                        Else
                            Retour = MajInfoDico(M_InfoDico, False)
                        End If
                        '=========================================
                    
                    End If
                    
                    'maj bd bin
                    Retour = MajBDBinTache(M_InfoDico)
                    
                    Call EnregTrigger(usIdTache)
                    'mise a jour de la liste view
                    G_TabProjets(G_IndProjetSelect).frmD.MajListeTaches
                    'si type snmp
                    If (Check4.Value = 1) Then
                        If (M_usID > 0) Then
                            lNumType = M_usID
                        Else
                            lNumType = usIdTache
                        End If
                        'si nouveau SNMP
                        If (M_bSnmpOri = False) Then
                            'recup l ID Snmp
                            lIDSnmp = RecupIDSnmp()
                            
                            'affectation de l'adr snmp
                            szAdrSnmp = CStr(lIDSnmp)
                                        
                            'Call MajTableSnmp(lNumType, DEVIO_DATA_TACHE, szAdrSnmp)
                            Call MajTableSnmp(lNumType, DEVIO_TASK, szAdrSnmp)
                            M_bSnmpOri = True
                        End If
                    Else
                        'si existant
                        If (M_usID > 0) Then
                            'Call SupprimeAdrSnmp(M_usID, DEVIO_DATA_TACHE)
                            Call SupprimeAdrSnmp(M_usID, DEVIO_TASK)
                            M_bSnmpOri = False
                        End If
                    End If
                    
                    Call IncrementeVersion
                    
                    'Unload Me
                Else
                    'message d'erreur mnemo non unique
                    'msg = DllLoadResString(CLng(5035))
                    'titre = DllLoadResString(CLng(5001))
                    'style = vbOKOnly + vbCritical
                    Call MsgBox(DllLoadResString(CLng(5035)), vbOKOnly + vbCritical, DllLoadResString(CLng(5001)))
                    ChMnemo.SetFocus
                End If
            Else
                'message d'erreur caract autorisés
                'msg = DllLoadResString(CLng(5033))
                'titre = DllLoadResString(CLng(5001))
                'style = vbOKOnly + vbCritical
                Call MsgBox(DllLoadResString(CLng(5033)), vbOKOnly + vbCritical, DllLoadResString(CLng(5001)))
                ChMnemo.SetFocus
            End If
        Else
            'message d'erreur champ doit etre renseigné
            'msg = DllLoadResString(CLng(5032))
            'titre = DllLoadResString(CLng(5001))
            'style = vbOKOnly + vbCritical
            Call MsgBox(DllLoadResString(CLng(5032)), vbOKOnly + vbCritical, DllLoadResString(CLng(5001)))
            ChMnemo.SetFocus
        End If
        Sleep (500)
        fMainForm.sbStatusBar.Panels(4).Visible = False
    
        'quitte si modification OK
        If bUnload = True Then
            Unload Me
        End If
    Else
        Call MsgBox(DllLoadResString(CLng(5721)), vbOKOnly + vbCritical, DllLoadResString(CLng(5001)))
    End If
    
End Sub

Private Sub CheckSynchrone_Click()

    If Me.CheckSynchrone.Value = Checked Then
        M_bSynchrone = True
    Else
        M_bSynchrone = False
    End If
    
End Sub

Private Sub ChValeurEvt_Change()
    Call FctChValeurEvt_Change(Me, M_usEvt, M_bVerifValEvt)
End Sub
Private Sub chValeurDem_Change()
    Call FctchValeurDem_Change(Me, M_dValInit)
End Sub

Private Sub CmdSchedule_Click()
Dim szReq As String
Dim rs As Recordset

    'si nouveau
    If M_usID = 0 Then
        szReq = SELECTFROM & TDB_TYPETASK & WHERE & COL_TYPETASK_ORDER & " = " & Me.ComboType.ListIndex
        Set rs = G_DbDevioStudio.OpenRecordset(szReq)
        
        If rsCount(rs) = 1 Then
            Select Case rs(COL_TYPETASK_ID)
            Case TACHE_PROG
                sSchedule.bRange = False
            Case TACHE_SCRIPT
                sSchedule.bRange = False
            Case TACHE_INHIBITION
                sSchedule.bRange = True
            Case TACHE_ACQUISITION
                sSchedule.bRange = False
            Case TACHE_CONNECTION
                sSchedule.bRange = False
            Case Else
                sSchedule.bRange = True
            End Select
        Else
            sSchedule.bRange = True
        End If
    End If
    
    FrmPlanification.Show vbModal
    
End Sub

Private Sub CmdParam_Click()

    Select Case M_Type
    Case TACHE_INHIBITION
        'seulement si la tache existe
        If M_usID > 0 Then
            G_ulTaskParamID = M_usID
            FrmInhib.Show vbModal
            G_ulTaskParamID = 0
        Else
            MsgBox DllLoadResString(5645), vbOKOnly, Me.CmdParam.Caption
        End If
        
    Case TACHE_PROG
        FrmTrigger.Show vbModal
        
    Case TACHE_SCRIPT
        FrmTrigger.Show vbModal
        
    Case TACHE_CONNECTION
        'seulement si la tache existe
        If M_usID > 0 Then
            G_ulTaskParamID = M_usID
            FrmConnection.Show vbModal
            G_ulTaskParamID = 0
        Else
            MsgBox DllLoadResString(5645), vbOKOnly, Me.CmdParam.Caption
        End If
        
    Case TACHE_ACQUISITION
        'seulement si la tache existe
        If M_usID > 0 Then
            G_ulTaskParamID = M_usID
            FrmAcquisition.Show vbModal
            G_ulTaskParamID = 0
        Else
            MsgBox DllLoadResString(5645), vbOKOnly, Me.CmdParam.Caption
        End If
        
    Case Else
        Me.CmdParam.Caption = ""
        Me.CmdParam.Visible = False
    End Select
    
End Sub

Private Sub ComboScript_Click()
    chFichier.Text = G_TabProjets(G_IndProjetSelect).CheminScript _
                & CH_BACKSLASH & ComboScript.Text & EXT_SCR
End Sub

Private Sub ComboType_Click()
Dim szReq As String
Dim rs As Recordset
Dim iCount As Integer
Dim iIndex As Integer

    'par defaut
    Me.CmdParam.Visible = True
    Me.CheckSynchrone.Enabled = False
    Me.LabelScript.Enabled = False
    Me.ComboScript.Enabled = False
    Me.chFichier.Locked = False
    Me.chFichier.Enabled = False
    Me.LabelFile.Enabled = False
    Me.BtChemin.Enabled = False
    Me.chArg.Enabled = False
    Me.LabelArg.Enabled = False
    Me.chCheminExe.Enabled = False
    Me.LabelPath.Enabled = False
    Me.BtCheminexe.Enabled = False
    
    M_Type = GetTypeTaskID(Me.ComboType.ListIndex)
    
    Select Case M_Type
    Case TACHE_INHIBITION
        Me.CmdParam.Caption = DllLoadResString(5722)
        Me.CheckSynchrone.Value = Unchecked
        
    Case TACHE_PROG
        Me.CmdParam.Caption = DllLoadResString(5257)
        Me.CheckSynchrone.Enabled = True
        
        Me.chFichier.Enabled = True
        Me.LabelFile.Enabled = True
        Me.BtChemin.Enabled = True
        Me.chArg.Enabled = True
        Me.LabelArg.Enabled = True
        Me.chCheminExe.Enabled = True
        Me.LabelPath.Enabled = True
        Me.BtCheminexe.Enabled = True
        
    Case TACHE_SCRIPT
        Me.CmdParam.Caption = DllLoadResString(5257)
        Me.CheckSynchrone.Enabled = True
        
        Me.LabelScript.Enabled = True
        Me.ComboScript.Enabled = True
        Me.chFichier.Locked = True
        Me.chFichier.Enabled = True
        Me.LabelFile.Enabled = True
        
    Case TACHE_CONNECTION
        Me.CmdParam.Caption = DllLoadResString(5722)
        Me.CheckSynchrone.Value = Unchecked
        
    Case TACHE_ACQUISITION
        Me.CmdParam.Caption = DllLoadResString(5722)
        Me.CheckSynchrone.Value = Unchecked
        
    Case Else
        Me.CmdParam.Caption = ""
        Me.CmdParam.Visible = False
        
    End Select
    
End Sub

Private Sub Form_KeyDown(KeyCode As Integer, Shift As Integer)
    Dim objHelp As CHelp
    If (KeyCode = vbKeyF1) Then
        'Créer un objet de la classe CHelp
        Set objHelp = New CHelp
        
        'Appel de la méthode show avec tous ses arguments
        '@@ BG attention mettre la propriete WhatsThisHelp de la fenetre a TRUE
        Call objHelp.Show(App.HelpFile, "W1", 59)
        
        'Destruction de l'objet
        Set objHelp = Nothing
    End If
    'si c'est la touche ECHAP on ferme la fenetre
    If (KeyCode = vbKeyEscape) Then
        Unload Me
    End If
    If (KeyCode = vbKeyReturn) Then
        If (BtValider.Enabled = True) Then
            'si version exploitation modif impossible
            If (G_usFctDevioStudio <> FCT_EXPLOITATION) Then
               BtValider_Click
            End If
        End If
    End If

End Sub

Private Sub Form_Load()
Dim imgX As ListImage
Dim VntTempo As Variant
Dim bRetour As Boolean
Dim iIndex As Integer
Dim iTypeTask As Integer
Dim iIncrement As Integer

    'tabulations
    iIncrement = 0
    Me.ChMnemo.TabIndex = IncrementInteger(iIncrement)
    Me.ChDescription.TabIndex = IncrementInteger(iIncrement)
    Me.ComboType.TabIndex = IncrementInteger(iIncrement)
    Me.CmdSchedule.TabIndex = IncrementInteger(iIncrement)
    Me.CmdParam.TabIndex = IncrementInteger(iIncrement)
    Me.ComboScript.TabIndex = IncrementInteger(iIncrement)
    Me.CheckSynchrone.TabIndex = IncrementInteger(iIncrement)
    Me.chFichier.TabIndex = IncrementInteger(iIncrement)
    Me.BtChemin.TabIndex = IncrementInteger(iIncrement)
    Me.chArg.TabIndex = IncrementInteger(iIncrement)
    Me.chCheminExe.TabIndex = IncrementInteger(iIncrement)
    Me.BtCheminexe.TabIndex = IncrementInteger(iIncrement)
    Me.BtDoc.TabIndex = IncrementInteger(iIncrement)
    Me.BtInterv.TabIndex = IncrementInteger(iIncrement)
    Me.BtAbonne.TabIndex = IncrementInteger(iIncrement)
    Me.BtDemarrage.TabIndex = IncrementInteger(iIncrement)
    Me.BtEvt.TabIndex = IncrementInteger(iIncrement)
    Me.BtValider.TabIndex = IncrementInteger(iIncrement)
    Me.BtAnnuler.TabIndex = IncrementInteger(iIncrement)
    
    'limite des champs
    ChMnemo.MaxLength = MAX_CAR_MNEMO
    ChDescription.MaxLength = MAX_CAR_DESCRIPTION
    chFichier.MaxLength = MAX_CAR_PATH
 
    'association de l'icone avec celui de l'arbre
    Set imgX = imIcones.Item(15)
    Me.Icon = imgX.Picture
    'Me.Width = 8805
    'Me.Height = 6990
    DllLoadResStrings Me
    BtAbonne.Enabled = True
    BtEvt.Enabled = True
    BtDemarrage.Enabled = False
    BtDoc.Enabled = True
    BtInterv.Enabled = True
    M_lIdEntiteAcq = 0
    M_lIdEqEntiteAcq = 0
    M_usTypeEntiteAcq = 0
    ChValeurEvt.Text = 1
    chValeurDem.Text = 0
    
    sSchedule.usYearStart = DEVIO_UNSIGNIFIANT
    sSchedule.usYearStop = DEVIO_UNSIGNIFIANT
    sSchedule.usMonthStart = DEVIO_UNSIGNIFIANT
    sSchedule.usMonthStop = DEVIO_UNSIGNIFIANT
    sSchedule.usDayStart = DEVIO_UNSIGNIFIANT
    sSchedule.usDayStop = DEVIO_UNSIGNIFIANT
    sSchedule.usHourStart = DEVIO_UNSIGNIFIANT
    sSchedule.usHourStop = DEVIO_UNSIGNIFIANT
    sSchedule.usMinuteStart = DEVIO_UNSIGNIFIANT
    sSchedule.usMinuteStop = DEVIO_UNSIGNIFIANT
    sSchedule.usSecondStart = DEVIO_UNSIGNIFIANT
    sSchedule.usSecondStop = DEVIO_UNSIGNIFIANT
    sSchedule.usWeekDayStart = DEVIO_UNSIGNIFIANT
    sSchedule.usWeekDayStop = DEVIO_UNSIGNIFIANT
    sSchedule.iTimeZone = TZ_LOCAL
    sSchedule.bPeriodic = True
    
    'M_Type = TACHE_INHIBITION
    
    'Charger la combo script
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_SCRIPT)
    M_CptScript = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (M_CptScript > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        M_CptScript = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        ReDim M_TabScript(M_CptScript)
    End If
    For iIndex = 1 To M_CptScript
        'recupere l'id du type
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_SCRIPT)
        If IsNull(VntTempo) Then
            M_TabScript(iIndex).usIdType = 0
        Else
            M_TabScript(iIndex).usIdType = CLng(VntTempo)
        End If
        'recupere le mnemo
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_SCRIPT)
        If IsNull(VntTempo) Then
            M_TabScript(iIndex).szType = CHAINE_VIDE
        Else
            M_TabScript(iIndex).szType = CStr(VntTempo)
            ComboScript.AddItem CStr(VntTempo)
        End If
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
    Next iIndex
    
    'affectation de l'ID entite
    G_TabProjets(G_IndProjetSelect).usIDEntite = ID_ENTITE_TACHE
    
    '@@@@@@@@@ suivant l'id de l'entite
    M_usID = G_TabProjets(G_IndProjetSelect).lIDTache
    'si existant
    If (M_usID > 0) Then
        iTypeTask = RenseigneParam(M_usID)
        Me.ComboType.ListIndex = InitComboTypeTask(iTypeTask)
        Call RenseigneTrigger
        
        ' Ajout CF 19/02/07
        M_InfoDico.szMnemo = ChMnemo.Text
        M_InfoDico.lNumEq = 0
        bRetour = RechercheInfoDico(M_InfoDico)
               
        'type non modifiable
        Me.ComboType.Enabled = False
    Else
        BtDoc.Enabled = False
        BtInterv.Enabled = False
        M_bSnmpOri = False
        Call FctInitLoadFrmEntite(Me, M_usEvt, M_bVerifValEvt)
        
        'famille par defaut
        Me.ChValeurEvt.Text = DEVIO_TASK
        
        G_CptTrigger = 0
        
        Me.ComboType.ListIndex = InitComboTypeTask(COMBO_NO_SELECTION)
    End If
    'si version exploitation modif impossible
    If (G_usFctDevioStudio = FCT_EXPLOITATION) Then
        Me.BtValider.Enabled = False
    End If
    
End Sub

Private Sub Option3_Click()
    Call FctOption3_Click(Me, M_bEvt, M_usEvt, M_bVerifValEvt, M_usDem)
End Sub
Private Sub Option2_Click()
    Call FctOption2_Click(Me, M_bEvt, M_usEvt, M_bVerifValEvt, M_usDem)
End Sub
Private Sub Option1_Click()
    Call FctOption1_Click(Me, M_bEvt, M_usEvt, M_bVerifValEvt, M_usDem)
End Sub

Function RenseigneParam(ByVal usID As Long)
Dim Texte As String
Dim VntTempo As Variant
Dim szMnemo As String
Dim cpt As Long
Dim i As Integer
Dim rstTmp As Recordset
Dim cpt2 As Long
Dim szReq As String
Dim rs As Recordset

    'init
    RenseigneParam = COMBO_NO_SELECTION
    
    'select des param pour cet indice
    Texte = "SELECT * " & " FROM " & TABLE_TACHES _
            & " WHERE " & COL_ID_TACHES & " = " & usID
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_TACHES)
        If IsNull(VntTempo) Then
            ChMnemo.Text = CHAINE_VIDE
        Else
            ChMnemo.Text = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_TACHES)
        If IsNull(VntTempo) Then
            ChDescription.Text = CHAINE_VIDE
        Else
            ChDescription.Text = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_FICHIER_TACHES)
        If IsNull(VntTempo) Then
            chFichier.Text = CHAINE_VIDE
        Else
            chFichier.Text = CStr(VntTempo)
        End If

        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARG_TACHES)
        If IsNull(VntTempo) Then
            chArg.Text = CHAINE_VIDE
        Else
            chArg.Text = CStr(VntTempo)
        End If

        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_CHEXE_TACHES)
        If IsNull(VntTempo) Then
            chCheminExe.Text = CHAINE_VIDE
        Else
            chCheminExe.Text = CStr(VntTempo)
        End If

        'VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_TACHES)
        'If IsNull(VntTempo) Then
        'Else
            szReq = SELECTFROM & TDB_TYPETASK & WHERE & _
                    COL_TYPETASK_ID & " = " & G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_TACHES)
            Set rs = G_DbDevioStudio.OpenRecordset(szReq)
            
            If rsCount(rs) = 1 Then
                M_Type = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_TACHES)
                RenseigneParam = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_TACHES)
            Else
                M_Type = 0
                RenseigneParam = COMBO_NO_SELECTION
            End If
        'End If
        
        If (M_Type = TACHE_SCRIPT) Then
            For i = 1 To M_CptScript
                If (chFichier.Text Like (CH_ETOILE & CH_BACKSLASH & M_TabScript(i).szType & EXT_SCR)) Then
                    ComboScript.Text = M_TabScript(i).szType
                    Exit For
                End If
            Next i
        End If
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_SYNCHRONE_TACHES)
        If IsNull(VntTempo) Then
                Me.CheckSynchrone.Value = Checked
        Else
            If (VntTempo = True) Then
                Me.CheckSynchrone.Value = Checked
            Else
                Me.CheckSynchrone.Value = Unchecked
            End If
        End If

        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PERIODE_TACHES)
        If IsNull(VntTempo) Then
            sSchedule.bPeriodic = True
        Else
            If (VntTempo = True) Then
                sSchedule.bPeriodic = True
            Else
                sSchedule.bPeriodic = False
            End If
        End If
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ANNEEDEB_TACHES)
        If IsNull(VntTempo) Then
            sSchedule.usYearStart = DEVIO_UNSIGNIFIANT
        Else
            sSchedule.usYearStart = CLng(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ANNEEFIN_TACHES)
        If IsNull(VntTempo) Then
            sSchedule.usYearStop = DEVIO_UNSIGNIFIANT
        Else
            sSchedule.usYearStop = CLng(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MOISDEB_TACHES)
        If IsNull(VntTempo) Then
            sSchedule.usMonthStart = DEVIO_UNSIGNIFIANT
        Else
            sSchedule.usMonthStart = CLng(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MOISFIN_TACHES)
        If IsNull(VntTempo) Then
            sSchedule.usMonthStop = DEVIO_UNSIGNIFIANT
        Else
            sSchedule.usMonthStop = CLng(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_JOURDEB_TACHES)
        If IsNull(VntTempo) Then
            sSchedule.usDayStart = DEVIO_UNSIGNIFIANT
        Else
            sSchedule.usDayStart = CLng(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_JOURFIN_TACHES)
        If IsNull(VntTempo) Then
            sSchedule.usDayStop = DEVIO_UNSIGNIFIANT
        Else
            sSchedule.usDayStop = CLng(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_HEUREDEB_TACHES)
        If IsNull(VntTempo) Then
            sSchedule.usHourStart = DEVIO_UNSIGNIFIANT
        Else
            sSchedule.usHourStart = CLng(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_HEUREFIN_TACHES)
        If IsNull(VntTempo) Then
            sSchedule.usHourStop = DEVIO_UNSIGNIFIANT
        Else
            sSchedule.usHourStop = CLng(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MINUTEDEB_TACHES)
        If IsNull(VntTempo) Then
            sSchedule.usMinuteStart = DEVIO_UNSIGNIFIANT
        Else
            sSchedule.usMinuteStart = CLng(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MINUTEFIN_TACHES)
        If IsNull(VntTempo) Then
            sSchedule.usMinuteStop = DEVIO_UNSIGNIFIANT
        Else
            sSchedule.usMinuteStop = CLng(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_SECONDEDEB_TACHES)
        If IsNull(VntTempo) Then
            sSchedule.usSecondStart = DEVIO_UNSIGNIFIANT
        Else
            sSchedule.usSecondStart = CLng(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_SECONDEFIN_TACHES)
        If IsNull(VntTempo) Then
            sSchedule.usSecondStop = DEVIO_UNSIGNIFIANT
        Else
            sSchedule.usSecondStop = CLng(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_JOURSEMDEB_TACHES)
        If IsNull(VntTempo) Then
            sSchedule.usWeekDayStart = wd_max
        Else
            sSchedule.usWeekDayStart = CLng(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_JOURSEMFIN_TACHES)
        If IsNull(VntTempo) Then
            sSchedule.usWeekDayStop = wd_max
        Else
            sSchedule.usWeekDayStop = CLng(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_GMT_TACHES)
        If IsNull(VntTempo) Then
            sSchedule.iTimeZone = TZ_LOCAL
        Else
            sSchedule.iTimeZone = CLng(VntTempo)
        End If
        
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_TACHES)
        If IsNull(VntTempo) Then
            Check1.Value = 0
        Else
            If (CBool(VntTempo) = True) Then
                Check1.Value = 1
            Else
                Check1.Value = 0
            End If
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_TACHES)
        If IsNull(VntTempo) Then
            Check2.Value = False
        Else
            If (CBool(VntTempo) = True) Then
                Check2.Value = 1
            Else
                Check2.Value = 0
            End If
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_TACHES)
        If IsNull(VntTempo) Then
            Check3.Value = False
        Else
            If (CBool(VntTempo) = True) Then
                Check3.Value = 1
            Else
                Check3.Value = 0
            End If
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_TACHES)
        If IsNull(VntTempo) Then
            Check4.Value = False
        Else
            If (CBool(VntTempo) = True) Then
                Check4.Value = 1
                M_bSnmpOri = True
            Else
                Check4.Value = 0
                M_bSnmpOri = False
            End If
        End If
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_TACHES)
        If IsNull(VntTempo) Then
            M_usEvt = 0
        Else
            M_usEvt = CInt(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEM_TACHES)
        If IsNull(VntTempo) Then
            M_usDem = 0
        Else
            M_usDem = CInt(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEMVALINIT_TACHES)
        If IsNull(VntTempo) Then
            M_dValInit = 0
        Else
            M_dValInit = CDbl(VntTempo)
        End If
    End If
    
    
End Function

Private Sub RenseigneTrigger()
Dim lIDEq As Long
Dim Texte As String
Dim IndIDDesti As Long
Dim i As Integer
Dim VntTempo As Variant

    'recupere tous les ID source de la table trigger = ID Desti (tache)
    Texte = "SELECT * FROM " & TABLE_TRIGGER _
            & " WHERE " & COL_IDDESTI_TRIGGER & "=" & M_usID
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    G_CptTrigger = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (G_CptTrigger > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        G_CptTrigger = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        ReDim G_TableTrigger(G_CptTrigger)
        IndIDDesti = 0
        For i = 0 To G_CptTrigger - 1
            'id
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDSOURCE_TRIGGER)
            If IsNull(VntTempo) Then
                G_TableTrigger(i).usIdType = 0
            Else
               G_TableTrigger(i).usIdType = CLng(VntTempo)
            End If
        
            'type
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPESOURCE_TRIGGER)
            If IsNull(VntTempo) Then
                G_TableTrigger(i).usType = 0
            Else
               G_TableTrigger(i).usType = CInt(VntTempo)
            End If
            
            'mnemo
            Call RechercheMnemo(G_TableTrigger(i).usIdType, G_TableTrigger(i).usType, G_TableTrigger(i).szMnemo, lIDEq)
            
            'equipement
            G_TableTrigger(i).szNomEq = RenseigneNomEq(lIDEq)
            
            'suivant le type
            Select Case G_TableTrigger(i).usType
            Case DEVIO_DATA_LOGICAL
                G_TableTrigger(i).szType = VAR_LOG
            Case DEVIO_DATA_ALARM
                G_TableTrigger(i).szType = VAR_ALARM
            Case Else
                G_TableTrigger(i).szType = DONNEES
            End Select

            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
    End If

End Sub

Sub EnregTrigger(ulID As Long)
Dim Texte As String
Dim i As Integer

    Texte = "DELETE * FROM " & TABLE_TRIGGER & " WHERE " & _
            COL_IDDESTI_TRIGGER & " =" & ulID
    G_TabProjets(G_IndProjetSelect).DbProjet.Execute (Texte)

    For i = 0 To G_CptTrigger - 1
        If (G_TableTrigger(i).szMnemo <> CHAINE_VIDE) Then
            'On enregistre le nouveau
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_TRIGGER)
            G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDSOURCE_TRIGGER) = G_TableTrigger(i).usIdType
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPESOURCE_TRIGGER) = G_TableTrigger(i).usType
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMOSOURCE_TRIGGER) = G_TableTrigger(i).szMnemo
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDDESTI_TRIGGER) = ulID
            'G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPEDESTI_TRIGGER) = DEVIO_DATA_TACHE
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPEDESTI_TRIGGER) = DEVIO_TASK
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMODESTI_TRIGGER) = ChMnemo.Text
            G_TabProjets(G_IndProjetSelect).RstProjet.Update
        End If
    Next i
End Sub

Private Function InitComboTypeTask(iTypeTask As Integer) As Integer
Dim szReq As String
Dim rs As Recordset
Dim iCount As Integer
Dim iIndex As Integer

    'init
    InitComboTypeTask = COMBO_NO_SELECTION
    
    'init combo type
    Me.ComboType.Clear
    
    szReq = SELECTFROM & TDB_TYPETASK & ORDERBY & COL_TYPETASK_ORDER
    Set rs = G_DbDevioStudio.OpenRecordset(szReq)
    iCount = rsCount(rs)
    
    If iCount > 0 Then
        For iIndex = 0 To iCount - 1
            Me.ComboType.AddItem DllLoadResString(rs(COL_TYPETASK_NAME)), rs(COL_TYPETASK_ORDER)
            If iTypeTask = rs(COL_TYPETASK_ID) Then
                InitComboTypeTask = rs(COL_TYPETASK_ORDER)
            End If
            rs.MoveNext
        Next iIndex
    End If
    
End Function

Private Function GetTypeTaskID(iIndex As Integer) As Integer
Dim szReq As String
Dim rs As Recordset

    szReq = SELECTFROM & TDB_TYPETASK & WHERE & COL_TYPETASK_ORDER & " = " & iIndex
    Set rs = G_DbDevioStudio.OpenRecordset(szReq)
    If rsCount(rs) = 1 Then
        GetTypeTaskID = rs(COL_TYPETASK_ID)
    Else
        GetTypeTaskID = 0
    End If

End Function


