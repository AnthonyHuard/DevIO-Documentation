VERSION 5.00
Begin VB.Form FrmImportModeleActiveX 
   BorderStyle     =   0  'None
   Caption         =   "Importer modèle"
   ClientHeight    =   1200
   ClientLeft      =   0
   ClientTop       =   -105
   ClientWidth     =   8400
   Icon            =   "FrmImportModeleActiveX.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   LockControls    =   -1  'True
   ScaleHeight     =   1200
   ScaleWidth      =   8400
   ShowInTaskbar   =   0   'False
   StartUpPosition =   1  'CenterOwner
   Tag             =   "5210"
   Begin VB.Timer TimerTraitement 
      Enabled         =   0   'False
      Interval        =   500
      Left            =   1050
      Top             =   780
   End
   Begin VB.Label LabPatiance 
      Caption         =   "Label1"
      Height          =   255
      Left            =   345
      TabIndex        =   0
      Tag             =   "5225"
      Top             =   390
      Width           =   7575
   End
End
Attribute VB_Name = "FrmImportModeleActiveX"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit


Private Sub Form_Load()

    DllLoadResStrings Me
    
    LabPatiance.Visible = True
    
    TimerTraitement.Enabled = True
    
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
Dim bTrouve As Boolean
Dim chTmp2 As String
Dim usInd, usLng, c
Dim FicBaseModele, Texte  As String
Dim cpt
Dim VntTempo  As Variant
Dim Cptbloc, i, CptDonnees, CptHisto, CptFichier, CptDatation, chDescriptionTmp
Dim ChAdresse, ChParam, Periode, bOpc, bDDE, bArchive, bSnmp, usEvt, usIOType, usDem, dValInit
Dim NbElt, Delta, bConstuit, Y, chRepStock, CptHistoLnk, ChMnemoHistoTmp, ChMnemoHistoDonneeTmp
Dim usType, chAdrBloc, chAdrDonnee, lIDHisto, lIDHistoDonnee, chRepSource, ChRepDesti
Dim ChAdrJour, ChAdrMois, ChAdrAnnee, ChAdrHeure, ChAdrMinute, ChAdrSeconde, ChAdrNumJour, ChAdrNumSemaine
Dim chEquationI As String
Dim chEquationO As String
Dim NomEq As String
Dim szMnemoLong As String
Dim InfoDico As INFO_DICO
Dim IDBloc As Long
'Dim tabInfoDico() As INFO_DICO
Dim Retour As Long
Dim chNomEqOri As String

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
    
''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''
        Set rstTmp = dbsTemp.OpenRecordset(TABLE_EQ)
        If rsCount(rstTmp) > 0 Then
            chNomEqOri = DbNull(rstTmp(COL_MNEMO_EQ))
        End If
        
        Call ImportModelTR(dbsTemp, lIDEq, chNomEqOri, ChNomEq, chDesc, ChImport)
    
    '''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''
    
    GoTo fin

ErreurOuvBD:
    bRetour = False
    
fin:
    ImportationModele = bRetour
    
End Function

Function VerifPrefixe(ByVal Prefixe As String, ByVal ChRepMod As String)
Dim bRetour As Boolean
Dim bTrouve As Boolean
Dim chTmp2 As String
Dim usInd, usLng, c
Dim FicBaseModele As String
Dim dbsTemp As Database
Dim rstTmp As Recordset
Dim Cptbloc, i, CptDonnees, CptHisto, CptFichier, CptDatation
Dim VntTempo  As Variant
Dim ChMnemoTmp  As String

    'retirer l'ext MOD pour mettre l'ext MDB
    bRetour = True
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
Dim bTrouve As Boolean
Dim chTmp2 As String
Dim usInd, usLng, c
Dim FicBaseModele As String
Dim dbsTemp As Database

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

Private Sub TimerTraitement_Timer()
Dim lng As Long
Dim msg, titre, style, reponse

    
    TimerTraitement.Enabled = False
    
    'verifier si le rep model existe
    If (VerifRepBD(G_TabProjets(G_IndProjetSelect).szRepModel)) Then
        'verifier que le prefixe ne comporte pas de caract interdits
        lng = Len(G_TabProjets(G_IndProjetSelect).szPrefixe)
        If (VerifCaracMnemo(G_TabProjets(G_IndProjetSelect).szPrefixe, lng)) Then
'il faut simuler l'ID de l'eq a importer a DEVIO_UNSIGNIFIANT
G_TabProjets(G_IndProjetSelect).lIDEq = DEVIO_UNSIGNIFIANT
            'verifier que les mnemo avec le prefixe sont uniques
            If (VerifPrefixe(G_TabProjets(G_IndProjetSelect).szPrefixe, G_TabProjets(G_IndProjetSelect).szRepModel)) Then
                If (ImportationModele(G_TabProjets(G_IndProjetSelect).szNomEq, CHAINE_VIDE, _
                    G_TabProjets(G_IndProjetSelect).szRepModel, G_TabProjets(G_IndProjetSelect).szPrefixe)) Then
                    
                    LabPatiance.Visible = False
                    'message pour signaler que l'importation est OK
                    msg = DllLoadResString(CLng(5217))
                    titre = DllLoadResString(CLng(5210))
                    style = vbOKOnly
                    reponse = MsgBox(msg, style, titre)
                    Unload Me
        
                Else
                    LabPatiance.Visible = False
                    'message d'erreur impossible d importer.
                    msg = DllLoadResString(CLng(5216))
                    titre = DllLoadResString(CLng(5001))
                    style = vbOKOnly + vbCritical
                    reponse = MsgBox(msg, style, titre)
                    Unload Me
                End If
            Else
                LabPatiance.Visible = False
                'message d'erreur Prefixe pas OK.
                msg = DllLoadResString(CLng(5224))
                titre = DllLoadResString(CLng(5001))
                style = vbOKOnly + vbCritical
                reponse = MsgBox(msg, style, titre)
                Unload Me
            End If
        
        Else
            LabPatiance.Visible = False
            'message d'erreur le prefixe contient des caract interdits.
            msg = DllLoadResString(CLng(5033))
            titre = DllLoadResString(CLng(5001))
            style = vbOKOnly + vbCritical
            reponse = MsgBox(msg, style, titre)
            Unload Me
        End If
    Else
        'message d'erreur rep modele errone.
        msg = DllLoadResString(CLng(5223)) & Chr(13) & G_TabProjets(G_IndProjetSelect).szRepModel
        titre = DllLoadResString(CLng(5001))
        style = vbOKOnly + vbCritical
        reponse = MsgBox(msg, style, titre)
        Unload Me
    End If

End Sub
