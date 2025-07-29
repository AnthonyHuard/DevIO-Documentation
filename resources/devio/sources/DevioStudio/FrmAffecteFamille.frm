VERSION 5.00
Begin VB.Form FrmAffecteFamille 
   BorderStyle     =   3  'Fixed Dialog
   Caption         =   "affecte famille"
   ClientHeight    =   3690
   ClientLeft      =   45
   ClientTop       =   330
   ClientWidth     =   5280
   Icon            =   "FrmAffecteFamille.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   LockControls    =   -1  'True
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   3690
   ScaleWidth      =   5280
   ShowInTaskbar   =   0   'False
   StartUpPosition =   1  'CenterOwner
   Tag             =   "5408"
   Begin VB.OptionButton OptionEqBloc 
      Caption         =   "Par Equipement ou bloc"
      Height          =   270
      Left            =   405
      TabIndex        =   3
      Tag             =   "5406"
      Top             =   900
      Width           =   4530
   End
   Begin VB.OptionButton OptionTypeDevio 
      Caption         =   "Par type (DEVIO)"
      Height          =   270
      Left            =   405
      TabIndex        =   2
      Tag             =   "5405"
      Top             =   285
      Width           =   4590
   End
   Begin VB.CommandButton BtAnnuler 
      Caption         =   "Annuler"
      Height          =   375
      Left            =   3585
      TabIndex        =   1
      Tag             =   "5018"
      Top             =   3105
      Width           =   1455
   End
   Begin VB.CommandButton BtValider 
      Caption         =   "Valider"
      Height          =   375
      Left            =   1965
      TabIndex        =   0
      Tag             =   "5017"
      Top             =   3105
      Width           =   1455
   End
   Begin VB.Frame FrameEqBloc 
      Height          =   1920
      Left            =   240
      TabIndex        =   4
      Top             =   675
      Width           =   4785
      Begin VB.ComboBox ComboFamille 
         Height          =   315
         Left            =   3480
         Style           =   2  'Dropdown List
         TabIndex        =   8
         Top             =   1275
         Width           =   915
      End
      Begin VB.TextBox chEqBloc 
         Height          =   285
         Left            =   390
         TabIndex        =   6
         Top             =   750
         Width           =   3255
      End
      Begin VB.CommandButton BtEqBloc 
         Caption         =   "..."
         Height          =   285
         Left            =   3735
         TabIndex        =   5
         Top             =   750
         Width           =   660
      End
      Begin VB.Label LabelFamille 
         Caption         =   "Numéro de famille "
         Height          =   285
         Left            =   390
         TabIndex        =   7
         Tag             =   "5407"
         Top             =   1275
         Width           =   2670
      End
   End
   Begin VB.Label LabelAttente 
      Caption         =   "Veuillez patienter, cette opération peut durer plusieurs minutes ...."
      Height          =   240
      Left            =   270
      TabIndex        =   9
      Tag             =   "5409"
      Top             =   2715
      Width           =   4770
   End
End
Attribute VB_Name = "FrmAffecteFamille"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit
Dim M_NbEltAffecteFamille As Long
Dim M_TabAffecteFamille() As TableListe

Private Sub BtAnnuler_Click()
    Unload Me
End Sub

Private Sub BtEqBloc_Click()
    G_usModeListeEntite = MODE_LISTE_EQ_BLOC
    G_szFiltreSup = CHAINE_VIDE
    G_szDonneesSel = CHAINE_VIDE
    G_TabProjets(G_IndProjetSelect).usCptIDListe = 0
    FrmListeEntite.lvListView.MultiSelect = False
    FrmListeEntite.Show vbModal
    If (G_szDonneesSel <> CHAINE_VIDE) Then
        chEqBloc.Text = G_szDonneesSel
    End If

End Sub

Private Sub BtValider_Click()
Dim usID As Long
Dim cpt  As Integer
Dim Texte As String
Dim VntTempo As Variant
Dim rstTmp

    LabelAttente.Visible = True
    'init du tableau
    M_NbEltAffecteFamille = 0
    ReDim M_TabAffecteFamille(M_NbEltAffecteFamille)
    'si option par eq ou bloc
    If (OptionEqBloc.Value = True) Then
        'si EQ
        If (G_szTypeEntite = EQ) Then
            'recherche l'id de l'eq
            Texte = "SELECT * FROM " & TABLE_EQ & " WHERE " _
                    & COL_MNEMO_EQ & "='" & chEqBloc.Text & "'"
            Set rstTmp = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = rstTmp.RecordCount
            If (cpt > 0) Then
                rstTmp.MoveLast
                'id
                VntTempo = rstTmp(COL_ID_EQ)
                If IsNull(VntTempo) Then
                    usID = 0
                Else
                    usID = CLng(VntTempo)
                End If
                Call ChargeEltEq(usID)
                Call MajFamilleBD
            End If
            
        Else
            'sinon bloc
            'recherche l'id de l'eq
            Texte = "SELECT * FROM " & TABLE_BLOCS & " WHERE " _
                    & COL_MNEMO_BLOCS & "='" & chEqBloc.Text & "'"
            Set rstTmp = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = rstTmp.RecordCount
            If (cpt > 0) Then
                rstTmp.MoveLast
                'id
                VntTempo = rstTmp(COL_ID_BLOCS)
                If IsNull(VntTempo) Then
                    usID = 0
                Else
                    usID = CLng(VntTempo)
                End If
                Call ChargeEltBloc(usID)
                Call MajFamilleBD
            End If
        End If
    Else
        'option par type DEVIO
        Call ChargeEltBD
        Call MajFamilleBD
    End If
    LabelAttente.Visible = False
End Sub

Private Sub Form_KeyDown(KeyCode As Integer, Shift As Integer)
    'si c'est la touche ECHAP on ferme la fenetre
    If (KeyCode = vbKeyEscape) Then
        Unload Me
    End If
    If (KeyCode = vbKeyReturn) Then
        'si version exploitation modif impossible
        If (G_usFctDevioStudio <> FCT_EXPLOITATION) Then
           BtValider_Click
        End If
    End If

End Sub

Private Sub Form_Load()
Dim i As Integer
    DllLoadResStrings Me
    
    LabelAttente.Visible = False
    OptionTypeDevio.Value = True
    BtEqBloc.Enabled = False
    chEqBloc.Enabled = False
    ComboFamille.Enabled = False
    LabelFamille.Enabled = False
    FrameEqBloc.Enabled = False
    
    'chgt de la combo
    For i = 1 To 255
        ComboFamille.AddItem (CStr(i))
    Next i
    ComboFamille.Text = "255"
    
    'si version exploitation modif impossible
    If (G_usFctDevioStudio = FCT_EXPLOITATION) Then
        Me.BtValider.Enabled = False
    End If
    
End Sub

Private Sub OptionEqBloc_Click()
    BtEqBloc.Enabled = True
    chEqBloc.Enabled = True
    ComboFamille.Enabled = True
    LabelFamille.Enabled = True
    FrameEqBloc.Enabled = True
End Sub

Private Sub OptionTypeDevio_Click()
    BtEqBloc.Enabled = False
    chEqBloc.Enabled = False
    ComboFamille.Enabled = False
    LabelFamille.Enabled = False
    FrameEqBloc.Enabled = False
End Sub
Sub ChargeEltEq(usIDEq As Long)
Dim rstTmp, cpt, VntTempo, Texte, i
Dim usID As Long
Dim usType As Integer
Dim Ind As Long

    Ind = 0
    'Elt eq
    M_NbEltAffecteFamille = M_NbEltAffecteFamille + 1
    ReDim Preserve M_TabAffecteFamille(M_NbEltAffecteFamille)
    M_TabAffecteFamille(Ind).lID = usIDEq
    M_TabAffecteFamille(Ind).usType = DEVIO_EQUIPMENT
    Ind = Ind + 1
    
    'recupere dans la table bloc
    Texte = "SELECT * FROM " & TABLE_BLOCS & " WHERE " _
            & COL_IDEQ_BLOCS & "=" & usIDEq
    Set rstTmp = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = rstTmp.RecordCount
    If (cpt > 0) Then
        rstTmp.MoveLast
        cpt = rstTmp.RecordCount
        M_NbEltAffecteFamille = M_NbEltAffecteFamille + cpt
        ReDim Preserve M_TabAffecteFamille(M_NbEltAffecteFamille)
        rstTmp.MoveFirst
        For i = 1 To cpt
            'id
            VntTempo = rstTmp(COL_ID_BLOCS)
            If IsNull(VntTempo) Then
                usID = 0
            Else
                usID = CLng(VntTempo)
            End If
            M_TabAffecteFamille(Ind).lID = usID
            M_TabAffecteFamille(Ind).usType = DEVIO_BLOC
            Ind = Ind + 1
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
        M_NbEltAffecteFamille = M_NbEltAffecteFamille + cpt
        ReDim Preserve M_TabAffecteFamille(M_NbEltAffecteFamille)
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
            M_TabAffecteFamille(Ind).lID = usID
            M_TabAffecteFamille(Ind).usType = usType
            Ind = Ind + 1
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
        M_NbEltAffecteFamille = M_NbEltAffecteFamille + cpt
        ReDim Preserve M_TabAffecteFamille(M_NbEltAffecteFamille)
        rstTmp.MoveFirst
        For i = 1 To cpt
            'id
            VntTempo = rstTmp(COL_ID_FICHIERS)
            If IsNull(VntTempo) Then
                usID = 0
            Else
                usID = CLng(VntTempo)
            End If
            M_TabAffecteFamille(Ind).lID = usID
            M_TabAffecteFamille(Ind).usType = DEVIO_DATA_FILE
            Ind = Ind + 1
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
        M_NbEltAffecteFamille = M_NbEltAffecteFamille + cpt
        ReDim Preserve M_TabAffecteFamille(M_NbEltAffecteFamille)
        rstTmp.MoveFirst
        For i = 1 To cpt
            'id
            VntTempo = rstTmp(COL_ID_HISTO)
            If IsNull(VntTempo) Then
                usID = 0
            Else
                usID = CLng(VntTempo)
            End If
            M_TabAffecteFamille(Ind).lID = usID
            M_TabAffecteFamille(Ind).usType = DEVIO_DATA_HISTORICAL
            Ind = Ind + 1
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
        M_NbEltAffecteFamille = M_NbEltAffecteFamille + cpt
        ReDim Preserve M_TabAffecteFamille(M_NbEltAffecteFamille)
        rstTmp.MoveFirst
        For i = 1 To cpt
            'id
            VntTempo = rstTmp(COL_ID_DATATION)
            If IsNull(VntTempo) Then
                usID = 0
            Else
                usID = CLng(VntTempo)
            End If
            M_TabAffecteFamille(Ind).lID = usID
            M_TabAffecteFamille(Ind).usType = DEVIO_DATA_DAY_TIME
            Ind = Ind + 1
            rstTmp.MoveNext
            DoEvents
        Next i
    End If
    
End Sub

Sub ChargeEltBloc(usIDBloc As Long)
Dim rstTmp, cpt, VntTempo, Texte, i
Dim usID As Long
Dim usType As Integer
Dim Ind  As Long

    Ind = 0
    'Elt bloc
    M_NbEltAffecteFamille = M_NbEltAffecteFamille + 1
    ReDim Preserve M_TabAffecteFamille(M_NbEltAffecteFamille)
    M_TabAffecteFamille(Ind).lID = usIDBloc
    M_TabAffecteFamille(Ind).usType = DEVIO_BLOC
    Ind = Ind + 1
    
    'recupere dans la table donnees
    Texte = "SELECT * FROM " & TABLE_DONNEES & " WHERE " _
            & COL_IDBLOC_DONNEES & "=" & usIDBloc
    Set rstTmp = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = rstTmp.RecordCount
    If (cpt > 0) Then
        rstTmp.MoveLast
        cpt = rstTmp.RecordCount
        M_NbEltAffecteFamille = M_NbEltAffecteFamille + cpt
        ReDim Preserve M_TabAffecteFamille(M_NbEltAffecteFamille)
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
            M_TabAffecteFamille(Ind).lID = usID
            M_TabAffecteFamille(Ind).usType = usType
            Ind = Ind + 1
            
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
        M_NbEltAffecteFamille = M_NbEltAffecteFamille + cpt
        ReDim Preserve M_TabAffecteFamille(M_NbEltAffecteFamille)
        rstTmp.MoveFirst
        For i = 1 To cpt
            'id
            VntTempo = rstTmp(COL_ID_FICHIERS)
            If IsNull(VntTempo) Then
                usID = 0
            Else
                usID = CLng(VntTempo)
            End If
            M_TabAffecteFamille(Ind).lID = usID
            M_TabAffecteFamille(Ind).usType = DEVIO_DATA_FILE
            Ind = Ind + 1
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
        M_NbEltAffecteFamille = M_NbEltAffecteFamille + cpt
        ReDim Preserve M_TabAffecteFamille(M_NbEltAffecteFamille)
        rstTmp.MoveFirst
        For i = 1 To cpt
            'id
            VntTempo = rstTmp(COL_ID_DATATION)
            If IsNull(VntTempo) Then
                usID = 0
            Else
                usID = CLng(VntTempo)
            End If
            M_TabAffecteFamille(Ind).lID = usID
            M_TabAffecteFamille(Ind).usType = DEVIO_DATA_DAY_TIME
            Ind = Ind + 1
            rstTmp.MoveNext
            DoEvents
        Next i
    End If
End Sub

Sub ChargeEltBD()
Dim rstTmp, cpt, VntTempo, Texte, i
Dim usID As Long
Dim usType As Integer
Dim Ind As Long

    Ind = 0
    'recupere dans la table carte
    Texte = "SELECT * FROM " & TABLE_CARTES
    Set rstTmp = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = rstTmp.RecordCount
    If (cpt > 0) Then
        rstTmp.MoveLast
        cpt = rstTmp.RecordCount
        M_NbEltAffecteFamille = M_NbEltAffecteFamille + cpt
        ReDim Preserve M_TabAffecteFamille(M_NbEltAffecteFamille)
        rstTmp.MoveFirst
        For i = 1 To cpt
            'id
            VntTempo = rstTmp(COL_ID_CARTES)
            If IsNull(VntTempo) Then
                usID = 0
            Else
                usID = CLng(VntTempo)
            End If
            M_TabAffecteFamille(Ind).lID = usID
            M_TabAffecteFamille(Ind).usType = DEVIO_BOARD
            Ind = Ind + 1
            rstTmp.MoveNext
            DoEvents
        Next i
    End If
    'recupere dans la table interf canal
    Texte = "SELECT * FROM " & TABLE_INTERFCANAL
    Set rstTmp = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = rstTmp.RecordCount
    If (cpt > 0) Then
        rstTmp.MoveLast
        cpt = rstTmp.RecordCount
        M_NbEltAffecteFamille = M_NbEltAffecteFamille + cpt
        ReDim Preserve M_TabAffecteFamille(M_NbEltAffecteFamille)
        rstTmp.MoveFirst
        For i = 1 To cpt
            'id
            VntTempo = rstTmp(COL_ID_INTERFCANAL)
            If IsNull(VntTempo) Then
                usID = 0
            Else
                usID = CLng(VntTempo)
            End If
            M_TabAffecteFamille(Ind).lID = usID
            M_TabAffecteFamille(Ind).usType = DEVIO_CHANNEL_INTERFACE
            Ind = Ind + 1
            rstTmp.MoveNext
            DoEvents
        Next i
    End If
    'recupere dans la table canal
    Texte = "SELECT * FROM " & TABLE_CANAL
    Set rstTmp = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = rstTmp.RecordCount
    If (cpt > 0) Then
        rstTmp.MoveLast
        cpt = rstTmp.RecordCount
        M_NbEltAffecteFamille = M_NbEltAffecteFamille + cpt
        ReDim Preserve M_TabAffecteFamille(M_NbEltAffecteFamille)
        rstTmp.MoveFirst
        For i = 1 To cpt
            'id
            VntTempo = rstTmp(COL_ID_CANAL)
            If IsNull(VntTempo) Then
                usID = 0
            Else
                usID = CLng(VntTempo)
            End If
            M_TabAffecteFamille(Ind).lID = usID
            M_TabAffecteFamille(Ind).usType = DEVIO_CHANNEL
            Ind = Ind + 1
            rstTmp.MoveNext
            DoEvents
        Next i
    End If
    'recupere dans la table interf eq
    Texte = "SELECT * FROM " & TABLE_INTERFEQ
    Set rstTmp = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = rstTmp.RecordCount
    If (cpt > 0) Then
        rstTmp.MoveLast
        cpt = rstTmp.RecordCount
        M_NbEltAffecteFamille = M_NbEltAffecteFamille + cpt
        ReDim Preserve M_TabAffecteFamille(M_NbEltAffecteFamille)
        rstTmp.MoveFirst
        For i = 1 To cpt
            'id
            VntTempo = rstTmp(COL_ID_INTERFEQ)
            If IsNull(VntTempo) Then
                usID = 0
            Else
                usID = CLng(VntTempo)
            End If
            M_TabAffecteFamille(Ind).lID = usID
            M_TabAffecteFamille(Ind).usType = DEVIO_EQUIPMENT_INTERFACE
            Ind = Ind + 1
            rstTmp.MoveNext
            DoEvents
        Next i
    End If
    'recupere dans la table eq
    Texte = "SELECT * FROM " & TABLE_EQ
    Set rstTmp = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = rstTmp.RecordCount
    If (cpt > 0) Then
        rstTmp.MoveLast
        cpt = rstTmp.RecordCount
        M_NbEltAffecteFamille = M_NbEltAffecteFamille + cpt
        ReDim Preserve M_TabAffecteFamille(M_NbEltAffecteFamille)
        rstTmp.MoveFirst
        For i = 1 To cpt
            'id
            VntTempo = rstTmp(COL_ID_EQ)
            If IsNull(VntTempo) Then
                usID = 0
            Else
                usID = CLng(VntTempo)
            End If
            M_TabAffecteFamille(Ind).lID = usID
            M_TabAffecteFamille(Ind).usType = DEVIO_EQUIPMENT
            Ind = Ind + 1
            rstTmp.MoveNext
            DoEvents
        Next i
    End If
    'recupere dans la table bloc
    Texte = "SELECT * FROM " & TABLE_BLOCS
    Set rstTmp = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = rstTmp.RecordCount
    If (cpt > 0) Then
        rstTmp.MoveLast
        cpt = rstTmp.RecordCount
        M_NbEltAffecteFamille = M_NbEltAffecteFamille + cpt
        ReDim Preserve M_TabAffecteFamille(M_NbEltAffecteFamille)
        rstTmp.MoveFirst
        For i = 1 To cpt
            'id
            VntTempo = rstTmp(COL_ID_BLOCS)
            If IsNull(VntTempo) Then
                usID = 0
            Else
                usID = CLng(VntTempo)
            End If
            M_TabAffecteFamille(Ind).lID = usID
            M_TabAffecteFamille(Ind).usType = DEVIO_BLOC
            Ind = Ind + 1
            rstTmp.MoveNext
            DoEvents
        Next i
    End If
    'recupere dans la table donnees
    Texte = "SELECT * FROM " & TABLE_DONNEES
    Set rstTmp = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = rstTmp.RecordCount
    If (cpt > 0) Then
        rstTmp.MoveLast
        cpt = rstTmp.RecordCount
        M_NbEltAffecteFamille = M_NbEltAffecteFamille + cpt
        ReDim Preserve M_TabAffecteFamille(M_NbEltAffecteFamille)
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
            M_TabAffecteFamille(Ind).lID = usID
            M_TabAffecteFamille(Ind).usType = usType
            Ind = Ind + 1
            rstTmp.MoveNext
            DoEvents
        Next i
    End If
    'recupere dans la table fichier
    Texte = "SELECT * FROM " & TABLE_FICHIERS
    Set rstTmp = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = rstTmp.RecordCount
    If (cpt > 0) Then
        rstTmp.MoveLast
        cpt = rstTmp.RecordCount
        M_NbEltAffecteFamille = M_NbEltAffecteFamille + cpt
        ReDim Preserve M_TabAffecteFamille(M_NbEltAffecteFamille)
        rstTmp.MoveFirst
        For i = 1 To cpt
            'id
            VntTempo = rstTmp(COL_ID_FICHIERS)
            If IsNull(VntTempo) Then
                usID = 0
            Else
                usID = CLng(VntTempo)
            End If
            M_TabAffecteFamille(Ind).lID = usID
            M_TabAffecteFamille(Ind).usType = DEVIO_DATA_FILE
            Ind = Ind + 1
            rstTmp.MoveNext
            DoEvents
        Next i
    End If
    
    'recupere dans la table histo
    Texte = "SELECT * FROM " & TABLE_HISTO
    Set rstTmp = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = rstTmp.RecordCount
    If (cpt > 0) Then
        rstTmp.MoveLast
        cpt = rstTmp.RecordCount
        M_NbEltAffecteFamille = M_NbEltAffecteFamille + cpt
        ReDim Preserve M_TabAffecteFamille(M_NbEltAffecteFamille)
        rstTmp.MoveFirst
        For i = 1 To cpt
            'id
            VntTempo = rstTmp(COL_ID_HISTO)
            If IsNull(VntTempo) Then
                usID = 0
            Else
                usID = CLng(VntTempo)
            End If
            M_TabAffecteFamille(Ind).lID = usID
            M_TabAffecteFamille(Ind).usType = DEVIO_DATA_HISTORICAL
            Ind = Ind + 1
            rstTmp.MoveNext
            DoEvents
        Next i
    End If
    
    'recupere dans la table datation
    Texte = "SELECT * FROM " & TABLE_DATATION
    Set rstTmp = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = rstTmp.RecordCount
    If (cpt > 0) Then
        rstTmp.MoveLast
        cpt = rstTmp.RecordCount
        M_NbEltAffecteFamille = M_NbEltAffecteFamille + cpt
        ReDim Preserve M_TabAffecteFamille(M_NbEltAffecteFamille)
        rstTmp.MoveFirst
        For i = 1 To cpt
            'id
            VntTempo = rstTmp(COL_ID_DATATION)
            If IsNull(VntTempo) Then
                usID = 0
            Else
                usID = CLng(VntTempo)
            End If
            M_TabAffecteFamille(Ind).lID = usID
            M_TabAffecteFamille(Ind).usType = DEVIO_DATA_DAY_TIME
            Ind = Ind + 1
            rstTmp.MoveNext
            DoEvents
        Next i
    End If
    'recupere dans la table var phy
    Texte = "SELECT * FROM " & TABLE_VARPHYSI
    Set rstTmp = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = rstTmp.RecordCount
    If (cpt > 0) Then
        rstTmp.MoveLast
        cpt = rstTmp.RecordCount
        M_NbEltAffecteFamille = M_NbEltAffecteFamille + cpt
        ReDim Preserve M_TabAffecteFamille(M_NbEltAffecteFamille)
        rstTmp.MoveFirst
        For i = 1 To cpt
            'id
            VntTempo = rstTmp(COL_ID_VARPHYSI)
            If IsNull(VntTempo) Then
                usID = 0
            Else
                usID = CLng(VntTempo)
            End If
            M_TabAffecteFamille(Ind).lID = usID
            M_TabAffecteFamille(Ind).usType = DEVIO_DATA_PHYSICAL
            Ind = Ind + 1
            rstTmp.MoveNext
            DoEvents
        Next i
    End If
    'recupere dans la table var log
    Texte = "SELECT * FROM " & TABLE_VARLOG
    Set rstTmp = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = rstTmp.RecordCount
    If (cpt > 0) Then
        rstTmp.MoveLast
        cpt = rstTmp.RecordCount
        M_NbEltAffecteFamille = M_NbEltAffecteFamille + cpt
        ReDim Preserve M_TabAffecteFamille(M_NbEltAffecteFamille)
        rstTmp.MoveFirst
        For i = 1 To cpt
            'id
            VntTempo = rstTmp(COL_ID_VARLOG)
            If IsNull(VntTempo) Then
                usID = 0
            Else
                usID = CLng(VntTempo)
            End If
            M_TabAffecteFamille(Ind).lID = usID
            M_TabAffecteFamille(Ind).usType = DEVIO_DATA_LOGICAL
            Ind = Ind + 1
            rstTmp.MoveNext
            DoEvents
        Next i
    End If
    
    'recupere dans la table var alarm
    Texte = "SELECT * FROM " & TABLE_VARALARM
    Set rstTmp = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = rstTmp.RecordCount
    If (cpt > 0) Then
        rstTmp.MoveLast
        cpt = rstTmp.RecordCount
        M_NbEltAffecteFamille = M_NbEltAffecteFamille + cpt
        ReDim Preserve M_TabAffecteFamille(M_NbEltAffecteFamille)
        rstTmp.MoveFirst
        For i = 1 To cpt
            'id
            VntTempo = rstTmp(COL_ID_VARALARM)
            If IsNull(VntTempo) Then
                usID = 0
            Else
                usID = CLng(VntTempo)
            End If
            M_TabAffecteFamille(Ind).lID = usID
            M_TabAffecteFamille(Ind).usType = DEVIO_DATA_ALARM
            Ind = Ind + 1
            rstTmp.MoveNext
            DoEvents
        Next i
    End If
    
    'recupere dans la table var compteur
    Texte = "SELECT * FROM " & TABLE_VARCOMPTEUR
    Set rstTmp = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = rstTmp.RecordCount
    If (cpt > 0) Then
        rstTmp.MoveLast
        cpt = rstTmp.RecordCount
        M_NbEltAffecteFamille = M_NbEltAffecteFamille + cpt
        ReDim Preserve M_TabAffecteFamille(M_NbEltAffecteFamille)
        rstTmp.MoveFirst
        For i = 1 To cpt
            'id
            VntTempo = rstTmp(COL_ID_VARCOMPTEUR)
            If IsNull(VntTempo) Then
                usID = 0
            Else
                usID = CLng(VntTempo)
            End If
            M_TabAffecteFamille(Ind).lID = usID
            M_TabAffecteFamille(Ind).usType = DEVIO_DATA_COUNTER
            Ind = Ind + 1
            rstTmp.MoveNext
            DoEvents
        Next i
    End If
    'recupere dans la table var chrono
    Texte = "SELECT * FROM " & TABLE_VARCHRONO
    Set rstTmp = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = rstTmp.RecordCount
    If (cpt > 0) Then
        rstTmp.MoveLast
        cpt = rstTmp.RecordCount
        M_NbEltAffecteFamille = M_NbEltAffecteFamille + cpt
        ReDim Preserve M_TabAffecteFamille(M_NbEltAffecteFamille)
        rstTmp.MoveFirst
        For i = 1 To cpt
            'id
            VntTempo = rstTmp(COL_ID_VARCHRONO)
            If IsNull(VntTempo) Then
                usID = 0
            Else
                usID = CLng(VntTempo)
            End If
            M_TabAffecteFamille(Ind).lID = usID
            M_TabAffecteFamille(Ind).usType = DEVIO_DATA_CHRONOMETER
            Ind = Ind + 1
            rstTmp.MoveNext
            DoEvents
        Next i
    End If
    'recupere dans la table taches
    Texte = "SELECT * FROM " & TABLE_TACHES
    Set rstTmp = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = rstTmp.RecordCount
    If (cpt > 0) Then
        rstTmp.MoveLast
        cpt = rstTmp.RecordCount
        M_NbEltAffecteFamille = M_NbEltAffecteFamille + cpt
        ReDim Preserve M_TabAffecteFamille(M_NbEltAffecteFamille)
        rstTmp.MoveFirst
        For i = 1 To cpt
            'id
            VntTempo = rstTmp(COL_ID_TACHES)
            If IsNull(VntTempo) Then
                usID = 0
            Else
                usID = CLng(VntTempo)
            End If
            M_TabAffecteFamille(Ind).lID = usID
            M_TabAffecteFamille(Ind).usType = DEVIO_TASK
            Ind = Ind + 1
            rstTmp.MoveNext
            DoEvents
        Next i
    End If
    'recupere dans la table UF
    Texte = "SELECT * FROM " & TABLE_UF
    Set rstTmp = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = rstTmp.RecordCount
    If (cpt > 0) Then
        rstTmp.MoveLast
        cpt = rstTmp.RecordCount
        M_NbEltAffecteFamille = M_NbEltAffecteFamille + cpt
        ReDim Preserve M_TabAffecteFamille(M_NbEltAffecteFamille)
        rstTmp.MoveFirst
        For i = 1 To cpt
            'id
            VntTempo = rstTmp(COL_ID_UF)
            If IsNull(VntTempo) Then
                usID = 0
            Else
                usID = CLng(VntTempo)
            End If
            M_TabAffecteFamille(Ind).lID = usID
            M_TabAffecteFamille(Ind).usType = DEVIO_GROUP
            Ind = Ind + 1
            rstTmp.MoveNext
            DoEvents
        Next i
    End If
    'recupere dans la table script
    Texte = "SELECT * FROM " & TABLE_SCRIPT
    Set rstTmp = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = rstTmp.RecordCount
    If (cpt > 0) Then
        rstTmp.MoveLast
        cpt = rstTmp.RecordCount
        M_NbEltAffecteFamille = M_NbEltAffecteFamille + cpt
        ReDim Preserve M_TabAffecteFamille(M_NbEltAffecteFamille)
        rstTmp.MoveFirst
        For i = 1 To cpt
            'id
            VntTempo = rstTmp(COL_ID_SCRIPT)
            If IsNull(VntTempo) Then
                usID = 0
            Else
                usID = CLng(VntTempo)
            End If
            M_TabAffecteFamille(Ind).lID = usID
            M_TabAffecteFamille(Ind).usType = DEVIO_SCRIPT
            Ind = Ind + 1
            rstTmp.MoveNext
            DoEvents
        Next i
    End If
    'recupere dans la table context
    Texte = "SELECT * FROM " & TABLE_CONTEXTE
    Set rstTmp = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = rstTmp.RecordCount
    If (cpt > 0) Then
        rstTmp.MoveLast
        cpt = rstTmp.RecordCount
        M_NbEltAffecteFamille = M_NbEltAffecteFamille + cpt
        ReDim Preserve M_TabAffecteFamille(M_NbEltAffecteFamille)
        rstTmp.MoveFirst
        For i = 1 To cpt
            'id
            VntTempo = rstTmp(COL_ID_CONTEXTE)
            If IsNull(VntTempo) Then
                usID = 0
            Else
                usID = CLng(VntTempo)
            End If
            M_TabAffecteFamille(Ind).lID = usID
            M_TabAffecteFamille(Ind).usType = DEVIO_CONTEXT
            Ind = Ind + 1
            rstTmp.MoveNext
            DoEvents
        Next i
    End If
    'recupere dans la table interpolation
    Texte = "SELECT * FROM " & TABLE_INTERPOLATION
    Set rstTmp = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = rstTmp.RecordCount
    If (cpt > 0) Then
        rstTmp.MoveLast
        cpt = rstTmp.RecordCount
        M_NbEltAffecteFamille = M_NbEltAffecteFamille + cpt
        ReDim Preserve M_TabAffecteFamille(M_NbEltAffecteFamille)
        rstTmp.MoveFirst
        For i = 1 To cpt
            'id
            VntTempo = rstTmp(COL_ID_INTERPOLATION)
            If IsNull(VntTempo) Then
                usID = 0
            Else
                usID = CLng(VntTempo)
            End If
            M_TabAffecteFamille(Ind).lID = usID
            M_TabAffecteFamille(Ind).usType = DEVIO_INTERPOLATION
            Ind = Ind + 1
            rstTmp.MoveNext
            DoEvents
        Next i
    End If
    'recupere dans la table abaque
    Texte = "SELECT * FROM " & TABLE_ABAQUE
    Set rstTmp = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = rstTmp.RecordCount
    If (cpt > 0) Then
        rstTmp.MoveLast
        cpt = rstTmp.RecordCount
        M_NbEltAffecteFamille = M_NbEltAffecteFamille + cpt
        ReDim Preserve M_TabAffecteFamille(M_NbEltAffecteFamille)
        rstTmp.MoveFirst
        For i = 1 To cpt
            'id
            VntTempo = rstTmp(COL_ID_ABAQUE)
            If IsNull(VntTempo) Then
                usID = 0
            Else
                usID = CLng(VntTempo)
            End If
            M_TabAffecteFamille(Ind).lID = usID
            M_TabAffecteFamille(Ind).usType = DEVIO_ABAQUE
            Ind = Ind + 1
            rstTmp.MoveNext
            DoEvents
        Next i
    End If
End Sub

Sub MajFamilleBD()
Dim usEvt As Integer
Dim i As Long
Dim Texte As String
Dim cpt As Integer

    For i = 0 To M_NbEltAffecteFamille - 1
        'suivant le type
        Select Case M_TabAffecteFamille(i).usType
            Case DEVIO_BOARD
            'maj de la table
            Texte = "SELECT * FROM " & TABLE_CARTES & " WHERE " _
                    & COL_ID_CARTES & "= " & M_TabAffecteFamille(i).lID
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            If cpt > 0 Then
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                G_TabProjets(G_IndProjetSelect).RstProjet.Edit
                If (OptionTypeDevio.Value = True) Then
                    usEvt = M_TabAffecteFamille(i).usType
                Else
                    usEvt = CInt(ComboFamille.Text)
                End If
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_CARTES) = usEvt
                G_TabProjets(G_IndProjetSelect).RstProjet.Update
            End If
            Case DEVIO_CHANNEL_INTERFACE
            'maj de la table
            Texte = "SELECT * FROM " & TABLE_INTERFCANAL & " WHERE " _
                    & COL_ID_INTERFCANAL & "= " & M_TabAffecteFamille(i).lID
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            If cpt > 0 Then
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                G_TabProjets(G_IndProjetSelect).RstProjet.Edit
                If (OptionTypeDevio.Value = True) Then
                    usEvt = M_TabAffecteFamille(i).usType
                Else
                    usEvt = CInt(ComboFamille.Text)
                End If
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_INTERFCANAL) = usEvt
                G_TabProjets(G_IndProjetSelect).RstProjet.Update
            End If
            Case DEVIO_CHANNEL
            'maj de la table
            Texte = "SELECT * FROM " & TABLE_CANAL & " WHERE " _
                    & COL_ID_CANAL & "= " & M_TabAffecteFamille(i).lID
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            If cpt > 0 Then
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                G_TabProjets(G_IndProjetSelect).RstProjet.Edit
                If (OptionTypeDevio.Value = True) Then
                    usEvt = M_TabAffecteFamille(i).usType
                Else
                    usEvt = CInt(ComboFamille.Text)
                End If
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_CANAL) = usEvt
                G_TabProjets(G_IndProjetSelect).RstProjet.Update
            End If
            Case DEVIO_EQUIPMENT_INTERFACE
            'maj de la table
            Texte = "SELECT * FROM " & TABLE_INTERFEQ & " WHERE " _
                    & COL_ID_INTERFEQ & "= " & M_TabAffecteFamille(i).lID
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            If cpt > 0 Then
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                G_TabProjets(G_IndProjetSelect).RstProjet.Edit
                If (OptionTypeDevio.Value = True) Then
                    usEvt = M_TabAffecteFamille(i).usType
                Else
                    usEvt = CInt(ComboFamille.Text)
                End If
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_INTERFEQ) = usEvt
                G_TabProjets(G_IndProjetSelect).RstProjet.Update
            End If
            Case DEVIO_EQUIPMENT
            'maj de la table
            Texte = "SELECT * FROM " & TABLE_EQ & " WHERE " _
                    & COL_ID_EQ & "= " & M_TabAffecteFamille(i).lID
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            If cpt > 0 Then
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                G_TabProjets(G_IndProjetSelect).RstProjet.Edit
                If (OptionTypeDevio.Value = True) Then
                    usEvt = M_TabAffecteFamille(i).usType
                Else
                    usEvt = CInt(ComboFamille.Text)
                End If
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_EQ) = usEvt
                G_TabProjets(G_IndProjetSelect).RstProjet.Update
            End If
            Case DEVIO_BLOC
            'maj de la table
            Texte = "SELECT * FROM " & TABLE_BLOCS & " WHERE " _
                    & COL_ID_BLOCS & "= " & M_TabAffecteFamille(i).lID
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            If cpt > 0 Then
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                G_TabProjets(G_IndProjetSelect).RstProjet.Edit
                If (OptionTypeDevio.Value = True) Then
                    usEvt = M_TabAffecteFamille(i).usType
                Else
                    usEvt = CInt(ComboFamille.Text)
                End If
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_BLOCS) = usEvt
                G_TabProjets(G_IndProjetSelect).RstProjet.Update
            End If
            Case DEVIO_DATA_DAY_TIME
            'maj de la table
            Texte = "SELECT * FROM " & TABLE_DATATION & " WHERE " _
                    & COL_ID_DATATION & "= " & M_TabAffecteFamille(i).lID
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            If cpt > 0 Then
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                G_TabProjets(G_IndProjetSelect).RstProjet.Edit
                If (OptionTypeDevio.Value = True) Then
                    usEvt = M_TabAffecteFamille(i).usType
                Else
                    usEvt = CInt(ComboFamille.Text)
                End If
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_DATATION) = usEvt
                G_TabProjets(G_IndProjetSelect).RstProjet.Update
            End If
            Case DEVIO_DATA_HISTORICAL
            'maj de la table
            Texte = "SELECT * FROM " & TABLE_HISTO & " WHERE " _
                    & COL_ID_HISTO & "= " & M_TabAffecteFamille(i).lID
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            If cpt > 0 Then
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                G_TabProjets(G_IndProjetSelect).RstProjet.Edit
                If (OptionTypeDevio.Value = True) Then
                    usEvt = M_TabAffecteFamille(i).usType
                Else
                    usEvt = CInt(ComboFamille.Text)
                End If
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_HISTO) = usEvt
                G_TabProjets(G_IndProjetSelect).RstProjet.Update
            End If
            Case DEVIO_DATA_FILE
            'maj de la table
            Texte = "SELECT * FROM " & TABLE_FICHIERS & " WHERE " _
                    & COL_ID_FICHIERS & "= " & M_TabAffecteFamille(i).lID
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            If cpt > 0 Then
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                G_TabProjets(G_IndProjetSelect).RstProjet.Edit
                If (OptionTypeDevio.Value = True) Then
                    usEvt = M_TabAffecteFamille(i).usType
                Else
                    usEvt = CInt(ComboFamille.Text)
                End If
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_FICHIERS) = usEvt
                G_TabProjets(G_IndProjetSelect).RstProjet.Update
            End If
            Case DEVIO_DATA_PHYSICAL
            'maj de la table
            Texte = "SELECT * FROM " & TABLE_VARPHYSI & " WHERE " _
                    & COL_ID_VARPHYSI & "= " & M_TabAffecteFamille(i).lID
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            If cpt > 0 Then
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                G_TabProjets(G_IndProjetSelect).RstProjet.Edit
                If (OptionTypeDevio.Value = True) Then
                    usEvt = M_TabAffecteFamille(i).usType
                Else
                    usEvt = CInt(ComboFamille.Text)
                End If
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_VARPHYSI) = usEvt
                G_TabProjets(G_IndProjetSelect).RstProjet.Update
            End If
            Case DEVIO_DATA_LOGICAL
            'maj de la table
            Texte = "SELECT * FROM " & TABLE_VARLOG & " WHERE " _
                    & COL_ID_VARLOG & "= " & M_TabAffecteFamille(i).lID
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            If cpt > 0 Then
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                G_TabProjets(G_IndProjetSelect).RstProjet.Edit
                If (OptionTypeDevio.Value = True) Then
                    usEvt = M_TabAffecteFamille(i).usType
                Else
                    usEvt = CInt(ComboFamille.Text)
                End If
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_VARLOG) = usEvt
                G_TabProjets(G_IndProjetSelect).RstProjet.Update
            End If
            
            Case DEVIO_DATA_ALARM
            'maj de la table
            Texte = "SELECT * FROM " & TABLE_VARALARM & " WHERE " _
                    & COL_ID_VARALARM & "= " & M_TabAffecteFamille(i).lID
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            If cpt > 0 Then
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                G_TabProjets(G_IndProjetSelect).RstProjet.Edit
                If (OptionTypeDevio.Value = True) Then
                    usEvt = M_TabAffecteFamille(i).usType
                Else
                    usEvt = CInt(ComboFamille.Text)
                End If
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_VARALARM) = usEvt
                G_TabProjets(G_IndProjetSelect).RstProjet.Update
            End If
            
            Case DEVIO_DATA_COUNTER
            'maj de la table
            Texte = "SELECT * FROM " & TABLE_VARCOMPTEUR & " WHERE " _
                    & COL_ID_VARCOMPTEUR & "= " & M_TabAffecteFamille(i).lID
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            If cpt > 0 Then
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                G_TabProjets(G_IndProjetSelect).RstProjet.Edit
                If (OptionTypeDevio.Value = True) Then
                    usEvt = M_TabAffecteFamille(i).usType
                Else
                    usEvt = CInt(ComboFamille.Text)
                End If
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_VARCOMPTEUR) = usEvt
                G_TabProjets(G_IndProjetSelect).RstProjet.Update
            End If
            Case DEVIO_DATA_CHRONOMETER
            'maj de la table
            Texte = "SELECT * FROM " & TABLE_VARCHRONO & " WHERE " _
                    & COL_ID_VARCHRONO & "= " & M_TabAffecteFamille(i).lID
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            If cpt > 0 Then
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                G_TabProjets(G_IndProjetSelect).RstProjet.Edit
                If (OptionTypeDevio.Value = True) Then
                    usEvt = M_TabAffecteFamille(i).usType
                Else
                    usEvt = CInt(ComboFamille.Text)
                End If
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_VARCHRONO) = usEvt
                G_TabProjets(G_IndProjetSelect).RstProjet.Update
            End If
            Case DEVIO_TASK
            'maj de la table
            Texte = "SELECT * FROM " & TABLE_TACHES & " WHERE " _
                    & COL_ID_TACHES & "= " & M_TabAffecteFamille(i).lID
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            If cpt > 0 Then
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                G_TabProjets(G_IndProjetSelect).RstProjet.Edit
                If (OptionTypeDevio.Value = True) Then
                    usEvt = M_TabAffecteFamille(i).usType
                Else
                    usEvt = CInt(ComboFamille.Text)
                End If
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_TACHES) = usEvt
                G_TabProjets(G_IndProjetSelect).RstProjet.Update
            End If
            Case DEVIO_GROUP
            'maj de la table
            Texte = "SELECT * FROM " & TABLE_UF & " WHERE " _
                    & COL_ID_UF & "= " & M_TabAffecteFamille(i).lID
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            If cpt > 0 Then
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                G_TabProjets(G_IndProjetSelect).RstProjet.Edit
                If (OptionTypeDevio.Value = True) Then
                    usEvt = M_TabAffecteFamille(i).usType
                Else
                    usEvt = CInt(ComboFamille.Text)
                End If
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_UF) = usEvt
                G_TabProjets(G_IndProjetSelect).RstProjet.Update
            End If
            Case DEVIO_SCRIPT
            'maj de la table
            Texte = "SELECT * FROM " & TABLE_SCRIPT & " WHERE " _
                    & COL_ID_SCRIPT & "= " & M_TabAffecteFamille(i).lID
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            If cpt > 0 Then
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                G_TabProjets(G_IndProjetSelect).RstProjet.Edit
                If (OptionTypeDevio.Value = True) Then
                    usEvt = M_TabAffecteFamille(i).usType
                Else
                    usEvt = CInt(ComboFamille.Text)
                End If
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_SCRIPT) = usEvt
                G_TabProjets(G_IndProjetSelect).RstProjet.Update
            End If
            Case DEVIO_CONTEXT
            'maj de la table
            Texte = "SELECT * FROM " & TABLE_CONTEXTE & " WHERE " _
                    & COL_ID_CONTEXTE & "= " & M_TabAffecteFamille(i).lID
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            If cpt > 0 Then
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                G_TabProjets(G_IndProjetSelect).RstProjet.Edit
                If (OptionTypeDevio.Value = True) Then
                    usEvt = M_TabAffecteFamille(i).usType
                Else
                    usEvt = CInt(ComboFamille.Text)
                End If
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_CONTEXTE) = usEvt
                G_TabProjets(G_IndProjetSelect).RstProjet.Update
            End If
            Case DEVIO_INTERPOLATION
            'maj de la table
            Texte = "SELECT * FROM " & TABLE_INTERPOLATION & " WHERE " _
                    & COL_ID_INTERPOLATION & "= " & M_TabAffecteFamille(i).lID
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            If cpt > 0 Then
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                G_TabProjets(G_IndProjetSelect).RstProjet.Edit
                If (OptionTypeDevio.Value = True) Then
                    usEvt = M_TabAffecteFamille(i).usType
                Else
                    usEvt = CInt(ComboFamille.Text)
                End If
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_INTERPOLATION) = usEvt
                G_TabProjets(G_IndProjetSelect).RstProjet.Update
            End If
            Case DEVIO_ABAQUE
            'maj de la table
            Texte = "SELECT * FROM " & TABLE_ABAQUE & " WHERE " _
                    & COL_ID_ABAQUE & "= " & M_TabAffecteFamille(i).lID
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            If cpt > 0 Then
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                G_TabProjets(G_IndProjetSelect).RstProjet.Edit
                If (OptionTypeDevio.Value = True) Then
                    usEvt = M_TabAffecteFamille(i).usType
                Else
                    usEvt = CInt(ComboFamille.Text)
                End If
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_ABAQUE) = usEvt
                G_TabProjets(G_IndProjetSelect).RstProjet.Update
            End If
            Case Else
            'maj de la table
            Texte = "SELECT * FROM " & TABLE_DONNEES & " WHERE " _
                    & COL_ID_DONNEES & "= " & M_TabAffecteFamille(i).lID
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            If cpt > 0 Then
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                G_TabProjets(G_IndProjetSelect).RstProjet.Edit
                If (OptionTypeDevio.Value = True) Then
                    usEvt = M_TabAffecteFamille(i).usType
                Else
                    usEvt = CInt(ComboFamille.Text)
                End If
                G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_DONNEES) = usEvt
                G_TabProjets(G_IndProjetSelect).RstProjet.Update
            End If
                
        End Select
    Next i
End Sub
