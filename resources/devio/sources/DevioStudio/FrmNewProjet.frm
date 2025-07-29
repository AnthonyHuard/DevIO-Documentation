VERSION 5.00
Begin VB.Form FrmNewProjet 
   BorderStyle     =   3  'Fixed Dialog
   Caption         =   "Nouveau Proje"
   ClientHeight    =   4710
   ClientLeft      =   45
   ClientTop       =   330
   ClientWidth     =   3915
   Icon            =   "FrmNewProjet.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   LockControls    =   -1  'True
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   4710
   ScaleWidth      =   3915
   ShowInTaskbar   =   0   'False
   StartUpPosition =   1  'CenterOwner
   Tag             =   "5463"
   Begin VB.CommandButton BtAnnuler 
      Caption         =   "Annuler"
      Height          =   375
      Left            =   2160
      TabIndex        =   4
      Tag             =   "1060"
      Top             =   4200
      Width           =   1455
   End
   Begin VB.CommandButton BtValider 
      Caption         =   "Valider"
      Height          =   375
      Left            =   240
      TabIndex        =   3
      Tag             =   "1064"
      Top             =   4200
      Width           =   1455
   End
   Begin VB.TextBox ChNomProjet 
      Height          =   285
      Left            =   240
      MaxLength       =   20
      TabIndex        =   2
      Text            =   "Text1"
      Top             =   3600
      Width           =   3375
   End
   Begin VB.DirListBox Dir1 
      Height          =   2565
      Left            =   240
      TabIndex        =   1
      Top             =   720
      Width           =   3375
   End
   Begin VB.DriveListBox Drive1 
      Height          =   315
      Left            =   240
      TabIndex        =   0
      Top             =   240
      Width           =   3375
   End
End
Attribute VB_Name = "FrmNewProjet"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False


Private Sub BtAnnuler_Click()
    Unload Me
End Sub

Private Sub BtValider_Click()
    Dim frmD As frmProjet
    Dim bTrouve As Boolean
    Dim usIDProjets As Long
    Dim bContinnuer As Boolean
    Dim chFichierExiste As String
    Dim bProjetOuvert As Boolean
    Dim chRepInterv As String
    Dim chRepScript As String
    Dim VersionAPI As Long
    Dim RevisionAPI As Long
    
    Me.BtValider.Enabled = False
    
    If (ChNomProjet.Text <> CHAINE_VIDE) Then
        'verifier si le champ mnemo ne comporte pas de carac interdit
        chTmp = ChNomProjet.Text
        lng = Len(chTmp)
        If (VerifCaracMnemo(chTmp, lng)) Then
            'cretion du rep nomprojet
            RepNomProjet = Dir1.Path & CH_BACKSLASH & ChNomProjet.Text
            CreateAFolder (RepNomProjet)

            CheminProjet = RepNomProjet & CH_BACKSLASH & ChNomProjet.Text
            
            'verifier que le projet n'est pas deja ouvert
            ' ET trouver un emplacement libre
            bTrouve = False
            bProjetOuvert = False
            For i = 0 To G_MaxProjetOuvert
                If (G_TabProjets(i).CheminComplet = CheminProjet) Then
                    bProjetOuvert = True
                    Exit For
                End If
                If (G_TabProjets(i).CheminComplet = CHAINE_VIDE) And (bTrouve = False) Then
                    G_IndProjetSelect = i
                    bTrouve = True
                End If
            Next i
            If (bProjetOuvert = False) Then
                'verifier que le fichier n'existe pas
                chFichierExiste = CheminProjet & EXT_PRO
                If (VerifFichierExiste(chFichierExiste)) Then
                    'message de confirmation d'ecrasement du fichier
                    msg = DllLoadResString(CLng(5151)) & chFichierExiste
                    titre = DllLoadResString(CLng(5153))
                    style = vbYesNo + vbQuestion
                    reponse = MsgBox(msg, style, titre)
                    'si on valide, reponse=oui
                    If reponse = vbYes Then
                        bContinnuer = True
                    Else
                        bContinnuer = False
                    End If
                Else
                    bContinnuer = True
                End If
            
                If (bContinnuer = True) Then
                    'enregistrer le projet dans la base deviostudio
                    Set G_RstDevioStudio = _
                    G_DbDevioStudio.OpenRecordset(TABLE_PROJETS)
                    G_RstDevioStudio.AddNew
                    G_RstDevioStudio(COL_MNEMO_PROJETS) = ChNomProjet.Text
                    G_RstDevioStudio(COL_DESCRIPTION_PROJETS) = CHAINE_VIDE
                    G_RstDevioStudio(COL_PATH_PROJETS) = RepNomProjet
                    G_RstDevioStudio(COL_DATEOUV_PROJETS) = Date & CHAINE_ESPACE & Time
                    G_RstDevioStudio(COL_DATECREATION_PROJETS) = Date & CHAINE_ESPACE & Time
                    'Maj dans la table
                    G_RstDevioStudio.Update
                    
                    'enregistrer le projet
                    G_TabProjets(G_IndProjetSelect).CheminComplet = CheminProjet
                    G_TabProjets(G_IndProjetSelect).NomProjet = ChNomProjet.Text
                    G_TabProjets(G_IndProjetSelect).Chemin = RepNomProjet
                    
                    'Call CopyAFile(G_CheminBaseOri & EXT_MDB, CheminProjet + EXT_MDB)
                    Call CopyAFile(G_CheminBaseOri & EXT_PRO, CheminProjet + EXT_PRO)
                    
                    'enregistrer le numero d'ID du projet dans le fichier EXT_PRO
                    Texte = "SELECT " & COL_ID_PROJETS & " FROM " & TABLE_PROJETS _
                            & " WHERE " & COL_MNEMO_PROJETS & ISLIKE & ChNomProjet.Text & """" _
                            & " AND " & COL_PATH_PROJETS & ISLIKE & RepNomProjet & """"
                    
                    Set G_RstDevioStudio = _
                    G_DbDevioStudio.OpenRecordset(Texte)
                    cpt = G_RstDevioStudio.RecordCount
                    usIDProjets = 0
                    If (cpt > 0) Then
                        G_RstDevioStudio.MoveLast
                        'ID
                        VntTempo = G_RstDevioStudio(COL_ID_PROJETS)
                        If IsNull(VntTempo) Then
                            usIDProjets = 0
                        Else
                            usIDProjets = CLng(VntTempo)
                        End If
                    End If
                    'version + revision API Devio
                    Retour = DevIODBVBTRGetRevision(RevisionAPI)
                    Retour = DevIODBVBTRGetVersion(VersionAPI)
                    LigneVersionApi = CStr(VersionAPI) & CH_POINT & CStr(RevisionAPI)
                    
                    On Error GoTo ErreurOuvFic
                    Open (CheminProjet + EXT_PRO) For Output Shared As #1
                    On Error GoTo 0
                    'version BD bin
                    Print #1, CH_ZERO
                    Close #1
                    
                    G_TabProjets(G_IndProjetSelect).szLigneVersionAPI = LigneVersionApi
                    
                    'creation du rep db_bin
                    RepBin = _
                                G_TabProjets(G_IndProjetSelect).Chemin _
                                & CH_BACKSLASH & ChNomProjet.Text & BD
                    CreateAFolder (RepBin)
                    
                    G_TabProjets(G_IndProjetSelect).szRepCompile = RepBin
                    Call CopyAFile(G_CheminBaseOri & EXT_MDB, CheminProjet & BD & CH_BACKSLASH & ChNomProjet.Text & EXT_MDB)
                    
                    'creation du rep pour les intervs
                    G_TabProjets(G_IndProjetSelect).CheminInterv = _
                                G_TabProjets(G_IndProjetSelect).Chemin _
                                & CH_BACKSLASH & ChNomProjet.Text & INTERV
                    CreateAFolder (G_TabProjets(G_IndProjetSelect).CheminInterv)
                    
                    'creation du rep pour les scripts
                    G_TabProjets(G_IndProjetSelect).CheminScript = _
                                G_TabProjets(G_IndProjetSelect).Chemin _
                                & CH_BACKSLASH & ChNomProjet.Text & REPSCRIPT
                    CreateAFolder (G_TabProjets(G_IndProjetSelect).CheminScript)
                    
                    G_bNouveauProjet = True
                    
                    'ouverture de la fenetre
                    Set G_TabProjets(G_IndProjetSelect).frmD = New frmProjet
                    G_TabProjets(G_IndProjetSelect).frmD.Caption = CheminProjet
                    G_ComptProjet = G_ComptProjet + 1
                    Unload Me
                    G_TabProjets(G_IndProjetSelect).frmD.Show
                Else
                    Unload Me
                End If
            
            Else
                'message d'erreur projet deja ouvert
                msg = DllLoadResString(CLng(5152))
                titre = DllLoadResString(CLng(5001))
                style = vbOKOnly + vbCritical
                reponse = MsgBox(msg, style, titre)
                ChNomProjet.SetFocus
                
                Me.BtValider.Enabled = True
            End If
        
        Else
            'message d'erreur caract autorisés
            msg = DllLoadResString(CLng(5033))
            titre = DllLoadResString(CLng(5001))
            style = vbOKOnly + vbCritical
            reponse = MsgBox(msg, style, titre)
            ChNomProjet.SetFocus
            
            Me.BtValider.Enabled = True
        End If

    Else
        'Msg d'erreur Le nom du projet doit etre renseigné
        msg = DllLoadResString(CLng(5000))
        titre = DllLoadResString(CLng(5001))
        style = vbOKOnly + vbCritical
        reponse = MsgBox(msg, style, titre)
        
        Me.BtValider.Enabled = True
    End If
    GoTo fin

ErreurOuvFic:
'Emettre un message d'erreur impossible d'ouvrir le fichier
msg = DllLoadResString(CLng(5150)) & (CheminProjet + EXT_PRO)
titre = DllLoadResString(CLng(5001))
style = vbOKOnly + vbCritical
reponse = MsgBox(msg, style, titre)

Me.BtValider.Enabled = True
    
fin:
    
End Sub

Private Sub Drive1_Change()
    On Error GoTo ErreurDrive
    Dir1.Path = Drive1.Drive
    On Error GoTo 0

ErreurDrive:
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
    DllLoadResStrings Me
    
    'retirer le rep bin pour avoir le rep de base
    bTrouve = False
    chTmp = App.Path
    usLng = Len(chTmp)
    usInd = usLng
    While (usInd > 0) And (bTrouve = False)
        c = Mid(chTmp, usInd, 1)
        If (c = CH_BACKSLASH) Then
            bTrouve = True
        End If
        usInd = usInd - 1
    Wend
    chBase = Mid(chTmp, 1, usInd)
    
    On Error GoTo ErreurPath
    Dir1.Path = chBase & CH_BACKSLASH & CH_DEFREPPROJET
    On Error GoTo 0
ErreurPath:
    ChNomProjet.Text = CHAINE_VIDE
    'si version exploitation modif impossible
    If (G_usFctDevioStudio = FCT_EXPLOITATION) Then
        Me.BtValider.Enabled = False
    End If
    
End Sub
