VERSION 5.00
Object = "{F9043C88-F6F2-101A-A3C9-08002B2F49FB}#1.2#0"; "COMDLG32.OCX"
Begin VB.Form FrmExportModele 
   BorderStyle     =   3  'Fixed Dialog
   Caption         =   "Exporter modèle"
   ClientHeight    =   2535
   ClientLeft      =   45
   ClientTop       =   330
   ClientWidth     =   8535
   Icon            =   "FrmExportModele.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   2535
   ScaleWidth      =   8535
   ShowInTaskbar   =   0   'False
   StartUpPosition =   1  'CenterOwner
   Tag             =   "5209"
   WhatsThisHelp   =   -1  'True
   Begin MSComDlg.CommonDialog cdFile 
      Left            =   7800
      Top             =   720
      _ExtentX        =   847
      _ExtentY        =   847
      _Version        =   393216
   End
   Begin VB.CheckBox CheckIEImposee 
      Caption         =   ".Interface d'échange imposée"
      Height          =   300
      Left            =   5160
      TabIndex        =   14
      Tag             =   "5577"
      Top             =   1320
      Width           =   3135
   End
   Begin VB.TextBox TextModel 
      Height          =   285
      Left            =   1680
      Locked          =   -1  'True
      TabIndex        =   13
      TabStop         =   0   'False
      Text            =   "TextModel"
      Top             =   360
      Width           =   5895
   End
   Begin VB.TextBox ChDescription 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   1680
      TabIndex        =   4
      Top             =   840
      Width           =   5895
   End
   Begin VB.TextBox chRepModele 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   1680
      TabIndex        =   2
      TabStop         =   0   'False
      Top             =   3240
      Visible         =   0   'False
      Width           =   4815
   End
   Begin VB.CommandButton BTCheminSource 
      Caption         =   "..."
      Height          =   255
      Left            =   7800
      TabIndex        =   3
      Top             =   360
      Width           =   495
   End
   Begin VB.TextBox ChMnemo 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   1680
      TabIndex        =   0
      TabStop         =   0   'False
      Top             =   2760
      Visible         =   0   'False
      Width           =   2655
   End
   Begin VB.ComboBox ComboEq 
      BackColor       =   &H00FFFFFF&
      Height          =   315
      Left            =   1680
      Style           =   2  'Dropdown List
      TabIndex        =   1
      Top             =   1320
      Width           =   2655
   End
   Begin VB.CommandButton BtValider 
      Caption         =   "exporter"
      Height          =   375
      Left            =   5160
      TabIndex        =   5
      Tag             =   "5209"
      Top             =   2040
      Width           =   1455
   End
   Begin VB.CommandButton BtAnnuler 
      Caption         =   "annuler"
      Height          =   375
      Left            =   6840
      TabIndex        =   6
      Tag             =   "5018"
      Top             =   2040
      Width           =   1455
   End
   Begin VB.Label Label1 
      Caption         =   "Nom du modèle.:."
      Height          =   255
      Left            =   240
      TabIndex        =   12
      Tag             =   "5689"
      Top             =   360
      Width           =   1335
   End
   Begin VB.Label LabPatience 
      Caption         =   ".Veuillez patienter, l'importation du modèle est en cours ..."
      Height          =   255
      Left            =   240
      TabIndex        =   11
      Tag             =   "5226"
      Top             =   1920
      Width           =   4695
   End
   Begin VB.Label LabDescription 
      Caption         =   "Deccription.:."
      Height          =   255
      Left            =   240
      TabIndex        =   10
      Tag             =   "5007"
      Top             =   840
      Width           =   1335
   End
   Begin VB.Label Label2 
      Caption         =   "repertoire modele.:."
      Height          =   255
      Left            =   240
      TabIndex        =   9
      Tag             =   "5462"
      Top             =   3240
      Visible         =   0   'False
      Width           =   1440
   End
   Begin VB.Label ListeEq 
      Caption         =   "Equipement.:."
      Height          =   255
      Left            =   240
      TabIndex        =   8
      Tag             =   "5072"
      Top             =   1320
      Width           =   1335
   End
   Begin VB.Label LabMnemo 
      Caption         =   "Label1"
      Height          =   255
      Left            =   240
      TabIndex        =   7
      Tag             =   "5006"
      Top             =   2760
      Visible         =   0   'False
      Width           =   1335
   End
End
Attribute VB_Name = "FrmExportModele"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Private Sub BtAnnuler_Click()
    Unload Me
End Sub

Private Sub BTCheminSource_Click()
Dim iIndex As Integer
    
    Me.cdFile.Flags = cdlOFNCreatePrompt & cdlOFNOverwritePrompt
    Me.cdFile.DialogTitle = DllLoadResString(5689)
    If Me.TextModel.Text <> "" Then
        Me.cdFile.InitDir = Me.TextModel.Text
    Else
        If Me.cdFile.InitDir = "" Then
            For iIndex = Len(App.Path) To 1 Step -1
                If Mid(App.Path, iIndex, 1) = CH_BACKSLASH Then
                    Me.cdFile.InitDir = Mid(App.Path, 1, iIndex) & CH_DEFREPMODEL
                    Exit For
                End If
            Next iIndex
        End If
    End If
    Me.cdFile.FileName = ""
    Me.cdFile.Filter = CH_OPEN & CH_ETOILE & EXT_MOD & CH_CLOSE & CH_PIPE & CH_ETOILE & EXT_MOD
    Me.cdFile.DefaultExt = Mid(EXT_MOD, 2)
    Me.cdFile.ShowSave

    If Me.cdFile.FileName <> "" Then
        Me.TextModel.Text = Me.cdFile.FileName
        Me.ChMnemo.Text = Mid(Me.cdFile.FileTitle, 1, Len(Me.cdFile.FileTitle) - Len(EXT_MOD))
        Me.chRepModele.Text = Mid(Me.cdFile.FileName, 1, Len(Me.cdFile.FileName) - Len(Me.cdFile.FileTitle) - 1)
    End If
    
    'FrmDir.Show vbModal
    'chRepModele.Text = G_szDir
    
End Sub

Private Sub BtValider_Click()
Dim chTmp As String
Dim lng As Integer
Dim Texte As String
Dim IDTypes As Long
Dim IDInterf As Long
Dim IDCanal As Long
Dim bCharge As Boolean

    'verifier si le champ mnemo est renseigné
    If (ChMnemo.Text <> CHAINE_VIDE) Then
        'verifier si le champ mnemo ne comporte pas de carac interdit
        chTmp = ChMnemo.Text
        lng = Len(chTmp)
        If (VerifCaracMnemo(chTmp, lng)) Then
            'verifier qu'un eq est select.
            If (ComboEq.Text <> CHAINE_VIDE) Then
                'verifier qu'un chemin est renseigné
                If (chRepModele.Text <> CHAINE_VIDE) Then
                    LabPatience.Visible = True
                    DoEvents
                    If (CreationModele(ChMnemo.Text, ComboEq.Text, chRepModele.Text, ChDescription.Text)) Then
                        LabPatience.Visible = False
                        'message pour signaler que l'importation est OK
                        msg = DllLoadResString(CLng(5218))
                        titre = DllLoadResString(CLng(5209))
                        style = vbOKOnly
                        reponse = MsgBox(msg, style, titre)
                        
                    Else
                        'message d'erreur rep modele errone.
                        LabPatience.Visible = False
                        msg = DllLoadResString(CLng(5214))
                        titre = DllLoadResString(CLng(5001))
                        style = vbOKOnly + vbCritical
                        reponse = MsgBox(msg, style, titre)
                        chRepModele.SetFocus
                    End If
                Else
                    'message d'erreur rep modele non renseigne.
                    msg = DllLoadResString(CLng(5212))
                    titre = DllLoadResString(CLng(5001))
                    style = vbOKOnly + vbCritical
                    reponse = MsgBox(msg, style, titre)
                    chRepModele.SetFocus
                End If
            
            Else
                'message d'erreur eq non select.
                msg = DllLoadResString(CLng(5213))
                titre = DllLoadResString(CLng(5001))
                style = vbOKOnly + vbCritical
                reponse = MsgBox(msg, style, titre)
                ComboEq.SetFocus
            End If
        Else
            'message d'erreur caract autorisés
            msg = DllLoadResString(CLng(5033))
            titre = DllLoadResString(CLng(5001))
            style = vbOKOnly + vbCritical
            reponse = MsgBox(msg, style, titre)
            ChMnemo.SetFocus
        End If
    Else
        'message d'erreur champ doit etre renseigné
        msg = DllLoadResString(CLng(5032))
        titre = DllLoadResString(CLng(5001))
        style = vbOKOnly + vbCritical
        reponse = MsgBox(msg, style, titre)
        Me.TextModel.SetFocus
    End If

End Sub

Private Sub Form_KeyDown(KeyCode As Integer, Shift As Integer)
    Dim objHelp As CHelp
    If (KeyCode = vbKeyF1) Then
        'Créer un objet de la classe CHelp
        Set objHelp = New CHelp
        
        'Appel de la méthode show avec tous ses arguments
        '@@ BG attention mettre la propriete WhatsThisHelp de la fenetre a TRUE
        Call objHelp.Show(App.HelpFile, "W1", 83)
        
        'Destruction de l'objet
        Set objHelp = Nothing
    End If
    'si c'est la touche ECHAP on ferme la fenetre
    If (KeyCode = vbKeyEscape) Then
        Unload Me
    End If
End Sub

Private Sub Form_Load()
Dim iIncrement As Integer

    Me.TextModel.Text = ""
    
    'tabulations
    iIncrement = 0
    Me.TextModel.TabIndex = IncrementInteger(iIncrement)
    Me.BTCheminSource.TabIndex = IncrementInteger(iIncrement)
    Me.ChDescription.TabIndex = IncrementInteger(iIncrement)
    Me.ComboEq.TabIndex = IncrementInteger(iIncrement)
    Me.CheckIEImposee.TabIndex = IncrementInteger(iIncrement)
    Me.BtValider.TabIndex = IncrementInteger(iIncrement)
    Me.BtAnnuler.TabIndex = IncrementInteger(iIncrement)
    
    Me.ChMnemo.MaxLength = MAX_CAR_MNEMO
    Me.ChDescription.MaxLength = MAX_CAR_DESCRIPTION
    Me.chRepModele.MaxLength = MAX_CAR_DESCRIPTION
    
    LabPatience.Visible = False
    
    '@@ BG 08/08/2005
    CheckIEImposee.Value = 1
    
    DllLoadResStrings Me
    'charger la liste des eq existants
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_EQ)
    CptEq = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (CptEq > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        CptEq = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        For i = 0 To CptEq - 1
            'Mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_EQ)
            If IsNull(VntTempo) Then
            Else
                ComboEq.AddItem CStr(VntTempo)
            End If
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
    End If
    'si version exploitation modif impossible
    If (G_usFctDevioStudio = FCT_EXPLOITATION) Then
        Me.BtValider.Enabled = False
    End If
    
End Sub

'@@ BG 08/08/2005
Function CreationModele(ByVal ChNom As String, ByVal ChNomEq As String, ByVal ChRepMod As String, ByVal chDesc As String)
Dim bRetour As Boolean
Dim FicMod As String
Dim FicDBMod As String
bRetour = True
Dim dbsTemp As Database
Dim rstTmp As Recordset
Dim szNomExeIE As String
Dim IDEq As Long
Dim szReq As String
Dim rs As Recordset
Dim lCount As Long
Dim lIndex As Long

    FicDBMod = ChRepMod + CH_BACKSLASH + ChNom + EXT_MDB
    FicMod = ChRepMod + CH_BACKSLASH + ChNom + EXT_MOD

    'copie la bd auquel appartient l'eq dans le rep modele
    'Call CopyAFile(G_TabProjets(G_IndProjetSelect).CheminComplet + EXT_MDB, FicDBMod)
    Call CopyAFile(G_TabProjets(G_IndProjetSelect).CheminComplet & BD & CH_BACKSLASH & G_TabProjets(G_IndProjetSelect).NomProjet + EXT_MDB, FicDBMod)
   
    'ouverture de la table modele
    Set dbsTemp = OpenDatabase(FicDBMod)
    
    'recupere l'id de l'eq select
    szReq = "SELECT " & COL_ID_EQ & " FROM " & TABLE_EQ & _
            " WHERE " & COL_MNEMO_EQ & " ='" & ChNomEq & "'"
    Set rstTmp = dbsTemp.OpenRecordset(szReq)
    CptEq = rstTmp.RecordCount
    IDEq = 0
    If (CptEq > 0) Then
        rstTmp.MoveLast
        'ID
        VntTempo = rstTmp(COL_ID_EQ)
        If IsNull(VntTempo) Then
            IDEq = 0
        Else
            IDEq = CLng(VntTempo)
        End If
    End If

    Call DbDeleteTable(dbsTemp, TABLE_CARTES)
    Call DbDeleteTable(dbsTemp, TABLE_CANAL)
    Call DbDeleteTable(dbsTemp, TABLE_INTERFCANAL)
    Call DbDeleteTable(dbsTemp, TABLE_PARAMCANAL)
    Call DbDeleteTable(dbsTemp, TABLE_INTERFEQ)
    Call DbDeleteTable(dbsTemp, TABLE_INTERV)
    Call DbDeleteTable(dbsTemp, TABLE_DICO)

    'suppression des tables inutiles
    Call DbDeleteTable(dbsTemp, TDB_IHM_COMMON)
    Call DbDeleteTable(dbsTemp, TDB_IHM_ADVANCE)
    Call DbDeleteTable(dbsTemp, TDB_IHM_EQUIPMENT)
    Call DbDeleteTable(dbsTemp, TDB_IHM_BLOC)
    Call DbDeleteTable(dbsTemp, TDB_IHM_DATA)
    Call DbDeleteTable(dbsTemp, TDB_IHM_HISTORY)
    Call DbDeleteTable(dbsTemp, TDB_IHM_DATA_HISTORY)
    Call DbDeleteTable(dbsTemp, TDB_IHM_FILE)
    Call DbDeleteTable(dbsTemp, TDB_IHM_DATE)
    Call DbDeleteTable(dbsTemp, TDB_IHM_CHANNEL)
    Call DbDeleteTable(dbsTemp, TDB_IHM_PC)
    Call DbDeleteTable(dbsTemp, TABLE_INHIBE)
    Call DbDeleteTable(dbsTemp, TABLE_ACQUISITION)
    Call DbDeleteTable(dbsTemp, TABLE_ROUTDONNEES)
    Call DbDeleteTable(dbsTemp, TABLE_ROUTFICHIERS)
    Call DbDeleteTable(dbsTemp, TABLE_ROUTVARLOG)
    Call DbDeleteTable(dbsTemp, TABLE_ROUTVARALARM)
    Call DbDeleteTable(dbsTemp, TABLE_ROUTVARPHY)
    Call DbDeleteTable(dbsTemp, TABLE_TACHES)
    Call DbDeleteTable(dbsTemp, TABLE_TRIGGER)
    Call DbDeleteTable(dbsTemp, TABLE_SCRIPT)
    Call DbDeleteTable(dbsTemp, TABLE_SNMP)
    Call DbDeleteTable(dbsTemp, TABLE_ABAQUE)
    Call DbDeleteTable(dbsTemp, TABLE_LNKABAQUE)
    Call DbDeleteTable(dbsTemp, TABLE_CONTEXTE)
    Call DbDeleteTable(dbsTemp, TABLE_LNKCONTEXTE)
    
    Set rs = dbsTemp.OpenRecordset(TABLE_LISTESCENARIO)
    lCount = rsCount(rs)
    If lCount > 0 Then
        For lIndex = 1 To lCount
            Call DbDeleteTable(dbsTemp, rs(COL_MNEMO_LISTESCENARIO))
            rs.MoveNext
        Next lIndex
    End If
    rs.Close
    
    Call DbDeleteTable(dbsTemp, TABLE_LISTESCENARIO)
    
    Call DbDeleteTable(dbsTemp, TABLE_INTERPOLATION)
    Call DbDeleteTable(dbsTemp, TABLE_EVTFAMILLE)
    Call DbDeleteTable(dbsTemp, TDB_APPLEXT)
    Call DbDeleteTable(dbsTemp, TDB_EXP_SERVER)
    Call DbDeleteTable(dbsTemp, TDB_EXP_OPTION)
    Call DbDeleteTable(dbsTemp, TDB_TYPELINKIC)
    
    
'@@@ voir pour les docs
    
    'nettoyage tables des variables
    szReq = DELETEFROM & TABLE_VARCHRONO & WHERE & COL_IDEQ_VARCHRONO & " <> " & IDEq
    dbsTemp.Execute (szReq)
    
    szReq = DELETEFROM & TABLE_VARCOMPTEUR & WHERE & COL_IDEQ_VARCOMPTEUR & " <> " & IDEq
    dbsTemp.Execute (szReq)
    
    szReq = DELETEFROM & TABLE_VARLOG & WHERE & COL_IDEQ_VARLOG & " <> " & IDEq
    dbsTemp.Execute (szReq)
    
    szReq = DELETEFROM & TABLE_VARALARM & WHERE & COL_IDEQ_VARALARM & " <> " & IDEq
    dbsTemp.Execute (szReq)
    
    szReq = DELETEFROM & TABLE_VARPHYSI & WHERE & COL_IDEQ_VARPHYSI & " <> " & IDEq
    dbsTemp.Execute (szReq)
    
    'blocs
    szReq = DELETEFROM & TABLE_BLOCS & WHERE & COL_IDEQ_BLOCS & " <> " & IDEq
    dbsTemp.Execute (szReq)
    
    'entites sans liens
    szReq = DELETEFROM & TABLE_DONNEES & WHERE & COL_IDEQ_DONNEES & " <> " & IDEq
    dbsTemp.Execute (szReq)
    
    szReq = DELETEFROM & TABLE_FICHIERS & WHERE & COL_IDEQ_FICHIERS & " <> " & IDEq
    dbsTemp.Execute (szReq)
    
    szReq = DELETEFROM & TABLE_DATATION & WHERE & COL_IDEQ_DATATION & " <> " & IDEq
    dbsTemp.Execute (szReq)
    
    'histo
    szReq = SELECTFROM & TABLE_HISTO & WHERE & COL_IDEQ_HISTO & " <> " & IDEq
    Set rs = dbsTemp.OpenRecordset(szReq)
    lCount = rsCount(rs)
    If lCount > 0 Then
        For lIndex = 1 To lCount
            szReq = DELETEFROM & TABLE_LNKHISTO & WHERE & COL_IDHISTO_LNKHISTO & " = " & rs(COL_ID_HISTO)
            dbsTemp.Execute (szReq)
            rs.MoveNext
        Next lIndex
    End If
    rs.Close
    
    szReq = DELETEFROM & TABLE_HISTO & WHERE & COL_IDEQ_HISTO & " <> " & IDEq
    dbsTemp.Execute (szReq)

    'UF
    szReq = SELECTFROM & TABLE_UF & WHERE & COL_IDEQ_UF & " <> " & IDEq
    Set rs = dbsTemp.OpenRecordset(szReq)
    lCount = rsCount(rs)
    If lCount > 0 Then
        For lIndex = 1 To lCount
            szReq = DELETEFROM & TABLE_LNKUF & WHERE & COL_IDSOURCE_LNKUF & " = " & rs(COL_ID_UF)
            'Ajout CF 07/02/07 execution non faite
            dbsTemp.Execute (szReq)
            rs.MoveNext
        Next lIndex
    End If
    rs.Close
    
    szReq = DELETEFROM & TABLE_UF & WHERE & COL_IDEQ_UF & " <> " & IDEq
    dbsTemp.Execute (szReq)
    
    'eqpt
    szReq = DELETEFROM & TABLE_EQ & WHERE & COL_ID_EQ & " <> " & IDEq
    dbsTemp.Execute (szReq)
    
    ''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''
    'verif la lng des mnemo Max = MAX_CAR_MNEMO - MAX_CAR_PREFIXE = 35
    ''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''
    usMaxLngMnemo = MAX_CAR_MNEMO - MAX_CAR_PREFIXE
    
    bRetour = CheckMnemoLength(dbsTemp, TABLE_EQ, COL_MNEMO_EQ)
    If bRetour = True Then
        bRetour = CheckMnemoLength(dbsTemp, TABLE_BLOCS, COL_MNEMO_BLOCS)
    End If
    If bRetour = True Then
        bRetour = CheckMnemoLength(dbsTemp, TABLE_DONNEES, COL_MNEMO_DONNEES)
    End If
    If bRetour = True Then
        bRetour = CheckMnemoLength(dbsTemp, TABLE_FICHIERS, COL_MNEMO_FICHIERS)
    End If
    If bRetour = True Then
        bRetour = CheckMnemoLength(dbsTemp, TABLE_HISTO, COL_MNEMO_HISTO)
    End If
    If bRetour = True Then
        bRetour = CheckMnemoLength(dbsTemp, TABLE_DATATION, COL_MNEMO_DATATION)
    End If
    If bRetour = True Then
        bRetour = CheckMnemoLength(dbsTemp, TABLE_VARLOG, COL_MNEMO_VARLOG)
    End If
    If bRetour = True Then
        bRetour = CheckMnemoLength(dbsTemp, TABLE_VARALARM, COL_MNEMO_VARALARM)
    End If
    If bRetour = True Then
        bRetour = CheckMnemoLength(dbsTemp, TABLE_VARPHYSI, COL_MNEMO_VARPHYSI)
    End If
    If bRetour = True Then
        bRetour = CheckMnemoLength(dbsTemp, TABLE_VARCOMPTEUR, COL_MNEMO_VARCOMPTEUR)
    End If
    If bRetour = True Then
        bRetour = CheckMnemoLength(dbsTemp, TABLE_VARCHRONO, COL_MNEMO_VARCHRONO)
    End If
    If bRetour = True Then
        bRetour = CheckMnemoLength(dbsTemp, TABLE_UF, COL_MNEMO_UF)
    End If
    
    
    'pour les blocs
    'If (bRetour) Then
    '    szReq = "SELECT * FROM " & TABLE_BLOCS & " WHERE " & COL_IDEQ_BLOCS & " = " & IDEq
    '    Set rstTmp = dbsTemp.OpenRecordset(szReq)
    '    cpt = rstTmp.RecordCount
    '    If (cpt > 0) Then
    '        rstTmp.MoveLast
    '        cpt = rstTmp.RecordCount
    '        rstTmp.MoveFirst
    '        For i = 0 To cpt - 1
    '            VntTempo = rstTmp(COL_MNEMO_BLOCS)
    '            If IsNull(VntTempo) Then
    '                szMnemo = CHAINE_VIDE
    '            Else
    '                szMnemo = CStr(VntTempo)
    '            End If
    '            If (Len(szMnemo) > usMaxLngMnemo) Then
    '                bRetour = False
    '                Exit For
    '            End If
    '            rstTmp.MoveNext
    '        Next i
    '    End If
    '    rstTmp.Close
    'End If
    
    'ouverture du fichier mod
    On Error GoTo ErreurOuvFic
    Open FicMod For Output Shared As #1
    On Error GoTo 0

    'constuire le fichier
    Write #1, chDesc
    
    'si IE imposse
    If (CheckIEImposee.Value = 1) Then
        szNomExeIE = CHAINE_VIDE
        Call RecupNomExeIE(szNomExeIE, IDEq)
        'securite
        If (szNomExeIE <> CHAINE_VIDE) Then
            Write #1, szNomExeIE
        End If
    End If
    Close #1

    
    If (bRetour = False) Then
        dbsTemp.Close
        'detruire les fichier exp
        DeleteAFile (FicDBMod)
        DeleteAFile (FicMod)
        
        'noter l'erreur
        msg = DllLoadResString(CLng(5464)) & szMnemo
        titre = DllLoadResString(CLng(5001))
        style = vbOKOnly + vbCritical
        reponse = MsgBox(msg, style, titre)
    
    Else
        'compacter la base
        dbsTemp.Close
        Call DBEngine.CompactDatabase(FicDBMod, FicDBMod & EXT_MOD)
        bRetour = fsoDeleteFile(FicDBMod)
        If bRetour = True Then
            bRetour = fsoMoveFile(FicDBMod & EXT_MOD, FicDBMod)
        Else
            'tant pis: garde la grosse db
            Call fsoDeleteFile(FicDBMod & EXT_MOD)
        End If

    End If
    
    GoTo fin

ErreurOuvFic:
bRetour = False
fin:
CreationModele = bRetour
End Function

Private Function CheckMnemoLength(DB As Database, szTable As String, szColumn As String) As Boolean
Dim rs As Recordset
Dim lCount As Long
Dim lIndex As Long
Dim bReturn As Boolean
Dim szMnemo As String

    'init
    bReturn = True
    
    Set rs = DB.OpenRecordset(szTable)
    lCount = rsCount(rs)
    
    If (lCount > 0) Then
        For lIndex = 1 To lCount
            szMnemo = DbNull(rs(szColumn))
            
            'si la longueur trop grande
            If Len(szMnemo) > (MAX_CAR_MNEMO - MAX_CAR_PREFIXE) Then
                bReturn = False
                Exit For
            End If
            
            rs.MoveNext
        Next lIndex
    End If
    
    'fermeture
    rs.Close

    'retour
    CheckMnemoLength = bReturn
    
End Function

'@@ BG 08/08/2005
Sub RecupNomExeIE(szNomExe As String, IDEq As Long)
Dim IDIE As Long
Dim szCheminCompletIE As String
Dim szFichier As String

    'recupere l'ID Interf Eq
    Texte = "SELECT " & COL_IDINTERFEQ_EQ & " FROM " & TABLE_EQ & _
            " WHERE " & COL_ID_EQ & " =" & IDEq
    Set rstTmp = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    CptEq = rstTmp.RecordCount
    If (CptEq > 0) Then
        rstTmp.MoveLast
        'ID IE
        VntTempo = rstTmp(COL_IDINTERFEQ_EQ)
        If IsNull(VntTempo) Then
            IDIE = 0
        Else
            IDIE = CLng(VntTempo)
        End If
    End If
    
    'recupere le chemin complet de l'exe de IE
    Texte = "SELECT " & COL_FICHIER_INTERFEQ & " FROM " & TABLE_INTERFEQ & _
            " WHERE " & COL_ID_INTERFEQ & " =" & IDIE
    Set rstTmp = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = rstTmp.RecordCount
    If (cpt > 0) Then
        rstTmp.MoveLast
        'chemin exe IE
        VntTempo = rstTmp(COL_FICHIER_INTERFEQ)
        If IsNull(VntTempo) Then
            szCheminCompletIE = CHAINE_VIDE
        Else
            szCheminCompletIE = CStr(VntTempo)
        End If
    End If
    
    'recupere que le nom du fichier de reference
    szFichier = RecupNomFichier(szCheminCompletIE)
    
    'retirer l'extention du nom de fichier (exe)
    lngAretirer = CalculLngExtention(szFichier)
    szNomExe = Mid(szFichier, 1, (Len(szFichier) - lngAretirer))
    
End Sub
