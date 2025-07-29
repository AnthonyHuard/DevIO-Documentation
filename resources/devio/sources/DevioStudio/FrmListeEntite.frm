VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.1#0"; "MSCOMCTL.OCX"
Begin VB.Form FrmListeEntite 
   BorderStyle     =   3  'Fixed Dialog
   Caption         =   "liste donnees/variables"
   ClientHeight    =   8100
   ClientLeft      =   2145
   ClientTop       =   1035
   ClientWidth     =   8670
   Icon            =   "FrmListeEntite.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   8100
   ScaleWidth      =   8670
   ShowInTaskbar   =   0   'False
   Tag             =   "5200"
   Begin VB.ComboBox ComboEq 
      Height          =   315
      Left            =   5325
      Style           =   2  'Dropdown List
      TabIndex        =   23
      Top             =   240
      Width           =   3120
   End
   Begin VB.ComboBox ComboEntite 
      Height          =   315
      Left            =   1560
      Style           =   2  'Dropdown List
      TabIndex        =   0
      Top             =   240
      Width           =   2055
   End
   Begin VB.Timer Timer1 
      Enabled         =   0   'False
      Interval        =   500
      Left            =   2520
      Top             =   4200
   End
   Begin VB.ComboBox ComboFiltre 
      Height          =   315
      Left            =   6000
      TabIndex        =   3
      Text            =   "Combo1"
      Top             =   3840
      Width           =   2415
   End
   Begin VB.TextBox chDonnees 
      Enabled         =   0   'False
      Height          =   285
      Left            =   2400
      TabIndex        =   2
      Top             =   3840
      Width           =   2295
   End
   Begin VB.CheckBox CheckCritere 
      Caption         =   "Critère de sélection"
      Height          =   255
      Left            =   360
      TabIndex        =   4
      Tag             =   "5158"
      Top             =   4320
      Width           =   1815
   End
   Begin VB.CommandButton BtAppliquer 
      Caption         =   "Appliquer"
      Height          =   375
      Left            =   5265
      TabIndex        =   9
      Tag             =   "5155"
      Top             =   7140
      Width           =   1455
   End
   Begin VB.Frame FrameCritere 
      Caption         =   "Critère"
      Height          =   1935
      Left            =   240
      TabIndex        =   12
      Tag             =   "5158"
      Top             =   4800
      Width           =   8175
      Begin VB.ComboBox ComboAbonne 
         Enabled         =   0   'False
         Height          =   315
         Left            =   1920
         Style           =   2  'Dropdown List
         TabIndex        =   22
         Top             =   1320
         Width           =   1695
      End
      Begin VB.CheckBox CheckAbonne 
         Caption         =   "Abonnés"
         Height          =   240
         Left            =   240
         TabIndex        =   21
         Tag             =   "5011"
         Top             =   1320
         Width           =   1605
      End
      Begin VB.OptionButton OptionSimpleTableau 
         Caption         =   "Simple/Tableau"
         Height          =   255
         Left            =   150
         TabIndex        =   19
         Tag             =   "5156"
         Top             =   375
         Width           =   1695
      End
      Begin VB.OptionButton OptionSimple 
         Caption         =   "Simple"
         Height          =   255
         Left            =   1920
         TabIndex        =   18
         Tag             =   "5087"
         Top             =   360
         Width           =   1695
      End
      Begin VB.OptionButton OptionTableau 
         Caption         =   "Tableau"
         Height          =   255
         Left            =   3645
         TabIndex        =   17
         Tag             =   "5088"
         Top             =   375
         Width           =   1695
      End
      Begin VB.CheckBox CheckBloc 
         Caption         =   "Bloc"
         Height          =   255
         Left            =   4200
         TabIndex        =   7
         Tag             =   "5084"
         Top             =   840
         Width           =   1215
      End
      Begin VB.ComboBox ComboBloc 
         Height          =   315
         Left            =   5475
         Style           =   2  'Dropdown List
         TabIndex        =   8
         Top             =   840
         Width           =   2325
      End
      Begin VB.ComboBox ComboType 
         Height          =   315
         Left            =   1950
         Style           =   2  'Dropdown List
         TabIndex        =   6
         Top             =   840
         Width           =   1695
      End
      Begin VB.ComboBox ComboFormat 
         Height          =   315
         Left            =   6240
         Style           =   2  'Dropdown List
         TabIndex        =   5
         Top             =   360
         Width           =   1575
      End
      Begin VB.Label Label5 
         Caption         =   "Format"
         Height          =   315
         Left            =   5400
         TabIndex        =   20
         Tag             =   "5052"
         Top             =   405
         Width           =   735
      End
      Begin VB.Label Label1 
         Caption         =   "Type de données"
         Height          =   255
         Left            =   240
         TabIndex        =   13
         Tag             =   "5159"
         Top             =   840
         Width           =   1575
      End
   End
   Begin VB.CommandButton BtFermer 
      Caption         =   "Fermer"
      Height          =   375
      Left            =   6825
      TabIndex        =   10
      Tag             =   "5128"
      Top             =   7140
      Width           =   1455
   End
   Begin MSComctlLib.ListView lvListView 
      CausesValidation=   0   'False
      Height          =   2760
      Left            =   240
      TabIndex        =   1
      Top             =   840
      Width           =   8205
      _ExtentX        =   14473
      _ExtentY        =   4868
      LabelEdit       =   1
      LabelWrap       =   -1  'True
      HideSelection   =   0   'False
      FullRowSelect   =   -1  'True
      _Version        =   393217
      ForeColor       =   -2147483640
      BackColor       =   -2147483643
      BorderStyle     =   1
      Appearance      =   1
      NumItems        =   1
      BeginProperty ColumnHeader(1) {BDD1F052-858B-11D1-B16A-00C0F0283628} 
         Object.Width           =   2540
      EndProperty
   End
   Begin VB.Label LabelEq 
      Caption         =   "Equipement"
      Height          =   255
      Left            =   4200
      TabIndex        =   24
      Tag             =   "5072"
      Top             =   240
      Width           =   1155
   End
   Begin VB.Label Label4 
      Caption         =   "Type d'entité.:."
      Height          =   255
      Left            =   240
      TabIndex        =   16
      Tag             =   "5228"
      Top             =   240
      Width           =   1215
   End
   Begin VB.Label Label6 
      Caption         =   "Filtre"
      Height          =   255
      Left            =   5160
      TabIndex        =   15
      Tag             =   "5157"
      Top             =   3840
      Width           =   735
   End
   Begin VB.Label Label2 
      Caption         =   "Entite selectionnée"
      Height          =   255
      Left            =   360
      TabIndex        =   14
      Tag             =   "5201"
      Top             =   3840
      Width           =   1935
   End
   Begin VB.Line Line1 
      BorderColor     =   &H00E0E0E0&
      X1              =   225
      X2              =   8385
      Y1              =   7620
      Y2              =   7620
   End
   Begin VB.Line Line2 
      BorderColor     =   &H00808080&
      X1              =   225
      X2              =   8385
      Y1              =   7020
      Y2              =   7020
   End
   Begin VB.Line Line3 
      BorderColor     =   &H00808080&
      X1              =   225
      X2              =   225
      Y1              =   7020
      Y2              =   7620
   End
   Begin VB.Line Line4 
      BorderColor     =   &H00E0E0E0&
      X1              =   8385
      X2              =   8385
      Y1              =   7020
      Y2              =   7620
   End
   Begin VB.Label Label3 
      BackColor       =   &H0000FF00&
      BackStyle       =   0  'Transparent
      Caption         =   "TECHNILOG"
      ForeColor       =   &H00000000&
      Height          =   375
      Left            =   240
      TabIndex        =   11
      Top             =   1440
      Width           =   2415
   End
   Begin VB.Line Line5 
      BorderWidth     =   2
      X1              =   240
      X2              =   4920
      Y1              =   1800
      Y2              =   1800
   End
   Begin VB.Shape Shape1 
      BackColor       =   &H0000FF00&
      BorderColor     =   &H0000FF00&
      FillColor       =   &H00E0E0E0&
      FillStyle       =   0  'Solid
      Height          =   615
      Left            =   225
      Top             =   7020
      Width           =   8175
   End
End
Attribute VB_Name = "FrmListeEntite"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Dim M_CptFormat As Long
Dim M_TabFormat() As TableType
Dim M_CptBloc As Long
Dim M_TabBloc() As TableType
Dim M_CptEq As Long
Dim M_TabEq() As TableType
Dim M_Init As Boolean


Dim Texte As String
Dim cpt As Long
Dim CptVisible As Long
Dim cptElement As Long
Dim IDVar As Long
Dim i As Long
Dim Y As Long
Dim VntTempo As Variant
Dim bNonVisible As Boolean
Dim clmAdd
Dim itmadd


Private Sub BtAppliquer_Click()
Dim z As Long
Dim indDonneeSel As Long

    'on recherche le nb d'entite select.
    G_CptTabDonneesSel = 0
    For z = 1 To lvListView.ListItems.COUNT
        'si au moins un item de select.
        If (lvListView.ListItems.Item(z).Selected) Then
            G_CptTabDonneesSel = G_CptTabDonneesSel + 1
        End If
    Next z
    ReDim G_szTabDonneesSel(G_CptTabDonneesSel)
    
    'on affecte les entite select.
    indDonneeSel = 0
    For z = 1 To lvListView.ListItems.COUNT
        'si au moins un item de select.
        If (lvListView.ListItems.Item(z).Selected) Then
            G_szTabDonneesSel(indDonneeSel) = lvListView.ListItems.Item(z).Text
            indDonneeSel = indDonneeSel + 1
        End If
    Next z
    lvListView.MultiSelect = False
    
    G_szDonneesSel = chDonnees.Text
    'recuperer le type d'entite
    G_szTypeEntite = ComboEntite.Text
    
    G_lIDEqListeEntite = 0
    'recherche l'eq select.
    For i = 1 To M_CptEq
        If (ComboEq.Text = M_TabEq(i).szType) Then
            G_lIDEqListeEntite = M_TabEq(i).usIdType
            Exit For
        End If
    Next i
    
    Unload Me
End Sub

Private Sub BtFermer_Click()
    G_CptTabDonneesSel = 0
    Unload Me
End Sub

Private Sub CheckAbonne_Click()
    If Me.CheckAbonne.value = 1 Then
        Me.ComboAbonne.Enabled = True
    Else
        Me.ComboAbonne.Enabled = False
        Me.ComboAbonne.ListIndex = -1
        Call MajListeDonnees
    End If

End Sub

Private Sub CheckBloc_Click()
    If (CheckBloc.value = 1) Then
        'retrouve le type
        Select Case ComboType.Text
            'entree
            Case CStr(DllLoadResString(CLng(5081)))
                Call RenseigneBloc(TYPE_E)
            'sortie
            Case CStr(DllLoadResString(CLng(5082)))
                Call RenseigneBloc(TYPE_S)
            'entree/sortie
            Case CStr(DllLoadResString(CLng(5083)))
                Call RenseigneBloc(TYPE_ES)
            Case Else
                Call RenseigneBloc(TYPE_ALL)
        End Select
    
        ComboBloc.Enabled = True
    Else
        ComboBloc.Enabled = False
    End If
End Sub

Private Sub CheckCritere_Click()
    If CheckCritere.value = 1 Then
        FrameCritere.Enabled = True
    Else
        FrameCritere.Enabled = False
        Me.ComboAbonne.ListIndex = -1
    End If
    Call MajListeDonnees
End Sub

Private Sub ComboAbonne_Click()
    If Me.ComboAbonne.ListIndex <> -1 Then
        Call MajListeDonnees
    End If
End Sub

Private Sub ComboBloc_Click()
    Call MajListeDonnees
End Sub

Private Sub ComboEq_Click()
    'suivant l'entite select
    Select Case ComboEntite.Text
        Case BLOC
            Call MajListeBloc
        Case DONNEES
            Call MajListeDonnees
        Case HISTO
            Call MajListeHisto
        Case FICHIERS
            Call MajListeFichier
        Case DATATION
            Call MajListeDatation
        Case VAR_LOG
            Call MajListeVarLog
        Case VAR_ALARM
            Call MajListeVarAlarm
        Case VAR_CHRONO
            Call MajListeVarChrono
        Case VAR_PHYS
            Call MajListeVarPhy
        Case VAR_COMPT
            Call MajListeVarCompt
        'Case UF
        Case DllLoadResString(5566)
            Call MajListeUF
    End Select
    G_TabProjets(G_IndProjetSelect).szNomEqSelectListeEntite = ComboEq.Text
End Sub

Private Sub ComboFiltre_Change()
    'suivant l'entite select
    Select Case ComboEntite.Text
        Case CARTES
            Call MajListeCartes
        Case INTERFCANAL
            Call MajListeInterfCanal
        Case CANAL
            Call MajListeCanal
        Case PARAMCANAL
            Call MajListeParamCanal
        Case INTERFEQ
            Call MajListeInterfEq
        Case EQ
            Call MajListeEq
        Case BLOC
            Call MajListeBloc
        Case DONNEES
            Call MajListeDonnees
        Case HISTO
            Call MajListeHisto
        Case FICHIERS
            Call MajListeFichier
        Case DATATION
            Call MajListeDatation
        Case VAR_LOG
            Call MajListeVarLog
        Case VAR_ALARM
            Call MajListeVarAlarm
        Case VAR_CHRONO
            Call MajListeVarChrono
        Case VAR_COMPT
            Call MajListeVarCompt
        Case VAR_PHYS
            Call MajListeVarPhy
        Case VAR_SCRIPT
            Call MajListeScript
        Case VAR_TACHE
            Call MajListeTache
        'Case UF
        Case DllLoadResString(5566)
            Call MajListeUF
        Case CONTEXTE
            Call MajListeContexte
        Case INTERPOLATION
            Call MajListeInterpolation
        Case ABAQUE
            Call MajListeAbaque
            
    End Select
End Sub

Private Sub ComboFormat_Click()
    Call MajListeDonnees
End Sub

Private Sub ComboType_Click()
    Call MajListeDonnees
End Sub

Private Sub ComboEntite_Click()
    'suivant l'entite select
    Select Case ComboEntite.Text
        Case CARTES
            CheckCritere.Enabled = False
            FrameCritere.Enabled = False
            LabelEq.Visible = False
            ComboEq.Visible = False
            Call MajListeCartes
        Case INTERFCANAL
            CheckCritere.Enabled = False
            FrameCritere.Enabled = False
            LabelEq.Visible = False
            ComboEq.Visible = False
            Call MajListeInterfCanal
        Case CANAL
            CheckCritere.Enabled = False
            FrameCritere.Enabled = False
            LabelEq.Visible = False
            ComboEq.Visible = False
            Call MajListeCanal
        Case PARAMCANAL
            CheckCritere.Enabled = False
            FrameCritere.Enabled = False
            LabelEq.Visible = False
            ComboEq.Visible = False
            Call MajListeParamCanal
        Case INTERFEQ
            CheckCritere.Enabled = False
            FrameCritere.Enabled = False
            LabelEq.Visible = False
            ComboEq.Visible = False
            Call MajListeInterfEq
        Case EQ
            CheckCritere.Enabled = False
            FrameCritere.Enabled = False
            LabelEq.Visible = False
            ComboEq.Visible = False
            Call MajListeEq
        Case BLOC
            CheckCritere.Enabled = False
            FrameCritere.Enabled = False
            LabelEq.Visible = True
            ComboEq.Visible = True
            Call RenseigneEq
            Call MajListeBloc
        Case DONNEES
            CheckCritere.value = 0
            If (G_usModeListeEntite <> MODE_LISTE_LNK_BLOC) Then
                CheckCritere.Enabled = True
            End If
            LabelEq.Visible = True
            ComboEq.Visible = True
            Call RenseigneEq
            Call MajListeDonnees
        Case HISTO
            CheckCritere.Enabled = False
            FrameCritere.Enabled = False
            LabelEq.Visible = True
            ComboEq.Visible = True
            Call RenseigneEq
            Call MajListeHisto
        Case FICHIERS
            CheckCritere.Enabled = False
            FrameCritere.Enabled = False
            LabelEq.Visible = True
            ComboEq.Visible = True
            Call RenseigneEq
            Call MajListeFichier
        Case DATATION
            CheckCritere.Enabled = False
            FrameCritere.Enabled = False
            LabelEq.Visible = True
            ComboEq.Visible = True
            Call RenseigneEq
            Call MajListeDatation
        Case VAR_LOG
            CheckCritere.Enabled = False
            FrameCritere.Enabled = False
            LabelEq.Visible = True
            ComboEq.Visible = True
            Call RenseigneEq
            Call MajListeVarLog
        Case VAR_ALARM
            CheckCritere.Enabled = False
            FrameCritere.Enabled = False
            LabelEq.Visible = True
            ComboEq.Visible = True
            Call RenseigneEq
            Call MajListeVarAlarm
        Case VAR_CHRONO
            CheckCritere.Enabled = False
            LabelEq.Visible = True
            ComboEq.Visible = True
            Call RenseigneEq
            FrameCritere.Enabled = False
            Call MajListeVarChrono
        Case VAR_COMPT
            CheckCritere.Enabled = False
            FrameCritere.Enabled = False
            LabelEq.Visible = True
            ComboEq.Visible = True
            Call RenseigneEq
            Call MajListeVarCompt
        Case VAR_PHYS
            CheckCritere.Enabled = False
            FrameCritere.Enabled = False
            LabelEq.Visible = True
            ComboEq.Visible = True
            Call RenseigneEq
            Call MajListeVarPhy
        Case VAR_SCRIPT
            CheckCritere.Enabled = False
            FrameCritere.Enabled = False
            LabelEq.Visible = False
            ComboEq.Visible = False
            Call MajListeScript
        Case VAR_TACHE
            CheckCritere.Enabled = False
            FrameCritere.Enabled = False
            LabelEq.Visible = False
            ComboEq.Visible = False
            Call MajListeTache
        'Case UF
        Case DllLoadResString(5566)
            CheckCritere.Enabled = False
            FrameCritere.Enabled = False
            LabelEq.Visible = True
            ComboEq.Visible = True
            Call RenseigneEq
            Call MajListeUF
        Case CONTEXTE
            CheckCritere.Enabled = False
            FrameCritere.Enabled = False
            LabelEq.Visible = False
            ComboEq.Visible = False
            Call MajListeContexte
        Case INTERPOLATION
            CheckCritere.Enabled = False
            FrameCritere.Enabled = False
            LabelEq.Visible = False
            ComboEq.Visible = False
            Call MajListeInterpolation
        Case ABAQUE
            CheckCritere.Enabled = False
            FrameCritere.Enabled = False
            LabelEq.Visible = False
            ComboEq.Visible = False
            Call MajListeAbaque
            
    End Select
    If (ComboEntite.Text <> CHAINE_VIDE) Then
        G_TabProjets(G_IndProjetSelect).szTypeEntiteSelectListeEntite = ComboEntite.Text
    End If
End Sub

Private Sub Form_KeyDown(KeyCode As Integer, Shift As Integer)
Dim Ctl As Control
    'si c'est la touche ECHAP on ferme la fenetre
    If (KeyCode = vbKeyEscape) Then
            Unload Me
    End If
End Sub

Private Sub Form_Load()
Dim rs As Recordset

    M_Init = True
    
    DllLoadResStrings Me
   
    'renseigner la combo format
    'Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    'G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_TYPEDONNEES)
    'M_CptFormat = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    Set rs = G_DbDevioStudio.OpenRecordset(TDB_TYPEDATA)
    M_CptFormat = rs.RecordCount
    
    'le premier item est "tous"
    ComboFormat.AddItem CStr(DllLoadResString(CLng(5161)))
    
    If (M_CptFormat > 0) Then
        'G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        'M_CptFormat = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        'G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        rs.MoveLast
        M_CptFormat = rs.RecordCount
        rs.MoveFirst
        ReDim M_TabFormat(M_CptFormat)
    End If
    
    For i = 1 To M_CptFormat
        'recupere l'id du type
        'VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_TYPEDONNEES)
        VntTempo = rs(COL_TYPEDATA_ID)
        If IsNull(VntTempo) Then
            M_TabFormat(i).usIdType = 0
        Else
            M_TabFormat(i).usIdType = CLng(VntTempo)
        End If
        'recupere le type
        'VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_TYPEDONNEES)
        VntTempo = rs(COL_TYPEDATA_NAME)
        If IsNull(VntTempo) Then
            M_TabFormat(i).szType = CHAINE_VIDE
        Else
            M_TabFormat(i).szType = CStr(VntTempo)
            ComboFormat.AddItem CStr(VntTempo)
        End If
        'G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        rs.MoveNext
    Next i
    
    'renseigner la combo eq
    Call RenseigneEq
    
    'renseigner la combo type donnees
    'premier item est toutes
    ComboType.AddItem CStr(DllLoadResString(CLng(5160)))
    ComboType.AddItem CStr(DllLoadResString(CLng(5081)))
    ComboType.AddItem CStr(DllLoadResString(CLng(5082)))
    ComboType.AddItem CStr(DllLoadResString(CLng(5083)))
    
    'renseigner la combo abonnes
    'premier item est tous
    'ComboAbonne.AddItem CStr(DllLoadResString(CLng(5161)))
    ComboAbonne.AddItem CStr(DllLoadResString(CLng(5029)))
    ComboAbonne.AddItem CStr(DllLoadResString(CLng(5030)))
    ComboAbonne.AddItem CStr(DllLoadResString(CLng(5031)))
    ComboAbonne.AddItem CStr(DllLoadResString(CLng(5272)))
    
    ComboFiltre.Text = CH_ETOILE
    OptionSimpleTableau.value = True
    FrameCritere.Enabled = False
    M_Init = False
    
    Timer1.Enabled = True
End Sub

Sub MajListeDonnees()
Dim Table As String
Dim Cptbloc As Long
Dim TabBloc() As TableType
Dim cptElement As Long
Dim IDDonnees As Long
Dim usType As Long
Dim usIOType As Long
Dim usIDBloc As Long
Dim usIDFormat As Long

    cptElement = 0

    If (M_Init = False) Then
        'renseigner les blocs
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_BLOCS)
        Cptbloc = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If (Cptbloc > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            Cptbloc = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
            ReDim TabBloc(Cptbloc)
        End If
        For i = 1 To Cptbloc
            'recupere l'id du type
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_BLOCS)
            If IsNull(VntTempo) Then
                TabBloc(i).usIdType = 0
            Else
                TabBloc(i).usIdType = CLng(VntTempo)
            End If
            'recupere le type
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_BLOCS)
            If IsNull(VntTempo) Then
                TabBloc(i).szType = CHAINE_VIDE
            Else
                TabBloc(i).szType = CStr(VntTempo)
            End If
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
    
        If (CheckCritere.value = 1) Then
            'simple/tableau
            If (OptionSimpleTableau.value = True) Then
                Texte = "SELECT * FROM " & TABLE_DONNEES & " WHERE " & COL_NBELT_DONNEES _
                     & ">0"
            
            ElseIf (OptionSimple.value = True) Then
                Texte = "SELECT * FROM " & TABLE_DONNEES & " WHERE " & COL_NBELT_DONNEES _
                     & "=1"
            
            ElseIf (OptionTableau.value = True) Then
                Texte = "SELECT * FROM " & TABLE_DONNEES & " WHERE " & COL_NBELT_DONNEES _
                     & ">1"
            End If
            
            'format
            If (ComboFormat.Text <> CHAINE_VIDE) Then
                If (ComboFormat.Text = CStr(DllLoadResString(CLng(5161)))) Then
                Else
                    'retrouve le format demande
                    For i = 1 To M_CptFormat
                        If (ComboFormat.Text = M_TabFormat(i).szType) Then
                            Exit For
                        End If
                    Next i
                    Texte = Texte & " AND " & COL_TYPE_DONNEES & "=" & M_TabFormat(i).usIdType
                End If
            End If
            'type
            If (ComboType.Text <> CHAINE_VIDE) Then
                 If (ComboType.Text = CStr(DllLoadResString(CLng(5160)))) Then
                 Else
                     'retrouve le type
                     Select Case ComboType.Text
                         'entree
                         Case CStr(DllLoadResString(CLng(5081)))
                             Texte = Texte & " AND " & COL_IOTYPE_DONNEES & "=" & TYPE_E
                         'sortie
                         Case CStr(DllLoadResString(CLng(5082)))
                             Texte = Texte & " AND " & COL_IOTYPE_DONNEES & "=" & TYPE_S
                         'entree/sortie
                         Case CStr(DllLoadResString(CLng(5083)))
                             Texte = Texte & " AND " & COL_IOTYPE_DONNEES & "=" & TYPE_ES
                     End Select
                 End If
            End If
           'bloc
           'si bloc select
           If (CheckBloc.value = 1) Then
               'si tous les bloc
               If (ComboBloc.Text = CStr(DllLoadResString(CLng(5161)))) Then
                   Texte = Texte & " AND " & COL_IDBLOC_DONNEES & "> 0"
               Else
                   'recherche le bloc select.
                   For i = 1 To M_CptBloc
                       If (ComboBloc.Text = M_TabBloc(i).szType) Then
                            Texte = Texte & " AND " & COL_IDBLOC_DONNEES & " = " & M_TabBloc(i).usIdType
                           Exit For
                       End If
                   Next i
                   
               End If
           End If
           
           'abonnes
           'si abonnes select
           If (CheckAbonne.value = 1) Then
               'si tous les abonnes
               If (ComboAbonne.Text = CStr(DllLoadResString(CLng(5161)))) Then
                   Texte = Texte & " AND " & COL_DDE_DONNEES & " = True" _
                             & " AND " & COL_OPC_DONNEES & " = True" _
                             & " AND " & COL_SNMP_DONNEES & " = True" _
                             & " AND " & COL_ARCHIVE_DONNEES & " = True"
               ElseIf (ComboAbonne.Text = CStr(DllLoadResString(CLng(5029)))) Then
                   Texte = Texte & " AND " & COL_OPC_DONNEES & " = True"
               ElseIf (ComboAbonne.Text = CStr(DllLoadResString(CLng(5030)))) Then
                   Texte = Texte & " AND " & COL_DDE_DONNEES & " = True"
               ElseIf (ComboAbonne.Text = CStr(DllLoadResString(CLng(5031)))) Then
                   Texte = Texte & " AND " & COL_ARCHIVE_DONNEES & " = True"
               ElseIf (ComboAbonne.Text = CStr(DllLoadResString(CLng(5272)))) Then
                   Texte = Texte & " AND " & COL_SNMP_DONNEES & " = True"
               End If
           End If
           
           'filtre
           If ComboFiltre.Text = CHAINE_VIDE Then
               ComboFiltre.Text = CH_ETOILE
           End If
           Texte = Texte & G_szFiltreSup
           Texte = Texte & " AND " & COL_MNEMO_DONNEES & " LIKE '" & ComboFiltre.Text & "'"
        Else
           'seulement le fitre
           If ComboFiltre.Text = CHAINE_VIDE Then
               ComboFiltre.Text = CH_ETOILE
           End If
           
           Texte = "SELECT * FROM " & TABLE_DONNEES & " WHERE " & COL_MNEMO_DONNEES _
                & " LIKE '" & ComboFiltre.Text & "'"
           Texte = Texte & G_szFiltreSup
        End If
        
        'recherche l'eq select.
        If Me.ComboEq.Text <> DllLoadResString(5161) Then
            For i = 1 To M_CptEq
                If (ComboEq.Text = M_TabEq(i).szType) Then
                     Texte = Texte & " AND " & COL_IDEQ_DONNEES & " = " & M_TabEq(i).usIdType
                    Exit For
                End If
            Next i
        End If
        
        'clear des entetes de colonnes
        lvListView.ColumnHeaders.Clear
        'Add les entetes de colonnes
        'Mnemo
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5006)))
        'type ES
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5010)))
        'Adresse
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5008)))
        'Bloc
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5084)))
        'format
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5093)))
        'NbElt
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5092)))
        'description
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5007)))
        
        'Set the view property of the Listview control to Report view
        lvListView.View = lvwReport
        
        'clear des entetes de colonnes
        lvListView.ListItems.Clear
        
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        CptVisible = 0
        If (cpt > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
            For i = 1 To cpt
                'ID
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_DONNEES)
                If IsNull(VntTempo) Then
                    IDDonnees = 0
                Else
                    IDDonnees = CLng(VntTempo)
                End If
                'type
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_DONNEES)
                If IsNull(VntTempo) Then
                    usType = 0
                Else
                    usType = CLng(VntTempo)
                End If
                
                'on test si c'est donnees doit être visible
                bNonVisible = False
                For Y = 0 To G_TabProjets(G_IndProjetSelect).usCptIDListe - 1
                    If (G_TabProjets(G_IndProjetSelect).TabIDType(Y).lID = IDDonnees) And _
                        (G_TabProjets(G_IndProjetSelect).TabIDType(Y).usType = usType) Then
                        bNonVisible = True
                        Exit For
                    End If
                Next Y
                
                If (bNonVisible = False) Then
                    'Mnemo
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_DONNEES)
                    If IsNull(VntTempo) Then
                        Set itmadd = lvListView.ListItems.Add(Text:=CHAINE_VIDE)
                    Else
                        Set itmadd = lvListView.ListItems.Add(Text:=CStr(VntTempo))
                    End If
                    
                    'type ES
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IOTYPE_DONNEES)
                    If IsNull(VntTempo) Then
                        usIOType = 0
                    Else
                        usIOType = CLng(VntTempo)
                    End If
                    Select Case usIOType
                        Case TYPE_E
                            itmadd.SubItems(1) = CStr(DllLoadResString(CLng(5081)))
                        Case TYPE_S
                            itmadd.SubItems(1) = CStr(DllLoadResString(CLng(5082)))
                        Case TYPE_ES
                            itmadd.SubItems(1) = CStr(DllLoadResString(CLng(5083)))
                    End Select
                    
                    'Adresse
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_DONNEES)
                    If IsNull(VntTempo) Then
                        itmadd.SubItems(2) = CHAINE_VIDE
                    Else
                        itmadd.SubItems(2) = CStr(VntTempo)
                    End If
                    
                    'bloc
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDBLOC_DONNEES)
                    If IsNull(VntTempo) Then
                        usIDBloc = 0
                    Else
                        usIDBloc = CLng(VntTempo)
                    End If
                    
                    If (usIDBloc > 0) Then
                        For Y = 1 To Cptbloc
                            If (TabBloc(Y).usIdType = usIDBloc) Then
                                itmadd.SubItems(3) = TabBloc(Y).szType
                                Exit For
                            End If
                        Next Y
                    Else
                        itmadd.SubItems(3) = CHAINE_VIDE
                    End If
                    
                    'format
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_DONNEES)
                    If IsNull(VntTempo) Then
                        usIDFormat = 0
                    Else
                        usIDFormat = CLng(VntTempo)
                    End If
                    
                    If (usIDFormat > 0) Then
                        For Y = 1 To M_CptFormat
                            If (M_TabFormat(Y).usIdType = usIDFormat) Then
                                itmadd.SubItems(4) = M_TabFormat(Y).szType
                                Exit For
                            End If
                        Next Y
                    Else
                        itmadd.SubItems(4) = CHAINE_VIDE
                    End If
                    
                    'nbelt
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_NBELT_DONNEES)
                    If IsNull(VntTempo) Then
                        itmadd.SubItems(5) = CHAINE_VIDE
                    Else
                        itmadd.SubItems(5) = CStr(VntTempo)
                    End If
                    
                    'Description
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_DONNEES)
                    If IsNull(VntTempo) Then
                        itmadd.SubItems(6) = CHAINE_VIDE
                    Else
                        itmadd.SubItems(6) = CStr(VntTempo)
                    End If
                    CptVisible = CptVisible + 1
                End If
                cptElement = cptElement + 1
                If cptElement Mod MAX_PASSAGE_EVENT = 0 Then    ' tous les MAX_PASSAGE_EVENT passages
                   DoEvents   ' on rend la main
                End If
                
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
            Next i
        End If
        
        fMainForm.sbStatusBar.Panels(1).Text = DllLoadResString(CLng(5092)) & CHAINE_ESPACE & CptVisible
    End If
End Sub
        
Sub MajListeVarLog()

    cptElement = 0
    
    If (M_Init = False) Then
        'seulement le fitre
        If ComboFiltre.Text = CHAINE_VIDE Then
            ComboFiltre.Text = CH_ETOILE
        End If
                
        'clear des entetes de colonnes
        lvListView.ColumnHeaders.Clear
        'Add les entetes de colonnes
        'Mnemo
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5006)))
        'Description
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5007)))
        'equation
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5099)))
        
        'Set the view property of the Listview control to Report view
        lvListView.View = lvwReport
        
        'clear des entetes de colonnes
        lvListView.ListItems.Clear
        Texte = "SELECT * FROM " & TABLE_VARLOG & " WHERE " & COL_MNEMO_VARLOG _
             & " LIKE '" & ComboFiltre.Text & "'"
        
        'recherche l'eq select.
        If Me.ComboEq.Text <> DllLoadResString(5161) Then
            If (ComboEq.Text = CStr(DllLoadResString(CLng(5389)))) Then
                Texte = Texte & " AND " & COL_IDEQ_VARLOG & " = 0"
            Else
                For i = 1 To M_CptEq
                    If (ComboEq.Text = M_TabEq(i).szType) Then
                         Texte = Texte & " AND " & COL_IDEQ_VARLOG & " = " & M_TabEq(i).usIdType
                        Exit For
                    End If
                Next i
            End If
        End If
        
        'ouvrir la table des VAR LOG
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        CptVisible = 0
        If (cpt > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
            For i = 1 To cpt
                'id
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_VARLOG)
                If IsNull(VntTempo) Then
                    IDVar = 0
                Else
                    IDVar = CLng(VntTempo)
                End If
            
                'on test si c'est donnees doit être visible
                bNonVisible = False
                For Y = 0 To G_TabProjets(G_IndProjetSelect).usCptIDListe - 1
                    If (G_TabProjets(G_IndProjetSelect).TabIDType(Y).lID = IDVar) And _
                     (G_TabProjets(G_IndProjetSelect).TabIDType(Y).usType = DEVIO_DATA_LOGICAL) Then
                        bNonVisible = True
                        Exit For
                    End If
                Next Y
                
                If (bNonVisible = False) Then
                    'Mnemo
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_VARLOG)
                    If IsNull(VntTempo) Then
                        Set itmadd = lvListView.ListItems.Add(Text:=CHAINE_VIDE)
                    Else
                        Set itmadd = lvListView.ListItems.Add(Text:=CStr(VntTempo))
                    End If
                    'Description
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_VARLOG)
                    If IsNull(VntTempo) Then
                        itmadd.SubItems(1) = CHAINE_VIDE
                    Else
                        itmadd.SubItems(1) = CStr(VntTempo)
                    End If
                    
                    'equation
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EQUATION_VARLOG)
                    If IsNull(VntTempo) Then
                        itmadd.SubItems(2) = CHAINE_VIDE
                    Else
                        itmadd.SubItems(2) = CStr(VntTempo)
                    End If
                    CptVisible = CptVisible + 1
                End If
                cptElement = cptElement + 1
                If cptElement Mod MAX_PASSAGE_EVENT = 0 Then    ' tous les MAX_PASSAGE_EVENT passages
                   DoEvents   ' on rend la main
                End If
                
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
            Next i
        End If
    End If
    fMainForm.sbStatusBar.Panels(1).Text = DllLoadResString(CLng(5092)) & CHAINE_ESPACE & CptVisible
End Sub

Sub MajListeVarAlarm()

    cptElement = 0
    
    If (M_Init = False) Then
        'seulement le fitre
        If ComboFiltre.Text = CHAINE_VIDE Then
            ComboFiltre.Text = CH_ETOILE
        End If
                
        'clear des entetes de colonnes
        lvListView.ColumnHeaders.Clear
        'Add les entetes de colonnes
        'Mnemo
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5006)))
        'Description
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5007)))
        'equation
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5099)))
        
        'Set the view property of the Listview control to Report view
        lvListView.View = lvwReport
        
        'clear des entetes de colonnes
        lvListView.ListItems.Clear
        Texte = "SELECT * FROM " & TABLE_VARALARM & " WHERE " & COL_MNEMO_VARALARM _
             & " LIKE '" & ComboFiltre.Text & "'"
        
        'recherche l'eq select.
        If Me.ComboEq.Text <> DllLoadResString(5161) Then
            If (ComboEq.Text = CStr(DllLoadResString(CLng(5389)))) Then
                Texte = Texte & " AND " & COL_IDEQ_VARALARM & " = 0"
            Else
                For i = 1 To M_CptEq
                    If (ComboEq.Text = M_TabEq(i).szType) Then
                         Texte = Texte & " AND " & COL_IDEQ_VARALARM & " = " & M_TabEq(i).usIdType
                        Exit For
                    End If
                Next i
            End If
        End If
        
        'ouvrir la table des VAR alarm
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        CptVisible = 0
        If (cpt > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
            For i = 1 To cpt
                'id
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_VARALARM)
                If IsNull(VntTempo) Then
                    IDVar = 0
                Else
                    IDVar = CLng(VntTempo)
                End If
            
                'on test si c'est donnees doit être visible
                bNonVisible = False
                For Y = 0 To G_TabProjets(G_IndProjetSelect).usCptIDListe - 1
                    If (G_TabProjets(G_IndProjetSelect).TabIDType(Y).lID = IDVar) And _
                     (G_TabProjets(G_IndProjetSelect).TabIDType(Y).usType = DEVIO_DATA_ALARM) Then
                        bNonVisible = True
                        Exit For
                    End If
                Next Y
                
                If (bNonVisible = False) Then
                    'Mnemo
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_VARALARM)
                    If IsNull(VntTempo) Then
                        Set itmadd = lvListView.ListItems.Add(Text:=CHAINE_VIDE)
                    Else
                        Set itmadd = lvListView.ListItems.Add(Text:=CStr(VntTempo))
                    End If
                    'Description
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_VARALARM)
                    If IsNull(VntTempo) Then
                        itmadd.SubItems(1) = CHAINE_VIDE
                    Else
                        itmadd.SubItems(1) = CStr(VntTempo)
                    End If
                    
                    'equation
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EQUATION_VARALARM)
                    If IsNull(VntTempo) Then
                        itmadd.SubItems(2) = CHAINE_VIDE
                    Else
                        itmadd.SubItems(2) = CStr(VntTempo)
                    End If
                    CptVisible = CptVisible + 1
                End If
                cptElement = cptElement + 1
                If cptElement Mod MAX_PASSAGE_EVENT = 0 Then    ' tous les MAX_PASSAGE_EVENT passages
                   DoEvents   ' on rend la main
                End If
                
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
            Next i
        End If
    End If
    fMainForm.sbStatusBar.Panels(1).Text = DllLoadResString(CLng(5092)) & CHAINE_ESPACE & CptVisible
End Sub

Sub MajListeVarPhy()

    cptElement = 0
    
    If (M_Init = False) Then
    
        'seulement le fitre
        If ComboFiltre.Text = CHAINE_VIDE Then
            ComboFiltre.Text = CH_ETOILE
        End If
    
        Texte = "SELECT * FROM " & TABLE_VARPHYSI & " WHERE " & COL_MNEMO_VARPHYSI _
            & " LIKE '" & ComboFiltre.Text & "'"
            
        'recherche l'eq select.
        If Me.ComboEq.Text <> DllLoadResString(5161) Then
            If (ComboEq.Text = CStr(DllLoadResString(CLng(5389)))) Then
                Texte = Texte & " AND " & COL_IDEQ_VARPHYSI & " = 0"
            Else
                For i = 1 To M_CptEq
                    If (ComboEq.Text = M_TabEq(i).szType) Then
                         Texte = Texte & " AND " & COL_IDEQ_VARPHYSI & " = " & M_TabEq(i).usIdType
                        Exit For
                    End If
                Next i
            End If
        End If
        
        'clear des entetes de colonnes
        lvListView.ColumnHeaders.Clear
        'Add les entetes de colonnes
        'Mnemo
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5006)))
        'Description
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5007)))
        'equation
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5099)))
        
        'Set the view property of the Listview control to Report view
        lvListView.View = lvwReport
        
        'clear des entetes de colonnes
        lvListView.ListItems.Clear
        'ouvrir la table des VAR LOG
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        CptVisible = 0
        If (cpt > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
            For i = 1 To cpt
                'id
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_VARPHYSI)
                If IsNull(VntTempo) Then
                    IDVar = 0
                Else
                    IDVar = CLng(VntTempo)
                End If
            
                'on test si c'est donnees doit être visible
                bNonVisible = False
                For Y = 0 To G_TabProjets(G_IndProjetSelect).usCptIDListe - 1
                    If (G_TabProjets(G_IndProjetSelect).TabIDType(Y).lID = IDVar) And _
                     (G_TabProjets(G_IndProjetSelect).TabIDType(Y).usType = DEVIO_DATA_PHYSICAL) Then
                        bNonVisible = True
                        Exit For
                    End If
                Next Y
                
                If (bNonVisible = False) Then
                    'Mnemo
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_VARPHYSI)
                    If IsNull(VntTempo) Then
                        Set itmadd = lvListView.ListItems.Add(Text:=CHAINE_VIDE)
                    Else
                        Set itmadd = lvListView.ListItems.Add(Text:=CStr(VntTempo))
                    End If
                    'Description
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_VARPHYSI)
                    If IsNull(VntTempo) Then
                        itmadd.SubItems(1) = CHAINE_VIDE
                    Else
                        itmadd.SubItems(1) = CStr(VntTempo)
                    End If
                    
                    'equation
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EQUATION_VARPHYSI)
                    If IsNull(VntTempo) Then
                        itmadd.SubItems(2) = CHAINE_VIDE
                    Else
                        itmadd.SubItems(2) = CStr(VntTempo)
                    End If
                    CptVisible = CptVisible + 1
                End If
                cptElement = cptElement + 1
                If cptElement Mod MAX_PASSAGE_EVENT = 0 Then    ' tous les MAX_PASSAGE_EVENT passages
                   DoEvents   ' on rend la main
                End If
            
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
            Next i

        End If
    End If
    fMainForm.sbStatusBar.Panels(1).Text = DllLoadResString(CLng(5092)) & CHAINE_ESPACE & CptVisible
End Sub

Sub MajListeVarCompt()

    cptElement = 0
    
    If (M_Init = False) Then
    
        'seulement le fitre
        If ComboFiltre.Text = CHAINE_VIDE Then
            ComboFiltre.Text = CH_ETOILE
        End If
    
        Texte = "SELECT * FROM " & TABLE_VARCOMPTEUR & " WHERE " & COL_MNEMO_VARCOMPTEUR _
            & " LIKE '" & ComboFiltre.Text & "'"
        
        'recherche l'eq select.
        If Me.ComboEq.Text <> DllLoadResString(5161) Then
            If (ComboEq.Text = CStr(DllLoadResString(CLng(5389)))) Then
                Texte = Texte & " AND " & COL_IDEQ_VARCOMPTEUR & " = 0"
            Else
                For i = 1 To M_CptEq
                    If (ComboEq.Text = M_TabEq(i).szType) Then
                         Texte = Texte & " AND " & COL_IDEQ_VARCOMPTEUR & " = " & M_TabEq(i).usIdType
                        Exit For
                    End If
                Next i
            End If
        End If
        
        'clear des entetes de colonnes
        lvListView.ColumnHeaders.Clear
        'Add les entetes de colonnes
        'Mnemo
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5006)))
        'Description
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5007)))
        'equation
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5099)))
        
        'Set the view property of the Listview control to Report view
        lvListView.View = lvwReport
        
        'clear des entetes de colonnes
        lvListView.ListItems.Clear
        'ouvrir la table des VAR LOG
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        CptVisible = 0
        If (cpt > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
            For i = 1 To cpt
                'id
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_VARCOMPTEUR)
                If IsNull(VntTempo) Then
                    IDVar = 0
                Else
                    IDVar = CLng(VntTempo)
                End If
            
                'on test si ce canal doit être visible
                bNonVisible = False
                For Y = 0 To G_TabProjets(G_IndProjetSelect).usCptIDListe - 1
                    If (G_TabProjets(G_IndProjetSelect).TabIDType(Y).lID = IDVar) And _
                        (G_TabProjets(G_IndProjetSelect).TabIDType(Y).usType = DEVIO_DATA_COUNTER) Then
                        bNonVisible = True
                        Exit For
                    End If
                Next Y
                
                If (bNonVisible = False) Then
            
                    'Mnemo
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_VARCOMPTEUR)
                    If IsNull(VntTempo) Then
                        Set itmadd = lvListView.ListItems.Add(Text:=CHAINE_VIDE)
                    Else
                        Set itmadd = lvListView.ListItems.Add(Text:=CStr(VntTempo))
                    End If
                    'Description
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_VARCOMPTEUR)
                    If IsNull(VntTempo) Then
                        itmadd.SubItems(1) = CHAINE_VIDE
                    Else
                        itmadd.SubItems(1) = CStr(VntTempo)
                    End If
                    
                    'equation
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EQUATION_VARCOMPTEUR)
                    If IsNull(VntTempo) Then
                        itmadd.SubItems(2) = CHAINE_VIDE
                    Else
                        itmadd.SubItems(2) = CStr(VntTempo)
                    End If
                    
                End If
                
                CptVisible = CptVisible + 1
                cptElement = cptElement + 1
                If cptElement Mod MAX_PASSAGE_EVENT = 0 Then    ' tous les MAX_PASSAGE_EVENT passages
                   DoEvents   ' on rend la main
                End If
                
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
            Next i
        End If
    End If
   fMainForm.sbStatusBar.Panels(1).Text = DllLoadResString(CLng(5092)) & CHAINE_ESPACE & CptVisible
End Sub

Sub MajListeVarChrono()

    cptElement = 0
    
    If (M_Init = False) Then
    
        'seulement le fitre
        If ComboFiltre.Text = CHAINE_VIDE Then
            ComboFiltre.Text = CH_ETOILE
        End If
    
        'clear des entetes de colonnes
        lvListView.ColumnHeaders.Clear
        'Add les entetes de colonnes
        'Mnemo
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5006)))
        'Description
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5007)))
        'equation start
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5104)))
        'equation start
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5105)))
        
        'Set the view property of the Listview control to Report view
        lvListView.View = lvwReport
        
        'clear des entetes de colonnes
        lvListView.ListItems.Clear
        
        Texte = "SELECT * FROM " & TABLE_VARCHRONO & " WHERE " & COL_MNEMO_VARCHRONO _
            & " LIKE '" & ComboFiltre.Text & "'"
            
        'recherche l'eq select.
        If Me.ComboEq.Text <> DllLoadResString(5161) Then
            If (ComboEq.Text = CStr(DllLoadResString(CLng(5389)))) Then
                Texte = Texte & " AND " & COL_IDEQ_VARCHRONO & " = 0"
            Else
                For i = 1 To M_CptEq
                    If (ComboEq.Text = M_TabEq(i).szType) Then
                         Texte = Texte & " AND " & COL_IDEQ_VARCHRONO & " = " & M_TabEq(i).usIdType
                        Exit For
                    End If
                Next i
            End If
        End If
        
        'ouvrir la table
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        CptVisible = 0
        If (cpt > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
            For i = 1 To cpt
                'id
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_VARCHRONO)
                If IsNull(VntTempo) Then
                    IDVar = 0
                Else
                    IDVar = CLng(VntTempo)
                End If
            
                'on test si ce canal doit être visible
                bNonVisible = False
                For Y = 0 To G_TabProjets(G_IndProjetSelect).usCptIDListe - 1
                    If (G_TabProjets(G_IndProjetSelect).TabIDType(Y).lID = IDVar) And _
                        (G_TabProjets(G_IndProjetSelect).TabIDType(Y).usType = DEVIO_DATA_CHRONOMETER) Then
                        bNonVisible = True
                        Exit For
                    End If
                Next Y
                
                If (bNonVisible = False) Then
                
                    'Mnemo
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_VARCHRONO)
                    If IsNull(VntTempo) Then
                        Set itmadd = lvListView.ListItems.Add(Text:=CHAINE_VIDE)
                    Else
                        Set itmadd = lvListView.ListItems.Add(Text:=CStr(VntTempo))
                    End If
                    'Description
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_VARCHRONO)
                    If IsNull(VntTempo) Then
                        itmadd.SubItems(1) = CHAINE_VIDE
                    Else
                        itmadd.SubItems(1) = CStr(VntTempo)
                    End If
                    
                    'equation start
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_STARTEQUATION_VARCHRONO)
                    If IsNull(VntTempo) Then
                        itmadd.SubItems(2) = CHAINE_VIDE
                    Else
                        itmadd.SubItems(2) = CStr(VntTempo)
                    End If
                    'equation stop
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_STOPEQUATION_VARCHRONO)
                    If IsNull(VntTempo) Then
                        itmadd.SubItems(3) = CHAINE_VIDE
                    Else
                        itmadd.SubItems(3) = CStr(VntTempo)
                    End If
                    CptVisible = CptVisible + 1
                End If
                cptElement = cptElement + 1
                If cptElement Mod MAX_PASSAGE_EVENT = 0 Then    ' tous les MAX_PASSAGE_EVENT passages
                   DoEvents   ' on rend la main
                End If
                
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
            Next i
        End If
    End If
    fMainForm.sbStatusBar.Panels(1).Text = DllLoadResString(CLng(5092)) & CHAINE_ESPACE & CptVisible
End Sub
                    
Sub MajListeCartes()
Dim TabType() As TableType
Dim rs As Recordset
Dim cptTypeCarte As Long
Dim IDCarte As Long

    cpt = 0

    If (M_Init = False) Then
        'seulement le fitre
        If ComboFiltre.Text = CHAINE_VIDE Then
            ComboFiltre.Text = CH_ETOILE
        End If
               
        Texte = "SELECT * FROM " & TABLE_CARTES & " WHERE " & COL_MNEMO_CARTES _
             & " LIKE '" & ComboFiltre.Text & "'"
        Texte = Texte & G_szFiltreSup
            
        'recuperer la liste des types de carte
        'Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        'G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_TYPECARTES)
        'cptTypeCarte = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        Set rs = G_DbDevioStudio.OpenRecordset(TDB_TYPECARD)
        cptTypeCarte = rs.RecordCount
        
        If (cptTypeCarte > 0) Then
            'G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            'cptTypeCarte = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            'G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
            rs.MoveLast
            cptTypeCarte = rs.RecordCount
            rs.MoveFirst
            ReDim TabType(cptTypeCarte)
        End If
        
        For i = 1 To cptTypeCarte
            'recupere l'id du type carte
            'VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_TYPECARTES)
            VntTempo = rs(COL_TYPECARD_ID)
            If IsNull(VntTempo) Then
                TabType(i).usIdType = 0
            Else
                TabType(i).usIdType = CLng(VntTempo)
            End If
            'recupere le type carte
            'VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_TYPECARTES)
            VntTempo = rs(COL_TYPECARD_NAME)
            If IsNull(VntTempo) Then
                TabType(i).szType = CHAINE_VIDE
            Else
                TabType(i).szType = CStr(VntTempo)
            End If
            'G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
            rs.MoveNext
        Next i
    
        'clear des entetes de colonnes
        lvListView.ColumnHeaders.Clear
        'Add les entetes de colonnes
        'Mnemo
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5006)))
        'Description
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5007)))
        'Type
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5010)))
        'Adresse
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5008)))
        'Parametre
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5009)))
        
    
        'Set the view property of the Listview control to Report view
        lvListView.View = lvwReport
        
        'clear des entetes de colonnes
        lvListView.ListItems.Clear
        'ouvrir la table des cartes
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        CptVisible = 0
        If (cpt > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst

            For i = 1 To cpt
                'id
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_CARTES)
                If IsNull(VntTempo) Then
                    IDCarte = 0
                Else
                    IDCarte = CLng(VntTempo)
                End If
            
                'on test si ce canal doit être visible
                bNonVisible = False
                For Y = 0 To G_TabProjets(G_IndProjetSelect).usCptIDListe - 1
                    If (G_TabProjets(G_IndProjetSelect).TabIDType(Y).lID = IDCarte) And _
                        (G_TabProjets(G_IndProjetSelect).TabIDType(Y).usType = DEVIO_BOARD) Then
                        bNonVisible = True
                        Exit For
                    End If
                Next Y
                
                If (bNonVisible = False) Then
            
                    'Mnemo
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_CARTES)
                    If IsNull(VntTempo) Then
                        Set itmadd = lvListView.ListItems.Add(Text:=CHAINE_VIDE)
                    Else
                        Set itmadd = lvListView.ListItems.Add(Text:=CStr(VntTempo))
                    End If
                    'Description
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_CARTES)
                    If IsNull(VntTempo) Then
                        itmadd.SubItems(1) = CHAINE_VIDE
                    Else
                        itmadd.SubItems(1) = CStr(VntTempo)
                    End If
                    
                    'Type
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_CARTES)
                    If IsNull(VntTempo) Then
                        itmadd.SubItems(2) = CHAINE_VIDE
                    Else
                        For Y = 0 To cptTypeCarte
                            If (CLng(VntTempo) = TabType(Y).usIdType) Then
                                itmadd.SubItems(2) = TabType(Y).szType
                                Exit For
                            End If
                        Next Y
                    End If
                    
                    'Adresse
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_CARTES)
                    If IsNull(VntTempo) Then
                        itmadd.SubItems(3) = CHAINE_VIDE
                    Else
                        itmadd.SubItems(3) = CStr(VntTempo)
                    End If
                    
                    
                    'Parametre
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_CARTES)
                    If IsNull(VntTempo) Then
                        itmadd.SubItems(4) = CHAINE_VIDE
                    Else
                        itmadd.SubItems(4) = CStr(VntTempo)
                    End If
                    CptVisible = CptVisible + 1
                End If
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
            Next i
        End If
    End If
    
    fMainForm.sbStatusBar.Panels(1).Text = DllLoadResString(CLng(5092)) & CHAINE_ESPACE & CptVisible
End Sub

Sub MajListeInterfCanal()
Dim TabType() As TableType
Dim rs As Recordset
Dim cptTypeInterfCanal As Long
Dim IDInterfCannal As Long

    cpt = 0
    If (M_Init = False) Then
        'seulement le fitre
        If ComboFiltre.Text = CHAINE_VIDE Then
            ComboFiltre.Text = CH_ETOILE
        End If
               
        Texte = "SELECT * FROM " & TABLE_INTERFCANAL & " WHERE " & COL_MNEMO_INTERFCANAL _
             & " LIKE '" & ComboFiltre.Text & "'"
        Texte = Texte & G_szFiltreSup
        
        'recuperer la liste des types d'interf canal
        'Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        'G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_TYPEINTERFCANAL)
        'cptTypeInterfCanal = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        'Set rs = G_DbDevioStudio.OpenRecordset(TDB_TYPELINKIC)
        Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TDB_TYPELINKIC)
        cptTypeInterfCanal = rs.RecordCount
        
        If (cptTypeInterfCanal > 0) Then
            'G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            'cptTypeInterfCanal = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            'G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
            rs.MoveLast
            cptTypeInterfCanal = rs.RecordCount
            rs.MoveFirst
            ReDim TabType(cptTypeInterfCanal)
        End If
        
        For i = 1 To cptTypeInterfCanal
            'recupere l'id du type carte
            'VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_TYPEINTERFCANAL)
            VntTempo = rs(COL_TYPELINKIC_ID)
            If IsNull(VntTempo) Then
                TabType(i).usIdType = 0
            Else
                TabType(i).usIdType = CLng(VntTempo)
            End If
            'recupere le type carte
            'VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_TYPEINTERFCANAL)
            VntTempo = rs(COL_TYPELINKIC_NAME)
            If IsNull(VntTempo) Then
                TabType(i).szType = CHAINE_VIDE
            Else
                TabType(i).szType = CStr(VntTempo)
            End If
            'G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
            rs.MoveNext
        Next i
    
        'clear des entetes de colonnes
        lvListView.ColumnHeaders.Clear
        'Add les entetes de colonnes
        'Mnemo
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5006)))
        'Description
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5007)))
        'Type
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5010)))
        'Executable Associé
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5039)))
        'Arguments
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5040)))
        
    
        'Set the view property of the Listview control to Report view
        lvListView.View = lvwReport
        
        'clear des colones
        lvListView.ListItems.Clear
        'ouvrir la table des interf canal
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        CptVisible = 0
        If (cpt > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
            For i = 1 To cpt
                'id
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_INTERFCANAL)
                If IsNull(VntTempo) Then
                    IDInterfCannal = 0
                Else
                    IDInterfCannal = CLng(VntTempo)
                End If
            
                'on test si ce canal doit être visible
                bNonVisible = False
                For Y = 0 To G_TabProjets(G_IndProjetSelect).usCptIDListe - 1
                    If (G_TabProjets(G_IndProjetSelect).TabIDType(Y).lID = IDInterfCannal) And _
                        (G_TabProjets(G_IndProjetSelect).TabIDType(Y).usType = DEVIO_CHANNEL_INTERFACE) Then
                        bNonVisible = True
                        Exit For
                    End If
                Next Y
                
                If (bNonVisible = False) Then
                
                    'Mnemo
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_INTERFCANAL)
                    If IsNull(VntTempo) Then
                        Set itmadd = lvListView.ListItems.Add(Text:=CHAINE_VIDE)
                    Else
                        Set itmadd = lvListView.ListItems.Add(Text:=CStr(VntTempo))
                    End If
                    'Description
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_INTERFCANAL)
                    If IsNull(VntTempo) Then
                        itmadd.SubItems(1) = CHAINE_VIDE
                    Else
                        itmadd.SubItems(1) = CStr(VntTempo)
                    End If
                    
                    'Type
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_INTERFCANAL)
                    If IsNull(VntTempo) Then
                        itmadd.SubItems(2) = CHAINE_VIDE
                    Else
                        For Y = 0 To cptTypeInterfCanal
                            If (CLng(VntTempo) = TabType(Y).usIdType) Then
                                itmadd.SubItems(2) = TabType(Y).szType
                                Exit For
                            End If
                        Next Y
                    End If
                    
                    'Executable
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_FICHIER_INTERFCANAL)
                    If IsNull(VntTempo) Then
                        itmadd.SubItems(3) = CHAINE_VIDE
                    Else
                        itmadd.SubItems(3) = CStr(VntTempo)
                    End If
                    
                    
                    'arguments
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARG_INTERFCANAL)
                    If IsNull(VntTempo) Then
                        itmadd.SubItems(4) = CHAINE_VIDE
                    Else
                        itmadd.SubItems(4) = CStr(VntTempo)
                    End If
                    CptVisible = CptVisible + 1
                End If
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
            Next i
            
        End If
        
    End If
    
    fMainForm.sbStatusBar.Panels(1).Text = DllLoadResString(CLng(5092)) & CHAINE_ESPACE & CptVisible

End Sub
Sub MajListeCanal()
Dim TabInterf() As TableType
Dim TabCartes() As TableType
Dim TabParam() As TableType
Dim CptInterf As Long
Dim CptCartes As Long
Dim CptParam As Long
Dim IDCannal As Long

    cpt = 0
    If (M_Init = False) Then
        'seulement le fitre
        If ComboFiltre.Text = CHAINE_VIDE Then
            ComboFiltre.Text = CH_ETOILE
        End If
               
        Texte = "SELECT * FROM " & TABLE_CANAL & " WHERE " & COL_MNEMO_CANAL _
             & " LIKE '" & ComboFiltre.Text & "'"
        Texte = Texte & G_szFiltreSup
        
        'Charger la combo interf canal
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_INTERFCANAL)
        CptInterf = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If (CptInterf > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            CptInterf = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
            ReDim TabInterf(CptInterf)
        End If
        For i = 1 To CptInterf
            'recupere l'ID
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_INTERFCANAL)
            If IsNull(VntTempo) Then
                TabInterf(i).usIdType = 0
            Else
                TabInterf(i).usIdType = CLng(VntTempo)
            End If
            'recupere le mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_INTERFCANAL)
            If IsNull(VntTempo) Then
                TabInterf(i).szType = CHAINE_VIDE
            Else
                TabInterf(i).szType = CStr(VntTempo)
            End If
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
        
        'Charger la combo carte
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_CARTES)
        CptCartes = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If (CptCartes > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            CptCartes = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
            ReDim TabCartes(CptCartes)
        End If
        For i = 1 To CptCartes
            'recupere l'ID
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_CARTES)
            If IsNull(VntTempo) Then
                TabCartes(i).usIdType = 0
            Else
                TabCartes(i).usIdType = CLng(VntTempo)
            End If
            'recupere le mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_CARTES)
            If IsNull(VntTempo) Then
                TabCartes(i).szType = CHAINE_VIDE
            Else
                TabCartes(i).szType = CStr(VntTempo)
            End If
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
        
        'Charger la combo param canal
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_PARAMCANAL)
        CptParam = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If (CptParam > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            CptParam = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
            ReDim TabParam(CptParam)
        End If
        For i = 1 To CptParam
            'recupere l'ID
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_PARAMCANAL)
            If IsNull(VntTempo) Then
                TabParam(i).usIdType = 0
            Else
                TabParam(i).usIdType = CLng(VntTempo)
            End If
            'recupere le mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_PARAMCANAL)
            If IsNull(VntTempo) Then
                TabParam(i).szType = CHAINE_VIDE
            Else
                TabParam(i).szType = CStr(VntTempo)
            End If
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
    
        'clear des entetes de colonnes
        lvListView.ColumnHeaders.Clear
        'Add les entetes de colonnes
        'Mnemo
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5006)))
        'Description
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5007)))
        'interface canal
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5043)))
        'cartes
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5019)))
        'param canal
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5053)))
        
    
        'Set the view property of the Listview control to Report view
        lvListView.View = lvwReport
        
        'clear des entetes de colonnes
        lvListView.ListItems.Clear
        'ouvrir la table canal
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        CptVisible = 0
        If (cpt > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
            For i = 1 To cpt
                'id
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_CANAL)
                If IsNull(VntTempo) Then
                    IDCannal = 0
                Else
                    IDCannal = CLng(VntTempo)
                End If
            
                'on test si ce canal doit être visible
                bNonVisible = False
                For Y = 0 To G_TabProjets(G_IndProjetSelect).usCptIDListe - 1
                    If (G_TabProjets(G_IndProjetSelect).TabIDType(Y).lID = IDCannal) And _
                        (G_TabProjets(G_IndProjetSelect).TabIDType(Y).usType = DEVIO_CHANNEL) Then
                        bNonVisible = True
                        Exit For
                    End If
                Next Y
                
                If (bNonVisible = False) Then
            
                    'Mnemo
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_CANAL)
                    If IsNull(VntTempo) Then
                        Set itmadd = lvListView.ListItems.Add(Text:=CHAINE_VIDE)
                    Else
                        Set itmadd = lvListView.ListItems.Add(Text:=CStr(VntTempo))
                    End If
                    'Description
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_CANAL)
                    If IsNull(VntTempo) Then
                        itmadd.SubItems(1) = CHAINE_VIDE
                    Else
                        itmadd.SubItems(1) = CStr(VntTempo)
                    End If
                    
                    'Interf canal
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDINTERFCANAL_CANAL)
                    If IsNull(VntTempo) Then
                        itmadd.SubItems(2) = CHAINE_VIDE
                    Else
                        For Y = 0 To CptInterf
                            If (TabInterf(Y).usIdType = CLng(VntTempo)) Then
                                itmadd.SubItems(2) = TabInterf(Y).szType
                            End If
                        Next Y
                    End If
                    'carte
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDCARTE_CANAL)
                    If IsNull(VntTempo) Then
                        itmadd.SubItems(3) = CHAINE_VIDE
                    Else
                        For Y = 0 To CptCartes
                            If (TabCartes(Y).usIdType = CLng(VntTempo)) Then
                                itmadd.SubItems(3) = TabCartes(Y).szType
                            End If
                        Next Y
                    End If
                    'param canal
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDPARAMCANAL_CANAL)
                    If IsNull(VntTempo) Then
                        itmadd.SubItems(4) = CHAINE_VIDE
                    Else
                        For Y = 0 To CptParam
                            If (TabParam(Y).usIdType = CLng(VntTempo)) Then
                                itmadd.SubItems(4) = TabParam(Y).szType
                            End If
                        Next Y
                    End If
                    CptVisible = CptVisible + 1
                End If
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
            Next i
            
        End If
    End If
    fMainForm.sbStatusBar.Panels(1).Text = DllLoadResString(CLng(5092)) & CHAINE_ESPACE & CptVisible
End Sub
Sub MajListeParamCanal()
Dim IDParamCanal As Long
Dim Vitesse As Long

    cpt = 0
    If (M_Init = False) Then
        'seulement le fitre
        If ComboFiltre.Text = CHAINE_VIDE Then
            ComboFiltre.Text = CH_ETOILE
        End If
               
        Texte = "SELECT * FROM " & TABLE_PARAMCANAL & " WHERE " & COL_MNEMO_PARAMCANAL _
             & " LIKE '" & ComboFiltre.Text & "'"
        Texte = Texte & G_szFiltreSup
        
        'clear des entetes de colonnes
        lvListView.ColumnHeaders.Clear
        'Add les entetes de colonnes
        'Mnemo
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5006)))
        'Description
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5007)))
        'Parametre
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5009)))
        'Type Serie
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5047)))
        
    
        'Set the view property of the Listview control to Report view
        lvListView.View = lvwReport
        
        'clear des entetes de colonnes
        lvListView.ListItems.Clear
        'ouvrir la table param canal
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        CptVisible = 0
        If (cpt > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
            For i = 1 To cpt
                'id
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_PARAMCANAL)
                If IsNull(VntTempo) Then
                    IDParamCanal = 0
                Else
                    IDParamCanal = CLng(VntTempo)
                End If
            
                'on test si ce canal doit être visible
                bNonVisible = False
                For Y = 0 To G_TabProjets(G_IndProjetSelect).usCptIDListe - 1
                    If (G_TabProjets(G_IndProjetSelect).TabIDType(Y).lID = IDParamCanal) And _
                        (G_TabProjets(G_IndProjetSelect).TabIDType(Y).usType = DEVIO_CHANNEL_PARAMETERS) Then
                        bNonVisible = True
                        Exit For
                    End If
                Next Y
                
                If (bNonVisible = False) Then
                
                    'Mnemo
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_PARAMCANAL)
                    If IsNull(VntTempo) Then
                        Set itmadd = lvListView.ListItems.Add(Text:=CHAINE_VIDE)
                    Else
                        Set itmadd = lvListView.ListItems.Add(Text:=CStr(VntTempo))
                    End If
                    'Description
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_PARAMCANAL)
                    If IsNull(VntTempo) Then
                        itmadd.SubItems(1) = CHAINE_VIDE
                    Else
                        itmadd.SubItems(1) = CStr(VntTempo)
                    End If
                    
                    'Parametre
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAM_PARAMCANAL)
                    If IsNull(VntTempo) Then
                        itmadd.SubItems(2) = CHAINE_VIDE
                    Else
                        itmadd.SubItems(2) = CStr(VntTempo)
                    End If
                    
                    'Type serie
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_VITESSE_PARAMCANAL)
                    If IsNull(VntTempo) Then
                        Vitesse = 0
                    Else
                        Vitesse = CLng(VntTempo)
                    End If
                    
                    If (Vitesse > 0) Then
                        itmadd.SubItems(3) = DllLoadResString(CLng(5058))
                    Else
                        itmadd.SubItems(3) = DllLoadResString(CLng(5059))
                    End If
                    CptVisible = CptVisible + 1
                End If
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
            Next i
            
        End If
    End If
    fMainForm.sbStatusBar.Panels(1).Text = DllLoadResString(CLng(5092)) & CHAINE_ESPACE & CptVisible

End Sub
Sub MajListeInterfEq()
Dim TabType() As TableType
Dim CptCartes As Long
Dim IDInterfEq As Long

    cpt = 0
    If (M_Init = False) Then
        'seulement le fitre
        If ComboFiltre.Text = CHAINE_VIDE Then
            ComboFiltre.Text = CH_ETOILE
        End If
               
        Texte = "SELECT * FROM " & TABLE_INTERFEQ & " WHERE " & COL_MNEMO_INTERFEQ _
             & " LIKE '" & ComboFiltre.Text & "'"
        Texte = Texte & G_szFiltreSup
        'recuperer la liste des cartes
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_CARTES)
        CptCartes = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If (CptCartes > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            CptCartes = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
            ReDim TabType(CptCartes)
        End If
        For i = 1 To CptCartes
            'recupere l'id carte
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_CARTES)
            If IsNull(VntTempo) Then
                TabType(i).usIdType = 0
            Else
                TabType(i).usIdType = CLng(VntTempo)
            End If
            'recupere le mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_CARTES)
            If IsNull(VntTempo) Then
                TabType(i).szType = CHAINE_VIDE
            Else
                TabType(i).szType = CStr(VntTempo)
            End If
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
        
        'clear des entetes de colonnes
        lvListView.ColumnHeaders.Clear
        'Add les entetes de colonnes
        'Mnemo
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5006)))
        'Description
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5007)))
        'cartes
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5019)))
        'Executable Associé
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5039)))
        'Arguments
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5040)))
        
    
        'Set the view property of the Listview control to Report view
        lvListView.View = lvwReport
        
        'clear des colones
        lvListView.ListItems.Clear
        'ouvrir la table des interf Eq
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        CptVisible = 0
        If (cpt > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
            For i = 1 To cpt
                'id
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_INTERFEQ)
                If IsNull(VntTempo) Then
                    IDInterfEq = 0
                Else
                    IDInterfEq = CLng(VntTempo)
                End If
            
                'on test si ce canal doit être visible
                bNonVisible = False
                For Y = 0 To G_TabProjets(G_IndProjetSelect).usCptIDListe - 1
                    If (G_TabProjets(G_IndProjetSelect).TabIDType(Y).lID = IDInterfEq) And _
                        (G_TabProjets(G_IndProjetSelect).TabIDType(Y).usType = DEVIO_EQUIPMENT_INTERFACE) Then
                        bNonVisible = True
                        Exit For
                    End If
                Next Y
                
                If (bNonVisible = False) Then
                
                    'Mnemo
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_INTERFEQ)
                    If IsNull(VntTempo) Then
                        Set itmadd = lvListView.ListItems.Add(Text:=CHAINE_VIDE)
                    Else
                        Set itmadd = lvListView.ListItems.Add(Text:=CStr(VntTempo))
                    End If
                    'Description
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_INTERFEQ)
                    If IsNull(VntTempo) Then
                        itmadd.SubItems(1) = CHAINE_VIDE
                    Else
                        itmadd.SubItems(1) = CStr(VntTempo)
                    End If
                    
                    'cartes
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDCARTES_INTERFEQ)
                    If IsNull(VntTempo) Then
                        itmadd.SubItems(2) = CHAINE_VIDE
                    Else
                        For Y = 0 To CptCartes
                            If (CLng(VntTempo) = TabType(Y).usIdType) Then
                                itmadd.SubItems(2) = TabType(Y).szType
                                Exit For
                            End If
                        Next Y
                    End If
                    
                    'Executable
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_FICHIER_INTERFEQ)
                    If IsNull(VntTempo) Then
                        itmadd.SubItems(3) = CHAINE_VIDE
                    Else
                        itmadd.SubItems(3) = CStr(VntTempo)
                    End If
                    
                    
                    'arguments
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARG_INTERFEQ)
                    If IsNull(VntTempo) Then
                        itmadd.SubItems(4) = CHAINE_VIDE
                    Else
                        itmadd.SubItems(4) = CStr(VntTempo)
                    End If
                    CptVisible = CptVisible + 1
                End If
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
            Next i
            
        End If
        
    End If
    fMainForm.sbStatusBar.Panels(1).Text = DllLoadResString(CLng(5092)) & CHAINE_ESPACE & CptVisible

End Sub
Sub MajListeEq()
Dim TabInterf() As TableType
Dim CptInterf As Long
Dim TabCanal() As TableType
Dim CptCanal As Long
Dim IDEq As Long

    cpt = 0
    If (M_Init = False) Then
        'seulement le fitre
        If ComboFiltre.Text = CHAINE_VIDE Then
            ComboFiltre.Text = CH_ETOILE
        End If
               
        Texte = "SELECT * FROM " & TABLE_EQ & " WHERE " & COL_MNEMO_EQ _
             & " LIKE '" & ComboFiltre.Text & "'"
        Texte = Texte & G_szFiltreSup
        

        'Charger la liste des  interface eq
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_INTERFEQ)
        CptInterf = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If (CptInterf > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            CptInterf = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
            ReDim TabInterf(CptInterf)
        End If
        For i = 1 To CptInterf
            'recupere l'id du type
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_INTERFEQ)
            If IsNull(VntTempo) Then
                TabInterf(i).usIdType = 0
            Else
                TabInterf(i).usIdType = CLng(VntTempo)
            End If
            'recupere le mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_INTERFEQ)
            If IsNull(VntTempo) Then
                TabInterf(i).szType = CHAINE_VIDE
            Else
                TabInterf(i).szType = CStr(VntTempo)
            End If
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
        
        'Charger la liste des canaux
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_CANAL)
        CptCanal = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If (CptCanal > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            CptCanal = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
            ReDim TabCanal(CptCanal)
        End If
        For i = 1 To CptCanal
            'recupere l'id du type
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_CANAL)
            If IsNull(VntTempo) Then
                TabCanal(i).usIdType = 0
            Else
                TabCanal(i).usIdType = CLng(VntTempo)
            End If
            'recupere le mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_CANAL)
            If IsNull(VntTempo) Then
                TabCanal(i).szType = CHAINE_VIDE
            Else
                TabCanal(i).szType = CStr(VntTempo)
            End If
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
        
        'clear des entetes de colonnes
        lvListView.ColumnHeaders.Clear
        'Add les entetes de colonnes
        'Mnemo
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5006)))
        'Description
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5007)))
        'Inter eq
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5071)))
        
    
        'Set the view property of the Listview control to Report view
        lvListView.View = lvwReport
        
        'clear des colones
        lvListView.ListItems.Clear
        'ouvrir la table des interf Eq
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        CptVisible = 0
        If (cpt > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
            For i = 1 To cpt
                'id
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_EQ)
                If IsNull(VntTempo) Then
                    IDEq = 0
                Else
                    IDEq = CLng(VntTempo)
                End If
            
                'on test si ce canal doit être visible
                bNonVisible = False
                For Y = 0 To G_TabProjets(G_IndProjetSelect).usCptIDListe - 1
                    If (G_TabProjets(G_IndProjetSelect).TabIDType(Y).lID = IDEq) And _
                        (G_TabProjets(G_IndProjetSelect).TabIDType(Y).usType = DEVIO_EQUIPMENT) Then
                        bNonVisible = True
                        Exit For
                    End If
                Next Y
                
                If (bNonVisible = False) Then
            
                    'Mnemo
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_EQ)
                    If IsNull(VntTempo) Then
                        Set itmadd = lvListView.ListItems.Add(Text:=CHAINE_VIDE)
                    Else
                        Set itmadd = lvListView.ListItems.Add(Text:=CStr(VntTempo))
                    End If
                    'Description
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_EQ)
                    If IsNull(VntTempo) Then
                        itmadd.SubItems(1) = CHAINE_VIDE
                    Else
                        itmadd.SubItems(1) = CStr(VntTempo)
                    End If
                    
                    'interf eq
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDINTERFEQ_EQ)
                    If IsNull(VntTempo) Then
                        itmadd.SubItems(2) = CHAINE_VIDE
                    Else
                        For Y = 0 To CptInterf
                            If (CLng(VntTempo) = TabInterf(Y).usIdType) Then
                                itmadd.SubItems(2) = TabInterf(Y).szType
                                Exit For
                            End If
                        Next Y
                    End If
                    CptVisible = CptVisible + 1
                End If
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
            Next i
            
        End If
    End If
    
    fMainForm.sbStatusBar.Panels(1).Text = DllLoadResString(CLng(5092)) & CHAINE_ESPACE & CptVisible

End Sub
Sub MajListeBloc()
Dim IDBloc As Long
Dim usIOType As Long

    cpt = 0
    If (M_Init = False) Then
        'seulement le fitre
        If ComboFiltre.Text = CHAINE_VIDE Then
            ComboFiltre.Text = CH_ETOILE
        End If
               
        Texte = "SELECT * FROM " & TABLE_BLOCS & " WHERE " & COL_MNEMO_BLOCS _
             & " LIKE '" & ComboFiltre.Text & "'"
        
        'recherche l'eq select.
        If Me.ComboEq.Text <> DllLoadResString(5161) Then
            For i = 1 To M_CptEq
                If (ComboEq.Text = M_TabEq(i).szType) Then
                     Texte = Texte & " AND " & COL_IDEQ_BLOCS & " = " & M_TabEq(i).usIdType
                    Exit For
                End If
            Next i
        End If
             
        Texte = Texte & G_szFiltreSup
        
        'clear des entetes de colonnes
        lvListView.ColumnHeaders.Clear
        'Add les entetes de colonnes
        'Mnemo
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5006)))
        'Description
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5007)))
        'Adresse
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5008)))
        'Type IO
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5085)))
        
        'Set the view property of the Listview control to Report view
        lvListView.View = lvwReport
        
        'clear des entetes de colonnes
        lvListView.ListItems.Clear
        'ouvrir la table des blocs
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        CptVisible = 0
        If (cpt > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
            For i = 1 To cpt
                'id
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_BLOCS)
                If IsNull(VntTempo) Then
                    IDBloc = 0
                Else
                    IDBloc = CLng(VntTempo)
                End If
            
                'on test si ce bloc doit être visible
                bNonVisible = False
                For Y = 0 To G_TabProjets(G_IndProjetSelect).usCptIDListe - 1
                    If (G_TabProjets(G_IndProjetSelect).TabIDType(Y).lID = IDBloc) And _
                        (G_TabProjets(G_IndProjetSelect).TabIDType(Y).usType = DEVIO_BLOC) Then
                        bNonVisible = True
                        Exit For
                    End If
                Next Y
                
                If (bNonVisible = False) Then
                    'Mnemo
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_BLOCS)
                    If IsNull(VntTempo) Then
                        Set itmadd = lvListView.ListItems.Add(Text:=CHAINE_VIDE)
                    Else
                        Set itmadd = lvListView.ListItems.Add(Text:=CStr(VntTempo))
                    End If
                    'Description
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_BLOCS)
                    If IsNull(VntTempo) Then
                        itmadd.SubItems(1) = CHAINE_VIDE
                    Else
                        itmadd.SubItems(1) = CStr(VntTempo)
                    End If
                    
                    'Adresse
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_BLOCS)
                    If IsNull(VntTempo) Then
                        itmadd.SubItems(2) = CHAINE_VIDE
                    Else
                        itmadd.SubItems(2) = CStr(VntTempo)
                    End If
                    
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IOTYPE_BLOCS)
                    If IsNull(VntTempo) Then
                        usIOType = TYPE_ES
                    Else
                        usIOType = CLng(VntTempo)
                    End If
                    'suivant la valeur du type IO
                    Select Case usIOType
                        Case TYPE_E
                            itmadd.SubItems(3) = DllLoadResString(CLng(5081))
                        Case TYPE_S
                            itmadd.SubItems(3) = DllLoadResString(CLng(5082))
                        Case TYPE_ES
                            itmadd.SubItems(3) = DllLoadResString(CLng(5083))
                    End Select
                    CptVisible = CptVisible + 1
                End If
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
            Next i
            
        End If
    
    End If
    
    fMainForm.sbStatusBar.Panels(1).Text = DllLoadResString(CLng(5092)) & CHAINE_ESPACE & CptVisible

End Sub
Sub MajListeHisto()
Dim IDHisto As Long

    cpt = 0
    If (M_Init = False) Then
        'seulement le fitre
        If ComboFiltre.Text = CHAINE_VIDE Then
            ComboFiltre.Text = CH_ETOILE
        End If
               
        Texte = "SELECT * FROM " & TABLE_HISTO & " WHERE " & COL_MNEMO_HISTO _
             & " LIKE '" & ComboFiltre.Text & "'"
        
        'recherche l'eq select.
        If Me.ComboEq.Text <> DllLoadResString(5161) Then
            For i = 1 To M_CptEq
                If (ComboEq.Text = M_TabEq(i).szType) Then
                     Texte = Texte & " AND " & COL_IDEQ_HISTO & " = " & M_TabEq(i).usIdType
                    Exit For
                End If
            Next i
        End If
             
        Texte = Texte & G_szFiltreSup
        
        'clear des entetes de colonnes
        lvListView.ColumnHeaders.Clear
        'Add les entetes de colonnes
        'Mnemo
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5006)))
        'Description
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5007)))
        'Adresse
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5008)))
        'rep de stockage
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5095)))
        
        'Set the view property of the Listview control to Report view
        lvListView.View = lvwReport
        
        'clear des entetes de colonnes
        lvListView.ListItems.Clear
        'ouvrir la table des histo de l'eq select
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        CptVisible = 0
        If (cpt > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
            For i = 1 To cpt
                'id
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_HISTO)
                If IsNull(VntTempo) Then
                    IDHisto = 0
                Else
                    IDHisto = CLng(VntTempo)
                End If
            
                'on test si ce canal doit être visible
                bNonVisible = False
                For Y = 0 To G_TabProjets(G_IndProjetSelect).usCptIDListe - 1
                    If (G_TabProjets(G_IndProjetSelect).TabIDType(Y).lID = IDHisto) And _
                        (G_TabProjets(G_IndProjetSelect).TabIDType(Y).usType = DEVIO_DATA_HISTORICAL) Then
                        bNonVisible = True
                        Exit For
                    End If
                Next Y
                
                If (bNonVisible = False) Then
            
                    'Mnemo
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_HISTO)
                    If IsNull(VntTempo) Then
                        Set itmadd = lvListView.ListItems.Add(Text:=CHAINE_VIDE)
                    Else
                        Set itmadd = lvListView.ListItems.Add(Text:=CStr(VntTempo))
                    End If
                    'Description
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_HISTO)
                    If IsNull(VntTempo) Then
                        itmadd.SubItems(1) = CHAINE_VIDE
                    Else
                        itmadd.SubItems(1) = CStr(VntTempo)
                    End If
                    
                    'Adresse
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_HISTO)
                    If IsNull(VntTempo) Then
                        itmadd.SubItems(2) = CHAINE_VIDE
                    Else
                        itmadd.SubItems(2) = CStr(VntTempo)
                    End If
                    
                    'rep de stock
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DIRFICHIER_HISTO)
                    If IsNull(VntTempo) Then
                        itmadd.SubItems(3) = CHAINE_VIDE
                    Else
                        itmadd.SubItems(3) = CStr(VntTempo)
                    End If
                    CptVisible = CptVisible + 1
                End If
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
            Next i
            
        End If
    
    End If
    
    fMainForm.sbStatusBar.Panels(1).Text = DllLoadResString(CLng(5092)) & CHAINE_ESPACE & CptVisible

End Sub
Sub MajListeFichier()
Dim IDFichiers As Long
Dim usIOType As Long

    cpt = 0
    If (M_Init = False) Then

        'seulement le fitre
        If ComboFiltre.Text = CHAINE_VIDE Then
            ComboFiltre.Text = CH_ETOILE
        End If
        
        Texte = "SELECT * FROM " & TABLE_FICHIERS & " WHERE " & COL_MNEMO_FICHIERS _
             & " LIKE '" & ComboFiltre.Text & "'"
             
        'recherche l'eq select.
        If Me.ComboEq.Text <> DllLoadResString(5161) Then
            For i = 1 To M_CptEq
                If (ComboEq.Text = M_TabEq(i).szType) Then
                     Texte = Texte & " AND " & COL_IDEQ_FICHIERS & " = " & M_TabEq(i).usIdType
                    Exit For
                End If
            Next i
        End If
                
        Texte = Texte & G_szFiltreSup
                
        'clear des entetes de colonnes
        lvListView.ColumnHeaders.Clear
        'Add les entetes de colonnes
        'Mnemo
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5006)))
        'type ES
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5010)))
        'Adresse
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5008)))
        'description
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5007)))
        
        'Set the view property of the Listview control to Report view
        lvListView.View = lvwReport
        
        'clear des entetes de colonnes
        lvListView.ListItems.Clear
        
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        CptVisible = 0
        If (cpt > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
            For i = 1 To cpt
                'ID
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_FICHIERS)
                If IsNull(VntTempo) Then
                    IDFichiers = 0
                Else
                    IDFichiers = CLng(VntTempo)
                End If
                'on test si c'est donnees doit être visible
                bNonVisible = False
                For Y = 0 To G_TabProjets(G_IndProjetSelect).usCptIDListe - 1
                    If (G_TabProjets(G_IndProjetSelect).TabIDType(Y).lID = IDFichiers) And _
                     (G_TabProjets(G_IndProjetSelect).TabIDType(Y).usType = DEVIO_DATA_FILE) Then
                        bNonVisible = True
                        Exit For
                    End If
                Next Y
                
                If (bNonVisible = False) Then
                    'Mnemo
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_FICHIERS)
                    If IsNull(VntTempo) Then
                        Set itmadd = lvListView.ListItems.Add(Text:=CHAINE_VIDE)
                    Else
                        Set itmadd = lvListView.ListItems.Add(Text:=CStr(VntTempo))
                    End If
                    
                    'type ES
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IOTYPE_FICHIERS)
                    If IsNull(VntTempo) Then
                        usIOType = 0
                    Else
                        usIOType = CLng(VntTempo)
                    End If
                    Select Case usIOType
                        Case TYPE_E
                            itmadd.SubItems(1) = CStr(DllLoadResString(CLng(5081)))
                        Case TYPE_S
                            itmadd.SubItems(1) = CStr(DllLoadResString(CLng(5082)))
                        Case TYPE_ES
                            itmadd.SubItems(1) = CStr(DllLoadResString(CLng(5083)))
                    End Select
                    
                    'Adresse
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_FICHIERS)
                    If IsNull(VntTempo) Then
                        itmadd.SubItems(2) = CHAINE_VIDE
                    Else
                        itmadd.SubItems(2) = CStr(VntTempo)
                    End If
                    
                    'Description
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_FICHIERS)
                    If IsNull(VntTempo) Then
                        itmadd.SubItems(3) = CHAINE_VIDE
                    Else
                        itmadd.SubItems(3) = CStr(VntTempo)
                    End If
                    CptVisible = CptVisible + 1
                
                End If
                
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
            Next i
        End If
    End If
    
    fMainForm.sbStatusBar.Panels(1).Text = DllLoadResString(CLng(5092)) & CHAINE_ESPACE & CptVisible

End Sub
Sub MajListeDatation()
Dim IDDatation As Long
Dim usIOType As Long

    cpt = 0
    If (M_Init = False) Then

        'seulement le fitre
        If ComboFiltre.Text = CHAINE_VIDE Then
            ComboFiltre.Text = CH_ETOILE
        End If
        
        Texte = "SELECT * FROM " & TABLE_DATATION & " WHERE " & COL_MNEMO_DATATION _
             & " LIKE '" & ComboFiltre.Text & "'"
        
        'recherche l'eq select.
        If Me.ComboEq.Text <> DllLoadResString(5161) Then
            For i = 1 To M_CptEq
                If (ComboEq.Text = M_TabEq(i).szType) Then
                     Texte = Texte & " AND " & COL_IDEQ_DATATION & " = " & M_TabEq(i).usIdType
                    Exit For
                End If
            Next i
        End If
             
        Texte = Texte & G_szFiltreSup
                
        'clear des entetes de colonnes
        lvListView.ColumnHeaders.Clear
        'Add les entetes de colonnes
        'Mnemo
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5006)))
        'type ES
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5010)))
        'description
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5007)))
        
        'Set the view property of the Listview control to Report view
        lvListView.View = lvwReport
        
        'clear des entetes de colonnes
        lvListView.ListItems.Clear
        
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        CptVisible = 0
        If (cpt > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
            For i = 1 To cpt
                'ID
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_DATATION)
                If IsNull(VntTempo) Then
                    IDDatation = 0
                Else
                    IDDatation = CLng(VntTempo)
                End If
                'on test si cette donnees doit être visible
                bNonVisible = False
                For Y = 0 To G_TabProjets(G_IndProjetSelect).usCptIDListe - 1
                    If (G_TabProjets(G_IndProjetSelect).TabIDType(Y).lID = IDDatation) And _
                     (G_TabProjets(G_IndProjetSelect).TabIDType(Y).usType = DEVIO_DATA_DAY_TIME) Then
                        bNonVisible = True
                        Exit For
                    End If
                Next Y
                
                If (bNonVisible = False) Then
                    'Mnemo
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_DATATION)
                    If IsNull(VntTempo) Then
                        Set itmadd = lvListView.ListItems.Add(Text:=CHAINE_VIDE)
                    Else
                        Set itmadd = lvListView.ListItems.Add(Text:=CStr(VntTempo))
                    End If
                    
                    'type ES
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IOTYPE_DATATION)
                    If IsNull(VntTempo) Then
                        usIOType = 0
                    Else
                        usIOType = CLng(VntTempo)
                    End If
                    Select Case usIOType
                        Case TYPE_E
                            itmadd.SubItems(1) = CStr(DllLoadResString(CLng(5081)))
                        Case TYPE_S
                            itmadd.SubItems(1) = CStr(DllLoadResString(CLng(5082)))
                        Case TYPE_ES
                            itmadd.SubItems(1) = CStr(DllLoadResString(CLng(5083)))
                    End Select
                    
                    'Description
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_DATATION)
                    If IsNull(VntTempo) Then
                        itmadd.SubItems(2) = CHAINE_VIDE
                    Else
                        itmadd.SubItems(2) = CStr(VntTempo)
                    End If
                    CptVisible = CptVisible + 1
                
                End If
                
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
            Next i
        End If
    End If
    
    fMainForm.sbStatusBar.Panels(1).Text = DllLoadResString(CLng(5092)) & CHAINE_ESPACE & CptVisible

End Sub

Sub MajListeInterpolation()
    
    cptElement = 0
    
    If (M_Init = False) Then
    
        'seulement le fitre
        If ComboFiltre.Text = CHAINE_VIDE Then
            ComboFiltre.Text = CH_ETOILE
        End If
    
        Texte = "SELECT * FROM " & TABLE_INTERPOLATION & " WHERE " & COL_MNEMO_INTERPOLATION _
            & " LIKE '" & ComboFiltre.Text & "'"
        'clear des entetes de colonnes
        lvListView.ColumnHeaders.Clear
        'Add les entetes de colonnes
        'Mnemo
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5006)))
        'Description
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5007)))
        
        'Set the view property of the Listview control to Report view
        lvListView.View = lvwReport
        
        'clear des entetes de colonnes
        lvListView.ListItems.Clear
        'ouvrir la table
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        CptVisible = 0
        If (cpt > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
            For i = 1 To cpt
                'id
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_INTERPOLATION)
                If IsNull(VntTempo) Then
                    IDVar = 0
                Else
                    IDVar = CLng(VntTempo)
                End If
            
                'on test si c'est donnees doit être visible
                bNonVisible = False
                For Y = 0 To G_TabProjets(G_IndProjetSelect).usCptIDListe - 1
                    If (G_TabProjets(G_IndProjetSelect).TabIDType(Y).lID = IDVar) And _
                     (G_TabProjets(G_IndProjetSelect).TabIDType(Y).usType = DEVIO_INTERPOLATION) Then
                        bNonVisible = True
                        Exit For
                    End If
                Next Y
                
                If (bNonVisible = False) Then
                    'Mnemo
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_INTERPOLATION)
                    If IsNull(VntTempo) Then
                        Set itmadd = lvListView.ListItems.Add(Text:=CHAINE_VIDE)
                    Else
                        Set itmadd = lvListView.ListItems.Add(Text:=CStr(VntTempo))
                    End If
                    'Description
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_INTERPOLATION)
                    If IsNull(VntTempo) Then
                        itmadd.SubItems(1) = CHAINE_VIDE
                    Else
                        itmadd.SubItems(1) = CStr(VntTempo)
                    End If
                    CptVisible = CptVisible + 1
                End If
                cptElement = cptElement + 1
                If cptElement Mod MAX_PASSAGE_EVENT = 0 Then    ' tous les MAX_PASSAGE_EVENT passages
                   DoEvents   ' on rend la main
                End If
            
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
            Next i

        End If
    End If
    fMainForm.sbStatusBar.Panels(1).Text = DllLoadResString(CLng(5092)) & CHAINE_ESPACE & CptVisible
End Sub

Sub MajListeAbaque()
    
    cptElement = 0
    
    If (M_Init = False) Then
    
        'seulement le fitre
        If ComboFiltre.Text = CHAINE_VIDE Then
            ComboFiltre.Text = CH_ETOILE
        End If
    
        Texte = "SELECT * FROM " & TABLE_ABAQUE & " WHERE " & COL_MNEMO_ABAQUE _
            & " LIKE '" & ComboFiltre.Text & "'"
        'clear des entetes de colonnes
        lvListView.ColumnHeaders.Clear
        'Add les entetes de colonnes
        'Mnemo
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5006)))
        'Description
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5007)))
        
        'Set the view property of the Listview control to Report view
        lvListView.View = lvwReport
        
        'clear des entetes de colonnes
        lvListView.ListItems.Clear
        'ouvrir la table
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        CptVisible = 0
        If (cpt > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
            For i = 1 To cpt
                'id
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_ABAQUE)
                If IsNull(VntTempo) Then
                    IDVar = 0
                Else
                    IDVar = CLng(VntTempo)
                End If
            
                'on test si c'est donnees doit être visible
                bNonVisible = False
                For Y = 0 To G_TabProjets(G_IndProjetSelect).usCptIDListe - 1
                    If (G_TabProjets(G_IndProjetSelect).TabIDType(Y).lID = IDVar) And _
                     (G_TabProjets(G_IndProjetSelect).TabIDType(Y).usType = DEVIO_ABAQUE) Then
                        bNonVisible = True
                        Exit For
                    End If
                Next Y
                
                If (bNonVisible = False) Then
                    'Mnemo
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_ABAQUE)
                    If IsNull(VntTempo) Then
                        Set itmadd = lvListView.ListItems.Add(Text:=CHAINE_VIDE)
                    Else
                        Set itmadd = lvListView.ListItems.Add(Text:=CStr(VntTempo))
                    End If
                    'Description
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_ABAQUE)
                    If IsNull(VntTempo) Then
                        itmadd.SubItems(1) = CHAINE_VIDE
                    Else
                        itmadd.SubItems(1) = CStr(VntTempo)
                    End If
                    CptVisible = CptVisible + 1
                End If
                cptElement = cptElement + 1
                If cptElement Mod MAX_PASSAGE_EVENT = 0 Then    ' tous les MAX_PASSAGE_EVENT passages
                   DoEvents   ' on rend la main
                End If
            
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
            Next i

        End If
    End If
    fMainForm.sbStatusBar.Panels(1).Text = DllLoadResString(CLng(5092)) & CHAINE_ESPACE & CptVisible
End Sub

Sub MajListeScript()

    cptElement = 0
    
    If (M_Init = False) Then
    
        'seulement le fitre
        If ComboFiltre.Text = CHAINE_VIDE Then
            ComboFiltre.Text = CH_ETOILE
        End If
    
        Texte = "SELECT * FROM " & TABLE_SCRIPT & " WHERE " & COL_MNEMO_SCRIPT _
            & " LIKE '" & ComboFiltre.Text & "'"
        'clear des entetes de colonnes
        lvListView.ColumnHeaders.Clear
        'Add les entetes de colonnes
        'Mnemo
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5006)))
        'Description
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5007)))
        
        'Set the view property of the Listview control to Report view
        lvListView.View = lvwReport
        
        'clear des entetes de colonnes
        lvListView.ListItems.Clear
        'ouvrir la table
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        CptVisible = 0
        If (cpt > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
            For i = 1 To cpt
                'id
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_SCRIPT)
                If IsNull(VntTempo) Then
                    IDVar = 0
                Else
                    IDVar = CLng(VntTempo)
                End If
            
                'on test si c'est donnees doit être visible
                bNonVisible = False
                For Y = 0 To G_TabProjets(G_IndProjetSelect).usCptIDListe - 1
                    If (G_TabProjets(G_IndProjetSelect).TabIDType(Y).lID = IDVar) And _
                     (G_TabProjets(G_IndProjetSelect).TabIDType(Y).usType = DEVIO_SCRIPT) Then
                        bNonVisible = True
                        Exit For
                    End If
                Next Y
                
                If (bNonVisible = False) Then
                    'Mnemo
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_SCRIPT)
                    If IsNull(VntTempo) Then
                        Set itmadd = lvListView.ListItems.Add(Text:=CHAINE_VIDE)
                    Else
                        Set itmadd = lvListView.ListItems.Add(Text:=CStr(VntTempo))
                    End If
                    'Description
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_SCRIPT)
                    If IsNull(VntTempo) Then
                        itmadd.SubItems(1) = CHAINE_VIDE
                    Else
                        itmadd.SubItems(1) = CStr(VntTempo)
                    End If
                    CptVisible = CptVisible + 1
                End If
                cptElement = cptElement + 1
                If cptElement Mod MAX_PASSAGE_EVENT = 0 Then    ' tous les MAX_PASSAGE_EVENT passages
                   DoEvents   ' on rend la main
                End If
            
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
            Next i

        End If
    End If
    fMainForm.sbStatusBar.Panels(1).Text = DllLoadResString(CLng(5092)) & CHAINE_ESPACE & CptVisible
End Sub

Sub MajListeTache()
    
    cptElement = 0
    
    If (M_Init = False) Then
    
        'seulement le fitre
        If ComboFiltre.Text = CHAINE_VIDE Then
            ComboFiltre.Text = CH_ETOILE
        End If
        If (G_usModeListeEntite = MODE_LISTE_INHIBITION_SOURCE) Then
            Texte = "SELECT * FROM " & TABLE_TACHES & " WHERE " & COL_MNEMO_TACHES _
                & " LIKE '" & ComboFiltre.Text & "'" & " AND " & _
                COL_TYPE_TACHES & "=" & TACHE_INHIBITION
        ElseIf (G_usModeListeEntite = MODE_LISTE_ACQUISITION_SOURCE) Then
            Texte = "SELECT * FROM " & TABLE_TACHES & " WHERE " & COL_MNEMO_TACHES _
                & " LIKE '" & ComboFiltre.Text & "'" & " AND " & _
                COL_TYPE_TACHES & "=" & TACHE_ACQUISITION
        ElseIf (G_usModeListeEntite = MODE_LISTE_CONNECTION_SOURCE) Then
            Texte = "SELECT * FROM " & TABLE_TACHES & " WHERE " & COL_MNEMO_TACHES _
                & " LIKE '" & ComboFiltre.Text & "'" & " AND " & _
                COL_TYPE_TACHES & "=" & TACHE_CONNECTION
            
        Else
            Texte = "SELECT * FROM " & TABLE_TACHES & " WHERE " & COL_MNEMO_TACHES _
                & " LIKE '" & ComboFiltre.Text & "'"
        End If
        'clear des entetes de colonnes
        lvListView.ColumnHeaders.Clear
        'Add les entetes de colonnes
        'Mnemo
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5006)))
        'Description
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5007)))
        
        'Set the view property of the Listview control to Report view
        lvListView.View = lvwReport
        
        'clear des entetes de colonnes
        lvListView.ListItems.Clear
        'ouvrir la table
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        CptVisible = 0
        If (cpt > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
            For i = 1 To cpt
                'id
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_TACHES)
                If IsNull(VntTempo) Then
                    IDVar = 0
                Else
                    IDVar = CLng(VntTempo)
                End If
            
                'on test si c'est donnees doit être visible
                bNonVisible = False
                For Y = 0 To G_TabProjets(G_IndProjetSelect).usCptIDListe - 1
                    If (G_TabProjets(G_IndProjetSelect).TabIDType(Y).lID = IDVar) And _
                     (G_TabProjets(G_IndProjetSelect).TabIDType(Y).usType = DEVIO_TASK) Then
                        bNonVisible = True
                        Exit For
                    End If
                Next Y
                
                If (bNonVisible = False) Then
                    'Mnemo
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_TACHES)
                    If IsNull(VntTempo) Then
                        Set itmadd = lvListView.ListItems.Add(Text:=CHAINE_VIDE)
                    Else
                        Set itmadd = lvListView.ListItems.Add(Text:=CStr(VntTempo))
                    End If
                    'Description
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_TACHES)
                    If IsNull(VntTempo) Then
                        itmadd.SubItems(1) = CHAINE_VIDE
                    Else
                        itmadd.SubItems(1) = CStr(VntTempo)
                    End If
                    CptVisible = CptVisible + 1
                End If
                cptElement = cptElement + 1
                If cptElement Mod MAX_PASSAGE_EVENT = 0 Then    ' tous les MAX_PASSAGE_EVENT passages
                   DoEvents   ' on rend la main
                End If
            
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
            Next i

        End If
    End If
    fMainForm.sbStatusBar.Panels(1).Text = DllLoadResString(CLng(5092)) & CHAINE_ESPACE & CptVisible
End Sub

Sub MajListeUF()
    
    cptElement = 0
    
    If (M_Init = False) Then
    
        'seulement le fitre
        If ComboFiltre.Text = CHAINE_VIDE Then
            ComboFiltre.Text = CH_ETOILE
        End If
    
        'clear des entetes de colonnes
        lvListView.ColumnHeaders.Clear
        'Add les entetes de colonnes
        'Mnemo
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5006)))
        'Description
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5007)))
        
        'Set the view property of the Listview control to Report view
        lvListView.View = lvwReport
        
        'clear des entetes de colonnes
        lvListView.ListItems.Clear
        
        Texte = "SELECT * FROM " & TABLE_UF & " WHERE " & COL_MNEMO_UF _
            & " LIKE '" & ComboFiltre.Text & "'"
        
        'recherche l'eq select.
        If Me.ComboEq.Text <> DllLoadResString(5161) Then
            If (ComboEq.Text = CStr(DllLoadResString(CLng(5389)))) Then
                Texte = Texte & " AND " & COL_IDEQ_UF & " = 0"
            Else
                For i = 1 To M_CptEq
                    If (ComboEq.Text = M_TabEq(i).szType) Then
                         Texte = Texte & " AND " & COL_IDEQ_UF & " = " & M_TabEq(i).usIdType
                        Exit For
                    End If
                Next i
            End If
        End If
        
        'ouvrir la table
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        CptVisible = 0
        If (cpt > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
            For i = 1 To cpt
                'id
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_UF)
                If IsNull(VntTempo) Then
                    IDVar = 0
                Else
                    IDVar = CLng(VntTempo)
                End If
            
                'on test si c'est donnees doit être visible
                bNonVisible = False
                For Y = 0 To G_TabProjets(G_IndProjetSelect).usCptIDListe - 1
                    If (G_TabProjets(G_IndProjetSelect).TabIDType(Y).lID = IDVar) And _
                     (G_TabProjets(G_IndProjetSelect).TabIDType(Y).usType = DEVIO_GROUP) Then
                        bNonVisible = True
                        Exit For
                    End If
                Next Y
                
                If (bNonVisible = False) Then
                    'Mnemo
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_UF)
                    If IsNull(VntTempo) Then
                        Set itmadd = lvListView.ListItems.Add(Text:=CHAINE_VIDE)
                    Else
                        Set itmadd = lvListView.ListItems.Add(Text:=CStr(VntTempo))
                    End If
                    'Description
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_UF)
                    If IsNull(VntTempo) Then
                        itmadd.SubItems(1) = CHAINE_VIDE
                    Else
                        itmadd.SubItems(1) = CStr(VntTempo)
                    End If
                    CptVisible = CptVisible + 1
                End If
                cptElement = cptElement + 1
                If cptElement Mod MAX_PASSAGE_EVENT = 0 Then    ' tous les MAX_PASSAGE_EVENT passages
                   DoEvents   ' on rend la main
                End If
            
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
            Next i

        End If
    End If
    fMainForm.sbStatusBar.Panels(1).Text = DllLoadResString(CLng(5092)) & CHAINE_ESPACE & CptVisible
End Sub

Sub MajListeContexte()
    
    cptElement = 0
    
    If (M_Init = False) Then
    
        'seulement le fitre
        If ComboFiltre.Text = CHAINE_VIDE Then
            ComboFiltre.Text = CH_ETOILE
        End If
    
        Texte = "SELECT * FROM " & TABLE_CONTEXTE & " WHERE " & COL_MNEMO_CONTEXTE _
            & " LIKE '" & ComboFiltre.Text & "'"
        'clear des entetes de colonnes
        lvListView.ColumnHeaders.Clear
        'Add les entetes de colonnes
        'Mnemo
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5006)))
        'Description
        Set clmAdd = lvListView.ColumnHeaders.Add(Text:=DllLoadResString(CLng(5007)))
        
        'Set the view property of the Listview control to Report view
        lvListView.View = lvwReport
        
        'clear des entetes de colonnes
        lvListView.ListItems.Clear
        'ouvrir la table
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        CptVisible = 0
        If (cpt > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
            For i = 1 To cpt
                'id
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_CONTEXTE)
                If IsNull(VntTempo) Then
                    IDVar = 0
                Else
                    IDVar = CLng(VntTempo)
                End If
            
                'on test si c'est donnees doit être visible
                bNonVisible = False
                For Y = 0 To G_TabProjets(G_IndProjetSelect).usCptIDListe - 1
                    If (G_TabProjets(G_IndProjetSelect).TabIDType(Y).lID = IDVar) And _
                     (G_TabProjets(G_IndProjetSelect).TabIDType(Y).usType = DEVIO_CONTEXT) Then
                        bNonVisible = True
                        Exit For
                    End If
                Next Y
                
                If (bNonVisible = False) Then
                    'Mnemo
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_CONTEXTE)
                    If IsNull(VntTempo) Then
                        Set itmadd = lvListView.ListItems.Add(Text:=CHAINE_VIDE)
                    Else
                        Set itmadd = lvListView.ListItems.Add(Text:=CStr(VntTempo))
                    End If
                    'Description
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_CONTEXTE)
                    If IsNull(VntTempo) Then
                        itmadd.SubItems(1) = CHAINE_VIDE
                    Else
                        itmadd.SubItems(1) = CStr(VntTempo)
                    End If
                    CptVisible = CptVisible + 1
                End If
                cptElement = cptElement + 1
                If cptElement Mod MAX_PASSAGE_EVENT = 0 Then    ' tous les MAX_PASSAGE_EVENT passages
                   DoEvents   ' on rend la main
                End If
            
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
            Next i

        End If
    End If
    fMainForm.sbStatusBar.Panels(1).Text = DllLoadResString(CLng(5092)) & CHAINE_ESPACE & CptVisible
End Sub

Sub RenseigneBloc(usIOType As Integer)

    'recupere l 'eq select
    For i = 1 To M_CptEq
        If (ComboEq.Text = M_TabEq(i).szType) Then
            Exit For
        End If
    Next i
    
    If (usIOType = TYPE_ALL) Then
        'renseigner les blocs suivant le type de données (entree, sortie ....)
        Texte = "SELECT * " & " FROM " & TABLE_BLOCS & " WHERE " & _
                COL_IDEQ_BLOCS & "=" & M_TabEq(i).usIdType
    Else
        'renseigner les blocs suivant le type de données (entree, sortie ....)
        Texte = "SELECT * " & " FROM " & TABLE_BLOCS _
                & " WHERE " & COL_IOTYPE_BLOCS & " = " & usIOType _
                & " AND " & COL_IDEQ_BLOCS & "=" & M_TabEq(i).usIdType
    End If
    

    'clear de la liste des blocs
    ComboBloc.Clear
    
    'le premier item est tous les blocs ("TOUS")
    ComboBloc.AddItem CStr(DllLoadResString(CLng(5161)))
    
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    M_CptBloc = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (M_CptBloc > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        M_CptBloc = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        ReDim M_TabBloc(M_CptBloc)
    End If
    For i = 1 To M_CptBloc
        'recupere l'id du type
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_BLOCS)
        If IsNull(VntTempo) Then
            M_TabBloc(i).usIdType = 0
        Else
            M_TabBloc(i).usIdType = CLng(VntTempo)
        End If
        'recupere le type
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_BLOCS)
        If IsNull(VntTempo) Then
            M_TabBloc(i).szType = CHAINE_VIDE
        Else
            M_TabBloc(i).szType = CStr(VntTempo)
            ComboBloc.AddItem CStr(VntTempo)
        End If
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
    Next i

End Sub

Sub RenseigneEq()

    Texte = "SELECT * " & " FROM " & TABLE_EQ
    'clear de la liste des eq
    ComboEq.Clear
    
    '"tous" pour les entitees d'un equipement, en 1er
    'ComboEq.AddItem CStr(DllLoadResString(CLng(5161)))
    
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    M_CptEq = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (M_CptEq > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        M_CptEq = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        ReDim M_TabEq(M_CptEq)
    End If
    For i = 1 To M_CptEq
        'recupere l'id du type
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_EQ)
        If IsNull(VntTempo) Then
            M_TabEq(i).usIdType = 0
        Else
            M_TabEq(i).usIdType = CLng(VntTempo)
        End If
        'recupere le mnemo
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_EQ)
        If IsNull(VntTempo) Then
            M_TabEq(i).szType = CHAINE_VIDE
        Else
            M_TabEq(i).szType = CStr(VntTempo)
            ComboEq.AddItem CStr(VntTempo)
        End If
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
    Next i
    
    '"aucun" pour les variables, en dernier
    'et les UF
    If Me.ComboEntite.Text = VAR_LOG Or Me.ComboEntite.Text = VAR_CHRONO _
    Or Me.ComboEntite.Text = VAR_PHYS Or Me.ComboEntite.Text = VAR_COMPT _
    Or Me.ComboEntite.Text = VAR_ALARM Or Me.ComboEntite.Text = DllLoadResString(5566) Then
    'Or Me.ComboEntite.Text = UF Then
        ComboEq.AddItem CStr(DllLoadResString(CLng(5389)))
    End If
    
    'securite
    If (M_CptEq > 0) Then
        If (G_TabProjets(G_IndProjetSelect).szNomEqSelectListeEntite = CHAINE_VIDE) Then
            If (VerifTexteExisteCombo(ComboEq, M_TabEq(1).szType)) Then
                ComboEq.Text = M_TabEq(1).szType
            Else
                ComboEq.ListIndex = 0
            End If
        Else
            If (VerifTexteExisteCombo(ComboEq, G_TabProjets(G_IndProjetSelect).szNomEqSelectListeEntite)) Then
                ComboEq.Text = G_TabProjets(G_IndProjetSelect).szNomEqSelectListeEntite
            Else
                ComboEq.ListIndex = 0
            End If
        End If
    End If

End Sub


Private Sub lvListView_Click()
    'securite
    If (lvListView.ListItems.COUNT > 0) Then
        If (lvListView.SelectedItem <> CHAINE_VIDE) Then
            chDonnees.Text = lvListView.SelectedItem
        End If
    End If
End Sub

Private Sub lvListView_ColumnClick(ByVal ColumnHeader As MSComctlLib.ColumnHeader)
    If (lvListView.SortOrder = lvwAscending) Then
        lvListView.SortOrder = lvwDescending
    Else
        lvListView.SortOrder = lvwAscending
    End If
    lvListView.SortKey = ColumnHeader.Index - 1
    lvListView.Sorted = True

End Sub

Private Sub lvListView_DblClick()
Dim szFichierClasse As String
Dim iFctDevioStudio As Integer
Dim lIDEq As Long
Dim RstTmpDonnee As Recordset
Dim szTmpEq As String
Dim RstTmpEq As Recordset

    'securite
    If (lvListView.ListItems.COUNT > 0) Then
    
        'si modification interdite: passage temporaire en mode exploitation,
        'pour pouvoir quand meme visualiser l'entite
        iFctDevioStudio = G_usFctDevioStudio
        If G_TabInit(G_TabProjets(G_IndProjetSelect).TypeNoeud).bModif = False Then
            G_usFctDevioStudio = FCT_EXPLOITATION
        End If
    
        If (ComboEntite.Text = DONNEES) Then
            'recherche l'eq select.
            For i = 1 To M_CptEq
                If (ComboEq.Text = M_TabEq(i).szType) Then
                    lIDEq = M_TabEq(i).usIdType
                    Exit For
                End If
            Next i
        
            'recuperer l'ID  donnees select.
            Texte = "SELECT * FROM " & TABLE_DONNEES _
                    & " WHERE " & COL_MNEMO_DONNEES & " ='" & lvListView.SelectedItem & "'" _
                    & " AND " & COL_IDEQ_DONNEES & "=" & lIDEq
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            If (cpt > 0) Then
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_DONNEES)
                If IsNull(VntTempo) Then
                    G_TabProjets(G_IndProjetSelect).lIDDonnees = 0
                Else
                    G_TabProjets(G_IndProjetSelect).lIDDonnees = CLng(VntTempo)
                End If
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IOTYPE_DONNEES)
                If IsNull(VntTempo) Then
                    G_TabProjets(G_IndProjetSelect).usTypeIO = 0
                Else
                    G_TabProjets(G_IndProjetSelect).usTypeIO = CInt(VntTempo)
                End If
            End If
            G_bAppelFrmListeEntite = True
            'recuperer l'id de l'eq
            Texte = "SELECT " & COL_IDEQ_DONNEES & " FROM " & TABLE_DONNEES _
                    & " WHERE " & COL_ID_DONNEES & " = " & G_TabProjets(G_IndProjetSelect).lIDDonnees
            Set RstTmpDonnee = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = RstTmpDonnee.RecordCount
            If (cpt > 0) Then
                VntTempo = RstTmpDonnee(COL_IDEQ_DONNEES)
                If IsNull(VntTempo) Then
                    G_TabProjets(G_IndProjetSelect).lIDEq = 0
                Else
                    G_TabProjets(G_IndProjetSelect).lIDEq = CLng(VntTempo)
                End If
            End If
            
            'recuperer l'id de l'interf eq
            szTmpEq = "SELECT " & COL_IDINTERFEQ_EQ & " FROM " & TABLE_EQ _
                    & " WHERE " & COL_ID_EQ & " =" _
                    & G_TabProjets(G_IndProjetSelect).lIDEq
            Set RstTmpEq = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szTmpEq)
            cpt = RstTmpEq.RecordCount
            If (cpt > 0) Then
                RstTmpEq.MoveLast
                VntTempo = RstTmpEq(COL_IDINTERFEQ_EQ)
                If IsNull(VntTempo) Then
                    G_TabProjets(G_IndProjetSelect).lIDInterfEq = 0
                Else
                    G_TabProjets(G_IndProjetSelect).lIDInterfEq = CLng(VntTempo)
                End If
            End If
            
            'il faut verifier si il existe une ihm personalise(sous forme d'ActiveX).
            If (VerifExisteIhm(G_TabProjets(G_IndProjetSelect).lIDInterfEq, szFichierClasse, ID_ENTITE_DONNEES_ES)) Then
                'les donnees autom s'editent normalement
                If lvListView.SelectedItem = AUTO_MNEMO_CNXCMD Or lvListView.SelectedItem = AUTO_MNEMO_CNXIN _
                Or lvListView.SelectedItem = AUTO_MNEMO_CNXOUT Or lvListView.SelectedItem = AUTO_MNEMO_CNXSTATE _
                Or lvListView.SelectedItem = AUTO_MNEMO_CNX_CHANNEL Or lvListView.SelectedItem = AUTO_MNEMO_POLLING _
                Or lvListView.SelectedItem = AUTO_MNEMO_IOCTRL_COMMAND Or lvListView.SelectedItem = AUTO_MNEMO_IOCTRL_STATE _
                Or lvListView.SelectedItem = AUTO_MNEMO_EQPT_BEGIN_DATE Or lvListView.SelectedItem = AUTO_MNEMO_EQPT_END_DATE _
                Then
                    frmDonnees.Show vbModal
                Else
                    Call TraiteIhmDonneePerso(G_TabProjets(G_IndProjetSelect).lIDDonnees, szFichierClasse)
                End If
            Else
                'Dans ce cas on utilise l'ihm donnees standard
                frmDonnees.Show vbModal
            End If
            G_bAppelFrmListeEntite = False
            Call MajListeDonnees
            Call lvListView_Click
        End If
        
        'restauration du mode reel
        G_usFctDevioStudio = iFctDevioStudio

    End If
    
End Sub

Private Sub OptionSimple_Click()
    Call MajListeDonnees
End Sub

Private Sub OptionSimpleTableau_Click()
    Call MajListeDonnees
End Sub

Private Sub OptionTableau_Click()
    Call MajListeDonnees
End Sub

Private Sub Timer1_Timer()
Dim EntiteDefaut As String

    Timer1.Enabled = False
    'suivant le mode d'affichage
    Select Case (G_usModeListeEntite)
    Case MODE_LISTE_ENTITE
        'renseigner la combo Entite
        If (G_TabInit(ID_ENTITE_CARTES).bVisible) Then
            ComboEntite.AddItem CStr(CARTES)
        End If
        ComboEntite.AddItem CStr(INTERFCANAL)
        ComboEntite.AddItem CStr(CANAL)
        ComboEntite.AddItem CStr(PARAMCANAL)
        ComboEntite.AddItem CStr(INTERFEQ)
        ComboEntite.AddItem CStr(EQ)
        ComboEntite.AddItem CStr(BLOC)
        ComboEntite.AddItem CStr(DONNEES)
        ComboEntite.AddItem CStr(HISTO)
        ComboEntite.AddItem CStr(FICHIERS)
        ComboEntite.AddItem CStr(DATATION)
        ComboEntite.AddItem CStr(VAR_LOG)
        ComboEntite.AddItem CStr(VAR_ALARM)
        ComboEntite.AddItem CStr(VAR_CHRONO)
        ComboEntite.AddItem CStr(VAR_COMPT)
        ComboEntite.AddItem CStr(VAR_PHYS)
        ComboEntite.AddItem CStr(VAR_SCRIPT)
        ComboEntite.AddItem CStr(VAR_TACHE)
        'ComboEntite.AddItem CStr(UF)
        ComboEntite.AddItem DllLoadResString(5566)
        ComboEntite.AddItem CStr(CONTEXTE)
        ComboEntite.AddItem CStr(INTERPOLATION)
        ComboEntite.AddItem CStr(ABAQUE)
        EntiteDefaut = CStr(DONNEES)
        
    Case MODE_LISTE_ROUTAGE_DONNEES
        'renseigner la combo Entite
        ComboEntite.AddItem CStr(DONNEES)
        EntiteDefaut = CStr(DONNEES)
        ComboType.Enabled = False
        
    Case MODE_LISTE_ROUTAGE_VARLOG
        'renseigner la combo Entite
        ComboEntite.AddItem CStr(VAR_LOG)
        CheckCritere.Enabled = False
        EntiteDefaut = CStr(VAR_LOG)
        
     Case MODE_LISTE_ROUTAGE_VARALARM
        ComboEntite.AddItem CStr(VAR_ALARM)
        CheckCritere.Enabled = False
        EntiteDefaut = CStr(VAR_ALARM)
       
    Case MODE_LISTE_ROUTAGE_VARPHY
        'renseigner la combo Entite
        ComboEntite.AddItem CStr(VAR_PHYS)
        CheckCritere.Enabled = False
        EntiteDefaut = CStr(VAR_PHYS)
    
    Case MODE_LISTE_ROUTAGE_FICHIERS
        'renseigner la combo Entite
        ComboEntite.AddItem CStr(FICHIERS)
        CheckCritere.Enabled = False
        EntiteDefaut = CStr(FICHIERS)
        
    Case MODE_LISTE_EQUATION
        'renseigner la combo Entite
        ComboEntite.AddItem CStr(EQ)
        ComboEntite.AddItem CStr(DONNEES)
        ComboEntite.AddItem CStr(VAR_LOG)
        ComboEntite.AddItem CStr(VAR_ALARM)
        ComboEntite.AddItem CStr(VAR_CHRONO)
        ComboEntite.AddItem CStr(VAR_COMPT)
        ComboEntite.AddItem CStr(VAR_PHYS)
        EntiteDefaut = CStr(DONNEES)
        If (G_TabProjets(G_IndProjetSelect).lIDEq > 0) Then
            ComboEq.Enabled = False
        End If
    
    Case MODE_LISTE_INHIBITION_SOURCE
        'renseigner la combo Entite
        ComboEntite.AddItem CStr(DONNEES)
        ComboEntite.AddItem CStr(VAR_LOG)
        ComboEntite.AddItem CStr(VAR_ALARM)
        ComboEntite.AddItem CStr(VAR_TACHE)
        EntiteDefaut = CStr(DONNEES)
        ComboFormat.Enabled = False
        
    Case MODE_LISTE_MASK
        ComboEntite.AddItem CStr(DONNEES)
        ComboEntite.AddItem CStr(VAR_LOG)
        ComboEntite.AddItem CStr(VAR_ALARM)
        EntiteDefaut = CStr(DONNEES)
        ComboFormat.Enabled = False
        If (G_TabProjets(G_IndProjetSelect).lIDEq > 0) Then
            ComboEq.Enabled = False
        End If
    
    Case MODE_LISTE_BOUND_ANA
        ComboEntite.AddItem CStr(DONNEES)
        ComboEntite.AddItem CStr(VAR_CHRONO)
        ComboEntite.AddItem CStr(VAR_COMPT)
        ComboEntite.AddItem CStr(VAR_PHYS)
        EntiteDefaut = CStr(DONNEES)
        If (G_TabProjets(G_IndProjetSelect).lIDEq > 0) Then
            ComboEq.Enabled = False
        End If
        
    Case MODE_LISTE_TRIGGER_SOURCE
        'renseigner la combo Entite
        ComboEntite.AddItem CStr(DONNEES)
        ComboEntite.AddItem CStr(VAR_LOG)
        ComboEntite.AddItem CStr(VAR_ALARM)
        EntiteDefaut = CStr(DONNEES)
        ComboFormat.Enabled = False
    
    Case MODE_LISTE_INHIBITION_DESTI
        'renseigner la combo Entite
        ComboEntite.AddItem CStr(CARTES)
        ComboEntite.AddItem CStr(INTERFCANAL)
        ComboEntite.AddItem CStr(CANAL)
        ComboEntite.AddItem CStr(INTERFEQ)
        ComboEntite.AddItem CStr(EQ)
        ComboEntite.AddItem CStr(BLOC)
        ComboEntite.AddItem CStr(DONNEES)
        ComboEntite.AddItem CStr(HISTO)
        ComboEntite.AddItem CStr(FICHIERS)
        ComboEntite.AddItem CStr(DATATION)
        ComboEntite.AddItem CStr(VAR_LOG)
        ComboEntite.AddItem CStr(VAR_ALARM)
        ComboEntite.AddItem CStr(VAR_CHRONO)
        ComboEntite.AddItem CStr(VAR_COMPT)
        ComboEntite.AddItem CStr(VAR_PHYS)
        ComboEntite.AddItem CStr(VAR_SCRIPT)
        ComboEntite.AddItem CStr(VAR_TACHE)
        'ComboEntite.AddItem CStr(UF)
        ComboEntite.AddItem DllLoadResString(5566)
        ComboEntite.AddItem CStr(CONTEXTE)
        ComboEntite.AddItem CStr(INTERPOLATION)
        ComboEntite.AddItem CStr(ABAQUE)
        EntiteDefaut = CStr(DONNEES)
        
    Case MODE_LISTE_ABAQUE
        'renseigner la combo Entite
        ComboEntite.AddItem CStr(INTERPOLATION)
        CheckCritere.Enabled = False
        EntiteDefaut = CStr(INTERPOLATION)
        
    Case MODE_LISTE_LNK_BLOC
        'renseigner la combo Entite
        ComboEntite.AddItem CStr(DONNEES)
        ComboEntite.AddItem CStr(FICHIERS)
        ComboEntite.AddItem CStr(DATATION)
        CheckCritere.Enabled = False
        EntiteDefaut = CStr(DONNEES)
        ComboEq.Enabled = False
        
    Case MODE_LISTE_LNK_HISTO
        'renseigner la combo Entite
        ComboEntite.AddItem CStr(DONNEES)
        EntiteDefaut = CStr(DONNEES)
        ComboEq.Enabled = False
        
    Case MODE_LISTE_LNK
        'renseigner la combo Entite
        ComboEntite.AddItem CStr(CARTES)
        ComboEntite.AddItem CStr(INTERFCANAL)
        ComboEntite.AddItem CStr(CANAL)
        ComboEntite.AddItem CStr(INTERFEQ)
        ComboEntite.AddItem CStr(EQ)
        ComboEntite.AddItem CStr(BLOC)
        ComboEntite.AddItem CStr(DONNEES)
        ComboEntite.AddItem CStr(HISTO)
        ComboEntite.AddItem CStr(FICHIERS)
        ComboEntite.AddItem CStr(DATATION)
        ComboEntite.AddItem CStr(VAR_LOG)
        ComboEntite.AddItem CStr(VAR_ALARM)
        ComboEntite.AddItem CStr(VAR_CHRONO)
        ComboEntite.AddItem CStr(VAR_COMPT)
        ComboEntite.AddItem CStr(VAR_PHYS)
        ComboEntite.AddItem CStr(VAR_SCRIPT)
        ComboEntite.AddItem CStr(VAR_TACHE)
        'ComboEntite.AddItem CStr(UF)
        ComboEntite.AddItem DllLoadResString(5566)
        ComboEntite.AddItem CStr(CONTEXTE)
        ComboEntite.AddItem CStr(INTERPOLATION)
        ComboEntite.AddItem CStr(ABAQUE)
        EntiteDefaut = CStr(DONNEES)
        
    Case MODE_LISTE_LNK_UF
        'renseigner la combo Entite
        ComboEntite.AddItem CStr(CARTES)
        ComboEntite.AddItem CStr(INTERFCANAL)
        ComboEntite.AddItem CStr(CANAL)
        ComboEntite.AddItem CStr(INTERFEQ)
        ComboEntite.AddItem CStr(EQ)
        ComboEntite.AddItem CStr(BLOC)
        ComboEntite.AddItem CStr(DONNEES)
        ComboEntite.AddItem CStr(HISTO)
        ComboEntite.AddItem CStr(FICHIERS)
        ComboEntite.AddItem CStr(DATATION)
        ComboEntite.AddItem CStr(VAR_LOG)
        ComboEntite.AddItem CStr(VAR_ALARM)
        ComboEntite.AddItem CStr(VAR_CHRONO)
        ComboEntite.AddItem CStr(VAR_COMPT)
        ComboEntite.AddItem CStr(VAR_PHYS)
        ComboEntite.AddItem CStr(VAR_SCRIPT)
        ComboEntite.AddItem CStr(VAR_TACHE)
        'ComboEntite.AddItem CStr(UF)
        ComboEntite.AddItem DllLoadResString(5566)
        ComboEntite.AddItem CStr(CONTEXTE)
        ComboEntite.AddItem CStr(INTERPOLATION)
        ComboEntite.AddItem CStr(ABAQUE)
        EntiteDefaut = CStr(DONNEES)
        
    Case MODE_LISTE_LNK_UF_EQ
        'renseigner la combo Entite
        ComboEntite.AddItem CStr(BLOC)
        ComboEntite.AddItem CStr(DONNEES)
        ComboEntite.AddItem CStr(HISTO)
        ComboEntite.AddItem CStr(FICHIERS)
        ComboEntite.AddItem CStr(DATATION)
        ComboEntite.AddItem CStr(VAR_LOG)
        ComboEntite.AddItem CStr(VAR_ALARM)
        ComboEntite.AddItem CStr(VAR_CHRONO)
        ComboEntite.AddItem CStr(VAR_COMPT)
        ComboEntite.AddItem CStr(VAR_PHYS)
        EntiteDefaut = CStr(DONNEES)
        If (G_TabProjets(G_IndProjetSelect).lIDEq > 0) Then
            ComboEq.Enabled = False
        End If
        
    Case MODE_LISTE_EQ_BLOC
        'renseigner la combo Entite
        ComboEntite.AddItem CStr(BLOC)
        ComboEntite.AddItem CStr(EQ)
        ComboFormat.Enabled = False
        
    Case MODE_LISTE_ACQUISITION_DESTI
        'renseigner la combo Entite
        'ComboEntite.AddItem CStr(EQ)
        ComboEntite.AddItem CStr(BLOC)
        ComboEntite.AddItem CStr(DONNEES)
        ComboEntite.AddItem CStr(HISTO)
        ComboEntite.AddItem CStr(FICHIERS)
        ComboEntite.AddItem CStr(DATATION)
        'ComboEntite.AddItem CStr(UF)
        ComboEntite.AddItem DllLoadResString(5566)
        EntiteDefaut = CStr(DONNEES)
        
    Case MODE_LISTE_ACQUISITION_SOURCE
        'renseigner la combo Entite
        ComboEntite.AddItem CStr(DONNEES)
        ComboEntite.AddItem CStr(VAR_LOG)
        ComboEntite.AddItem CStr(VAR_ALARM)
        ComboEntite.AddItem CStr(VAR_TACHE)
        EntiteDefaut = CStr(DONNEES)
        ComboFormat.Enabled = False
    
    Case MODE_LISTE_CONNECTION_DESTI
        'renseigner la combo Entite
        ComboEntite.AddItem CStr(EQ)
        EntiteDefaut = CStr(EQ)
    
    Case MODE_LISTE_CONNECTION_SOURCE
        'renseigner la combo Entite
        ComboEntite.AddItem CStr(DONNEES)
        ComboEntite.AddItem CStr(VAR_LOG)
        ComboEntite.AddItem CStr(VAR_ALARM)
        ComboEntite.AddItem CStr(VAR_TACHE)
        EntiteDefaut = CStr(DONNEES)
        ComboFormat.Enabled = False
    
    End Select
    
    If (G_TabProjets(G_IndProjetSelect).szTypeEntiteSelectListeEntite <> CHAINE_VIDE) Then
        'verifier si il existe bien dans la combo entite
        For i = 1 To ComboEntite.ListCount
            If (G_TabProjets(G_IndProjetSelect).szTypeEntiteSelectListeEntite = _
                ComboEntite.List(i)) Then
                EntiteDefaut = G_TabProjets(G_IndProjetSelect).szTypeEntiteSelectListeEntite
                Exit For
            End If
        Next i
    End If
    
    If (VerifTexteExisteCombo(ComboEntite, EntiteDefaut)) Then
        ComboEntite.Text = EntiteDefaut
    Else
        Me.ComboEntite.ListIndex = -1
    End If
    
End Sub
