VERSION 5.00
Begin VB.Form FrmSaveProjet 
   BorderStyle     =   3  'Fixed Dialog
   Caption         =   "Sauvegarde"
   ClientHeight    =   4710
   ClientLeft      =   45
   ClientTop       =   330
   ClientWidth     =   3915
   Icon            =   "FrmSaveProjet.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   LockControls    =   -1  'True
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   4710
   ScaleWidth      =   3915
   ShowInTaskbar   =   0   'False
   StartUpPosition =   1  'CenterOwner
   Tag             =   "1037"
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
Attribute VB_Name = "FrmSaveProjet"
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
Dim RepBin As String
Dim CheminInterv As String
Dim CheminScript As String
    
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
                    G_RstDevioStudio(COL_DATEOUV_PROJETS) = DATE_INIT2
                    G_RstDevioStudio(COL_DATECREATION_PROJETS) = Date & CHAINE_ESPACE & Time
                    'Maj dans la table
                    G_RstDevioStudio.Update
                    
                    'Call CopyAFile(G_TabProjets(G_IndProjetSelect).CheminComplet & BD & CH_BACKSLASH & G_TabProjets(G_IndProjetSelect).NomProjet + EXT_MDB, CheminProjet & CH_BACKSLASH & G_TabProjets(G_IndProjetSelect).NomProjet & BD + EXT_MDB)
                    Call CopyAFile(G_TabProjets(G_IndProjetSelect).CheminComplet + EXT_PRO, CheminProjet + EXT_PRO)
                    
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
                    LigneVersionAPI = CStr(VersionAPI) & CH_POINT & CStr(RevisionAPI)
                    
                    On Error GoTo ErreurOuvFic
                    Open (CheminProjet + EXT_PRO) For Output Shared As #1
                    On Error GoTo 0
                    Print #1, CStr(usIDProjets)
                    Print #1, LigneVersionAPI
                    'version BD bin
                    Print #1, CH_ZERO
                    Close #1
                    
                    'creation du rep db_bin
                    RepBin = _
                                RepNomProjet _
                                & CH_BACKSLASH & ChNomProjet.Text & BD
                    'CreateAFolder (RepBin)
                    Call fsoCopyFolder(G_TabProjets(G_IndProjetSelect).CheminComplet & BD, RepBin)
                    
                    'creation du rep pour les intervs
                    CheminInterv = _
                                RepNomProjet _
                                & CH_BACKSLASH & ChNomProjet.Text & INTERV
                    'CreateAFolder (CheminInterv)
                    Call fsoCopyFolder(G_TabProjets(G_IndProjetSelect).CheminInterv, CheminInterv)
                    
                    'creation du rep pour les scripts
                    CheminScript = _
                                RepNomProjet _
                                & CH_BACKSLASH & ChNomProjet.Text & REPSCRIPT
                    'CreateAFolder (CheminScript)
                    Call fsoCopyFolder(G_TabProjets(G_IndProjetSelect).CheminScript, CheminScript)
                    
                    'traitement du mdb
                    Call fsoDeleteFile(RepBin & CH_BACKSLASH & G_TabProjets(G_IndProjetSelect).NomProjet & EXT_LDB)
                    Call fsoMoveFile(RepBin & CH_BACKSLASH & G_TabProjets(G_IndProjetSelect).NomProjet & EXT_MDB, RepBin & CH_BACKSLASH & ChNomProjet.Text & EXT_MDB)
                    
                    'copier tous les interv
                    'Texte = "SELECT * FROM " & TABLE_INTERV
                    'Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    'G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    'CptInterv = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    'If (CptInterv > 0) Then
                    '    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    '    CptInterv = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    '    G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
                    'End If
                    'For i = 1 To CptInterv
                    '    'recupere le mnemo
                    '    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_INTERV)
                    '    If IsNull(VntTempo) Then
                    '        szInterv = CHAINE_VIDE
                    '    Else
                    '        szInterv = CStr(VntTempo)
                    '    End If
                    '
                    '    Call CopyAFile(G_TabProjets(G_IndProjetSelect).CheminInterv & CH_BACKSLASH & szInterv & EXT_INT, _
                    '                    CheminInterv & CH_BACKSLASH & szInterv & EXT_INT)
                    '    G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
                    'Next i
                    
                    'copier tous les script
                    'Texte = "SELECT * FROM " & TABLE_SCRIPT
                    'Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                    'G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    'CptScript = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    'If (CptScript > 0) Then
                    '    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    '    CptScript = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                    '    G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
                    'End If
                    'For i = 1 To CptScript
                    '    'recupere le mnemo
                    '    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_SCRIPT)
                    '    If IsNull(VntTempo) Then
                    '        szScript = CHAINE_VIDE
                    '    Else
                    '        szScript = CStr(VntTempo)
                    '    End If
                    '    Call CopyAFile(G_TabProjets(G_IndProjetSelect).CheminInterv & CH_BACKSLASH & szScript & EXT_SCR, _
                    '                    CheminInterv & CH_BACKSLASH & szScript & EXT_SCR)
                    '    G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
                    'Next i
                    
                    Unload Me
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
            End If
        
        Else
            'message d'erreur caract autorisés
            msg = DllLoadResString(CLng(5033))
            titre = DllLoadResString(CLng(5001))
            style = vbOKOnly + vbCritical
            reponse = MsgBox(msg, style, titre)
            ChNomProjet.SetFocus
        End If

    Else
        'Msg d'erreur Le nom du projet doit etre renseigné
        msg = DllLoadResString(CLng(5000))
        titre = DllLoadResString(CLng(5001))
        style = vbOKOnly + vbCritical
        reponse = MsgBox(msg, style, titre)
    End If
    GoTo fin

ErreurOuvFic:
'Emettre un message d'erreur impossible d'ouvrir le fichier
msg = DllLoadResString(CLng(5150)) & (CheminProjet + EXT_PRO)
titre = DllLoadResString(CLng(5001))
style = vbOKOnly + vbCritical
reponse = MsgBox(msg, style, titre)
    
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
