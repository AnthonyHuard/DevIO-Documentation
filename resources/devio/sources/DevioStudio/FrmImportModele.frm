VERSION 5.00
Object = "{F9043C88-F6F2-101A-A3C9-08002B2F49FB}#1.2#0"; "COMDLG32.OCX"
Begin VB.Form FrmImportModele 
   BorderStyle     =   3  'Fixed Dialog
   Caption         =   "Importer modèle"
   ClientHeight    =   3720
   ClientLeft      =   45
   ClientTop       =   330
   ClientWidth     =   8400
   Icon            =   "FrmImportModele.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   LockControls    =   -1  'True
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   3720
   ScaleWidth      =   8400
   ShowInTaskbar   =   0   'False
   StartUpPosition =   1  'CenterOwner
   Tag             =   "5210"
   WhatsThisHelp   =   -1  'True
   Begin VB.ComboBox ComboInterf 
      Height          =   315
      Left            =   2145
      Style           =   2  'Dropdown List
      TabIndex        =   13
      Top             =   1380
      Width           =   2940
   End
   Begin VB.TextBox chPrefixe 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   7200
      TabIndex        =   4
      Top             =   2028
      Width           =   855
   End
   Begin MSComDlg.CommonDialog dlgCommonDialog 
      Left            =   1200
      Top             =   3105
      _ExtentX        =   847
      _ExtentY        =   847
      _Version        =   393216
   End
   Begin VB.TextBox ChDescription 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   2145
      TabIndex        =   2
      Top             =   825
      Width           =   5895
   End
   Begin VB.TextBox chRepModele 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   2145
      Locked          =   -1  'True
      TabIndex        =   0
      Top             =   270
      Width           =   4815
   End
   Begin VB.CommandButton BTCheminSource 
      Caption         =   "..."
      Height          =   255
      Left            =   7215
      TabIndex        =   1
      Top             =   240
      Width           =   855
   End
   Begin VB.TextBox ChMnemo 
      BackColor       =   &H00FFFFFF&
      Height          =   285
      Left            =   2145
      TabIndex        =   3
      Top             =   2028
      Width           =   2655
   End
   Begin VB.CommandButton BtValider 
      Caption         =   "importer"
      Height          =   375
      Left            =   4920
      TabIndex        =   5
      Tag             =   "5210"
      Top             =   3105
      Width           =   1455
   End
   Begin VB.CommandButton BtAnnuler 
      Caption         =   "annuler"
      Height          =   375
      Left            =   6600
      TabIndex        =   6
      Tag             =   "5018"
      Top             =   3105
      Width           =   1455
   End
   Begin VB.Label Label3 
      Caption         =   "Interface d'échange"
      Height          =   255
      Left            =   240
      TabIndex        =   12
      Tag             =   "5071"
      Top             =   1432
      Width           =   1905
   End
   Begin VB.Label LabPatiance 
      Caption         =   "Label1"
      Height          =   255
      Left            =   240
      TabIndex        =   11
      Tag             =   "5225"
      Top             =   2625
      Width           =   7575
   End
   Begin VB.Label Label1 
      Caption         =   "Label1"
      Height          =   255
      Left            =   5400
      TabIndex        =   10
      Tag             =   "5222"
      Top             =   2025
      Width           =   1785
   End
   Begin VB.Label LabDescription 
      Caption         =   "Label1"
      Height          =   255
      Left            =   240
      TabIndex        =   9
      Tag             =   "5007"
      Top             =   836
      Width           =   1455
   End
   Begin VB.Label Label2 
      Caption         =   "Label1"
      Height          =   255
      Left            =   240
      TabIndex        =   8
      Tag             =   "5211"
      Top             =   240
      Width           =   1455
   End
   Begin VB.Label LabMnemo 
      Caption         =   "Label1"
      Height          =   255
      Left            =   240
      TabIndex        =   7
      Tag             =   "5006"
      Top             =   2028
      Width           =   1455
   End
End
Attribute VB_Name = "FrmImportModele"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False


Dim M_CptInterf  As Long
Dim M_TabInterf() As TableType
'@@ BG 08/08/2005
Dim M_FichierInterfEq As String

Private Sub BtAnnuler_Click()
    Unload Me
End Sub

'@@ BG 08/08/2005
Private Sub BTCheminSource_Click()
Dim sFile As String
Dim chDesc As String
Dim bAffiche As Boolean
Dim szFichierComplet As String
Dim szFichierIE As String

    chDesc = CHAINE_VIDE
    With dlgCommonDialog
        .DialogTitle = DllLoadResString(CLng(5215))
        .CancelError = False
        'À faire : Définir les indicateurs et les attributs du contrôle des dialogues communs
        .Filter = "Projet DevioStudio (*" & EXT_MOD & ")|*" & EXT_MOD & ""
        .ShowOpen
        If Len(.FileName) = 0 Then
            Exit Sub
        End If
        sFile = .FileName
    End With
    chRepModele.Text = sFile
    'ouvrir le fichier MOD pour connaitre la description
    On Error GoTo ErreurOuvFic
    Open sFile For Input Shared As #1
    On Error GoTo 0

    'la description
    Input #1, chDesc
    ChDescription.Text = chDesc
    ChMnemo.SetFocus
    
    M_FichierInterfEq = CHAINE_VIDE
    On Error GoTo fin
    Input #1, M_FichierInterfEq
    On Error GoTo 0
    
   
    GoTo fin
    
ErreurOuvFic:
msg = DllLoadResString(CLng(5216))
titre = DllLoadResString(CLng(5001))
style = vbOKOnly + vbCritical
reponse = MsgBox(msg, style, titre)
    
fin:
Close #1
'si interf eq imposee
If (M_FichierInterfEq <> CHAINE_VIDE) Then
    'ReCharger la combo interface eq
    ComboInterf.Clear
    M_CptInterf = 0
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_INTERFEQ)
    CptInterf = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (CptInterf > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        CptInterf = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        ReDim M_TabInterf(CptInterf)
    End If
    For i = 1 To CptInterf
        'recupere le chemin complet
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_FICHIER_INTERFEQ)
        If IsNull(VntTempo) Then
            szFichierComplet = CHAINE_VIDE
        Else
            szFichierComplet = CStr(VntTempo)
        End If
    
        szFichierIE = CHAINE_VIDE
        If (szFichierComplet <> CHAINE_VIDE) Then
            'recupere que le nom du fichier de reference
            szFichierIE = RecupNomFichier(szFichierComplet)
            
            'retirer l'extention du nom de fichier (exe)
            lngAretirer = CalculLngExtention(szFichierIE)
            szFichierIE = Mid(szFichierIE, 1, (Len(szFichierIE) - lngAretirer))
            
        End If
        'si le nom fichier correspond a celui d'imposer dans l'exportation
        If (UCase(szFichierIE) = UCase(M_FichierInterfEq)) Then
            bAffiche = True
        Else
            bAffiche = False
        End If
    
        If (bAffiche = True) Then
            'recupere l'id du type
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_INTERFEQ)
            If IsNull(VntTempo) Then
                M_TabInterf(M_CptInterf + 1).usIdType = 0
            Else
                M_TabInterf(M_CptInterf + 1).usIdType = CLng(VntTempo)
            End If
            
            'recupere le mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_INTERFEQ)
            If IsNull(VntTempo) Then
                M_TabInterf(M_CptInterf + 1).szType = CHAINE_VIDE
            Else
                M_TabInterf(M_CptInterf + 1).szType = CStr(VntTempo)
                ComboInterf.AddItem CStr(VntTempo)
            End If
            
            M_CptInterf = M_CptInterf + 1
        End If
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
    Next i
    'si aucune interf eq ne correspond
    'signaler par un message d'erreur
    If (M_CptInterf = 0) Then
        '@@ BG 08/08/2005 a voir message
        msg = DllLoadResString(CLng(5578))
        titre = DllLoadResString(CLng(5001))
        style = vbOKOnly + vbCritical
        reponse = MsgBox(msg, style, titre)
     End If
End If

End Sub

Private Sub BtValider_Click()
Dim chTmp As String
Dim lng As Integer
Dim Texte As String
Dim IDTypes As Long
Dim IDInterf As Long
Dim IDCanal As Long
Dim bCharge As Boolean
Dim IDInterfEq As Long

    'recupere l'id de l'interf eq select.
    IDInterfEq = 0
    For i = 1 To M_CptInterf
        If (M_TabInterf(i).szType = ComboInterf.Text) Then
            IDInterfEq = M_TabInterf(i).usIdType
        End If
    Next i

    'verifier si le champ mnemo est renseigné
    If (ChMnemo.Text <> CHAINE_VIDE) Then
        'verifier si le champ mnemo ne comporte pas de carac interdit
        chTmp = ChMnemo.Text
        lng = Len(chTmp)
        If (VerifCaracMnemo(chTmp, lng)) Then
            If (VerifMnemoUniqueBD(ChMnemo.Text, M_usID, ID_ENTITE_EQ)) Then
                'verifier qu'un chemin est renseigné
                If (chRepModele.Text <> CHAINE_VIDE) Then
                    'si interf eq renseignee
                    If (ComboInterf.Text <> CHAINE_VIDE) Then
                        'verifier si le nombre eq autorise n'est pas ateind
                        If (VerifNombreEq(IDInterfEq)) Then
                            'verifier si la BD existe
                            If (VerifRepBD(chRepModele.Text)) Then
                                'verifier que le prefixe ne comporte pas de caract interdits
                                chTmp = chPrefixe.Text
                                lng = Len(chTmp)
                                If (VerifCaracMnemo(chTmp, lng)) Then
                                    LabPatiance.Visible = True
                                    DoEvents
                                    'il faut simuler l'ID de l'eq a importer a DEVIO_UNSIGNIFIANT
                                    G_TabProjets(G_IndProjetSelect).lIDEq = DEVIO_UNSIGNIFIANT
                                    'verifier que les mnemo avec le prefixe sont uniques
                                    If (VerifPrefixe(chPrefixe.Text, chRepModele.Text)) Then
                                        If (ImportationModele(ChMnemo.Text, ChDescription.Text, _
                                            chRepModele.Text, chPrefixe.Text)) Then
                                            
                                            LabPatiance.Visible = False
                                            Call IncrementeVersion
                                            'message pour signaler que l'importation est OK
                                            msg = DllLoadResString(CLng(5217))
                                            titre = DllLoadResString(CLng(5210))
                                            style = vbOKOnly
                                            reponse = MsgBox(msg, style, titre)
                    
                                        Else
                                            LabPatiance.Visible = False
                                            'message d'erreur impossible d importer.
                                            msg = DllLoadResString(CLng(5216))
                                            titre = DllLoadResString(CLng(5001))
                                            style = vbOKOnly + vbCritical
                                            reponse = MsgBox(msg, style, titre)
                                            chRepModele.SetFocus
                                        End If
                                    Else
                                        LabPatiance.Visible = False
                                        'message d'erreur Prefixe pas OK.
                                        msg = DllLoadResString(CLng(5224))
                                        titre = DllLoadResString(CLng(5001))
                                        style = vbOKOnly + vbCritical
                                        reponse = MsgBox(msg, style, titre)
                                        chPrefixe.SetFocus
                                    End If
                                    G_TabProjets(G_IndProjetSelect).lIDEq = 0
                                Else
                                    LabPatiance.Visible = False
                                    'message d'erreur le prefixe contient des caract interdits.
                                    msg = DllLoadResString(CLng(5033))
                                    titre = DllLoadResString(CLng(5001))
                                    style = vbOKOnly + vbCritical
                                    reponse = MsgBox(msg, style, titre)
                                    chPrefixe.SetFocus
                                End If
                            
                            Else
                                'message d'erreur rep modele errone.
                                msg = DllLoadResString(CLng(5223)) & Chr(13) & chRepModele.Text
                                titre = DllLoadResString(CLng(5001))
                                style = vbOKOnly + vbCritical
                                reponse = MsgBox(msg, style, titre)
                                chRepModele.SetFocus
                            
                            End If
                        Else
                            'message le nb d'eq est atteind
                            msg = DllLoadResString(CLng(5509))
                            titre = DllLoadResString(CLng(5001))
                            style = vbOKOnly + vbCritical
                            reponse = MsgBox(msg, style, titre)
                        End If
                        
                    Else
                        'message interf eq pas renseignee.
                        msg = DllLoadResString(CLng(5079))
                        titre = DllLoadResString(CLng(5001))
                        style = vbOKOnly + vbCritical
                        reponse = MsgBox(msg, style, titre)
                        ComboInterf.SetFocus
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
                'message d'erreur eq non unique.
                msg = DllLoadResString(CLng(5035))
                titre = DllLoadResString(CLng(5001))
                style = vbOKOnly + vbCritical
                reponse = MsgBox(msg, style, titre)
                ChMnemo.SetFocus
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
        ChMnemo.SetFocus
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
    If (KeyCode = vbKeyReturn) Then
        'si version exploitation modif impossible
        If (G_usFctDevioStudio <> FCT_EXPLOITATION) Then
           BtValider_Click
        End If
    End If

End Sub

Private Sub Form_Load()

    Me.chPrefixe.MaxLength = MAX_CAR_PREFIXE
    Me.ChMnemo.MaxLength = MAX_CAR_MNEMO
    Me.ChDescription.MaxLength = MAX_CAR_DESCRIPTION
    Me.chRepModele.MaxLength = MAX_CAR_PATH

    LabPatiance.Visible = False
    DllLoadResStrings Me
    
    'Charger la combo interface eq
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_INTERFEQ)
    M_CptInterf = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (M_CptInterf > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        M_CptInterf = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        ReDim M_TabInterf(M_CptInterf)
    End If
    For i = 1 To M_CptInterf
        'recupere l'id du type
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_INTERFEQ)
        If IsNull(VntTempo) Then
            M_TabInterf(i).usIdType = 0
        Else
            M_TabInterf(i).usIdType = CLng(VntTempo)
        End If
        
        'recupere le mnemo
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_INTERFEQ)
        If IsNull(VntTempo) Then
            M_TabInterf(i).szType = CHAINE_VIDE
        Else
            M_TabInterf(i).szType = CStr(VntTempo)
            ComboInterf.AddItem CStr(VntTempo)
        End If
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
    Next i
    
    'si version exploitation modif impossible
    If (G_usFctDevioStudio = FCT_EXPLOITATION) Then
        Me.BtValider.Enabled = False
    End If
    
End Sub

Function ImportationModele(ByVal ChNomEq As String, _
                            ByVal chDesc As String, _
                            ByVal ChRepMod As String, _
                            ByVal ChImport As String)
Dim bRetour As Boolean
bRetour = True
Dim dbsTemp As Database
Dim TabIDBloc() As TableImportIDBloc
Dim ChMnemoTmp As String
Dim usIdType As Integer
Dim lNumType As Long
Dim lIDSnmp  As Long
Dim szAdrSnmp  As String
Dim lIDEq As Long
Dim lIDNewBloc As Long
Dim rstTmpSnmp As Recordset
Dim rstTmp As Recordset
Dim rstTmp2 As Recordset
Dim IDInterfEq As Long
Dim szMnemoLong As String
Dim chEquation As String
Dim chEquationI As String
Dim chEquationO As String
Dim chEquationModifiee As String
Dim chStartEquation As String
Dim chStartEquationModifiee As String
Dim chStopEquation As String
Dim chStopEquationModifiee As String
Dim chNomEqOri As String
Dim chNomFichier As String
Dim lngAretirer As Integer
Dim szNomModele As String
Dim iIndex As Integer
Dim InfoDico As INFO_DICO
Dim IDBloc As Long
Dim tabInfoDico() As INFO_DICO

   
    'retirer l'ext MOD pour mettre l'ext MDB
    bTrouve = False
    chTmp2 = ChRepMod
    usLng = Len(chTmp2)
    usInd = usLng
    While (usInd > 0) And (bTrouve = False)
        c = Mid(chTmp2, usInd, 1)
        If (c = CH_POINT) Then
            bTrouve = True
        End If
        usInd = usInd - 1
    Wend
    chTmp2 = Mid(ChRepMod, 1, usInd)
    
    FicBaseModele = chTmp2 + EXT_MDB

    On Error GoTo ErreurOuvBD
    'ouverture de la table modele
    'Set dbsTemp = OpenDatabase(FicBaseModele)
    'permet d'ouvrir la base meme si elle est en lecture seule (copie depuis un CD)
    Set dbsTemp = OpenDatabase(FicBaseModele, True, True)
    On Error GoTo 0

    '''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''
    'recupere l'id de l'interf eq select.
    For i = 1 To M_CptInterf
        If (M_TabInterf(i).szType = ComboInterf.Text) Then
            IDInterfEq = M_TabInterf(i).usIdType
        End If
    Next i
    
    'ChMnemoTmp = ChImport + ChNomEq

    'recupere les infos de l'eq a importer
    Set rstTmp = dbsTemp.OpenRecordset(TABLE_EQ)
    CptEq = rstTmp.RecordCount
    IDEq = 0
    If (CptEq > 0) Then
        rstTmp.MoveLast
        VntTempo = rstTmp(COL_OPC_EQ)
        If IsNull(VntTempo) Then
            bOpc = False
        Else
            bOpc = CBool(VntTempo)
        End If
        VntTempo = rstTmp(COL_DDE_EQ)
        If IsNull(VntTempo) Then
            bDDE = False
        Else
            bDDE = CBool(VntTempo)
        End If
        VntTempo = rstTmp(COL_ARCHIVE_EQ)
        If IsNull(VntTempo) Then
            bArchive = False
        Else
            bArchive = CBool(VntTempo)
        End If
        VntTempo = rstTmp(COL_SNMP_EQ)
        If IsNull(VntTempo) Then
            bSnmp = False
        Else
            bSnmp = CBool(VntTempo)
        End If
        VntTempo = rstTmp(COL_EVT_EQ)
        If IsNull(VntTempo) Then
            usEvt = 0
        Else
            usEvt = CInt(VntTempo)
        End If
        'on affecte a adresse inconnue
        ChAdresse = ADRESSE_INCONNUE
        
        VntTempo = rstTmp(COL_MNEMO_EQ)
        If IsNull(VntTempo) Then
            chNomEqOri = CHAINE_VIDE
        Else
            chNomEqOri = CStr(VntTempo)
        End If
        
        VntTempo = rstTmp(COL_PARAMETER_EQ)
        If IsNull(VntTempo) Then
            ChParam = CHAINE_VIDE
        Else
            ChParam = CStr(VntTempo)
        End If
        
        VntTempo = rstTmp(COL_TIMEOUT_EQ)
        If IsNull(VntTempo) Then
            Attente = 0
        Else
            Attente = CLng(VntTempo)
        End If
        
        VntTempo = rstTmp(COL_MAXTENTATIVE_EQ)
        If IsNull(VntTempo) Then
            NbReprise = 0
        Else
            NbReprise = CLng(VntTempo)
        End If
        
        VntTempo = rstTmp(COL_TIMEOUTSESSION_EQ)
        If IsNull(VntTempo) Then
            DelaiSession = 0
        Else
            DelaiSession = CLng(VntTempo)
        End If
        
        VntTempo = rstTmp(COL_INACTIVITE_EQ)
        If IsNull(VntTempo) Then
            DelaiInact = 0
        Else
            DelaiInact = CLng(VntTempo)
        End If
        
        VntTempo = rstTmp(COL_TYPELINK_EQ)
        If IsNull(VntTempo) Then
            IDType = 0
        Else
            IDType = CLng(VntTempo)
        End If
        
        'on associe tous les canaux a canal NULL
        'IDCanal = 1
        
        'on associe tous les param canaux a param canal NULL
        'IDParamCanal = 1
        
    End If
    
    'recuperer le nom du fichier modele a importer
    chNomFichier = RecupNomFichier(chRepModele.Text)
    
    'retirer l'extention du fichier pour recuperer le nom du modele
    szNomModele = CHAINE_VIDE
    lngAretirer = CalculLngExtention(chNomFichier)
    szNomModele = Mid(chNomFichier, 1, (Len(chNomFichier) - lngAretirer))
    
    'affectation des info modele a la BD courante
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_EQ)
    G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
    G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_EQ) = ChNomEq
    G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_EQ) = chDesc
    G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_EQ) = ChAdresse
    G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_EQ) = ChParam
    G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_EQ) = bOpc
    G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_EQ) = bDDE
    G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_EQ) = bArchive
    G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_EQ) = bSnmp
    G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_EQ) = usEvt
    G_TabProjets(G_IndProjetSelect).RstProjet(COL_INACTIVITE_EQ) = DelaiInact
    G_TabProjets(G_IndProjetSelect).RstProjet(COL_TIMEOUTSESSION_EQ) = DelaiSession
    G_TabProjets(G_IndProjetSelect).RstProjet(COL_TIMEOUT_EQ) = Attente
    G_TabProjets(G_IndProjetSelect).RstProjet(COL_MAXTENTATIVE_EQ) = NbReprise
    G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPELINK_EQ) = IDType
    G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDCANAL1_EQ) = ID_NULL_ENTITY
    G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDPARAMCANAL1_EQ) = ID_NULL_ENTITY
    G_TabProjets(G_IndProjetSelect).RstProjet(COL_CONNECTION1_EQ) = ""
    For iIndex = 2 To MAX_EQ_CANAUX
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDCANAL_EQ & CStr(iIndex)) = 0
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDPARAMCANAL_EQ & CStr(iIndex)) = 0
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_CONNECTION_EQ & CStr(iIndex)) = ""
    Next iIndex
    G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDINTERFEQ_EQ) = IDInterfEq
    G_TabProjets(G_IndProjetSelect).RstProjet(COL_MODELE_EQ) = szNomModele
    'Maj dans la table
    G_TabProjets(G_IndProjetSelect).RstProjet.Update
    
    '''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''
    'recupere l'ID du nouvel eq
    Texte = "SELECT " & COL_ID_EQ & " FROM " & TABLE_EQ _
            & " WHERE " & COL_MNEMO_EQ & " ='" _
            & ChNomEq & "'"
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_EQ)
        If IsNull(VntTempo) Then
            lIDEq = 0
        Else
            lIDEq = CLng(VntTempo)
        End If
    End If
    
    '''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''
    InfoDico.bSnmp = bSnmp
    InfoDico.lNumBloc = 0
    InfoDico.lNumTypeInterne = lIDEq
    
    InfoDico.szMnemo = ChNomEq
    InfoDico.szDescription = chDesc
    InfoDico.usType = DEVIO_EQUIPMENT
    'InfoDico.lNumEq = 0
    'EQPT: stocke le n° d'eqpt
    InfoDico.lNumEq = InfoDico.lNumTypeInterne
    
    If (RechercheIndiceDico(InfoDico)) Then
        Retour = MajInfoDico(InfoDico, True)
    Else
        Retour = MajInfoDico(InfoDico, False)
    End If
    
    'maj bd bin
    Retour = MajBDBinEq(InfoDico)
    
    '''''''''''''''''''''''''''''''''''''
    'creation d'une nouvelle adresse SNMP
    '''''''''''''''''''''''''''''''''''''
    'recup l ID Snmp
    lIDSnmp = RecupIDSnmp()
    
    'affectation de l'adr snmp
    szAdrSnmp = CStr(lIDSnmp)
    Call MajTableSnmp(lIDEq, DEVIO_EQUIPMENT, szAdrSnmp)

    '''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''
        Call ImportModelTR(dbsTemp, lIDEq, chNomEqOri, ChNomEq, chDesc, ChImport)
        
        Call CreateEqptEntityAutoCNXCMD(lIDEq)
        Call CreateEqptEntityAutoCNXIN(lIDEq)
        Call CreateEqptEntityAutoCNXOUT(lIDEq)
        Call CreateEqptEntityAutoCNXSTATE(lIDEq)
        Call CreateEqptEntityAutoCNXChannel(lIDEq)
        Call CreateEqptEntityAutoPolling(lIDEq)
        Call CreateEqptEntityAutoIOCTRLCommand(lIDEq)
        Call CreateEqptEntityAutoIOCTRLState(lIDEq)
    
    Call G_TabProjets(G_IndProjetSelect).frmD.MajNoeudEq(ChNomEq, MODE_CREATION)
    
    '''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''
    
    GoTo fin

ErreurOuvBD:
    bRetour = False
    
fin:
    ImportationModele = bRetour
    
End Function

Function VerifPrefixe(ByVal Prefixe As String, ByVal ChRepMod As String)
Dim bRetour As Boolean
bRetour = True
Dim dbsTemp As Database

    'retirer l'ext MOD pour mettre l'ext MDB
    bTrouve = False
    chTmp2 = ChRepMod
    usLng = Len(chTmp2)
    usInd = usLng
    While (usInd > 0) And (bTrouve = False)
        c = Mid(chTmp2, usInd, 1)
        If (c = CH_POINT) Then
            bTrouve = True
        End If
        usInd = usInd - 1
    Wend
    chTmp2 = Mid(ChRepMod, 1, usInd)
    
    FicBaseModele = chTmp2 + EXT_MDB

    On Error GoTo ErreurOuvBD
    'ouverture de la table modele
    'Set dbsTemp = OpenDatabase(FicBaseModele)
    'permet d'ouvrir la base meme si elle est en lecture seule (copie depuis un CD)
    Set dbsTemp = OpenDatabase(FicBaseModele, True, True)
    On Error GoTo 0

    'recupere les infos des blocs a importer
    Set rstTmp = dbsTemp.OpenRecordset(TABLE_BLOCS)
    Cptbloc = rstTmp.RecordCount
    If (Cptbloc > 0) Then
        rstTmp.MoveLast
        Cptbloc = rstTmp.RecordCount
        rstTmp.MoveFirst
    End If
    For i = 1 To Cptbloc
        VntTempo = rstTmp(COL_MNEMO_BLOCS)
        If IsNull(VntTempo) Then
            ChMnemoTmp = CHAINE_VIDE
        Else
            ChMnemoTmp = CStr(VntTempo)
        End If
        ChMnemoTmp = Prefixe & ChMnemoTmp
        
        'verifie si le mnemo avec le prefixe est unique dans la base
        If (Not (VerifMnemoUniqueBD(ChMnemoTmp, 0, ID_ENTITE_BLOC))) Then
            bRetour = False
            Exit For
        End If
        rstTmp.MoveNext
    Next i
        
    'si retour OK
    If (bRetour = True) Then
        'recupere les infos des donnees a importer
        Set rstTmp = dbsTemp.OpenRecordset(TABLE_DONNEES)
        CptDonnees = rstTmp.RecordCount
        If (CptDonnees > 0) Then
            rstTmp.MoveLast
            CptDonnees = rstTmp.RecordCount
            rstTmp.MoveFirst
        End If
        For i = 1 To CptDonnees
            VntTempo = rstTmp(COL_MNEMO_DONNEES)
            If IsNull(VntTempo) Then
                ChMnemoTmp = CHAINE_VIDE
            Else
                ChMnemoTmp = CStr(VntTempo)
            End If
            ChMnemoTmp = Prefixe & ChMnemoTmp
            
            'verifie si le mnemo avec le prefixe est unique dans la base
            If (Not (VerifMnemoUniqueBD(ChMnemoTmp, 0, ID_ENTITE_DONNEES_ES))) Then
                bRetour = False
                Exit For
            End If
            
            rstTmp.MoveNext
        Next i
    End If
    
    'si retour OK
    If (bRetour = True) Then
        'recupere les infos des histo a importer
        Set rstTmp = dbsTemp.OpenRecordset(TABLE_HISTO)
        CptHisto = rstTmp.RecordCount
        If (CptHisto > 0) Then
            rstTmp.MoveLast
            CptHisto = rstTmp.RecordCount
            rstTmp.MoveFirst
        End If
        For i = 1 To CptHisto
            VntTempo = rstTmp(COL_MNEMO_HISTO)
            If IsNull(VntTempo) Then
                ChMnemoTmp = CHAINE_VIDE
            Else
                ChMnemoTmp = CStr(VntTempo)
            End If
            ChMnemoTmp = Prefixe & ChMnemoTmp
            
            'verifie si le mnemo avec le prefixe est unique dans la base
            If (Not (VerifMnemoUniqueBD(ChMnemoTmp, 0, ID_ENTITE_HISTO))) Then
                bRetour = False
                Exit For
            End If
            
            rstTmp.MoveNext
        Next i
    End If
    
    'si retour OK
    If (bRetour = True) Then
        'recupere les infos des fichiers a importer
        Set rstTmp = dbsTemp.OpenRecordset(TABLE_FICHIERS)
        CptFichier = rstTmp.RecordCount
        If (CptFichier > 0) Then
            rstTmp.MoveLast
            CptFichier = rstTmp.RecordCount
            rstTmp.MoveFirst
        End If
        For i = 1 To CptFichier
            VntTempo = rstTmp(COL_MNEMO_FICHIERS)
            If IsNull(VntTempo) Then
                ChMnemoTmp = CHAINE_VIDE
            Else
                ChMnemoTmp = CStr(VntTempo)
            End If
            ChMnemoTmp = Prefixe & ChMnemoTmp
            
            'verifie si le mnemo avec le prefixe est unique dans la base
            If (Not (VerifMnemoUniqueBD(ChMnemoTmp, 0, ID_ENTITE_FICHIERS))) Then
                bRetour = False
                Exit For
            End If
            
            rstTmp.MoveNext
        Next i
    End If
    
    'si retour OK
    If (bRetour = True) Then
        'recupere les infos des fichiers a importer
        Set rstTmp = dbsTemp.OpenRecordset(TABLE_DATATION)
        CptDatation = rstTmp.RecordCount
        If (CptDatation > 0) Then
            rstTmp.MoveLast
            CptDatation = rstTmp.RecordCount
            rstTmp.MoveFirst
        End If
        For i = 1 To CptDatation
            VntTempo = rstTmp(COL_MNEMO_DATATION)
            If IsNull(VntTempo) Then
                ChMnemoTmp = CHAINE_VIDE
            Else
                ChMnemoTmp = CStr(VntTempo)
            End If
            ChMnemoTmp = Prefixe & ChMnemoTmp
            
            'verifie si le mnemo avec le prefixe est unique dans la base
            If (Not (VerifMnemoUniqueBD(ChMnemoTmp, 0, ID_ENTITE_DATATION))) Then
                bRetour = False
                Exit For
            End If
            
            rstTmp.MoveNext
        Next i
    End If
    
    GoTo fin

ErreurOuvBD:
bRetour = False
fin:
VerifPrefixe = bRetour
End Function


Function VerifRepBD(ByVal ChRepMod As String)
Dim bRetour As Boolean
    bRetour = True
    'retirer l'ext MOD pour mettre l'ext MDB
    bTrouve = False
    chTmp2 = ChRepMod
    usLng = Len(chTmp2)
    usInd = usLng
    While (usInd > 0) And (bTrouve = False)
        c = Mid(chTmp2, usInd, 1)
        If (c = CH_POINT) Then
            bTrouve = True
        End If
        usInd = usInd - 1
    Wend
    chTmp2 = Mid(ChRepMod, 1, usInd)
    
    FicBaseModele = chTmp2 + EXT_MDB

    On Error GoTo ErreurOuvBD
    'ouverture de la table modele
    'Set dbsTemp = OpenDatabase(FicBaseModele)
    'permet d'ouvrir la base meme si elle est en lecture seule (copie depuis un CD)
    Set dbsTemp = OpenDatabase(FicBaseModele, True, True)
    On Error GoTo 0
    GoTo fin:
    
ErreurOuvBD:
bRetour = False
fin:
VerifRepBD = bRetour
End Function

