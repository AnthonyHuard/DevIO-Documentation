VERSION 5.00
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
Begin VB.Form FrmEvtFiltreEntite 
   BorderStyle     =   3  'Fixed Dialog
   Caption         =   "filtre entite"
   ClientHeight    =   7440
   ClientLeft      =   2310
   ClientTop       =   720
   ClientWidth     =   8730
   Icon            =   "FrmEvtFiltreEntite.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   LockControls    =   -1  'True
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   7440
   ScaleWidth      =   8730
   ShowInTaskbar   =   0   'False
   Tag             =   "5386"
   Begin VB.CommandButton BtAnnuler 
      BackColor       =   &H00C0C0C0&
      Caption         =   "Annuler"
      DownPicture     =   "FrmEvtFiltreEntite.frx":030A
      Height          =   375
      Left            =   6735
      TabIndex        =   7
      Tag             =   "5018"
      Top             =   6630
      Width           =   1455
   End
   Begin VB.CommandButton BtEnreg 
      Caption         =   "Enr. Filtre"
      Height          =   375
      Left            =   3615
      TabIndex        =   6
      Tag             =   "5387"
      Top             =   6030
      Width           =   1455
   End
   Begin VB.CommandButton BtSupp 
      Caption         =   "supprimer"
      Height          =   375
      Left            =   2055
      TabIndex        =   5
      Tag             =   "5311"
      Top             =   6030
      Width           =   1455
   End
   Begin VB.CommandButton BtAjouter 
      BackColor       =   &H00C0C0C0&
      Caption         =   "Nouveau"
      Height          =   375
      Left            =   495
      TabIndex        =   4
      Tag             =   "5123"
      Top             =   6030
      Width           =   1455
   End
   Begin VB.CommandButton BtChgt 
      Caption         =   "Chg Filtre"
      Height          =   375
      Left            =   5175
      TabIndex        =   3
      Tag             =   "5388"
      Top             =   6030
      Width           =   1455
   End
   Begin VB.CommandButton BtValider 
      Caption         =   "valider"
      Height          =   375
      Left            =   6735
      TabIndex        =   2
      Tag             =   "5017"
      Top             =   6030
      Width           =   1455
   End
   Begin VB.Frame FrameFitre 
      Height          =   990
      Left            =   255
      TabIndex        =   1
      Top             =   255
      Width           =   8205
      Begin VB.OptionButton OptionFiltre 
         Caption         =   "filtre"
         Height          =   330
         Left            =   4620
         TabIndex        =   9
         Tag             =   "5157"
         Top             =   345
         Width           =   2760
      End
      Begin VB.OptionButton OptionAucun 
         Caption         =   "aucun"
         Height          =   330
         Left            =   915
         TabIndex        =   8
         Tag             =   "5389"
         Top             =   345
         Width           =   2760
      End
   End
   Begin MSComctlLib.ListView lvListView 
      CausesValidation=   0   'False
      Height          =   3975
      Left            =   240
      TabIndex        =   0
      Top             =   1530
      Width           =   8205
      _ExtentX        =   14473
      _ExtentY        =   7011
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
Attribute VB_Name = "FrmEvtFiltreEntite"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit
Dim M_NbEltListeFiltreEntite As Long
Dim M_TabListeFiltreEntite() As TableListeEntite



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
            Call MajTabListeFiltreEntite(usID, usType)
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
    Call MajListeView

End Sub

Private Sub BtAnnuler_Click()
    G_szScenarioSelect = CHAINE_VIDE
    G_szDescScenarioSelect = CHAINE_VIDE
    Unload Me
End Sub


Private Sub BtChgt_Click()
Dim cpt, i As Integer
Dim VntTempo  As Variant
Dim usType As Integer
Dim lID As Long

    G_szSaveScenarioSelect = G_szScenarioSelect
    G_szScenarioSelect = CHAINE_VIDE
    FrmScenarioChgt.Show vbModal
    If (G_szScenarioSelect <> CHAINE_VIDE) Then
        G_szSaveScenarioSelect = G_szScenarioSelect
        M_NbEltListeFiltreEntite = 0
        ReDim M_TabListeFiltreEntite(M_NbEltListeFiltreEntite)
    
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
                Call MajListeView
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
            Next i
        End If
    End If
    G_szScenarioSelect = G_szSaveScenarioSelect
End Sub

Private Sub BtEnreg_Click()
    FrmScenarioNew.Show vbModal
End Sub

Private Sub BtSupp_Click()
Dim i, z, Y As Long
Dim bSupp As Boolean
Dim NbEltListeFiltreEntite As Long
Dim TabListeFiltreEntite() As TableListeEntite

        bSupp = False
        For z = 1 To lvListView.ListItems.COUNT
            'si au moins un item de select.
            If (lvListView.ListItems.Item(z).Selected) Then
                For i = 0 To M_NbEltListeFiltreEntite - 1
                    If (lvListView.ListItems.Item(z).text = M_TabListeFiltreEntite(i).szMnemo) Then
                        M_TabListeFiltreEntite(i).bExistant = False
                        bSupp = True
                        Exit For
                    End If
                Next i
            End If
        Next z
        
        If (bSupp) Then
            NbEltListeFiltreEntite = M_NbEltListeFiltreEntite
            ReDim TabListeFiltreEntite(NbEltListeFiltreEntite)
            Y = 0
            For i = 0 To M_NbEltListeFiltreEntite - 1
                If (M_TabListeFiltreEntite(i).bExistant = True) Then
                    TabListeFiltreEntite(Y).lID = M_TabListeFiltreEntite(i).lID
                    TabListeFiltreEntite(Y).usType = M_TabListeFiltreEntite(i).usType
                    Y = Y + 1
                End If
            Next i
            M_NbEltListeFiltreEntite = 0
            ReDim M_TabListeFiltreEntite(M_NbEltListeFiltreEntite)
            For i = 0 To Y - 1
                Call MajTabListeFiltreEntite(TabListeFiltreEntite(i).lID, TabListeFiltreEntite(i).usType)
            Next i
            
            Call MajListeView
        End If

End Sub


Private Sub BtValider_Click()
Dim Retour As Integer
Dim i As Long
Dim NbExistant As Long
    'si aucun filtre de selectionne
    If (OptionAucun.value = True) Then
        Retour = DevIOEXPVBDebutMajFiltreEntite(False)
        DoEvents
        Retour = DevIOEXPVBFinMajFiltreEntite()
        G_bFiltreEntite = False
    Else
        G_bFiltreEntite = True
        Retour = DevIOEXPVBDebutMajFiltreEntite(True)
        'pour toutes les entites du tableau
        For i = 0 To M_NbEltListeFiltreEntite - 1
            If (M_TabListeFiltreEntite(i).bExistant) Then
                'on ajoute l'entite au tableau de la dll
                Retour = DevIOEXPVBMajFiltreEntite(M_TabListeFiltreEntite(i).szMnemo, i)
                DoEvents
            End If
        Next i
        Retour = DevIOEXPVBFinMajFiltreEntite()
    End If
    If (Retour = DEVIO_RETOUR_OK) Then
        'maj du tab global
        ReDim G_TabListeFiltreEntite(M_NbEltListeFiltreEntite)
        NbExistant = 0
        For i = 0 To M_NbEltListeFiltreEntite - 1
            If (M_TabListeFiltreEntite(i).bExistant) Then
                G_TabListeFiltreEntite(NbExistant).bExistant = _
                                M_TabListeFiltreEntite(i).bExistant
                G_TabListeFiltreEntite(NbExistant).lID = _
                                M_TabListeFiltreEntite(i).lID
                G_TabListeFiltreEntite(NbExistant).usType = _
                                M_TabListeFiltreEntite(i).usType
                NbExistant = NbExistant + 1
                                
            End If
        Next i
        G_NbEltListeFiltreEntite = NbExistant
    End If
    Unload Me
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
    Me.BtChgt.Enabled = False
    Me.BtEnreg.Enabled = False
    If (G_bFiltreEntite = False) Then
        OptionAucun.value = True
        M_NbEltListeFiltreEntite = 0
        Call InitListeView
        BtSupp.Enabled = False
    Else
        OptionFiltre.value = True
        M_NbEltListeFiltreEntite = 0
        Call InitListeView
        Call ChgtTabListeFiltreEntite
    End If
End Sub

Sub InitListeView()
Dim clmAdd
    'clear des entetes de colonnes
    lvListView.ColumnHeaders.Clear
    'Add les entetes de colonnes
    'Mnemo
    Set clmAdd = lvListView.ColumnHeaders.Add(text:=DllLoadResString(CLng(5006)))
    'Description
    Set clmAdd = lvListView.ColumnHeaders.Add(text:=DllLoadResString(CLng(5007)))
    clmAdd.Width = 3000
    'Type
    Set clmAdd = lvListView.ColumnHeaders.Add(text:=DllLoadResString(CLng(5010)))
    clmAdd.Width = 3000
    
    'List view style rapport
    lvListView.View = lvwReport
    
    'clear des entetes de colonnes
    lvListView.ListItems.Clear
    
    'aucune entitté dans la liste
    G_TabProjets(G_IndProjetSelect).usCptIDListe = 0
    
End Sub
Sub MajListeView()
Dim i As Long
Dim itmadd
            
    'clear des entetes de colonnes
    lvListView.ListItems.Clear
            
    ReDim G_TabProjets(G_IndProjetSelect).TabIDType(M_NbEltListeFiltreEntite)
    G_TabProjets(G_IndProjetSelect).usCptIDListe = M_NbEltListeFiltreEntite
    
    For i = 0 To M_NbEltListeFiltreEntite - 1
        'mnemo
        Set itmadd = lvListView.ListItems.Add(text:=CStr(M_TabListeFiltreEntite(i).szMnemo))
        'description
        itmadd.SubItems(1) = M_TabListeFiltreEntite(i).szDescription
        'type
        itmadd.SubItems(2) = M_TabListeFiltreEntite(i).szType
        G_TabProjets(G_IndProjetSelect).TabIDType(i).lID = M_TabListeFiltreEntite(i).lID
        G_TabProjets(G_IndProjetSelect).TabIDType(i).usType = M_TabListeFiltreEntite(i).usType
        G_TabProjets(G_IndProjetSelect).TabIDType(i).szMnemo = M_TabListeFiltreEntite(i).szMnemo
    Next i
    BtSupp.Enabled = True
            
    fMainForm.sbStatusBar.Panels(1).text = DllLoadResString(CLng(5092)) & CHAINE_ESPACE & CStr(M_NbEltListeFiltreEntite)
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
            Call MajTabListeFiltreEntite(usID, DEVIO_BLOC)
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
            Call MajTabListeFiltreEntite(usID, usType)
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
            Call MajTabListeFiltreEntite(usID, DEVIO_DATA_FILE)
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
            Call MajTabListeFiltreEntite(usID, DEVIO_DATA_HISTORICAL)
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
            Call MajTabListeFiltreEntite(usID, DEVIO_DATA_DAY_TIME)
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
            Call MajTabListeFiltreEntite(usID, usType)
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
            Call MajTabListeFiltreEntite(usID, DEVIO_DATA_FILE)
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
            Call MajTabListeFiltreEntite(usID, DEVIO_DATA_DAY_TIME)
            rstTmp.MoveNext
            DoEvents
        Next i
    End If
End Sub


Private Sub OptionAucun_Click()
    Me.BtAjouter.Enabled = False
    Me.BtChgt.Enabled = False
    Me.BtEnreg.Enabled = False
    Me.BtSupp.Enabled = False
    Me.lvListView.Enabled = False
End Sub

Private Sub OptionFiltre_Click()
    Me.BtAjouter.Enabled = True
    Me.BtChgt.Enabled = False
    Me.BtEnreg.Enabled = False
    Me.BtSupp.Enabled = False
    Me.lvListView.Enabled = True

End Sub

Sub ChgtTabListeFiltreEntite()
Dim i As Long
    If (G_NbEltListeFiltreEntite > 0) Then
        For i = 0 To G_NbEltListeFiltreEntite - 1
            Call MajTabListeFiltreEntite(G_TabListeFiltreEntite(i).lID, G_TabListeFiltreEntite(i).usType)
        Next i
        Call MajListeView
    End If
End Sub
Sub MajTabListeFiltreEntite(usID As Long, usType As Integer)
Dim rstTmp, cpt, VntTempo, szMnemo, szDescription, szType, Texte, usTypeDonnee, itmadd, usNbElt
            
    'suivant le type de lnk
    szMnemo = CHAINE_VIDE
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
            'type d'entite
            szType = DllLoadResString(CLng(5102))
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
            'type d'entite
            szType = DllLoadResString(CLng(5103))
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
                   
        End If
              
    End Select
    
    'renseigne la ligne
    If (szMnemo <> CHAINE_VIDE) Then
        M_NbEltListeFiltreEntite = M_NbEltListeFiltreEntite + 1
        ReDim Preserve M_TabListeFiltreEntite(M_NbEltListeFiltreEntite)
        M_TabListeFiltreEntite(M_NbEltListeFiltreEntite - 1).bExistant = True
        M_TabListeFiltreEntite(M_NbEltListeFiltreEntite - 1).szType = szType
        M_TabListeFiltreEntite(M_NbEltListeFiltreEntite - 1).lID = usID
        M_TabListeFiltreEntite(M_NbEltListeFiltreEntite - 1).usType = usType
        M_TabListeFiltreEntite(M_NbEltListeFiltreEntite - 1).usNbElt = usNbElt
        M_TabListeFiltreEntite(M_NbEltListeFiltreEntite - 1).szDescription = szDescription
        M_TabListeFiltreEntite(M_NbEltListeFiltreEntite - 1).szMnemo = szMnemo
    End If
End Sub


