VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
Begin VB.Form FrmListeSurv 
   BorderStyle     =   3  'Fixed Dialog
   Caption         =   "Suivi"
   ClientHeight    =   7440
   ClientLeft      =   2310
   ClientTop       =   720
   ClientWidth     =   8730
   Icon            =   "FrmListeSurv.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   LockControls    =   -1  'True
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   7440
   ScaleWidth      =   8730
   ShowInTaskbar   =   0   'False
   Tag             =   "5344"
   Begin VB.Timer TimerLecture 
      Enabled         =   0   'False
      Interval        =   1000
      Left            =   6765
      Top             =   4005
   End
   Begin VB.CommandButton BtAnnuler 
      BackColor       =   &H00C0C0C0&
      Caption         =   "Annuler"
      Height          =   375
      Left            =   6735
      TabIndex        =   9
      Tag             =   "5018"
      Top             =   6630
      Width           =   1455
   End
   Begin VB.CommandButton BtEnreg 
      Caption         =   "Enr. Scénario"
      Height          =   375
      Left            =   3615
      TabIndex        =   8
      Tag             =   "5345"
      Top             =   6030
      Width           =   1455
   End
   Begin VB.CommandButton BtSupp 
      Caption         =   "supprimer"
      Height          =   375
      Left            =   2055
      TabIndex        =   7
      Tag             =   "5311"
      Top             =   6030
      Width           =   1455
   End
   Begin VB.CommandButton BtAjouter 
      BackColor       =   &H00C0C0C0&
      Caption         =   "Nouveau"
      Height          =   375
      Left            =   495
      TabIndex        =   6
      Tag             =   "5123"
      Top             =   6030
      Width           =   1455
   End
   Begin VB.CommandButton BtChgt 
      Caption         =   "Chg Scénario"
      Height          =   375
      Left            =   5175
      TabIndex        =   5
      Tag             =   "5346"
      Top             =   6030
      Width           =   1455
   End
   Begin VB.CommandButton BtStartStop 
      Caption         =   "Lecture"
      Height          =   375
      Left            =   6735
      TabIndex        =   4
      Tag             =   "5323"
      Top             =   6030
      Width           =   1455
   End
   Begin VB.Frame FrameConfig 
      Caption         =   "Paramètres"
      Height          =   1155
      Left            =   240
      TabIndex        =   1
      Tag             =   "5009"
      Top             =   4350
      Width           =   8205
      Begin VB.ComboBox ComboBaseAff 
         Height          =   315
         Left            =   5970
         Style           =   2  'Dropdown List
         TabIndex        =   11
         Top             =   450
         Width           =   2115
      End
      Begin VB.TextBox chFreq 
         Height          =   330
         Left            =   2745
         MaxLength       =   5
         TabIndex        =   3
         Top             =   450
         Width           =   810
      End
      Begin VB.Label Label2 
         Caption         =   "Affichage Valeurs"
         Height          =   345
         Left            =   3900
         TabIndex        =   10
         Tag             =   "5356"
         Top             =   450
         Width           =   1920
      End
      Begin VB.Label Label1 
         Caption         =   "Fréquence de lecture en ms"
         Height          =   390
         Left            =   195
         TabIndex        =   2
         Tag             =   "5348"
         Top             =   450
         Width           =   2460
      End
   End
   Begin MSComctlLib.ListView lvListView 
      CausesValidation=   0   'False
      Height          =   3870
      Left            =   240
      TabIndex        =   0
      Top             =   240
      Width           =   8205
      _ExtentX        =   14473
      _ExtentY        =   6826
      LabelEdit       =   1
      MultiSelect     =   -1  'True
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
   Begin VB.Line Line9 
      BorderColor     =   &H00808080&
      X1              =   255
      X2              =   8415
      Y1              =   5790
      Y2              =   5790
   End
   Begin VB.Line Line8 
      BorderColor     =   &H00808080&
      X1              =   255
      X2              =   255
      Y1              =   5790
      Y2              =   7110
   End
   Begin VB.Line Line7 
      BorderColor     =   &H00E0E0E0&
      X1              =   8415
      X2              =   8415
      Y1              =   5790
      Y2              =   7110
   End
   Begin VB.Line Line6 
      BorderColor     =   &H00E0E0E0&
      X1              =   255
      X2              =   8415
      Y1              =   7110
      Y2              =   7110
   End
   Begin VB.Line Line5 
      BorderWidth     =   2
      X1              =   495
      X2              =   6735
      Y1              =   6990
      Y2              =   6990
   End
   Begin VB.Shape Shape2 
      BackColor       =   &H0000FF00&
      BorderColor     =   &H0000FF00&
      FillColor       =   &H00E0E0E0&
      FillStyle       =   0  'Solid
      Height          =   1335
      Left            =   255
      Top             =   5790
      Width           =   8175
   End
End
Attribute VB_Name = "FrmListeSurv"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit
Dim M_NbEltExistant As Long
Dim M_IndexListView As Integer
Dim M_bPremierPassage As Boolean


Private Sub BtAjouter_Click()
Dim usID As Long
Dim usType As Integer
Dim msg, titre, style, reponse, z

    G_usModeListeEntite = MODE_LISTE_LNK
    G_szDonneesSel = CHAINE_VIDE
    FrmListeEntite.lvListView.MultiSelect = True
    FrmListeEntite.Show vbModal
    
    For z = 0 To G_CptTabDonneesSel - 1
        G_szDonneesSel = G_szTabDonneesSel(z)
    
        If (RechercheIDType(usID, usType, G_szDonneesSel, G_lIDEqListeEntite)) Then
            Call MajListeView(usID, usType, CHAINE_VIDE)
            'si type equipement
            If (usType = DEVIO_EQUIPMENT) Then
                'demande de confirmation si tous les elts de l'eq
                msg = DllLoadResString(CLng(5379))
                titre = DllLoadResString(CLng(5037))
                style = vbYesNo + vbQuestion
                reponse = MsgBox(msg, style, titre)
                'si on valide, reponse=oui
                If reponse = vbYes Then
                    ChargeEltEq (usID)
                End If
                
            'si type bloc
            ElseIf (usType = DEVIO_BLOC) Then
                'demande de confirmation si tous les elts du bloc
                msg = DllLoadResString(CLng(5380))
                titre = DllLoadResString(CLng(5037))
                style = vbYesNo + vbQuestion
                reponse = MsgBox(msg, style, titre)
                'si on valide, reponse=oui
                If reponse = vbYes Then
                    ChargeEltBloc (usID)
                End If
            
            End If
        End If
    Next z
    Call MajTabIDType
End Sub

Private Sub BtAnnuler_Click()
    G_szScenarioSelect = CHAINE_VIDE
    G_szDescScenarioSelect = CHAINE_VIDE
    Call MajTabListeSurv
    Unload Me
End Sub


Private Sub BtChgt_Click()
Dim cpt, i As Integer
Dim VntTempo  As Variant
Dim usType As Integer
Dim lID As Long
Dim szValRef  As String

    G_szSaveScenarioSelect = G_szScenarioSelect
    G_szScenarioSelect = CHAINE_VIDE
    FrmScenarioChgt.Show vbModal
    If (G_szScenarioSelect <> CHAINE_VIDE) Then
        G_szSaveScenarioSelect = G_szScenarioSelect
        G_NbEltListeSurv = 0
        M_NbEltExistant = 0
        ReDim G_TabListeSurv(G_NbEltListeSurv)
    
        Call InitListeView
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(G_szScenarioSelect)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If (cpt > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
            For i = 1 To cpt
                'id
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_NUMTYPE_SCENARIO)
                If IsNull(VntTempo) Then
                    lID = 0
                Else
                    lID = CLng(VntTempo)
                End If
                'type
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_SCENARIO)
                If IsNull(VntTempo) Then
                    usType = 0
                Else
                    usType = CInt(VntTempo)
                End If
                'valeur ref
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_VALREF_SCENARIO)
                If IsNull(VntTempo) Then
                    szValRef = CHAINE_VIDE
                Else
                    szValRef = CStr(VntTempo)
                End If
                If (szValRef = CHAINE_ESPACE) Then
                    szValRef = CHAINE_VIDE
                End If
                
                Call MajListeView(lID, usType, szValRef)
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
            Next i
            Call MajTabIDType
        End If
    End If
    G_szScenarioSelect = G_szSaveScenarioSelect
End Sub

Private Sub BtEnreg_Click()
    FrmScenarioNew.Show vbModal
End Sub

Private Sub BtStartStop_Click()
Dim msg, titre, style, reponse
    'si timer lecture pas en action
    If (TimerLecture.Enabled = False) Then
        'verif freq
        If (chFreq.text <> CHAINE_VIDE) Then
            'If (CLng(chFreq.Text) < MIN_FREQ_LECTURE) Or (CLng(chFreq.Text) > MAX_FREQ_LECTURE) Then
            If (CLng(chFreq.text) <= MIN_FREQ_LECTURE) Or (CLng(chFreq.text) > MAX_FREQ_LECTURE) Then
                'message d'erreur
                msg = DllLoadResString(CLng(5349))
                titre = DllLoadResString(CLng(5001))
                style = vbOKOnly + vbCritical
                reponse = MsgBox(msg, style, titre)
                chFreq.text = DEF_FREQ_LECTURE
                G_lFreqLecture = CLng(chFreq.text)
            End If
        Else
            chFreq.text = DEF_FREQ_LECTURE
            G_lFreqLecture = CLng(chFreq.text)
        End If
        'on demarre la lecture
        TimerLecture.Interval = G_lFreqLecture
        TimerLecture.Enabled = True
        BtStartStop.Caption = DllLoadResString(CLng(5350))
    Else
        'on stop la lecture
        TimerLecture.Enabled = False
        BtStartStop.Caption = DllLoadResString(CLng(5323))
    End If
End Sub

Private Sub BtSupp_Click()
Dim i, z As Long
Dim iOffset As Integer
Dim itmadd
    iOffset = 0
    For z = 1 To lvListView.ListItems.COUNT - iOffset
        'si au moins un item de select.
        If (lvListView.ListItems.Item(z - iOffset).Selected) Then
            For i = 0 To G_NbEltListeSurv
                If ((lvListView.ListItems.Item(z - iOffset).text = G_TabListeSurv(i).szMnemo)) And _
                    ((lvListView.ListItems.Item(z - iOffset).SubItems(1) = G_TabListeSurv(i).szNomEq)) Then
                    G_TabListeSurv(i).bExistant = False
                    lvListView.ListItems.Remove (z - iOffset)
                    M_NbEltExistant = M_NbEltExistant - 1
                    M_IndexListView = 0
                    iOffset = iOffset + 1
                    Exit For
                End If
            Next i
        End If
    Next z
    If (iOffset > 0) Then
        Call MajTabIDType
    End If
End Sub

Private Sub chFreq_Change()
Dim lng As Integer
Dim chTmp As String
Dim bCaracInterdit As Boolean
Dim i As Integer
Dim c As String
Dim msg, titre, style, reponse

    ' si pas chaine vide
    If (chFreq.text <> CHAINE_VIDE) Then
        'verifier que le carac saisie est un numerique (0 à 9)
        lng = Len(chFreq.text)
        chTmp = chFreq.text
        For i = 1 To lng
            c = Mid(chTmp, i, 1)
            If (c < "0") Or (c > "9") Then
                'carac
                bCaracInterdit = True
            End If
        Next i
        If (bCaracInterdit) Then
            'message d'erreur
            msg = DllLoadResString(CLng(5028))
            titre = DllLoadResString(CLng(5001))
            style = vbOKOnly + vbCritical
            reponse = MsgBox(msg, style, titre)
            chFreq = DEF_FREQ_LECTURE
        End If
        G_lFreqLecture = CLng(chFreq.text)
    End If

End Sub

Private Sub ComboBaseAff_Click()

    If (ComboBaseAff.text = CStr(DllLoadResString(CLng(5357)))) Then
        G_TypeAff = TYPE_AFF_DECIMAL
    ElseIf (ComboBaseAff.text = CStr(DllLoadResString(CLng(5358)))) Then
        G_TypeAff = TYPE_AFF_HEXA
    ElseIf (ComboBaseAff.text = CStr(DllLoadResString(CLng(5359)))) Then
        G_TypeAff = TYPE_AFF_BINAIRE
    ElseIf (ComboBaseAff.text = CStr(DllLoadResString(CLng(5360)))) Then
        G_TypeAff = TYPE_AFF_CARACT
    ElseIf (ComboBaseAff.text = CStr(DllLoadResString(CLng(5367)))) Then
        G_TypeAff = TYPE_AFF_MEMORY
    Else
        G_TypeAff = TYPE_AFF_DECIMAL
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
    DllLoadResStrings Me
    M_NbEltExistant = 0
    chFreq.text = CStr(G_lFreqLecture)
    BtSupp.Enabled = False
    Call InitListeView
    M_bPremierPassage = True
    Call ChgtTabListeSurv
    Call MajTabIDType
    M_bPremierPassage = False
    'init de la combo affiche base
    ComboBaseAff.AddItem CStr(DllLoadResString(CLng(5357)))
    ComboBaseAff.AddItem CStr(DllLoadResString(CLng(5358)))
    ComboBaseAff.AddItem CStr(DllLoadResString(CLng(5359)))
    ComboBaseAff.AddItem CStr(DllLoadResString(CLng(5367)))
    ComboBaseAff.AddItem CStr(DllLoadResString(CLng(5360)))
    
    ComboBaseAff.text = CStr(DllLoadResString(CLng(5357)))
    G_TypeAff = TYPE_AFF_DECIMAL
End Sub

Sub InitListeView()
Dim clmAdd
    'clear des entetes de colonnes
    lvListView.ColumnHeaders.Clear
    'Add les entetes de colonnes
    'Mnemo
    Set clmAdd = lvListView.ColumnHeaders.Add(text:=DllLoadResString(CLng(5006)))
    'Equipement
    Set clmAdd = lvListView.ColumnHeaders.Add(text:=DllLoadResString(CLng(5072)))
    clmAdd.Width = 2000
    'Description
    Set clmAdd = lvListView.ColumnHeaders.Add(text:=DllLoadResString(CLng(5007)))
    clmAdd.Width = 3000
    'Valeur
    Set clmAdd = lvListView.ColumnHeaders.Add(text:=DllLoadResString(CLng(5325)))
    clmAdd.Width = 2000
    'Valeur signature
    Set clmAdd = lvListView.ColumnHeaders.Add(text:=DllLoadResString(CLng(5410)))
    clmAdd.Width = 2000
    'Etat
    Set clmAdd = lvListView.ColumnHeaders.Add(text:=DllLoadResString(CLng(5330)))
    clmAdd.Width = 2000
    'Type
    Set clmAdd = lvListView.ColumnHeaders.Add(text:=DllLoadResString(CLng(5010)))
    clmAdd.Width = 3000
    'horodatage
    Set clmAdd = lvListView.ColumnHeaders.Add(text:=DllLoadResString(CLng(5355)))
    clmAdd.Width = 3000
    
    'List view style rapport
    lvListView.View = lvwReport
    
    'clear des entetes de colonnes
    lvListView.ListItems.Clear
    
    'aucune ebtitté dans la liste
    G_TabProjets(G_IndProjetSelect).usCptIDListe = 0
    
End Sub
Sub MajListeView(usID As Long, usType As Integer, szValeurSignature As String)
Dim rstTmp, cpt, VntTempo, szMnemo, szDescription, szType, Texte, usTypeDonnee, itmadd, usNbElt, szNomEq, lIDEq
Dim bEquation As Boolean

    'suivant le type de lnk
    szMnemo = CHAINE_VIDE
    szNomEq = CHAINE_VIDE
    lIDEq = 0
    bEquation = False
    
    Select Case usType
    Case DEVIO_CHANNEL_INTERFACE
        Texte = "SELECT * FROM " & TABLE_INTERFCANAL & " WHERE " _
                & COL_ID_INTERFCANAL & "=" & usID
        Set rstTmp = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = rstTmp.RecordCount
        If (cpt > 0) Then
            rstTmp.MoveLast
            'Mnemo
            VntTempo = rstTmp(COL_MNEMO_INTERFCANAL)
            If IsNull(VntTempo) Then
                szMnemo = CHAINE_VIDE
            Else
                szMnemo = CStr(VntTempo)
            End If
            'Description
            VntTempo = rstTmp(COL_DESCRIPTION_INTERFCANAL)
            If IsNull(VntTempo) Then
                szDescription = CHAINE_VIDE
            Else
                szDescription = CStr(VntTempo)
            End If
            'type d'entite
            szType = DllLoadResString(CLng(5043))
        End If
    Case DEVIO_CHANNEL_PARAMETERS
        Texte = "SELECT * FROM " & TABLE_PARAMCANAL & " WHERE " _
                & COL_ID_PARAMCANAL & "=" & usID
        Set rstTmp = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = rstTmp.RecordCount
        If (cpt > 0) Then
            rstTmp.MoveLast
            'Mnemo
            VntTempo = rstTmp(COL_MNEMO_PARAMCANAL)
            If IsNull(VntTempo) Then
                szMnemo = CHAINE_VIDE
            Else
                szMnemo = CStr(VntTempo)
            End If
            'Description
            VntTempo = rstTmp(COL_DESCRIPTION_PARAMCANAL)
            If IsNull(VntTempo) Then
                szDescription = CHAINE_VIDE
            Else
                szDescription = CStr(VntTempo)
            End If
            'type d'entite
            szType = DllLoadResString(CLng(5053))
        End If
    Case DEVIO_BOARD
        Texte = "SELECT * FROM " & TABLE_CARTES & " WHERE " _
                & COL_ID_CARTES & "=" & usID
        Set rstTmp = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = rstTmp.RecordCount
        If (cpt > 0) Then
            rstTmp.MoveLast
            'Mnemo
            VntTempo = rstTmp(COL_MNEMO_CARTES)
            If IsNull(VntTempo) Then
                szMnemo = CHAINE_VIDE
            Else
                szMnemo = CStr(VntTempo)
            End If
            'Description
            VntTempo = rstTmp(COL_DESCRIPTION_CARTES)
            If IsNull(VntTempo) Then
                szDescription = CHAINE_VIDE
            Else
                szDescription = CStr(VntTempo)
            End If
            'type d'entite
            szType = DllLoadResString(CLng(5019))
        End If
    Case DEVIO_CHANNEL
        Texte = "SELECT * FROM " & TABLE_CANAL & " WHERE " _
                & COL_ID_CANAL & "=" & usID
        Set rstTmp = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = rstTmp.RecordCount
        If (cpt > 0) Then
            rstTmp.MoveLast
            'Mnemo
            VntTempo = rstTmp(COL_MNEMO_CANAL)
            If IsNull(VntTempo) Then
                szMnemo = CHAINE_VIDE
            Else
                szMnemo = CStr(VntTempo)
            End If
            'Description
            VntTempo = rstTmp(COL_DESCRIPTION_CANAL)
            If IsNull(VntTempo) Then
                szDescription = CHAINE_VIDE
            Else
                szDescription = CStr(VntTempo)
            End If
            'type d'entite
            szType = DllLoadResString(CLng(5062))
        End If
    Case DEVIO_EQUIPMENT_INTERFACE
        Texte = "SELECT * FROM " & TABLE_INTERFEQ & " WHERE " _
                & COL_ID_INTERFEQ & "=" & usID
        Set rstTmp = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = rstTmp.RecordCount
        If (cpt > 0) Then
            rstTmp.MoveLast
            'Mnemo
            VntTempo = rstTmp(COL_MNEMO_INTERFEQ)
            If IsNull(VntTempo) Then
                szMnemo = CHAINE_VIDE
            Else
                szMnemo = CStr(VntTempo)
            End If
            'Description
            VntTempo = rstTmp(COL_DESCRIPTION_INTERFEQ)
            If IsNull(VntTempo) Then
                szDescription = CHAINE_VIDE
            Else
                szDescription = CStr(VntTempo)
            End If
            'type d'entite
            szType = DllLoadResString(CLng(5071))
        End If
        
    Case DEVIO_EQUIPMENT
        Texte = "SELECT * FROM " & TABLE_EQ & " WHERE " _
                & COL_ID_EQ & "=" & usID
        Set rstTmp = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = rstTmp.RecordCount
        If (cpt > 0) Then
            rstTmp.MoveLast
            'Mnemo
            VntTempo = rstTmp(COL_MNEMO_EQ)
            If IsNull(VntTempo) Then
                szMnemo = CHAINE_VIDE
            Else
                szMnemo = CStr(VntTempo)
            End If
            'Description
            VntTempo = rstTmp(COL_DESCRIPTION_EQ)
            If IsNull(VntTempo) Then
                szDescription = CHAINE_VIDE
            Else
                szDescription = CStr(VntTempo)
            End If
            'type d'entite
            szType = DllLoadResString(CLng(5072))
        End If
        
    Case DEVIO_BLOC
        Texte = "SELECT * FROM " & TABLE_BLOCS & " WHERE " _
                & COL_ID_BLOCS & "=" & usID
        Set rstTmp = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = rstTmp.RecordCount
        If (cpt > 0) Then
            rstTmp.MoveLast
            'Mnemo
            VntTempo = rstTmp(COL_MNEMO_BLOCS)
            If IsNull(VntTempo) Then
                szMnemo = CHAINE_VIDE
            Else
                szMnemo = CStr(VntTempo)
            End If
            'Description
            VntTempo = rstTmp(COL_DESCRIPTION_BLOCS)
            If IsNull(VntTempo) Then
                szDescription = CHAINE_VIDE
            Else
                szDescription = CStr(VntTempo)
            End If
            'id eq
            VntTempo = rstTmp(COL_IDEQ_BLOCS)
            If IsNull(VntTempo) Then
                lIDEq = 0
            Else
                lIDEq = CLng(VntTempo)
            End If
            'type d'entite
            szType = DllLoadResString(CLng(5084))
        End If
        
    Case DEVIO_DATA_DAY_TIME
        Texte = "SELECT * FROM " & TABLE_DATATION & " WHERE " _
                & COL_ID_DATATION & "=" & usID
        Set rstTmp = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = rstTmp.RecordCount
        If (cpt > 0) Then
            rstTmp.MoveLast
            'Mnemo
            VntTempo = rstTmp(COL_MNEMO_DATATION)
            If IsNull(VntTempo) Then
                szMnemo = CHAINE_VIDE
            Else
                szMnemo = CStr(VntTempo)
            End If
            'Description
            VntTempo = rstTmp(COL_DESCRIPTION_DATATION)
            If IsNull(VntTempo) Then
                szDescription = CHAINE_VIDE
            Else
                szDescription = CStr(VntTempo)
            End If
            'id eq
            VntTempo = rstTmp(COL_IDEQ_DATATION)
            If IsNull(VntTempo) Then
                lIDEq = 0
            Else
                lIDEq = CLng(VntTempo)
            End If
            'type d'entite
            szType = DllLoadResString(CLng(5244))
        End If
        
    Case DEVIO_DATA_HISTORICAL
        Texte = "SELECT * FROM " & TABLE_HISTO & " WHERE " _
                & COL_ID_HISTO & "=" & usID
        Set rstTmp = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = rstTmp.RecordCount
        If (cpt > 0) Then
            rstTmp.MoveLast
            'Mnemo
            VntTempo = rstTmp(COL_MNEMO_HISTO)
            If IsNull(VntTempo) Then
                szMnemo = CHAINE_VIDE
            Else
                szMnemo = CStr(VntTempo)
            End If
            'Description
            VntTempo = rstTmp(COL_DESCRIPTION_HISTO)
            If IsNull(VntTempo) Then
                szDescription = CHAINE_VIDE
            Else
                szDescription = CStr(VntTempo)
            End If
            'id eq
            VntTempo = rstTmp(COL_IDEQ_HISTO)
            If IsNull(VntTempo) Then
                lIDEq = 0
            Else
                lIDEq = CLng(VntTempo)
            End If
            'type d'entite
            szType = DllLoadResString(CLng(5096))
        End If
        
    Case DEVIO_DATA_FILE
        Texte = "SELECT * FROM " & TABLE_FICHIERS & " WHERE " _
                & COL_ID_FICHIERS & "=" & usID
        Set rstTmp = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = rstTmp.RecordCount
        If (cpt > 0) Then
            rstTmp.MoveLast
            'Mnemo
            VntTempo = rstTmp(COL_MNEMO_FICHIERS)
            If IsNull(VntTempo) Then
                szMnemo = CHAINE_VIDE
            Else
                szMnemo = CStr(VntTempo)
            End If
            'Description
            VntTempo = rstTmp(COL_DESCRIPTION_FICHIERS)
            If IsNull(VntTempo) Then
                szDescription = CHAINE_VIDE
            Else
                szDescription = CStr(VntTempo)
            End If
            'id eq
            VntTempo = rstTmp(COL_IDEQ_FICHIERS)
            If IsNull(VntTempo) Then
                lIDEq = 0
            Else
                lIDEq = CLng(VntTempo)
            End If
            'type d'entite
            szType = DllLoadResString(CLng(5097))
        End If
    Case DEVIO_DATA_PHYSICAL
        Texte = "SELECT * FROM " & TABLE_VARPHYSI & " WHERE " _
                & COL_ID_VARPHYSI & "=" & usID
        Set rstTmp = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = rstTmp.RecordCount
        If (cpt > 0) Then
            rstTmp.MoveLast
            'Mnemo
            VntTempo = rstTmp(COL_MNEMO_VARPHYSI)
            If IsNull(VntTempo) Then
                szMnemo = CHAINE_VIDE
            Else
                szMnemo = CStr(VntTempo)
            End If
            'Description
            VntTempo = rstTmp(COL_DESCRIPTION_VARPHYSI)
            If IsNull(VntTempo) Then
                szDescription = CHAINE_VIDE
            Else
                szDescription = CStr(VntTempo)
            End If
            'id eq
            VntTempo = rstTmp(COL_IDEQ_VARPHYSI)
            If IsNull(VntTempo) Then
                lIDEq = 0
            Else
                lIDEq = CLng(VntTempo)
            End If
            'type d'entite
            szType = DllLoadResString(CLng(5101))
        End If
    Case DEVIO_DATA_LOGICAL
        Texte = "SELECT * FROM " & TABLE_VARLOG & " WHERE " _
                & COL_ID_VARLOG & "=" & usID
        Set rstTmp = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = rstTmp.RecordCount
        If (cpt > 0) Then
            rstTmp.MoveLast
            'Mnemo
            VntTempo = rstTmp(COL_MNEMO_VARLOG)
            If IsNull(VntTempo) Then
                szMnemo = CHAINE_VIDE
            Else
                szMnemo = CStr(VntTempo)
            End If
            'Description
            VntTempo = rstTmp(COL_DESCRIPTION_VARLOG)
            If IsNull(VntTempo) Then
                szDescription = CHAINE_VIDE
            Else
                szDescription = CStr(VntTempo)
            End If
            'id eq
            VntTempo = rstTmp(COL_IDEQ_VARLOG)
            If IsNull(VntTempo) Then
                lIDEq = 0
            Else
                lIDEq = CLng(VntTempo)
            End If
            'type d'entite
            szType = DllLoadResString(CLng(5100))
        End If
        
    Case DEVIO_DATA_ALARM
        Texte = "SELECT * FROM " & TABLE_VARALARM & " WHERE " _
                & COL_ID_VARALARM & "=" & usID
        Set rstTmp = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = rstTmp.RecordCount
        If (cpt > 0) Then
            rstTmp.MoveLast
            'Mnemo
            VntTempo = rstTmp(COL_MNEMO_VARALARM)
            If IsNull(VntTempo) Then
                szMnemo = CHAINE_VIDE
            Else
                szMnemo = CStr(VntTempo)
            End If
            'Description
            VntTempo = rstTmp(COL_DESCRIPTION_VARALARM)
            If IsNull(VntTempo) Then
                szDescription = CHAINE_VIDE
            Else
                szDescription = CStr(VntTempo)
            End If
            'id eq
            VntTempo = rstTmp(COL_IDEQ_VARALARM)
            If IsNull(VntTempo) Then
                lIDEq = 0
            Else
                lIDEq = CLng(VntTempo)
            End If
            'type d'entite
            szType = DllLoadResString(CLng(5112))
        End If
        
    Case DEVIO_DATA_COUNTER
        Texte = "SELECT * FROM " & TABLE_VARCOMPTEUR & " WHERE " _
                & COL_ID_VARCOMPTEUR & "=" & usID
        Set rstTmp = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = rstTmp.RecordCount
        If (cpt > 0) Then
            rstTmp.MoveLast
            'Mnemo
            VntTempo = rstTmp(COL_MNEMO_VARCOMPTEUR)
            If IsNull(VntTempo) Then
                szMnemo = CHAINE_VIDE
            Else
                szMnemo = CStr(VntTempo)
            End If
            'Description
            VntTempo = rstTmp(COL_DESCRIPTION_VARCOMPTEUR)
            If IsNull(VntTempo) Then
                szDescription = CHAINE_VIDE
            Else
                szDescription = CStr(VntTempo)
            End If
            'id eq
            VntTempo = rstTmp(COL_IDEQ_VARCOMPTEUR)
            If IsNull(VntTempo) Then
                lIDEq = 0
            Else
                lIDEq = CLng(VntTempo)
            End If
            'type d'entite
            szType = DllLoadResString(CLng(5102))
            'nb elt
            usNbElt = 9

        End If
    Case DEVIO_DATA_CHRONOMETER
        Texte = "SELECT * FROM " & TABLE_VARCHRONO & " WHERE " _
                & COL_ID_VARCHRONO & "=" & usID
        Set rstTmp = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = rstTmp.RecordCount
        If (cpt > 0) Then
            rstTmp.MoveLast
            'Mnemo
            VntTempo = rstTmp(COL_MNEMO_VARCHRONO)
            If IsNull(VntTempo) Then
                szMnemo = CHAINE_VIDE
            Else
                szMnemo = CStr(VntTempo)
            End If
            'Description
            VntTempo = rstTmp(COL_DESCRIPTION_VARCHRONO)
            If IsNull(VntTempo) Then
                szDescription = CHAINE_VIDE
            Else
                szDescription = CStr(VntTempo)
            End If
            'id eq
            VntTempo = rstTmp(COL_IDEQ_VARCHRONO)
            If IsNull(VntTempo) Then
                lIDEq = 0
            Else
                lIDEq = CLng(VntTempo)
            End If
            'type d'entite
            szType = DllLoadResString(CLng(5103))
            'nb elt
            usNbElt = 9
        End If
    Case DEVIO_INTERPOLATION
        Texte = "SELECT * FROM " & TABLE_INTERPOLATION & " WHERE " _
                & COL_ID_INTERPOLATION & "=" & usID
        Set rstTmp = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = rstTmp.RecordCount
        If (cpt > 0) Then
            rstTmp.MoveLast
            'Mnemo
            VntTempo = rstTmp(COL_MNEMO_INTERPOLATION)
            If IsNull(VntTempo) Then
                szMnemo = CHAINE_VIDE
            Else
                szMnemo = CStr(VntTempo)
            End If
            'Description
            VntTempo = rstTmp(COL_DESCRIPTION_INTERPOLATION)
            If IsNull(VntTempo) Then
                szDescription = CHAINE_VIDE
            Else
                szDescription = CStr(VntTempo)
            End If
            'type d'entite
            szType = DllLoadResString(CLng(5304))
        End If
        
    Case DEVIO_ABAQUE
        Texte = "SELECT * FROM " & TABLE_ABAQUE & " WHERE " _
                & COL_ID_ABAQUE & "=" & usID
        Set rstTmp = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = rstTmp.RecordCount
        If (cpt > 0) Then
            rstTmp.MoveLast
            'Mnemo
            VntTempo = rstTmp(COL_MNEMO_ABAQUE)
            If IsNull(VntTempo) Then
                szMnemo = CHAINE_VIDE
            Else
                szMnemo = CStr(VntTempo)
            End If
            'Description
            VntTempo = rstTmp(COL_DESCRIPTION_ABAQUE)
            If IsNull(VntTempo) Then
                szDescription = CHAINE_VIDE
            Else
                szDescription = CStr(VntTempo)
            End If
            'type d'entite
            szType = DllLoadResString(CLng(5312))
        End If
        
    Case DEVIO_TASK
        Texte = "SELECT * FROM " & TABLE_TACHES & " WHERE " _
                & COL_ID_TACHES & "=" & usID
        Set rstTmp = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = rstTmp.RecordCount
        If (cpt > 0) Then
            rstTmp.MoveLast
            'Mnemo
            VntTempo = rstTmp(COL_MNEMO_TACHES)
            If IsNull(VntTempo) Then
                szMnemo = CHAINE_VIDE
            Else
                szMnemo = CStr(VntTempo)
            End If
            'Description
            VntTempo = rstTmp(COL_DESCRIPTION_TACHES)
            If IsNull(VntTempo) Then
                szDescription = CHAINE_VIDE
            Else
                szDescription = CStr(VntTempo)
            End If
            'type d'entite
            szType = DllLoadResString(CLng(5259))
        End If
    Case DEVIO_GROUP
        Texte = "SELECT * FROM " & TABLE_UF & " WHERE " _
                & COL_ID_UF & "=" & usID
        Set rstTmp = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = rstTmp.RecordCount
        If (cpt > 0) Then
            rstTmp.MoveLast
            'Mnemo
            VntTempo = rstTmp(COL_MNEMO_UF)
            If IsNull(VntTempo) Then
                szMnemo = CHAINE_VIDE
            Else
                szMnemo = CStr(VntTempo)
            End If
            'Description
            VntTempo = rstTmp(COL_DESCRIPTION_UF)
            If IsNull(VntTempo) Then
                szDescription = CHAINE_VIDE
            Else
                szDescription = CStr(VntTempo)
            End If
            'type d'entite
            szType = DllLoadResString(CLng(5273))
        End If
    Case DEVIO_CONTEXT
        Texte = "SELECT * FROM " & TABLE_CONTEXTE & " WHERE " _
                & COL_ID_CONTEXTE & "=" & usID
        Set rstTmp = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = rstTmp.RecordCount
        If (cpt > 0) Then
            rstTmp.MoveLast
            'Mnemo
            VntTempo = rstTmp(COL_MNEMO_CONTEXTE)
            If IsNull(VntTempo) Then
                szMnemo = CHAINE_VIDE
            Else
                szMnemo = CStr(VntTempo)
            End If
            'Description
            VntTempo = rstTmp(COL_DESCRIPTION_CONTEXTE)
            If IsNull(VntTempo) Then
                szDescription = CHAINE_VIDE
            Else
                szDescription = CStr(VntTempo)
            End If
            'type d'entite
            szType = DllLoadResString(CLng(5294))
        End If
        
    Case DEVIO_SCRIPT
        Texte = "SELECT * FROM " & TABLE_SCRIPT & " WHERE " _
                & COL_ID_SCRIPT & "=" & usID
        Set rstTmp = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = rstTmp.RecordCount
        If (cpt > 0) Then
            rstTmp.MoveLast
            'Mnemo
            VntTempo = rstTmp(COL_MNEMO_SCRIPT)
            If IsNull(VntTempo) Then
                szMnemo = CHAINE_VIDE
            Else
                szMnemo = CStr(VntTempo)
            End If
            'Description
            VntTempo = rstTmp(COL_DESCRIPTION_SCRIPT)
            If IsNull(VntTempo) Then
                szDescription = CHAINE_VIDE
            Else
                szDescription = CStr(VntTempo)
            End If
            'type d'entite
            szType = DllLoadResString(CLng(5254))
        End If
        
    Case Else
        'type donnees
        Texte = "SELECT * FROM " & TABLE_DONNEES & " WHERE " _
                & COL_ID_DONNEES & "=" & usID
        Set rstTmp = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = rstTmp.RecordCount
        If (cpt > 0) Then
            rstTmp.MoveLast
            'Mnemo
            VntTempo = rstTmp(COL_MNEMO_DONNEES)
            If IsNull(VntTempo) Then
                szMnemo = CHAINE_VIDE
            Else
                szMnemo = CStr(VntTempo)
            End If
            'type de donnée
            VntTempo = rstTmp(COL_TYPE_DONNEES)
            If IsNull(VntTempo) Then
                usTypeDonnee = 0
            Else
                usTypeDonnee = CInt(VntTempo)
            End If
            'id eq
            VntTempo = rstTmp(COL_IDEQ_DONNEES)
            If IsNull(VntTempo) Then
                lIDEq = 0
            Else
                lIDEq = CLng(VntTempo)
            End If
            'nb d'elt
            VntTempo = rstTmp(COL_NBELT_DONNEES)
            If IsNull(VntTempo) Then
                usNbElt = 0
            Else
                usNbElt = CInt(VntTempo)
            End If
            'Description
            VntTempo = rstTmp(COL_DESCRIPTION_DONNEES)
            If IsNull(VntTempo) Then
                szDescription = CHAINE_VIDE
            Else
                szDescription = CStr(VntTempo)
            End If
            'suivant le type de donnees
            Select Case usTypeDonnee
                Case DEVIO_DATA_BOOL
                    szType = DllLoadResString(CLng(5275))
                Case DEVIO_DATA_BYTE
                    szType = DllLoadResString(CLng(5286))
                Case DEVIO_DATA_CHAR
                    szType = DllLoadResString(CLng(5276))
                Case DEVIO_DATA_UCHAR
                    szType = DllLoadResString(CLng(5277))
                Case DEVIO_DATA_SHORT
                    szType = DllLoadResString(CLng(5278))
                Case DEVIO_DATA_USHORT
                    szType = DllLoadResString(CLng(5279))
                Case DEVIO_DATA_INT
                    szType = DllLoadResString(CLng(5280))
                Case DEVIO_DATA_UINT
                    szType = DllLoadResString(CLng(5281))
                Case DEVIO_DATA_LONG
                    szType = DllLoadResString(CLng(5282))
                Case DEVIO_DATA_ULONG
                    szType = DllLoadResString(CLng(5283))
                Case DEVIO_DATA_FLOAT
                    szType = DllLoadResString(CLng(5284))
                Case DEVIO_DATA_DOUBLE
                    szType = DllLoadResString(CLng(5285))
                Case DEVIO_DATA_ARRAY
                    szType = DllLoadResString(CLng(5288))
                Case DEVIO_DATA_STRUCTURE
                    szType = DllLoadResString(CLng(5289))
                Case DEVIO_DATA_STRING
                    szType = DllLoadResString(CLng(5290))
                    
            End Select
                   
            'equation
            If rstTmp(COL_EQ_INPUT_DONNEES) <> "" Then
                bEquation = True
            End If
                   
        End If
              
    End Select
    
    'renseigne la ligne
    If (szMnemo <> CHAINE_VIDE) Then
        'chercher le nom de l'equipement
        If (lIDEq > 0) Then
            'recupere le nom de l'eq
            szNomEq = RenseigneNomEq(lIDEq)
        Else
            szNomEq = CHAINE_VIDE
        End If
    
        'si pas premier passage
        If (M_bPremierPassage = False) Then
            G_NbEltListeSurv = G_NbEltListeSurv + 1
            ReDim Preserve G_TabListeSurv(G_NbEltListeSurv)
            G_TabListeSurv(G_NbEltListeSurv - 1).szMnemo = szMnemo
            G_TabListeSurv(G_NbEltListeSurv - 1).szNomEq = szNomEq
            G_TabListeSurv(G_NbEltListeSurv - 1).szDescription = szDescription
            G_TabListeSurv(G_NbEltListeSurv - 1).szValeur = CHAINE_VIDE
            G_TabListeSurv(G_NbEltListeSurv - 1).szEtat = CHAINE_VIDE
            G_TabListeSurv(G_NbEltListeSurv - 1).szType = szType
            G_TabListeSurv(G_NbEltListeSurv - 1).lID = usID
            G_TabListeSurv(G_NbEltListeSurv - 1).lIDEq = lIDEq
            G_TabListeSurv(G_NbEltListeSurv - 1).usType = usType
            G_TabListeSurv(G_NbEltListeSurv - 1).bExistant = True
            G_TabListeSurv(G_NbEltListeSurv - 1).usNbElt = usNbElt
            G_TabListeSurv(G_NbEltListeSurv - 1).szValeurSignature = szValeurSignature
            G_TabListeSurv(G_NbEltListeSurv - 1).bEquation = bEquation
        End If
        M_NbEltExistant = M_NbEltExistant + 1
        
        'mnemo
        Set itmadd = lvListView.ListItems.Add(text:=CStr(szMnemo))
        
        'equipement
        itmadd.SubItems(1) = szNomEq
        
        'description
        itmadd.SubItems(2) = szDescription
        
        'valeur
        itmadd.SubItems(3) = CHAINE_VIDE
        
        'valeur signature
        itmadd.SubItems(4) = szValeurSignature
        
        'etat
        itmadd.SubItems(5) = CHAINE_VIDE
        
        'type
        itmadd.SubItems(6) = szType
        'horodatage
        itmadd.SubItems(7) = CHAINE_VIDE
        
        BtSupp.Enabled = True
    End If
            
    fMainForm.sbStatusBar.Panels(1).text = DllLoadResString(CLng(5092)) & CHAINE_ESPACE & CStr(M_NbEltExistant)
End Sub


Private Sub lvListView_Click()
    If (Me.lvListView.ListItems.COUNT > 0) Then
        M_IndexListView = Me.lvListView.SelectedItem.Index
    End If
End Sub

Sub MajTabIDType()
Dim i As Long
Dim Ind As Long
    Ind = 0
    If (M_bPremierPassage = False) Then
        ReDim G_TabProjets(G_IndProjetSelect).TabIDType(M_NbEltExistant)
        G_TabProjets(G_IndProjetSelect).usCptIDListe = M_NbEltExistant
    Else
        ReDim G_TabProjets(G_IndProjetSelect).TabIDType(G_NbEltListeSurv)
        G_TabProjets(G_IndProjetSelect).usCptIDListe = G_NbEltListeSurv
    End If
    For i = 0 To G_NbEltListeSurv - 1
        If (G_TabListeSurv(i).bExistant) Then
            G_TabProjets(G_IndProjetSelect).TabIDType(Ind).lID = G_TabListeSurv(i).lID
            G_TabProjets(G_IndProjetSelect).TabIDType(Ind).usType = G_TabListeSurv(i).usType
            G_TabProjets(G_IndProjetSelect).TabIDType(Ind).szMnemo = G_TabListeSurv(i).szMnemo
            Ind = Ind + 1
        End If
    Next i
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
Dim itmadd, Y, i
Dim pszMnemo As String

    'si on est en lecture
    If (TimerLecture.Enabled = True) Then
        'recherche si elt de type tableau
        Set itmadd = lvListView.ListItems.Item(M_IndexListView)
        pszMnemo = lvListView.ListItems.Item(M_IndexListView)
        'par rapport au mnemo rechercher dans le tableau les param
        For Y = 0 To G_NbEltListeSurv
            If (pszMnemo = G_TabListeSurv(Y).szMnemo) And _
                (itmadd.SubItems(1) = G_TabListeSurv(Y).szNomEq) Then
                If (G_TabListeSurv(Y).usNbElt > 1) Then
                    'c'est un elt de type tabvleau
                    G_IndTabListeSurv = Y
                    FrmListeSurvTab.Show vbModal
                End If
                Exit For
            End If
        Next Y
    End If
End Sub

Private Sub TimerLecture_Timer()
Dim stRead As DEVIOEXPREAD
Dim Retour As Integer
Dim szValeur As String
Dim stReadValeur As DEVIOEXPREADVALEUR
Dim itmadd, Y, i
Dim szNomLong As String

    stRead.iTypeAcces = DEVIO_MEMORY
    For i = 1 To lvListView.ListItems.COUNT
        Set itmadd = lvListView.ListItems.Item(i)
        If (itmadd.SubItems(1) = CHAINE_VIDE) Then
            szNomLong = lvListView.ListItems.Item(i)
        Else
            szNomLong = itmadd.SubItems(1) & SEPARATEUR_NOMLONG & lvListView.ListItems.Item(i)
        End If
        stRead.pszMnemo = szNomLong
        'par rapport au mnemo rechercher dans le tableau les param
        For Y = 0 To G_NbEltListeSurv
            If (lvListView.ListItems.Item(i) = G_TabListeSurv(Y).szMnemo) And _
                (itmadd.SubItems(1) = G_TabListeSurv(Y).szNomEq) Then
                stRead.iType = G_TabListeSurv(Y).usType
                If (G_TabListeSurv(Y).usNbElt > 1) Then
                    'on affiche que la lng dans valeur pour un tableau
                    stReadValeur.iTypeAffTableau = 0
                End If
                Exit For
            End If
        Next Y
        stRead.iNbElt = G_TabListeSurv(Y).usNbElt
        stRead.lTpsTraitement = 0
        Retour = DevIOEXPVBRead(stRead)
        If (Retour = DEVIO_RETOUR_OK) Then
            'on note l'etat de valeur
            itmadd.SubItems(5) = stRead.pszEtat
            
            'on ne traite pas directement l'affichage des tableaux
            'dans la liste surv
            stReadValeur.iIndElt = 0
            stReadValeur.iTypeAff = G_TypeAff
            stReadValeur.iNbElt = stRead.iNbElt
            stReadValeur.iType = stRead.iType
            
            stReadValeur.bEquation = G_TabListeSurv(Y).bEquation
            
            Retour = DevIOEXPVBReadValeur(stReadValeur)
            If (Retour = DEVIO_RETOUR_OK) Then
                itmadd.SubItems(3) = stReadValeur.pszValeur
                itmadd.SubItems(7) = stReadValeur.pszHoroData
                If ((stReadValeur.pszValeur <> G_TabListeSurv(Y).szValeurSignature) And _
                    (G_TabListeSurv(Y).szValeurSignature <> CHAINE_VIDE)) Then
                    lvListView.ListItems.Item(i).ForeColor = vbRed
                Else
                    lvListView.ListItems.Item(i).ForeColor = vbBlack
                End If
                G_TabListeSurv(Y).szValeur = stReadValeur.pszValeur
            Else
                itmadd.SubItems(5) = ERROR_READ_VALEUR & CHAINE_ESPACE & CStr(Retour)
            End If
        Else
            itmadd.SubItems(5) = ERROR_READ & CHAINE_ESPACE & CStr(Retour)
        End If
    Next i
End Sub

Sub ChargeEltEq(usIDEq As Long)
Dim rstTmp, cpt, VntTempo, Texte, i
Dim usID As Long
Dim usType As Integer

    'recupere dans la table bloc
    Texte = "SELECT * FROM " & TABLE_BLOCS & " WHERE " _
            & COL_IDEQ_BLOCS & "=" & usIDEq
    Set rstTmp = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = rstTmp.RecordCount
    If (cpt > 0) Then
        rstTmp.MoveLast
        cpt = rstTmp.RecordCount
        rstTmp.MoveFirst
        For i = 1 To cpt
            'id
            VntTempo = rstTmp(COL_ID_BLOCS)
            If IsNull(VntTempo) Then
                usID = 0
            Else
                usID = CLng(VntTempo)
            End If
            'maj de la liste
            Call MajListeView(usID, DEVIO_BLOC, CHAINE_VIDE)
            rstTmp.MoveNext
            DoEvents
        Next i
    End If
    'recupere dans la table donnees
    Texte = "SELECT * FROM " & TABLE_DONNEES & " WHERE " _
            & COL_IDEQ_DONNEES & "=" & usIDEq
    Set rstTmp = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = rstTmp.RecordCount
    If (cpt > 0) Then
        rstTmp.MoveLast
        cpt = rstTmp.RecordCount
        rstTmp.MoveFirst
        For i = 1 To cpt
            'id
            VntTempo = rstTmp(COL_ID_DONNEES)
            If IsNull(VntTempo) Then
                usID = 0
            Else
                usID = CLng(VntTempo)
            End If
            'id
            VntTempo = rstTmp(COL_TYPE_DONNEES)
            If IsNull(VntTempo) Then
                usType = 0
            Else
                usType = CInt(VntTempo)
            End If
            'maj de la liste
            Call MajListeView(usID, usType, CHAINE_VIDE)
            rstTmp.MoveNext
            DoEvents
        Next i
    End If
    'recupere dans la table fichier
    Texte = "SELECT * FROM " & TABLE_FICHIERS & " WHERE " _
            & COL_IDEQ_FICHIERS & "=" & usIDEq
    Set rstTmp = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = rstTmp.RecordCount
    If (cpt > 0) Then
        rstTmp.MoveLast
        cpt = rstTmp.RecordCount
        rstTmp.MoveFirst
        For i = 1 To cpt
            'id
            VntTempo = rstTmp(COL_ID_FICHIERS)
            If IsNull(VntTempo) Then
                usID = 0
            Else
                usID = CLng(VntTempo)
            End If
            'maj de la liste
            Call MajListeView(usID, DEVIO_DATA_FILE, CHAINE_VIDE)
            rstTmp.MoveNext
            DoEvents
        Next i
    End If
    
    'recupere dans la table histo
    Texte = "SELECT * FROM " & TABLE_HISTO & " WHERE " _
            & COL_IDEQ_HISTO & "=" & usIDEq
    Set rstTmp = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = rstTmp.RecordCount
    If (cpt > 0) Then
        rstTmp.MoveLast
        cpt = rstTmp.RecordCount
        rstTmp.MoveFirst
        For i = 1 To cpt
            'id
            VntTempo = rstTmp(COL_ID_HISTO)
            If IsNull(VntTempo) Then
                usID = 0
            Else
                usID = CLng(VntTempo)
            End If
            'maj de la liste
            Call MajListeView(usID, DEVIO_DATA_HISTORICAL, CHAINE_VIDE)
            rstTmp.MoveNext
            DoEvents
        Next i
    End If
    
    'recupere dans la table datation
    Texte = "SELECT * FROM " & TABLE_DATATION & " WHERE " _
            & COL_IDEQ_DATATION & "=" & usIDEq
    Set rstTmp = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = rstTmp.RecordCount
    If (cpt > 0) Then
        rstTmp.MoveLast
        cpt = rstTmp.RecordCount
        rstTmp.MoveFirst
        For i = 1 To cpt
            'id
            VntTempo = rstTmp(COL_ID_DATATION)
            If IsNull(VntTempo) Then
                usID = 0
            Else
                usID = CLng(VntTempo)
            End If
            'maj de la liste
            Call MajListeView(usID, DEVIO_DATA_DAY_TIME, CHAINE_VIDE)
            rstTmp.MoveNext
            DoEvents
        Next i
    End If
    
End Sub

Sub ChargeEltBloc(usIDBloc As Long)
Dim rstTmp, cpt, VntTempo, Texte, i
Dim usID As Long
Dim usType As Integer

    'recupere dans la table donnees
    Texte = "SELECT * FROM " & TABLE_DONNEES & " WHERE " _
            & COL_IDBLOC_DONNEES & "=" & usIDBloc
    Set rstTmp = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = rstTmp.RecordCount
    If (cpt > 0) Then
        rstTmp.MoveLast
        cpt = rstTmp.RecordCount
        rstTmp.MoveFirst
        For i = 1 To cpt
            'id
            VntTempo = rstTmp(COL_ID_DONNEES)
            If IsNull(VntTempo) Then
                usID = 0
            Else
                usID = CLng(VntTempo)
            End If
            'id
            VntTempo = rstTmp(COL_TYPE_DONNEES)
            If IsNull(VntTempo) Then
                usType = 0
            Else
                usType = CInt(VntTempo)
            End If
            'maj de la liste
            Call MajListeView(usID, usType, CHAINE_VIDE)
            rstTmp.MoveNext
            DoEvents
        Next i
    End If
    'recupere dans la table fichier
    Texte = "SELECT * FROM " & TABLE_FICHIERS & " WHERE " _
            & COL_IDBLOC_FICHIERS & "=" & usIDBloc
    Set rstTmp = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = rstTmp.RecordCount
    If (cpt > 0) Then
        rstTmp.MoveLast
        cpt = rstTmp.RecordCount
        rstTmp.MoveFirst
        For i = 1 To cpt
            'id
            VntTempo = rstTmp(COL_ID_FICHIERS)
            If IsNull(VntTempo) Then
                usID = 0
            Else
                usID = CLng(VntTempo)
            End If
            'maj de la liste
            Call MajListeView(usID, DEVIO_DATA_FILE, CHAINE_VIDE)
            rstTmp.MoveNext
            DoEvents
        Next i
    End If
    
    'recupere dans la table datation
    Texte = "SELECT * FROM " & TABLE_DATATION & " WHERE " _
            & COL_IDBLOC_DATATION & "=" & usIDBloc
    Set rstTmp = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = rstTmp.RecordCount
    If (cpt > 0) Then
        rstTmp.MoveLast
        cpt = rstTmp.RecordCount
        rstTmp.MoveFirst
        For i = 1 To cpt
            'id
            VntTempo = rstTmp(COL_ID_DATATION)
            If IsNull(VntTempo) Then
                usID = 0
            Else
                usID = CLng(VntTempo)
            End If
            'maj de la liste
            Call MajListeView(usID, DEVIO_DATA_DAY_TIME, CHAINE_VIDE)
            rstTmp.MoveNext
            DoEvents
        Next i
    End If
End Sub


Sub ChgtTabListeSurv()
Dim i As Long
    If (G_NbEltListeSurv > 0) Then
        For i = 0 To G_NbEltListeSurv - 1
            Call MajListeView(G_TabListeSurv(i).lID, G_TabListeSurv(i).usType, CHAINE_VIDE)
        Next i
        BtSupp.Enabled = True
    End If
End Sub

Sub MajTabListeSurv()
Dim i As Long
Dim NbEltListeSurv As Long
Dim TabListeSurv() As TableListeEntite

    NbEltListeSurv = 0
    ReDim TabListeSurv(G_NbEltListeSurv)
    For i = 0 To G_NbEltListeSurv - 1
        If (G_TabListeSurv(i).bExistant) Then
            TabListeSurv(NbEltListeSurv).lID = G_TabListeSurv(i).lID
            TabListeSurv(NbEltListeSurv).usType = G_TabListeSurv(i).usType
            TabListeSurv(NbEltListeSurv).usNbElt = G_TabListeSurv(i).usNbElt
            TabListeSurv(NbEltListeSurv).szMnemo = G_TabListeSurv(i).szMnemo
            NbEltListeSurv = NbEltListeSurv + 1
        End If
    Next i
    G_NbEltListeSurv = NbEltListeSurv
    'CT 11/01/07: sais pas a quoi sert cette fonction en sortie de la form
    'mais elle provoque des disfonctionnements
    'ReDim G_TabListeSurv(G_NbEltListeSurv)
    For i = 0 To G_NbEltListeSurv - 1
        G_TabListeSurv(i).lID = TabListeSurv(i).lID
        G_TabListeSurv(i).usType = TabListeSurv(i).usType
        G_TabListeSurv(i).usNbElt = TabListeSurv(i).usNbElt
        G_TabListeSurv(i).szMnemo = TabListeSurv(i).szMnemo
        G_TabListeSurv(i).bExistant = True
    Next i

End Sub
